/**
*   @file    Wdg_Wdt_Types.h
*   @version 1.0.0
*
*   @brief   AUTOSAR Wdg - Wdg_WDT Types.
*   @details Contains the Wdg_Wdt Types that are exported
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

#ifndef WDG_WDT_TYPES_H
#define WDG_WDT_TYPES_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/** @violates @ref Wdg_Wdt_Types_h_REF_1 MISRA 2004 Required Rule 19.15, precautions to prevent the contents
*                  of a header file being included twice */
#include "Std_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Wdg_Wdt_Types.h
*/
#define WDG_WDT_TYPES_VENDOR_ID                    212
#define WDG_WDT_TYPES_MODULE_ID                    102
#define WDG_WDT_TYPES_AR_RELEASE_MAJOR_VERSION     4
#define WDG_WDT_TYPES_AR_RELEASE_MINOR_VERSION     4
#define WDG_WDT_TYPES_AR_RELEASE_REVISION_VERSION  0
#define WDG_WDT_TYPES_SW_MAJOR_VERSION             1
#define WDG_WDT_TYPES_SW_MINOR_VERSION             0
#define WDG_WDT_TYPES_SW_PATCH_VERSION             1

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Std_Types header file are of the same Autosar version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if ((WDG_WDT_TYPES_AR_RELEASE_MAJOR_VERSION != STD_AR_RELEASE_MAJOR_VERSION) || \
         (WDG_WDT_TYPES_AR_RELEASE_MINOR_VERSION != STD_AR_RELEASE_MINOR_VERSION)    \
        )
        #error "AutoSar Version Numbers of Reg_eSys_Types.h and Std_Types.h are different"
    #endif
#endif
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define WDG_ENABLED_U32                  (0x00000001UL)
#define WDG_TRIGGER_MODE_WINDOW_U32      (0x00000002UL)
#define WDG_INTERRUPT_ENABLE_U32         (0x00000004UL)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
* @brief          Wdg_Swt_ConfigType.
* @details        Contains the information related to the hardware setup for SWT

*/
typedef struct
{
    uint32              Wdt_u32Config;                  /**< @brief WDT configuration.
                                                                    bit0:Wdg enable;
                                                                    bit1:window wdg enable;
                                                                    bit2:interupt enable */
    uint32              Wdt_u32Timeout;                 /**< @brief WDT timeout */
    uint32              Wdt_u32Window;                  /**< @brief WDT window */
    uint32              Wdt_u32InternalTimerClock;      /**< @brief WDT internal clock frequency in KHz */
}Wdg_Wdt_ConfigType;


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/



/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/


#ifdef __cplusplus
}
#endif

#endif /*WDG_WDT_TYPES_H*/

/** @} */
