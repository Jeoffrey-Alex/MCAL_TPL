/*PRQA S 1020 EOF */
/**
*   @file    CDD_Diag.c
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
#include "Diag_Cfg.h"
#include "Diag_Ipc.h"
#include "Diag.h"
#ifdef PRODUCT_AUTOSAR
#include "SchM_Diag.h"
#include "McalLib.h"
#include "Reg_eSys_Mcu.h"
#include "StdRegMacros.h"
#else
#include "timer.h"
#include "printf.h"
#undef err
#endif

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

/*==================================================================================================
                                       GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

static sint32 Diag_CoreSTLCallbacke(void *pData);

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

uint64 Diag_get_time(void)  /*PRQA S 3408 */
{
#ifdef PRODUCT_AUTOSAR
    return (uint64)Mcal_GetCurrTime(TIME_USEC) * USEC_PER_NSEC;
#else
    return (uint64)getCurrTime(USEC) * USEC_PER_NSEC;
#endif
}


Std_ReturnType Diag_SendErrorType(Diag_ErrorType *error_info);

/* =============================================== Diag Error Collects ============================================= */

/**
* @brief   This function initializes the DIAG module.
* @details This function performs software initialization of DIAG
*          driver:
*          - Initializes Diag core data
*          - Initializes rbuffer
*
* @return  void
* @api
*/
void Diag_Init(void)
{
    int i = 0, j = 0;

    Diag_core.u32CycleEnable = 0;
    Diag_core.u32DetectionEnable = 1;
    Diag_core.Module = NULL_PTR;
    Diag_core.Stage = DIAG_STAGE_BOOT;
    Spinlock_Init(&Diag_core.FreeLock);
    Spinlock_Init(&Diag_core.CheckLock);
    List_Init(&Diag_core.CheckList);
    List_Init(&Diag_core.FreeList);
    for (i = 0; i < (int)DIAG_ERR_PRIO_MAX; i++) {
        List_Init(&Diag_core.SendList[i]);
        Spinlock_Lock(&Diag_core.FreeLock);
        for (j = 0; j < DIAG_RB_BUFFER_LEN; j++) {
            List_Add(&Diag_core.ErrorBuffer[i][j].Node, &Diag_core.FreeList);
        }
        Spinlock_Unlock(&Diag_core.FreeLock);
    }
    Diag_E2EInitial(); /*PRQA S 3200 */
    Diag_Register(Diag_ModuleMgtArray, Diag_ModuleCount);
}

/**
* @brief   This function register module and error info to DIAG module.
* @details This function performs software initialization of DIAG
*          driver:
*          - Initializes Diag core module and error info
*
* @param[in] pModuleMgtArray Pointer to module desc array.
* @param[in] u32ModuleCount  Number of elements in the module array.
*
* @return        void
*
*/
void Diag_Register(Diag_ModuleMgtType *pModuleMgtArray, uint32 u32ModuleCount)
{
    uint32 i, j;
    Diag_ModuleMgtType *pModule;
    Diag_ErrorMgtType *pError;

    Diag_core.Module = pModuleMgtArray;
    Diag_core.u32ModuleCnt = u32ModuleCount;
    for (i = 0; i < Diag_core.u32ModuleCnt; i++) {
        pModule = &Diag_core.Module[i];
        pModule->pDiagCore = &Diag_core;
        for (j = 0; j < pModule->u32ErrorCnt; j++) {
            pError = &pModule->Error[j];
            pError->pModuleMgt = pModule;
        }
    }
}

/**
 * @brief Looks up a diagnostic module by its ID.
 *
 * This function searches through the list of diagnostic modules managed by the Diag_core structure
 * to find a module with the specified ID. If a module with the matching ID is found, a pointer to
 * that module is returned. If no module is found, a NULL pointer is returned.
 *
 * @param u8ModuleId The ID of the module to look up. This is an 8-bit unsigned integer.
 *
 * @return Diag_ModuleMgtType* A pointer to the found module, or NULL_PTR if no module with the
 *         specified ID is found.
 *
 * @note The function assumes that the Diag_core structure and its Module array are properly
 *       initialized and contain valid data.
 */
Diag_ModuleMgtType *Diag_LookupModule(uint8 u8ModuleId)
{
    uint32 i = 0;
    Diag_ModuleMgtType *module = NULL_PTR;
    for (i = 0; i < Diag_core.u32ModuleCnt; i++) {
        if (Diag_core.Module[i].u8ModuleId == u8ModuleId) {
            module = &Diag_core.Module[i];
            break;
        }
    }

    return module;
}

Diag_ErrorMgtType *Diag_LookupError(uint8 u8ModuleId, uint16 u16ErrorId)
{
    uint32 i = 0;
    Diag_ErrorMgtType *error = NULL_PTR;
    Diag_ModuleMgtType *module = Diag_LookupModule(u8ModuleId);

    if (module == NULL_PTR)
        return error;

    for (i = 0; i < module->u32ErrorCnt; i++) {
        if (module->Error[i].Handle.u16ErrorId == u16ErrorId) {
            error = &module->Error[i];
            break;
        }
    }

    return error;
}

static int Diag_CheckHandleConfig(Diag_ErrorMgtType *error_mgt)
{
    int ret = 0;
    uint32_t handle_config = error_mgt->Handle.u32HandleConfig;
    uint32_t check_config = handle_config >> 1;
    DIAG_ERROR(bit_flip, DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_DIAG_CORE_BIT_FLIP, 0);

    while (handle_config != 0U) {
        if ((handle_config & 0x1U) != (check_config & 0x1U))
            ret = 1;
        if (ret != 0 || Diag_ShouldInjection(&bit_flip) == TRUE) { /*PRQA S 3415 */
            (void)Diag_SendError(&bit_flip);
            printf("module%d(%s) error%d(%s), handle_config error: 0x%x.\n",
                   error_mgt->pModuleMgt->u8ModuleId, error_mgt->pModuleMgt->pName,
                   error_mgt->Handle.u16ErrorId, error_mgt->Handle.pName,
                   error_mgt->Handle.u32HandleConfig);
            break;
        }
        handle_config = handle_config >> 2;
        check_config = handle_config >> 1;
    }

    return ret;
}

static Std_ReturnType Diag_ReportError(void)
{
    int i = 0;
    Diag_ErrorType *error = NULL_PTR;
#if (DIAG_DEBUG == STD_ON)
    Std_ReturnType ret = 0;
#endif
    Diag_ErrorMgtType *error_mgt = NULL_PTR;
    struct diag_error_data msg;
    for (i = 0; i < (int)DIAG_ERR_PRIO_MAX; i++) {
        Spinlock_Lock(&Diag_core.SendLock[i]);
        while(List_Empty(&Diag_core.SendList[i]) == FALSE) {
            error = LIST_FIRST_ENTRY(&Diag_core.SendList[i], Diag_ErrorType, Node); /*PRQA S 2810,3432 */
            List_Del(&error->Node);
            Spinlock_Unlock(&Diag_core.SendLock[i]);
            if (error->ErrorInfo.IsForward == 0U) {
                error_mgt = Diag_LookupError(error->ErrorInfo.u8ModuleId, error->ErrorInfo.u16ErrorId);
#if (DIAG_DEBUG == STD_ON)
                printf("report error Module: %d(%s) Error: %d(%s), ret: %d\n",
                       error_mgt->pModuleMgt->u8ModuleId, error_mgt->pModuleMgt->pName,
                       error_mgt->Handle.u16ErrorId, error_mgt->Handle.pName, ret);
#endif
                if (Diag_CheckHandleConfig(error_mgt) == 0) {
                    if ((((error_mgt->Handle.u32HandleConfig & DIAG_REPORT_APP_FLAG) >> DIAG_REPORT_APP_SHIFT) ) == HANDLE_FLAG) {  /*PRQA S 2985 */
                        Diag_core.Diag_pfNotification(error);
                    }
                    if ((((error_mgt->Handle.u32HandleConfig & DIAG_FORWARD_FLAG) >> DIAG_FORWARD_SHIFT)) == HANDLE_FLAG) {
                        ax_memcpy(&msg.err, &error->ErrorInfo, sizeof(error->ErrorInfo));
                        ax_memcpy(&msg.name, error_mgt->Handle.pName, sizeof(msg.name));
                        (void)Diag_SendRpmsg(DIAG_SEND_ERROR, &msg, sizeof(msg));
                    }
                    if (((error_mgt->Handle.u32HandleConfig & DIAG_RESET_FLAG) >> DIAG_RESET_SHIFT) == HANDLE_FLAG) {
                        // TODO: reset
                    }
                }
            } else {
                Diag_core.Diag_pfNotification(error);
            }
            Spinlock_Lock(&Diag_core.FreeLock);
            List_Add(&error->Node, &Diag_core.FreeList);
            Spinlock_Unlock(&Diag_core.FreeLock);
            Spinlock_Lock(&Diag_core.SendLock[i]);
        }
        Spinlock_Unlock(&Diag_core.SendLock[i]);
    }
    return E_OK;
}

Std_ReturnType Diag_SendErrorType(Diag_ErrorType *error_info)
{
    Diag_ErrorType *error, *tmp;

    Spinlock_Lock(&Diag_core.FreeLock);
    if (List_Empty(&Diag_core.FreeList) == TRUE) {
        Spinlock_Unlock(&Diag_core.FreeLock);
#if (DIAG_DEBUG == STD_ON)
        printf("Free list Not Enough Space %d.\n", __LINE__);
#endif
        return E_NOT_OK;
    }
    LIST_FOR_EACH_ENTRY_SAFE(error, tmp, &Diag_core.FreeList, Diag_ErrorType, Node) { /*PRQA S 3432,2983,2810 */
        List_Del(&error->Node);
        break;
    }
    Spinlock_Unlock(&Diag_core.FreeLock);

    ax_memcpy(error, error_info, sizeof(*error_info));

    Spinlock_Lock(&Diag_core.SendLock[error_info->ErrorInfo.Prio]);
    List_Add(&error->Node, &Diag_core.SendList[error_info->ErrorInfo.Prio]);
    Spinlock_Unlock(&Diag_core.SendLock[error_info->ErrorInfo.Prio]);

    return Diag_ReportError();
}

static Std_ReturnType Diag_UpdateErrorMgt(Diag_ErrorType *error, Diag_ErrorMgtType *error_mgt)
{
    Diag_ErrorAttributesType *attr = &error_mgt->Handle;
    Std_ReturnType ret = E_NOT_OK;
    sint32 val = 0;

    error_mgt->Status = error->ErrorInfo.Status;
    error_mgt->u64LastTime = error->ErrorInfo.u64Time;
    val = error->ErrorInfo.Status != DIAG_ERR_STATUS_RESUME ? 1 : -1;
    Atomic_Add(&error_mgt->ContinuCnt, val);
    if (Atomic_Get(&error_mgt->ContinuCnt) < 0) {
        Atomic_Set(&error_mgt->ContinuCnt, 0);
    }

    if (Atomic_Get(&error_mgt->DebounceCnt) == 0) {
        error_mgt->u32Payload = error->ErrorInfo.u32LastPayload;
    }
    val = Atomic_AddReturn(&error_mgt->DebounceCnt, val);
    if (val >= (sint32)attr->u16HappenDebounceTimes) {
        Atomic_Set(&error_mgt->DebounceCnt, 0);
        error->ErrorInfo.u32FirstPayload = error_mgt->u32Payload;
        ret = E_OK;
    } else if (val <= (~attr->u16ResumeDebounceTimes + 1)) { /*PRQA S 1822, 1860 */
        Atomic_Set(&error_mgt->DebounceCnt, 0);
        error->ErrorInfo.u32FirstPayload = error_mgt->u32Payload;
        ret = E_OK;
    }

    return ret;
}

static Std_ReturnType Diag_DebounceCheck(Diag_ErrorType *error, Diag_ErrorMgtType *error_mgt, DebounceTime *time_info)
{
    uint64 delta = 0;
    uint32 times = 0;
    Std_ReturnType ret = E_NOT_OK;

    error->ErrorInfo.u64Time = Diag_get_time();
    delta = (error->ErrorInfo.u64Time - error_mgt->u64LastTime) / NSEC_PER_MSEC;

    if (time_info->u32MaxSendMs == 0U) {
        ret = Diag_UpdateErrorMgt(error, error_mgt);
    }
    // Error clearing takes time. If it is less than min_snd_ms,
    // it is considered to be the same error as the previous one.
    else if (delta < (uint64)time_info->u32MinSendMs) {
        return ret;
    }
    // If the interval is less than max_snd_ms
    else if (delta <= (uint64)time_info->u32MaxSendMs) {
        if (error_mgt->Status != error->ErrorInfo.Status) {
            ret = Diag_UpdateErrorMgt(error, error_mgt);
        }
    }
    // The interval is less than twice max_snd_ms when two errors occur in succession.
    else if (delta < ((uint64)time_info->u32MaxSendMs * 2U)) {
        ret = Diag_UpdateErrorMgt(error, error_mgt);
    }
    // More than twice the time indicates that at least one detection period was normal
    else {
        times = (uint32)((delta - time_info->u32MaxSendMs) / ((uint64)time_info->u32MaxSendMs));
        Atomic_Set(&error_mgt->ContinuCnt, 0);
        if ((uint32)Atomic_Get(&error_mgt->DebounceCnt) <= times) {
            Atomic_Set(&error_mgt->DebounceCnt, 0);
        } else {
            Atomic_Sub(&error_mgt->DebounceCnt, (int)times);
        }
        ret = Diag_UpdateErrorMgt(error, error_mgt);
    }

    return ret;

}

static Std_ReturnType Diag_AvailableCheck(Diag_ErrorType *error, Diag_ErrorMgtType *error_mgt)
{
    Diag_ErrorAttributesType *handle = &error_mgt->Handle;
    Std_ReturnType ret = E_NOT_OK;

    if (handle->bEnable == FALSE) {
        return ret;
    }

    if (error->ErrorInfo.Status == DIAG_ERR_STATUS_RESUME) {
        ret = Diag_DebounceCheck(error, error_mgt, &handle->ResumeTime);
    } else {
        ret = Diag_DebounceCheck(error, error_mgt, &handle->HappenTime);
    }

    return ret;
}

static Diag_ErrorPrioType Diag_ErrorPrioUp(Diag_ErrorType *error, Diag_ErrorMgtType *error_mgt)
{
    Diag_ErrorAttributesType *attr = &error_mgt->Handle;
    uint32 number = (uint32)Atomic_Get(&error_mgt->ContinuCnt);

    if (attr->u16Threshold == 0U || error->ErrorInfo.Status == DIAG_ERR_STATUS_RESUME) {
        return attr->Prio;
    }
    if (number >= attr->u16Threshold * ((uint32)attr->Prio - (uint32)DIAG_ERR_PRIO_0)) { /*PRQA S 2985 */
        attr->Prio = DIAG_ERR_PRIO_0;
        Atomic_Set(&error_mgt->ContinuCnt, 0);
    } else if (number >= attr->u16Threshold) {
        attr->Prio = (Diag_ErrorPrioType)((uint32)attr->Prio - number / (uint32)attr->u16Threshold);
        Atomic_Set(&error_mgt->ContinuCnt, 0);
    }

    return attr->Prio;
}

/**
* @brief   This function collects the errort.
* @details This function collects the error and debounces it.
*
* @param[in] error_info of erro ifno, Include Module id, error id,
*            error private data.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_SendError(Diag_ErrorType *error)
{
    Diag_ErrorMgtType *error_mgt = Diag_LookupError(error->ErrorInfo.u8ModuleId, error->ErrorInfo.u16ErrorId);
    Diag_ModuleMgtType *module = NULL_PTR;
    Std_ReturnType ret;

    if (error_mgt == NULL_PTR) {
#if (DIAG_DEBUG == STD_ON)
        printf("Diag Not found ModuleId: %d ErrorId: %d, line: %d\n", error->ErrorInfo.u8ModuleId, error->ErrorInfo.u16ErrorId, __LINE__);
#endif
        return E_NOT_OK;
    }

    ret = Diag_AvailableCheck(error, error_mgt);
    error->ErrorInfo.Prio = Diag_ErrorPrioUp(error, error_mgt);
    if (ret != E_OK)
        return E_OK;

    module = Diag_LookupModule(error->ErrorInfo.u8ModuleId);

    if (error_mgt->Handle.pErrorHandleCb != NULL_PTR) {
        error_mgt->Handle.pErrorHandleCb(error_mgt->Handle.pHandleData);
    };

    error->ErrorInfo.Prio = error_mgt->Handle.Prio;
    if (DIAG_STAGE_UNKNOW == error->ErrorInfo.Stage) {
        error->ErrorInfo.Stage = Diag_core.Stage;
    }
    if (DIAG_STAGE_BOOT == error->ErrorInfo.Stage) {
        module->u32BootErrorCount++;
        module->pDiagCore->u32BootErrorCount++;
    }
    error_mgt->u32Number++;
    (void)Diag_SendErrorType(error);
    return E_OK;
}

/**
* @brief   This function returns whether the error needs to be injected.
*
* @param[in] error_info of Module id and Error id.
*
* @return        boolean
* @retval        TRUE is need inject error.
* @retval        FALSE is not need inject error.
*
*/
boolean Diag_ShouldInjection(Diag_ErrorType *error_info)
{
    Diag_ErrorMgtType *error_mgt = Diag_LookupError(error_info->ErrorInfo.u8ModuleId, error_info->ErrorInfo.u16ErrorId);
    if (error_mgt == NULL_PTR) {
#if (DIAG_DEBUG == STD_ON)
        printf("Diag Not found ModuleId: %d ErrorId: %d, line: %d\n", error_info->ErrorInfo.u8ModuleId, error_info->ErrorInfo.u16ErrorId, __LINE__);
#endif
        return FALSE;
    }

    if (Atomic_Get(&error_mgt->InjectTimes) == 0) {
        return FALSE;
    }

    if (Atomic_Get(&error_mgt->InjectTimes) != -1) {
        (void)ATOMIC_DEC_NOT_ZERO(&error_mgt->InjectTimes);
    }
    return TRUE;
}

/**
* @brief   This function sets the number of error injections.
*
* @param[in] u8ModuleId Number of Module id.
* @param[in] u16ErrorId Number of error id.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_SetInjection(uint8 u8ModuleId, uint16 u16ErrorId, sint32 times)
{
    Diag_ErrorMgtType *error_mgt = Diag_LookupError(u8ModuleId, u16ErrorId);
    if (error_mgt == NULL_PTR) {
#if (DIAG_DEBUG == STD_ON)
        printf("Diag Not found ModuleId: %d ErrorId: %d, line: %d\n", u8ModuleId, u16ErrorId, __LINE__);
#endif
        return E_NOT_OK;
    }

    Atomic_Set(&error_mgt->InjectTimes, times);
    return E_OK;
}

/**
* @brief   This function adds a processing function for the specified error.
*
* @param[in] u8ModuleId Number of Module id.
* @param[in] u16ErrorId Number of error id.
* @param[in] cb of callback.
* @param[in] data of error private data, passed in when calling callback.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_AddErrorCallback(uint8 u8ModuleId, uint16 u16ErrorId, pDiag_CallbackType cb, void *data)
{
    Diag_ErrorMgtType *error_mgt = Diag_LookupError(u8ModuleId, u16ErrorId);

    if (error_mgt == NULL_PTR) {
#if (DIAG_DEBUG == STD_ON)
        printf("Diag Not found ModuleId: %d ErrorId: %d, line: %d\n", u8ModuleId, u16ErrorId, __LINE__);
#endif
        return E_NOT_OK;
    }

    error_mgt->Handle.pHandleData = data;
    error_mgt->Handle.pErrorHandleCb = cb;
    return E_OK;
}


/* ================================ Cycle Function ======================= */

/**
* @brief   This function adds a cycle function for the specified module.
*
* @param[in] u8ModuleId Number of Module id.
* @param[in] cb of callback.
* @param[in] data of error private data, passed in when calling callback.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_AddModuleCycleCallback(uint8 u8ModuleId, pDiag_CallbackType cb, void *data)
{
    Diag_ModuleMgtType *module_mgt = Diag_LookupModule(u8ModuleId);

    if (module_mgt == NULL_PTR) {
#if (DIAG_DEBUG == STD_ON)
        printf("Diag Not found ModuleId: %d, line: %d\n", u8ModuleId, __LINE__);
#endif
        return E_NOT_OK;
    }

    module_mgt->pCycleData = data;
    module_mgt->pCycleFunction = cb;

    return E_OK;
}


/**
* @brief   This function starts the module cycle check.
*
* @return        Error void
*
*/
void Diag_CycleTask(void)
{
    uint32 send_times, i = 0;
    sint32 ret;
    Diag_ModuleMgtType *module = NULL_PTR;
    DIAG_ERROR(cycle_schedle, DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_CYCLE_SCHEDULE, 0);
    uint64 delta, current_time;

    if (Diag_core.u32CycleEnable == 0U) {
        (void)Diag_AddModuleCycleCallback(DIAG_MID_DIAG_FRAMEWORK, Diag_CoreSTLCallbacke, &Diag_core);
        Diag_core.Stage = DIAG_STAGE_RUNTIME;

        for (i = 0; i < Diag_core.u32ModuleCnt; i++) {
            if (Diag_core.Module[i].u32CycleEnable != 0U) {
                module = &Diag_core.Module[i];
                module->u64LastTime = Diag_get_time();
            }
        }
        Diag_core.u32CycleEnable = 1;
    }
    send_times = 0;
    for (i = 0; i < Diag_core.u32ModuleCnt; i++) {
        if (Diag_core.Module[i].u32CycleEnable != 0U
            && Diag_core.u32CycleEnable != 0U
            && Diag_core.Module[i].pCycleFunction != NULL_PTR) {
            module = &Diag_core.Module[i];
            current_time = Diag_get_time();
            if ((current_time - module->u64LastTime) < (uint64)(module->u32CycleJiffies * NSEC_PER_MSEC * CYCLE_TIMES)) { /*PRQA S 2985 */
                continue;
            }
            delta = ((uint64)Diag_get_time() - (uint64)module->u64LastTime) / NSEC_PER_MSEC;
            module->u64LastTime = Diag_get_time();
            ret = module->pCycleFunction(module->pCycleData);
            if (ret != 0) {
#if (DIAG_DEBUG == STD_ON)
                printf("Module ID: %d(%s) cycle return %d\r\n", module->u8ModuleId, module->pName, ret);
#endif
            }

#if defined(BOARD_HAPS)
            if (delta > (uint64)(CYCLE_CHK_TIMEOUT_MS + module->u32CycleJiffies)) {
#else
            if (delta > (uint64)(CYCLE_CHK_TIMEOUT_MS + module->u32CycleJiffies * CYCLE_TIMES)) { /*PRQA S 2985 */
#endif
                send_times = 1;
                printf("Module ID: %d(%s) delta cyclework overdue for %llums %d\r\n",
                        module->u8ModuleId, module->pName, delta - module->u32CycleJiffies, ret);
            }
        }
    }
    while (send_times != 0U || Diag_ShouldInjection(&cycle_schedle) == TRUE) { /*PRQA S 3415 */
        (void)Diag_SendError(&cycle_schedle);
        if (send_times != 0U) { /*PRQA S 2991,2995 */
            send_times--;
        }
    }
}

#ifndef PRODUCT_AUTOSAR
int Func_Diag_CycleProcess(void *data)
{
    Diag_CycleTask();
    return 0;
}
int Func_Diag_RpmsgProcess(void *data)
{
    Diag_RpmsgProcess();
    return 0;
}
#endif
/**
* @brief   This function adds a shutdown function for the specified module.
*
* @param[in] u8ModuleId Number of Module id.
* @param[in] cb of callback.
* @param[in] data of error private data, passed in when calling callback.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_AddModuleShutdownCallback(uint8 u8ModuleId, pDiag_CallbackType cb, void *data)
{
    Diag_ModuleMgtType *module_mgt = Diag_LookupModule(u8ModuleId);

    if (module_mgt == NULL_PTR) {
#if (DIAG_DEBUG == STD_ON)
        printf("Diag Not found ModuleId: %d, line: %d\n", u8ModuleId, __LINE__);
#endif
        return E_NOT_OK;
    }

    module_mgt->pShutdownData = data;
    module_mgt->pShutdownFunction = cb;

    return E_OK;
}


/**
* @brief   This function starts the module shutdown check.
*
* @return        Error void
*
*/
void Diag_StartShutdownCheck(void)
{
    uint32 i = 0;
    sint32 ret;
    Diag_ModuleMgtType *module = NULL_PTR;

    Diag_core.Stage = DIAG_STAGE_SHUTDOWN;

    for (i = 0; i < Diag_core.u32ModuleCnt; i++) {
        if (Diag_core.Module[i].pShutdownFunction != NULL_PTR) {
            module = &Diag_core.Module[i];
            ret = module->pShutdownFunction(module->pShutdownData);
            if (ret != 0) {
#if (DIAG_DEBUG == STD_ON)
                printf("Module ID: %d(%s) shutdown check return %d\r\n", module->u8ModuleId, module->pName, ret);
#endif
            }
        }
    }
}

/* =============================================== Diag STL ============================================= */

static sint32 Diag_CoreSTLCallbacke(void *pData)
{
    uint32 i = 0, send_times = 0;
    DIAG_ERROR(error_timeout, DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_ERROR_TIMEOUT, 0);
    DIAG_ERROR(heartbeat_timeout, DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_DIAG_SERVER_HEARTBEAT, 0);
    Diag_ErrorType *error, *tmp;
#if (DIAG_DEBUG == STD_ON)
    Diag_ErrorMgtType *error_mgt = NULL_PTR;
#endif

    for (i = 0; i < (uint32)DIAG_ERR_PRIO_MAX; i++) {
        Spinlock_Lock(&Diag_core.SendLock[i]);
        LIST_FOR_EACH_ENTRY_SAFE(error, tmp, &Diag_core.SendList[i], Diag_ErrorType, Node) { /*PRQA S 3432,2983,2810,2471 */
            if ((Diag_get_time() / NSEC_PER_MSEC) > (error->ErrorInfo.u64Time / NSEC_PER_MSEC + ERROR_ACK_TIMEOUT_MS)) {
#if (DIAG_DEBUG == STD_ON)
                error_mgt = Diag_LookupError(error->ErrorInfo.u8ModuleId, error->ErrorInfo.u16ErrorId);
                printf("report error: Module: %d(%s) Error: %s(%s)\n",
                       error_mgt->pModuleMgt->u8ModuleId, error_mgt->pModuleMgt->pName,
                       error_mgt->Handle.u16ErrorId, error_mgt->Handle.pName);
#endif
                send_times++;
            }
        }
        Spinlock_Unlock(&Diag_core.SendLock[i]);
    }
    while (send_times > 0U || Diag_ShouldInjection(&error_timeout) == TRUE) {  /*PRQA S 3415 */
        (void)Diag_SendError(&error_timeout);
        if (send_times != 0U){ /*PRQA S 2991,2995 */
            send_times--;
        }
    }

    if (Diag_core.bHeartbeatEnable == TRUE) {
        struct diag_heartbeat_data heartbeat;
        if ((Diag_core.u64LastHeartbeat + HEARTBEAT_TIMEOUT_MS * NSEC_PER_MSEC) < Diag_get_time()
#ifdef PRODUCT_AUTOSAR
            || REG_READ32(GLB_AON_BOOT_ADDR32()) != 1U
#else
            || !!readl(MAIN_READY) != 1
#endif
            || Diag_ShouldInjection(&heartbeat_timeout) == TRUE) { /*PRQA S 3415 */
            (void)Diag_SendError(&heartbeat_timeout);
        }
        heartbeat.val = Diag_get_time();
        (void)Diag_SendRpmsg(DIAG_HEARTBEAT_TYPE, &heartbeat, sizeof(heartbeat));
    }

    return 0;
}

void Diag_UpdateHeartbeat(void *data)
{
    struct diag_heartbeat_data *heartbeat = (struct diag_heartbeat_data *)data;
    if (heartbeat->respone == 0xdeadbeefU) {
        Diag_core.u64LastHeartbeat = Diag_get_time();
        Diag_core.bHeartbeatEnable = TRUE;
    } else if (heartbeat->respone == 0xdead0000U) {
        Diag_StopHeartbeat();
    }
}

void Diag_StopHeartbeat(void)
{
    Diag_core.bHeartbeatEnable = FALSE;
}

/* =============================================== Diag attr ============================================= */

/**
* @brief   This function gets the error attribute.
*
* @param[in] u8ModuleId Number of Module id.
* @param[in] u16ErrorId Number of error id.
* @param[in] pAttr Error attribute storage descriptor pointer.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_GetErrorAttr(uint8 u8ModuleId, uint16 u16ErrorId,
                                 Diag_ErrorAttributesType *pAttr)
{
    Diag_ErrorMgtType *error_mgt = Diag_LookupError(u8ModuleId, u16ErrorId);

    if (error_mgt == NULL_PTR) {
#if (DIAG_DEBUG == STD_ON)
        printf("Diag Not found ModuleId: %d ErrorId: %d, line: %d\n", u8ModuleId, u16ErrorId, __LINE__);
#endif
        return E_NOT_OK;
    }

    ax_memcpy(pAttr, &error_mgt->Handle, sizeof(*pAttr));

    return E_OK;
}

/**
* @brief   This function sets the error attribute.
*
* @param[in] u8ModuleId Number of Module id.
* @param[in] u16ErrorId Number of error id.
* @param[in] pAttr Error attribute storage descriptor pointer.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_SetErrorAttr(uint8 u8ModuleId, uint16 u16ErrorId,
                                 Diag_ErrorAttributesType *pAttr)
{
    Diag_ErrorMgtType *error_mgt = Diag_LookupError(u8ModuleId, u16ErrorId);

    if (error_mgt == NULL_PTR) {
#if (DIAG_DEBUG == STD_ON)
        printf("Diag Not found ModuleId: %d ErrorId: %d, line: %d\n", u8ModuleId, u16ErrorId, __LINE__);
#endif
        return E_NOT_OK;
    }

    ax_memcpy(&error_mgt->Handle, pAttr, sizeof(*pAttr));

    return E_OK;
}

/**
* @brief   This function gets the module attribute.
*
* @param[in] u8ModuleId Number of Module id.
* @param[in] pAttr module attribute storage descriptor pointer.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_GetModuleAttr(uint8 u8ModuleId,
                                 Diag_ModuleMgtType *pAttr)
{
    Diag_ModuleMgtType *module_mgt = Diag_LookupModule(u8ModuleId);

    if (module_mgt == NULL_PTR) {
#if (DIAG_DEBUG == STD_ON)
        printf("Diag Not found ModuleId: %d , line: %d\n", u8ModuleId, __LINE__);
#endif
        return E_NOT_OK;
    }

    ax_memcpy(pAttr, module_mgt, sizeof(*pAttr));

    return E_OK;
}

/**
* @brief   This function gets the module attribute.
*
* @param[in] u8ModuleId Number of Module id.
* @param[in] pAttr module attribute storage descriptor pointer.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_SetModuleAttr(uint8 u8ModuleId,
                                 Diag_ModuleMgtType *pAttr)
{
    Diag_ModuleMgtType *module_mgt = Diag_LookupModule(u8ModuleId);

    if (module_mgt == NULL_PTR) {
#if (DIAG_DEBUG == STD_ON)
        printf("Diag Not found ModuleId: %d , line: %d\n", u8ModuleId, __LINE__);
#endif
        return E_NOT_OK;
    }

    ax_memcpy(pAttr, module_mgt, sizeof(*pAttr));

    return E_OK;
}

/**
* @brief   This function show the module and error info.
*
* @return        Error void
*
*/
void Diag_ShowError(void)
{
#if (DIAG_DEBUG == STD_ON)
    uint32 i, j;
    Diag_ModuleMgtType *pModule;
    Diag_ErrorAttributesType *pHandle;
    for (i = 0; i < Diag_core.u32ModuleCnt; i++) {
        pModule = &Diag_core.Module[i];
        printf("DomainID: %d, Module ID: %d, name: %s\r\n", pModule->u8DomainId, pModule->u8ModuleId, pModule->pName);
        for (j = 0; j < pModule->u32ErrorCnt; j++) {
            pHandle = &pModule->Error[j].Handle;
            printf("\tError ID: %d, name: %s\r\n", pHandle->u16ErrorId, pHandle->pName);
        }
    }
#endif
}


/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/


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
