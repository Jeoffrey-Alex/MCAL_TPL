/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Eep
*   Dependencies         : I2C or Spi
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/

#ifndef EEP_CFG_H
#define EEP_CFG_H

#include "Std_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EEP_CFG_VENDOR_ID                    212
#define EEP_CFG_AR_RELEASE_MAJOR_VERSION     4
#define EEP_CFG_AR_RELEASE_MINOR_VERSION     4
#define EEP_CFG_AR_RELEASE_REVISION_VERSION  0
#define EEP_CFG_SW_MAJOR_VERSION             1
#define EEP_CFG_SW_MINOR_VERSION             0
#define EEP_CFG_SW_PATCH_VERSION             0

/*==================================================================================================
*                                      DRIVER SELECTION
==================================================================================================*/
[!VAR "EepBusType" = "'EEP_BUS_TYPE_SPI'"!][!//
[!IF "node:exists(as:modconf('Eep')[1]/EepInitConfiguration/EepExternalDriver/*[1]/EepBusType)"!][!//
[!VAR "EepBusType" = "node:value(as:modconf('Eep')[1]/EepInitConfiguration/EepExternalDriver/*[1]/EepBusType)"!][!//
[!ENDIF!][!//
#define EEP_BUS_TYPE_I2C                     0U
#define EEP_BUS_TYPE_SPI                     1U

#define EEP_BUS_TYPE                         [!"$EepBusType"!]
[!VAR "EepStatusPollLimit" = "1000"!][!//
[!IF "node:exists(as:modconf('Eep')[1]/EepInitConfiguration/EepExternalDriver/*[1]/EepStatusPollLimit)"!][!//
[!VAR "EepStatusPollLimit" = "node:value(as:modconf('Eep')[1]/EepInitConfiguration/EepExternalDriver/*[1]/EepStatusPollLimit)"!][!//
[!ENDIF!][!//

[!IF "$EepBusType = 'EEP_BUS_TYPE_I2C'"!][!//
#include "I2C_Cfg.h"

[!VAR "EepI2cChannelIndex" = "'AXERA_I2C_2'"!][!//
[!VAR "EepI2cDeviceAddress" = "160"!][!//

[!IF "node:exists(as:modconf('Eep')[1]/EepInitConfiguration/EepExternalDriver/*[1]/EepI2cChannelIndex)"!][!//
[!VAR "EepI2cChannelIndex" = "node:value(as:modconf('Eep')[1]/EepInitConfiguration/EepExternalDriver/*[1]/EepI2cChannelIndex)"!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf('Eep')[1]/EepInitConfiguration/EepExternalDriver/*[1]/EepI2cDeviceAddress)"!][!//
[!VAR "EepI2cDeviceAddress" = "node:value(as:modconf('Eep')[1]/EepInitConfiguration/EepExternalDriver/*[1]/EepI2cDeviceAddress)"!][!//
[!ENDIF!][!//
#define EEP_I2C_CHANNEL_INDEX                [!"$EepI2cChannelIndex"!]
#define EEP_I2C_DEVICE_ADDR                  [!"num:inttohex($EepI2cDeviceAddress)"!]U
#define EEP_ONCE_I2C_RW_DATA_BYTE_NUM        8U
#define EEP_I2C_STATUS_POLL_LIMIT            [!"$EepStatusPollLimit"!]UL
[!ELSEIF "$EepBusType = 'EEP_BUS_TYPE_SPI'"!][!//
#include "Spi_Cfg.h"

/* The selected Spi job must control the EEPROM chip-select for one complete transaction. */
[!IF "node:exists(as:modconf('Eep')[1]/EepInitConfiguration/EepExternalDriver/*[1]/EepSpiReference/*[1])"!][!//
[!IF "node:refvalid(as:modconf('Eep')[1]/EepInitConfiguration/EepExternalDriver/*[1]/EepSpiReference/*[1])"!][!//
[!VAR "EepSpiDevicePath" = "node:path(node:ref(as:modconf('Eep')[1]/EepInitConfiguration/EepExternalDriver/*[1]/EepSpiReference/*[1]))"!][!//
[!VAR "EepSpiJobPath" = "''"!][!//
[!VAR "EepSpiJobCount" = "0"!][!//
[!LOOP "as:modconf('Spi')[1]/SpiDriver/SpiJob/*"!][!//
[!IF "node:refvalid(SpiDeviceAssignment)"!][!//
[!IF "node:path(node:ref(SpiDeviceAssignment)) = $EepSpiDevicePath"!][!//
[!VAR "EepSpiJobPath" = "node:path(.)"!][!//
[!VAR "EepSpiJobCount" = "$EepSpiJobCount + 1"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$EepSpiJobCount = 1"!][!//
[!LOOP "as:modconf('Spi')[1]/SpiDriver/SpiJob/*"!][!//
[!IF "node:path(.) = $EepSpiJobPath"!][!//
[!IF "count(SpiChannelList/*) = 1"!][!//
[!IF "node:refvalid(SpiChannelList/*[1]/SpiChannelAssignment)"!][!//
[!SELECT "node:ref(SpiChannelList/*[1]/SpiChannelAssignment)"!][!//
#define EEP_SPI_CHANNEL                      SpiConf_SpiChannel_[!"name(.)"!]
[!ENDSELECT!][!//
[!ELSE!][!//
[!ERROR "The SPI channel reference used by the EEPROM SPI job is invalid."!][!//
[!ENDIF!][!//
[!ELSE!][!//
[!ERROR "The EEPROM SPI job must contain exactly one SPI channel."!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "EepSpiSequenceCount" = "0"!][!//
[!LOOP "as:modconf('Spi')[1]/SpiDriver/SpiSequence/*"!][!//
[!LOOP "SpiJobAssignment/*"!][!//
[!IF "node:refvalid(.)"!][!//
[!IF "node:path(node:ref(.)) = $EepSpiJobPath"!][!//
[!VAR "EepSpiSequenceCount" = "$EepSpiSequenceCount + 1"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!IF "$EepSpiSequenceCount = 1"!][!//
[!LOOP "as:modconf('Spi')[1]/SpiDriver/SpiSequence/*"!][!//
[!VAR "EepSpiSequenceName" = "name(.)"!][!//
[!LOOP "SpiJobAssignment/*"!][!//
[!IF "node:refvalid(.)"!][!//
[!IF "node:path(node:ref(.)) = $EepSpiJobPath"!][!//
#define EEP_SPI_SEQUENCE                     SpiConf_SpiSequence_[!"$EepSpiSequenceName"!]
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ELSE!][!//
[!ERROR "The SPI job associated with EepSpiReference must belong to exactly one SPI sequence."!][!//
[!ENDIF!][!//
[!ELSE!][!//
[!ERROR "EepSpiReference must be associated with exactly one SPI job."!][!//
[!ENDIF!][!//
[!ELSE!][!//
[!ERROR "EepSpiReference does not refer to a valid SPI external device."!][!//
[!ENDIF!][!//
[!ELSE!][!//
[!ERROR "EepSpiReference must be configured when EepBusType is EEP_BUS_TYPE_SPI."!][!//
[!ENDIF!][!//
#define EEP_SPI_STATUS_POLL_LIMIT            [!"$EepStatusPollLimit"!]UL
[!ELSE!][!//
[!ERROR "Unsupported EepBusType value"!][!//
[!ENDIF!][!//

#define EEP_MAX_READ_FAST_MODE               [!"as:modconf('Eep')[1]/EepInitConfiguration/EepFastReadBlockSize"!]UL
#define EEP_MAX_READ_NORMAL_MODE             [!"as:modconf('Eep')[1]/EepInitConfiguration/EepNormalReadBlockSize"!]UL
#define EEP_MAX_WRITE_FAST_MODE              [!"as:modconf('Eep')[1]/EepInitConfiguration/EepFastWriteBlockSize"!]UL
#define EEP_MAX_WRITE_NORMAL_MODE            [!"as:modconf('Eep')[1]/EepInitConfiguration/EepNormalWriteBlockSize"!]UL

/*==================================================================================================
*                                      AUTOSAR API SWITCHES
==================================================================================================*/
#define EEP_DEV_ERROR_DETECT                 [!IF "node:fallback(as:modconf('Eep')[1]/EepGeneral/EepDevErrorDetect, 'false') = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define EEP_INSTANCE_ID                      [!"num:i(node:fallback(as:modconf('Eep')[1]/EepGeneral/EepDriverIndex, 0))"!]U
#define EEP_SET_MODE_API                     STD_OFF
#define EEP_VERSION_INFO_API                 [!IF "as:modconf('Eep')[1]/EepGeneral/EepVersionInfoApi = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define EEP_COMPARE_API                      STD_OFF
#define EEP_ASYNC_OPERATIONS_ENABLED         STD_OFF
#define EEP_GET_JOB_RESULT_API               STD_OFF

/*==================================================================================================
*                                      DEVICE GEOMETRY
==================================================================================================*/
[!VAR "EepTotalSize" = "65536"!][!//
[!VAR "EepEraseUnitSize" = "128"!][!//
[!VAR "EepEraseValue" = "255"!][!//
[!IF "node:exists(as:modconf('Eep')[1]/EepPublishedInformation/EepTotalSize)"!][!//
[!VAR "EepTotalSize" = "node:value(as:modconf('Eep')[1]/EepPublishedInformation/EepTotalSize)"!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf('Eep')[1]/EepPublishedInformation/EepEraseUnitSize)"!][!//
[!VAR "EepEraseUnitSize" = "node:value(as:modconf('Eep')[1]/EepPublishedInformation/EepEraseUnitSize)"!][!//
[!ENDIF!][!//
[!IF "node:exists(as:modconf('Eep')[1]/EepPublishedInformation/EepEraseValue)"!][!//
[!VAR "EepEraseValue" = "node:value(as:modconf('Eep')[1]/EepPublishedInformation/EepEraseValue)"!][!//
[!ENDIF!][!//
#define EEP_TOTAL_SIZE                       [!"num:inttohex($EepTotalSize)"!]UL
#define EEP_PAGE_SIZE                        [!"num:inttohex($EepEraseUnitSize)"!]UL
#define EEP_PAGE_OFFSET_MASK                 [!"num:inttohex($EepEraseUnitSize - 1)"!]UL
#define EEP_ERASED_VALUE                     [!"num:inttohex($EepEraseValue)"!]U

[!IF "as:modconf('Eep')[1]/IMPLEMENTATION_CONFIG_VARIANT = 'VariantPreCompile'"!][!//
#include "Eep_Types.h"

#define EEP_PRECOMPILE_SUPPORT
[!LOOP "as:modconf('Eep')[1]/EepInitConfiguration"!][!//
#define Eep_Config                          [!"as:name(.)"!]
[!ENDLOOP!][!//
extern const Eep_ConfigType Eep_Config;
[!ENDIF!][!//

#endif /* EEP_CFG_H */
