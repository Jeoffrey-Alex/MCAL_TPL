/**
*   @file    Crypto_HsmHost.h
*   @version 1.0.0
*
*   @brief   AUTOSAR Crypto - HSM header file.
*   @details HSM low level driver API.
*
*   @addtogroup Crypto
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

#ifndef CRYPTO_HSMHOST_H
#define CRYPTO_HSMHOST_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2014 violations
*
* @section [global]
*          Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked
*          to ensure that 31 character significance
*          and case sensitivity are supported for external identifiers.
*
* @section [global]
*           Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
*           on the significance of more than 31 characters. All compilers used support more than 31 chars for
*           identifiers.
*
* @section Crypto_HsmHost_h_REF_1
* Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* This violation is not fixed since the inclusion of MemMap.h is as per Autosar requirement MEMMAP003.
*
* @section Crypto_HsmHost_h_REF_2
* Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
* of a header file being included more than once. This comes from the order of includes in the .c file
* and from include dependencies. As a safe approach, any file must include all its dependencies.
* Header files are already protected against double inclusions. The inclusion of Crypto_MemMap.h is as
* per AUTOSAR requirement [SWS_MemMap_00003].
*
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit

==================================================================================================*/
#include "Mcal.h"
#include "Crypto_Types.h"
#include "Crypto_Cfg.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define CRYPTO_HSMHOST_VENDOR_ID                       212
#define CRYPTO_HSMHOST_MODULE_ID                       114
#define CRYPTO_HSMHOST_AR_RELEASE_MAJOR_VERSION        4
#define CRYPTO_HSMHOST_AR_RELEASE_MINOR_VERSION        4
#define CRYPTO_HSMHOST_AR_RELEASE_REVISION_VERSION     0
#define CRYPTO_HSMHOST_SW_MAJOR_VERSION                1
#define CRYPTO_HSMHOST_SW_MINOR_VERSION                0
#define CRYPTO_HSMHOST_SW_PATCH_VERSION                6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
 /* Check if Crypto Hsm header file and Mcal header file are of the same AutoSar version */
 #if ((CRYPTO_HSMHOST_AR_RELEASE_MAJOR_VERSION != MCAL_AR_RELEASE_MAJOR_VERSION) || \
      (CRYPTO_HSMHOST_AR_RELEASE_MINOR_VERSION != MCAL_AR_RELEASE_MINOR_VERSION) \
     )
 #error "AutoSar Version Numbers of Crypto_Hsm.h and Mcal.h are different"
 #endif
#endif

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#define CRYPTO_START_SEC_VAR_INIT_UNSPECIFIED
#include "Crypto_MemMap.h"

extern Crypto_ObjectType* Crypto_aObjectList[CRYPTO_NUMBER_OF_DRIVER_OBJECTS];
/**
*@violates @ref Crypto_Private_h_REF_2 Violates MISRA 2004 Required Rule 8.8 An external object or function shall be declared in one and only one file
*@violates @ref Crypto_Private_h_REF_1 Violates MISRA 2004 Required Rule 8.7, Objects shall be defined at block scope
*/
extern Crypto_InitStateType Crypto_eDriverStatus;
#define CRYPTO_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Crypto_MemMap.h"


#define CRYPTO_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Crypto_MemMap.h"

extern void Callback(const Crypto_JobType* job, Std_ReturnType result);

#define CRYPTO_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Crypto_MemMap.h"


#if (CRYPTO_KEYS_EXIST == 1U)

#define CRYPTO_START_SEC_VAR_INIT_UNSPECIFIED
#include "Crypto_MemMap.h"

extern Crypto_KeyType* Crypto_aKeyList[CRYPTO_NUMBER_OF_KEYS];

extern Crypto_KeyElementType* Crypto_aKeyElementList[CRYPTO_NUMBER_OF_KEY_ELEMENTS];

#define CRYPTO_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Crypto_MemMap.h"

#endif
/*=================================================================================================
*                                      DEFINES AND MACROS
=================================================================================================*/

#define HSM_MAILBOX_NR                         (1)
#define HSM_KDK_SIZE                           (32)
#define HSM_KEK_SIZE                           (32)

#define CE_POLICY_SHA1                       0x0000000000000001ULL
#define CE_POLICY_SHA224                     0x0000000000000002ULL
#define CE_POLICY_SHA256                     0x0000000000000004ULL
#define CE_POLICY_SHA384                     0x0000000000000008ULL
#define CE_POLICY_SHA512                     0x0000000000000010ULL
#define CE_POLICY_CMAC                       0x0000000000000020ULL
#define CE_POLICY_POLY1305                   0x0000000000000040ULL
#define CE_POLICY_SM3                        0x0000000000000080ULL

/** Asset policies related to symmetric cipher algorithms */
#define CE_POLICY_ALGO_CIPHER_MASK           0x0000000000000300ULL
#define CE_POLICY_ALGO_CIPHER_AES            0x0000000000000100ULL
#define CE_POLICY_ALGO_CIPHER_TRIPLE_DES     0x0000000000000200ULL
#define CE_POLICY_ALGO_CIPHER_CHACHA20       0x0000000000002000ULL
#define CE_POLICY_ALGO_CIPHER_SM4            0x0000000000004000ULL
#define CE_POLICY_ALGO_CIPHER_ARIA           0x0000000000008000ULL

/** Asset policies related to symmetric cipher modes */
#define CE_POLICY_MODE1                      0x0000000000010000ULL
#define CE_POLICY_MODE2                      0x0000000000020000ULL
#define CE_POLICY_MODE3                      0x0000000000040000ULL
#define CE_POLICY_MODE4                      0x0000000000080000ULL
#define CE_POLICY_MODE5                      0x0000000000100000ULL
#define CE_POLICY_MODE6                      0x0000000000200000ULL
#define CE_POLICY_MODE7                      0x0000000000400000ULL
#define CE_POLICY_MODE8                      0x0000000000800000ULL
#define CE_POLICY_MODE9                      0x0000000001000000ULL
#define CE_POLICY_MODE10                     0x0000000002000000ULL

/** Asset policies specialized per symmetric cipher algorithm */
#define CE_POLICY_AES_MODE_ECB               (CE_POLICY_ALGO_CIPHER_AES|CE_POLICY_MODE1)
#define CE_POLICY_AES_MODE_CBC               (CE_POLICY_ALGO_CIPHER_AES|CE_POLICY_MODE2)
#define CE_POLICY_AES_MODE_CTR               (CE_POLICY_ALGO_CIPHER_AES|CE_POLICY_MODE4)
#define CE_POLICY_AES_MODE_CTR32             (CE_POLICY_ALGO_CIPHER_AES|CE_POLICY_MODE4)
#define CE_POLICY_AES_MODE_ICM               (CE_POLICY_ALGO_CIPHER_AES|CE_POLICY_MODE5)
#define CE_POLICY_AES_MODE_CCM               (CE_POLICY_ALGO_CIPHER_AES|CE_POLICY_MODE7|CE_POLICY_CMAC)
#define CE_POLICY_AES_MODE_F8                (CE_POLICY_ALGO_CIPHER_AES|CE_POLICY_MODE8)
#define CE_POLICY_AES_MODE_XTS               (CE_POLICY_ALGO_CIPHER_AES|CE_POLICY_MODE9)
#define CE_POLICY_AES_MODE_GCM               (CE_POLICY_ALGO_CIPHER_AES|CE_POLICY_MODE10)

#define CE_POLICY_3DES_MODE_ECB              (CE_POLICY_ALGO_CIPHER_TRIPLE_DES|CE_POLICY_MODE1)
#define CE_POLICY_3DES_MODE_CBC              (CE_POLICY_ALGO_CIPHER_TRIPLE_DES|CE_POLICY_MODE2)

#define CE_POLICY_CHACHA20_ENCRYPT           (CE_POLICY_ALGO_CIPHER_CHACHA20)
#define CE_POLICY_CHACHA20_AEAD              (CE_POLICY_ALGO_CIPHER_CHACHA20|CE_POLICY_POLY1305)

#define CE_POLICY_SM4_MODE_ECB               (CE_POLICY_ALGO_CIPHER_SM4|CE_POLICY_MODE1)
#define CE_POLICY_SM4_MODE_CBC               (CE_POLICY_ALGO_CIPHER_SM4|CE_POLICY_MODE2)
#define CE_POLICY_SM4_MODE_CTR               (CE_POLICY_ALGO_CIPHER_SM4|CE_POLICY_MODE4)

#define CE_POLICY_ARIA_MODE_ECB              (CE_POLICY_ALGO_CIPHER_ARIA|CE_POLICY_MODE1)
#define CE_POLICY_ARIA_MODE_CBC              (CE_POLICY_ALGO_CIPHER_ARIA|CE_POLICY_MODE2)
#define CE_POLICY_ARIA_MODE_CTR              (CE_POLICY_ALGO_CIPHER_ARIA|CE_POLICY_MODE4)
#define CE_POLICY_ARIA_MODE_CTR32            (CE_POLICY_ALGO_CIPHER_ARIA|CE_POLICY_MODE4)
#define CE_POLICY_ARIA_MODE_ICM              (CE_POLICY_ALGO_CIPHER_ARIA|CE_POLICY_MODE5)
#define CE_POLICY_ARIA_MODE_CCM              (CE_POLICY_ALGO_CIPHER_ARIA|CE_POLICY_MODE7|CE_POLICY_CMAC)
#define CE_POLICY_ARIA_MODE_GCM              (CE_POLICY_ALGO_CIPHER_ARIA|CE_POLICY_MODE10)

/** Asset policies related to Algorithm/cipher/MAC operations */
#define CE_POLICY_MAC_GENERATE               0x0000000004000000ULL
#define CE_POLICY_MAC_VERIFY                 0x0000000008000000ULL
#define CE_POLICY_ENCRYPT                    0x0000000010000000ULL
#define CE_POLICY_DECRYPT                    0x0000000020000000ULL

/** Asset policies related to temporary values
 *  Note that the CE_POLICY_TEMP_MAC should be used for intermediate
 *  hash digest as well. */
#define CE_POLICY_TEMP_IV                    0x0001000000000000ULL
#define CE_POLICY_TEMP_COUNTER               0x0002000000000000ULL
#define CE_POLICY_TEMP_MAC                   0x0004000000000000ULL
#define CE_POLICY_TEMP_AUTH_STATE            0x0010000000000000ULL

/** Asset policy related to monotonic counter */
#define CE_POLICY_MONOTONIC                  0x0000000100000000ULL

/** Asset policies related to key derive functionality */
#define CE_POLICY_TRUSTED_ROOT_KEY           0x0000000200000000ULL
#define CE_POLICY_TRUSTED_KEY_DERIVE         0x0000000400000000ULL
#define CE_POLICY_KEY_DERIVE                 0x0000000800000000ULL

/** Asset policies related to AES key wrap functionality\n
 *  Note: Must be combined with operations bits */
#define CE_POLICY_TRUSTED_WRAP               0x0000001000000000ULL
#define CE_POLICY_AES_WRAP                   0x0000002000000000ULL

/** Asset policies related to PK operations */
#define CE_POLICY_PUBLIC_KEY                 0x0000000080000000ULL
#define CE_POLICY_PK_RSA_OAEP_WRAP           0x0000004000000000ULL
#define CE_POLICY_PK_RSA_PKCS1_WRAP          0x0000010000000000ULL
#define CE_POLICY_PK_RSA_PKCS1_SIGN          0x0000020000000000ULL
#define CE_POLICY_PK_RSA_PSS_SIGN            0x0000040000000000ULL
#define CE_POLICY_PK_DSA_SIGN                0x0000080000000000ULL
#define CE_POLICY_PK_ECC_ECDSA_SIGN          0x0000100000000000ULL
#define CE_POLICY_PK_SM2_SIGN                0x0000180000000000ULL
#define CE_POLICY_PK_DH_KEY                  0x0000200000000000ULL
#define CE_POLICY_PK_ECDH_KEY                0x0000400000000000ULL
#define CE_POLICY_PUBLIC_KEY_PARAM           0x0000800000000000ULL

#define CE_POLICY_PK_ECC_ELGAMAL_ENC         (CE_POLICY_PK_ECC_ECDSA_SIGN|CE_POLICY_PK_ECDH_KEY)

/** Asset policies related to Authentication */
#define CE_POLICY_EMMC_AUTH_KEY              0x0400000000000000ULL
#define CE_POLICY_AUTH_KEY                   0x8000000000000000ULL

/** Asset policies related to the domain */
#define CE_POLICY_SOURCE_NON_SECURE          0x0100000000000000ULL
#define CE_POLICY_CROSS_DOMAIN               0x0200000000000000ULL

/** Asset policies related to general purpose data that can or must be used
 *  in an operation */
#define CE_POLICY_PRIVATE_DATA               0x0800000000000000ULL
#define CE_POLICY_PUBLIC_DATA                0x1000000000000000ULL

/** Asset policies related to export functionality */
#define CE_POLICY_EXPORT                     0x2000000000000000ULL
#define CE_POLICY_TRUSTED_EXPORT             0x4000000000000000ULL

#define HSM_RANDOM_MAX_BLK_SIZE             (0xFFFFU)
/** @brief  HSM returned Status.*/
typedef uint8  Hsm_StatusType;
#define HSM_HOST_E_OK                      ((uint8)0x00u)
#define HSM_HOST_E_INVALID_TOKEN           ((uint8)0x01u)
#define HSM_HOST_E_INVALID_PARAMETER       ((uint8)0x02u)
#define HSM_HOST_E_INVALID_KEY_SIZE        ((uint8)0x03u)
#define HSM_HOST_E_INVALID_LENGTH          ((uint8)0x04u)
#define HSM_HOST_E_INVALID_LOCATION        ((uint8)0x05u)
#define HSM_HOST_E_CLOCK_ERROR             ((uint8)0x06u)
#define HSM_HOST_E_ACCESS_ERROR            ((uint8)0x07u)
#define HSM_HOST_E_UNWRAP_ERROR            ((uint8)0x0Au)
#define HSM_HOST_E_DATA_OVERRUN            ((uint8)0x0Bu)
#define HSM_HOST_E_ASSET_CHECKSUM          ((uint8)0x0Cu)
#define HSM_HOST_E_INVAILID_ASSET          ((uint8)0x0Du)
#define HSM_HOST_E_FULL_OVERFLOW           ((uint8)0x0Eu)
#define HSM_HOST_E_VERIFY_FAIL             ((uint8)0x12u)
#define HSM_HOST_E_ERROR                   ((uint8)0xffu)

/** Cipher algorithm */
typedef enum {
    CRYPTO_HSM_ALGO_HASH_SHA1    = 0,          // SHA-1
    CRYPTO_HSM_ALGO_HASH_SHA224  = 1,          // SHA-224
    CRYPTO_HSM_ALGO_HASH_SHA256  = 2,          // SHA-256
    CRYPTO_HSM_ALGO_HASH_SHA384  = 3,          // SHA-384
    CRYPTO_HSM_ALGO_HASH_SHA512  = 4,          // SHA-512
    CRYPTO_HSM_ALGO_MAC_HMAC_SHA1 = 5,         // HMAC-SHA-1
    CRYPTO_HSM_ALGO_MAC_HMAC_SHA224 = 6,       // HMAC-SHA-224
    CRYPTO_HSM_ALGO_MAC_HMAC_SHA256 = 7,       // HMAC-SHA-256
    CRYPTO_HSM_ALGO_MAC_HMAC_SHA384 = 8,       // HMAC-SHA-384
    CRYPTO_HSM_ALGO_MAC_HMAC_SHA512 = 9,       // HMAC-SHA-512
    CRYPTO_HSM_ALGO_MAC_AES_CMAC = 10,         // AES-CMAC
    CRYPTO_HSM_ALGO_MAC_AES_CBC_MAC = 11,      // AES-CBC-MAC
    CRYPTO_HSM_ALGO_CIPHER_AES = 12,           // AES
    CRYPTO_HSM_ALGO_CIPHER_DES = 13,           // DES
    CRYPTO_HSM_ALGO_CIPHER_SM4 = 14,           // SM4
    CRYPTO_HSM_ALGO_HASH_SM3 = 15,             // SM3
    CRYPTO_HSM_ALGO_MAC_HMAC_SM3 = 16,         // HMAC-SM3
    CRYPTO_HSM_ALG_INVALID,
} CRYPTO_HSM_ALGO_E;

typedef enum {
    // (Block)Cipher modes
    CRYPTO_HSM_MODE_CIPHER_ECB = 0,        // ECB
    CRYPTO_HSM_MODE_CIPHER_CBC,            // CBC
    CRYPTO_HSM_MODE_CIPHER_CTR,            // CTR
    CRYPTO_HSM_MODE_CIPHER_ICM,            // ICM
    CRYPTO_HSM_MODE_CIPHER_F8,             // F8
    CRYPTO_HSM_MODE_CIPHER_CCM,            // CCM
    CRYPTO_HSM_MODE_CIPHER_XTS,            // XTS
    CRYPTO_HSM_MODE_CIPHER_GCM,            // GCM
    CRYPTO_HSM_MODE_CIPHER_MAX,            // must be last
} CRYPTO_HSM_MODE_E;

typedef struct {
    CRYPTO_HSM_ALGO_E alg;        /**< Cipher algorithm */
    CRYPTO_HSM_MODE_E workMode;   /**< Operating mode */
    uint32 keyID;            /**< Key Asset ID */
    uint32 keySize;                /**< Key size */
    uint8 *pIV;                /**< Initialization vector (IV) */
} CRYPTO_HSM_ENCRYPT_CTRL_S;

typedef struct {
    CRYPTO_HSM_ALGO_E alg;        /**< Cipher algorithm */
    CRYPTO_HSM_MODE_E workMode;   /**< Operating mode */
    uint32 keyID;            /**< Key Asset ID */
    uint32 keySize;                /**< Key size */
    uint8 pNonce[16];
    uint32 NonceSize;
    const uint8 *pAssociatedData;
    uint32 AssociatedDataLength;
} CRYPTO_HSM_AEAD_CTRL_S;

typedef enum {
    CRYPTO_HSM_RSA_RSASSA_PKCS1_V15 = 0x0,
    CRYPTO_HSM_RSA_RSASSA_PSS,
    CRYPTO_HSM_RSA_RSAES_OAEP,
    CRYPTO_HSM_RSA_RSAES_PKCS1_V15,
    CRYPTO_HSM_RSA_SCHEME_INVALID,
} CRYPTO_HSM_RSA_SCHEME_E;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#define CRYPTO_START_SEC_VAR_INIT_BOOLEAN
/**
* @violates @ref Crypto_HsmHost_h_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* @violates @ref Crypto_HsmHost_h_REF_2 , Repeated include file MemMap.h
*/
#include "Crypto_MemMap.h"
extern boolean Crypto_Hsm_bCommandInProgressIsAJob;
extern boolean Crypto_Hsm_bCommandInProgress;
extern boolean Crypto_Hsm_bAsyncCommandSubmitted;
#define CRYPTO_STOP_SEC_VAR_INIT_BOOLEAN
/**
* @violates @ref Crypto_HsmHost_h_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* @violates @ref Crypto_HsmHost_h_REF_2 , Repeated include file MemMap.h
*/
#include "Crypto_MemMap.h"

#define CRYPTO_START_SEC_VAR_NO_INIT_32
/**
* @violates @ref Crypto_HsmHost_h_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* @violates @ref Crypto_HsmHost_h_REF_2 , Repeated include file MemMap.h
*/
#include "Crypto_MemMap.h"
extern uint32 Crypto_Hsm_MacTempAssetID;
#define CRYPTO_STOP_SEC_VAR_NO_INIT_32
/**
* @violates @ref Crypto_HsmHost_h_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* @violates @ref Crypto_HsmHost_h_REF_2 , Repeated include file MemMap.h
*/
#include "Crypto_MemMap.h"
#define CRYPTO_START_SEC_VAR_NO_INIT_8
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"
extern uint8 Crypto_Hsm_HashDigest[64];
#define CRYPTO_STOP_SEC_VAR_NO_INIT_8
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

#define CRYPTO_START_SEC_VAR_INIT_8
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"
extern uint8 Crypto_Hsm_RsaOutputData[388];
extern uint8 Crypto_Hsm_SecureBuffer[4096];
#define CRYPTO_STOP_SEC_VAR_INIT_8
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"
/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define CRYPTO_START_SEC_CODE
/**
* @violates @ref Crypto_HsmHost_h_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* @violates @ref Crypto_HsmHost_h_REF_2 , Repeated include file MemMap.h
*/
#include "Crypto_MemMap.h"
Std_ReturnType Crypto_HsmInit(void);
Std_ReturnType Crypto_HsmDeInit(void);
Std_ReturnType Crypto_HsmMailboxCanReadToken(const uint8 u8HsmMailboxNr);
Std_ReturnType Crypto_HsmMailboxReadToken(uint32 *pResultToken, const uint8 u8HsmMailboxNr);
Std_ReturnType Crypto_HsmPhysicalTokenExchange(uint32 *pCommandToken, uint32 *pResultToken, const uint8 u8HsmMailboxNr, boolean bIsSync);
boolean Crypto_Hsm_Host_IsBusy(void);
Std_ReturnType Crypto_Hsm_Host_GetResultToken(uint32 *pResultToken);
Hsm_StatusType Crypto_Hsm_Host_AssetSearch(uint32 u32AssetNumber, uint32* pAssetID);
Hsm_StatusType Crypto_Hsm_Host_AssetFree(uint32 u32AssetId);
Hsm_StatusType Crypto_Hsm_Host_SheStorageMacKeyDerive(uint32 *pAssetID);
Hsm_StatusType Crypto_Hsm_Host_ProvisionRandomRootKey(void);
Hsm_StatusType Crypto_Hsm_Host_TrngConfig(uint8 u8AutoSeed, uint16 u16SampleCycles, uint8 u8SampleDiv, uint8 u8NoiseBlocks, boolean fReseed);
Hsm_StatusType Crypto_Hsm_Host_AesWrap(const uint8 *pSrcKey, uint32 u32KeySize, uint8 *pDstKey, uint32 *pOutputKeySize, boolean Wrap);
Hsm_StatusType Crypto_Hsm_Host_WrapKeyLoad(uint64 u64AssetPolicy, uint32 u32KeySize, uint8 *pWrapedKey, uint32 u32WrapedKeySize, uint32 *pKeyID);
Hsm_StatusType Crypto_Hsm_Host_Hash(CRYPTO_HSM_ALGO_E AlgoType, const uint8 *pInputData, uint32 u32InPutLen, uint8 *pOutPutHash, boolean bIsSync);
Hsm_StatusType Crypto_Hsm_Host_HMacGenerate(CRYPTO_HSM_ALGO_E AlgoType, uint32 u32KeyID, const uint8 *pInputData, uint32 u32InPutLen, uint8 *pOutPutMac, boolean bIsSync);
Hsm_StatusType Crypto_Hsm_Host_HMacVerify(CRYPTO_HSM_ALGO_E AlgoType, uint32 u32KeyID, const uint8 *pInputData, uint32 u32InPutLen, const uint8 *pInPutMac, boolean bIsSync);
Hsm_StatusType Crypto_Hsm_Host_CMacGenerate(CRYPTO_HSM_ALGO_E AlgoType, uint32 u32KeyID, uint8 *pInputData, uint32 u32InPutLen, uint8 *pOutPutMac, boolean bIsSync);
Hsm_StatusType Crypto_Hsm_Host_CMacVerify(CRYPTO_HSM_ALGO_E AlgoType, uint32 u32KeyID, uint8 *pInputData, uint32 u32InPutLen, const uint8 *pInPutMac, boolean bIsSync);
Hsm_StatusType Crypto_Hsm_Host_Encrypt(CRYPTO_HSM_ENCRYPT_CTRL_S *pCryptoCtrl, const uint8 *pInputData, uint32 u32InPutLen, uint8 *pOutPutData, boolean bIsEncrypt, boolean bIsSync);
Hsm_StatusType Crypto_Hsm_Host_AEAD_Encrypt(CRYPTO_HSM_AEAD_CTRL_S *pCryptoCtrl, const uint8 *pInputData, uint32 u32InPutLen, uint8 *pOutPutData, uint8 *pTagData, uint32 u32TagLen, boolean bIsEncrypt, boolean bIsSync);
Hsm_StatusType Crypto_Hsm_Host_RSA_SignVerify(uint32 u32KeyID, uint32 u32ModulusSizeBits, CRYPTO_HSM_RSA_SCHEME_E scheme, const uint8 *pDigestData, uint32 u32DigestLen, uint8 *pSignData, uint32 u32SignLen, boolean bIsSign, boolean bIsSync);
void Crypto_Hsm_Host_BigIntFromHW(uint8 *const Blob_p, uint8 *const Data_p);
Hsm_StatusType Crypto_Hsm_Host_GetRandomNumber(uint32 *pRandomNumber, uint32 u32Size, boolean bIsSync);
Hsm_StatusType Crypto_Hsm_Host_KeyLoad(uint64 u64AssetPolicy, uint8 *pKey, uint32 u32KeySize, uint32 *pKeyID);
Hsm_StatusType Crypto_Hsm_Host_KeyDerive(uint64 u64AssetPolicy, uint32 u32KeySize, uint32 u32PasswdKeyID, uint8 *pSalt, uint32 u32SaltSize, uint32 *pKeyID);
Hsm_StatusType Crypto_Hsm_Host_HashStart(CRYPTO_HSM_ALGO_E AlgoType, const uint8 *pInputData, uint32 u32InPutLen, boolean bIsSync);
Hsm_StatusType Crypto_Hsm_Host_HashUpdate(CRYPTO_HSM_ALGO_E AlgoType, const uint8 *pInputData, uint32 u32InPutLen, boolean bIsSync);
Hsm_StatusType Crypto_Hsm_Host_HashFinal(CRYPTO_HSM_ALGO_E AlgoType, const uint8 *pInputData, uint32 u32InPutLen, uint8 *pOutPutHash, boolean bIsSync);
Hsm_StatusType Crypto_Hsm_Host_MacStart(CRYPTO_HSM_ALGO_E AlgoType, uint32 u32KeyID, const uint8 *pInputData, uint32 u32InPutLen, boolean bIsSync);
Hsm_StatusType Crypto_Hsm_Host_MacUpdate(CRYPTO_HSM_ALGO_E AlgoType, uint32 u32KeyID, const uint8 *pInputData, uint32 u32InPutLen, boolean bIsSync);
Hsm_StatusType Crypto_Hsm_Host_MacFinal(CRYPTO_HSM_ALGO_E AlgoType, uint32 u32KeyID, const uint8 *pInputData, uint32 u32InPutLen, uint8 *pOutPutMac, boolean bIsVerify, boolean bIsSync);
Hsm_StatusType Crypto_Hsm_Host_OTPMonotonicCounterRead(uint32 *pCounterValue);
Hsm_StatusType Crypto_Hsm_Host_OTPMonotonicCounterIncrement(void);
#define CRYPTO_STOP_SEC_CODE
/**
* @violates @ref Crypto_HsmHost_h_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* @violates @ref Crypto_HsmHost_h_REF_2 , Repeated include file MemMap.h
*/
#include "Crypto_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_HSMHOST_H */

/** @} */
