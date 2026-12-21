/**
*   @file    Dio.h
*   @implements Dio.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Dio high level header.
*   @details DIO driver header file, containing the Autosar API specification and other variables
*              and functions that are exported by the DIO driver.
*
*   @addtogroup DIO_MODULE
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
#ifndef DIO_H
#define DIO_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Dio_H_REF_1
*          Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to
*          prevent the contents of a header file being included twice.
*          This violation is not fixed since the inclusion of MemMap.h is as per Autosar requirement MEMMAP003.
*
* @section Dio_H_REF_2
*          Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure
*          that 31 character significance and case sensitivity are supported forexternal identifiers.
*          The used compilers/linkers allow more than 31 characters significance for external identifiers.
*
* @section [global]
*          Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
*          on the significance of more than 31 characters. The used compilers use more than 31 chars for identifiers.
*/

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/

#include "Dio_Cfg.h"


/*=================================================================================================
*                              SOURCE FILE VERSION INFORMATION
=================================================================================================*/

#define DIO_VENDOR_ID                    212
#define DIO_MODULE_ID                    120
#define DIO_AR_RELEASE_MAJOR_VERSION     4
#define DIO_AR_RELEASE_MINOR_VERSION     4
/** @violates @ref Dio_H_REF_2 The used compilers use more than 31 chars for identifiers. */
#define DIO_AR_RELEASE_REVISION_VERSION  0
#define DIO_SW_MAJOR_VERSION             1
#define DIO_SW_MINOR_VERSION             0
#define DIO_SW_PATCH_VERSION             2

/*=================================================================================================
*                                     FILE VERSION CHECKS
=================================================================================================*/

/* Check if current file and DIO configuration header file are of the
   same vendor.*/
#if (DIO_VENDOR_ID != DIO_VENDOR_ID_CFG)
  #error "Dio.h and Dio_Cfg.h have different vendor ids"
#endif

/* Check if current file and DIO configuration header file are of the
   same Autosar version.*/
#if ((DIO_AR_RELEASE_MAJOR_VERSION    != DIO_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (DIO_AR_RELEASE_MINOR_VERSION    != DIO_AR_RELEASE_MINOR_VERSION_CFG) || \
     (DIO_AR_RELEASE_REVISION_VERSION != DIO_AR_RELEASE_REVISION_VERSION_CFG) \
    )
#error "AutoSar Version Numbers of Dio.h and Dio_Cfg.h are different"
#endif

/* Check if current file and DIO configuration header file are of the
   same software version.*/
#if ((DIO_SW_MAJOR_VERSION != DIO_SW_MAJOR_VERSION_CFG) || \
     (DIO_SW_MINOR_VERSION != DIO_SW_MINOR_VERSION_CFG) || \
     (DIO_SW_PATCH_VERSION != DIO_SW_PATCH_VERSION_CFG) \
    )
#error "Software Version Numbers of Dio.h and Dio_Cfg.h are different"
#endif

/*=================================================================================================
*                                          CONSTANTS
=================================================================================================*/

/* Development Errors */

/**
* @brief          Invalid channel name requested.
*
* @implements     Dio_ErrorCodes_define
*
* @api
*/
#define DIO_E_PARAM_INVALID_CHANNEL_ID          ((uint8)0x0A)

/**
* @brief          Invalid port name requested.
*
* @implements     Dio_ErrorCodes_define
*
* @api
*/
#define DIO_E_PARAM_INVALID_PORT_ID             ((uint8)0x14)

/**
* @brief          Invalid ChannelGroup id passed.
*
* @implements     Dio_ErrorCodes_define
*
* @api
*/
#define DIO_E_PARAM_INVALID_GROUP_ID            ((uint8)0x1F)

/**
* @brief          API service called with a NULL pointer.
* @details        In case of this error, the API service shall return
*                 immediately without any further action, beside reporting
*                 this development error.
*
* @implements     Dio_ErrorCodes_define
*
* @api
*/
#define DIO_E_PARAM_POINTER                     ((uint8)0x20)


/* Dio Service ID Numbers */


/**
* @brief          API service ID for Dio_ReadChannel() function.
* @details        Parameters used when raising an error/exception.
*
* @api
*/
#define DIO_READCHANNEL_ID                      ((uint8)0x00)

/**
* @brief          API service ID for Dio_WriteChannel() function.
* @details        Parameters used when raising an error/exception.
*
* @api
*/

#define DIO_WRITECHANNEL_ID                     ((uint8)0x01)

/**
* @brief          API service ID for Dio_ReadPort() function.
* @details        Parameters used when raising an error/exception.
*
* @api
*/
#define DIO_READPORT_ID                         ((uint8)0x02)

/**
* @brief          API service ID for Dio_WritePort() function.
* @details        Parameters used when raising an error/exception.
*
* @api
*/
#define DIO_WRITEPORT_ID                        ((uint8)0x03)

/**
* @brief          API service ID for Dio_ReadChannelGroup() Group function.
* @details        Parameters used when raising an error/exception.
*
* @api
*/
#define DIO_READCHANNELGROUP_ID                 ((uint8)0x04)

/**
* @brief          API service ID for Dio_WriteChannelGroup() Group function.
* @details        Parameters used when raising an error/exception.
*
* @api
*/
#define DIO_WRITECHANNELGROUP_ID                ((uint8)0x05)

/**
* @brief          API service ID for Dio_FlipChannel() function.
* @details        Parameters used when raising an error/exception.
*
* @api
*/
#define DIO_FLIPCHANNEL_ID                      ((uint8)0x11)

/**
* @brief          API service ID for Dio_GetVersion() function.
* @details        Parameters used when raising an error/exception.
*
* @api
*/
#define DIO_GETVERSIONINFO_ID                   ((uint8)0x12)


/**
* @brief          API service ID for Dio_MaskedWritePort() function.
* @details        Parameters used when raising an error/exception.
*
* @api
*/
#define DIO_MASKWRITEPORT_ID                    ((uint8)0x13)



/* Dio module instance id */
#define DIO_INSTANCE_ID                         ((uint8)0U)

/* Macros to inform the Dio port is configured or not */
#define DIO_PORT_NOT_CONFIGURED                 ((uint8)0U)
#define DIO_PORT_CONFIGURED                     ((uint8)1U)



/*=================================================================================================
*                                      DEFINES AND MACROS
=================================================================================================*/


/*=================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
=================================================================================================*/

/*=================================================================================================
*                                    FUNCTION PROTOTYPES
=================================================================================================*/

#define DIO_START_SEC_CODE
#include "Dio_MemMap.h"

Dio_LevelType Dio_ReadChannel(Dio_ChannelType ChannelId);

void Dio_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level);

Dio_PortLevelType Dio_ReadPort(Dio_PortType PortId);

void Dio_WritePort(Dio_PortType PortId, Dio_PortLevelType Level);

Dio_PortLevelType Dio_ReadChannelGroup(const Dio_ChannelGroupType* ChannelGroupIdPtr);

void Dio_WriteChannelGroup(const Dio_ChannelGroupType* ChannelGroupIdPtr, Dio_PortLevelType Level);

#if (STD_ON == DIO_VERSION_INFO_API)
void Dio_GetVersionInfo(Std_VersionInfoType* VersionInfo);
#endif /* (STD_ON == DIO_VERSION_INFO_API) */

#if (STD_ON == DIO_FLIP_CHANNEL_API)
Dio_LevelType Dio_FlipChannel(Dio_ChannelType ChannelId);
#endif /* (STD_ON == DIO_FLIP_CHANNEL_API) */

#if (STD_ON == DIO_MASKEDWRITEPORT_API)
void Dio_MaskedWritePort(Dio_PortType PortId, Dio_PortLevelType Level, Dio_PortLevelType Mask);
#endif /* (STD_ON == DIO_MASKEDWRITEPORT_API) */

#define DIO_STOP_SEC_CODE
#include "Dio_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* DIO_H */
