/**
*   @file    Diag_Demo.c
*   @implements     Diag_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup DIAG_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : none
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"
#include "Diag.h"
#include "McalLib.h"

/*==================================================================================================
*                                      GLOBAL FUNCTIONS PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANT PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

#define DIAG_START_SEC_CONFIG_DATA_32
/*
* @violates @ref DIAG_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref DIAG_CFG_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Diag_MemMap.h"

uint32 show_flag = 1;
sint32 interrupt_flag = 0;

#define DIAG_STOP_SEC_CONFIG_DATA_32
/*
* @violates @ref DIAG_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref DIAG_CFG_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Diag_MemMap.h"

/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
#define DIAG_START_SEC_CODE
/** @violates @ref Only preprocessor statements and comments before '#include' */
/** @violates @ref MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
#include "Diag_MemMap.h"

static sint32 Diag_ModuleShutdownCallback(void *pData)
{
    Diag_ErrorType *error = (Diag_ErrorType *)pData;

    printf("\nShutdown Test Module: %u\n", error->ErrorInfo.u8ModuleId);

    return 0;
}

static sint32 Diag_ErrorCallback(void *pData)
{
    Diag_ErrorType *error = (Diag_ErrorType *)pData;

    printf("\nError Callbcak Module: %u, Error: %u\n", error->ErrorInfo.u8ModuleId, error->ErrorInfo.u16ErrorId);

    return 0;
}

Std_ReturnType Diag_Cbk_ReportNotification(Diag_ErrorType *error)
{
    Diag_ErrorInfoType *error_info = &error->ErrorInfo;
    interrupt_flag = 1;
    if (show_flag) {
	printf("Get error:\n");
	printf("\tModule: %u, Error: %u\n", error_info->u8ModuleId, error_info->u16ErrorId);
	printf("\tPayload:0x%x - 0x%x\n", error_info->u32FirstPayload, error_info->u32LastPayload);
	printf("\tStatus: %s\n", error_info->Status == 0 ? "unknow" : error_info->Status == 1 ? "happed" : "resume");
	printf("\tPriority:%u\n", error_info->Prio);
	printf("\tStage:%s\n", error_info->Stage == 0 ? "boot" : error_info->Stage == 1 ? "runtime" : "shutdown");
	printf("\tTime:%llu\n", error_info->u64Time);
    }

    return E_OK;
}

/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/

/**
 * @brief       This is Diag demo function.
 * @details     This function is called user application.
 *
 * @param[in]   None.
 * @return      None.
 *
 * */
void Diag_Demo(void)
{
    uint32 time = 0;
    Diag_ErrorAttributesType error_ptr;
    DIAG_ERROR(cycle_err, DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_CYCLE_SCHEDULE, 0x1234);
    DIAG_RESUME_ERROR(cycle_resume, DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_CYCLE_SCHEDULE, 0x4321);
    Diag_ShowError();
    printf("\n======================== Test Send error and report ========================\n");
    interrupt_flag = 0;
    Diag_GetErrorAttr(DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_CYCLE_SCHEDULE, &error_ptr);
    error_ptr.u16HappenDebounceTimes = 0;
    error_ptr.u32MinSendMs = 0;
    error_ptr.u32MaxSendMs = 0;
    Diag_SetErrorAttr(DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_CYCLE_SCHEDULE, &error_ptr);
    Diag_SendError(&cycle_err);
    Diag_SendError(&cycle_resume);
    printf("M57TEST-SAFETY-DIAG-00001 Test %s\n", interrupt_flag == 1 ? "Success" : "Fail");
    printf("\n======================== Test error priority up ========================\n");
    show_flag = 0;
    Diag_SendError(&cycle_err);
    Diag_SendError(&cycle_err);
    Diag_SendError(&cycle_err);
    Diag_SendError(&cycle_err);
    Diag_SendError(&cycle_err);
    show_flag = 1;
    Diag_SendError(&cycle_err);
    printf("\n======================== Test boot/shutdown error ========================\n");
    Diag_AddModuleShutdownCallback(DIAG_MID_DIAG_FRAMEWORK, Diag_ModuleShutdownCallback, &cycle_err);
    Diag_SendError(&cycle_err);
    Diag_StartShutdownCheck();
    Diag_SendError(&cycle_err);
    printf("\n======================== Test error callbcak ========================\n");
    Diag_AddErrorCallback(DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_CYCLE_SCHEDULE, Diag_ErrorCallback, &cycle_err);
    Diag_SendError(&cycle_err);
    printf("\n======================== Test error debounce times ========================\n");
    Diag_GetErrorAttr(DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_CYCLE_SCHEDULE, &error_ptr);
    interrupt_flag = 0;
    error_ptr.u16HappenDebounceTimes = 3;
    error_ptr.u32MinSendMs = 0;
    error_ptr.u32MaxSendMs = 0;
    Diag_SetErrorAttr(DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_CYCLE_SCHEDULE, &error_ptr);
    printf("Send three times and report once, because the number of times sent is equal to DebounceTimes\n");
    Diag_SendError(&cycle_err);
    printf("M57TEST-SAFETY-DIAG-00002 Test %s\n", interrupt_flag == 0 ? "Success" : "Fail");
    interrupt_flag = 0;
    Diag_SendError(&cycle_err);
    Diag_SendError(&cycle_err);
    printf("M57TEST-SAFETY-DIAG-00003 Test %s\n", interrupt_flag == 1 ? "Success" : "Fail");
    printf("\n======================== Test error debounce interval ========================\n");
    Diag_GetErrorAttr(DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_CYCLE_SCHEDULE, &error_ptr);
    error_ptr.u16HappenDebounceTimes = 3;
    error_ptr.u32MinSendMs = 0;
    error_ptr.u32MaxSendMs = 20;
    Diag_SetErrorAttr(DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_CYCLE_SCHEDULE, &error_ptr);
    printf("Sending 6 times in a row is debounced because the sending interval is less than the SendMs\n");
    Diag_SendError(&cycle_err);
    Diag_SendError(&cycle_err);
    Diag_SendError(&cycle_err);
    Diag_SendError(&cycle_err);
    Diag_SendError(&cycle_err);
    Diag_SendError(&cycle_err);
    printf("Reports are sent three times at intervals because the sending interval is met\n");
    Mcal_DelayMs(21);
    Diag_SendError(&cycle_err);
    Mcal_DelayMs(21);
    Diag_SendError(&cycle_err);
    Mcal_DelayMs(21);
    Diag_SendError(&cycle_err);
    error_ptr.u16HappenDebounceTimes = 1;
    error_ptr.u32MinSendMs = 0;
    error_ptr.u32MaxSendMs = 0;
    Diag_SetErrorAttr(DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_CYCLE_SCHEDULE, &error_ptr);
    printf("\n======================== Test error inject and cycle check ========================\n");
    Diag_AddErrorCallback(DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_ERROR_TIMEOUT, Diag_ErrorCallback, &cycle_err);
    Diag_SetInjection(DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_CYCLE_SCHEDULE, 1);
    Diag_SetInjection(DIAG_MID_DIAG_FRAMEWORK, DIAG_EID_ERROR_TIMEOUT, 2);
    show_flag = 0;
    time = Mcal_GetCurrTime(TIME_MSEC);
    while((Mcal_GetCurrTime(TIME_MSEC) - time) < 100) {
	Diag_CycleTask();
    }
}

#define DIAG_STOP_SEC_CODE
/** @violates @ref Only preprocessor statements and comments before '#include' */
/** @violates @ref MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
#include "Diag_MemMap.h"
