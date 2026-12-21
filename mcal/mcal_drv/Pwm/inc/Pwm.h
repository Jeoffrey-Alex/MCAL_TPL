/**
*   @file           Pwm.h
*   @implements     Pwm.h_Artifact
*   @version        1.0.0
*
*   @brief          AUTOSAR Pwm - Pwm module API header.
*   @details        Pwm module API header.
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

#ifndef PWM_H
#define PWM_H

#ifdef __cplusplus
extern "C" {
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Pwm_H_REF_1
* Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to prevent the
* contents of a header file being included twice
* This is not a violation since all header files are protected against multiple inclusions
*
* @section Pwm_H_REF_2
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not
* rely on the significance of more than 31 characters.
* This is not a violation since all the compilers used interpret the identifiers correctly.
*
* @section Pwm_H_REF_3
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
/*
* @file           Pwm.h
*/
/*
* @violates @ref Pwm_H_REF_1 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Std_Types.h"
/*
* @violates @ref Pwm_H_REF_1 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_Cfg.h"
#include "Pwm_Ftm.h"
#include "Pwm_Ftm_Types.h"
#include "Mcal.h"
/*===============================================================================================
*                               SOURCE FILE VERSION INFORMATION
===============================================================================================*/
/**
* @{
* @file           Pwm.h
*/
#define PWM_VENDOR_ID                       212
#define PWM_MODULE_ID                       121
#define PWM_AR_RELEASE_MAJOR_VERSION        4
#define PWM_AR_RELEASE_MINOR_VERSION        4
#define PWM_AR_RELEASE_REVISION_VERSION     0
#define PWM_SW_MAJOR_VERSION                1
#define PWM_SW_MINOR_VERSION                0
#define PWM_SW_PATCH_VERSION                7
/**@}*/

/*===============================================================================================
*                                      FILE VERSION CHECKS
===============================================================================================*/

#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
/* Check if header file and Std_Types.h are of the same Autosar version */
#if ((PWM_AR_RELEASE_MAJOR_VERSION != STD_AR_RELEASE_MAJOR_VERSION) || \
     (PWM_AR_RELEASE_MINOR_VERSION != STD_AR_RELEASE_MINOR_VERSION))
    #error "AutoSar Version Numbers of Pwm.h and Std_Types.h are different"
#endif

/* Check if header file and Mcal.h are of the same Autosar version */
#if ((PWM_AR_RELEASE_MAJOR_VERSION != MCAL_AR_RELEASE_MAJOR_VERSION) || \
     (PWM_AR_RELEASE_MINOR_VERSION != MCAL_AR_RELEASE_MINOR_VERSION))
    #error "AutoSar Version Numbers of Pwm.h and Mcal.h are different"
#endif

/* Check if header file and Pwm_Ipw_Types header file are of the same vendor */
#if (PWM_VENDOR_ID != PWM_FTM_TYPES_VENDOR_ID)
    #error "Pwm.h and Pwm_Ftm_Types.h have different vendor ids"
#endif
/* Check if header file and Pwm_Ipw_Types header file are of the same Autosar version */
#if ((PWM_AR_RELEASE_MAJOR_VERSION    != PWM_FTM_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (PWM_AR_RELEASE_MINOR_VERSION    != PWM_FTM_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (PWM_AR_RELEASE_REVISION_VERSION != PWM_FTM_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Pwm.h and Pwm_Ftm_Types.h are different"
#endif
/* Check if header file and Pwm_Ipw_Types header file are of the same software version */
#if ((PWM_SW_MAJOR_VERSION != PWM_FTM_TYPES_SW_MAJOR_VERSION) || \
     (PWM_SW_MINOR_VERSION != PWM_FTM_TYPES_SW_MINOR_VERSION) || \
     (PWM_SW_PATCH_VERSION != PWM_FTM_TYPES_SW_PATCH_VERSION))
    #error "Software Version Numbers of Pwm.h and Pwm_Ftm_Types.h are different"
#endif

/* Check if header file and Pwm_Cfg header file are of the same vendor */
#if (PWM_VENDOR_ID != PWM_CFG_VENDOR_ID)
    #error "Pwm.h and Pwm_Cfg.h have different vendor ids"
#endif
/* Check if header file and Pwm_Cfg header file are of the same Autosar version */
#if ((PWM_AR_RELEASE_MAJOR_VERSION    != PWM_CFG_AR_RELEASE_MAJOR_VERSION) || \
     (PWM_AR_RELEASE_MINOR_VERSION    != PWM_CFG_AR_RELEASE_MINOR_VERSION) || \
     (PWM_AR_RELEASE_REVISION_VERSION != PWM_CFG_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Pwm.h and Pwm_Cfg.h are different"
#endif
/* Check if header file and Pwm_Cfg header file are of the same software version */
#if ((PWM_SW_MAJOR_VERSION != PWM_CFG_SW_MAJOR_VERSION) || \
     (PWM_SW_MINOR_VERSION != PWM_CFG_SW_MINOR_VERSION) )
    #error "Software Version Numbers of Pwm.h and Pwm_Cfg.h are different"
#endif
#endif
/*===============================================================================================
*                                           Generate by Config
===============================================================================================*/

/*===============================================================================================
*                                       DEFINES AND MACROS
===============================================================================================*/
/**
* @brief            100% dutycycle
* @details          Errors and exceptions that will be detected by the PWM driver generated when
*                   Pwm_SetDutyCycle or Pwm_SetPeriodAndDuty are called with a value for dutycyle
*                   out of valid range [0x0000, 0x8000]
*/
#define PWM_DUTY_CYCLE_100              ((uint16)0x8000U)


/**
* @brief            API Pwm_Init service called with wrong parameter
* @details          Errors and exceptions that will be detected by the PWM driver
* @implements       Pwm_ErrorIds_define AUTOSAR
*/
#define PWM_E_INIT_FAILED               (0x10U)

/**
* @brief            API service used without module initialization
* @details          Errors and exceptions that will be detected by the PWM driver
* @implements       Pwm_ErrorIds_define AUTOSAR
*/
#define PWM_E_UNINIT                    (0x11U)

/**
* @brief            API service used with an invalid channel Identifier
* @details          Errors and exceptions that will be detected by the PWM driver
* @implements       Pwm_ErrorIds_define AUTOSAR
*/
#define PWM_E_PARAM_CHANNEL             (0x12U)

/**
* @brief            Usage of unauthorized PWM service on PWM channel configured a fixed period
* @details          Errors and exceptions that will be detected by the PWM driver
* @implements       Pwm_ErrorIds_define AUTOSAR
*/
#define PWM_E_PEROID_RANGE              (0x13U)

/**
* @brief            API Pwm_Init service called while the PWM driver has already been initialised
* @details          Errors and exceptions that will be detected by the PWM driver
* @implements       Pwm_ErrorIds_define AUTOSAR
*/

#define PWM_E_ALREADY_INITIALIZED       (0x14U)
/**
* @brief            Generated when a NULL pointer is passed to Pwm_GetVersionInfo function
* @details          Errors and exceptions that will be detected by the PWM driver
* @implements       Pwm_ErrorIds_define AUTOSAR
*/
#define PWM_E_PARAM_POINTER             (0x15U)

/**
* @brief            Invalid polarity selected for edge notification
* @details          Will be generated when an invalid polarity, edge notification is requested for one pwm channel.
*                   Due to the limitations that are present in the eMIOS implementation not all
*                   the polarity notifications combinations can be supported.
* @implements       Pwm_ErrorIds_define AUTOSAR
*/
#define PWM_E_PARAM_NOTIFICATION                            (0x30U)

/**
* @brief            NULL function is configured as notification callback
* @details          Will be generated when a NULL function is configured as notification callback for
*                   one pwm channel and Pwm_EnableNotification is called for that channel
* @implements       Pwm_ErrorIds_define AUTOSAR
*/
#define PWM_E_PARAM_NOTIFICATION_NULL                       (0x31U)

/**
* @brief            Pwm_SetDutyCycle or Pwm_SetPeriodAndDuty called with invalid dutycycle range
* @details          Generated when Pwm_SetDutyCycle or Pwm_SetPeriodAndDuty are called with a value
*                   for dutycyle out of valid range [0x0000, 0x8000]
* @implements       Pwm_ErrorIds_define AUTOSAR
*/
#define PWM_E_DUTYCYCLE_RANGE                               (0x32U)

/**
* @brief            API service ID of Pwm_Init function
* @details          Parameters used when raising an error/exception
*/
#define PWM_INIT_ID                            (0x00U)

/**
* @brief            API service ID of Pwm_DeInit function
* @details          Parameters used when raising an error/exception
*/
#define PWM_DEINIT_ID                          (0x01U)

/**
* @brief            API service ID of Pwm_SetDutyCycle function
* @details          Parameters used when raising an error/exception
*/
#define PWM_SETDUTYCYCLE_ID                    (0x02U)

/**
* @brief            API service ID of Pwm_SetPeriodAndDuty function
* @details          Parameters used when raising an error/exception
*/
#define PWM_SETPERIODANDDUTY_ID                (0x03U)

/**
* @brief            API service ID of Pwm_SetOutputToIdle function
* @details          Parameters used when raising an error/exception
*/
#define PWM_SETOUTPUTTOIDLE_ID                 (0x04U)

/**
* @brief            API service ID of Pwm_DisableNotification function
* @details          Parameters used when raising an error/exception
*/
#define PWM_DISABLENOTIFICATION_ID             (0x06U)

/**
* @brief            API service ID of Pwm_EnableNotification function
* @details          Parameters used when raising an error/exception
*/
#define PWM_ENABLENOTIFICATION_ID              (0x07U)

/**
* @brief            API service ID of Pwm_GetVersionInfo function
* @details          Parameters used when raising an error/exception
*/
#define PWM_GETVERSIONINFO_ID                  (0x08U)

/*===============================================================================================
*                                             ENUMS
===============================================================================================*/
/**
* @brief        PWM channel class type
* @details      This field will specify what parameters can be altered for the selected channel
*
* @implements   Pwm_ChannelClassType_enumeration
*/
typedef enum
{
    /** @brief  The period and duty cycle can be altered */
    PWM_VARIABLE_PERIOD         = 0x00U,
    /** @brief  Only the duty cycle can be altered */
    PWM_FIXED_PERIOD            = 0x01U,
    /** @brief  Only the duty cycle can be altered */
    PWM_FIXED_PERIOD_SHIFTED    = 0x02U
} Pwm_ChannelClassType;
/*===============================================================================================
*                            STRUCTURES AND OTHER TYPEDEFS
===============================================================================================*/
/**
* @brief      Channel notification typedef
*/
typedef uint8 Pwm_ChannelType;
typedef uint8 Pwm_ModuleType;

/***********************************************************************************************/
/**
* @brief      Pwm high level configuration structure
* @implements Pwm_ConfigType_struct
*/
typedef struct
{
    const Pwm_Ftm_ConfigType * pFtmIpConfig;
} Pwm_ConfigType;

/*===============================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
===============================================================================================*/

#define PWM_START_SEC_CONFIG_DATA_UNSPECIFIED
/*
* @violates @ref Pwm_H_REF_1 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"
#if (PWM_PRECOMPILE_SUPPORT != STD_ON)
extern const Pwm_ConfigType Pwm_Config;
#endif
#define PWM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/*
* @violates @ref Pwm_H_REF_1 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"

/*===============================================================================================
                                     FUNCTION PROTOTYPES
===============================================================================================*/
#define PWM_START_SEC_CODE
/*
* @violates @ref Pwm_H_REF_1 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"

/*===============================================================================================*/

void Pwm_Init
(
    const Pwm_ConfigType* ConfigPtr
);

/*===============================================================================================*/

#if (PWM_DE_INIT_API == STD_ON)
void Pwm_DeInit(void);
#endif

/*===============================================================================================*/

#if (PWM_SET_DUTY_CYCLE_API == STD_ON)
void Pwm_SetDutyCycle
(
    Pwm_ChannelType ChannelId,
    uint16 u16DutyCycle
);
#endif

/*===============================================================================================*/

#if (PWM_SET_PERIOD_AND_DUTY_API == STD_ON)
void Pwm_SetPeriodAndDuty
(
    Pwm_ChannelType ChannelId,
    Pwm_PeriodType Period,
    uint16 u16DutyCycle
);
#endif


/*===============================================================================================*/

#if (PWM_INTERRUPT_SUPPORTED == STD_ON)
void Pwm_EnableNotification
(
    Pwm_ChannelType         ChannelNumber,
    Pwm_EdgeNotificationType  Notification
);
#endif

/*===============================================================================================*/

#if (PWM_INTERRUPT_SUPPORTED == STD_ON)
void Pwm_DisableNotification
(
    Pwm_ChannelType         ChannelNumber
);
#endif


/*===============================================================================================*/

#if (PWM_VERSION_INFO_API == STD_ON)
void Pwm_GetVersionInfo
(
    Std_VersionInfoType* pVersioninfo
);
#endif

/*===============================================================================================*/

#if (PWM_ENABLE_PHASE_SHIFT == STD_ON)
void Pwm_SetPhaseShift
(
    Pwm_ChannelType u8ChannelNumber,
    Pwm_PeriodType nPeriod,
    uint16 u16PhaseShift
);
#endif

#ifdef PWM_POWER_STATE_API
Std_ReturnType Pwm_SetPowerState(Pwm_PowerStateRequestResultType*pResult);
Std_ReturnType Pwm_GetCurrentPowerState(Pwm_PowerStateType*pCurrentPowerState,Pwm_PowerStateRequestResultType* pResult);
Std_ReturnType Pwm_GetTargetPowerState(Pwm_PowerStateType*pTargetPowerState,Pwm_PowerStateRequestResultType* pResult);
Std_ReturnType Pwm_PreparePowerState(Pwm_PowerStateType nPowerState,Pwm_PowerStateRequestResultType* pResult);
#endif

#ifdef PWM_GET_OUTPUT_STATE_API
Pwm_OutputStateType Pwm_GetOutputState(Pwm_ChannelType ChannelNumber);
#endif

#if ((PWM_SET_OUTPUT_TO_IDLE_API == STD_ON))
void Pwm_SetOutputToIdle(Pwm_ChannelType u8HwChannel);
#endif


#if (PWM_INTERRUPT_SUPPORTED ==STD_ON)
#if (PWM_1_USED == STD_ON)
extern ISR(PWM_Isr_1);
#endif

#if (PWM_2_USED == STD_ON)
extern ISR(PWM_Isr_2);
#endif
#endif


/*===============================================================================================*/

#define PWM_STOP_SEC_CODE
/*
* @violates @ref Pwm_H_REF_1 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"


#ifdef __cplusplus
}
#endif

#endif /* PWM_H */

/** @} */
