/**
*   @file    McalLib_Cfg.h
*   @implements McalLib_Cfg.h_Artifact
*
*   @version 1.0.0
*
*   @brief   McalLib configuration.
*
*   @addtogroup MCAL_LIB_CFG
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : uart/tmr32
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifndef MCAL_LIB_CFG_H
#define MCAL_LIB_CFG_H

#ifdef __cplusplus
extern "C" {
#endif

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Std_Types.h"

/*=================================================================================================
*                              SOURCE FILE VERSION INFORMATION
=================================================================================================*/

#define MCAL_LIB_VENDOR_ID_CFG                   212
/** @violates @ref McalLib_Cfg_H_REF_1 The used compilers use more than 31 chars for identifiers. */
#define MCAL_LIB_AR_RELEASE_MAJOR_VERSION_CFG    4
/** @violates @ref McalLib_Cfg_H_REF_1 The used compilers use more than 31 chars for identifiers. */
#define MCAL_LIB_AR_RELEASE_MINOR_VERSION_CFG    4
/** @violates @ref McalLib_Cfg_H_REF_1 The used compilers use more than 31 chars for identifiers. */
#define MCAL_LIB_AR_RELEASE_REVISION_VERSION_CFG 0
#define MCAL_LIB_SW_MAJOR_VERSION_CFG            1
#define MCAL_LIB_SW_MINOR_VERSION_CFG            0
#define MCAL_LIB_SW_PATCH_VERSION_CFG            0

/*=================================================================================================
*                                     FILE VERSION CHECKS
=================================================================================================*/
/* tmr32 hardware */
#define TMR32_4                     (0U)
#define TMR32_5                     (1U)
#define TMR32_6                     (2U)
#define TMR32_7                     (3U)
#define TMR32_8                     (4U)
#define TMR32_9                     (5U)
#define TMR32_10                    (6U)
#define TMR32_11                    (7U)

/* Print type option */
#define NO_PRINTF                   (0U)     /* turn off all print */
#define UART_PRINTF                 (1U)     /* print by uart */

/**
* @brief          Select tmr32 hardware for delay.
*
*/
#define DELAY_TIMER32               TMR32_5

/**
* @brief          Set tmr32 clock frequence.
*/
#define TMR32_CLK_FREQ              (24000000U)



/**
* @brief          Set the Uart sending timeout count.
*
*/
#define UART_PUT_TIMEOUT            (0xF0000U)

/**
* @brief          Select print type.
*/
#define MCAL_PRINTF                 UART_PRINTF

/**
* @brief          Function @p Mcal_GetCurrTime() enable switch.
*
*/
#define MCAL_CURRENT_TIME_API    (STD_ON)

/**
* @brief          Enable IPC log function
*
*/
#define MCAL_IPC_LOG_PRINT      (STD_ON)

#ifdef __cplusplus
}
#endif
#endif  /* MCAL_LIB_CFG_H */
