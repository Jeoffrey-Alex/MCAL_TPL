/**
*   @file    Gpt_Ipw.h
*   @version 1.0.2
*
*   @brief   AUTOSAR Gpt - Gpt driver header file.
*   @details GPT driver header file, containing variables, functions prototypes, data types and/or
*            defines and macros that:
*            - are Autosar specific and are not exported by the GPT driver.
*            - are not related to the GPT driver related IPs.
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

#ifndef GPT_IPW_H
#define GPT_IPW_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Gpt_Ipw_Types.h"

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define GPT_IPW_VENDOR_ID                      212
/** @violates @ref GPT_IPW_H_REF_2 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
*   significance and case sensitivity are supported for external identifiers. */
#define GPT_IPW_AR_RELEASE_MAJOR_VERSION       4
/** @violates @ref GPT_IPW_H_REF_2 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
*   significance and case sensitivity are supported for external identifiers. */
#define GPT_IPW_AR_RELEASE_MINOR_VERSION       4
/** @violates @ref GPT_IPW_H_REF_2 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
*   significance and case sensitivity are supported for external identifiers. */
#define GPT_IPW_AR_RELEASE_REVISION_VERSION    0
#define GPT_IPW_SW_MAJOR_VERSION               1
#define GPT_IPW_SW_MINOR_VERSION               0
#define GPT_IPW_SW_PATCH_VERSION               3

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
#if (GPT_IPW_TYPES_VENDOR_ID != GPT_IPW_VENDOR_ID)
    #error "Gpt_Ipw_Types.h and Gpt_Ipw.h have different vendor ids"
#endif
#if ((GPT_IPW_TYPES_AR_RELEASE_MAJOR_VERSION != GPT_IPW_AR_RELEASE_MAJOR_VERSION) || \
     (GPT_IPW_TYPES_AR_RELEASE_MINOR_VERSION != GPT_IPW_AR_RELEASE_MINOR_VERSION) || \
     (GPT_IPW_TYPES_AR_RELEASE_REVISION_VERSION != GPT_IPW_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Gpt_Ipw_Types.h and Gpt_Ipw.h are different"
#endif
#if ((GPT_IPW_TYPES_SW_MAJOR_VERSION != GPT_IPW_SW_MAJOR_VERSION) || \
     (GPT_IPW_TYPES_SW_MINOR_VERSION != GPT_IPW_SW_MINOR_VERSION) || \
     (GPT_IPW_TYPES_SW_PATCH_VERSION != GPT_IPW_SW_PATCH_VERSION))
    #error "Software Version Numbers of Gpt_Ipw_Types.h and Gpt_Ipw.h are different"
#endif

/*==================================================================================================
                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
* @brief Gpt channel hardware runtime information. This is the type of the data structure used by
* the Autosar layer to receive runtime information specific to hardware IP
*
*/
typedef struct
{
    boolean         bChannelRollover;           /**<@brief GPT channel rollover information*/
    Gpt_ValueType   uTargetTime;                /**<@brief GPT channel target value*/
} Gpt_HwChannelInfoType;


/*==================================================================================================
                                     FUNCTION PROTOTYPES
==================================================================================================*/

#define GPT_START_SEC_CODE
/** @violates @ref GPT_IPW_H_REF_1 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"

void Gpt_Ipw_Init(const Gpt_HwChannelConfigType *pHwChannelConfig);

Gpt_ValueType Gpt_Ipw_GetTimeElapsed(const Gpt_HwChannelConfigType *pHwChannelConfig, Gpt_HwChannelInfoType *pReturnHwChannelInfo);

void Gpt_Ipw_StartTimer(const Gpt_HwChannelConfigType *pHwChannelConfig, Gpt_ValueType uValue);

void Gpt_Ipw_StopTimer(const Gpt_HwChannelConfigType *pHwChannelConfig);

void Gpt_Ipw_EnableInterrupt(const Gpt_HwChannelConfigType *pHwChannelConfig);

void Gpt_Ipw_DeInit(const Gpt_HwChannelConfigType *pHwChannelConfig);

void Gpt_Ipw_DisableInterrupt(const Gpt_HwChannelConfigType *pHwChannelConfig);



#define GPT_STOP_SEC_CODE
/** @violates @ref GPT_IPW_H_REF_1 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"


#ifdef __cplusplus
}
#endif

#endif /*GPT_IPW_H*/

/** @} */

