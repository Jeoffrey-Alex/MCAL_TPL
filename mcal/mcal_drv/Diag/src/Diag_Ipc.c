/**
*   @file    CDD_Diag_Ipc.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Diag - High level part of DIAG driver.
*   @details This file contains the functions defined by AutoSAR.
*
*   @addtogroup DIAG
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : DIAG
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifdef __cplusplus
extern "C"
{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#ifdef PRODUCT_AUTOSAR
#include <Crc.h>
#include "Ipc.h"
#include "Ipc_cfg.h"
#include "SchM_Diag.h"
#include "McalLib.h"
#include "e2e_api_p04.h"
#else
#include "crc.h"
#include "printf.h"
#endif
#include "Diag.h"
#include "Diag_Ipc.h"
#include "Diag_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/

static E2E_P04ProtectStateType gProtectStatePtr;
static E2E_P04CheckStateType gCheckStatePtr;
static E2E_P04ConfigType gConfigPtr;

/*==================================================================================================
                                       GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
                                       LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/

#define DIAG_START_SEC_CODE
/**
* @violates @ref DIAG_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref DIAG_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Diag_MemMap.h"

int Diag_E2EInitial(void)
{
	if (0U != E2E_P04ProtectInit(&gProtectStatePtr)) {
		printf("E2E P04ProtectInit failed!!!. \n");
		return -1;
	}
	if (0U != E2E_P04CheckInit(&gCheckStatePtr)) {
		printf("E2E P04CheckInit failed!!!. \n");
		return -1;
	}
	gConfigPtr.DataID = DIAG_MSG_VER;
	gConfigPtr.Offset = 0;
	gConfigPtr.MinDataLength = 8U * sizeof(struct diag_msg); /* PRQA S 4464 */	//fixed length of bits
	gConfigPtr.MaxDataLength = 8U * sizeof(struct diag_msg); /* PRQA S 4464 */
	/* Number of consecutive failures allowed, cStatePtr.Counter don't update when check error,MaxDeltaCounter must greater than numbers of consecutive failures */
	gConfigPtr.MaxDeltaCounter = 1;
	return 0;
}

int Diag_SendRpmsg(DIAG_MSG_TYPE cmd, void *buf, uint32 len)
{

    int ret;
#ifndef PRODUCT_AUTOSAR
    uint64 checksum = 0;
#endif
    struct diag_msg msg = {0};

    ret = IpcEptLinkStatusCheck((int)SampleEpt_DIAG_ID);
    if(LINK_UP != ret) {
        return CDD_IPC_NOT_READY;
    }

    if (cmd >= MSG_MAX_TYPE || len > sizeof(msg.data)) {
        printf("Diag virt send param error\n");
        return E_NOT_OK;
    }

    msg.head.version = DIAG_MSG_VER;
    msg.head.type = (uint8)cmd;
    if (buf != NULL_PTR && len != 0U) {
        ax_memcpy(&msg.data, buf, len);
    }

    if (cmd == DIAG_SEND_ERROR) {
        msg.data.error.err.IsForward = 1; /* PRQA S 2982 */
        printf("diag send rpmsg cmd: %d module_id: %d error_id: %d\n",
               cmd, msg.data.error.err.u8ModuleId, msg.data.error.err.u16ErrorId);
    }

#ifdef PRODUCT_AUTOSAR
    msg.head.checksum = Crc_CalculateCRC32((const uint8 *)&msg.data, sizeof(msg.data), 0xFFFFFFFFU, TRUE);
    msg.head.checksum ^= 0xFFFFFFFFU;
#else
    hard_crc_calc(CRC32, ~0, (uint64)(uintptr_t)&msg.data, sizeof(msg.data), &checksum);
    msg.head.checksum = checksum;
    msg.head.checksum ^= 0xFFFFFFFF;
#endif
    ret = E2E_P04Protect(&gConfigPtr, &gProtectStatePtr, (uint8*)&msg, sizeof(struct diag_msg));  /* PRQA S 4443 */
    if (0 != ret) {
        printf("%s E2E P04 Protect data failed %d!!!\n", __func__, ret);
        return CDD_IPC_NOT_OK;
    }

    ret = IpcSendData((int)SampleEpt_DIAG_ID, &msg, sizeof(msg));
    if(ret == CDD_IPC_NOT_OK){
        printf("endpoint[%d] senddata failure\n", SampleEpt_DIAG_ID);
        return CDD_IPC_NOT_OK;
    }

    return CDD_IPC_OK;
}

static void Diag_rpmsg_handler(struct diag_msg *diag_msg)
{
    uint32 i, j;
    Diag_ErrorType error;
    struct diag_debug_info debug;
    Diag_ErrorAttributesType attr;
    Diag_ErrorMgtType *error_mgt = NULL_PTR;
    Diag_ModuleMgtType *module_mgt = NULL_PTR;
    uint32_t checksum = 0;
#ifdef PRODUCT_AUTOSAR
    checksum = Crc_CalculateCRC32((const uint8 *)&diag_msg->data, sizeof(diag_msg->data), 0xFFFFFFFFU, TRUE);
#else
    hard_crc_calc(CRC32, ~0, (uint64)(uintptr_t)&diag_msg->data, sizeof(diag_msg->data), (uint64 *)&checksum);
#endif
    checksum ^= 0xFFFFFFFFU;

    if (checksum != diag_msg->head.checksum) {
        printf("calc crc: %x recv crc:%x\n", checksum, diag_msg->head.checksum);
        return ;
    }

    ax_memcpy(&debug, &diag_msg->data.debug, sizeof(debug));
    if (diag_msg->head.type >= (uint8)DIAG_GET_ERROR_DEBUG_CONTINU_CNT
        && diag_msg->head.type <= (uint8)DIAG_SET_ERROR_DEBUG_THRESHOLD) {
        error_mgt = Diag_LookupError(diag_msg->data.debug.mid, diag_msg->data.debug.eid);
        if (error_mgt == NULL_PTR) {
            printf("Diag Not found ModuleId: %d ErrorId: %d, line: %d\n", debug.mid, debug.eid, __LINE__);
            return ;
        }
    } else if (diag_msg->head.type >= (uint8)DIAG_GET_MODULE_DEBUG_CYCLE_ENABLE
        && diag_msg->head.type <= (uint8)DIAG_SET_MODULE_DEBUG_CYCLE_MS) {
        module_mgt = Diag_LookupModule(diag_msg->data.debug.mid);
        if (module_mgt == NULL_PTR) {
            printf("Diag Not found ModuleId: %d, line: %d\n", debug.mid, __LINE__);
            return ;
        }
    }

    switch ((DIAG_MSG_TYPE)diag_msg->head.type) {
        case DIAG_HANDSHAKE:
            printf("diag handshake ok!\n");
            break;
        case DIAG_SEND_ERROR:
            printf("diag get rpmsg cmd: %d module_id: %d error_id: %d\n",
                   diag_msg->head.type, diag_msg->data.error.err.u8ModuleId, diag_msg->data.error.err.u16ErrorId);;
            ax_memcpy(&error.ErrorInfo, &diag_msg->data.error.err, sizeof(error.ErrorInfo));
            (void)Diag_SendErrorType(&error);
            break;
        case DIAG_HEARTBEAT_TYPE:
            Diag_UpdateHeartbeat(&diag_msg->data.heartbeat);
            break;
        case DIAG_INIT_DEBUG_INFO:
            debug.domain_id = DIAG_DOMAIN_ID_MCAL_CDD;
            ax_memcpy(&debug.name, "mcal_cdd", sizeof(debug.name));
            (void)Diag_SendRpmsg(DIAG_INIT_DOMAIN_DEBUG, &debug, sizeof(debug));

            for (i = 0; i < Diag_ModuleCount; i++) {
                debug.mid = Diag_ModuleMgtArray[i].u8ModuleId;
                ax_memcpy(&debug.name, Diag_ModuleMgtArray[i].pName, sizeof(debug.name));
                (void)Diag_SendRpmsg(DIAG_INIT_MODULE_DEBUG, &debug, sizeof(debug));
            }
            (void)Diag_SendRpmsg(DIAG_INIT_DEBUG_INFO, &debug, sizeof(debug));
            break;
        case DIAG_INIT_ERROR_DEBUG:
            debug.domain_id = DIAG_DOMAIN_ID_MCAL_CDD;
            i = debug.mid;
            for (j = 0; j < Diag_ModuleMgtArray[i].u32ErrorCnt; j++) {
                Diag_ErrorAttributesType *error_attr = &Diag_ModuleMgtArray[i].Error[j].Handle;
                debug.eid = error_attr->u16ErrorId;
                ax_memcpy(&debug.name, error_attr->pName, sizeof(debug.name));
                (void)Diag_SendRpmsg(DIAG_INIT_ERROR_DEBUG, &debug, sizeof(debug));
            }
            (void)Diag_SendRpmsg(DIAG_INIT_ERROR_DEBUG_DONE, &debug, sizeof(debug));
            break;
        case DIAG_GET_DOMAIN_DEBUG_CYCLE_ENABLE:
            debug.data = Diag_core.u32CycleEnable;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_DOMAIN_DEBUG_BOOT_ERROR_COUNT:
            debug.data = Diag_core.u32BootErrorCount;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_SET_DOMAIN_DEBUG_CYCLE_ENABLE:
            Diag_core.u32CycleEnable = (uint32)debug.data;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_SET_DOMAIN_DEBUG_SHUTDOWN_START:
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            Diag_StartShutdownCheck();
            break;
        case DIAG_GET_MODULE_DEBUG_CYCLE_ENABLE:
            debug.data = module_mgt->u32CycleEnable;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_MODULE_DEBUG_CYCLE_MS:
            debug.data = module_mgt->u32CycleJiffies;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_MODULE_DEBUG_BOOT_ERROR_COUNT:
            debug.data = module_mgt->u32BootErrorCount;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_SET_MODULE_DEBUG_CYCLE_ENABLE:
            module_mgt->u32CycleEnable = (uint32)debug.data;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_SET_MODULE_DEBUG_CYCLE_MS:
            module_mgt->u32CycleJiffies = (uint32)debug.data;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;

        case DIAG_GET_ERROR_DEBUG_CONTINU_CNT:
            debug.data = (uint64)Atomic_Get(&error_mgt->ContinuCnt);
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_ERROR_DEBUG_DEBOUNCE_CNT:
            debug.data = (uint64)Atomic_Get(&error_mgt->DebounceCnt);
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_ERROR_DEBUG_HAPPEN_DEBOUNCE_TIMES:
            debug.data = error_mgt->Handle.u16HappenDebounceTimes;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_ERROR_DEBUG_RESUME_DEBOUNCE_TIMES:
            debug.data = error_mgt->Handle.u16ResumeDebounceTimes;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_ERROR_DEBUG_ENABLE:
            debug.data = error_mgt->Handle.bEnable;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_ERROR_DEBUG_HANDLE_CONFIG:
            debug.data = error_mgt->Handle.u32HandleConfig;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_ERROR_DEBUG_INJECTABLE:
            debug.data = 0;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_ERROR_DEBUG_LAST_TIME:
            debug.data = error_mgt->u64LastTime;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_ERROR_DEBUG_HAPPEN_MAX_SND_MS:
            debug.data = error_mgt->Handle.HappenTime.u32MaxSendMs;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_ERROR_DEBUG_HAPPEN_MIN_SND_MS:
            debug.data = error_mgt->Handle.HappenTime.u32MinSendMs;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_ERROR_DEBUG_RESUME_MAX_SND_MS:
            debug.data = error_mgt->Handle.ResumeTime.u32MaxSendMs;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_ERROR_DEBUG_RESUME_MIN_SND_MS:
            debug.data = error_mgt->Handle.ResumeTime.u32MinSendMs;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_ERROR_DEBUG_NUMBER:
            debug.data = error_mgt->u32Number;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_ERROR_DEBUG_PRIO:
            debug.data = (uint64)error_mgt->Handle.Prio;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_ERROR_DEBUG_INJECT_TIMES:
            debug.data = (uint64)Atomic_Get(&error_mgt->InjectTimes);
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_ERROR_DEBUG_STATUS:
            debug.data = (uint64)error_mgt->Status;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_GET_ERROR_DEBUG_THRESHOLD:
            debug.data = error_mgt->Handle.u16Threshold;
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;

        case DIAG_SET_ERROR_DEBUG_HAPPEN_DEBOUNCE_TIMES:
            (void)Diag_GetErrorAttr(debug.mid, debug.eid, &attr);
            attr.u16HappenDebounceTimes = (uint16)debug.data;
            (void)Diag_SetErrorAttr(debug.mid, debug.eid, &attr);
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_SET_ERROR_DEBUG_RESUME_DEBOUNCE_TIMES:
            (void)Diag_GetErrorAttr(debug.mid, debug.eid, &attr);
            attr.u16ResumeDebounceTimes = (uint16)debug.data;
            (void)Diag_SetErrorAttr(debug.mid, debug.eid, &attr);
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_SET_ERROR_DEBUG_ENABLE:
            (void)Diag_GetErrorAttr(debug.mid, debug.eid, &attr);
            attr.bEnable = (uint8)debug.data;
            (void)Diag_SetErrorAttr(debug.mid, debug.eid, &attr);
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_SET_ERROR_DEBUG_HANDLE_CONFIG:
            (void)Diag_GetErrorAttr(debug.mid, debug.eid, &attr);
            attr.u32HandleConfig = (uint32)debug.data;
            (void)Diag_SetErrorAttr(debug.mid, debug.eid, &attr);
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_SET_ERROR_DEBUG_INJECTABLE:
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_SET_ERROR_DEBUG_HAPPEN_MAX_SND_MS:
            (void)Diag_GetErrorAttr(debug.mid, debug.eid, &attr);
            attr.HappenTime.u32MaxSendMs = (uint32)debug.data;
            (void)Diag_SetErrorAttr(debug.mid, debug.eid, &attr);
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_SET_ERROR_DEBUG_HAPPEN_MIN_SND_MS:
            (void)Diag_GetErrorAttr(debug.mid, debug.eid, &attr);
            attr.HappenTime.u32MinSendMs = (uint32)debug.data;
            (void)Diag_SetErrorAttr(debug.mid, debug.eid, &attr);
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_SET_ERROR_DEBUG_RESUME_MAX_SND_MS:
            (void)Diag_GetErrorAttr(debug.mid, debug.eid, &attr);
            attr.ResumeTime.u32MaxSendMs = (uint32)debug.data;
            (void)Diag_SetErrorAttr(debug.mid, debug.eid, &attr);
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_SET_ERROR_DEBUG_RESUME_MIN_SND_MS:
            (void)Diag_GetErrorAttr(debug.mid, debug.eid, &attr);
            attr.ResumeTime.u32MinSendMs = (uint32)debug.data;
            (void)Diag_SetErrorAttr(debug.mid, debug.eid, &attr);
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_SET_ERROR_DEBUG_PRIO:
            (void)Diag_GetErrorAttr(debug.mid, debug.eid, &attr);
            attr.Prio = (Diag_ErrorPrioType)debug.data;
            (void)Diag_SetErrorAttr(debug.mid, debug.eid, &attr);
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_SET_ERROR_DEBUG_INJECT_TIMES:
            (void)Diag_SetInjection(debug.mid, debug.eid, (sint32)debug.data);
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;
        case DIAG_SET_ERROR_DEBUG_THRESHOLD:
            (void)Diag_GetErrorAttr(debug.mid, debug.eid, &attr);
            (void)Diag_GetErrorAttr(debug.mid, debug.eid, &attr);
            attr.u16Threshold = (uint16)debug.data;
            (void)Diag_SetErrorAttr(debug.mid, debug.eid, &attr);
            (void)Diag_SendRpmsg((DIAG_MSG_TYPE)diag_msg->head.type, &debug, sizeof(debug));
            break;

        default:
            printf("Unknown DIAG command: %d\n", diag_msg->head.type);
            break;

    }
}


/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

extern uint64 Diag_get_time(void);
void Diag_RpmsgProcess(void)
{
    struct diag_msg msg_buf;
    struct diag_msg *msg = &msg_buf;
    int e2e_status = 0, RxGetLen = 0;
    uint64 timeout = Diag_get_time() + 5000U;
    DIAG_ERROR(e2e_error, DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_ERROR_E2E, 0);
    if (LINK_UP != IpcEptLinkStatusCheck((int)SampleEpt_DIAG_ID)) {
        return;	//CDD_IPC_NOT_READY;
    }
    do {
        RxGetLen = IpcReadData((int)SampleEpt_DIAG_ID, (char *)msg, (int)sizeof(struct diag_msg));
        if (RxGetLen > 0) {
            e2e_status = 0;
            if (0U != E2E_P04Check(&gConfigPtr, &gCheckStatePtr, (uint8*)msg, RxGetLen)) { /*PRQA S 4434 */
                printf("%s E2E P04 Check data failed!\n", __func__);
                e2e_status = 1;
            } else {
                if (gCheckStatePtr.Status == E2E_P04STATUS_ERROR ||
                    gCheckStatePtr.Status == E2E_P04STATUS_REPEATED ||
                    gCheckStatePtr.Status == E2E_P04STATUS_WRONGSEQUENCE) {
                    printf("%s E2E P04 Check resoult failed %d!!!\n", __func__, gCheckStatePtr.Status);
                    e2e_status = 1;
                }
            }
            if (e2e_status != 0 || Diag_ShouldInjection(&e2e_error) == TRUE) { /*PRQA S 3415 */
                (void)Diag_SendError(&e2e_error);
                continue;
            }
            Diag_rpmsg_handler(msg);
        }
    } while ((RxGetLen > 0) && (Diag_get_time() < timeout)); /* PRQA S 3415 */

    return ;
}


#define DIAG_STOP_SEC_CODE
/**
* @violates @ref DIAG_C_REF_1 Violates MISRA 2004 Advisory Rule 19.1, Only preprocessor statements
*                and comments before "#include"
* @violates @ref DIAG_C_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
*                MemMap.h
*/
#include "Diag_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */

