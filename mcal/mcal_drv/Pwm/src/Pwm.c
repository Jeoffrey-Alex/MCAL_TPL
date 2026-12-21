/**
*   @file           Pwm.c
*   @version        1.0.0
*
*   @brief          AUTOSAR Pwm - Pwm high level interface implementation.
*   @details        Pwm high level interface implementation.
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

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Pwm_C_REF_1
* Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements and comments
* before '#include'
* MemMap.h included after each section define in order to set the current memory section
*
* @section Pwm_C_REF_2
* Violates MISRA 2004 Required Rule 8.10, external ... could be made static
* The respective code could not be made static because of layers architecture design of the driver.
*
* @section Pwm_C_REF_3
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure 31 character
* significance and case sensitivity are supported for external identifiers.
* This is not a violation since all the compilers used interpret the identifiers correctly.
*
* @section Pwm_C_REF_4
* Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to prevent the
* contents of a header file being included twice
* This is not a violation since all header files are protected against multiple inclusions
*
* @section Pwm_C_REF_6
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not
* rely on the significance of more than 31 characters.
* This is not a violation since all the compilers used interpret the identifiers correctly.
*
* @section Pwm_C_REF_7
* Violates MISRA 2004 Required Rule 8.7, Objects shall be defined at block scope if they
* are accessed from within a sigle function.
* These symbols are used in the entire driver.
*/


/*===============================================================================================
*                                         INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
===============================================================================================*/
/*
* @file           Pwm.c
*/
#include "Pwm.h"
#include "Pwm_Ftm.h"
#include "Pwm_Cfg.h"
#if ((PWM_DEV_ERROR_DETECT == STD_ON))
#include "Det.h"
#endif

/*===============================================================================================
*                                        SOURCE FILE VERSION INFORMATION
===============================================================================================*/
/**
* @{
* @file           Pwm.c
*/
#define PWM_VENDOR_ID_C                         212
#define PWM_MODULE_ID                           121
#define PWM_AR_RELEASE_MAJOR_VERSION_C          4
#define PWM_AR_RELEASE_MINOR_VERSION_C          4
#define PWM_AR_RELEASE_REVISION_VERSION_C       0
#define PWM_SW_MAJOR_VERSION_C                  1
#define PWM_SW_MINOR_VERSION_C                  0
#define PWM_SW_PATCH_VERSION_C                  7
/**@}*/

/*===============================================================================================
*                                      FILE VERSION CHECKS
===============================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
#if (PWM_DEV_ERROR_DETECT == STD_ON)
    /* Check if source file and DET header file are of the same version */
    #if ((PWM_AR_RELEASE_MAJOR_VERSION_C != DET_AR_RELEASE_MAJOR_VERSION) || \
         (PWM_AR_RELEASE_MINOR_VERSION_C != DET_AR_RELEASE_MINOR_VERSION))
        #error "AutoSar Version Numbers of Pwm.c and Det.h are different"
    #endif
#endif

/* Check if source file and PWM header file are of the same vendor */
#if (PWM_VENDOR_ID_C != PWM_VENDOR_ID)
    #error "Pwm.c and Pwm.h have different vendor ids"
#endif
/* Check if source file and PWM header file are of the same Autosar version */
#if ((PWM_AR_RELEASE_MAJOR_VERSION_C    != PWM_AR_RELEASE_MAJOR_VERSION) || \
     (PWM_AR_RELEASE_MINOR_VERSION_C    != PWM_AR_RELEASE_MINOR_VERSION) || \
     (PWM_AR_RELEASE_REVISION_VERSION_C != PWM_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Pwm.c and Pwm.h are different"
#endif
/* Check if source file and PWM header file are of the same Software version */
#if ((PWM_SW_MAJOR_VERSION_C != PWM_SW_MAJOR_VERSION)  || \
     (PWM_SW_MINOR_VERSION_C != PWM_SW_MINOR_VERSION)  || \
     (PWM_SW_PATCH_VERSION_C != PWM_SW_PATCH_VERSION))
    #error "Software Version Numbers of Pwm.c and Pwm.h are different"
#endif

/* Check if source file and Pwm_Ipw.h file are of the same vendor */
#if (PWM_VENDOR_ID_C != PWM_FTM_VENDOR_ID)
    #error "Pwm.c and Pwm_Ftm.h have different vendor ids"
#endif
/* Check if source file and Pwm_Ipw.h file are of the same Autosar version */
#if ((PWM_AR_RELEASE_MAJOR_VERSION_C    != PWM_FTM_AR_RELEASE_MAJOR_VERSION) || \
     (PWM_AR_RELEASE_MINOR_VERSION_C    != PWM_FTM_AR_RELEASE_MINOR_VERSION) || \
     (PWM_AR_RELEASE_REVISION_VERSION_C != PWM_FTM_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Pwm.c and Pwm_Ftm.h are different"
#endif
/* Check if source file and Pwm_Ipw.h file are of the same Software version */
#if ((PWM_SW_MAJOR_VERSION_C != PWM_FTM_SW_MAJOR_VERSION) || \
     (PWM_SW_MINOR_VERSION_C != PWM_FTM_SW_MINOR_VERSION) || \
     (PWM_SW_PATCH_VERSION_C != PWM_FTM_SW_PATCH_VERSION))
    #error "Software Version Numbers of Pwm.c and Pwm_Ftm.h are different"
#endif

#endif /* DISABLE_MCAL_INTERMODULE_ASR_CHECK */
/*===============================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
===============================================================================================*/
/**
@brief Enum containing the possible states of the Pwm driver
*/
typedef enum
{
    PWM_STATE_UNINIT = 0x00,
    PWM_STATE_IDLE
} Pwm_GlobalStateType;

/*===============================================================================================
*                                       LOCAL CONSTANTS
===============================================================================================*/

/*===============================================================================================
*                                       LOCAL VARIABLES
===============================================================================================*/
#define PWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "Pwm_MemMap.h"
/**
@brief Pointer to the top level configuration structure - valid only when the driver is in the
       initialized state
*/
/* @violates @ref Pwm_C_REF_7 It is accessed from multiple functions. */
static const Pwm_ConfigType*  Pwm_pConfig = NULL_PTR;

/* @violates @ref Pwm_C_REF_6 Identifier exceeds 31 chars. */
#define PWM_STOP_SEC_VAR_INIT_UNSPECIFIED
/*
* @violates @ref Pwm_C_REF_1 Only preprocessor statements and comments before "#include"
*/
/*
* @violates @ref Pwm_C_REF_4 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"



/*===============================================================================================
*                                       GLOBAL CONSTANTS
===============================================================================================*/
#if ( PWM_PRECOMPILE_SUPPORT == STD_ON)

/* @violates @ref Pwm_C_REF_6 Identifier exceeds 31 chars. */
#define PWM_START_SEC_CONFIG_DATA_UNSPECIFIED
/*
* @violates @ref Pwm_C_REF_4 precautions to prevent the contents
*        of a header file being included twice
*/
/*
* @violates @ref Pwm_C_REF_1 Only preprocessor statements and comments before "#include"
*/
#include "Pwm_MemMap.h"

/* @violates @ref Pwm_C_REF_7 External declaration required. */
extern const Pwm_ConfigType  Pwm_Config;

/* @violates @ref Pwm_C_REF_6 Identifier exceeds 31 chars. */
#define PWM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/*
* @violates @ref Pwm_C_REF_4 precautions to prevent the contents
*        of a header file being included twice
*/
/*
* @violates @ref Pwm_C_REF_1 Only preprocessor statements and comments before "#include"
*/
#include "Pwm_MemMap.h"

#endif /*PWM_PRECOMPILE_SUPPORT*/
/*===============================================================================================
*                                       GLOBAL VARIABLES
===============================================================================================*/

/*===============================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
===============================================================================================*/
#define PWM_START_SEC_CODE
/*
* @violates @ref Pwm_C_REF_1 Only preprocessor statements and comments before "#include"
*/
/*
* @violates @ref Pwm_C_REF_4 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"

#if (PWM_PARAM_CHECK == STD_ON)
/*==========================================================================================================*/
#if (PWM_PRECOMPILE_SUPPORT == STD_OFF)
/**
* @brief          Validate the configuration parameter of the Pwm_Init API. The check is required
*                 only in variant Post-Build, where the pointer should not be NULL.In case an
*                 error is detected, the function will report an error to Det or Serr,
*                 depending on the environment the driver is run in.
*
*
* @param[in]      ConfigPtr       Pointer to the configuration the driver is to be init with
*
* @return         Std_ReturnType  Validity of the pointer
* @nRetVal        E_OK            Pointer is valid
* @nRetVal        E_NOT_OK        Pointer is invalid
*
*
* @note           .
*/
LOCAL_INLINE  Std_ReturnType Pwm_ValidateParamPtrInit
(
    const Pwm_ConfigType* ConfigPtr
)
{
    /* Variable to store the value returned by the function */
    Std_ReturnType nRetVal = (Std_ReturnType)E_OK;

    /* Check if the config pointer received as param is NULL */
    if(NULL_PTR == ConfigPtr)
    {
        (void)Det_ReportError
        (
            (uint16) PWM_MODULE_ID,
            (uint8)  PWM_INDEX,
            (uint8)  PWM_INIT_ID,
            (uint8)  PWM_E_INIT_FAILED
        );
        nRetVal = (Std_ReturnType)E_NOT_OK;
    }

    return nRetVal;
}
#endif /*PWM_PRECOMPILE_SUPPORT == STD_OFF*/


/*==========================================================================================================*/
#if ((PWM_SET_DUTY_CYCLE_API == STD_ON))
/**
* @brief          Validate the DutyCycle parameter of the Pwm_SetDutyCycle API.In case an
*                 error is detected, the function will report it to Det or Serr,
*                 depending on the environment the driver is run in.
*
*
* @param[in]      u16DutyCycle    DutyCycle value to be validated
* @param[in]      u8ServiceId     Id of calling API
*
* @return         Std_ReturnType  Validity of the DutyCycle parameter
* @nRetVal        E_OK            DutyCycle is valid
* @nRetVal        E_NOT_OK        DutyCycle is invalid
*
*
* @note           .
*/
LOCAL_INLINE  Std_ReturnType Pwm_ValidateParamDuty
(
    uint16 u16DutyCycle,
    uint8  u8ServiceId
)
{
    /* Variable to store the value returned by the function */
    Std_ReturnType nRetVal = (Std_ReturnType)E_OK;

    /* Check if the dutyCycle param is in valid range */
    if (u16DutyCycle > PWM_DUTY_CYCLE_100)
    {
        (void)Det_ReportError
        (
            (uint16) PWM_MODULE_ID,
            (uint8)  PWM_INDEX,
            (uint8)  u8ServiceId,
            (uint8)  PWM_E_DUTYCYCLE_RANGE
        );
        nRetVal = (Std_ReturnType)E_NOT_OK;
    }
    return nRetVal;
}
#endif


#if ((PWM_SET_PERIOD_AND_DUTY_API == STD_ON))
LOCAL_INLINE  FUNC(Std_ReturnType, PWM_CODE) Pwm_ValidateParamsPeriodDuty
(
    Pwm_ChannelType ChannelNumber,
    Pwm_PeriodType Period,
    uint16 u16DutyCycle,
    uint8 u8ServiceId
)
{
    /* Variable to store the value returned by the function */
    Std_ReturnType nRetVal = (Std_ReturnType)E_OK;
    uint32 u32PeriodMaxValue =  (uint32)PWM_MAX_PERIOD_FTM_UESD;

        if(Period > u32PeriodMaxValue)
        {
            (void)Det_ReportError
            (
                (uint16) PWM_MODULE_ID,
                (uint8)  PWM_INDEX,
                (uint8)  u8ServiceId,
                (uint8)  PWM_E_PEROID_RANGE
            );
        }
        else if (u16DutyCycle > PWM_DUTY_CYCLE_100)
        {
            (void)Det_ReportError
            (
                (uint16) PWM_MODULE_ID,
                (uint8)  PWM_INDEX,
                (uint8)  u8ServiceId,
                (uint8)  PWM_E_DUTYCYCLE_RANGE
            );
            nRetVal = (Std_ReturnType)E_NOT_OK;
        }
        else
        {
            /*no error detected*/
        }
    return nRetVal;
}
#endif /* (PWM_SET_PERIOD_AND_DUTY_API == STD_ON) */


/*==========================================================================================================*/
#if ((PWM_ENABLE_PHASE_SHIFT == STD_ON))
/**
* @brief            Pwm_Ipw_ValidateParamsPhaseShift
* @details          This function will check phase shift parameter to make sure it is not greater than 50% duty (0x4000U)
* @param[in]        u16PhaseShift    Phase shift value
*
* @retVal           retVal          E_NOT_OK  Pwm_SetPhaseShift is not supported this channel
*/
LOCAL_INLINE  Std_ReturnType Pwm_ValidateParamsPhaseShift
(
    uint16 u16PhaseShift,
    uint8 u8ServiceId
)
{
    Std_ReturnType retVal = (Std_ReturnType)E_OK;

    if (PWM_HALF_PERIOD_DUTY < u16PhaseShift)
    {
        RetVal = (Std_ReturnType)E_NOT_OK;
    }

    if((Std_ReturnType)E_OK != retVal)
    {
        (void)Det_ReportError
        (
            (uint16) PWM_MODULE_ID,
            (uint8)  PWM_INDEX,
            (uint8)  u8ServiceId,
            (uint8)  PWM_E_PARAM_PHASESHIFT_RANGE
        );
    }

    return retVal;
}
#endif

#endif /* (PWM_PARAM_CHECK == STD_ON) */


/*===============================================================================================
*                                       GLOBAL FUNCTIONS
===============================================================================================*/
/**
* @brief        This function initializes the Pwm driver.
* @details      The function Pwm_Init shall initialize all internals variables and the used
*               PWM structure of the microcontroller according to the parameters
*               specified in ConfigPtr.
*               If the duty cycle parameter equals:
*
*                   - 0% or 100% : Then the PWM output signal shall be in the state according
*                       to the configured polarity parameter;
*
*                   - >0% and <100%: Then the PWM output signal shall be modulated according
*                       to parameters period, duty cycle and configured polarity.
*
*               The function Pwm_SetDutyCycle shall update the duty cycle always at the end
*               of the period if supported by the implementation and configured
*               with PwmDutycycleUpdatedEndperiod.
*
*               The driver shall avoid spikes on the PWM output signal when updating
*               the PWM period and duty.
*
*               If development error detection for the Pwm module is enabled, the PWM functions
*               shall check the channel class type and raise development error PWM_E_PERIOD_UNCHANGEABLE
*               if the PWM channel is not declared as a variable period type.
*
*               If development error detection for the Pwm module is enabled, the PWM functions
*               shall check the parameter ChannelNumber and raise development error PWM_E_PARAM_CHANNEL
*               if the parameter ChannelNumber is invalid.
*
*               If development error detection for the Pwm module is enabled, when a development
*               error occurs, the corresponding PWM function shall:
*
*                   - Report the error to the Development Error Tracer.
*                   - Skip the desired functionality in order to avoid any corruptions of
*                       data or hardware registers (this means leave the function without any actions).
*                   - Return pwm level low for the function Pwm_GetOutputState.
*
*               The function Pwm_Init shall disable all notifications. The reason is that the users
*               of these notifications may not be ready. They can call Pwm_EnableNotification
*               to start notifications.
*
*               The function Pwm_Init shall only initialize the configured resources and shall not touch
*               resources that are not configured in the configuration file.
*
*               If the PwmDevErorDetect switch is enabled, API parameter checking is enabled.
*               The detailed description of the detected errors can be found in chapter
*               Error classification and chapter API specification (see PWM_SWS).
*
*               If development error detection is enabled, calling the routine Pwm_Init
*               while the PWM driver and hardware are already initialized will cause a
*               development error PWM_E_ALREADY_INITIALIZED.
*               The desired functionality shall be left without any action.
*
*               For pre-compile and link time configuration variants, a NULL pointer shall be passed
*               to the initialization routine. In this case the check for this NULL pointer
*               has to be omitted.
*
*               If development error detection for the Pwm module is enabled, if any function
*               (except Pwm_Init) is called before Pwm_Init has been called, the called function
*               shall raise development error PWM_E_UNINIT.
*
* @param[in]    ConfigPtr       pointer to PWM top configuration structure
*
* @return       void
*
* @api
*
* @implements   Pwm_Init_Activity
*
*/
/*
* @violates @ref Pwm_C_REF_2 external ... could be made static
*/
void Pwm_Init
(
    const Pwm_ConfigType* ConfigPtr
)
{
#if (PWM_PRECOMPILE_SUPPORT == STD_ON)
    /*This parameter is not used*/
    (void)ConfigPtr;
#endif

#if (PWM_PRECOMPILE_SUPPORT == STD_ON)
        /* Save configuration pointer in global variable */
        Pwm_pConfig = &Pwm_Config;
#else
        Pwm_pConfig = ConfigPtr;
#endif /* PWM_PRECOMPILE_SUPPORT */

#if (PWM_PARAM_CHECK == STD_ON)
#if (PWM_PRECOMPILE_SUPPORT == STD_OFF)
        /* Variable to store the value returned by the function */
        Std_ReturnType CallIsValid;
        CallIsValid = Pwm_ValidateParamPtrInit(ConfigPtr);
        if((Std_ReturnType)E_OK == CallIsValid)
        {
#endif /*(PWM_PRECOMPILE_SUPPORT == STD_OFF)*/
#endif /* PWM_PARAM_CHECK */

        /* All validations passed. Here starts the actual
        functional code of the function */
        Pwm_Ftm_Init(Pwm_pConfig->pFtmIpConfig);

#if (PWM_PARAM_CHECK == STD_ON)
#if (PWM_PRECOMPILE_SUPPORT == STD_OFF)
        }
#endif /*(PWM_PRECOMPILE_SUPPORT == STD_OFF)*/
#endif /* PWM_PARAM_CHECK */

}



/*===============================================================================================*/
#if (PWM_DE_INIT_API == STD_ON)
/**
* @brief        This function deinitializes the Pwm driver.
* @details      The function Pwm_DeInit shall deinitialize the PWM module.
*
*               The function Pwm_DeInit shall set the state of the PWM output signals
*               to the idle state.
*               The function Pwm_DeInit shall disable PWM interrupts and PWM signal edge notifications.
*               The function Pwm_DeInit shall be pre-compile time configurable On-Off by the
*               configuration parameter PwmDeInitApi function prototype.
*               If development error detection for the Pwm module is enabled,
*               when a development error occurs, the corresponding PWM function shall:
*                   - Report the error to the Development Error Tracer.
*                   - Skip the desired functionality in order to avoid any corruptions
*                       of data or hardware registers (this means leave the function without any actions).
*                   - Return pwm level low for the function Pwm_GetOutputState.
*
*               If development error detection for the Pwm module is enabled, if any function
*               (except Pwm_Init) is called before Pwm_Init has been called, the called function
*               shall raise development error PWM_E_UNINIT.
*
* @return       void
*
* @api
*
* @implements   Pwm_DeInit_Activity
*
*/
/*
* @violates @ref Pwm_C_REF_2 external ... could be made static
*/
void Pwm_DeInit(void)
{
        /* All validations passed. Here starts the actual
        functional code of the function */
        Pwm_pConfig = &Pwm_Config;
        Pwm_Ftm_DeInit(Pwm_pConfig->pFtmIpConfig);
        /* Set global configuration pointer back to NULL, flagging that
        the driver is deinitialized */
        Pwm_pConfig = NULL_PTR;
}
#endif /* (PWM_DE_INIT_API == STD_ON) */



/*===============================================================================================*/
#if (PWM_SET_DUTY_CYCLE_API == STD_ON)
/**
* @brief            This function sets the dutycycle for the specified Pwm channel.
* @details          The function Pwm_SetDutyCycle shall set the duty cycle of the PWM channel.
*
*                   The function Pwm_SetDutyCycle shall set the PWM output state according
*                   to the configured polarity parameter, when the duty cycle = 0% or 100%.
*                   The function Pwm_SetDutyCycle shall modulate the PWM output signal according
*                   to parameters period, duty cycle and configured polarity,
*                   when the duty cycle > 0 % and < 100%.
*
*                   If development error detection for the Pwm module is enabled,
*                   the PWM functions shall check the parameter ChannelNumber and raise development error
*                   PWM_E_PARAM_CHANNEL if the parameter ChannelNumber is invalid.
*
*                   If development error detection for the Pwm module is enabled,
*                   when a development error occurs, the corresponding PWM function shall:
*                       - Report the error to the Development Error Tracer.
*                       - Skip the desired functionality in order to avoid any corruptions
*                           of data or hardware registers (this means leave the function without any actions).
*                       - Return pwm level low for the function Pwm_GetOutputState.
*
*                   The Pwm module shall comply with the following scaling scheme for the duty cycle:
*                       - 0x0000 means 0%.
*                       - 0x8000 means 100%.
*                       - 0x8000 gives the highest resolution while allowing 100% duty cycle to be
*                           represented with a 16 bit value.
*                           As an implementation guide, the following source code example is given:
*                           AbsoluteDutyCycle = ((uint32)AbsolutePeriodTime * RelativeDutyCycle) >> 15;
*
*                   If the PwmDevErorDetect switch is enabled, API parameter checking is enabled.
*                   The detailed description of the detected errors can be found in chapter
*                   Error classification and chapter API specification (see PWM_SWS).
*
*
* @param[in]        ChannelNumber       pwm channel id
* @param[in]        u16DutyCycle        pwm dutycycle value 0x0000 for 0% ... 0x8000 for 100%
*
* @return void
*
* @api
*
* @implements       Pwm_SetDutyCycle_Activity
*/

/*
* @violates @ref Pwm_C_REF_2 external ... could be made static
*/
void Pwm_SetDutyCycle
(
    Pwm_ChannelType ChannelId,
    uint16 u16DutyCycle
)
{
#if (PWM_PARAM_CHECK == STD_ON)
        if((Std_ReturnType)E_OK == Pwm_ValidateParamDuty(u16DutyCycle, PWM_SETDUTYCYCLE_ID))
        {
#endif /* PWM_PARAM_CHECK */
        /* All validations passed. Here starts the actual
        functional code of the function */
        (void)Pwm_Ftm_SetDutyCycle(ChannelId,u16DutyCycle);
#if (PWM_PARAM_CHECK == STD_ON)
    }
#endif /* PWM_PARAM_CHECK */
}
#endif /* PWM_SET_PERIOD_AND_DUTY_API */



/*===============================================================================================*/
#if (PWM_SET_PERIOD_AND_DUTY_API == STD_ON)
/**
* @brief            This function sets the period and the dutycycle for the specified Pwm channel.
* @details          The function Pwm_SetPeriodAndDuty shall set the duty cycle of the PWM channel.
*
*                   If development error detection for the Pwm module is enabled, the PWM functions
*                   shall check the channel class type and raise development error PWM_E_PERIOD_UNCHANGEABLE
*                   if the PWM channel is not declared as a variable period type.
*
*                   If development error detection for the Pwm module is enabled,
*                   the PWM functions shall check the parameter ChannelNumber and raise development error
*                   PWM_E_PARAM_CHANNEL if the parameter ChannelNumber is invalid.
*
*                   If development error detection for the Pwm module is enabled,
*                   when a development error occurs, the corresponding PWM function shall:
*                       - Report the error to the Development Error Tracer.
*                       - Skip the desired functionality in order to avoid any corruptions
*                           of data or hardware registers (this means leave the function without any actions).
*                       - Return pwm level low for the function Pwm_GetOutputState.
*
*                   The Pwm module shall comply with the following scaling scheme for the duty cycle:
*                       - 0x0000 means 0%.
*                       - 0x8000 means 100%.
*                       - 0x8000 gives the highest resolution while allowing 100% duty cycle to be
*                           represented with a 16 bit value.
*                           As an implementation guide, the following source code example is given:
*                           AbsoluteDutyCycle = ((uint32)AbsolutePeriodTime * RelativeDutyCycle) >> 15;
*
*                   If the PwmDevErorDetect switch is enabled, API parameter checking is enabled.
*                   The detailed description of the detected errors can be found in chapter
*                   Error classification and chapter API specification (see PWM_SWS).
*
*                   If development error detection for the Pwm module is enabled, if any function
*                   (except Pwm_Init) is called before Pwm_Init has been called, the called function shall
*                   raise development error PWM_E_UNINIT.
*
* @param[in]        ChannelNumber - pwm channel id
* @param[in]        Period        - pwm signal period value
* @param[in]        u16DutyCycle     - pwm dutycycle value 0x0000 for 0% ... 0x8000 for 100%
*
* @return           void
*
* @api
*
* @implements       Pwm_SetPeriodAndDuty_Activity
*
*/

/*
* @violates @ref Pwm_C_REF_2 external ... could be made static
*/
void Pwm_SetPeriodAndDuty
(
    Pwm_ChannelType ChannelId,
    Pwm_PeriodType Period,
    uint16 u16DutyCycle
)
{
#if (PWM_PARAM_CHECK == STD_ON)
    if((Std_ReturnType)E_OK == Pwm_ValidateParamsPeriodDuty(ChannelId, Period, u16DutyCycle, PWM_SETPERIODANDDUTY_ID))
    {
#endif /* PWM_PARAM_CHECK */
        /* All validations passed. Here starts the actual
        functional code of the function */
        (void)Pwm_Ftm_SetPeriodAndDuty(ChannelId, Period, u16DutyCycle);
#if (PWM_PARAM_CHECK == STD_ON)
    }
#endif /* PWM_PARAM_CHECK */
}
#endif /* PWM_SET_PERIOD_AND_DUTY_API */


/*===============================================================================================*/
#if (PWM_INTERRUPT_SUPPORTED == STD_ON)
/**
* @brief            This function disables the user notifications.
* @details          If development error detection for the Pwm module is enabled:
*                   - The PWM functions shall check the parameter ChannelNumber and raise
*                   development error PWM_E_PARAM_CHANNEL if the parameter ChannelNumber is invalid.
*
*                   If development error detection for the Pwm module is enabled,
*                   when a development error occurs, the corresponding PWM function shall:
*                   - Report the error to the Development Error Tracer.
*                   - Skip the desired functionality in order to avoid any corruptions of
*                      data or hardware registers (this means leave the function without any actions).
*                   - Return pwm level low for the function Pwm_GetOutputState.
*
*                   If the PwmDevErorDetect switch is enabled, API parameter checking is enabled.
*                   The detailed description of the detected errors can be found in chapter
*                   Error classification and chapter API specification (see PWM_SWS).
*
*                    All functions from the PWM module except Pwm_Init, Pwm_DeInit and Pwm_GetVersionInfo
*                   shall be re-entrant for different PWM channel numbers. In order to keep a simple module
*                   implementation, no check of PWM088 must be performed by the module.
*                   The function Pwm_DisableNotification shall be pre compile time configurable On-Off by the
*                   configuration parameter: PwmNotificationSupported.
*
*                   If development error detection for the Pwm module is enabled, if any function
*                   (except Pwm_Init) is called before Pwm_Init has been called, the called function shall
*                   raise development error PWM_E_UNINIT.
*
* @param[in]        ChannelNumber - pwm channel id
*
* @return           void
*
* @api
*
* @implements       Pwm_DisableNotification_Activity
*
*/

/*
* @violates @ref Pwm_C_REF_2 external ... could be made static
*/
void Pwm_DisableNotification
(
    Pwm_ChannelType     ChannelNumber
)
{
    Pwm_Ftm_DisableInterrupt((Pwm_Ftm_ChannelType)ChannelNumber);
}
#endif


/*===============================================================================================*/
#if (PWM_INTERRUPT_SUPPORTED == STD_ON)
/**
* @brief            This function enables the user notifications.
* @details          The function Pwm_EnableNotification shall enable the PWM signal edge notification
*                   according to notification parameter.
*                   If development error detection for the Pwm module is enabled:
*                   - The PWM functions shall check the parameter ChannelNumber and raise
*                   development error PWM_E_PARAM_CHANNEL if the parameter ChannelNumber is invalid.
*
*                   If development error detection for the Pwm module is enabled, when a development error
*                   occurs, the corresponding PWM function shall:
*
*                       - Report the error to the Development Error Tracer.
*                       - Skip the desired functionality in order to avoid any corruptions of
*                           data or hardware registers (this means leave the function without any actions).
*                       - Return pwm level low for the function Pwm_GetOutputState.
*
*                   If the PwmDevErorDetect switch is enabled, API parameter checking is enabled.
*                   The detailed description of the detected errors can be found in chapter
*                   Error classification and chapter API specification (see PWM_SWS).
*
*                   If development error detection for the Pwm module is enabled, if any function
*                   (except Pwm_Init) is called before Pwm_Init has been called, the called function
*                   shall raise development error PWM_E_UNINIT.
*
* @param[in]        ChannelNumber - pwm channel id
* @param[in]        Notification  - notification type to be enabled
*
* @return           void
*
* @api
*
* @implements       Pwm_EnableNotification_Activity
*
*/
/*
* @violates @ref Pwm_C_REF_2 external ... could be made static
*/
void Pwm_EnableNotification
(
    Pwm_ChannelType         ChannelNumber,
    Pwm_EdgeNotificationType  Notification
)
{

#if (PWM_PARAM_CHECK == STD_ON)
        if((Std_ReturnType)E_OK == Pwm_ValidateParamNotification(ChannelNumber, Notification))
        {
#endif /* (PWM_PARAM_CHECK == STD_ON) */
            (void)Notification;
            /* All validations passed. Here starts the actual
            functional code of the function */
            Pwm_Ftm_EnableInterrupt((Pwm_Ftm_ChannelType)ChannelNumber);
#if (PWM_PARAM_CHECK == STD_ON)
        }
#endif /* (PWM_PARAM_CHECK == STD_ON) */

}
#endif /* PWM_INTERRUPT_SUPPORTED */



/*===============================================================================================*/
#if (PWM_VERSION_INFO_API == STD_ON)
/**
* @brief            This function returns Pwm driver version details
* @details          The function Pwm_GetVersionInfo shall return the version information of this module.
*                   The version information includes: Module Id, Vendor Id, Vendor specific version number.
*
* @param[in,out]    pVersioninfo - pointer to Std_VersionInfoType output variable
*
* @return           void
*
* @api
*
* @implements       Pwm_GetVersionInfo_Activity
*
*/
/*
* @violates @ref Pwm_C_REF_2 external ... could be made static
*/
void Pwm_GetVersionInfo
(
    Std_VersionInfoType* pVersioninfo
)
{
#if (PWM_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR != pVersioninfo)
    {
#endif /* PWM_DEV_ERROR_DETECT */

        (pVersioninfo)->vendorID         = (uint16)PWM_VENDOR_ID;
        (pVersioninfo)->moduleID         = (uint16)PWM_MODULE_ID;

        (pVersioninfo)->sw_major_version = (uint8)PWM_SW_MAJOR_VERSION;
        (pVersioninfo)->sw_minor_version = (uint8)PWM_SW_MINOR_VERSION;
        (pVersioninfo)->sw_patch_version = (uint8)PWM_SW_PATCH_VERSION;

#if (PWM_DEV_ERROR_DETECT == STD_ON)
    }
    else
    {
        /* if the parameter pVersioninfo is NULL_PTR then report the error */

        (void)Det_ReportError
        (
            (uint16) PWM_MODULE_ID,
            (uint8)  PWM_INDEX,
            (uint8)  PWM_GETVERSIONINFO_ID,
            (uint8)  PWM_E_PARAM_POINTER
        );
    }
#endif /* PWM_DEV_ERROR_DETECT */
}
#endif /* PWM_VERSION_INFO_API */

/*===============================================================================================*/
#if (PWM_ENABLE_PHASE_SHIFT == STD_ON)
/**
* @brief        This function set phase shift value and also force duty cycle to 50%
*
* @details      In order to have Phase-Shifted Full-Bridge controller, Pwm_SetPhaseShift is introduced.
*               This function bases on FTM Combine mode with Cn and C(n+1) combine to generate leading
*               edge and trailing edge. Pwm_SetPhaseShift allows to set both phase shift value and period,
*               the duty value is fixed to 50%.
* @param[in]    ChannelNumber -         Pwm Channel Id in the configuration
* @param[in]    nPeriod                 Pwm signal period value
* @param[in]    u16PhaseShift           Phase shift value
*
* @return       void
* @implements   Pwm_SetPhaseShift_Activity
*
*/

/*
* @violates @ref Pwm_C_REF_2 external ... could be made static
*/
void Pwm_SetPhaseShift
(
    Pwm_ChannelType u8ChannelNumber,
    Pwm_PeriodType nPeriod,
    uint16 u16PhaseShift
)
{
#if (PWM_VALIDATE_CHANNEL_CONFIG_CALL == STD_ON)
    if((Std_ReturnType)E_OK == Pwm_ValidateChannelConfigCall(u8ChannelNumber, PWM_SETPHASESHIFT_ID))
    {
#endif /* PWM_VALIDATE_CHANNEL_CONFIG_CALL */

#if (PWM_PARAM_CHECK == STD_ON)
        if((Std_ReturnType)E_OK == Pwm_ValidateParamsPhaseShift(u16PhaseShift, PWM_SETPHASESHIFT_ID))
        {

#endif /* PWM_PARAM_CHECK */

                /* All validations passed. Here starts the actual
                functional code of the function */
                Pwm_Ftm_SetPhaseShift(u8ChannelNumber, nPeriod, u16PhaseShift, &Pwm_pConfig->pFtmIpConfig);

#if (PWM_PARAM_CHECK == STD_ON)
        }
#endif /* PWM_PARAM_CHECK */

#if (PWM_VALIDATE_CHANNEL_CONFIG_CALL == STD_ON)
    }
#endif /* PWM_VALIDATE_CHANNEL_CONFIG_CALL */
}
#endif

#if ((PWM_SET_OUTPUT_TO_IDLE_API == STD_ON))
void Pwm_SetOutputToIdle(Pwm_ChannelType u8HwChannel)
{
    Pwm_Ftm_SetOutputIdle(u8HwChannel);
}
#endif /* PWM_SET_OUTPUT_TO_IDLE_API  */

#ifdef PWM_GET_OUTPUT_STATE_API
Pwm_OutputStateType Pwm_GetOutputState(Pwm_ChannelType ChannelNumber)
{
    (void) ChannelNumber;
    return PWM_LOW;
}
#endif

#ifdef PWM_POWER_STATE_API

Std_ReturnType Pwm_SetPowerState(Pwm_PowerStateRequestResultType* pResult)
{
    (void) pResult;
    return E_OK;
}

Std_ReturnType Pwm_GetCurrentPowerState(Pwm_PowerStateType* pCurrentPowerState, Pwm_PowerStateRequestResultType* pResult)
{
    (void) pCurrentPowerState;
    (void) pResult;
    return E_OK;
}

Std_ReturnType Pwm_GetTargetPowerState(Pwm_PowerStateType* pTargetPowerState, Pwm_PowerStateRequestResultType* pResult)
{
    (void) pTargetPowerState;
    (void) pResult;
    return E_OK;
}

Std_ReturnType Pwm_PreparePowerState(Pwm_PowerStateType nPowerState, Pwm_PowerStateRequestResultType* pResult)
{
    (void) nPowerState;
    (void) pResult;
    return E_OK;
}
#endif


#if (PWM_INTERRUPT_SUPPORTED ==STD_ON)
#if (PWM_1_USED == STD_ON)
ISR(PWM_Isr_1)
{

}
#endif

#if (PWM_2_USED == STD_ON)
ISR(PWM_Isr_2)
{

}
#endif

#endif
#define PWM_STOP_SEC_CODE
/*
* @violates @ref Pwm_C_REF_1 Only preprocessor statements and comments before "#include"
*/
/*
* @violates @ref Pwm_C_REF_4 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"

#ifdef __cplusplus
}
#endif

/** @} */
