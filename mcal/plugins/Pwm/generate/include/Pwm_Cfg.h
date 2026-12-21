/**
*   @file       Pwm_Cfg.h
*   @version    1.0.0
*
*   @brief      AUTOSAR Pwm - Pwm configuration file.
*   @details    Precompile parameters and extern configuration.
*
*   @addtogroup PWM_MODULE
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Ftm
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef PWM_CFG_H
#define PWM_CFG_H

#ifdef __cplusplus
extern "C" {
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Pwm_Cfg_H_REF_1
* Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to
* prevent the contents of a header file being included twice. All header files are
* protected against multiple inclusions.
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not
* rely on the significance of more than 31 characters.
* This is not a violation since all the compilers used interpret the identifiers correctly.
*
* @section Pwm_Cfg_H_REF_4
* Violates MISRA 2004 Required Rule 8.7, Objects shall be defined at block scope if they
* are accessed from within a sigle function.
* These symbols are used in the entire driver.
*
* @section [global]
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure
* that 31 character significance and case sensitivity are supported for external identifiers.
* Compilers and linkers checked. Feature is supported
*/

/*==================================================================================================
*                                         INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/** @violates @ref Pwm_Cfg_H_REF_1 MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
#include "Platform_Types.h"

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @{
* @file           Pwm_Cfg.h
*/
#define PWM_CFG_VENDOR_ID                         212
#define PWM_CFG_MODULE_ID                         121
#define PWM_CFG_AR_RELEASE_MAJOR_VERSION          4
#define PWM_CFG_AR_RELEASE_MINOR_VERSION          4
#define PWM_CFG_AR_RELEASE_REVISION_VERSION       0
#define PWM_CFG_SW_MAJOR_VERSION                  1
#define PWM_CFG_SW_MINOR_VERSION                  0
#define PWM_CFG_SW_PATCH_VERSION                  7
/**@}*/

/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       PLATFORM SPECIFIC DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/
/**
* @brief      Pwm Pre Compile Switch
*/
/**
 *   @brief Pre-compile configuration constants
 */
[!IF " (IMPLEMENTATION_CONFIG_VARIANT='VariantPreCompile' ) and (variant:size()<=1)"!]
#define PWM_PRECOMPILE_SUPPORT          (STD_ON)
[!ELSE!]
#define PWM_PRECOMPILE_SUPPORT          (STD_OFF)
[!ENDIF!]

/**
* @brief      Switch to indicate that Pwm_DeInit API is supported
*
*/
#define PWM_DE_INIT_API                           ([!IF "PwmConfigurationOfOptApiServices/PwmDeInitApi"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief      Switch to indicate that Pwm_GetOutputState API is supported
*
*/
#define PWM_GET_OUTPUT_STATE_API                  (STD_OFF)

/**
* @brief      Switch to indicate that Pwm_SetDutyCycle API is supported
*
*/
#define PWM_SET_DUTY_CYCLE_API                    ([!IF "PwmConfigurationOfOptApiServices/PwmSetDutyCycle"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief      Switch to indicate that Pwm_SetOutputToIdle API is supported
*
*/
#define PWM_SET_OUTPUT_TO_IDLE_API                ([!IF "PwmConfigurationOfOptApiServices/PwmSetOutputToIdle"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief      Switch to indicate that Pwm_SetPeriodAndDuty API is supported
*
*/
#define PWM_SET_PERIOD_AND_DUTY_API               ([!IF "PwmConfigurationOfOptApiServices/PwmSetPeriodAndDuty"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief      Switch to indicate that Pwm_GetVersionInfo API is supported
*
*/
#define PWM_VERSION_INFO_API                      ([!IF "PwmConfigurationOfOptApiServices/PwmVersionInfoApi"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief      Switch for enabling the development error detection.
*
*/
#define PWM_DEV_ERROR_DETECT                      ([!IF "PwmGeneral/PwmDevErrorDetect"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief      Switch for enabling the parameter check.
*
*/
#define PWM_PARAM_CHECK                           ([!IF "PwmGeneral/PwmParaCheck"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief      Switch to indicate that the notifications are supported
*
*/

#define PWM_INTERRUPT_SUPPORTED                 ([!IF "ecu:get('Pwm.PwmConfig.PWM_INTERRUPT_SUPPORTED')='STD_ON'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])



/* @brief single channel interrupt */
#define PWM_FTM_MODULE_SINGLE_INTERRUPT         ([!IF "PwmGeneral/PwmNotificationSupported"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief      Specifies the InstanceId of this module instance.
* @details    Specifies the InstanceId of this module instance.
*             If only one instance is present it shall have the Id 0.
*             Not used in the current implementation
*
*/
#define PWM_INDEX                                 ([!"PwmGeneral/PwmIndex "!]U)

/**
* @brief      Switch for enabling Pwm_SetPhaseShift API
*
*/
#define PWM_ENABLE_PHASE_SHIFT                   (STD_OFF)

/**
* @brief      PWM STL enable
*
*/
[!SELECT "PwmConfigSet"!][!SELECT "PwmChannelConfigSet"!][!//
[!VAR "STLenable" = "0"!][!//
[!LOOP "PwmChannel/*"!]
    [!IF "PwmLoopBackCheck"!][!//
        [!VAR "STLenable" = "1"!][!BREAK!][!//
    [!ENDIF!][!//
[!ENDLOOP!]
#define PWM_ENABLE_LOOPBACK_CHECK ([!IF "$STLenable = 1"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])
[!ENDSELECT!][!ENDSELECT!][!//

/**
* @brief Symbolic Names for configured channels - legacy
*/
[!SELECT "PwmConfigSet"!][!SELECT "PwmChannelConfigSet"!]
[!VAR "STLenable" = "0"!][!//
[!LOOP "PwmChannel/*"!]
[!VAR "channelName" = "node:name(.)"!][!//
[!VAR "channelId" = "PwmChannelId"!][!//
#define PwmConf_PwmChannel_[!"$channelName"!] ((Pwm_ChannelType)[!"$channelId"!]U)
[!ENDLOOP!][!//
[!ENDSELECT!][!ENDSELECT!][!//


[!SELECT "PwmConfigSet"!][!SELECT "PWMModuleConfig"!][!//
[!/*WARNING!] INFO : Entering PWMModuleConfig context [!ENDWARNING*/!][!//
#define PWM_1 0U
#define PWM_2 1U
[!VAR "pwm1_used" = "0"!][!//
[!VAR "pwm2_used" = "0"!][!//
[!LOOP "PwmModule/*"!][!//
[!IF "(FtmModule) = 'PWM_1'"!][!//
[!VAR "pwm1_used" = "1"!][!//
[!SELECT "node:ref(PwmMcuClockReferencePoint)"!][!//
[!VAR "PWMFrequency" = "McuClockReferencePointFrequency"!][!//
#define PWM1_CLK_SEL_HZ       ((uint32)([!"num:i($PWMFrequency)"!]))
[!ENDSELECT!][!//
[!ENDIF!][!//

[!IF "(FtmModule) = 'PWM_2'"!][!//
[!VAR "pwm2_used" = "1"!][!//
[!SELECT "node:ref(PwmMcuClockReferencePoint)"!][!//
[!VAR "PWMFrequency" = "McuClockReferencePointFrequency"!][!//
#define PWM2_CLK_SEL_HZ       ((uint32)([!"num:i($PWMFrequency)"!]))
[!ENDSELECT!][!//
[!ENDIF!]
[!ENDLOOP!][!//
#define PWM_1_USED  [!WS "1"!][!IF "num:i($pwm1_used) = '0'"!](STD_OFF)[!ELSE!](STD_ON)[!ENDIF!]
#define PWM_2_USED  [!WS "1"!][!IF "num:i($pwm2_used) = '0'"!](STD_OFF)[!ELSE!](STD_ON)[!ENDIF!]
[!ENDSELECT!][!ENDSELECT!][!//
[!CR!]
[!SELECT "PwmConfigSet"!][!SELECT "PWMModuleConfig"!][!//
[!LOOP "PwmModule/*"!]
[!VAR "ModuleName" = "(FtmModule)"!][!//
[!VAR "ModuleNumber" = "substring-after($ModuleName, 'PWM_')"!][!//
[!LOOP "PwmFtmChannels/*"!]
[!VAR "ChannelId" = "(PwmFtmChannelId)"!][!//
[!VAR "ChannelIndex" = "substring-after((PwmFtmChannelId), 'CH_')"!][!//
[!VAR "ModuleNumberTemp" = "$ModuleNumber - 1"!][!//
[!VAR "FinalIndex" = "$ModuleNumberTemp * 8 + $ChannelIndex"!][!//
[!VAR "FinalIndexInt" = "substring-before($FinalIndex, '.')"!][!//
#define [!"$ChannelId"!]_USED 1U
#if [!"$ChannelId"!]_USED
#define [!"$ChannelId"!]_INDEX [!"$FinalIndexInt"!]
#endif
[!ENDLOOP!]
[!ENDLOOP!]
[!ENDSELECT!][!ENDSELECT!][!//


/** @brief Defines the maximum value of the period - this value is hardware/platform dependent */
#define PWM_MAX_PERIOD                  (0xFFFFU)

#define PWM_FTM_MODULE_CHANNELS_NO      (16U)

#define PWM_FTM_MODULE_NO               (2U)
/*==================================================================================================
*                                       GLOBAL CONSTANTS
==================================================================================================*/
[!IF "((IMPLEMENTATION_CONFIG_VARIANT != 'VariantPostBuild') and (variant:size()>1)) or (IMPLEMENTATION_CONFIG_VARIANT = 'VariantPostBuild')"!]
[!NOCODE!][!//
[!VAR "configName" = "'Pwm_Config'"!][!//
/* @violates @ref Pwm_Cfg_H_REF_1 MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
[!CODE!][!//
#define PWM_CONF_PB \
[!ENDCODE!][!//
[!IF "var:defined('postBuildVariant')"!][!//
    [!VAR "variantIndex"="0"!][!//
    [!VAR "variantNumber"="variant:size()"!][!//
    [!LOOP "variant:all()"!][!VAR "variantIndex"="$variantIndex + 1"!][!//
    [!//
        [!CODE!][!WS4!]extern const  Pwm_Config_[!"."!];[!IF "$variantIndex < $variantNumber"!]\[!ENDIF!][!CR!][!ENDCODE!]
    [!ENDLOOP!][!//
[!ELSE!][!//
    [!CODE!][!WS4!]extern const Pwm_ConfigType Pwm_Config;[!CR!][!ENDCODE!]
[!ENDIF!][!//
[!ENDNOCODE!][!//
[!ENDIF!]

/*==================================================================================================
*                                              ENUMS
==================================================================================================*/


/*==================================================================================================
*                                  STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
* @brief      Pwm Period type (the value of the period is platform dependent and thus configurable)
* @implements Pwm_PeriodType_typedef
*/
typedef uint32 Pwm_PeriodType;

/*==================================================================================================
*                                  GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*                                      FUNCTION PROTOTYPES
==================================================================================================*/


#ifdef __cplusplus
}
#endif

#endif    /*PWM_CFG_H*/

