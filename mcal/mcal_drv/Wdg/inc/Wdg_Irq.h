/**
*   @file    Wdg_Irq.h
*   @version 1.0.0
*   @brief   AUTOSAR Wdg - Software Watchdog Timer (SWT) interrupt routine
*   @details Contains information about the interrupt routine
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

#ifndef WDG_IRQ_H
#define WDG_IRQ_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/**
* @file           Wdg_Irq.h
*/

/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_Irq_h_REF_1 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Mcal.h"
#include "Wdg_Cfg.h"
#include "Wdg_Ipw_Types.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Wdg_Irq.h
*/
#define WDG_IRQ_VENDOR_ID                       212
#define WDG_IRQ_AR_RELEASE_MAJOR_VERSION        4
#define WDG_IRQ_AR_RELEASE_MINOR_VERSION        4
#define WDG_IRQ_AR_RELEASE_REVISION_VERSION     0
#define WDG_IRQ_SW_MAJOR_VERSION                1
#define WDG_IRQ_SW_MINOR_VERSION                0
#define WDG_IRQ_SW_PATCH_VERSION                1

/*==================================================================================================
*                                    FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and WDG configuration header file are of the same vendor */
#if (WDG_IRQ_VENDOR_ID != WDG_VENDOR_ID_CFG)
    #error "Wdg_Irq.h and Wdg_Cfg.h have different vendor ids"
#endif

/* Check if current file and WDG configuration header file are of the same Autosar version */
#if ((WDG_IRQ_AR_RELEASE_MAJOR_VERSION    != WDG_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (WDG_IRQ_AR_RELEASE_MINOR_VERSION    != WDG_AR_RELEASE_MINOR_VERSION_CFG) || \
     (WDG_IRQ_AR_RELEASE_REVISION_VERSION != WDG_AR_RELEASE_REVISION_VERSION_CFG) \
    )
    #error "AutoSar Version Numbers of Wdg_Irq.h and Wdg_Cfg.h are different"
#endif

/* Check if current file and WDG configuration header file are of the same software version */
#if ((WDG_IRQ_SW_MAJOR_VERSION != WDG_SW_MAJOR_VERSION_CFG) || \
     (WDG_IRQ_SW_MINOR_VERSION != WDG_SW_MINOR_VERSION_CFG) || \
     (WDG_IRQ_SW_PATCH_VERSION != WDG_SW_PATCH_VERSION_CFG)    \
    )
    #error "Software Version Numbers of Wdg_Irq.h and Wdg_Cfg.h are different"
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
* @violates @ref Wdg_Irq_h_REF_1 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"


/* Process the wdg interrupt */
void Wdg_ProcessInterrupt(const Wdg_IPW_InstanceType Wdg_Instance);

#ifdef WDG_WWDT4_ISR_USED
ISR(Wdg_WWDT_4_Isr);
#endif /* WDG_WWDT4_ISR_USED */

#ifdef WDG_WWDT5_ISR_USED
ISR(Wdg_WWDT_5_Isr);
#endif /* WDG_WWDT5_ISR_USED */

#ifdef WDG_ROM
#define WDG_STOP_SEC_CODE
#else
#define WDG_STOP_SEC_RAMCODE
#endif
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_Irq_h_REF_1 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"


#ifdef __cplusplus
}
#endif

#endif /* WDG_IRQ_H */

/** @} */
