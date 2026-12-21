/**
*   @file   ClkMnr.h
*   @implements ClkMnr.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR ClkMnr - contains the data exported by the watchodg module
*   @details Contains the information that will be exported by the module, as requested by Autosar.
*
*   @addtogroup  ClkMnr
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : ClkMnr
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef CLKMNR_H
#define CLKMNR_H


#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           ClkMnr.h
*/
#include "Mcal.h"
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
typedef sint32 (*ClkMnr_HandlerPtrType) (uint32 HwCode, void *Data);

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/* Allocate defined section for ClkMnr code */
#define CLKMNR_START_SEC_CODE
/**
* @violates @ref ClkMnr_H_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
* MemMap.h
*/
#include "ClkMnr_MemMap.h"

void ClkMnr_Enable(uint32 enable);

/**
* @brief   This function initializes the clock monitor.
*
* @return        void
*/
void ClkMnr_Init(void);

/**
* @brief   This function configures the monitored clock frequency.
*
* @param[in] HwCode Number of Monitor clock frequency.
*
* @return   void
*
*/
void ClkMnr_ConfigRate(uint32 Rate);

/**
* @brief   This function configures the monitored clock source.
*
* @param[in] HwCode Number of Monitor clock source.
*
* @return   void
*
*/
void ClkMnr_ConfigSource(uint32 Sel);

void ClkMnrErrorReport(void);
void ClkMnr_Suspend(void);
void ClkMnr_Resume(void);

#define CLKMNR_STOP_SEC_CODE
/**
* @violates @ref ClkMnr_H_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
* MemMap.h
*/
#include "ClkMnr_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* CLKMNR_H*/
