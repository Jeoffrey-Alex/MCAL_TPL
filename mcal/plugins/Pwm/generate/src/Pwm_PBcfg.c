//PRQA S 3408 EOF
/**
*   @file       Pwm_PBcfg.c
*   @implements Pwm_PBcfg.c_Artifact
*   @version    1.0.0
*
*   @brief      AUTOSAR Pwm - Pwm post-build configuration file.
*   @details    Post-build configuration structure instances.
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

/*====================================== FTM =================================================*/

    /* Macro used to generate the value of the default period attribute of a Pwm channel using
    either the eTimer IP. The unit measure requested by Autosar for the
    Default Period attribute is 'second'. The plugin allows the user to introduce it either in
    seconds or, if plugin field PwmPeriodInTicks is checked, directly in ticks. In both cases, the value
    is converted to ticks, beucase this is the format used internally by the driver */
    [!MACRO "GeneratFtmChannelPeriodInTicks", "McuClockRefFreqValue", "FtmClockPrescaler"!]
    [!NOCODE!]

        [!VAR "MacVarPeriod" = "PwmPeriodDefault"!]

        [!VAR "MacVarPeriodMax" = "20000"!]

        [!VAR "MacVarPwmPeriodInTicks" = "PwmPeriodInTicks"!]
        [!IF "$MacVarPwmPeriodInTicks = 'true'"!]
            [!VAR "MacVarPeriodTicks" = "num:f($MacVarPeriod)"!]
        [!ELSE!]
            [!VAR "MacVarPeriodTicks" = "num:i(($MacVarPeriod) * ($McuClockRefFreqValue div $FtmClockPrescaler))"!]
        [!ENDIF!]
        [!VAR "MacChannelFreq" =  "$McuClockRefFreqValue div ($MacVarPeriodTicks * $FtmClockPrescaler)"!]
        [!IF "num:i($MacVarPeriodTicks) < 1"!]
            [!WARNING!]
[Warning in variant: [!"variant:name()"!]] The configured period/ticks for channel: [!"PwmChannelId"!] is smaller than 1 tick: [!"$MacVarPeriodTicks"!]
The plugin performs the conversion from Period to ticks if requested.
To solve this problem change the configured Period/ticks or change the Pwm clock tree settings.
            [!ENDWARNING!]
        [!ENDIF!]

        [!IF "num:i($MacVarPeriodTicks) > $MacVarPeriodMax"!]
            [!ERROR!]
[Error in variant: [!"variant:name()"!]] The configured period/ticks for PwmChannelId '[!"PwmChannelId"!]' is [!"$MacVarPeriodTicks"!] which is larger than the maximum allowed value for the period, which is [!"$MacVarPeriodMax"!] ticks
The plugin performs the conversion from Period to ticks if requested.
To solve this problem change the configured Period/ticks or change the Pwm clock tree settings.
            [!ENDERROR!]
        [!ENDIF!]

        [!VAR "OutVareTimerChannelDefaultPeriodComment" = "concat(', freq = ', $MacChannelFreq, ' Hz')"!]
        [!VAR "OutVareTimerChannelDefaultPeriod"        = "num:i($MacVarPeriodTicks)"!]
    [!ENDNOCODE!]
    [!ENDMACRO!]

/*==================================== GENERAL =================================================*/
#ifdef __cplusplus
extern "C" {
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg_C_REF_1
* Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to
* prevent the contents of a header file being included twice. All header files are
* protected against multiple inclusions.
*
* @section Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg_C_REF_2
* Violates MISRA 2004 Required Rule 8.10, external ... could be made static
* The respective code could not be made static because of layers architecture design of the driver.
*
* @section Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg_C_REF_3
* Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements and comments
* before "#include". This violation  is not  fixed since  the inclusion  of MemMap.h
* is as  per Autosar  requirement MEMMAP003.
*
* @section Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg_C_REF_4
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not
* rely on the significance of more than 31 characters.
* This is not a violation since all the compilers used interpret the identifiers correctly.*
*
* @section Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg_C_REF_5
* Violates MISRA 2004 Required Rule 8.8, An external object or function shall be declared in one and only one file.
* The violation is detected as multiple configurations are needed for exposing as much code as possible.
*/

/*==================================================================================================
*                                         INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Pwm.h"
#include "Pwm_Cfg.h"
#include "Pwm_Ftm_Types.h"
/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @{
* @file           Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c
*/

#define PWM_PBCFG_VENDOR_ID_C                      212
#define PWM_PBCFG_MODULE_ID_C                      121
#define PWM_PBCFG_AR_RELEASE_MAJOR_VERSION_C       4
#define PWM_PBCFG_AR_RELEASE_MINOR_VERSION_C       4
#define PWM_PBCFG_AR_RELEASE_REVISION_VERSION_C    0
#define PWM_PBCFG_SW_MAJOR_VERSION_C               1
#define PWM_PBCFG_SW_MINOR_VERSION_C               0
#define PWM_PBCFG_SW_PATCH_VERSION_C               7
/**@}*/

/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/
/* Check if header file and Pwm.h header file are of the same vendor */
#if (PWM[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBCFG_VENDOR_ID_C != PWM_VENDOR_ID)
    #error "Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c and Pwm.h have different vendor ids"
#endif

/* Check if header file and Pwm.h header file are of the same Autosar version */
#if ((PWM[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBCFG_AR_RELEASE_MAJOR_VERSION_C != PWM_AR_RELEASE_MAJOR_VERSION) || \
        (PWM[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBCFG_AR_RELEASE_MINOR_VERSION_C != PWM_AR_RELEASE_MINOR_VERSION) || \
        (PWM[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBCFG_AR_RELEASE_REVISION_VERSION_C != PWM_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c and Pwm.h are different"
#endif

/* Check if header file and Pwm.h header file are of the same software version */
#if ((PWM[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBCFG_SW_MAJOR_VERSION_C != PWM_SW_MAJOR_VERSION) || \
        (PWM[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBCFG_SW_MINOR_VERSION_C != PWM_SW_MINOR_VERSION)  || \
        (PWM[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBCFG_SW_PATCH_VERSION_C != PWM_SW_PATCH_VERSION))
    #error "Software Version Numbers of Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c and Pwm.h are different"
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL VARIABLES
==================================================================================================*/

#define PWM_START_SEC_CODE
/*
* @violates @ref Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg_C_REF_1 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"


#define PWM_STOP_SEC_CODE
/*
* @violates @ref Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg_C_REF_1 precautions to prevent the contents
*        of a header file being included twice
*/
/*
* @violates @ref Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg_C_REF_3 #include statements in a file should
* only be preceded by other preprocessor directives or comments.
*/
#include "Pwm_MemMap.h"

/*==================================================================================================
*                                       GLOBAL CONSTANTS
==================================================================================================*/

/* @violates @ref Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg_C_REF_4 Identifier exceeds 31 chars. */
#define PWM_START_SEC_CONFIG_DATA_UNSPECIFIED
/* @violates @ref Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg_C_REF_1 MISRA 2004 Required Rule 19.15, precautions to prevent the
*  contents of a header file being included twice.*/
/* @violates @ref Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg_C_REF_3 MISRA 2004 Required Rule 19.1, only preprocessor statements
*  and comments before "#include" */
#include "Pwm_MemMap.h"


[!SELECT "PwmConfigSet"!]
[!NOCODE!]

/* Validate Pwm configuration */
[!VAR "PwmChannels" = "num:i(count(./PwmChannelConfigSet/PwmChannel/*))"!][!//
[!VAR "PwmFtmModules" = "num:i(count(./PWMModuleConfig/PwmModule/*))"!][!//

[!ENDNOCODE!]

/**
* @brief Number of configured Pwm channels
*/
#define PWM_CONF_FTM_CHANNELS_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]            ((uint8) [!"$PwmChannels"!]U)

/**
* @brief Number of configured Ftm channels
*/
#define PWM_CONF_FTM_MODULE_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]          ((uint8) [!"$PwmFtmModules"!]U)

[!SELECT "PWMModuleConfig"!]
[!VAR "PwmSingleIntFlag" = "0"!]
[!LOOP "PwmModule/*"!]
[!VAR "ModuleName" = "(FtmModule)"!][!//
/**@brief PWM module ID [!"$ModuleName"!] channel Interrupt**/
[!LOOP "PwmFtmChannels/*"!][!//
    [!IF "node:exists(./PWMSingleNotification)"!][!//
        [!VAR "PwmSingleIntFlag" = "1"!][!//
        [!VAR "PWMSingleNotification" = "normalize-space(./PWMSingleNotification)"!][!//
        [!IF "PWMSingleNotification != 'NULL_PTR'"!]
extern ISR([!"$PWMSingleNotification"!]);
        [!ENDIF!]
    [!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!]
[!ENDSELECT!]

[!ENDSELECT!]
/*================================= Configuration for FTM ======================================*/

/**
* @brief        Configurations for PWM channels using FTM
*
*/
[!SELECT "PwmConfigSet"!]
static const Pwm_Ftm_ChannelConfigType Pwm_Ftm_ChannelConfig_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][PWM_CONF_FTM_CHANNELS_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]] =
{
[!SELECT "PWMModuleConfig"!]
[!VAR "FtmChanDefDuty" = "0"!][!//
[!VAR "FtmChanDefPeroid" = "0"!][!//
[!LOOP "PwmModule/*"!]
[!VAR "ModuleName" = "(FtmModule)"!][!//
/**@brief  PWM module ID [!"$ModuleName"!]**/[!//
    [!LOOP "PwmFtmChannels/*"!][!//
        [!VAR "PwmSingleIntFlag" = "0"!][!//
        [!VAR "ChannelIndex" = "@name"!][!//
        [!VAR "NameChannel" = "PwmFtmChannelId"!][!//
        [!IF "node:exists(./PWMSingleNotification)"!][!//
            [!VAR "PwmSingleIntFlag" = "1"!][!//
            [!VAR "PWMSingleNotification" = "normalize-space(./PWMSingleNotification)"!][!//
        [!ENDIF!][!//
        [!/*WARNING!] INFO ChannelIndex:[!"$ChannelIndex"!]  NameChannel: [!"$NameChannel"!][!ENDWARNING*/!][!//
        [!VAR "ChannelProcessed" = "0"!][!//
        [!SELECT "../../../../../PwmChannelConfigSet"!][!//
        [!LOOP "PwmChannel/*"!][!//
            [!VAR "PwmFtmChannelRef" = "node:name(node:ref(./PwmFtmChannel))"!][!//
            [!VAR "PwmModuleID" = "PwmHwIP"!][!//
            [!IF "($ChannelIndex) = ($PwmFtmChannelRef) and ($ChannelProcessed = 0)and ($PwmModuleID) = ($ModuleName)"!][!//
                [!/*WARNING!] INFO ChannelIndex [!"$ChannelIndex"!] PwmFtmChannelRef: [!"$PwmFtmChannelRef"!][!ENDWARNING*/!][!//
                [!VAR "ChannelProcessed" = "1"!][!//
                [!VAR "FtmChanDefDuty" = "node:value(PwmDutycycleDefault)"!][!//
                [!VAR "FtmChanDefPeroid" = "num:i((PwmPeriodDefault)*1000)"!]
    {
        [!"$NameChannel"!]_INDEX,
        [!"$FtmChanDefPeroid"!],        /*PwmPeriodDefault value *1000 */
        (uint16)[!"num:inttohex($FtmChanDefDuty, 4)"!]U,
        PWM_INDEPENDENT,
        [!IF "PwmLoopBackCheck"!]TRUE[!ELSE!]FALSE[!ENDIF!],/*STL: pwm loopback*/
        [!IF "PwmInitOutSync"!]TRUE[!ELSE!]FALSE[!ENDIF!],/*pwm output sync with init finish*/
        #if ((PWM_FTM_MODULE_SINGLE_INTERRUPT == STD_ON))
        [!IF "$PwmSingleIntFlag = 1"!]
        TRUE,
        [!"$PWMSingleNotification"!],
        [!ELSE!]
        FALSE,
        NULL_PTR,
        [!ENDIF!]
        #endif
        #if (PWM_ENABLE_PHASE_SHIFT == STD_ON)
        /** @brief Default value for phase shift: [0-0xFFFE] */
        (uint32) 0U,
        (uint32) 0U,
        #endif
    },
        [!ENDIF!][!//
        [!ENDLOOP!][!//
        [!ENDSELECT!][!//
    [!ENDLOOP!][!//
[!ENDLOOP!]
[!ENDSELECT!]
};
[!ENDSELECT!]

/**
* @brief        Configurations for all FTM module supported by the platform
*
*/
/*
* @violates @ref Pwm_Cfg_C_REF_2 external ... could be made static
*/
[!SELECT "PwmConfigSet"!]
static const Pwm_Ftm_ModuleConfigType Pwm_Ftm_ModuleConfig_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][PWM_CONF_FTM_MODULE_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]] =
{
[!SELECT "PWMModuleConfig"!]
[!LOOP "PwmModule/*"!]
[!VAR "ModuleName" = "(FtmModule)"!][!/*WARNING!] INFO ModuleName: [!"$ModuleName"!][!ENDWARNING*/!][!//
    {
        [!"$ModuleName"!],
        #if (PWM_ENABLE_PHASE_SHIFT == STD_ON)
        /** @brief Default value for phase shift: [0-0xFFFE] */
        (uint32) 0U,
        (uint32) 0U,
        #endif
        #if ((PWM_INTERRUPT_SUPPORTED == STD_ON) && (PWM_FTM_MODULE_SINGLE_INTERRUPT == STD_OFF))
        [!IF "node:exists(./PwmSetCombineInt)"!][!//
        [!VAR "PWMCombineNotification" = "normalize-space(./PwmSetCombineInt)"!][!//
        [!"$PWMCombineNotification"!],[!//
        [!ELSE!]
        NULL_PTR,[!//
        [!ENDIF!]
        #endif
    },
[!ENDLOOP!]
[!ENDSELECT!]
};
[!ENDSELECT!]

/**
* @brief        FTM IP configuration
*
*/
const Pwm_Ftm_ConfigType Pwm_IP_Config=
{
    /** @brief Number of Ftm modules in the Pwm configuration */
     PWM_CONF_FTM_MODULE_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!],

    /** @brief Pointer to the array of Ftm Module configurations */
    Pwm_Ftm_ModuleConfig_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!],

    /** @brief Number of Ftm channels in each Ftm module used in the current Pwm configuration */
     PWM_CONF_FTM_CHANNELS_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!],

    /** @brief Pointer to the array of Ftm enabled Pwm channel configurations */
    Pwm_Ftm_ChannelConfig_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][!CR!]
};


/*============================== High level configuration ===================================*/
/**
@brief   Pwm high level configuration structure
*/
/*
* @violates @ref Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg_C_REF_2 external ... could be made static
*/
const Pwm_ConfigType Pwm_Config =
{
    &Pwm_IP_Config,
};

/* @violates @ref Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg_C_REF_4 Identifier exceeds 31 chars. */
#define PWM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/** @violates @ref Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg_C_REF_1 MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
/*
* @violates @ref Pwm[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg_C_REF_3 #include statements in a file should
* only be preceded by other preprocessor directives or comments.
*/
#include "Pwm_MemMap.h"

/*==================================================================================================
*                                       GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                    LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                        LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                        GLOBAL FUNCTIONS
==================================================================================================*/


#ifdef __cplusplus
}
#endif

