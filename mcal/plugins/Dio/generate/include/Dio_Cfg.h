[!AUTOSPACING!]
[!INDENT "0"!]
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
[!//
[!/* Select MODULE-CONFIGURATION as context-node */!][!//
[!SELECT "as:modconf('Dio')"!][!//
[!//
[!/* Include Code Generator Macros */!][!//
[!NOCODE!][!//
  [!INCLUDE "..\Dio.m"!][!//
[!ENDNOCODE!][!//
[!//
[!/* Verify the validity of DIO configuration */!][!//
[!CALL "Dio_VerifyDioConfig"!][!//
[!//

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
#define DIO_DEV_ERROR_DETECT    ([!IF "DioGeneral/DioDevErrorDetect"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief          Function @p Dio_GetVersionInfo() enable switch.
*
* @implements DIO_VERSION_INFO_API_define
* @api
*/
#define DIO_VERSION_INFO_API    ([!IF "DioGeneral/DioVersionInfoApi"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief          Function @p Dio_FlipChannel() enable switch.
*
* @api
*/
#define DIO_FLIP_CHANNEL_API    ([!IF "DioGeneral/DioFlipChannelApi"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief          Function @p Dio_MaskedWritePort() enable switch.
*
* @api
*/
#define DIO_MASKEDWRITEPORT_API ([!IF "DioGeneral/DioMaskedWritePortApi"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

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
[!CALL "Dio_GetNumOfDioChannelGroupsConfigured"!][!//
[!INDENT "0"!]
#define DIO_CHANNELGROUPCOUNT                   ([!"$NumOfGroups"!]U)
[!ENDINDENT!]
[!IF "IMPLEMENTATION_CONFIG_VARIANT='VariantPreCompile'"!][!//
/**
* @brief          Dio driver Pre-Compile configuration switch.
*
* @api
*/
#define DIO_PRECOMPILE_SUPPORT

[!ELSEIF "IMPLEMENTATION_CONFIG_VARIANT='VariantLinkTime'"!][!//
/**
* @brief          Dio driver Link-time configuration switch.
*
* @api
*/
#define DIO_LINKTIME_SUPPORT
[!ENDIF!][!//
/*******************************************************************************
**                           Global Symbols                                   **
*******************************************************************************/
/*
 Symbolic names for DIO Channels, Port & Channel groups
*/

/*
                       Symbolic names for Channels
*/
[!FOR "PortNumber" = "num:i(0)" TO "ecu:get('Dio.MaxAvailablePort')"!][!//
[!//
[!IF "contains(ecu:get('Dio.AvailablePorts'),concat('_',$PortNumber,'_'))"!][!//
  [!CALL "Dio_GetDioChannelSymbolicNames","PortNum" = "$PortNumber"!][!//
[!ENDIF!][!//
[!//
[!ENDFOR!]


/*
                      Symbolic names for DIO ports
*/
[!CALL "Dio_GetDioPortSymbolicNames"!][!//


/*
     User Defined Symbolic Names for the DIO Ports, Channels & Channel Groups
*/
[!CALL "Dio_GetUserDefinedSymbolicNames"!][!//

[!CODE!]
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
[!INDENT "2"!][!//
   If the Mcu owns ports of different port widths (e.g. 4, 8,16...Bit) Dio_PortLevelType inherits the size of the largest port */
[!ENDINDENT!][!//
typedef uint32 Dio_PortLevelType;


/*Type definition of a Dio Channel Group*/
typedef struct
{
[!WS "4"!]/*Defines the Position of Channel Group*/
[!WS "4"!]Dio_PortLevelType mask;

[!WS "4"!]/*Defines the position of group from LSB*/
[!WS "4"!]uint8             offset;

[!WS "4"!]/*Port Number on which Channel Group is defined*/
[!WS "4"!]Dio_PortType      port;
} Dio_ChannelGroupType;

/*Type definition of Dio port and Channel configuration*/
typedef struct
{
[!WS "4"!]/*Configuration status of Port*/
[!WS "4"!]uint8      Dio_PortIdConfig;

[!WS "4"!]/*Defines the configured channels of port*/
[!WS "4"!]uint32     Dio_ChannelConfig;
} Dio_PortChannelIdType;

/*Type definition for all configurable parameters of the DIO driver*/
typedef struct
{
[!WS "4"!]/*Port and Channel configuration of Dio Driver*/
[!WS "4"!]const Dio_PortChannelIdType* Dio_PortChannelIdConfigPtr;

[!WS "4"!]/*Channel Group configuration*/
[!WS "4"!]const Dio_ChannelGroupType*  Dio_ChannelGroupConfigPtr;

[!WS "4"!]/*Number of Channel Groups configured*/
[!WS "4"!]uint32                       Dio_ChannelGroupConfigSize;
} Dio_ConfigType;

/*=================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
=================================================================================================*/
#define DIO_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Dio_MemMap.h"

extern const Dio_ConfigType Dio_Config;

#define DIO_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Dio_MemMap.h"
[!ENDCODE!]

#ifdef __cplusplus
}
#endif
[!ENDSELECT!]
#endif  /* DIO_CFG_H */
[!ENDINDENT!]