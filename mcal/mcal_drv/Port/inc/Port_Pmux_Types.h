/**
*   @file    Port_Pmux_Types.h
*   @version 1.0.1
*
*   @brief   AUTOSAR Pmux - Pmux low level IP driver exported structures.
*   @details Interface between the high level driver (Autosar dependent) and the low level driver(platform dependent).
*
*   @addtogroup Pmux
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Pmux
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifndef PORT_PMUX_TYPES_H
#define PORT_PMUX_TYPES_H


#ifdef __cplusplus
extern "C"
{
#endif

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/

#include "Platform_Types.h"

/*=================================================================================================
*                              SOURCE FILE VERSION INFORMATION
=================================================================================================*/

/**
* @brief Parameters that shall be published within the Port driver header file and also in the
*        module's description file
* @details The integration of incompatible files shall be avoided.
*/
#define PORT_PMUX_TYPE_VENDOR_ID_H                       212
/** @violates @ref PORT_CFG_H_REF_1 MISRA 2004 Rule 1.4, The used compilers use more than 31 chars for identifiers */
#define PORT_PMUX_TYPE_AR_RELEASE_MAJOR_VERSION_H        4
/** @violates @ref PORT_CFG_H_REF_1 MISRA 2004 Rule 1.4, The used compilers use more than 31 chars for identifiers */
#define PORT_PMUX_TYPE_AR_RELEASE_MINOR_VERSION_H        4
/** @violates @ref PORT_CFG_H_REF_1 MISRA 2004 Rule 1.4, The used compilers use more than 31 chars for identifiers */
#define PORT_PMUX_TYPE_AR_RELEASE_REVISION_VERSION_H     0
#define PORT_PMUX_TYPE_SW_MAJOR_VERSION_H                1
#define PORT_PMUX_TYPE_SW_MINOR_VERSION_H                0
#define PORT_PMUX_TYPE_SW_PATCH_VERSION_H                1

/*=================================================================================================
*                                          CONSTANTS
=================================================================================================*/


/*=================================================================================================
*                                      DEFINES AND MACROS
=================================================================================================*/


/*=================================================================================================
*                                             ENUMS
=================================================================================================*/


/*=================================================================================================
*                               STRUCTURES AND OTHER TYPEDEFS
=================================================================================================*/

/**
* @brief Data type for the symbolic name of a port pin.
* @details Shall cover all available port pins. The type should be chosen for the specific MCU
*         platform (best performance).
* @implements Port_PinType_typedef
*/
typedef uint8 Port_PinType;

/**
* @brief Possible directions of a port pin.
* @implements Port_PinDirectionType_enumeration
*/
typedef enum
{
    PORT_PIN_IN = 0,        /**< @brief Sets port pin as input. */
    PORT_PIN_OUT,           /**< @brief Sets port pin as output. */
} Port_PinDirectionType;

/**
* @brief Different port pin modes.
* @details A port pin shall be configurable with a number of port pin modes (type Port_PinModeType).
*        The type Port_PinModeType shall be used with the function call Port_SetPinMode
*    PORT_ALT0_FUNC_MODE = 0,         port pin mode ALT0.
*    PORT_ALT1_FUNC_MODE = 1,         port pin mode ALT1.
*    PORT_ALT2_FUNC_MODE = 2,         port pin mode ALT2.
*    PORT_ALT3_FUNC_MODE = 3,         port pin mode ALT3.
*    PORT_ALT4_FUNC_MODE = 4,         port pin mode ALT4.
*    PORT_ALT5_FUNC_MODE = 5,         port pin mode ALT5.
*    PORT_GPIO_MODE = 6,              port pin mode ALT6:GPIO.
*    PORT_ALT7_FUNC_MODE = 7          port pin mode ALT7.
* @implements Port_PinModeType_typedef
*/
typedef uint8 Port_PinModeType;

/**
* @brief Different port pin pull state.
* @details indicate to the driver what type of internal Pull resistor up/down.
* @implements Port_PinPullType_typedef
*/
typedef enum
{
    PORT_PIN_IN_NO_PULL = 0,         /**< @brief Sets port pin no pull. */
    PORT_PIN_IN_PULL_DOWN = 1,       /**< @brief Sets port pin pull down. */
    PORT_PIN_IN_PULL_UP = 2         /**< @brief Sets port pin pull up. */
} Port_PinPullType;

/**
* @brief Different port pin pull state.
* @details indicate to the driver what type of internal Pull resistor up/down.
* @implements Port_PinPullType_typedef
*/
typedef enum
{
    PORT_PIN_LEVEL_LOW = 0,         /**< @brief Sets port pin low level. */
    PORT_PIN_LEVEL_HIGH = 1       /**< @brief Sets port pin high level. */
} Port_PinLevelType;


/**
* @brief Different port pin interrupt type .
* @details indicate to the driver what interrupt type .
* @implements Port_PinInterruptType_typedef
*/
typedef enum
{
    PORT_PIN_LEVEL_INTERRUPT = 0,         /**< @brief Sets port pin Level interrupt. */
    PORT_PIN_EDGE_INTERRUPT = 1       /**< @brief Sets port pin Edge interrupt. */
} Port_PinInterruptType;

/**
* @brief Different port pin interrupt polarity .
* @details indicate to the driver what interrupt polarity .
* @implements Port_PinIntPolarityType_typedef
*/
typedef enum
{
    PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL = 0,         /**< @brief Sets port pin interrupt polarity fail edge or low level. */
    PORT_PIN_RISING_EDGE_OR_HIGH_LEVEL = 1       /**< @brief Sets port pin interrupt polarity rising edge or high level. */
} Port_PinIntPolarityType;

/**
* @brief Different port pin edge interrupt type .
* @details indicate to the driver what edge interrupt .
* @implements Port_PinIntEdgeType_typedef
*/
typedef enum
{
    PORT_PIN_SINGLE_EDGE = 0,         /**< @brief Sets port pin single edge interrupt . */
    PORT_PIN_BOTH_EDGE = 1            /**< @brief Sets port pin both edge interrupt. */
} Port_PinIntEdgeType;


/*=================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
=================================================================================================*/


/*=================================================================================================
*                                    FUNCTION PROTOTYPES
=================================================================================================*/


#ifdef __cplusplus
}
#endif

#endif
/** @} */

