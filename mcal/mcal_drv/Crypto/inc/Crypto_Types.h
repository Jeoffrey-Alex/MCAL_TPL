/**
*   @file    Crypto_Types.h
*
*   @version 1.0.0
*   @brief   AUTOSAR Crypto - Crypto interface
*   @details API header for Crypto driver.
*
*   @addtogroup  Crypto
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Crypto
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2025 Axera Semiconductor, Inc.
*       Copyright 2019-2025 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef CRYPTO_TYPES_H
#define CRYPTO_TYPES_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Crypto_Types_h_REF_1
*           Violates MISRA 2004 Required Rule 1.4, Identifier clash.
*           This violation is due to the requirement that request to have a file version check.
*
* @section Crypto_Types_h_REF_2
*           Violates MISRA 2004 Required Rule 5.1, External identifiers shall be distinct.
*           The used compilers use more than 31 chars for identifiers.
*
* @section Crypto_Types_h_REF_3
*           Violates MISRA 2004 Required Rule 19.4, C macros shall only expand to a braced initialiser,
*           a constant, a string literal, a parenthesised expression, a type qualifier, a
*           storage class specifier, or a do-while-zero construct.
*
* @section Crypto_Types_h_REF_4
*           Violates MISRA 2004 Required Rule 20.2, The names of standard library macros,
*           objects and functions shall not be reused.
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

#include "Mcal.h"
#include "Csm_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Crypto_Types.h
*/
#define CRYPTO_VENDOR_ID_TYPES                       212
/**
* @violates @ref Crypto_Types_h_REF_1 Violates MISRA 2004 Required Rule 1.4,  Identifier clash
*/
/**
* @violates @ref Crypto_Types_h_REF_2 Violates MISRA 2012 Required Rule 5.1, External identifiers shall be distinct.
*/
#define CRYPTO_AR_RELEASE_MAJOR_VERSION_TYPES        4
/**
* @violates @ref Crypto_Types_h_REF_1 Violates MISRA 2004 Required Rule 1.4,  Identifier clash
*/
/**
* @violates @ref Crypto_Types_h_REF_2 Violates MISRA 2012 Required Rule 5.1, External identifiers shall be distinct.
*/
#define CRYPTO_AR_RELEASE_MINOR_VERSION_TYPES        4
/**
* @violates @ref Crypto_Types_h_REF_1 Violates MISRA 2004 Required Rule 1.4,  Identifier clash
*/
/**
* @violates @ref Crypto_Types_h_REF_2 Violates MISRA 2012 Required Rule 5.1, External identifiers shall be distinct.
*/
#define CRYPTO_AR_RELEASE_REVISION_VERSION_TYPES     0
#define CRYPTO_SW_MAJOR_VERSION_TYPES                1
#define CRYPTO_SW_MINOR_VERSION_TYPES                0
#define CRYPTO_SW_PATCH_VERSION_TYPES                6

/*==================================================================================================
*                                    FILE VERSION CHECKS
==================================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
 /* Check if header file and Mcal header file are of the same AutoSar version */
 #if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_TYPES != MCAL_AR_RELEASE_MAJOR_VERSION) || \
      (CRYPTO_AR_RELEASE_MINOR_VERSION_TYPES != MCAL_AR_RELEASE_MINOR_VERSION) \
     )
 #error "AutoSar Version Numbers of Crypto_Types.h and Mcal.h are different"
 #endif

/* Check if Crypto types header file and Csm types header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_TYPES != CSM_AR_RELEASE_MAJOR_VERSION_TYPES) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_TYPES != CSM_AR_RELEASE_MINOR_VERSION_TYPES) \
    )
#error "AutoSar Version Numbers of Crypto_Types.h and Csm_Types.h are different"
#endif
#endif /* DISABLE_MCAL_INTERMODULE_ASR_CHECK */
/*==================================================================================================
*                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/
/**
* @violates @ref Crypto_Types_h_REF_4 Violates MISRA 2004 Required Rule 20.2, The names of standard library macros,
* @violates @ref Crypto_Types_h_REF_3 Violates MISRA 2004 Required Rule 19.4, C macros shall only expand to a braced initialiser,
*/
#define  ENCRYPT                CRYPTO_ENCRYPT
/**
* @violates @ref Crypto_Types_h_REF_3 Violates MISRA 2004 Required Rule 19.4, C macros shall only expand to a braced initialiser,
*/
#define  DECRYPT                CRYPTO_DECRYPT
/**
* @violates @ref Crypto_Types_h_REF_3 Violates MISRA 2004 Required Rule 19.4, C macros shall only expand to a braced initialiser,
*/
#define  HASH                   CRYPTO_HASH
/**
* @violates @ref Crypto_Types_h_REF_3 Violates MISRA 2004 Required Rule 19.4, C macros shall only expand to a braced initialiser,
*/
#define  MAC_GENERATE           CRYPTO_MACGENERATE
/**
* @violates @ref Crypto_Types_h_REF_3 Violates MISRA 2004 Required Rule 19.4, C macros shall only expand to a braced initialiser,
*/
#define  MAC_VERIFY             CRYPTO_MACVERIFY
/**
* @violates @ref Crypto_Types_h_REF_3 Violates MISRA 2004 Required Rule 19.4, C macros shall only expand to a braced initialiser,
*/
#define  AEAD_ENCRYPT           CRYPTO_AEADENCRYPT
/**
* @violates @ref Crypto_Types_h_REF_3 Violates MISRA 2004 Required Rule 19.4, C macros shall only expand to a braced initialiser,
*/
#define  AEAD_DECRYPT           CRYPTO_AEADDECRYPT
/**
* @violates @ref Crypto_Types_h_REF_4 Violates MISRA 2004 Required Rule 20.2, The names of standard library macros,
* @violates @ref Crypto_Types_h_REF_3 Violates MISRA 2004 Required Rule 19.4, C macros shall only expand to a braced initialiser,
*/
#define  SIGNATURE_GENERATE     CRYPTO_SIGNATUREGENERATE
/**
* @violates @ref Crypto_Types_h_REF_4 Violates MISRA 2004 Required Rule 20.2, The names of standard library macros,
* @violates @ref Crypto_Types_h_REF_3 Violates MISRA 2004 Required Rule 19.4, C macros shall only expand to a braced initialiser,
*/
#define  SIGNATURE_VERIFY       CRYPTO_SIGNATUREVERIFY
/**
* @violates @ref Crypto_Types_h_REF_3 Violates MISRA 2004 Required Rule 19.4, C macros shall only expand to a braced initialiser,
*/
#define  RANDOM                 CRYPTO_RANDOMGENERATE
/**
* @violates @ref Crypto_Types_h_REF_3 Violates MISRA 2004 Required Rule 19.4, C macros shall only expand to a braced initialiser,
*/
#define  KEY_GENERATE           CRYPTO_KEYGENERATE
/**
* @violates @ref Crypto_Types_h_REF_3 Violates MISRA 2004 Required Rule 19.4, C macros shall only expand to a braced initialiser,
*/
#define  KEY_DERIVE             CRYPTO_KEYDERIVE
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
typedef enum
{
    CRYPTO_WA_DENIED        = 0x01U,
    CRYPTO_WA_INTERNAL_COPY = 0x02U,
    CRYPTO_WA_ALLOWED       = 0x03U,
    CRYPTO_WA_ENCRYPTED     = 0x04U
} Crypto_KeyElementWriteAccessType;

typedef enum
{
    CRYPTO_RA_DENIED         = 0x01U,
    CRYPTO_RA_INTERNAL_COPY  = 0x02U,
    CRYPTO_RA_ALLOWED        = 0x03U,
    CRYPTO_RA_ENCRYPTED      = 0x04U
} Crypto_KeyElementReadAccessType;

typedef enum
{
    CRYPTO_KE_FORMAT_BIN_OCTET                       = 0x01U,
    CRYPTO_KE_FORMAT_BIN_SHEKEYS                     = 0x02U,
    CRYPTO_KE_FORMAT_BIN_IDENT_PRIVATEKEY_PKCS8      = 0x03U,
    CRYPTO_KE_FORMAT_BIN_IDENT_PUBLICKEY             = 0x04U,
    CRYPTO_KE_FORMAT_BIN_RSA_PRIVATEKEY              = 0x05U,
    CRYPTO_KE_FORMAT_BIN_RSA_PUBLICKEY               = 0x06U,
    CRYPTO_KE_FORMAT_BIN_CERT_X509_V3                = 0x07U,
    CRYPTO_KE_FORMAT_BIN_CERT_CVC                    = 0x08U
} Crypto_KeyFormatType;

typedef enum
{
    CRYPTO_UNINIT = 0X00U,
    CRYPTO_IDLE   = 0x01U
} Crypto_InitStateType;


typedef enum
{
    CRYPTO_NULL_PTR     = 0x00U,
    CRYPTO_INVALID_LEN  = 0x01U,
    CRYPTO_NO_ERROR     = 0x02U,
    CRYPTO_NOT_OK       = 0x03U
} Crypto_ErrorType;

/*==================================================================================================
*                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
typedef struct
{
    const Crypto_ServiceInfoType eService;
    const Crypto_AlgorithmFamilyType eFamily;
    const Crypto_AlgorithmModeType eMode;
    const Crypto_AlgorithmFamilyType eSecondaryFamily;
} Crypto_PrimitiveType;

typedef struct
{
    const uint32 u32NoCryptoKeyElements;
    const uint32* u32CryptoKeyElements;
} Crypto_KeyElementsType;

typedef struct
{
    const uint32 u32CryptoKeyId;
    boolean bCryptoKeyValid;
    const Crypto_KeyElementsType* pCryptoKeyElementList;
} Crypto_KeyType;

typedef struct
{
    uint32 u32Next;
    const Crypto_JobType* pJob;
} Crypto_QueueType;

typedef struct
{
    const uint32 u32CryptoDriverObjectId;
    Crypto_QueueType* pQueuedJobs;
    const uint32 u32CryptoQueueSize;
    uint32 u32HeadOfFreeJobs;
    uint32 u32HeadOfQueuedJobs;
    const Crypto_PrimitiveType* pCryptoKeyPrimitives;
    const uint32 u32NoCryptoPrimitives;
} Crypto_ObjectType;

typedef struct
{
    Std_ReturnType eFound;
    uint32 u32Counter;
} Crypto_VerifyKeyType;

typedef struct
{
    Std_ReturnType eFound;
    uint32 u32Counter;
} Crypto_VerifyKeyElementType;

typedef struct
{
    Std_ReturnType eFound;
    uint32 u32ObjectIndex;
} Crypto_VerifyObjectIdType;
/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_TYPES_H */

/** @} */
