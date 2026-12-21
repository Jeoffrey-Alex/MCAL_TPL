/**
*   @file    Dio_Cfg.h
*   @implements Dio_Cfg.h_Artifact
*
*   @version 1.0.0
*
*   @brief   AUTOSAR Dio configuration header.
*   @details This file is the Autosar DIO driver configuration header. This
*            file is automatically generated, do not modify manually.
*
*   @addtogroup DIO_CFG
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : GPIO
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifndef DIO_CFG_H
#define DIO_CFG_H

#ifdef __cplusplus
extern "C" {
#endif

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Std_Types.h"

/*=================================================================================================
*                              SOURCE FILE VERSION INFORMATION
=================================================================================================*/

#define DIO_VENDOR_ID_CFG                   212
/** @violates @ref Dio_Cfg_H_REF_1 The used compilers use more than 31 chars for identifiers. */
#define DIO_AR_RELEASE_MAJOR_VERSION_CFG    4
/** @violates @ref Dio_Cfg_H_REF_1 The used compilers use more than 31 chars for identifiers. */
#define DIO_AR_RELEASE_MINOR_VERSION_CFG    4
/** @violates @ref Dio_Cfg_H_REF_1 The used compilers use more than 31 chars for identifiers. */
#define DIO_AR_RELEASE_REVISION_VERSION_CFG 0
#define DIO_SW_MAJOR_VERSION_CFG            1
#define DIO_SW_MINOR_VERSION_CFG            0
#define DIO_SW_PATCH_VERSION_CFG            2

/*=================================================================================================
*                                     FILE VERSION CHECKS
=================================================================================================*/


/*=================================================================================================
*                                          CONSTANTS
=================================================================================================*/

/**
* @brief          Enable or Disable Development Error Detection.
*
* @implements     DIO_DEV_ERROR_DETECT_define
* @api
*/
#define DIO_DEV_ERROR_DETECT    (STD_ON)

/**
* @brief          Function @p Dio_GetVersionInfo() enable switch.
*
* @implements DIO_VERSION_INFO_API_define
* @api
*/
#define DIO_VERSION_INFO_API    (STD_OFF)

/**
* @brief          Function @p Dio_FlipChannel() enable switch.
*
* @api
*/
#define DIO_FLIP_CHANNEL_API    (STD_ON)

/**
* @brief          Function @p Dio_MaskedWritePort() enable switch.
*
* @api
*/
#define DIO_MASKEDWRITEPORT_API (STD_ON)

/* Definition to specify the ports available on the microcontroller
Bit value = 0 implies the port is not available
Bit value = 1 implies the port is available
Bit 0 is for GPIO Port1, Bit 1 is for GPIO Port2, Bit 2 is for GPIO Port3, ... Bit 31 is for GPIO Port32
*/
#define DIO_PORTS_AVAILABLE_00_31               (0x00000007U)


/* Values to mask the undefined port pins within a port
Bit value = 0 implies the pin is not available
Bit value = 1 implies the pin is available
*/
#define DIO_MASK_ALL_PINS_GPIO1                 (0xFFFFFFFFU)
#define DIO_MASK_ALL_PINS_GPIO2                 (0xFFFFFFFFU)
#define DIO_MASK_ALL_PINS_GPIO3                 (0x001FFFFFU)

/* Max DIO channel ID value. DID channel ID is 16bits data
The higher 8bits represent port number, the lower 8bits respesent pins number
The value type is compatible with Dio_ChannelType */
#define DIO_MAX_VALID_PORT_PIN_ID               (0x021FU)


/* Macro to define the No of channel groups configured */
#define DIO_CHANNELGROUPCOUNT                   (0U)
/**
* @brief          Dio driver Pre-Compile configuration switch.
*
* @api
*/
#define DIO_PRECOMPILE_SUPPORT

/*******************************************************************************
**                           Global Symbols                                   **
*******************************************************************************/
/*
Symbolic names for DIO Channels, Port & Channel groups
*/

/*
Symbolic names for Channels
*/
#define DIO_CHANNEL_0_0                    ((uint16)0x0000)
#define DIO_CHANNEL_0_1                    ((uint16)0x0001)
#define DIO_CHANNEL_0_2                    ((uint16)0x0002)
#define DIO_CHANNEL_0_3                    ((uint16)0x0003)
#define DIO_CHANNEL_0_4                    ((uint16)0x0004)
#define DIO_CHANNEL_0_5                    ((uint16)0x0005)
#define DIO_CHANNEL_0_6                    ((uint16)0x0006)
#define DIO_CHANNEL_0_7                    ((uint16)0x0007)
#define DIO_CHANNEL_0_8                    ((uint16)0x0008)
#define DIO_CHANNEL_0_9                    ((uint16)0x0009)
#define DIO_CHANNEL_0_10                    ((uint16)0x000a)
#define DIO_CHANNEL_0_11                    ((uint16)0x000b)
#define DIO_CHANNEL_0_12                    ((uint16)0x000c)
#define DIO_CHANNEL_0_13                    ((uint16)0x000d)
#define DIO_CHANNEL_0_14                    ((uint16)0x000e)
#define DIO_CHANNEL_0_15                    ((uint16)0x000f)
#define DIO_CHANNEL_0_16                    ((uint16)0x0010)
#define DIO_CHANNEL_0_17                    ((uint16)0x0011)
#define DIO_CHANNEL_0_18                    ((uint16)0x0012)
#define DIO_CHANNEL_0_19                    ((uint16)0x0013)
#define DIO_CHANNEL_0_20                    ((uint16)0x0014)
#define DIO_CHANNEL_0_21                    ((uint16)0x0015)
#define DIO_CHANNEL_0_22                    ((uint16)0x0016)
#define DIO_CHANNEL_0_23                    ((uint16)0x0017)
#define DIO_CHANNEL_0_24                    ((uint16)0x0018)
#define DIO_CHANNEL_0_25                    ((uint16)0x0019)
#define DIO_CHANNEL_0_26                    ((uint16)0x001a)
#define DIO_CHANNEL_0_27                    ((uint16)0x001b)
#define DIO_CHANNEL_0_28                    ((uint16)0x001c)
#define DIO_CHANNEL_0_29                    ((uint16)0x001d)
#define DIO_CHANNEL_0_30                    ((uint16)0x001e)
#define DIO_CHANNEL_0_31                    ((uint16)0x001f)
#define DIO_CHANNEL_1_0                    ((uint16)0x0100)
#define DIO_CHANNEL_1_1                    ((uint16)0x0101)
#define DIO_CHANNEL_1_2                    ((uint16)0x0102)
#define DIO_CHANNEL_1_3                    ((uint16)0x0103)
#define DIO_CHANNEL_1_4                    ((uint16)0x0104)
#define DIO_CHANNEL_1_5                    ((uint16)0x0105)
#define DIO_CHANNEL_1_6                    ((uint16)0x0106)
#define DIO_CHANNEL_1_7                    ((uint16)0x0107)
#define DIO_CHANNEL_1_8                    ((uint16)0x0108)
#define DIO_CHANNEL_1_9                    ((uint16)0x0109)
#define DIO_CHANNEL_1_10                    ((uint16)0x010a)
#define DIO_CHANNEL_1_11                    ((uint16)0x010b)
#define DIO_CHANNEL_1_12                    ((uint16)0x010c)
#define DIO_CHANNEL_1_13                    ((uint16)0x010d)
#define DIO_CHANNEL_1_14                    ((uint16)0x010e)
#define DIO_CHANNEL_1_15                    ((uint16)0x010f)
#define DIO_CHANNEL_1_16                    ((uint16)0x0110)
#define DIO_CHANNEL_1_17                    ((uint16)0x0111)
#define DIO_CHANNEL_1_18                    ((uint16)0x0112)
#define DIO_CHANNEL_1_19                    ((uint16)0x0113)
#define DIO_CHANNEL_1_20                    ((uint16)0x0114)
#define DIO_CHANNEL_1_21                    ((uint16)0x0115)
#define DIO_CHANNEL_1_22                    ((uint16)0x0116)
#define DIO_CHANNEL_1_23                    ((uint16)0x0117)
#define DIO_CHANNEL_1_24                    ((uint16)0x0118)
#define DIO_CHANNEL_1_25                    ((uint16)0x0119)
#define DIO_CHANNEL_1_26                    ((uint16)0x011a)
#define DIO_CHANNEL_1_27                    ((uint16)0x011b)
#define DIO_CHANNEL_1_28                    ((uint16)0x011c)
#define DIO_CHANNEL_1_29                    ((uint16)0x011d)
#define DIO_CHANNEL_1_30                    ((uint16)0x011e)
#define DIO_CHANNEL_1_31                    ((uint16)0x011f)
#define DIO_CHANNEL_2_0                    ((uint16)0x0200)
#define DIO_CHANNEL_2_1                    ((uint16)0x0201)
#define DIO_CHANNEL_2_2                    ((uint16)0x0202)
#define DIO_CHANNEL_2_3                    ((uint16)0x0203)
#define DIO_CHANNEL_2_4                    ((uint16)0x0204)
#define DIO_CHANNEL_2_5                    ((uint16)0x0205)
#define DIO_CHANNEL_2_6                    ((uint16)0x0206)
#define DIO_CHANNEL_2_7                    ((uint16)0x0207)
#define DIO_CHANNEL_2_8                    ((uint16)0x0208)
#define DIO_CHANNEL_2_9                    ((uint16)0x0209)
#define DIO_CHANNEL_2_10                    ((uint16)0x020a)
#define DIO_CHANNEL_2_11                    ((uint16)0x020b)
#define DIO_CHANNEL_2_12                    ((uint16)0x020c)
#define DIO_CHANNEL_2_13                    ((uint16)0x020d)
#define DIO_CHANNEL_2_14                    ((uint16)0x020e)
#define DIO_CHANNEL_2_15                    ((uint16)0x020f)
#define DIO_CHANNEL_2_16                    ((uint16)0x0210)
#define DIO_CHANNEL_2_17                    ((uint16)0x0211)
#define DIO_CHANNEL_2_18                    ((uint16)0x0212)
#define DIO_CHANNEL_2_19                    ((uint16)0x0213)
#define DIO_CHANNEL_2_20                    ((uint16)0x0214)


/*
Symbolic names for DIO ports
*/
#define DIO_PORT_0                          ((uint8)0)
#define DIO_PORT_1                          ((uint8)1)
#define DIO_PORT_2                          ((uint8)2)


/*
User Defined Symbolic Names for the DIO Ports, Channels & Channel Groups
*/
/*
DIO PORT : (DioPort_2)
*/
#ifndef DioConf_DioPort_DioPort_2
#define DioConf_DioPort_DioPort_2 (DIO_PORT_2)
#endif
/* DIO Channel : (DioChannel_GPIO3_A17) */
#ifndef DioConf_DioChannel_DioChannel_GPIO3_A17
#define DioConf_DioChannel_DioChannel_GPIO3_A17 (DIO_CHANNEL_2_17)
#endif

/*=================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
=================================================================================================*/
/* Type definition for numeric id of Dio Channels 0xXXYY: XX-Port Id num, YY-Port Pin num */
typedef uint16 Dio_ChannelType;

/* Type definition for possible levels that a Dio Channel can have STD_LOW / STD_HIGH */
typedef uint8 Dio_LevelType;

/* Type definition for numeric id of Dio Port Port Id num, from 0 to 255 */
typedef uint8 Dio_PortType;

/* Type definition for level of a Dio Port
  If the Mcu owns ports of different port widths (e.g. 4, 8,16...Bit) Dio_PortLevelType inherits the size of the largest port */
typedef uint32 Dio_PortLevelType;


/*Type definition of a Dio Channel Group*/
typedef struct
{
    /*Defines the Position of Channel Group*/
    Dio_PortLevelType mask;

    /*Defines the position of group from LSB*/
    uint8             offset;

    /*Port Number on which Channel Group is defined*/
    Dio_PortType      port;
} Dio_ChannelGroupType;

/*Type definition of Dio port and Channel configuration*/
typedef struct
{
    /*Configuration status of Port*/
    uint8      Dio_PortIdConfig;

    /*Defines the configured channels of port*/
    uint32     Dio_ChannelConfig;
} Dio_PortChannelIdType;

/*Type definition for all configurable parameters of the DIO driver*/
typedef struct
{
    /*Port and Channel configuration of Dio Driver*/
    const Dio_PortChannelIdType* Dio_PortChannelIdConfigPtr;

    /*Channel Group configuration*/
    const Dio_ChannelGroupType*  Dio_ChannelGroupConfigPtr;

    /*Number of Channel Groups configured*/
    uint32                       Dio_ChannelGroupConfigSize;
} Dio_ConfigType;

/*=================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
=================================================================================================*/
#define DIO_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Dio_MemMap.h"

extern const Dio_ConfigType Dio_Config;

#define DIO_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Dio_MemMap.h"

#ifdef __cplusplus
}
#endif
#endif  /* DIO_CFG_H */
