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
#define PORT_DEV_ERROR_DETECT           (STD_ON)

/**
* @brief Use/remove Port_SetPinDirection function from the compiled driver
*
* @implements   PORT_SET_PIN_DIRECTION_API_define
*/
#define PORT_SET_PIN_DIRECTION_API      (STD_ON)


/**
* @brief Use/remove Port_SetPinMode function from the compiled driver
*
* @implements   PORT_SET_PIN_MODE_API_define
*/
#define PORT_SET_PIN_MODE_API           (STD_ON)

/**
* @brief Support for input interrupt.
*/
#define PORT_PIN_INTERRUPT_SUPPORT      (STD_ON)


/**
* @brief Use/remove Port_GetVersionInfo function from the compiled driver
*
* @implements   PORT_VERSION_INFO_API_define
*/
#define PORT_VERSION_INFO_API           (STD_OFF)


/**
* @brief Port driver Post-build configuration switch
*/
#define PORT_PRECOMPILE_SUPPORT     (STD_OFF)


/**
 * @brief The maximum Number of pin
*/
#define PORT_MAX_PADS                  (85U)

/* Symbolic Name: PORT_1_PIN_0 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_0
#define PortConf_PortContainer_0_PORT_1_PIN_0    (Port_PinType)(0U)
#endif
/* Symbolic Name: PORT_1_PIN_1 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_1
#define PortConf_PortContainer_0_PORT_1_PIN_1    (Port_PinType)(1U)
#endif
/* Symbolic Name: PORT_1_PIN_2 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_2
#define PortConf_PortContainer_0_PORT_1_PIN_2    (Port_PinType)(2U)
#endif
/* Symbolic Name: PORT_1_PIN_3 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_3
#define PortConf_PortContainer_0_PORT_1_PIN_3    (Port_PinType)(3U)
#endif
/* Symbolic Name: PORT_1_PIN_4 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_4
#define PortConf_PortContainer_0_PORT_1_PIN_4    (Port_PinType)(4U)
#endif
/* Symbolic Name: PORT_1_PIN_5 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_5
#define PortConf_PortContainer_0_PORT_1_PIN_5    (Port_PinType)(5U)
#endif
/* Symbolic Name: PORT_1_PIN_6 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_6
#define PortConf_PortContainer_0_PORT_1_PIN_6    (Port_PinType)(6U)
#endif
/* Symbolic Name: PORT_1_PIN_7 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_7
#define PortConf_PortContainer_0_PORT_1_PIN_7    (Port_PinType)(7U)
#endif
/* Symbolic Name: PORT_1_PIN_8 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_8
#define PortConf_PortContainer_0_PORT_1_PIN_8    (Port_PinType)(8U)
#endif
/* Symbolic Name: PORT_1_PIN_9 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_9
#define PortConf_PortContainer_0_PORT_1_PIN_9    (Port_PinType)(9U)
#endif
/* Symbolic Name: PORT_1_PIN_10 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_10
#define PortConf_PortContainer_0_PORT_1_PIN_10    (Port_PinType)(10U)
#endif
/* Symbolic Name: PORT_1_PIN_11 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_11
#define PortConf_PortContainer_0_PORT_1_PIN_11    (Port_PinType)(11U)
#endif
/* Symbolic Name: PORT_1_PIN_12 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_12
#define PortConf_PortContainer_0_PORT_1_PIN_12    (Port_PinType)(12U)
#endif
/* Symbolic Name: PORT_1_PIN_13 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_13
#define PortConf_PortContainer_0_PORT_1_PIN_13    (Port_PinType)(13U)
#endif
/* Symbolic Name: PORT_1_PIN_14 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_14
#define PortConf_PortContainer_0_PORT_1_PIN_14    (Port_PinType)(14U)
#endif
/* Symbolic Name: PORT_1_PIN_15 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_15
#define PortConf_PortContainer_0_PORT_1_PIN_15    (Port_PinType)(15U)
#endif
/* Symbolic Name: PORT_1_PIN_16 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_16
#define PortConf_PortContainer_0_PORT_1_PIN_16    (Port_PinType)(16U)
#endif
/* Symbolic Name: PORT_1_PIN_17 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_17
#define PortConf_PortContainer_0_PORT_1_PIN_17    (Port_PinType)(17U)
#endif
/* Symbolic Name: PORT_1_PIN_18 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_18
#define PortConf_PortContainer_0_PORT_1_PIN_18    (Port_PinType)(18U)
#endif
/* Symbolic Name: PORT_1_PIN_19 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_19
#define PortConf_PortContainer_0_PORT_1_PIN_19    (Port_PinType)(19U)
#endif
/* Symbolic Name: PORT_1_PIN_20 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_20
#define PortConf_PortContainer_0_PORT_1_PIN_20    (Port_PinType)(20U)
#endif
/* Symbolic Name: PORT_1_PIN_21 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_21
#define PortConf_PortContainer_0_PORT_1_PIN_21    (Port_PinType)(21U)
#endif
/* Symbolic Name: PORT_1_PIN_22 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_22
#define PortConf_PortContainer_0_PORT_1_PIN_22    (Port_PinType)(22U)
#endif
/* Symbolic Name: PORT_1_PIN_23 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_23
#define PortConf_PortContainer_0_PORT_1_PIN_23    (Port_PinType)(23U)
#endif
/* Symbolic Name: PORT_1_PIN_24 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_24
#define PortConf_PortContainer_0_PORT_1_PIN_24    (Port_PinType)(24U)
#endif
/* Symbolic Name: PORT_1_PIN_25 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_25
#define PortConf_PortContainer_0_PORT_1_PIN_25    (Port_PinType)(25U)
#endif
/* Symbolic Name: PORT_1_PIN_26 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_26
#define PortConf_PortContainer_0_PORT_1_PIN_26    (Port_PinType)(26U)
#endif
/* Symbolic Name: PORT_1_PIN_27 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_27
#define PortConf_PortContainer_0_PORT_1_PIN_27    (Port_PinType)(27U)
#endif
/* Symbolic Name: PORT_1_PIN_28 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_28
#define PortConf_PortContainer_0_PORT_1_PIN_28    (Port_PinType)(28U)
#endif
/* Symbolic Name: PORT_1_PIN_29 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_29
#define PortConf_PortContainer_0_PORT_1_PIN_29    (Port_PinType)(29U)
#endif
/* Symbolic Name: PORT_1_PIN_30 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_30
#define PortConf_PortContainer_0_PORT_1_PIN_30    (Port_PinType)(30U)
#endif
/* Symbolic Name: PORT_1_PIN_31 */
#ifndef PortConf_PortContainer_0_PORT_1_PIN_31
#define PortConf_PortContainer_0_PORT_1_PIN_31    (Port_PinType)(31U)
#endif
/* Symbolic Name: PORT_2_PIN_0 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_0
#define PortConf_PortContainer_1_PORT_2_PIN_0    (Port_PinType)(32U)
#endif
/* Symbolic Name: PORT_2_PIN_1 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_1
#define PortConf_PortContainer_1_PORT_2_PIN_1    (Port_PinType)(33U)
#endif
/* Symbolic Name: PORT_2_PIN_2 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_2
#define PortConf_PortContainer_1_PORT_2_PIN_2    (Port_PinType)(34U)
#endif
/* Symbolic Name: PORT_2_PIN_3 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_3
#define PortConf_PortContainer_1_PORT_2_PIN_3    (Port_PinType)(35U)
#endif
/* Symbolic Name: PORT_2_PIN_4 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_4
#define PortConf_PortContainer_1_PORT_2_PIN_4    (Port_PinType)(36U)
#endif
/* Symbolic Name: PORT_2_PIN_5 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_5
#define PortConf_PortContainer_1_PORT_2_PIN_5    (Port_PinType)(37U)
#endif
/* Symbolic Name: PORT_2_PIN_6 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_6
#define PortConf_PortContainer_1_PORT_2_PIN_6    (Port_PinType)(38U)
#endif
/* Symbolic Name: PORT_2_PIN_7 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_7
#define PortConf_PortContainer_1_PORT_2_PIN_7    (Port_PinType)(39U)
#endif
/* Symbolic Name: PORT_2_PIN_8 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_8
#define PortConf_PortContainer_1_PORT_2_PIN_8    (Port_PinType)(40U)
#endif
/* Symbolic Name: PORT_2_PIN_9 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_9
#define PortConf_PortContainer_1_PORT_2_PIN_9    (Port_PinType)(41U)
#endif
/* Symbolic Name: PORT_2_PIN_10 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_10
#define PortConf_PortContainer_1_PORT_2_PIN_10    (Port_PinType)(42U)
#endif
/* Symbolic Name: PORT_2_PIN_11 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_11
#define PortConf_PortContainer_1_PORT_2_PIN_11    (Port_PinType)(43U)
#endif
/* Symbolic Name: PORT_2_PIN_12 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_12
#define PortConf_PortContainer_1_PORT_2_PIN_12    (Port_PinType)(44U)
#endif
/* Symbolic Name: PORT_2_PIN_13 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_13
#define PortConf_PortContainer_1_PORT_2_PIN_13    (Port_PinType)(45U)
#endif
/* Symbolic Name: PORT_2_PIN_14 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_14
#define PortConf_PortContainer_1_PORT_2_PIN_14    (Port_PinType)(46U)
#endif
/* Symbolic Name: PORT_2_PIN_15 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_15
#define PortConf_PortContainer_1_PORT_2_PIN_15    (Port_PinType)(47U)
#endif
/* Symbolic Name: PORT_2_PIN_16 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_16
#define PortConf_PortContainer_1_PORT_2_PIN_16    (Port_PinType)(48U)
#endif
/* Symbolic Name: PORT_2_PIN_17 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_17
#define PortConf_PortContainer_1_PORT_2_PIN_17    (Port_PinType)(49U)
#endif
/* Symbolic Name: PORT_2_PIN_18 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_18
#define PortConf_PortContainer_1_PORT_2_PIN_18    (Port_PinType)(50U)
#endif
/* Symbolic Name: PORT_2_PIN_19 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_19
#define PortConf_PortContainer_1_PORT_2_PIN_19    (Port_PinType)(51U)
#endif
/* Symbolic Name: PORT_2_PIN_20 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_20
#define PortConf_PortContainer_1_PORT_2_PIN_20    (Port_PinType)(52U)
#endif
/* Symbolic Name: PORT_2_PIN_21 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_21
#define PortConf_PortContainer_1_PORT_2_PIN_21    (Port_PinType)(53U)
#endif
/* Symbolic Name: PORT_2_PIN_22 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_22
#define PortConf_PortContainer_1_PORT_2_PIN_22    (Port_PinType)(54U)
#endif
/* Symbolic Name: PORT_2_PIN_23 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_23
#define PortConf_PortContainer_1_PORT_2_PIN_23    (Port_PinType)(55U)
#endif
/* Symbolic Name: PORT_2_PIN_24 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_24
#define PortConf_PortContainer_1_PORT_2_PIN_24    (Port_PinType)(56U)
#endif
/* Symbolic Name: PORT_2_PIN_25 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_25
#define PortConf_PortContainer_1_PORT_2_PIN_25    (Port_PinType)(57U)
#endif
/* Symbolic Name: PORT_2_PIN_26 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_26
#define PortConf_PortContainer_1_PORT_2_PIN_26    (Port_PinType)(58U)
#endif
/* Symbolic Name: PORT_2_PIN_27 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_27
#define PortConf_PortContainer_1_PORT_2_PIN_27    (Port_PinType)(59U)
#endif
/* Symbolic Name: PORT_2_PIN_28 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_28
#define PortConf_PortContainer_1_PORT_2_PIN_28    (Port_PinType)(60U)
#endif
/* Symbolic Name: PORT_2_PIN_29 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_29
#define PortConf_PortContainer_1_PORT_2_PIN_29    (Port_PinType)(61U)
#endif
/* Symbolic Name: PORT_2_PIN_30 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_30
#define PortConf_PortContainer_1_PORT_2_PIN_30    (Port_PinType)(62U)
#endif
/* Symbolic Name: PORT_2_PIN_31 */
#ifndef PortConf_PortContainer_1_PORT_2_PIN_31
#define PortConf_PortContainer_1_PORT_2_PIN_31    (Port_PinType)(63U)
#endif
/* Symbolic Name: PORT_3_PIN_0 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_0
#define PortConf_PortContainer_2_PORT_3_PIN_0    (Port_PinType)(64U)
#endif
/* Symbolic Name: PORT_3_PIN_1 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_1
#define PortConf_PortContainer_2_PORT_3_PIN_1    (Port_PinType)(65U)
#endif
/* Symbolic Name: PORT_3_PIN_2 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_2
#define PortConf_PortContainer_2_PORT_3_PIN_2    (Port_PinType)(66U)
#endif
/* Symbolic Name: PORT_3_PIN_3 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_3
#define PortConf_PortContainer_2_PORT_3_PIN_3    (Port_PinType)(67U)
#endif
/* Symbolic Name: PORT_3_PIN_4 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_4
#define PortConf_PortContainer_2_PORT_3_PIN_4    (Port_PinType)(68U)
#endif
/* Symbolic Name: PORT_3_PIN_5 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_5
#define PortConf_PortContainer_2_PORT_3_PIN_5    (Port_PinType)(69U)
#endif
/* Symbolic Name: PORT_3_PIN_6 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_6
#define PortConf_PortContainer_2_PORT_3_PIN_6    (Port_PinType)(70U)
#endif
/* Symbolic Name: PORT_3_PIN_7 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_7
#define PortConf_PortContainer_2_PORT_3_PIN_7    (Port_PinType)(71U)
#endif
/* Symbolic Name: PORT_3_PIN_8 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_8
#define PortConf_PortContainer_2_PORT_3_PIN_8    (Port_PinType)(72U)
#endif
/* Symbolic Name: PORT_3_PIN_9 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_9
#define PortConf_PortContainer_2_PORT_3_PIN_9    (Port_PinType)(73U)
#endif
/* Symbolic Name: PORT_3_PIN_10 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_10
#define PortConf_PortContainer_2_PORT_3_PIN_10    (Port_PinType)(74U)
#endif
/* Symbolic Name: PORT_3_PIN_11 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_11
#define PortConf_PortContainer_2_PORT_3_PIN_11    (Port_PinType)(75U)
#endif
/* Symbolic Name: PORT_3_PIN_12 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_12
#define PortConf_PortContainer_2_PORT_3_PIN_12    (Port_PinType)(76U)
#endif
/* Symbolic Name: PORT_3_PIN_13 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_13
#define PortConf_PortContainer_2_PORT_3_PIN_13    (Port_PinType)(77U)
#endif
/* Symbolic Name: PORT_3_PIN_14 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_14
#define PortConf_PortContainer_2_PORT_3_PIN_14    (Port_PinType)(78U)
#endif
/* Symbolic Name: PORT_3_PIN_15 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_15
#define PortConf_PortContainer_2_PORT_3_PIN_15    (Port_PinType)(79U)
#endif
/* Symbolic Name: PORT_3_PIN_16 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_16
#define PortConf_PortContainer_2_PORT_3_PIN_16    (Port_PinType)(80U)
#endif
/* Symbolic Name: PORT_3_PIN_17 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_17
#define PortConf_PortContainer_2_PORT_3_PIN_17    (Port_PinType)(81U)
#endif
/* Symbolic Name: PORT_3_PIN_18 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_18
#define PortConf_PortContainer_2_PORT_3_PIN_18    (Port_PinType)(82U)
#endif
/* Symbolic Name: PORT_3_PIN_19 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_19
#define PortConf_PortContainer_2_PORT_3_PIN_19    (Port_PinType)(83U)
#endif
/* Symbolic Name: PORT_3_PIN_20 */
#ifndef PortConf_PortContainer_2_PORT_3_PIN_20
#define PortConf_PortContainer_2_PORT_3_PIN_20    (Port_PinType)(84U)
#endif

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


/** @violates @ref PORT_CFG_H_REF_4 Objects shall be defined at block scope */
extern const Port_ConfigType PortConfigSet;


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
