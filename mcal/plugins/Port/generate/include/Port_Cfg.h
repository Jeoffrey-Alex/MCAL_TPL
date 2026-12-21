[!CODE!][!//
/**
* @file    Port_Cfg.h
* @implements Port_Cfg.h_Artifact
*
* @version 1.0.1
* @brief   AUTOSAR Port - PORT driver configuration.
* @details This file contains the PORT driver precompile configuration.
*
* @addtogroup Port
* @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Port PinMux
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifndef PORT_CFG_H
#define PORT_CFG_H

#ifdef __cplusplus
extern "C" {
#endif


/*=================================================================================================
                                         INCLUDE FILES
 1) system and project includes
 2) needed interfaces from external units
 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Port_Pmux_Types.h"


/*=================================================================================================
*                              SOURCE FILE VERSION INFORMATION
=================================================================================================*/

/**
* @brief Parameters that shall be published within the Port driver header file and also in the
*        module's description file
* @details The integration of incompatible files shall be avoided.
*/
#define PORT_VENDOR_ID_CFG_H                       212
/** @violates @ref PORT_CFG_H_REF_1 MISRA 2004 Rule 1.4, The used compilers use more than 31 chars for identifiers */
#define PORT_AR_RELEASE_MAJOR_VERSION_CFG_H        4
/** @violates @ref PORT_CFG_H_REF_1 MISRA 2004 Rule 1.4, The used compilers use more than 31 chars for identifiers */
#define PORT_AR_RELEASE_MINOR_VERSION_CFG_H        4
/** @violates @ref PORT_CFG_H_REF_1 MISRA 2004 Rule 1.4, The used compilers use more than 31 chars for identifiers */
#define PORT_AR_RELEASE_REVISION_VERSION_CFG_H     0
#define PORT_SW_MAJOR_VERSION_CFG_H                1
#define PORT_SW_MINOR_VERSION_CFG_H                0
#define PORT_SW_PATCH_VERSION_CFG_H                1

/*=================================================================================================
*                               FILE VERSION CHECKS
=================================================================================================*/

/* Check if Port_Cfg.h and Port_Pmux_Types.h file are of the same vendor */
#if (PORT_VENDOR_ID_CFG_H != PORT_PMUX_TYPE_VENDOR_ID_H)
    #error "Port_Cfg.h and Port_Pmux_Types.h have different vendor ids"
#endif
/* Check if Port_Cfg.h and Port_Pmux_Types.h file are of the same Autosar version */
#if ((PORT_AR_RELEASE_MAJOR_VERSION_CFG_H != PORT_PMUX_TYPE_AR_RELEASE_MAJOR_VERSION_H)   ||  \
     (PORT_AR_RELEASE_MINOR_VERSION_CFG_H != PORT_PMUX_TYPE_AR_RELEASE_MINOR_VERSION_H)   ||  \
     (PORT_AR_RELEASE_REVISION_VERSION_CFG_H != PORT_PMUX_TYPE_AR_RELEASE_REVISION_VERSION_H) \
    )
    #error "AutoSar Version Numbers of Port_Cfg.h and Port_Pmux_Types.h are different"
#endif
/* Check if Port_Cfg.h and Port_Pmux_Types.h file are of the same software version */
#if ((PORT_SW_MAJOR_VERSION_CFG_H != PORT_PMUX_TYPE_SW_MAJOR_VERSION_H) || \
     (PORT_SW_MINOR_VERSION_CFG_H != PORT_PMUX_TYPE_SW_MINOR_VERSION_H) || \
     (PORT_SW_PATCH_VERSION_CFG_H != PORT_PMUX_TYPE_SW_PATCH_VERSION_H)    \
    )
    #error "Software Version Numbers of Port_Cfg.h and Port_Pmux_Types.h are different"
#endif


/*=================================================================================================
*                                          CONSTANTS
=================================================================================================*/


/*=================================================================================================
*                                      DEFINES AND MACROS
=================================================================================================*/
/** @brief Port GPIO Mode */
#define PORT_ALT0_FUNC_MODE             ((Port_PinModeType)0)
/** @brief Port Alternate 1 Mode */
#define PORT_ALT1_FUNC_MODE             ((Port_PinModeType)1)
/** @brief Port Alternate 2 Mode */
#define PORT_ALT2_FUNC_MODE             ((Port_PinModeType)2)
/** @brief Port Alternate 3 Mode */
#define PORT_ALT3_FUNC_MODE             ((Port_PinModeType)3)
/** @brief Port Alternate 4 Mode */
#define PORT_ALT4_FUNC_MODE             ((Port_PinModeType)4)
/** @brief Port Alternate 5 Mode */
#define PORT_ALT5_FUNC_MODE             ((Port_PinModeType)5)
/** @brief Port Alternate 6 Mode */
#define PORT_GPIO_MODE                  ((Port_PinModeType)6)
/** @brief Port Alternate 7 Mode */
#define PORT_ALT7_FUNC_MODE             ((Port_PinModeType)7)

/**
* @brief Enable/Disable Development Error Detection
*
* @implements   PORT_DEV_ERROR_DETECT_define
*/
#define PORT_DEV_ERROR_DETECT           [!IF "PortGeneral/PortDevErrorDetect"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/**
* @brief Use/remove Port_SetPinDirection function from the compiled driver
*
* @implements   PORT_SET_PIN_DIRECTION_API_define
*/
#define PORT_SET_PIN_DIRECTION_API      [!IF "PortGeneral/PortSetPinDirectionApi"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]


/**
* @brief Use/remove Port_SetPinMode function from the compiled driver
*
* @implements   PORT_SET_PIN_MODE_API_define
*/
#define PORT_SET_PIN_MODE_API           [!IF "PortGeneral/PortSetPinModeApi"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/**
* @brief Support for input interrupt.
*/
#define PORT_PIN_INTERRUPT_SUPPORT      [!IF "PortGeneral/PortEnablePinInterruptSupport"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]


/**
* @brief Use/remove Port_GetVersionInfo function from the compiled driver
*
* @implements   PORT_VERSION_INFO_API_define
*/
#define PORT_VERSION_INFO_API           [!IF "PortGeneral/PortVersionInfoApi"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]


[!NOCODE!]
[!IF "IMPLEMENTATION_CONFIG_VARIANT='VariantPreCompile' and variant:size()<=1"!]
[!CODE!][!//
/**
* @brief Port driver Pre-Compile configuration switch
*/
#define    PORT_PRECOMPILE_SUPPORT      (STD_ON)
[!ENDCODE!][!//
[!ELSE!]
[!CODE!][!//
/**
* @brief Port driver Post-build configuration switch
*/
#define PORT_PRECOMPILE_SUPPORT     (STD_OFF)
[!ENDCODE!][!//
[!ENDIF!][!//
[!ENDNOCODE!]

/**
 * @brief The maximum Number of pin
*/
#define PORT_MAX_PADS                  (85U)

[!NOCODE!][!//
[!FOR "PortNumber" = "num:i(0)" TO "num:i(ecu:get('Port.MaxAvailablePort'))"!][!//
[!//
[!IF "($PortNumber = text:split(ecu:get('Port.AvailablePorts'), ' ' ))"!][!//
[!FOR "PortPinNo" = "0" TO "num:i(text:split(ecu:get('Port.PortNoOfpins'), ' ')[position()-1 = node:fallback(node:current()/../@index,'0')] - 1)"!][!//
[!VAR "PinId" = "num:i($PortNumber) * num:i(32)"!][!//
[!VAR "PinId" = "num:i($PinId) + num:i($PortPinNo)"!][!//
[!VAR "PinId" = "num:i($PinId)"!][!//
[!SELECT "PortConfigSet/PortContainer/*/PortPin/*[PortPinId = num:i($PinId)]"!][!CODE!][!//
/* Symbolic Name: [!"PortPinSymbolicName"!] */
#ifndef PortConf_[!"node:name(../../.)"!]_[!"PortPinSymbolicName"!]
#define PortConf_[!"node:name(../../.)"!]_[!"PortPinSymbolicName"!]    (Port_PinType)([!"PortPinId"!]U)
#endif
[!ENDCODE!][!//
[!ENDSELECT!][!//
[!ENDFOR!][!//
[!ENDIF!]
[!ENDFOR!]
[!ENDNOCODE!][!//

/*=================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
=================================================================================================*/
/**
* @brief   Pad configure Structure.
* @details The structure @p Pad_ConfigType is a type containing the initialization data for the PORT Driver.
*
* @implements Pad_ConfigType_struct
*
* @api
*/
typedef struct
{
    /* Port pins ID */
    Port_PinType  PinId;
    /* Port pins Direction */
    Port_PinDirectionType PinDirection;
    /* Port pins mode */
    Port_PinModeType pinMode;
    /* Port pins input pull state */
    Port_PinPullType PinInputPull;
    /* Port pins initial outupt level configuration */
    Port_PinLevelType PinLevel;
    /* Port pins drive strength configuration */
    uint16 DriverStrength;
    /* Port pin schmit filter enable */
    boolean SchmitEnable;
    /* If Mode changeable is enabled */
    #if (PORT_SET_PIN_MODE_API == STD_ON)
    /* Port pin run time mode changeable or not configuration */
    boolean ModeChangeControl;
    #endif /* PORT_SET_PIN_MODE_API */
    /* If Direction changeable is enabled */
    #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
    /* Port pin run time direction changeable or not configuration */
    boolean DirChangeControl;
    #endif /* PORT_SET_PIN_DIRECTION_API */
    #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
    /* Port pins interrupt enable */
    boolean EnPinInt;
    /* Port pins interrupt type */
    Port_PinInterruptType IntType;
    /* Port pins interrupt Polarity */
    Port_PinIntPolarityType IntPolarity;
    /* Port pins interrupt edge */
    Port_PinIntEdgeType IntEdge;
	/* Port pins interrupt debounce enable */
    boolean EnIntDbc;
    #endif/* PORT_PIN_INTERRUPT_SUPPORT */
}Pad_ConfigType;

/**
* @brief   Structure needed by @p Port_Init().
* @details The structure @p Port_ConfigType is a type for the external data
*          structure containing the initialization data for the PORT Driver.
* @note    The user must use the symbolic names defined in the configuration
*          tool.
*
* @implements Port_ConfigType_struct
*
* @api
*/
typedef struct
{
    const uint32            *pPadDescr;                                                 /**< @brief pad description */
    const Pad_ConfigType    *pPadConfig;                                                /**< @brief pad configuration */
}Port_ConfigType;


#define PORT_START_SEC_CONST_UNSPECIFIED
/**
* @violates @ref PORT_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Port_MemMap.h"

[!MACRO "PortExportDriverConfiguration"!][!//
[!NOCODE!][!//
[!VAR "configName" = "as:name(PortConfigSet)"!][!//
[!IF "var:defined('postBuildVariant')"!][!//
    [!VAR "variantIndex"="0"!][!//
    [!VAR "variantNumber"="variant:size()"!][!//
    [!LOOP "variant:all()"!][!VAR "variantIndex"="$variantIndex + 1"!][!//
[!CODE!][!//
/** @violates @ref PORT_CFG_H_REF_4 Objects shall be defined at block scope */
extern const Port_ConfigType [!"$configName"!]_[!"."!];[!CR!][!//
[!ENDCODE!][!//
    [!ENDLOOP!][!//
[!ELSE!][!//
[!CODE!][!//
/** @violates @ref PORT_CFG_H_REF_4 Objects shall be defined at block scope */
extern const Port_ConfigType [!"$configName"!];[!CR!][!//
[!ENDCODE!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!//
[!ENDMACRO!][!//

[!IF "((IMPLEMENTATION_CONFIG_VARIANT != 'VariantPostBuild') and (variant:size()>1)) or (IMPLEMENTATION_CONFIG_VARIANT = 'VariantPostBuild')"!][!//
[!CALL "PortExportDriverConfiguration"!][!//
[!ENDIF!]

#define PORT_STOP_SEC_CONST_UNSPECIFIED
/**
* @violates @ref PORT_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Port_MemMap.h"

/*=================================================================================================
*                                    FUNCTION PROTOTYPES
=================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* PORT_CFG_H */

/** @} */

/* End of File */
[!ENDCODE!][!//
