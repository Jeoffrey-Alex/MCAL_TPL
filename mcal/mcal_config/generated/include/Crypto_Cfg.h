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
/**
* @brief            Create defines with the IDs assigned to Crypto Key Configuration.
*                   These IDs will be transmitted as input parameters for the APIs.
*/

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKey_0                        (65536U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKey_CryptoKey_0   (65536U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKey_1                        (65537U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKey_CryptoKey_1   (65537U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKey_2                        (65538U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKey_CryptoKey_2   (65538U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKey_3                        (65539U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKey_CryptoKey_3   (65539U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKey_4                        (65540U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKey_CryptoKey_4   (65540U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKey_5                        (65541U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKey_CryptoKey_5   (65541U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKey_6                        (65542U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKey_CryptoKey_6   (65542U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKey_7                        (65543U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKey_CryptoKey_7   (65543U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKey_8                        (65544U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKey_CryptoKey_8   (65544U)


/**
* @brief            Create defines with the IDs assigned to Crypto Driver Object Configuration.
*                   These IDs will be transmitted as input parameters for the APIs.
*/

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoDriverObject_0                        (1U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoDriverObject_CryptoDriverObject_0   (1U)


/**
* @brief            Create defines with the IDs assigned to Crypto Key Elements Configuration.
*                   These IDs will be transmitted as input parameters for the APIs.
*/

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKeyElement_0                        (1U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKeyElement_CryptoKeyElement_0   (1U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKeyElement_1                        (1U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKeyElement_CryptoKeyElement_1   (1U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKeyElement_2                        (5U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKeyElement_CryptoKeyElement_2   (5U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKeyElement_3                        (5U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKeyElement_CryptoKeyElement_3   (5U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKeyElement_4                        (13U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKeyElement_CryptoKeyElement_4   (13U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKeyElement_5                        (1U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKeyElement_CryptoKeyElement_5   (1U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKeyElement_6                        (1U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKeyElement_CryptoKeyElement_6   (1U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKeyElement_7                        (1U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKeyElement_CryptoKeyElement_7   (1U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKeyElement_8                        (1U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKeyElement_CryptoKeyElement_8   (1U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKeyElement_9                        (1U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKeyElement_CryptoKeyElement_9   (1U)

/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoKeyElement_10                        (1U)
/* @violates @ref Crypto_cfg_h_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.*/
#define CryptoConf_CryptoKeyElement_CryptoKeyElement_10   (1U)



/* Pre-processor switch to enable and disable development error detection */
#define CRYPTO_DEV_ERROR_DETECT                (STD_ON)

/* Pre-processor switch to enable / disable the API to read out the modules
    version information */
#define CRYPTO_VERSION_INFO_API                (STD_OFF)

/* Pre-processor switch to enable / disable CDD firewall protection in Crypto HSM */
#define CRYPTO_CDD_DRV_FW_SUPPORT              (STD_ON)


/* Crypto instance ID value */
#define CRYPTO_INSTANCE_ID                     ((uint8)0)

#define CRYPTO_MAIN_FUNCTION_PERIOD   (0.01)


/* Number of configured Crypto driver objects */
#define CRYPTO_NUMBER_OF_DRIVER_OBJECTS                 (1U)

/* Verify if there are keys configured or not */
#define CRYPTO_KEYS_EXIST                               (1U)

/* Number of Crypto keys */
#define CRYPTO_NUMBER_OF_KEYS                           (9U)

/* Number of Crypto key elements */
#define CRYPTO_NUMBER_OF_KEY_ELEMENTS                   (11U)



/* Verify if there are keys configured or not */
#define CRYPTO_KEY_GEN_EXIST                            (1U)

/* Number of Crypto key generate*/
#define CRYPTO_NUMBER_OF_KEY_GEN_ELEMENTS               (1U)


/* Verify if there are keys configured or not */
#define CRYPTO_KEY_DERIVE_EXIST                         (1U)

/* Number of Crypto key derives*/
#define CRYPTO_NUMBER_OF_KEY_DERIVE_ELEMENTS            (2U)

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
