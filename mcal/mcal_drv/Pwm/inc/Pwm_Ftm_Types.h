/**
*   @file           Pwm_Ftm_Types.h
*   @version        1.0.0
*
*   @brief          AUTOSAR Pwm - Ftm data types header file.
*   @details        Ftm defines, types used by PWM driver.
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

#ifndef PWM_FTM_TYPES_H
#define PWM_FTM_TYPES_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Pwm_Ftm_Types_H_REF_1
* Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to
* prevent the contents of a header file being included twice. All header files are
* protected against multiple inclusions.
*
* @section Pwm_Ftm_Types_H_REF_2
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not
* rely on the significance of more than 31 characters.
* This is not a violation since all the compilers used interpret the identifiers correctly.
*/

/*===============================================================================================
*                                         INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
===============================================================================================*/

/** @violates @ref Pwm_Ftm_Types_H_REF_1 MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
#include "Pwm_Cfg.h"
#include "Platform_Types.h"

/*===============================================================================================
*                               SOURCE FILE VERSION INFORMATION
===============================================================================================*/
/**
* @{
* @file           Pwm_Ftm_Types.h
*/

#define PWM_FTM_TYPES_VENDOR_ID                       212
#define PWM_FTM_TYPES_MODULE_ID                       121
#define PWM_FTM_TYPES_AR_RELEASE_MAJOR_VERSION        4
#define PWM_FTM_TYPES_AR_RELEASE_MINOR_VERSION        4
#define PWM_FTM_TYPES_AR_RELEASE_REVISION_VERSION     0
#define PWM_FTM_TYPES_SW_MAJOR_VERSION                1
#define PWM_FTM_TYPES_SW_MINOR_VERSION                0
#define PWM_FTM_TYPES_SW_PATCH_VERSION                7
/**@}*/

/*===============================================================================================
*                                      FILE VERSION CHECKS
===============================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
/* Check if header file and Pwm_Cfg.h header file are of the same vendor */
#if (PWM_FTM_TYPES_VENDOR_ID != PWM_CFG_VENDOR_ID)
    #error "Pwm_Ftm_Types.h and Pwm_Cfg.h have different vendor ids"
#endif
/* Check if header file and Pwm_Cfg.h header file are of the same Autosar version */
#if ((PWM_FTM_TYPES_AR_RELEASE_MAJOR_VERSION    != PWM_CFG_AR_RELEASE_MAJOR_VERSION) || \
     (PWM_FTM_TYPES_AR_RELEASE_MINOR_VERSION    != PWM_CFG_AR_RELEASE_MINOR_VERSION) || \
     (PWM_FTM_TYPES_AR_RELEASE_REVISION_VERSION != PWM_CFG_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Pwm_Ftm_Types.h and Pwm_Cfg.h are different"
#endif
/* Check if header file and Pwm_Cfg.h header file are of the same software version */
#if ((PWM_FTM_TYPES_SW_MAJOR_VERSION != PWM_CFG_SW_MAJOR_VERSION) || \
     (PWM_FTM_TYPES_SW_MINOR_VERSION != PWM_CFG_SW_MINOR_VERSION))
    #error "Software Version Numbers of Pwm_Ftm_Types.h and Pwm_Cfg.h are different"
#endif
#endif
/*===============================================================================================
*                                           CONSTANTS
===============================================================================================*/

/*===============================================================================================
*                                       DEFINES AND MACROS
===============================================================================================*/

/** @brief Max period FTM module*/
#define PWM_MAX_PERIOD_FTM              ((uint32)0xFFFFFFFF)

/** @brief real period used FTM module*/
#define PWM_MAX_PERIOD_FTM_UESD         ((uint16)0xFFFF)

/**
* @brief          Defines the value for 100% duty.
*/
#define PWM_FTM_DUTY_100                ((uint16)0x8000)

/** @brief Duty cycle 50%*/
#define PWM_HALF_PERIOD_DUTY            ((uint16)0x4000)

/**
* @brief          Defines the mask for the value of (100% - 1) duty.
*/
#define PWM_FTM_UPPER_LIMIT_DUTY_MASK   ((uint16)0x7FFF)

/**
* @brief          Defines the value for 0% duty.
*/
#define PWM_FTM_DUTY_0                  ((uint16)0)

/*===============================================================================================
*                                             ENUMS
===============================================================================================*/
typedef enum
{
    /** @brief One signal is generated that is aligned at the starting edge of the pwm period.
    This is the default generation mode */
    PWM_INDEPENDENT = 0,
    /** @brief Two channels are paired into two-synced output signals; for both signals the first channel defines the leading edge of the signal, second channel defines the trailing edge of the signal.*/
    PWM_PHASE_SHIFTED_SYNCED,
}Pwm_AlignmentType;

typedef enum
{
    PWM_RISING_EDGE,
    PWM_FALLING_EDGE,
    PWM_BOTH_EDGES,
}Pwm_EdgeNotificationType;
/*===============================================================================================
*                                 STRUCTURES AND OTHER TYPEDEFS
===============================================================================================*/

/**
* @brief      Ftm HW channel type
*/
typedef uint8 Pwm_Ftm_ChannelType;
/**
* @brief      Ftm HW module type ID
*/
typedef uint8 Pwm_Ftm_ModuleType;

typedef enum{
    PWM_E_OK=0,
    PWM_E_NOK=1,
    PWM_E_PARAM_INVALID
}PWM_Err_StatusType;

typedef void (*pPwm_NotifyType)(void);

typedef struct {
    uint32 TimerNLoadCount;
    uint32 TimerNLoadCount2;
} PWMLoadCountType;

/*******************************************************************************************************/
/**
* @brief      Result of power state type
* @details    Result of the requests related to power state transitions.
* @implements Pwm_PowerStateRequestResultType_enumeration
*
*/
typedef enum
{
    /** @brief Power state change executed.*/
    PWM_SERVICE_ACCEPTED = 0,
    /** @brief Module not initialized.*/
    PWM_NOT_INIT,
    /** @brief Wrong API call sequence.*/
    PWM_SEQUENCE_ERROR,
    /** @brief The HW module has a  failure which prevents  it  to enter the required power state.*/
    PWM_HW_FAILURE,
    /** @brief Module  does  not  support  the  requested power state.*/
    PWM_POWER_STATE_NOT_SUPP,
    /** @brief Module  cannot  transition  directly  from  the current power state to the requested power state*/
    PWM_TRANS_NOT_POSSIBLE
} Pwm_PowerStateRequestResultType;

/*******************************************************************************************************/
/**
* @brief      Power state type
* @details    Power state currently active or set as target power state.
* @implements Pwm_PowerStateType_enumeration
*
*/
typedef enum
{
    /** @brief Pwm full power mode */
    PWM_FULL_POWER = 0,
    /** @brief Pwm low power mode */
    PWM_LOW_POWER,
    /** @brief Pwm no define power mode */
    PWM_NODEFINE_POWER
} Pwm_PowerStateType;

/**
* @brief      Output signal level
* @details    This enum specifies the return type of Pwm_GetOutputState
*
* @implements Pwm_OutputStateType_enumeration
*/
typedef enum
{
    /** @brief Pwm level is logic low */
    PWM_LOW = 0,
    /** @brief Pwm level is logic high */
    PWM_HIGH
} Pwm_OutputStateType;

/**
* @brief Ftm IP specific channel configuration structure type
*/
typedef struct
{
    /** @brief Ftm channel id*/
    const Pwm_Ftm_ChannelType nHwChanellId;
    /** @brief Default value for duty cycle: [0-0x8000] (0-100%) */
    const Pwm_PeriodType DefaultPeriod;
    const uint16 u16PwmDefaultDutyCycle;
    Pwm_AlignmentType AlignSet;
    boolean LoopbackCheckEnable;
    boolean InitOutSync;
    #if ((PWM_FTM_MODULE_SINGLE_INTERRUPT == STD_ON))
    boolean isIntEnable;
    pPwm_NotifyType SingleIntNotifyFunc;
    #endif
    #if (PWM_ENABLE_PHASE_SHIFT == STD_ON)
    /** @brief Default value for phase shift: [0-0xFFFE] */
    uint32 TimerNPhaseAdjH;
    uint32 TimerNPhaseAdjL;
    #endif
} Pwm_Ftm_ChannelConfigType;

/**
* @brief Ftm IP specific common to all Ftm channels configuration structure type
*/
typedef struct
{
    /** @brief Id value of the configured FTM module */
    const uint8 u8FtmHwModuleId;
    #if (PWM_ENABLE_PHASE_SHIFT == STD_ON)
    const uint32 SyncLoadCnt;
    /** @brief Default value for phase shift: [0-0xFFFE] */
    const uint32 TimersSyncMask;
    #endif
    #if ((PWM_INTERRUPT_SUPPORTED == STD_ON) && (PWM_FTM_MODULE_SINGLE_INTERRUPT == STD_OFF))
    pPwm_NotifyType pCombineIntNotifyFunc;
    #endif
} Pwm_Ftm_ModuleConfigType;

/**
* @brief      Ftm IP specific channels and module configuration structure type
*/
typedef struct
{
    /** @brief Number of Ftm modules in the Pwm configuration */
    const Pwm_Ftm_ModuleType  nNumModules;
    /** @brief Pointer to the configured channels for the Ftm Module */
    const Pwm_Ftm_ModuleConfigType (*pModulesConfig);
    /** @brief Number of Ftm channels in eacb module of the current the Pwm configuration */
    const Pwm_Ftm_ChannelType  nNumChannels;
    /** @brief Pointer to the configured channels for Ftm */
    const Pwm_Ftm_ChannelConfigType (*pChannelsConfig);
} Pwm_Ftm_ConfigType;
/* PRQA S 3116 ++ */
#pragma pack(push, 4)
typedef struct  {
    uint32      reg_offset;
    uint32      valid_mask;
    uint32      value_set;
    boolean     need_cycle_check;
} Pwm_Ftm_STL_REG_InfoType;
#pragma pack(pop)
/* PRQA S 3116 -- */
typedef struct Pwm_Ftm_Types
{
    uint8       module_id;
    uint8       timer_channel;
    Pwm_Ftm_STL_REG_InfoType* pStl_cycle_Reg_info;
    uint8       reg_info_num;
}Pwm_Ftm_STL_CHANNEL_InfoType;


/*===============================================================================================
*                                       DEFINES AND MACROS
===============================================================================================*/

/*===============================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
===============================================================================================*/

/*===============================================================================================
*                                     FUNCTION PROTOTYPES
===============================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* PWM_FTM_TYPES_H */

/** @} */
