/**
*   @file           Pwm_Ftm.h
*   @version        1.0.0
*
*   @brief          AUTOSAR Pwm - Pwm Ftm API.
*   @details        Pwm Ftm API.
*
*   @addtogroup     PWM_MODULE
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           :
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef PWM_FTM_H
#define PWM_FTM_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Pwm_Ftm_H_REF_1
* Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to prevent the
* contents of a header file being included twice
* This is not a violation since all header files are protected against multiple inclusions
*
* @section Pwm_Ftm_H_REF_2
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not
* rely on the significance of more than 31 characters.
* This is not a violation since all the compilers used interpret the identifiers correctly.
*
* @section Pwm_Ftm_H_REF_3
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure
* that 31 character significance and case sensitivity are supported for external identifiers.
* This is not a violation since all the compilers used interpret the identifiers correctly.
*
*/

/*===============================================================================================
*                                         INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
===============================================================================================*/
#include "Pwm_Ftm_Types.h"
#include "Diag_Cfg.h"
/*===============================================================================================
*                               SOURCE FILE VERSION INFORMATION
===============================================================================================*/
/**
* @{
* @file           Pwm_Ftm.h
*/
#define PWM_FTM_VENDOR_ID                         212
#define PWM_FTM_MODULE_ID                         121
#define PWM_FTM_AR_RELEASE_MAJOR_VERSION          4
#define PWM_FTM_AR_RELEASE_MINOR_VERSION          4
#define PWM_FTM_AR_RELEASE_REVISION_VERSION       0
#define PWM_FTM_SW_MAJOR_VERSION                  1
#define PWM_FTM_SW_MINOR_VERSION                  0
#define PWM_FTM_SW_PATCH_VERSION                  7
/**@}*/

/*===============================================================================================
*                                      FILE VERSION CHECKS
===============================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
/* Check if source file and PWM header file are of the same vendor */
#if (PWM_FTM_VENDOR_ID != PWM_FTM_TYPES_VENDOR_ID)
    #error "Pwm_Ftm.h and Pwm_Ftm_Types.h have different vendor ids"
#endif

/* Check if source file and PWM header file are of the same Autosar version */
#if ((PWM_FTM_AR_RELEASE_MAJOR_VERSION    != PWM_FTM_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (PWM_FTM_AR_RELEASE_MINOR_VERSION    != PWM_FTM_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (PWM_FTM_AR_RELEASE_REVISION_VERSION != PWM_FTM_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Pwm_Ftm.h and Pwm_Ftm_Types.h are different"
#endif

/* Check if source file and PWM header file are of the same software version */
#if ((PWM_FTM_SW_MAJOR_VERSION != PWM_FTM_TYPES_SW_MAJOR_VERSION) || \
     (PWM_FTM_SW_MINOR_VERSION != PWM_FTM_TYPES_SW_MINOR_VERSION) || \
     (PWM_FTM_SW_PATCH_VERSION != PWM_FTM_TYPES_SW_PATCH_VERSION))
#error "Software Version Numbers of Pwm_Ftm.h and Pwm_Ftm_Types.h are different"
#endif
#endif
/*===============================================================================================
*                                           CONSTANTS
===============================================================================================*/


/*===============================================================================================
*                                       DEFINES AND MACROS
===============================================================================================*/

/**
* @brief          Defines the value for the running state of each FTM channel
*/
#define PWM_CHANNEL_RUNNING         ((uint8)1)

/**
* @brief          Defines the value for the idle state of each FTM channel
*/
#define PWM_CHANNEL_IDLE            ((uint8)0)

/**
* @brief          Defines the value for the idle state of each FTM channel
*/
#define PWM_CHANNEL_OUTPUT_FORCED  ((uint8)2)

// #define PWM_DEBUG
/*===============================================================================================
*                                             ENUMS
===============================================================================================*/


/*===============================================================================================
*                                 STRUCTURES AND OTHER TYPEDEFS
===============================================================================================*/

/*===============================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
===============================================================================================*/


/*===============================================================================================
*                                     FUNCTION PROTOTYPES
===============================================================================================*/
#define PWM_START_SEC_CODE
/*
* @violates @ref Pwm_Ftm_H_REF_1 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"

void Pwm_Ftm_Init
(
    const Pwm_Ftm_ConfigType* pFtmIpConfig
);

/*=============================================================================================*/
#if (PWM_DE_INIT_API == STD_ON)
void Pwm_Ftm_DeInit
(
    const Pwm_Ftm_ConfigType* pFtmIpConfig
);
#endif /* (PWM_DE_INIT_API == STD_ON) */

/*=============================================================================================*/
#if ((PWM_SET_DUTY_CYCLE_API == STD_ON))
PWM_Err_StatusType Pwm_Ftm_SetDutyCycle
(
    Pwm_Ftm_ChannelType         u8ChannelId,
    uint16                      u16DutyCycle
);
#endif /* ((PWM_SET_DUTY_CYCLE_API == STD_ON) || (PWM_SET_DUTY_CYCLE_NO_UPDATE_API == STD_ON)) */

/*=============================================================================================*/
#if ((PWM_SET_PERIOD_AND_DUTY_API == STD_ON))
PWM_Err_StatusType Pwm_Ftm_SetPeriodAndDuty
(
    Pwm_Ftm_ChannelType         u8ChannelId,
    Pwm_PeriodType              SetPeriod,
    uint16                      SetDutyCycle
);
#endif /* ((PWM_SET_PERIOD_AND_DUTY_API == STD_ON) || (PWM_SET_PERIOD_AND_DUTY_NO_UPDATE_API == STD_ON)) */

/*=============================================================================================*/

void Pwm_Ftm_DisableInterrupt
(
    Pwm_Ftm_ChannelType u8HwChannel
);

/*=============================================================================================*/
#if (PWM_INTERRUPT_SUPPORTED == STD_ON)
void Pwm_Ftm_EnableInterrupt
(
    Pwm_Ftm_ChannelType u8HwChannel
);
#endif /* (PWM_INTERRUPT_SUPPORTED == STD_ON) */

#if (PWM_INTERRUPT_SUPPORTED == STD_ON)
void Pwm_Ftm_ProcessCombineInterrupt(Pwm_Ftm_ConfigType* pFtmIpConfig);

void Pwm_Ftm_ProcessSingleInterrupt(Pwm_Ftm_ConfigType* pFtmIpConfig);
#endif
#if (CDD_PWM_STL == STD_ON)
#if ((PWM_ENABLE_LOOPBACK_CHECK == STD_ON))
void PWM_Ftm_STL_Loopback_Set(Pwm_Ftm_ChannelType u8HwChannel, boolean enable);
void PWM_Ftm_STL_ERR_Inject(Pwm_Ftm_ChannelType u8HwChannel, boolean enable);
#endif
#endif
/*=============================================================================================*/
#if ((PWM_ENABLE_PHASE_SHIFT == STD_ON))
void Pwm_Ftm_SetPhaseShift
(
    uint8                       u8IdxChannelConfig,
    uint16                      u16Period,
    uint16                      u16PhaseShift,
    const Pwm_Ftm_ConfigType*  pFtmIpConfig
);
#endif /* ((PWM_ENABLE_PHASE_SHIFT == STD_ON) || (PWM_SET_PHASE_SHIFT_NO_UPDATE_API == STD_ON)) */

#if ((PWM_SET_OUTPUT_TO_IDLE_API == STD_ON))
void Pwm_Ftm_SetOutputIdle(Pwm_Ftm_ChannelType u8HwChannel);
#endif /* PWM_SET_OUTPUT_TO_IDLE_API  */

#define PWM_STOP_SEC_CODE
/*
* @violates @ref Pwm_Ftm_H_REF_1 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"


#ifdef __cplusplus
}
#endif

#endif  /* PWM_FTM_H */
/** @} */
