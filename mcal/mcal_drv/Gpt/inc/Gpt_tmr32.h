/**
*   @file    Gpt_tmr32.h
*   @version 1.0.2
*
*   @brief   AUTOSAR Gpt - tmr32 driver header file.
*   @details tmr32 driver interface.
*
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

#ifndef GPT_TMR32_H
#define GPT_TMR32_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Gpt_Cfg.h"
#include "Gpt_tmr32_Types.h"

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define GPT_TMR32_VENDOR_ID                       212
/** @violates @ref GPT_TMR32_H_REF_2 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
*   significance and case sensitivity are supported for external identifiers. */
#define GPT_TMR32_AR_RELEASE_MAJOR_VERSION        4
/** @violates @ref GPT_TMR32_H_REF_2 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
*   significance and case sensitivity are supported for external identifiers. */
#define GPT_TMR32_AR_RELEASE_MINOR_VERSION        4
/** @violates @ref GPT_TMR32_H_REF_2 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
*   significance and case sensitivity are supported for external identifiers. */
#define GPT_TMR32_AR_RELEASE_REVISION_VERSION     0
#define GPT_TMR32_SW_MAJOR_VERSION                1
#define GPT_TMR32_SW_MINOR_VERSION                0
#define GPT_TMR32_SW_PATCH_VERSION                3

/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/
#if (GPT_TMR32_VENDOR_ID != GPT_TMR32_TYPES_VENDOR_ID)
    #error "Gpt_tmr32.h and Gpt_tmr32_Types.h have different vendor ids"
#endif
/* Check if header file and Gpt header file are of the same Autosar version */
#if ((GPT_TMR32_AR_RELEASE_MAJOR_VERSION != GPT_TMR32_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (GPT_TMR32_AR_RELEASE_MINOR_VERSION != GPT_TMR32_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (GPT_TMR32_AR_RELEASE_REVISION_VERSION != GPT_TMR32_TYPES_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Gpt_tmr32.h and Gpt_tmr32_Types.h are different"
#endif
/* Check if source file and GPT header file are of the same Software version */
#if ((GPT_TMR32_SW_MAJOR_VERSION != GPT_TMR32_TYPES_SW_MAJOR_VERSION) || \
     (GPT_TMR32_SW_MINOR_VERSION != GPT_TMR32_TYPES_SW_MINOR_VERSION) || \
     (GPT_TMR32_SW_PATCH_VERSION != GPT_TMR32_TYPES_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Gpt_tmr32.h and Gpt_tmr32_Types.h are different"
#endif


#if (GPT_TMR32_VENDOR_ID != GPT_VENDOR_ID_CFG)
    #error "Gpt_tmr32.h and Gpt_Cfg.h have different vendor ids"
#endif
/* Check if header file and Gpt header file are of the same Autosar version */
#if ((GPT_TMR32_AR_RELEASE_MAJOR_VERSION != GPT_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (GPT_TMR32_AR_RELEASE_MINOR_VERSION != GPT_AR_RELEASE_MINOR_VERSION_CFG) || \
     (GPT_TMR32_AR_RELEASE_REVISION_VERSION != GPT_AR_RELEASE_REVISION_VERSION_CFG) \
    )
    #error "AutoSar Version Numbers of Gpt_tmr32.h and Gpt_Cfg.h are different"
#endif
/* Check if source file and GPT header file are of the same Software version */
#if ((GPT_TMR32_SW_MAJOR_VERSION != GPT_SW_MAJOR_VERSION_CFG) || \
     (GPT_TMR32_SW_MINOR_VERSION != GPT_SW_MINOR_VERSION_CFG) || \
     (GPT_TMR32_SW_PATCH_VERSION != GPT_SW_PATCH_VERSION_CFG) \
    )
    #error "Software Version Numbers of Gpt_tmr32.h and Gpt_Cfg.h are different"
#endif

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define GPT_START_SEC_CODE
/** @violates @ref GPT_TMR32_H_REF_1 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"

void Gpt_Tmr32_Init(uint8 u8HwChannel, boolean bFreezeEnable);

void Gpt_Tmr32_DeInit(uint8 u8HwChannel);

void Gpt_Tmr32_StartTimer(uint8 u8HwChannel, uint32 u32Value);

void Gpt_Tmr32_StopTimer(uint8 u8HwChannel);

uint32 Gpt_Tmr32_GetTimeElapsed(uint8 u8HwChannel, boolean *pbReturnChannelRollover, uint32 *pu32TargetValue);

void Gpt_Tmr32_EnableInterrupt(uint8 u8HwChannel);

void Gpt_Tmr32_DisableInterrupt(uint8 u8HwChannel);

#ifdef GPT_TMR32_4_CH_0_ISR_USED
ISR(TMR32_4_ISR);
#endif

#ifdef GPT_TMR32_5_CH_0_ISR_USED
ISR(TMR32_5_ISR);
#endif

#ifdef GPT_TMR32_6_CH_0_ISR_USED
ISR(TMR32_6_ISR);
#endif

#ifdef GPT_TMR32_7_CH_0_ISR_USED
ISR(TMR32_7_ISR);
#endif

#ifdef GPT_TMR32_8_CH_0_ISR_USED
ISR(TMR32_8_ISR);
#endif

#ifdef GPT_TMR32_9_CH_0_ISR_USED
ISR(TMR32_9_ISR);
#endif

#ifdef GPT_TMR32_10_CH_0_ISR_USED
ISR(TMR32_10_ISR);
#endif

#ifdef GPT_TMR32_11_CH_0_ISR_USED
ISR(TMR32_11_ISR);
#endif

#define GPT_STOP_SEC_CODE
/** @violates @ref GPT_TMR32_H_REF_1 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"


#ifdef __cplusplus
}
#endif

#endif /*GPT_TMR32_H*/

/** @} */

