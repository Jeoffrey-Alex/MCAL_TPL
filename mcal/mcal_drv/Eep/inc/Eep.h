/**
*   @file    Eep_Api.h
*   @implements Eep_Api.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Eep - AUTOSAR Module Eeprom Driver.
*   @details All external API declarations of Eeprom driver.
*
*   @addtogroup EEP
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : eep
*   Dependencies         : none
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef EEP_API_H
#define EEP_API_H

#ifdef __cplusplus
extern "C"{
#endif


/*==================================================================================================
                                         INCLUDE FILES
 1) system and project includes
 2) needed interfaces from external units
 3) internal and external interfaces from this unit
==================================================================================================*/
/*
* @violates @ref eep_api_h_REF_1 Precautions shall be taken
* in order to prevent the contents of a header being included twice.
*/
#include "Eep_Cfg.h"
/*
* @violates @ref eep_api_h_REF_1 Precautions shall be taken
* in order to prevent the contents of a header being included twice.
*/
#include "Eep_Types.h"
#include "MemIf_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @brief          Version Check parameters.
*/
#define EEP_API_VENDOR_ID                    212
#define EEP_API_MODULE_ID                    90
#define EEP_API_AR_RELEASE_MAJOR_VERSION     4
#define EEP_API_AR_RELEASE_MINOR_VERSION     4
#define EEP_API_AR_RELEASE_REVISION_VERSION  0
#define EEP_API_SW_MAJOR_VERSION             1
#define EEP_API_SW_MINOR_VERSION             0
#define EEP_API_SW_PATCH_VERSION             0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Eep_Cfg.h file are of the same vendor */

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/
/**
* @brief          Development error codes (passed to DET).
*
*/
#define EEP_E_INIT_FAILED            0x10U
#define EEP_E_PARAM_ADDRESS          0x11U
#define EEP_E_PARAM_DATA             0x12U
#define EEP_E_PARAM_LENGTH           0x13U
#define EEP_E_UNINIT                 0x20U
#define EEP_E_BUSY                   0x21U
#define EEP_E_TIMEOUT                0x22U
#define EEP_E_PARAM_POINTER          0x23U
#define EEP_E_CANCEL_REJECTED        0x24U


/**
* @brief          All service IDs (passed to DET).
*
*/
#define EEP_INIT_ID                  0x00U
#define EEP_SETMODE_ID               0x01U
#define EEP_READ_ID                  0x02U
#define EEP_WRITE_ID                 0x03U
#define EEP_ERASE_ID                 0x04U
#define EEP_COMPARE_ID               0x05U
#define EEP_CANCEL_ID                0x06U
#define EEP_GETSTATUS_ID             0x07U
#define EEP_GETJOBRESULT_ID          0x08U
#define EEP_MAINFUNCTION_ID          0x09U
#define EEP_GETVERSIONINFO_ID        0x0AU
#define EEP_QUICK_WRITE_ID           0x0BU

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
* @brief    Start of Eep section CODE
*/
#define EEP_START_SEC_CODE
/*
* @violates @ref eep_api_h_REF_1 Precautions shall be taken
* in order to prevent the contents of a header being included twice.
*/
#include "Eep_MemMap.h"


extern void Eep_Init( const Eep_ConfigType *pConfigPtr );

extern Std_ReturnType Eep_Write(Eep_AddressType EepromAddress,
                                const uint8 *DataBufferPtr,
                                Eep_LengthType u32Length);

extern Std_ReturnType Eep_Erase(
                            Eep_AddressType EepromAddress,
                            Eep_LengthType Length);

#if( EEP_CANCEL_API == STD_ON )
extern void Eep_Cancel( void );
#endif

#if( EEP_GET_STATUS_API == STD_ON )
extern MemIf_StatusType Eep_GetStatus( void );
#endif

#if( EEP_GET_JOB_RESULT_API == STD_ON )
extern MemIf_JobResultType Eep_GetJobResult( void );
#endif

extern Std_ReturnType Eep_Read(Eep_AddressType EepromAddress,
                                uint8 *DataBufferPtr,
                                Eep_LengthType Length);

#if( EEP_COMPARE_API == STD_ON )
extern Std_ReturnType Eep_Compare (Eep_AddressType EepromAddress,
                                    const uint8 *DataBufferPtr,
                                    Eep_LengthType Length);
#endif

#if( EEP_SET_MODE_API == STD_ON )
extern void Eep_SetMode( MemIf_ModeType eMode );
#endif

#if( EEP_VERSION_INFO_API == STD_ON )
extern void Eep_GetVersionInfo( Std_VersionInfoType *pVersionInfoPtr );
#endif

extern void Eep_MainFunction( void );

/**
* @brief    Stop of Eep section CODE
*/
#define EEP_STOP_SEC_CODE
/*
* @violates @ref eep_api_h_REF_1 Precautions shall be taken
* in order to prevent the contents of a header being included twice.
*/
#include "Eep_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* EEP_API_H */

/** @}*/
