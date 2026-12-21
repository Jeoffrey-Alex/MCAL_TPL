/**
*   @file    Gpt_Ipw.c
*   @implements     Gpt_Ipw.c_Artifact
*   @version 1.0.2
*
*   @brief   AUTOSAR Gpt - GPT driver source file.
*   @details GPT driver source file, containing the C implementation of functions prototypes that:
*            - are Autosar independent.
*            - are platform dependent.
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

#ifdef __cplusplus
extern "C"{
#endif
/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Gpt.h"
#include "Gpt_Ipw.h"
#include "Gpt_tmr32.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define GPT_IPW_VENDOR_ID_C                    212
/** @violates @ref GPT_IPW_C_REF_3 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
*   significance and case sensitivity are supported for external identifiers. */
#define GPT_IPW_AR_RELEASE_MAJOR_VERSION_C     4
/** @violates @ref GPT_IPW_C_REF_3 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
*   significance and case sensitivity are supported for external identifiers. */
#define GPT_IPW_AR_RELEASE_MINOR_VERSION_C     4
/** @violates @ref GPT_IPW_C_REF_3 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
*   significance and case sensitivity are supported for external identifiers. */
#define GPT_IPW_AR_RELEASE_REVISION_VERSION_C  0
#define GPT_IPW_SW_MAJOR_VERSION_C             1
#define GPT_IPW_SW_MINOR_VERSION_C             0
#define GPT_IPW_SW_PATCH_VERSION_C             3

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
#if (GPT_IPW_VENDOR_ID_C != GPT_VENDOR_ID)
    #error "Gpt_Ipw.c and Gpt.h have different vendor ids"
#endif
#if ((GPT_IPW_AR_RELEASE_MAJOR_VERSION_C != GPT_AR_RELEASE_MAJOR_VERSION) || \
     (GPT_IPW_AR_RELEASE_MINOR_VERSION_C != GPT_AR_RELEASE_MINOR_VERSION) || \
     (GPT_IPW_AR_RELEASE_REVISION_VERSION_C != GPT_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Gpt_Ipw.c and Gpt.h are different"
#endif
#if ((GPT_IPW_SW_MAJOR_VERSION_C != GPT_SW_MAJOR_VERSION) || \
     (GPT_IPW_SW_MINOR_VERSION_C != GPT_SW_MINOR_VERSION) || \
     (GPT_IPW_SW_PATCH_VERSION_C != GPT_SW_PATCH_VERSION))
    #error "Software Version Numbers of Gpt_Ipw.c and Gpt.h are different"
#endif

#if (GPT_IPW_VENDOR_ID_C != GPT_IPW_VENDOR_ID)
    #error "Gpt_Ipw.c and Gpt_Ipw.h have different vendor ids"
#endif
#if ((GPT_IPW_AR_RELEASE_MAJOR_VERSION_C != GPT_IPW_AR_RELEASE_MAJOR_VERSION) || \
     (GPT_IPW_AR_RELEASE_MINOR_VERSION_C != GPT_IPW_AR_RELEASE_MINOR_VERSION) || \
     (GPT_IPW_AR_RELEASE_REVISION_VERSION_C != GPT_IPW_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Gpt_Ipw.c and Gpt_Ipw.h are different"
#endif
#if ((GPT_IPW_SW_MAJOR_VERSION_C != GPT_IPW_SW_MAJOR_VERSION) || \
     (GPT_IPW_SW_MINOR_VERSION_C != GPT_IPW_SW_MINOR_VERSION) || \
     (GPT_IPW_SW_PATCH_VERSION_C != GPT_IPW_SW_PATCH_VERSION))
    #error "Software Version Numbers of Gpt_Ipw.c and Gpt_Ipw.h are different"
#endif

#if (GPT_IPW_VENDOR_ID_C != GPT_TMR32_VENDOR_ID)
    #error "Gpt_Ipw.c and Gpt_tmr32.h have different vendor ids"
#endif
#if ((GPT_IPW_AR_RELEASE_MAJOR_VERSION_C != GPT_TMR32_AR_RELEASE_MAJOR_VERSION) || \
     (GPT_IPW_AR_RELEASE_MINOR_VERSION_C != GPT_TMR32_AR_RELEASE_MINOR_VERSION) || \
     (GPT_IPW_AR_RELEASE_REVISION_VERSION_C != GPT_TMR32_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Gpt_Ipw.c and Gpt_tmr32.h are different"
#endif
#if ((GPT_IPW_SW_MAJOR_VERSION_C != GPT_TMR32_SW_MAJOR_VERSION) || \
     (GPT_IPW_SW_MINOR_VERSION_C != GPT_TMR32_SW_MINOR_VERSION) || \
     (GPT_IPW_SW_PATCH_VERSION_C != GPT_TMR32_SW_PATCH_VERSION))
    #error "Software Version Numbers of Gpt_Ipw.c and Gpt_tmr32.h are different"
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

#define GPT_START_SEC_CODE
    /** @violates @ref GPT_IPW_C_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"


/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
/*================================================================================================*/
/**
* @brief   Gpt driver Autosar independent and IP dependent initialization function.
* @details This function is called once for each channel in the used configuration.
*          It determines the type of the HW channel (e.g. eMIOS, STM,etc...) and calls the
*          appropriate IP function in order to initializes the hardware timer.
* @param[in]     pHwChannelConfig    Pointer to the channel configuration structure dependent
                                     by platform
*/
void Gpt_Ipw_Init(const Gpt_HwChannelConfigType *pHwChannelConfig)
{
    switch (pHwChannelConfig->Gpt_u8HwModule)
    {
        case GPT_TMR32_MODULE:
        {
            Gpt_Tmr32_Init(pHwChannelConfig->Gpt_u8HwChannel, pHwChannelConfig->Gpt_bFreezeEnable);
        }break;

        default:
            /*This switch branch is empty because it shall not be executed for normal behaviour*/
            break;
    }

    return;
}

/**
* @brief            Gpt driver Autosar independent and IP dependent function for fetching the
*                   elapsed timer value.
* @details          It determines the type of the HW channel (e.g. eMIOS, STM,etc...) and calls the
*                   appropriate IP function for reading the elapsed timer value from the HW.
*
* @param[in]        pHwChannelConfig            Pointer to the channel configuration structure
*                                               dependent by platform
* @param[in]        uTargetTime                 Target time value
* @param[out]       pbReturnChannelOverflow     Roll-over status flag value of the hardware
*                                               timer channel
*
*/
Gpt_ValueType Gpt_Ipw_GetTimeElapsed(const Gpt_HwChannelConfigType *pHwChannelConfig, Gpt_HwChannelInfoType *pReturnHwChannelInfo)
{
    Gpt_ValueType u32RetVal = 0U;

    switch (pHwChannelConfig->Gpt_u8HwModule)
    {
        case GPT_TMR32_MODULE:
        {
            u32RetVal = Gpt_Tmr32_GetTimeElapsed((pHwChannelConfig->Gpt_u8HwChannel), &(pReturnHwChannelInfo->bChannelRollover), &(pReturnHwChannelInfo->uTargetTime));
        }break;

        default:
            /*This switch branch is empty because it shall not be executed for normal behaviour*/
            break;
    }

    return ((Gpt_ValueType)u32RetVal);
}

/**
* @brief            Gpt driver Autosar independent and platform dependent function for
*                   starting the timer channel.
* @details          It checks the type of the HW module (e.g. eMios, STM,etc...),
*                   and calls the appropriate IP function for starting the timer channel.
*
* @param[in]        pHwChannelConfig    Pointer to the channel configuration structure dependent
*                                       by platform
* @param[in]        uValue              Time out period (in ticks) after which a notification shall
*                                       occur (if enabled).
*/
void Gpt_Ipw_StartTimer(const Gpt_HwChannelConfigType *pHwChannelConfig, Gpt_ValueType uValue)
{
    switch (pHwChannelConfig->Gpt_u8HwModule)
    {
        case GPT_TMR32_MODULE:
        {
            Gpt_Tmr32_StartTimer(pHwChannelConfig->Gpt_u8HwChannel, (uint32)uValue);
        }break;

        default:
            /*This switch branch is empty because it shall not be executed for normal behaviour*/
            break;
    }

    return;
}

/**
* @brief            Gpt driver Autosar independent and platform dependent function for stopping the
*                   timer channel.
* @details          It checks the type of the HW module (e.g. eMios, STM,etc...), and calls the
*                   appropriate IP function for stopping the timer channel.
*
* @param[in]        pHwChannelConfig    Pointer to the channel configuration structure dependent
*                                       by platform
*/
void Gpt_Ipw_StopTimer(const Gpt_HwChannelConfigType *pHwChannelConfig)
{
    switch (pHwChannelConfig->Gpt_u8HwModule)
    {
        case GPT_TMR32_MODULE:
        {
            Gpt_Tmr32_StopTimer(pHwChannelConfig->Gpt_u8HwChannel);
        }break;

        default:
            /*This switch branch is empty because it shall not be executed for normal behaviour*/
            break;
    }

    return;
}

/**
* @brief                Gpt driver Autosar independent and platform dependent function for enabling
*                       hardware timer interrupts.
* @details              It checks the type of the HW module (e.g. eMios, STM,etc...),
*                       and calls the appropriate IP function for enabling hardware timer interrupts
*
* @param[in]            pHwChannelConfig    Pointer to the channel configuration structure
*                                           dependent by platform
*/
void Gpt_Ipw_EnableInterrupt(const Gpt_HwChannelConfigType *pHwChannelConfig)
{
    switch (pHwChannelConfig->Gpt_u8HwModule)
    {
        case GPT_TMR32_MODULE:
        {
            Gpt_Tmr32_EnableInterrupt(pHwChannelConfig->Gpt_u8HwChannel);
        }break;

        default:
            /*This switch branch is empty because it shall not be executed for normal behaviour */
            break;
    }

    return;
}

/**
* @brief            Gpt driver Autosar independent and IP dependent de-initialization function.
* @details          This function is called for each  channel from the current configuration.
*                   It determines the type of the HW channel (e.g. eMIOS, STM,etc...) and calls the
*                   appropriate IP function in order to de-initializes the hardware timer.
* @param[in]        pHwChannelConfig       Pointer to the channel configuration structure
*                                          dependent by platform
*
* @pre              On/Off by the configuration parameter: GPT_DEINIT_API
*/
void Gpt_Ipw_DeInit(const Gpt_HwChannelConfigType *pHwChannelConfig)
{
    switch (pHwChannelConfig->Gpt_u8HwModule)
    {
        case GPT_TMR32_MODULE:
        {
            Gpt_Tmr32_DeInit(pHwChannelConfig->Gpt_u8HwChannel);
        }break;

        default:
            /*This switch branch is empty because it shall not be executed for normal behaviour */
            break;
    }

    return;
}

/**
* @brief                Gpt driver Autosar independent and platform dependent function for
*                       disabling hardware timer interrupts.
* @details              It checks the type of the HW module (e.g. eMios, STM,etc...), and calls the
*                       appropriate IP function for disabling hardware timer interrupts.
*
* @param[in]            pHwChannelConfig    Pointer to the channel configuration
*                                           structure dependent by platform
*
* @pre                  On/Off by the configuration parameter: GPT_ENABLE_DISABLE_NOTIFICATION_API
* @violates @ref GPT_IPW_C_REF_5 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
void Gpt_Ipw_DisableInterrupt(const Gpt_HwChannelConfigType *pHwChannelConfig)
{
    switch (pHwChannelConfig->Gpt_u8HwModule)
    {
        case GPT_TMR32_MODULE:
        {
            Gpt_Tmr32_DisableInterrupt(pHwChannelConfig->Gpt_u8HwChannel);
        }break;

        default:
            /*This switch branch is empty because it shall not be executed for normal behaviour */
            break;
    }

    return;
}



#define GPT_STOP_SEC_CODE
    /** @violates @ref GPT_IPW_C_REF_1 Only preprocessor statements and comments before "#include" */
    /** @violates @ref GPT_IPW_C_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"

#ifdef __cplusplus
}
#endif
