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

#define PWM_PRECOMPILE_SUPPORT          (STD_OFF)


/**
* @brief      Switch to indicate that Pwm_DeInit API is supported
*
*/
#define PWM_DE_INIT_API                           (STD_ON)

/**
* @brief      Switch to indicate that Pwm_GetOutputState API is supported
*
*/
#define PWM_GET_OUTPUT_STATE_API                  (STD_OFF)

/**
* @brief      Switch to indicate that Pwm_SetDutyCycle API is supported
*
*/
#define PWM_SET_DUTY_CYCLE_API                    (STD_ON)

/**
* @brief      Switch to indicate that Pwm_SetOutputToIdle API is supported
*
*/
#define PWM_SET_OUTPUT_TO_IDLE_API                (STD_ON)

/**
* @brief      Switch to indicate that Pwm_SetPeriodAndDuty API is supported
*
*/
#define PWM_SET_PERIOD_AND_DUTY_API               (STD_ON)

/**
* @brief      Switch to indicate that Pwm_GetVersionInfo API is supported
*
*/
#define PWM_VERSION_INFO_API                      (STD_OFF)

/**
* @brief      Switch for enabling the development error detection.
*
*/
#define PWM_DEV_ERROR_DETECT                      (STD_ON)

/**
* @brief      Switch for enabling the parameter check.
*
*/
#define PWM_PARAM_CHECK                           (STD_OFF)

/**
* @brief      Switch to indicate that the notifications are supported
*
*/

#define PWM_INTERRUPT_SUPPORTED                 (STD_OFF)



/* @brief single channel interrupt */
#define PWM_FTM_MODULE_SINGLE_INTERRUPT         (STD_OFF)

/**
* @brief      Specifies the InstanceId of this module instance.
* @details    Specifies the InstanceId of this module instance.
*             If only one instance is present it shall have the Id 0.
*             Not used in the current implementation
*
*/
#define PWM_INDEX                                 (0U)

/**
* @brief      Switch for enabling Pwm_SetPhaseShift API
*
*/
#define PWM_ENABLE_PHASE_SHIFT                   (STD_OFF)

/**
* @brief      PWM STL enable
*
*/

    
            
#define PWM_ENABLE_LOOPBACK_CHECK (STD_ON)

/**
* @brief Symbolic Names for configured channels - legacy
*/


#define PwmConf_PwmChannel_PwmChannel_0 ((Pwm_ChannelType)0U)

#define PwmConf_PwmChannel_PwmChannel_1 ((Pwm_ChannelType)1U)


#define PWM_1 0U
#define PWM_2 1U

#define PWM2_CLK_SEL_HZ       ((uint32)(24000000))

#define PWM_1_USED   (STD_OFF)
#define PWM_2_USED   (STD_ON)




#define PWM_2_CH_1_USED 1U
#if PWM_2_CH_1_USED
#define PWM_2_CH_1_INDEX 9
#endif

#define PWM_2_CH_4_USED 1U
#if PWM_2_CH_4_USED
#define PWM_2_CH_4_INDEX 12
#endif




/** @brief Defines the maximum value of the period - this value is hardware/platform dependent */
#define PWM_MAX_PERIOD                  (0xFFFFU)

#define PWM_FTM_MODULE_CHANNELS_NO      (16U)

#define PWM_FTM_MODULE_NO               (2U)
/*==================================================================================================
*                                       GLOBAL CONSTANTS
==================================================================================================*/

#define PWM_CONF_PB \
 extern const Pwm_ConfigType Pwm_Config;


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

