/**
*   @file    Gpt_Ipw_Irq.h
*   @version 1.0.2
*
*   @brief   AUTOSAR Gpt - Header file used to wrap generic ISR routine.
*   @details Driver header file used to wrap generic ISR routine for lower layers. The hardware channel
*            number is converted into an index which is used by the generic ISR routine.
*   @addtogroup GPT_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : tmr32
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef GPT_IPW_IRQ_H
#define GPT_IPW_IRQ_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Gpt_Irq.h"
/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           GPT_IPW_Irq.h
* @{
*/
#define GPT_IPW_IRQ_VENDOR_ID                      212
#define GPT_IPW_IRQ_AR_RELEASE_MAJOR_VERSION       4
#define GPT_IPW_IRQ_AR_RELEASE_MINOR_VERSION       4
#define GPT_IPW_IRQ_AR_RELEASE_REVISION_VERSION    0
#define GPT_IPW_IRQ_SW_MAJOR_VERSION               1
#define GPT_IPW_IRQ_SW_MINOR_VERSION               0
#define GPT_IPW_IRQ_SW_PATCH_VERSION               3
/** @} */

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if source file and GPT header file are of the same vendor */
#if (GPT_IPW_IRQ_VENDOR_ID != GPT_IRQ_VENDOR_ID)
    #error "Gpt_Ipw_Irq.h and Gpt_Irq.h have different vendor ids"
#endif
/* Check if source file and GPT header file are of the same Autosar version */
#if ((GPT_IPW_IRQ_AR_RELEASE_MAJOR_VERSION != GPT_IRQ_AR_RELEASE_MAJOR_VERSION) || \
     (GPT_IPW_IRQ_AR_RELEASE_MINOR_VERSION != GPT_IRQ_AR_RELEASE_MINOR_VERSION) || \
     (GPT_IPW_IRQ_AR_RELEASE_REVISION_VERSION != GPT_IRQ_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Gpt_Ipw_Irq.h and Gpt_Irq.h are different"
#endif
/* Check if source file and GPT header file are of the same Software version */
#if ((GPT_IPW_IRQ_SW_MAJOR_VERSION != GPT_IRQ_SW_MAJOR_VERSION) || \
     (GPT_IPW_IRQ_SW_MINOR_VERSION != GPT_IRQ_SW_MINOR_VERSION) || \
     (GPT_IPW_IRQ_SW_PATCH_VERSION != GPT_IRQ_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Gpt_Ipw_Irq.h and Gpt_Irq.h are different"
#endif


/*==================================================================================================
*                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/

/** @violates @ref GPT_IPW_IRQ_H_REF_1 Violates MISRA 2004 Advisory Rule 19.7, Function-like macro defined.*/
#define Gpt_Ipw_ProcessCommonInterrupt(u8HwChannel,u8HwModule) (Gpt_ProcessCommonInterrupt((u8HwChannel)+(u8HwModule)))

/*==================================================================================================
                                             ENUMS
==================================================================================================*/

/*==================================================================================================
                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
                                     FUNCTION PROTOTYPES
==================================================================================================*/


#ifdef __cplusplus
}
#endif

#endif /*GPT_IPW_IRQ_H*/

/** @} */

