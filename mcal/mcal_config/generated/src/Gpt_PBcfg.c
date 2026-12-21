/**
*   @file    Gpt_PBcfg.c
*   @implements     Gpt_PBcfg.c_Artifact
*   @version 1.0.2
*
*   @brief   AUTOSAR Gpt -  GPT driver configuration source file.
*   @details GPT driver source file, containing C and XPath constructs for generating Gpt
*            configuration source file for the Post-build configuration variant.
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
#include "Gpt_Cfg.h"
#include "Gpt.h"
#include "Reg_eSys_tmr32.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define GPT_PBCFG_VENDOR_ID_C                      212
#define GPT_PBCFG_AR_RELEASE_MAJOR_VERSION_C       4
#define GPT_PBCFG_AR_RELEASE_MINOR_VERSION_C       4
/** @violates @ref GPT_PBCFG_C_REF_3 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
*   significance and case sensitivity are supported for external identifiers. */
#define GPT_PBCFG_AR_RELEASE_REVISION_VERSION_VERSION_C    0
#define GPT_PBCFG_SW_MAJOR_VERSION_C                       1
#define GPT_PBCFG_SW_MINOR_VERSION_C                       0
#define GPT_PBCFG_SW_PATCH_VERSION_C                       3

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
#if ( GPT_PBCFG_VENDOR_ID_C != GPT_VENDOR_ID_CFG)
    #error "Gpt_PBcfg.c and Gpt_Cfg.h have different vendor ids"
#endif
/* Check if the header files are of the same Autosar version */
#if ((GPT_PBCFG_AR_RELEASE_MAJOR_VERSION_C != GPT_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (GPT_PBCFG_AR_RELEASE_MINOR_VERSION_C != GPT_AR_RELEASE_MINOR_VERSION_CFG) || \
     (GPT_PBCFG_AR_RELEASE_REVISION_VERSION_VERSION_C != GPT_AR_RELEASE_REVISION_VERSION_CFG) \
    )
    #error "AutoSar Version Numbers of Gpt_PBcfg.c and Gpt_Cfg.h are different"
#endif
/* Check if the header files are of the same Software version */
#if ((GPT_PBCFG_SW_MAJOR_VERSION_C != GPT_SW_MAJOR_VERSION_CFG) || \
     (GPT_PBCFG_SW_MINOR_VERSION_C != GPT_SW_MINOR_VERSION_CFG) || \
     (GPT_PBCFG_SW_PATCH_VERSION_C != GPT_SW_PATCH_VERSION_CFG)    \
    )
    #error "Software Version Numbers of Gpt_PBcfg.c and Gpt_Cfg.h are different"
#endif

/* Check if Gpt_PBcfg.c file and Gpt.h header file are of the same vendor */
#if (GPT_PBCFG_VENDOR_ID_C != GPT_VENDOR_ID)
    #error "Gpt_PBcfg.c and Gpt.h have different vendor ids"
#endif
/* Check if Gpt_PBcfg.c file and Gpt.h header file are of the same Autosar version */
#if ((GPT_PBCFG_AR_RELEASE_MAJOR_VERSION_C != GPT_AR_RELEASE_MAJOR_VERSION) || \
     (GPT_PBCFG_AR_RELEASE_MINOR_VERSION_C != GPT_AR_RELEASE_MINOR_VERSION) || \
     (GPT_PBCFG_AR_RELEASE_REVISION_VERSION_VERSION_C != GPT_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Gpt_PBcfg.c and Gpt.h are different"
#endif
/* Check if Gpt_PBcfg.c file and Gpt.h header file are of the same Software version */
#if ((GPT_PBCFG_SW_MAJOR_VERSION_C != GPT_SW_MAJOR_VERSION) || \
     (GPT_PBCFG_SW_MINOR_VERSION_C != GPT_SW_MINOR_VERSION) || \
     (GPT_PBCFG_SW_PATCH_VERSION_C != GPT_SW_PATCH_VERSION))
    #error "Software Version Numbers of Gpt_PBcfg.c and Gpt.h are different"
#endif


#if (GPT_PBCFG_VENDOR_ID_C != REG_ESYS_TMR32_VENDOR_ID)
    #error "Gpt_PBcfg.c and Reg_eSys_tmr32.h have different vendor ids"
#endif
/* Check if the source file and Gpt header file are of the same Autosar version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if ((GPT_PBCFG_AR_RELEASE_MAJOR_VERSION_C != REG_ESYS_TMR32_AR_RELEASE_MAJOR_VERSION) || \
        (GPT_PBCFG_AR_RELEASE_MINOR_VERSION_C != REG_ESYS_TMR32_AR_RELEASE_MINOR_VERSION))
        #error "AutoSar Version Numbers of Gpt_PBcfg.c and Reg_eSys_tmr32.h are different"
    #endif
#endif
/* Check if source file and GPT header file are of the same Software version */

#if ((GPT_PBCFG_SW_MAJOR_VERSION_C != REG_ESYS_TMR32_SW_MAJOR_VERSION) || \
     (GPT_PBCFG_SW_MINOR_VERSION_C != REG_ESYS_TMR32_SW_MINOR_VERSION) || \
     (GPT_PBCFG_SW_PATCH_VERSION_C != REG_ESYS_TMR32_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Gpt_PBcfg.c and Reg_eSys_tmr32.h are different"
#endif

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
#define GPT_START_SEC_CODE
/** @violates @ref GPT_PBCFG_C_REF_1 Only preprocessor statements and comments before '#include' */
/** @violates @ref GPT_PBCFG_C_REF_2 MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
#include "Gpt_MemMap.h"

/**
* @{
* @brief The callback functions defined by the user to be called as channel notifications
*/
/** @violates @ref GPT_PBCFG_C_REF_5 External variables and functions should only appear in one file*/
extern void Mcal_DelayTimerOverFlw_Cbk(void);
/** @violates @ref GPT_PBCFG_C_REF_5 External variables and functions should only appear in one file*/
extern void Gpt_Cbk_1ms(void);
/** @violates @ref GPT_PBCFG_C_REF_5 External variables and functions should only appear in one file*/
extern void Wdg_Cbk_GptNotification0(void);
/** @violates @ref GPT_PBCFG_C_REF_5 External variables and functions should only appear in one file*/
extern void Wdg_Cbk_GptNotification1(void);
/** @violates @ref GPT_PBCFG_C_REF_5 External variables and functions should only appear in one file*/
extern void Gpt_Cbk1_GptNotification(void);
/** @violates @ref GPT_PBCFG_C_REF_5 External variables and functions should only appear in one file*/
extern void Gpt_Cbk_1ms_Core1(void);
/** @} */
#define GPT_STOP_SEC_CODE
/** @violates @ref GPT_PBCFG_C_REF_1 Only preprocessor statements and comments before "#include" */
/** @violates @ref GPT_PBCFG_C_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"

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

#define GPT_START_SEC_CONFIG_DATA_UNSPECIFIED
/** @violates @ref GPT_PBCFG_C_REF_1 Only preprocessor statements and comments before '#include' */
/** @violates @ref GPT_PBCFG_C_REF_2 Precautions to prevent the contents of a header file being included twice.*/
#include "Gpt_MemMap.h"
/** @violates @ref GPT_PBCFG_C_REF_3 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
*   significance and case sensitivity are supported for external identifiers. */
static const Gpt_ChannelConfigType Gpt_InitChannelPB[GPT_HW_CHANNEL_NUM] =
{
    {   /*GPT_WAKEUP configuration data*/
        (boolean)TRUE, /* Wakeup capability */
        NULL_PTR, /* Channel notification */
#if ((GPT_WAKEUP_FUNCTIONALITY_API == STD_ON) && (GPT_REPORT_WAKEUP_SOURCE == STD_ON))
        (EcuM_WakeupSourceType)((uint32)((uint32)1<<0)), /* Wakeup information */
#endif
        (Gpt_ValueType)(4294967295U), /* Maximum ticks value*/
        (Gpt_ChannelModeType)(GPT_CH_MODE_ONESHOT), /* Timer mode:continous/one-shot */
        {
            (uint8)(TMR32_4_CH_0), /* GPT physical channel no. */
            (uint8)(GPT_TMR32_MODULE), /* hardware module ID */
            (boolean)TRUE, /* Freeze Enable */
        }
    },

    {   /*GPT_McalDelay configuration data*/
        (boolean)FALSE, /* Wakeup capability */
        &Mcal_DelayTimerOverFlw_Cbk, /* Channel notification */
#if ((GPT_WAKEUP_FUNCTIONALITY_API == STD_ON) && (GPT_REPORT_WAKEUP_SOURCE == STD_ON))
        (EcuM_WakeupSourceType)0U, /* Wakeup information */
#endif
        (Gpt_ValueType)(4294967295U), /* Maximum ticks value*/
        (Gpt_ChannelModeType)(GPT_CH_MODE_CONTINUOUS), /* Timer mode:continous/one-shot */
        {
            (uint8)(TMR32_5_CH_0), /* GPT physical channel no. */
            (uint8)(GPT_TMR32_MODULE), /* hardware module ID */
            (boolean)(FALSE), /* Freeze Enable */
        }
    },

    {   /*Os_Tick configuration data*/
        (boolean)FALSE, /* Wakeup capability */
        &Gpt_Cbk_1ms, /* Channel notification */
#if ((GPT_WAKEUP_FUNCTIONALITY_API == STD_ON) && (GPT_REPORT_WAKEUP_SOURCE == STD_ON))
        (EcuM_WakeupSourceType)0U, /* Wakeup information */
#endif
        (Gpt_ValueType)(4294967295U), /* Maximum ticks value*/
        (Gpt_ChannelModeType)(GPT_CH_MODE_CONTINUOUS), /* Timer mode:continous/one-shot */
        {
            (uint8)(TMR32_6_CH_0), /* GPT physical channel no. */
            (uint8)(GPT_TMR32_MODULE), /* hardware module ID */
            (boolean)TRUE, /* Freeze Enable */
        }
    },

    {   /*GPT_WDG_Trigger0 configuration data*/
        (boolean)FALSE, /* Wakeup capability */
        &Wdg_Cbk_GptNotification0, /* Channel notification */
#if ((GPT_WAKEUP_FUNCTIONALITY_API == STD_ON) && (GPT_REPORT_WAKEUP_SOURCE == STD_ON))
        (EcuM_WakeupSourceType)0U, /* Wakeup information */
#endif
        (Gpt_ValueType)(4294967295U), /* Maximum ticks value*/
        (Gpt_ChannelModeType)(GPT_CH_MODE_CONTINUOUS), /* Timer mode:continous/one-shot */
        {
            (uint8)(TMR32_7_CH_0), /* GPT physical channel no. */
            (uint8)(GPT_TMR32_MODULE), /* hardware module ID */
            (boolean)TRUE, /* Freeze Enable */
        }
    },

    {   /*GPT_WDG_Trigger1 configuration data*/
        (boolean)FALSE, /* Wakeup capability */
        &Wdg_Cbk_GptNotification1, /* Channel notification */
#if ((GPT_WAKEUP_FUNCTIONALITY_API == STD_ON) && (GPT_REPORT_WAKEUP_SOURCE == STD_ON))
        (EcuM_WakeupSourceType)0U, /* Wakeup information */
#endif
        (Gpt_ValueType)(4294967295U), /* Maximum ticks value*/
        (Gpt_ChannelModeType)(GPT_CH_MODE_CONTINUOUS), /* Timer mode:continous/one-shot */
        {
            (uint8)(TMR32_8_CH_0), /* GPT physical channel no. */
            (uint8)(GPT_TMR32_MODULE), /* hardware module ID */
            (boolean)TRUE, /* Freeze Enable */
        }
    },

    {   /*GPT_Test configuration data*/
        (boolean)FALSE, /* Wakeup capability */
        &Gpt_Cbk1_GptNotification, /* Channel notification */
#if ((GPT_WAKEUP_FUNCTIONALITY_API == STD_ON) && (GPT_REPORT_WAKEUP_SOURCE == STD_ON))
        (EcuM_WakeupSourceType)0U, /* Wakeup information */
#endif
        (Gpt_ValueType)(4294967295U), /* Maximum ticks value*/
        (Gpt_ChannelModeType)(GPT_CH_MODE_CONTINUOUS), /* Timer mode:continous/one-shot */
        {
            (uint8)(TMR32_9_CH_0), /* GPT physical channel no. */
            (uint8)(GPT_TMR32_MODULE), /* hardware module ID */
            (boolean)TRUE, /* Freeze Enable */
        }
    },

    {   /*Os_Tick_Core1 configuration data*/
        (boolean)FALSE, /* Wakeup capability */
        &Gpt_Cbk_1ms_Core1, /* Channel notification */
#if ((GPT_WAKEUP_FUNCTIONALITY_API == STD_ON) && (GPT_REPORT_WAKEUP_SOURCE == STD_ON))
        (EcuM_WakeupSourceType)0U, /* Wakeup information */
#endif
        (Gpt_ValueType)(4294967295U), /* Maximum ticks value*/
        (Gpt_ChannelModeType)(GPT_CH_MODE_CONTINUOUS), /* Timer mode:continous/one-shot */
        {
            (uint8)(TMR32_10_CH_0), /* GPT physical channel no. */
            (uint8)(GPT_TMR32_MODULE), /* hardware module ID */
            (boolean)TRUE, /* Freeze Enable */
        }
    }


};

/*PostBuild configuration structure.*/
/** @violates @ref GPT_PBCFG_C_REF_4 Violates MISRA 2004 Required Rule 8.10 could be made static*/
const Gpt_ConfigType  GptChannelConfigSet =
{
    (Gpt_ChannelType)7U,
    &Gpt_InitChannelPB,
    /*Hardware to logic channel mapping.*/
    {
        GptConf_GptChannelConfiguration_GPT_WAKEUP, /*mapping of TMR32_4_CH_0*/
        GptConf_GptChannelConfiguration_GPT_McalDelay, /*mapping of TMR32_5_CH_0*/
        GptConf_GptChannelConfiguration_Os_Tick, /*mapping of TMR32_6_CH_0*/
        GptConf_GptChannelConfiguration_GPT_WDG_Trigger0, /*mapping of TMR32_7_CH_0*/
        GptConf_GptChannelConfiguration_GPT_WDG_Trigger1, /*mapping of TMR32_8_CH_0*/
        GptConf_GptChannelConfiguration_GPT_Test, /*mapping of TMR32_9_CH_0*/
        GptConf_GptChannelConfiguration_Os_Tick_Core1, /*mapping of TMR32_10_CH_0*/
        GPT_CHN_NOT_USED, /*mapping of TMR32_11_CH_0*/
    }
};

#define GPT_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/** @violates @ref GPT_PBCFG_C_REF_1 Only preprocessor statements and comments before '#include' */
/** @violates @ref GPT_PBCFG_C_REF_2 Precautions to prevent the contents of a header file being included twice.*/
#include "Gpt_MemMap.h"



#ifdef __cplusplus
}
#endif

