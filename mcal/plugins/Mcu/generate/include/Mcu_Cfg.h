/**
*  @file    Mcu_Cfg.h
*  @implements Mcu_Cfg.h_Artifact
*  @version 1.0.0
*
*   @brief   AUTOSAR Mcu - Configuration file for the driver.
*   @details Precompile parameters and extern configuration.
*
*  @addtogroup MCU
*  @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           :
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef MCU_CFG_H
#define MCU_CFG_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
                                         INCLUDE FILES
 1) system and project includes
 2) needed interfaces from external units
 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Mcal.h"

/*==================================================================================================
                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define MCU_CFG_VENDOR_ID                        212
/** @violates @ref Mcu_CFG_H_REF_4 MISRA 2004 Required Rule 1.4 */
#define MCU_CFG_AR_RELEASE_MAJOR_VERSION         4
/** @violates @ref Mcu_CFG_H_REF_4 MISRA 2004 Required Rule 1.4 */
#define MCU_CFG_AR_RELEASE_MINOR_VERSION         4
/** @violates @ref Mcu_CFG_H_REF_4 MISRA 2004 Required Rule 1.4 */
#define MCU_CFG_AR_RELEASE_REVISION_VERSION      0
#define MCU_CFG_SW_MAJOR_VERSION                 1
#define MCU_CFG_SW_MINOR_VERSION                 0
#define MCU_CFG_SW_PATCH_VERSION                 3
#define MCU_MODULE_ID                            101

/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Mcal header file are of the same Autosar version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if ((MCU_CFG_AR_RELEASE_MAJOR_VERSION != MCAL_AR_RELEASE_MAJOR_VERSION) || \
         (MCU_CFG_AR_RELEASE_MINOR_VERSION != MCAL_AR_RELEASE_MINOR_VERSION) \
        )
        #error "AutoSar Version Numbers of Mcu_Cfg.h and Mcal.h are different"
    #endif
#endif

/*==================================================================================================
                                           DEFINES AND MACROS
==================================================================================================*/
/**
* @brief      Specifies the InstanceId of this module instance.
*/
#define MCU_INSTANCE_ID                 ((uint8)0x0U)

/**
@{
* @brief            Service Ids for MCU APIs.
*/
#define MCU_INIT_ID                     ((uint8)0x00U)
#define MCU_INITRAMSECTION_ID           ((uint8)0x01U)
#define MCU_INITCLOCK_ID                ((uint8)0x02U)
#define MCU_DISTRIBUTEPLLCLOCK_ID       ((uint8)0x03U)
#define MCU_GETPLLSTATUS_ID             ((uint8)0x04U)
#define MCU_GETRESETREASON_ID           ((uint8)0x05U)
#define MCU_GETRESETRAWVALUE_ID         ((uint8)0x06U)
#define MCU_PERFORMRESET_ID             ((uint8)0x07U)
#define MCU_SETMODE_ID                  ((uint8)0x08U)
#define MCU_GETVERSIONINFO_ID           ((uint8)0x09U)
#define MCU_GETRAMSTATE_ID              ((uint8)0x0AU)
/**@}*/

/**
@{
* @brief            Development error values are of type uint8.
*                   The following errors and exceptions shall be detectable by the MCU module depending on its
*                   build version (development/production mode).
*
*/
#define MCU_E_PARAM_CONFIG              ((uint8)0x0AU)
#define MCU_E_PARAM_CLOCK               ((uint8)0x0BU)
#define MCU_E_PARAM_MODE                ((uint8)0x0CU)
#define MCU_E_PARAM_RAMSECTION          ((uint8)0x0DU)
#define MCU_E_PLL_NOT_LOCKED            ((uint8)0x0EU)
#define MCU_E_UNINIT                    ((uint8)0x0FU)
#define MCU_E_PARAM_POINTER             ((uint8)0x10U)
#define MCU_E_INIT_FAILED               ((uint8)0x11U)
#define MCU_E_SWITCH_MODE_INVALID       ((uint8)0x12U)
#define MCU_E_ALLREADY_INITIALIZED      ((uint8)0x13U)


/**
* @brief            Pre-processor switch for enabling the development error detection and reporting to the DET.
*                   The detection of development errors is configurable (ON / OFF) at pre-compile time.
*/
#define MCU_DEV_ERROR_DETECT   [!IF "McuGeneralConfiguration/McuDevErrorDetect = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]


/**
* @brief            Pre-processor switch to enable/disable the API to read out the modules version information.
*/
#define MCU_VERSION_INFO_API   [!IF "McuGeneralConfiguration/McuVersionInfoApi = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]


/**
* @brief            Pre-processor switch to enable/disable the API Mcu_GetRamState.
*/
#define MCU_GET_RAM_STATE_API   [!IF "McuGeneralConfiguration/McuGetRamStateApi = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]


/**
* @brief            If this parameter is set to FALSE, the clock initialization has to be disabled from the MCU driver.
*/
#define MCU_INIT_CLOCK   [!IF "McuGeneralConfiguration/McuInitClock = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]


/**
* @brief            This parameter shall be set True, if the H/W does not have a PLL or the PLL circuitry is enabled after the power on without S/W intervention.
*/
#define MCU_NO_PLL   [!IF "McuGeneralConfiguration/McuNoPll = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/**
* @brief            The function Mcu_PerformReset is only available if the runtime parameter McuPerformResetApi is set to TRUE.
*/
#define MCU_PERFORM_RESET_API   [!IF "McuGeneralConfiguration/McuPerformResetApi = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]


/**
* @brief            Enable/Disable the API for reporting the Dem Error. The M57 not support reporting the Dem Error
*/
#define MCU_DISABLE_DEM_REPORT_ERROR_STATUS     (STD_ON)


/**
* @brief            Maximum number of MCU Clock configurations.
*/[!NOCODE!]
[!VAR "MaxNoOfClkCfgs" = "0"!]
[!IF "$MaxNoOfClkCfgs < num:i(count(McuModuleConfiguration/McuClockSettingConfig/*))"!]
    [!VAR "MaxNoOfClkCfgs" = "num:i(count(McuModuleConfiguration/McuClockSettingConfig/*))"!]
[!ENDIF!]
[!ENDNOCODE!]
#define MCU_MAX_CLKCONFIGS   ((uint32)[!"num:i($MaxNoOfClkCfgs)"!]U)


/**
* @brief            Maximum number of MCU Mode configurations.
*/[!NOCODE!]
[!VAR "MaxNoOfModeCfgs" = "0"!]
[!IF "$MaxNoOfModeCfgs < num:i(count(McuModuleConfiguration/McuModeSettingConf/*))"!]
    [!VAR "MaxNoOfModeCfgs" = "num:i(count(McuModuleConfiguration/McuModeSettingConf/*))"!]
[!ENDIF!]
[!ENDNOCODE!]
#define MCU_MAX_MODECONFIGS   ((uint32)[!"num:i($MaxNoOfModeCfgs)"!]U)


/**
* @brief            Maximum number of MCU Ram configurations.
*/[!NOCODE!]
[!VAR "MaxNoOfRamCfgs" = "0"!]
[!IF "$MaxNoOfRamCfgs < num:i(McuModuleConfiguration/McuRamSectors)"!]
    [!VAR "MaxNoOfRamCfgs" = "num:i(McuModuleConfiguration/McuRamSectors)"!]
[!ENDIF!]
[!ENDNOCODE!]
#define MCU_MAX_RAMCONFIGS   ((uint32)[!"num:i($MaxNoOfRamCfgs)"!]U)
[!NOCODE!]
    [!IF "$MaxNoOfRamCfgs = 0"!]
    [!CODE!]#define MCU_MAX_NORAMCONFIGS[!ENDCODE!]
    [!ENDIF!]
[!ENDNOCODE!]

[!CODE!]
/**
* @brief            Pre-compile Support.
*/
#define MCU_PRECOMPILE_SUPPORT   [!IF "(IMPLEMENTATION_CONFIG_VARIANT = 'VariantPreCompile') and (variant:size() <= 1)"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]
[!ENDCODE!]

/**
* @brief            Maximum number of reset status.
*/
#define MCU_RESET_STATUS_NUMBER                          ((uint8)0x7)
[!//
[!MACRO "McuExportDriverConfiguration"!][!//
[!NOCODE!][!//
[!VAR "configName"="as:name(McuModuleConfiguration)"!][!//
[!CODE!][!//

/**
* @brief            Pre-Compile structure from Mcu_Cfg.c file.
*/
/** @violates @ref Mcu_CFG_H_REF_2 MISRA 2004 Required Rule 19.4, This is not a macro, it can not be included in () or {} */
#define MCU_CONF_PB \
[!ENDCODE!][!//
[!IF "var:defined('postBuildVariant')"!][!//
    [!VAR "variantIndex"="0"!][!//
    [!VAR "variantNumber"="variant:size()"!][!//
    [!LOOP "variant:all()"!][!VAR "variantIndex"="$variantIndex + 1"!][!//
    [!//
        [!CODE!][!WS4!]extern const Mcu_ConfigType [!"$configName"!]_[!"."!];[!IF "$variantIndex < $variantNumber"!]\[!ENDIF!][!CR!][!ENDCODE!]
    [!ENDLOOP!][!//
[!ELSE!][!//
    [!CODE!][!WS4!]extern const Mcu_ConfigType [!"$configName"!];[!CR!][!ENDCODE!]
[!ENDIF!][!ENDNOCODE!][!//
[!ENDMACRO!]

[!IF "((IMPLEMENTATION_CONFIG_VARIANT != 'VariantPostBuild') and (variant:size()>1)) or (IMPLEMENTATION_CONFIG_VARIANT = 'VariantPostBuild')"!]
    [!CALL "McuExportDriverConfiguration"!]
[!ENDIF!]

/*==================================================================================================
                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/**
* @brief            The Mcu_ModeType specifies the identification (ID) for a MCU mode, configured via configuration structure.
* @details          The type shall be uint8, uint16 or uint32.
*
* @implements     Mcu_ModeType_typedef
*
*/
typedef uint32 Mcu_ModeType;

/**
* @brief            The Mcu_RamSectionType specifies the identification (ID) for a RAM section, configured via the configuration structure.
*                   The type shall be uint8, uint16 or uint32, based on best performance.
* @implements Mcu_RamSectionType_typedef
*/
typedef uint32 Mcu_RamSectionType;

/**
* @brief            The Mcu_RamIndexType specifies the variable for indexinf RAM sections.
*                   The type shall be uint8, uint16 or uint32, based on best performance.
*
*/
typedef uint32 Mcu_RamIndexType;

/**
* @brief            The Mcu_RamSizeType specifies the RAM section size.
*                   The type shall be uint8, uint16 or uint32, based on best performance.
*
*/
typedef uint32 Mcu_RamSizeType;

/**
* @brief            The Mcu_RamWriteSizeType specifies the RAM section write size.
*                   The type shall be uint8, uint16 or uint32, based on best performance.
*
*/
typedef uint32 Mcu_RamWriteSizeType;

#if (MCU_INIT_CLOCK == STD_ON)
/**
* @brief          Defines the identification (ID) for clock setting configured via the configuration structure.
* @details        The type shall be uint8, uint16 or uint32, depending on uC platform.
*
* @implements Mcu_ClockType_typedef
*/
typedef uint32 Mcu_ClockType;
#endif /* (MCU_INIT_CLOCK == STD_ON) */


/**
* @brief            Definition of a RAM section within the configuration structure.
*                   The definitions for each RAM section within the structure Mcu_ConfigType shall contain:
*                   - RAM section base address
*                   - Section size
*                   - Data pre-setting to be initialized
*
*/
typedef struct
{
    Mcu_RamSectionType Mcu_RamSectorId;     /**< @brief The ID for Ram Sector configuration. */
    uint8 *Mcu_pu8RamBaseAddr;      	   /**< @brief RAM section base address. */
    Mcu_RamSizeType Mcu_RamSize;		   /**< @brief RAM section size. */
    uint64 Mcu_u64RamDefaultValue;		   /**< @brief RAM default value for initialization. */
    Mcu_RamWriteSizeType Mcu_RamWriteSize; /**< @brief RAM section write size. */
} Mcu_RamConfigType;

/**
* @brief            The type Mcu_RawResetType specifies the reset reason in raw register format, read from a reset status register.
* @details          The type shall be uint8, uint16 or uint32 based on best performance.
*
* @implements Mcu_RawResetType_typedef
*
*/
typedef uint32 Mcu_RawResetType;   /**< @brief Destructive and Functional Reset Events Log. */

/**
* @brief            DEM error reporting configuration.
* @details          This structure contains information DEM error reporting
*/
typedef struct
{
    Mcal_DemErrorType Mcu_E_TimeoutFailureCfg;
    Mcal_DemErrorType Mcu_E_InvalidModeConfigCfg;
    Mcal_DemErrorType Mcu_E_SscmCerFailureCfg;

} Mcu_DemConfigType;


/*==================================================================================================
                                       CONSTANTS
==================================================================================================*/
#if (MCU_INIT_CLOCK == STD_ON)
/**
* @brief            Create defines with the IDs assigned to Mcu Clock configurations.
*                   These IDs will be transmitted as input parameters for Mcu_InitClock() API.
*/
[!LOOP "McuModuleConfiguration/McuClockSettingConfig/*"!]
/** @violates @ref Mcu_CFG_H_REF_4 MISRA 2004 Required Rule 1.4 */
#define [!"name(.)"!]   ((Mcu_ClockType)[!"num:i( num:i(McuClockSettingId))"!]U)
/** @violates @ref Mcu_CFG_H_REF_4 MISRA 2004 Required Rule 1.4, this defines are checked */
#define McuConf_McuClockSettingConfig_[!"name(.)"!]   ((Mcu_ClockType)[!"num:i( num:i(McuClockSettingId))"!]U)
[!ENDLOOP!]
#endif /* (MCU_INIT_CLOCK == STD_ON) */

/**
* @brief            Create defines with the IDs assigned to Mcu Mode configurations.
*                   These IDs will be transmitted as input parameters for Mcu_SetMode() API.
*/
[!LOOP "McuModuleConfiguration/McuModeSettingConf/*"!]
/** @violates @ref Mcu_CFG_H_REF_4 MISRA 2004 Required Rule 1.4 */
#define [!"name(.)"!]   ((Mcu_ModeType)[!"num:i( num:i(McuMode))"!]U)
/** @violates @ref Mcu_CFG_H_REF_4 MISRA 2004 Required Rule 1.4, this defines are checked */
#define McuConf_McuModeSettingConf_[!"name(.)"!]   ((Mcu_ModeType)[!"num:i( num:i(McuMode))"!]U)
[!ENDLOOP!]


/**
* @brief            Create defines with the IDs assigned to Mcu RAM Section configurations.
*                   These IDs will be transmitted as input parameters for Mcu_InitRamSection() API.
*/
[!LOOP "McuModuleConfiguration/McuRamSectorSettingConf/*"!]
/** @violates @ref Mcu_CFG_H_REF_4 MISRA 2004 Required Rule 1.4 */
#define [!"name(.)"!]   ((Mcu_RamSectionType)[!"num:i(McuRamSectorId)"!]U)
/** @violates @ref Mcu_CFG_H_REF_4 MISRA 2004 Required Rule 1.4 */
#define McuConf_McuRamSectorSettingConf_[!"name(.)"!]   ((Mcu_RamSectionType)[!"num:i(McuRamSectorId)"!]U)
[!ENDLOOP!]

/*==================================================================================================
                                             ENUMS
==================================================================================================*/
/**
* @brief            Type of the return value of the function Mcu_GetPllStatus.
* @details          The type of Mcu_PllStatusType is an enumeration with the following values:
*                       MCU_PLL_LOCKED, MCU_PLL_UNLOCKED, MCU_PLL_STATUS_UNDEFINED.
*
* @implements     Mcu_PllStatusType_enumeration
*
*/
typedef enum
{
    MCU_PLL_LOCKED = 0x33U,   /**< @brief PLL is locked. */
    MCU_PLL_UNLOCKED = 0xCCU,   /**< @brief PLL is unlocked. */
    MCU_PLL_STATUS_UNDEFINED = 0x5AU   /**< @brief PLL Status is unknown. */

} Mcu_PllStatusType;

/**
* @brief            The type Mcu_ResetType, represents the different reset that a specified MCU can have.
* @details          The MCU module shall provide at least the values MCU_POWER_ON_RESET and MCU_RESET_UNDEFINED for the enumeration Mcu_ResetType.
*
* @implements Mcu_ResetType_enumeration
*/

typedef enum
{
    MCU_POWER_ON_RESET=0x00U,   /**< @brief Power on event.  */
    MCU_SW_RESET,               /**< @brief Software destructive reset. */
    MCU_FOSU_RESET,             /**< @brief FOSU failure to react reset. */
    MCU_FCU_RESET,              /**< @brief FCU failure to react reset. */
    MCU_WATCHDOG4_RESET,        /**< @brief WDG failure to react reset. */
    MCU_WATCHDOG5_RESET,        /**< @brief WDG failure to react reset. */
    MCU_THM_RESET,              /**< @brief THM reset . */
    MCU_LBIST_RESET,            /**< @brief LBIST failure to react reset. */
    MCU_MULTIPLE_RESET_REASON,  /**< @brief More than one reset events are logged */
    MCU_RESET_UNDEFINED         /**< @brief Undefined reset source. */
} Mcu_ResetType;

/**
* @brief            MCU raw reset value mapping to Mcu_ResetType configuration.
* @details          This structure maps value from raw reason to Mcu_ResetType.
*/
typedef struct
{
    uint32        Mcu_RawResetValMask;
    Mcu_ResetType Mcu_ResetReason;
} Mcu_ResetStatusMapType;

#if (MCU_GET_RAM_STATE_API == STD_ON)
/**
* @brief            Ram State of the microcontroller.
* @details          This is the Ram State data type returned by the function Mcu_GetRamState() of the Mcu module.
*/
typedef enum
{
    MCU_RAMSTATE_INVALID = 0U,   /**< @brief RAM content is not valid or unknown (default). */
    MCU_RAMSTATE_VALID   /**< @brief RAM content is valid. */

} Mcu_RamStateType;
#endif /* (MCU_GET_RAM_STATE_API == STD_ON) */


/*==================================================================================================
                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
                                     EXTERN SECTION
==================================================================================================*/



#if (MCU_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
#define MCU_START_SEC_VAR_INIT_UNSPECIFIED
/** @violates @ref Mcu_CFG_H_REF_5 MISRA 2004 Advisory Rule 19.1, only preprocessor statements and comments before '#include' MemMap.h*/
/** @violates @ref Mcu_CFG_H_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Mcu_MemMap.h"
/**
* @brief            Local copy of the pointer to the configuration data
*/
/** @violates @ref Mcu_CFG_H_REF_3 MISRA 2004 Required Rule 8.7, these object are used trough the entire MCU code*/
extern const Mcu_DemConfigType *Mcu_pDemCfgPtr;

#define MCU_STOP_SEC_VAR_INIT_UNSPECIFIED
/** @violates @ref Mcu_CFG_H_REF_5 MISRA 2004 Advisory Rule 19.1, only preprocessor statements and comments before '#include' MemMap.h*/
/** @violates @ref Mcu_CFG_H_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Mcu_MemMap.h"
#endif

#define MCU_START_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref Mcu_PBcfg_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
* @violates @ref Mcu_PBcfg_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor
*                            statements and comments before '#include'
*/
#include "Mcu_MemMap.h"

extern const Mcu_ResetStatusMapType Mcu_ResetStatusMapTbl[MCU_RESET_STATUS_NUMBER];

extern const Mcu_DemConfigType Mcu_Dem_Config;

#define MCU_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref Mcu_PBcfg_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
* @violates @ref Mcu_PBcfg_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor
*                            statements and comments before '#include'
*/
#include "Mcu_MemMap.h"
/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* #ifndef MCU_CFG_H */

/** @} */

