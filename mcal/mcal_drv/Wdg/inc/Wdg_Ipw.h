/**
* @file    Wdg_IPW.h
* @version 1.0.0
* @brief   AUTOSAR Wdg - IP Wrapper for Wdg
* @details Contains the platform specific implementation for WDG
*
* @addtogroup  Wdg
* @{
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

#ifndef WDG_IPW_H
#define WDG_IPW_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

#include "Wdg_Wdt.h"
/**
* @file          Wdg_IPW.h
*/


/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file          Wdg_IPW.h
*/
#define WDG_IPW_VENDOR_ID                    212
#define WDG_IPW_AR_RELEASE_MAJOR_VERSION     4
#define WDG_IPW_AR_RELEASE_MINOR_VERSION     4
#define WDG_IPW_AR_RELEASE_REVISION_VERSION  0
#define WDG_IPW_SW_MAJOR_VERSION             1
#define WDG_IPW_SW_MINOR_VERSION             0
#define WDG_IPW_SW_PATCH_VERSION             1

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Wdg_Wdt header file are of the same vendor */
#if (WDG_IPW_VENDOR_ID != WDG_WDT_VENDOR_ID)
    #error "Wdg_IPW.h and Wdg_Wdt.h have different vendor ids"
#endif
/* Check if current file and Wdg_Wdt header file are of the same Autosar version */
#if ((WDG_IPW_AR_RELEASE_MAJOR_VERSION    != WDG_WDT_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_IPW_AR_RELEASE_MINOR_VERSION    != WDG_WDT_AR_RELEASE_MINOR_VERSION) || \
     (WDG_IPW_AR_RELEASE_REVISION_VERSION != WDG_WDT_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Wdg_IPW.h and Wdg_Wdt.h are different"
#endif
/* Check if current file and WDT header file are of the same Software version */
#if ((WDG_IPW_SW_MAJOR_VERSION != WDG_WDT_SW_MAJOR_VERSION) || \
     (WDG_IPW_SW_MINOR_VERSION != WDG_WDT_SW_MINOR_VERSION) || \
     (WDG_IPW_SW_PATCH_VERSION != WDG_WDT_SW_PATCH_VERSION))
    #error "Software Version Numbers of Wdg_IPW.h and Wdg_Wdt.h are different"
#endif


/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#if (WDG_INTERNAL_MODULE == WDG_TYPE)
/**
* @brief Mapping macro between WDT clock enable function and clock enable function
*/
 #define Wdg_IPW_ClockEnable(Wdg_Instance) (Wdg_Wdt_ClockEnable(Wdg_Instance))
#endif

#if (WDG_INTERNAL_MODULE == WDG_TYPE)
/**
* @brief Mapping macro between WDT initialization function and high level initialization function
*
* @violates @ref Wdg_IPW_h_REF_1  MISRA 2004 Advisory Rule 19.7, Function-like macro defined
*/
 #define Wdg_IPW_Init(Wdg_IPW_ConfigPtr, Wdg_Instance) (Wdg_Wdt_Init((Wdg_IPW_ConfigPtr), (Wdg_Instance)))
#endif

#if (WDG_INTERNAL_MODULE == WDG_TYPE)
/**
* @brief Mapping macro between WDT initialization function and high level set mode function
*
* @violates @ref Wdg_IPW_h_REF_1  MISRA 2004 Advisory Rule 19.7, Function-like macro defined
*/
 #define Wdg_IPW_SetMode(Wdg_IPW_ConfigPtr, Wdg_Instance) (Wdg_Wdt_Init((Wdg_IPW_ConfigPtr), (Wdg_Instance)))
#endif

#if (WDG_INTERNAL_MODULE == WDG_TYPE)
/**
* @brief Mapping macro between WDT trigger function and high level trigger function
*
* @violates @ref Wdg_IPW_h_REF_1  MISRA 2004 Advisory Rule 19.7, Function-like macro defined
*/
 #define Wdg_IPW_Trigger(Wdg_Instance) (Wdg_Wdt_Trigger(Wdg_Instance))
#endif


#if (WDG_INTERNAL_MODULE == WDG_TYPE)
/**
* @brief Mapping macro between WDT check hw settings and high level check hw settings function
*
* @violates @ref Wdg_IPW_h_REF_1  MISRA 2004 Advisory Rule 19.7, Function-like macro defined
*/
 #define Wdg_IPW_CheckHwSettings(Wdg_IPW_ConfigPtr, Wdg_Instance) (Wdg_Wdt_CheckHwSettings((Wdg_IPW_ConfigPtr), (Wdg_Instance)))
#endif

/*==================================================================================================
*                                            ENUMS
==================================================================================================*/


/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/


#ifdef __cplusplus
}
#endif

#endif /*WDG_IPW_H*/
/** @} */
