/**
* @file    Crypto_Cfg.h
*   @implements Crypto_Cfg.h_Artifact
* @version 1.0.0
* @brief   AUTOSAR Crypto - CRYPTO driver configuration.
* @details This is the CRYPTO driver configuration header.
*
* @addtogroup Crypto
* @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Crypto
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2025 Axera Semiconductor, Inc.
*       Copyright 2019-2025 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/


#ifndef CRYPTO_CFG_H
#define CRYPTO_CFG_H

#ifdef __cplusplus
extern "C" {
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Crypto_cfg_h_REF_1
* Violates MISRA 2004 Required Rule 1.4,
* The compiler/linker shall be checked to ensure that 31 character significance
* and case sensitivity are supported for external identifiers.
*
* @section Crypto_cfg_h_REF_2
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters. All compilers used support more than 31 chars for
* identifiers.
*
*/

/*=================================================================================================
                                         INCLUDE FILES
 1) system and project includes
 2) needed interfaces from external units
 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Crypto_Types.h"
/*=================================================================================================
*                              SOURCE FILE VERSION INFORMATION
=================================================================================================*/

#define CRYPTO_VENDOR_ID_CFG                       212
/**
* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.
*
* @violates @ref Crypto_cfg_h_REF_2 Violates MISRA 2004 Required Rule 5.1 Identifiers (internal and external).
*/
#define CRYPTO_AR_RELEASE_MAJOR_VERSION_CFG        4
/**
* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.
*
* @violates @ref Crypto_cfg_h_REF_2 Violates MISRA 2004 Required Rule 5.1 Identifiers (internal and external).
*/
#define CRYPTO_AR_RELEASE_MINOR_VERSION_CFG        4
/**
* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.
*
* @violates @ref Crypto_cfg_h_REF_2 Violates MISRA 2004 Required Rule 5.1 Identifiers (internal and external).
*/
#define CRYPTO_AR_RELEASE_REVISION_VERSION_CFG     0
#define CRYPTO_SW_MAJOR_VERSION_CFG                1
#define CRYPTO_SW_MINOR_VERSION_CFG                0
#define CRYPTO_SW_PATCH_VERSION_CFG                6

/*=================================================================================================
*                               FILE VERSION CHECKS
=================================================================================================*/

/* Check if Crypto_Cfg.h file and Crypto Types header file are of the same vendor */
#if (CRYPTO_VENDOR_ID_CFG != CRYPTO_VENDOR_ID_TYPES)
    #error "Crypto_Cfg.h and Crypto_Types.h have different vendor ids"
#endif

/* Check if Crypto_Cfg.h file and Crypto Types header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_CFG    != CRYPTO_AR_RELEASE_MAJOR_VERSION_TYPES) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_CFG    != CRYPTO_AR_RELEASE_MINOR_VERSION_TYPES) || \
     (CRYPTO_AR_RELEASE_REVISION_VERSION_CFG != CRYPTO_AR_RELEASE_REVISION_VERSION_TYPES) \
    )
    #error "AutoSar Version Numbers of Crypto_Cfg.h and Crypto_Types.h are different"
#endif

/* Check if Crypto_Cfg.h file and Crypto Types header file are of the same Software version */
#if ((CRYPTO_SW_MAJOR_VERSION_CFG != CRYPTO_SW_MAJOR_VERSION_TYPES) || \
     (CRYPTO_SW_MINOR_VERSION_CFG != CRYPTO_SW_MINOR_VERSION_TYPES) || \
     (CRYPTO_SW_PATCH_VERSION_CFG != CRYPTO_SW_PATCH_VERSION_TYPES)    \
    )
    #error "Software Version Numbers of Crypto_Cfg.h and Crypto_Types.h are different"
#endif
/*=================================================================================================
*                                          CONSTANTS
=================================================================================================*/

/*=================================================================================================
*                                      DEFINES AND MACROS
=================================================================================================*/
[!IF "node:exists(CryptoKeys)"!][!//
/**
* @brief            Create defines with the IDs assigned to Crypto Key Configuration.
*                   These IDs will be transmitted as input parameters for the APIs.
*/
[!LOOP "CryptoKeys/CryptoKey/*"!]
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define [!"name(.)"!]                        ([!"num:i( num:i(CryptoKeyId))"!]U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKey_[!"name(.)"!]   ([!"num:i( num:i(CryptoKeyId))"!]U)
[!ENDLOOP!]
[!ENDIF!][!//

/**
* @brief            Create defines with the IDs assigned to Crypto Driver Object Configuration.
*                   These IDs will be transmitted as input parameters for the APIs.
*/
[!LOOP "CryptoDriverObjects/CryptoDriverObject/*"!]
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define [!"name(.)"!]                        ([!"num:i( num:i(CryptoDriverObjectId))"!]U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoDriverObject_[!"name(.)"!]   ([!"num:i( num:i(CryptoDriverObjectId))"!]U)
[!ENDLOOP!]

[!IF "node:exists(CryptoKeyElements)"!][!//
/**
* @brief            Create defines with the IDs assigned to Crypto Key Elements Configuration.
*                   These IDs will be transmitted as input parameters for the APIs.
*/
[!LOOP "CryptoKeyElements/CryptoKeyElement/*"!]
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define [!"name(.)"!]                        ([!"num:i( num:i(CryptoKeyElementId))"!]U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKeyElement_[!"name(.)"!]   ([!"num:i( num:i(CryptoKeyElementId))"!]U)
[!ENDLOOP!]
[!ENDIF!][!//


/* Pre-processor switch to enable and disable development error detection */
#define CRYPTO_DEV_ERROR_DETECT                ([!IF "CryptoGeneral/CryptoDevErrorDetect"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/* Pre-processor switch to enable / disable the API to read out the modules
    version information */
#define CRYPTO_VERSION_INFO_API                ([!IF "CryptoGeneral/CryptoVersionInfoApi"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/* Pre-processor switch to enable / disable CDD firewall protection in Crypto HSM */
#define CRYPTO_CDD_DRV_FW_SUPPORT              ([!IF "CryptoGeneral/CryptoCddDrvFwSupport"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])


/* Crypto instance ID value */
#define CRYPTO_INSTANCE_ID                     ((uint8)[!"node:value(CryptoGeneral/CryptoInstanceId)"!])

[!IF "node:exists(CryptoGeneral/CryptoMainFunctionPeriod)"!][!//
#define CRYPTO_MAIN_FUNCTION_PERIOD   ([!"node:value(CryptoGeneral/CryptoMainFunctionPeriod)"!])
[!ENDIF!][!//


/* Number of configured Crypto driver objects */
#define CRYPTO_NUMBER_OF_DRIVER_OBJECTS                 ([!"num:i(count(CryptoDriverObjects/CryptoDriverObject/*))"!]U)

/* Verify if there are keys configured or not */
[!IF "node:exists(CryptoKeys)"!][!//
#define CRYPTO_KEYS_EXIST                               (1U)

/* Number of Crypto keys */
#define CRYPTO_NUMBER_OF_KEYS                           ([!"num:i(count(CryptoKeys/CryptoKey/*))"!]U)

/* Number of Crypto key elements */
#define CRYPTO_NUMBER_OF_KEY_ELEMENTS                   ([!"num:i(count(CryptoKeyElements/CryptoKeyElement/*))"!]U)

[!ELSE!]
#define CRYPTO_KEYS_EXIST                               (0U)
[!ENDIF!][!//


/* Verify if there are keys configured or not */
[!IF "node:exists(CryptoKeyGenerates)"!][!//
#define CRYPTO_KEY_GEN_EXIST                            (1U)

/* Number of Crypto key generate*/
#define CRYPTO_NUMBER_OF_KEY_GEN_ELEMENTS               ([!"num:i(count(CryptoKeyGenerates/CryptoKeyGenerate/*))"!]U)

[!ELSE!]
#define CRYPTO_KEY_GEN_EXIST                            (0U)
[!ENDIF!][!//

/* Verify if there are keys configured or not */
[!IF "node:exists(CryptoKeyDerives)"!][!//
#define CRYPTO_KEY_DERIVE_EXIST                         (1U)

/* Number of Crypto key derives*/
#define CRYPTO_NUMBER_OF_KEY_DERIVE_ELEMENTS            ([!"num:i(count(CryptoKeyDerives/CryptoKeyDerive/*))"!]U)

[!ELSE!]
#define CRYPTO_KEY_DERIVE_EXIST                         (0U)
[!ENDIF!][!//
/*=================================================================================================
*                                             ENUMS
=================================================================================================*/

/*=================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
=================================================================================================*/
typedef struct
{
    const uint32 u32CryptoKeyElementId;
    const uint32 u32CryptoKeyElementUniqueId;
	uint32 u32CryptoKeyAssetId;
    const boolean bCryptoKeyElementAllowPartialAccess;
    const Crypto_KeyFormatType Crypto_KeyFormatType;
    const boolean bCryptoKeyElementPersist;
	const boolean bCryptoKeyElementDerive;
    const Crypto_KeyElementReadAccessType eCryptoKeyElementReadAccess;
    const uint32 u32CryptoKeyElementMaxSize;
    uint32 u32CryptoKeyElementActualSize;
	uint32 u32CryptoKeyElementCipherSize;
    Crypto_KeyElementWriteAccessType eCryptoKeyElementWriteAccess;
    uint8 *pCryptoElementArray;
} Crypto_KeyElementType;

/*
 * @brief Random key params
 * operation.
 *
 * Implements : Hsm_Host_RandomKeyParams_Class
 */
typedef struct
{
    uint32 keySecretSize;
    Crypto_KeyType *pCryptoKeyList;
}Hsm_Host_RandomKeyParams;

typedef struct
{
    const Crypto_ServiceInfoType eService;
    const Crypto_ServiceInfoType eSecondaryService;
    const Crypto_AlgorithmFamilyType eFamily;
    const Crypto_AlgorithmModeType eMode;
    uint32 u32DerivedKeySize;
    Crypto_KeyType *pCryptoKeyList;
} Hsm_Host_DeriveKeyParams;
/*=================================================================================================
                                 GLOBAL VARIABLE DECLARATIONS
=================================================================================================*/

/*=================================================================================================
*                                    FUNCTION PROTOTYPES
=================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_CFG_H */
