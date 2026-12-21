/**
*   @file    Wdg_IPW_Types.h
*   @version 1.0.0
*
*   @brief   AUTOSAR Wdg - Wdg_IPW Types.
*   @details Contains the Wdg_IPW Types that are exported
*
*   @addtogroup Wdg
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

#ifndef WDG_IPW_TYPES_H
#define WDG_IPW_TYPES_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Wdg_Wdt_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Wdg_IPW_Types.h
*/
#define WDG_IPW_TYPES_VENDOR_ID                    212
#define WDG_IPW_TYPES_MODULE_ID                    102
#define WDG_IPW_TYPES_AR_RELEASE_MAJOR_VERSION     4
#define WDG_IPW_TYPES_AR_RELEASE_MINOR_VERSION     4
#define WDG_IPW_TYPES_AR_RELEASE_REVISION_VERSION  0
#define WDG_IPW_TYPES_SW_MAJOR_VERSION             1
#define WDG_IPW_TYPES_SW_MINOR_VERSION             0
#define WDG_IPW_TYPES_SW_PATCH_VERSION             1

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/* Check if current file and Wdg_Wdt_Types.h header file are of the same vendor */
#if (WDG_IPW_TYPES_VENDOR_ID!= WDG_WDT_TYPES_VENDOR_ID)
    #error "Wdg_IPW_Types.h and Wdg_Wdt_Types.h have different vendor ids"
#endif

/* Check if Wdg_IPW_Types file and Wdg_Wdt_Types.h header file are of the same Autosar version */
#if ((WDG_IPW_TYPES_AR_RELEASE_MAJOR_VERSION != WDG_WDT_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_IPW_TYPES_AR_RELEASE_MINOR_VERSION != WDG_WDT_TYPES_AR_RELEASE_MINOR_VERSION ) || \
     (WDG_IPW_TYPES_AR_RELEASE_REVISION_VERSION  != WDG_WDT_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Wdg_IPW_Types.h and Wdg_Wdt_Types.h are different"
#endif

/* Check if Wdg_IPW_Types file and Wdg_Wdt_Types.h header file are of the same Software version */
#if ((WDG_IPW_TYPES_SW_MAJOR_VERSION != WDG_WDT_TYPES_SW_MAJOR_VERSION ) || \
     (WDG_IPW_TYPES_SW_MINOR_VERSION != WDG_WDT_TYPES_SW_MINOR_VERSION ) || \
     (WDG_IPW_TYPES_SW_PATCH_VERSION != WDG_WDT_TYPES_SW_PATCH_VERSION ))
    #error "Software Version Numbers of Wdg_IPW_Types.h and Wdg_Wdt_Types.h are different"
#endif
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/**
* @brief          Wdg_IPW_ConfigType.
* @details        Contains the information related to the hardware setup for WDT

*/
/** @violates @ref Wdg_IPW_Types_h_REF_1 MISRA 2004 Required Rule 19.4 */
#define Wdg_IPW_ConfigType Wdg_Wdt_ConfigType


/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
typedef enum Wdg_IPW_InstanceType
{
    WDG_IPW_INSTANCE0 = 0x0U, /* for R5F0 WWDT4 */
    WDG_IPW_INSTANCE1 = 0x1U  /* for R5F1 WWDT5 */
} Wdg_IPW_InstanceType;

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

#endif /*WDG_IPW_TYPES_H*/

/** @} */
