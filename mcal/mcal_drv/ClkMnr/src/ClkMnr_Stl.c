/**
*   @file    CDD_ClkMnr.c
*   @version 1.0.0
*
*   @brief   AUTOSAR ClkMnr - High level part of ClkMnr driver.
*   @details This file contains the functions defined by AutoSAR.
*
*   @addtogroup CLKMNR
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 CDD
*   Platform             : M57
*   Peripheral           : CLKMNR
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
#include <stdint.h>
#ifdef PRODUCT_AUTOSAR
#include <Mcal.h>
#include "Reg_eSys_Common.h"
#include "StdRegMacros.h"
#include "Reg_eSys.h"
#include "Spinlock.h"
#include "McalLib.h"
#include "ClkMnr.h"
#else
#include "printf.h"
#endif
#include "Diag.h"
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

#define CLKMNR_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref CLKMNR_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref CLKMNR_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "ClkMnr_MemMap.h"

#define CLKMNR_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref CLKMNR_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref CLKMNR_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "ClkMnr_MemMap.h"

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

#define CLKMNR_START_SEC_CODE
/**
* @violates @ref CLKMNR_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref CLKMNR_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "ClkMnr_MemMap.h"

#define CLKMNR_STOP_SEC_CODE
/**
* @violates @ref CLKMNR_C_REF_1 Violates MISRA 2004 Advisory Rule 19.1, Only preprocessor statements
*                and comments before "#include"
* @violates @ref CLKMNR_C_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
*                MemMap.h
*/
#include "ClkMnr_MemMap.h"

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/

#define CLKMNR_START_SEC_CODE
/**
* @violates @ref CLKMNR_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref CLKMNR_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "ClkMnr_MemMap.h"

void ClkMnrErrorReport(void)
{
    DIAG_ERROR(rate_err, DIAG_MID_SAFETY_CLK_MONITOR, DIAG_EID_CLKMNR_RATE_ERROR, 0);

    (void)Diag_SendError(&rate_err);
}

#define CLKMNR_STOP_SEC_CODE
/**
* @violates @ref CLKMNR_C_REF_1 Violates MISRA 2004 Advisory Rule 19.1, Only preprocessor statements
*                and comments before "#include"
* @violates @ref CLKMNR_C_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
*                MemMap.h
*/
#include "ClkMnr_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */

