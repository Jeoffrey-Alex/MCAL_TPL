/**
*   @file    CDD_Fcu.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Fcu - High level part of FCU driver.
*   @details This file contains the functions defined by AutoSAR.
*
*   @addtogroup FCU
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : FCU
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
#include "StdRegMacros.h"
#include "Ipc.h"
#include "Ipc_cfg.h"
#else
#include "ipc_bm_cfg.h"
#include "Ipc.h"
#include "timer.h"
#include "printf.h"
#endif
#include "Fcu.h"
#include "Fcu_Cfg.h"
#include "Fcu_Ip.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

struct fcu_virt_fault_t {
    unsigned int forward:1;
    unsigned int happened:1;
    uint64 u64TimeMs;
};

struct fcu_virt_t {
    struct fcu_virt_fault_t fcu_fault[NR_FCUS];
};


#define FCU_START_SEC_VAR_NO_INIT_UNSPECIFIED
/**
* @violates @ref FCU_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref FCU_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"

static struct fcu_virt_t fcu_hal;

#define FCU_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/**
* @violates @ref FCU_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref FCU_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"
/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/


/*==================================================================================================
                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/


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

#define FCU_START_SEC_CODE
/**
* @violates @ref FCU_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref FCU_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"


#define FCU_STOP_SEC_CODE
/**
* @violates @ref FCU_C_REF_1 Violates MISRA 2004 Advisory Rule 19.1, Only preprocessor statements
*                and comments before "#include"
* @violates @ref FCU_C_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
*                MemMap.h
*/
#include "Fcu_MemMap.h"

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/

#define FCU_START_SEC_CODE
/**
* @violates @ref FCU_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref FCU_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"

static uint64 fcu_get_time(void)
{
#ifdef PRODUCT_AUTOSAR
    return (uint64)Mcal_GetCurrTime(TIME_MSEC);
#else
    return (uint64)getCurrTime(MSEC);
#endif
}

static int fcu_virt_send_rpmsg(struct fcu_virt_t *Fcu_hal, FCU_HAL_CMD cmd, uint32 hw_code, uint64 value)
{
    struct fcu_virt_msg fcu_msg_buf;
    struct fcu_virt_msg *fcu_msg = &fcu_msg_buf;
    int ret;

	if ((int)LINK_UP != IpcEptLinkStatusCheck((int)SampleEpt_FCU_ID)) {
		return CDD_IPC_NOT_READY;
	}

    printf("fcu send rpmsg cmd: %d hwcode: %d - %s\n",
           cmd, hw_code, fcu_get_fault_name(hw_code));

    fcu_msg->cmd     = cmd;
    fcu_msg->hw_code = hw_code;
    fcu_msg->value   = value;

    ret = IpcSendData((int)SampleEpt_FCU_ID, fcu_msg, sizeof(*fcu_msg));
    if(ret == CDD_IPC_NOT_OK){
        printf("endpoint[%d] senddata failure\n", SampleEpt_FCU_ID);
        return CDD_IPC_NOT_OK;
    }

    return CDD_IPC_OK;
}

void fcu_hal_handler(int hw_code, Fcu_HandlerPtrType handler, void *pdata)
{
    sint32 ret;
    fcu_hal.fcu_fault[hw_code].u64TimeMs = fcu_get_time();
    fcu_hal.fcu_fault[hw_code].happened = 1;
    ret = handler((uint32)hw_code, pdata);
#if (FCU_DEBUG == STD_ON)
    if (ret != 0) {
        printf("fcu chan:%d handler fail: %d\n", hw_code, ret);
    }
#endif
    if (fcu_hal.fcu_fault[hw_code].forward != 1U) {
        fcu_hal.fcu_fault[hw_code].happened = 0;
    }
}

static sint32 fcu_forward_handler(uint32 hw_code, void *pdata)
{
    fcu_fault_set_disable(hw_code, 1);
    return fcu_virt_send_rpmsg(&fcu_hal, SEND_FAULT, hw_code, 0);
}

static int fcu_rpmsg_fault_set_handler(struct fcu_virt_msg *fcu_msg)
{
    int ret = 0;

    switch (fcu_msg->cmd) {
        case FAULT_SET_REQ:
            Fcu_RequestChannel(fcu_msg->hw_code, fcu_forward_handler, NULL_PTR);
            Fcu_FaultForwardEnable(fcu_msg->hw_code, 1);
            ret = fcu_virt_send_rpmsg(&fcu_hal, HANDSHAKE, fcu_msg->hw_code, 0);
#if (FCU_DEBUG == STD_ON)
            if (ret != 0) {
                printf("fcu rpmsg set error,chan:%d cmd: %d\n", fcu_msg->hw_code, fcu_msg->cmd);
            }
#endif
            break;
        case FAULT_SET_MASK:
            fcu_fault_set_mask(fcu_msg->hw_code, (uint32)fcu_msg->value);
            break;
        case FAULT_SET_ENABLE:
            fcu_fault_set_disable(fcu_msg->hw_code, fcu_msg->value == 0U ? 1U : 0U);
            break;
        case FAULT_SET_EOI:
            fcu_hal.fcu_fault[fcu_msg->hw_code].happened = 0;
            fcu_fault_set_disable(fcu_msg->hw_code, 0);
            break;
        case FAULT_SET_CLEAR:
            fcu_fault_set_clear(fcu_msg->hw_code, 1);
            break;
        case FAULT_SET_INJECT:
            Fcu_FaultInject(fcu_msg->hw_code);
            break;
        case FAULT_SET_EOUT:
            fcu_fault_set_eout(fcu_msg->hw_code, (uint32)fcu_msg->value);
            break;
        case FAULT_SET_RST:
            fcu_fault_set_rst(fcu_msg->hw_code, (uint32)fcu_msg->value);
            break;
        case FAULT_SET_ALARM:
            fcu_fault_set_ncf(fcu_msg->hw_code, (uint32)fcu_msg->value);
            break;
        default:
            ret = -1;
            break;
    }

    return ret;
}

static int fcu_rpmsg_fault_get_handler(struct fcu_virt_msg *fcu_msg)
{
    uint64 info_l, info_h;
    int ret = 0;

    switch (fcu_msg->cmd) {
        case FAULT_GET_MASK:
            fcu_msg->value = fcu_fault_get_mask(fcu_msg->hw_code);
            break;
        case FAULT_SET_ENABLE:
            fcu_fault_set_disable(fcu_msg->hw_code, fcu_msg->value == 0U ? 1U : 0U);
            break;
        case FAULT_GET_ENABLE:
            fcu_msg->value = fcu_fault_get_disable(fcu_msg->hw_code) == 0U ? 1U : 0U;
            break;
        case FAULT_GET_EOUT:
            fcu_msg->value = fcu_fault_get_eout(fcu_msg->hw_code);
            break;
        case FAULT_GET_RST:
            fcu_msg->value = fcu_fault_get_rst(fcu_msg->hw_code);
            break;
        case FAULT_GET_ALARM:
            fcu_msg->value = fcu_fault_get_ncf(fcu_msg->hw_code);
            break;
        case FAULT_GET_RAW_STATUS:
            /*PRQA S 4558 ++*/
            fcu_fault_raw_info_get(&info_l, &info_h);
            if (fcu_msg->hw_code < 32U)
                fcu_msg->value = (uint64)!!((uint32)info_l & BIT(fcu_msg->hw_code));
            else if (fcu_msg->hw_code < 64U)
                fcu_msg->value = (uint64)!!((uint32)(info_l >> 32) & BIT(fcu_msg->hw_code % 32U));
            else if (fcu_msg->hw_code < 96U)
                fcu_msg->value = (uint64)!!((uint32)info_h & BIT(fcu_msg->hw_code % 64U));
            else if (fcu_msg->hw_code < 128U)
                fcu_msg->value = (uint64)!!((uint32)(info_h >> 32) & BIT(fcu_msg->hw_code % 96U));
            break;
        case FAULT_GET_STATUS:
            fcu_fault_info_get(&info_l, &info_h);
            if (fcu_msg->hw_code < 32U)
                fcu_msg->value = (uint64)!!((uint32)info_l & BIT(fcu_msg->hw_code));
            else if (fcu_msg->hw_code < 64U)
                fcu_msg->value = (uint64)!!((uint32)(info_l >> 32U) & BIT(fcu_msg->hw_code % 32U));
            else if (fcu_msg->hw_code < 96U)
                fcu_msg->value = (uint64)!!((uint32)info_h & BIT(fcu_msg->hw_code % 64U));
            else if (fcu_msg->hw_code < 128U)
                fcu_msg->value = (uint64)!!((uint32)(info_h >> 32U) & BIT(fcu_msg->hw_code % 96U));
            /*PRQA S 4558 --*/
            break;
        default:
            ret = -1;
            break;
    }

    return ret;
}

static int fcu_rpmsg_fcu_set_handler(struct fcu_virt_msg *fcu_msg)
{
    int ret = 0;
    EOUT_PROTOCOL protocol;
    uint32 enable, reversal, tie_low, fast, rate;

    switch (fcu_msg->cmd) {
        case FCU_SET_TRANS_LOCK:
            fcu_trans_lock((uint32)fcu_msg->value);
            break;
        case FCU_SET_PERMNT_LOCK:
            fcu_permnt_lock();
            break;
        case FCU_SET_CONFIG_MODE:
            fcu_config_mode_enable((uint32)fcu_msg->value);
            break;
        case FCU_SET_CONFIG_TIMEOUT:
            fcu_config_mode_timeout_set((uint32)fcu_msg->value);
            break;
        case FCU_SET_ALARM_TIMEOUT:
            fcu_alarm_timeout_set((uint32)fcu_msg->value);
            break;
        case FCU_SET_FOSU_ENABLE:
            fcu_fosu_enable((uint32)fcu_msg->value);
            break;
        case FCU_SET_ALARM_RESET:
            fcu_alarm_timer_reset();
            break;
        case FCU_SET_EOUT_ENABLE:
            fcu_eout_get(&enable, &protocol,
                         &reversal, &tie_low, &fast, &rate);
            enable = (uint32)fcu_msg->value;
            fcu_eout_config(enable, protocol, reversal, tie_low, fast, rate);
            break;
        case FCU_SET_EOUT_PROTOCOL:
            fcu_eout_get(&enable, &protocol,
                         &reversal, &tie_low, &fast, &rate);
            protocol = (EOUT_PROTOCOL)fcu_msg->value;
            fcu_eout_config(enable, protocol, reversal, tie_low, fast, rate);
            break;
        case FCU_SET_EOUT_REVERSAL:
            fcu_eout_get(&enable, &protocol,
                         &reversal, &tie_low, &fast, &rate);
            reversal = (uint32)fcu_msg->value;
            fcu_eout_config(enable, protocol, reversal, tie_low, fast, rate);
            break;
        case FCU_SET_EOUT_ALL_LOW:
            fcu_eout_get(&enable, &protocol,
                         &reversal, &tie_low, &fast, &rate);
            tie_low = (uint32)fcu_msg->value;
            fcu_eout_config(enable, protocol, reversal, tie_low, fast, rate);
            break;
        case FCU_SET_EOUT_FAST:
            fcu_eout_get(&enable, &protocol,
                         &reversal, &tie_low, &fast, &rate);
            fast = (uint32)fcu_msg->value;
            fcu_eout_config(enable, protocol, reversal, tie_low, fast, rate);
            break;
        case FCU_SET_EOUT_RATE:
            fcu_eout_get(&enable, &protocol,
                         &reversal, &tie_low, &fast, &rate);
            rate = (uint32)fcu_msg->value;
            fcu_eout_config(enable, protocol, reversal, tie_low, fast, rate);
            break;
        default:
            ret = -1;
            break;
    }
    return ret;
}

static int fcu_rpmsg_fcu_get_handler(struct fcu_virt_msg *fcu_msg)
{
    int ret = 0;
    uint64 info_l, info_h;
    EOUT_PROTOCOL protocol;
    uint32 enable, reversal, tie_low, fast, rate;

    switch (fcu_msg->cmd) {
        case FCU_GET_CONFIG_MODE:
            fcu_msg->value = fcu_config_mode_is_enable();
            break;
        case FCU_GET_CONFIG_TIMEOUT:
            fcu_msg->value = fcu_config_mode_timeout_get();
            break;
        case FCU_GET_ALARM_TIMEOUT:
            fcu_msg->value = fcu_alarm_timeout_get();
            break;
        case FCU_GET_FOSU_ENABLE:
            fcu_msg->value = fcu_fosu_status_get();
            break;
        case FCU_GET_RAW_INFO_L:
            fcu_fault_raw_info_get(&info_l, &info_h);
            fcu_msg->value = info_l;
            break;
        case FCU_GET_RAW_INFO_H:
            fcu_fault_raw_info_get(&info_l, &info_h);
            fcu_msg->value = (uint64)info_h;
            break;
        case FCU_GET_INFO_L:
            fcu_fault_info_get(&info_l, &info_h);
            fcu_msg->value = info_l;
            break;
        case FCU_GET_INFO_H:
            fcu_fault_info_get(&info_l, &info_h);
            fcu_msg->value = info_h;
            break;
        case FCU_GET_FSM:
            fcu_msg->value = fcu_get_fsm_index();
            break;
        case FCU_GET_EOUT_ENABLE:
            fcu_eout_get(&enable, &protocol,
                         &reversal, &tie_low, &fast, &rate);
            fcu_msg->value = enable;
            break;
        case FCU_GET_EOUT_PROTOCOL:
            fcu_eout_get(&enable, &protocol,
                         &reversal, &tie_low, &fast, &rate);
            fcu_msg->value = (uint64)protocol;
            break;
        case FCU_GET_EOUT_REVERSAL:
            fcu_eout_get(&enable, &protocol,
                         &reversal, &tie_low, &fast, &rate);
            fcu_msg->value = reversal;
            break;
        case FCU_GET_EOUT_ALL_LOW:
            fcu_eout_get(&enable, &protocol,
                         &reversal, &tie_low, &fast, &rate);
            fcu_msg->value = tie_low;
            break;
        case FCU_GET_EOUT_FAST:
            fcu_eout_get(&enable, &protocol,
                         &reversal, &tie_low, &fast, &rate);
            fcu_msg->value = fast;
            break;
        case FCU_GET_EOUT_RATE:
            fcu_eout_get(&enable, &protocol,
                         &reversal, &tie_low, &fast, &rate);
            fcu_msg->value = rate;
            break;
        case FCU_GET_DEBUG_EOUT:
            fcu_msg->value = (uint64)((fcu_status_get() >> 4) & 0x1U);
            break;
        case FCU_GET_DEBUG_RESET:
            fcu_msg->value = (uint64)((fcu_status_get() >> 3) & 0x1U);
            break;
        case FCU_GET_DEBUG_NMI:
            fcu_msg->value = (uint64)((fcu_status_get() >> 2) & 0x1U);
            break;
        case FCU_GET_DEBUG_INTR:
            fcu_msg->value = (uint64)((fcu_status_get() >> 1) & 0x1U);
            break;
        case FCU_GET_DEBUG_TRICK_FROM_ALARM:
            fcu_msg->value = (uint64)((fcu_status_get()) & 0x1U);
            break;
        default:
            ret = -1;
            break;
    }
    return ret;
}

const char *fcu_get_fault_name(uint32 index)
{
    uint32 i;
    for (i = 0; i < Fcu_MainConfigCount; i++) {
        if (index == Fcu_MainConfigType[i].u16ChannelId) {
            return Fcu_MainConfigType[i].pName;
        }
    }

    for (i = 0; i < Fcu_SafetyConfigCount; i++) {
        if (index == Fcu_SafetyConfigType[i].u16ChannelId) {
            return Fcu_SafetyConfigType[i].pName;
        }
    }

    return NULL_PTR;
}

int fcu_get_fault_index_by_name(char *name)
{
    uint32 i = 0;

    for (i = 0; i < Fcu_MainConfigCount; i++) {
        if (strcmp(Fcu_MainConfigType[i].pName, name) == 0) {
            return (int)Fcu_MainConfigType[i].u16ChannelId;
        }
    }

    for (i = 0; i < Fcu_SafetyConfigCount; i++) {
        if (strcmp(Fcu_SafetyConfigType[i].pName, name) == 0) {
            return (int)Fcu_SafetyConfigType[i].u16ChannelId;
        }
    }

    return -1;
}

static void fcu_rpmsg_handler(struct fcu_virt_msg *fcu_msg)
{
    int ret = 0;
    printf("fcu get rpmsg cmd: %d hwcode: %d - %s\n",
           fcu_msg->cmd, fcu_msg->hw_code, fcu_get_fault_name(fcu_msg->hw_code));

    if (fcu_msg->cmd == HANDSHAKE) {
        //fcu_hal.main_rpmsg_addr = SampleEpt_FCU_ID;
        printf("fcu handshake ok!\n");
    } else if (fcu_msg->cmd >= FAULT_SET_REQ && fcu_msg->cmd <= FAULT_SET_ALARM) {
        ret = fcu_rpmsg_fault_set_handler(fcu_msg);
    } else if (fcu_msg->cmd >= FCU_SET_TRANS_LOCK && fcu_msg->cmd <= FCU_SET_EOUT_RATE) {
        ret = fcu_rpmsg_fcu_set_handler(fcu_msg);
    } else if (fcu_msg->cmd >= FAULT_GET_MASK && fcu_msg->cmd <= FAULT_GET_STATUS) {
        ret = fcu_rpmsg_fault_get_handler(fcu_msg);
        if (ret ==  0) {
            ret = fcu_virt_send_rpmsg(&fcu_hal, fcu_msg->cmd, fcu_msg->hw_code, fcu_msg->value);
        }
    } else if (fcu_msg->cmd >= FCU_GET_CONFIG_MODE && fcu_msg->cmd <= FCU_GET_DEBUG_TRICK_FROM_ALARM) {
        ret = fcu_rpmsg_fcu_get_handler(fcu_msg);
        if (ret ==  0) {
            ret = fcu_virt_send_rpmsg(&fcu_hal, fcu_msg->cmd, fcu_msg->hw_code, fcu_msg->value);
        }
    } else {
        ret = -1;
    }

    if (ret != 0)
        printf("fcu hal recv unknow cmd: 0x%x !\n", fcu_msg->cmd);
}

/**
* @brief   This function handles FCU rpmsg messages.
* @details This function reads the fcu message and processes it
*          driver:
*          - Read FCU rpmsg messages.
*          - Check FCU messages.
*          - Processing fcu messages
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*/
sint32 Fcu_RpmsgProcess(void)
{
    struct fcu_virt_msg fcu_msg_buf;
    struct fcu_virt_msg *fcu_msg = &fcu_msg_buf;
    int RxGetLen = 0;
    uint64 timeout = fcu_get_time() + 5U;
    uint64 cur_time = 0;

    if (LINK_UP != IpcEptLinkStatusCheck((int)SampleEpt_FCU_ID)) {
        return CDD_IPC_NOT_READY;
    }

    do {
        RxGetLen = IpcReadData((int)SampleEpt_FCU_ID, (char *)fcu_msg, (int)sizeof(struct fcu_virt_msg));
        if (RxGetLen > 0) {
            if (RxGetLen  != (int)sizeof(*fcu_msg)) {
                printf("fcu get rpmsg len error,0x%x\n", RxGetLen);
                return CDD_IPC_NOT_OK;
            }
            fcu_rpmsg_handler(fcu_msg);
        }
        cur_time = fcu_get_time();
    } while ((RxGetLen > 0) && (cur_time < timeout));

    return CDD_IPC_OK;
}

/**
 * @brief Checks the process of FCU (Flight Control Unit) faults and handles timeout conditions.
 *
 * This function iterates through all FCUs to check if any fault has occurred. If a fault is detected,
 * it retrieves the current time and compares it with the fault's timestamp plus a predefined timeout
 * period. If the current time exceeds this threshold, a timeout message is printed indicating the
 * specific FCU and the fault name.
 *
 * @param None
 *
 * @return None
 *
 * @note This function assumes that `fcu_hal.fcu_fault` is an array of structures containing fault
 *       information, and `fcu_get_time()` and `fcu_get_fault_name()` are helper functions to retrieve
 *       the current time and fault name, respectively.
 *
 * @warning Ensure that `NR_FCUS`, `FCU_FAULT_TIMEOUT_MS`, and the `fcu_hal` structure are properly
 *          defined and initialized before calling this function.
 */
void Fcu_CheckProcess(void)
{
    uint64 cur_time = 0;
    uint32 i = 0;
    for (i = 0; i < NR_FCUS; i++) {
        if (fcu_hal.fcu_fault[i].happened != 0U) {
            cur_time = fcu_get_time();
            if (cur_time > (fcu_hal.fcu_fault[i].u64TimeMs + FCU_FAULT_TIMEOUT_MS)) {
                fcu_hal.fcu_fault[i].happened = 0;
                fcu_fault_set_disable(i, 0);
                Fcu_Stl_Timeout(1);
                printf("fcu handler timeout hwcode: %d - %s\n", i, fcu_get_fault_name(i));
            } else {
                Fcu_Stl_Timeout(0);

            }
        }
    }
}

#if ALL_FAULT_ENABLE != STD_ON
static sint32 fcu_default_handler(uint32 hw_code, void *pdata)
{
    printf("fcu hw_code %d is default handler\n", hw_code);
    return 0;
}
#endif

void Fcu_FaultForwardEnable(unsigned int i, int enable)
{
    fcu_hal.fcu_fault[i].forward = (uint32)enable;
}

static void fcu_fault_all_enable(void)
{
    uint32 ignore_fault[] = {
        0,  // fault_cpu_sys_core0_err
        1,  // fault_cpu_sys_core0_fault
        2,  // fault_cpu_sys_core1_err
        3,  // fault_cpu_sys_core1_fault
        4,  // fault_cpu_sys_core2_err
        5,  // fault_cpu_sys_core2_fault
        6,  // fault_cpu_sys_core3_err
        7,  // fault_cpu_sys_core3_fault
        8,  // fault_cpu_sys_cluster_err
        9,  // fault_cpu_sys_cluster_fault
        20, // fault_main_ext_0
        21, // fault_main_ext_1
        22, // fault_main_ext_2
        23, // fault_main_ext_3
        24, // fault_main_ext_4
        25, // fault_main_ext_5
        26, // fault_main_ext_6
        27, // fault_main_ext_7
        49, // fault_flash_sys_emmc
        62, // fault_main_top_pll_lose_lock
        104, // fault_safety_island_fcu_cfg_timeout
	999, // Array placeholder
    };

    printf("fcu enable all\n");
    for (uint32 i = 0; i < NR_FCUS; i++) {
        uint32 j = 0;
        for (j = 0; j < ARRAY_SIZE(ignore_fault); j++) {
            if (i == ignore_fault[j])
                break;
        }
	if (j < ARRAY_SIZE(ignore_fault))
        	if (i == ignore_fault[j])
            		continue;
#if ALL_FAULT_ENABLE == STD_ON
        Fcu_RequestChannel(i, fcu_forward_handler, NULL_PTR);
        Fcu_FaultForwardEnable(i, 1);
#else
        Fcu_RequestChannel(i, fcu_default_handler, NULL_PTR);
#endif
    }
}

/**
* @brief   This function initializes the FCU.
* @details This function initializes the virtual FCU
*          driver:
*          - Init FCU IPC
*          - Init Hardware FCU
*          - Config all fault
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*/
uint32 Fcu_VirtInit(void)
{
    uint32 i;
    ax_memset(&fcu_hal, 0, sizeof(struct fcu_virt_t));

    fcu_init();
    for (i = 0; i < Fcu_MainConfigCount; i++) {
        fcu_fault_set_ncf(Fcu_MainConfigType[i].u16ChannelId, Fcu_MainConfigType[i].u8AlarmEnable);
        fcu_fault_set_eout(Fcu_MainConfigType[i].u16ChannelId, Fcu_MainConfigType[i].u8EoutEnable);
        fcu_fault_set_rst(Fcu_MainConfigType[i].u16ChannelId, Fcu_MainConfigType[i].u8ResetEnable);
        fcu_fault_set_nmi(Fcu_MainConfigType[i].u16ChannelId, Fcu_MainConfigType[i].u8NmiEnable);
    }

    for (i = 0; i < Fcu_SafetyConfigCount; i++) {
        fcu_fault_set_ncf(Fcu_SafetyConfigType[i].u16ChannelId, Fcu_SafetyConfigType[i].u8AlarmEnable);
        fcu_fault_set_eout(Fcu_SafetyConfigType[i].u16ChannelId, Fcu_SafetyConfigType[i].u8EoutEnable);
        fcu_fault_set_rst(Fcu_SafetyConfigType[i].u16ChannelId, Fcu_SafetyConfigType[i].u8ResetEnable);
        fcu_fault_set_nmi(Fcu_SafetyConfigType[i].u16ChannelId, Fcu_SafetyConfigType[i].u8NmiEnable);
    }
    fcu_fault_all_enable();

    return 0;
}


#define FCU_STOP_SEC_CODE
/**
* @violates @ref FCU_C_REF_1 Violates MISRA 2004 Advisory Rule 19.1, Only preprocessor statements
*                and comments before "#include"
* @violates @ref FCU_C_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
*                MemMap.h
*/
#include "Fcu_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */

