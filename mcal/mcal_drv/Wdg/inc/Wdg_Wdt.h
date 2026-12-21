/**
*   @file    Wdg_Swt.h
*   @version 1.0.0
*   @brief   AUTOSAR Wdg - Watchdog Timer (WDT) Registers
*   @details Contains information about the WDT's registers
*
*   @addtogroup  Wdg
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : wdt
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef WDG_WDT_H
#define WDG_WDT_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/** @violates @ref Wdg_Wdt_h_REF_1 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                  of a header file being included twice */
#include "Wdg_Ipw_Types.h"
/**
* @file           Wdg_Wdt.h
*/


/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Wdg_Wdt.h
*/
#define WDG_WDT_VENDOR_ID                       212
#define WDG_WDT_MODULE_ID                       102
/** @violates @ref Wdg_Wdt_h_REF_2 MISRA 2004 Rule 1.4 */
#define WDG_WDT_AR_RELEASE_MAJOR_VERSION        4
/** @violates @ref Wdg_Wdt_h_REF_2 MISRA 2004 Rule 1.4 */
#define WDG_WDT_AR_RELEASE_MINOR_VERSION        4
/** @violates @ref Wdg_Wdt_h_REF_2 MISRA 2004 Rule 1.4 */
#define WDG_WDT_AR_RELEASE_REVISION_VERSION     0
#define WDG_WDT_SW_MAJOR_VERSION                1
#define WDG_WDT_SW_MINOR_VERSION                0
#define WDG_WDT_SW_PATCH_VERSION                1

/*==================================================================================================
*                                    FILE VERSION CHECKS
==================================================================================================*/

/* Check if current file and Wdg_Ipw_Types.h header file are of the same vendor */
#if (WDG_WDT_VENDOR_ID != WDG_IPW_TYPES_VENDOR_ID)
    #error "Wdg_Wdt.h and Wdg_Ipw_Types.h have different vendor ids"
#endif

/* Check if source file and Wdg_Ipw_Types.h header file are of the same Autosar version */
#if ((WDG_WDT_AR_RELEASE_MAJOR_VERSION    != WDG_IPW_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_WDT_AR_RELEASE_MINOR_VERSION    != WDG_IPW_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (WDG_WDT_AR_RELEASE_REVISION_VERSION != WDG_IPW_TYPES_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Wdg_Wdt.h and Wdg_Ipw_Types.h are different"
#endif

/* Check if source file and Wdg_Ipw_Types.h header file are of the same Software version */
#if ((WDG_WDT_SW_MAJOR_VERSION != WDG_IPW_TYPES_SW_MAJOR_VERSION) || \
     (WDG_WDT_SW_MINOR_VERSION != WDG_IPW_TYPES_SW_MINOR_VERSION) || \
     (WDG_WDT_SW_PATCH_VERSION != WDG_IPW_TYPES_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Wdg_Wdt.h and Wdg_Swt_Types.h are different"
#endif

/*==================================================================================================
*                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef WDG_ROM
#define WDG_START_SEC_CODE
#else
#define WDG_START_SEC_RAMCODE
#endif
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_Wdt_h_REF_1 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"


/*This function initializes the hardware of WDG module. */
uint32 Wdg_Wdt_Init(const Wdg_Wdt_ConfigType *Wdt_pConfigPtr, const Wdg_IPW_InstanceType Wdg_Instance);

/* Switches the watchdog into the mode Mode. */
Std_ReturnType Wdg_Wdt_SetMode(const Wdg_Wdt_ConfigType *ConfigPtr, const Wdg_IPW_InstanceType Wdg_Instance);

/*  This function triggers the watchdog hardware. */
void Wdg_Wdt_Trigger(const Wdg_IPW_InstanceType Wdg_Instance);

/* The function checks the hardware settings for the parameter.*/
Std_ReturnType Wdg_Wdt_CheckHwSettings(const Wdg_Wdt_ConfigType *Wdt_pConfigPtr, const Wdg_IPW_InstanceType Wdg_Instance);

void Wdg_Wdt_ClockEnable(const Wdg_IPW_InstanceType Wdg_Instance);

#ifdef WDG_ROM
#define WDG_STOP_SEC_CODE
#else
#define WDG_STOP_SEC_RAMCODE
#endif
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_Wdt_h_REF_1 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"


#ifdef __cplusplus
}
#endif

#endif /* WDG_WDT_H */

/** @} */
