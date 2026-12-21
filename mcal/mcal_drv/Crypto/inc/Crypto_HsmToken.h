/**
*   @file    Crypto_HsmToken.h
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

#ifndef CRYPTO_HSMTOKEN_H
#define CRYPTO_HSMTOKEN_H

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

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Crypto_HsmToken.h
*/
#define CRYPTO_HSMTOKEN_VENDOR_ID                       212
#define CRYPTO_HSMTOKEN_MODULE_ID                       114
#define CRYPTO_HSMTOKEN_AR_RELEASE_MAJOR_VERSION        4
#define CRYPTO_HSMTOKEN_AR_RELEASE_MINOR_VERSION        4
#define CRYPTO_HSMTOKEN_AR_RELEASE_REVISION_VERSION     0
#define CRYPTO_HSMTOKEN_SW_MAJOR_VERSION                1
#define CRYPTO_HSMTOKEN_SW_MINOR_VERSION                0
#define CRYPTO_HSMTOKEN_SW_PATCH_VERSION                6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
 /* Check if Crypto Hsm header file and Mcal header file are of the same AutoSar version */
 #if ((CRYPTO_HSMTOKEN_AR_RELEASE_MAJOR_VERSION != MCAL_AR_RELEASE_MAJOR_VERSION) || \
      (CRYPTO_HSMTOKEN_AR_RELEASE_MINOR_VERSION != MCAL_AR_RELEASE_MINOR_VERSION) \
     )
 #error "AutoSar Version Numbers of Crypto_HsmToken.h and Mcal.h are different"
 #endif
#endif
/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*=================================================================================================
*                                      DEFINES AND MACROS
=================================================================================================*/
#define HSMTOKEN_OPCODE_NOP                    0U
#define HSMTOKEN_OPCODE_ENCRYPTION             1U
#define HSMTOKEN_OPCODE_HASH                   2U
#define HSMTOKEN_OPCODE_MAC                    3U
#define HSMTOKEN_OPCODE_TRNG                   4U
#define HSMTOKEN_OPCODE_SPECIALFUNCTIONS       5U
#define HSMTOKEN_OPCODE_AESWRAP                6U
#define HSMTOKEN_OPCODE_ASSETMANAGEMENT        7U
#define HSMTOKEN_OPCODE_AUTH_UNLOCK            8U
#define HSMTOKEN_OPCODE_PUBLIC_KEY             9U
#define HSMTOKEN_OPCODE_EMMC                   10U
#define HSMTOKEN_OPCODE_EXT_SERVICE            11U
#define HSMTOKEN_OPCODE_RESERVED12             12U
#define HSMTOKEN_OPCODE_RESERVED13             13U
#define HSMTOKEN_OPCODE_SERVICE                14U
#define HSMTOKEN_OPCODE_SYSTEM                 15U

// Token sub codes
// TRNG operations
#define HSMTOKEN_SUBCODE_RANDOMNUMBER          0U
#define HSMTOKEN_SUBCODE_TRNGCONFIG            1U
#define HSMTOKEN_SUBCODE_VERIFYDRBG            2U
#define HSMTOKEN_SUBCODE_VERIFYNRBG            3U
// Asset Management operations
#define HSMTOKEN_SUBCODE_ASSETSEARCH           0U
#define HSMTOKEN_SUBCODE_ASSETCREATE           1U
#define HSMTOKEN_SUBCODE_ASSETLOAD             2U
#define HSMTOKEN_SUBCODE_ASSETDELETE           3U
#define HSMTOKEN_SUBCODE_PUBLICDATA            4U
#define HSMTOKEN_SUBCODE_MONOTONICREAD         5U
#define HSMTOKEN_SUBCODE_MONOTONICINCR         6U
#define HSMTOKEN_SUBCODE_OTPDATAWRITE          7U
#define HSMTOKEN_SUBCODE_SECURETIMER           8U
#define HSMTOKEN_SUBCODE_PROVISIONRANDOMHUK    9U
// KeyWrap and Encrypt vector operations
#define HSMTOKEN_SUBCODE_AESKEYWRAP            0U
#define HSMTOKEN_SUBCODE_ENCRYPTVECTOR         1U
// Special Functions operations
#define HSMTOKEN_SUBCODE_SF_MILENAGE           0U
#define HSMTOKEN_SUBCODE_SF_BLUETOOTH          1U
#define HSMTOKEN_SUBCODE_SF_COVERAGE           4U
// Authenticated Unlock operations
#define HSMTOKEN_SUBCODE_AUNLOCKSTART          0U
#define HSMTOKEN_SUBCODE_AUNLOCKVERIFY         1U
#define HSMTOKEN_SUBCODE_SETSECUREDEBUG        2U
// Public key operations
#define HSMTOKEN_SUBCODE_PK_NOASSETS           0U
#define HSMTOKEN_SUBCODE_PK_WITHASSETS         1U
// eMMC operations
#define HSMTOKEN_SUBCODE_EMMC_RDREQ            0U
#define HSMTOKEN_SUBCODE_EMMC_RDVER            1U
#define HSMTOKEN_SUBCODE_EMMC_RDWRCNTREQ       2U
#define HSMTOKEN_SUBCODE_EMMC_RDWRCNTVER       3U
#define HSMTOKEN_SUBCODE_EMMC_WRREQ            4U
#define HSMTOKEN_SUBCODE_EMMC_WRVER            5U
// Service operations
#define HSMTOKEN_SUBCODE_REGISTERREAD          0U
#define HSMTOKEN_SUBCODE_REGISTERWRITE         1U
#define HSMTOKEN_SUBCODE_CLOCKSWITCH           2U
#define HSMTOKEN_SUBCODE_ZEROOUTMAILBOX        3U
#define HSMTOKEN_SUBCODE_SELECTOTPZERO         4U
#define HSMTOKEN_SUBCODE_ZEROIZEOTP            5U
// System operations
#define HSMTOKEN_SUBCODE_SYSTEMINFO            0U
#define HSMTOKEN_SUBCODE_SELFTEST              1U
#define HSMTOKEN_SUBCODE_RESET                 2U
#define HSMTOKEN_SUBCODE_DEFINEUSERS           3U
#define HSMTOKEN_SUBCODE_SLEEP                 4U
#define HSMTOKEN_SUBCODE_RESUMEFROMSLEEP       5U
#define HSMTOKEN_SUBCODE_HIBERNATION           6U
#define HSMTOKEN_SUBCODE_RESUMEFROMHIBERNATION 7U
#define HSMTOKEN_SUBCODE_SETTIME               8U

// Token/HW/Algorithm related limits
#define HSMTOKEN_DMA_MAXLENGTH           0x001FFFFF  // 2 MB - 1 bytes
#define HSMTOKEN_DMA_TOKENID_SIZE        4           // bytes
#define HSMTOKEN_DMA_ARC4_STATE_BUF_SIZE 256         // bytes

// DMA data block must be an integer multiple of a work block size (in bytes)
#define HSMTOKEN_DMA_ALGO_BLOCKSIZE_HASH 64
#define HSMTOKEN_DMA_ALGO_BLOCKSIZE_AES  16
#define HSMTOKEN_DMA_ALGO_BLOCKSIZE_DES  8
#define HSMTOKEN_DMA_ALGO_BLOCKSIZE_ARC4 4
#define HSMTOKEN_DMA_ALGO_BLOCKSIZE_NOP  4

#define HSMTOKEN_PKASSET_RSA_PKCS1V1_5_SIGN 8
#define HSMTOKEN_PKASSET_RSA_PKCS1V1_5_VERIFY 9
#define HSMTOKEN_PKASSET_RSA_PSS_SIGN 0xc
#define HSMTOKEN_PKASSET_RSA_PSS_VERIFY 0xd
#define HSMTOKEN_PKASSET_ECDSA_SIGN 0x6
#define HSMTOKEN_PKASSET_ECDSA_VERIFY 0x7
#define HSMTOKEN_PKASSET_SM2_SIGN 0x32
#define HSMTOKEN_PKASSET_SM2_VERIFY 0x33

#define MASK_1_BIT      (BIT_1 - 1U)
#define MASK_2_BITS     (BIT_2 - 1U)
#define MASK_3_BITS     (BIT_3 - 1U)
#define MASK_4_BITS     (BIT_4 - 1U)
#define MASK_5_BITS     (BIT_5 - 1U)
#define MASK_6_BITS     (BIT_6 - 1U)
#define MASK_7_BITS     (BIT_7 - 1U)
#define MASK_8_BITS     (BIT_8 - 1U)
#define MASK_9_BITS     (BIT_9 - 1U)
#define MASK_10_BITS    (BIT_10 - 1U)
#define MASK_11_BITS    (BIT_11 - 1U)
#define MASK_12_BITS    (BIT_12 - 1U)
#define MASK_13_BITS    (BIT_13 - 1U)
#define MASK_14_BITS    (BIT_14 - 1U)
#define MASK_15_BITS    (BIT_15 - 1U)
#define MASK_16_BITS    (BIT_16 - 1U)
#define MASK_17_BITS    (BIT_17 - 1U)
#define MASK_18_BITS    (BIT_18 - 1U)
#define MASK_19_BITS    (BIT_19 - 1U)
#define MASK_20_BITS    (BIT_20 - 1U)
#define MASK_21_BITS    (BIT_21 - 1U)
#define MASK_22_BITS    (BIT_22 - 1U)
#define MASK_23_BITS    (BIT_23 - 1U)
#define MASK_24_BITS    (BIT_24 - 1U)
#define MASK_25_BITS    (BIT_25 - 1U)
#define MASK_26_BITS    (BIT_26 - 1U)
#define MASK_27_BITS    (BIT_27 - 1U)
#define MASK_28_BITS    (BIT_28 - 1U)
#define MASK_29_BITS    (BIT_29 - 1U)
#define MASK_30_BITS    (BIT_30 - 1U)
#define MASK_31_BITS    (BIT_31 - 1U)

#define BIT_0   0x00000001U
#define BIT_1   0x00000002U
#define BIT_2   0x00000004U
#define BIT_3   0x00000008U
#define BIT_4   0x00000010U
#define BIT_5   0x00000020U
#define BIT_6   0x00000040U
#define BIT_7   0x00000080U
#define BIT_8   0x00000100U
#define BIT_9   0x00000200U
#define BIT_10  0x00000400U
#define BIT_11  0x00000800U
#define BIT_12  0x00001000U
#define BIT_13  0x00002000U
#define BIT_14  0x00004000U
#define BIT_15  0x00008000U
#define BIT_16  0x00010000U
#define BIT_17  0x00020000U
#define BIT_18  0x00040000U
#define BIT_19  0x00080000U
#define BIT_20  0x00100000U
#define BIT_21  0x00200000U
#define BIT_22  0x00400000U
#define BIT_23  0x00800000U
#define BIT_24  0x01000000U
#define BIT_25  0x02000000U
#define BIT_26  0x04000000U
#define BIT_27  0x08000000U
#define BIT_28  0x10000000U
#define BIT_29  0x20000000U
#define BIT_30  0x40000000U
#define BIT_31  0x80000000U

#define HSMTOKEN_COMMAND_WORDS   64
#define HSMTOKEN_RESULT_WORDS    64U
/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
typedef enum
{
    HSMTOKEN_CRYPTO_ALGO_AES      = 0,
    HSMTOKEN_CRYPTO_ALGO_DES      = 1,
    HSMTOKEN_CRYPTO_ALGO_3DES     = 2,
    HSMTOKEN_CRYPTO_ALGO_CHACHA20 = 7,
    HSMTOKEN_CRYPTO_ALGO_SM4      = 8,
    HSMTOKEN_CRYPTO_ALGO_ARIA     = 9,
}HSM_TOKEN_CRYPTO_ALGO_E;

typedef enum
{
	TOKEN_MODE_CIPHER_ECB = 0,
	TOKEN_MODE_CIPHER_CBC,
	TOKEN_MODE_CIPHER_CTR,
	TOKEN_MODE_CIPHER_ICM,
	TOKEN_MODE_CIPHER_F8,
	TOKEN_MODE_CIPHER_CCM,
	TOKEN_MODE_CIPHER_XTS,
	TOKEN_MODE_CIPHER_GCM,
	TOKEN_MODE_CIPHER_CHACHA20_ENC = 0,
	TOKEN_MODE_CIPHER_CHACHA20_AEAD,
} AX_CIPHER_TokenModeCipher;
enum
{
    HSMTOKEN_HASH_ALGORITHM_SHA1 = 1,
    HSMTOKEN_HASH_ALGORITHM_SHA224,
    HSMTOKEN_HASH_ALGORITHM_SHA256,
    HSMTOKEN_HASH_ALGORITHM_SHA384,
    HSMTOKEN_HASH_ALGORITHM_SHA512,
    HSMTOKEN_HASH_ALGORITHM_SM3,
};
enum
{
    HSMTOKEN_MAC_ALGORITHM_HMAC_SHA1 = 1,
    HSMTOKEN_MAC_ALGORITHM_HMAC_SHA224,
    HSMTOKEN_MAC_ALGORITHM_HMAC_SHA256,
    HSMTOKEN_MAC_ALGORITHM_HMAC_SHA384,
    HSMTOKEN_MAC_ALGORITHM_HMAC_SHA512,
    HSMTOKEN_MAC_ALGORITHM_HMAC_SM3,
    HSMTOKEN_MAC_ALGORITHM_AES_CMAC = 8,
    HSMTOKEN_MAC_ALGORITHM_AES_CBC_MAC,
};

typedef struct
{
    uint32 W[HSMTOKEN_COMMAND_WORDS];
} HsmToken_Command_t;
typedef struct
{
    uint32 W[HSMTOKEN_RESULT_WORDS];
} HsmToken_Result_t;
/*==================================================================================================
*                                   LOCAL FUNCTION
==================================================================================================*/
static void HsmToken_Command_WriteByteArray(
        HsmToken_Command_t * const CommandToken,
        uint32 StartWord,
        const uint8 * Data,
        const uint32 DataLenInBytes)
{
    const uint8 * const Stop = Data + DataLenInBytes;

    if (CommandToken == 0 || Data == 0)
    {
        return;
    }
    while (Data < Stop)
    {
        uint32 W;
        if (StartWord >= HSMTOKEN_RESULT_WORDS)
        {
            return;
        }
        // LSB-first
        W = (uint32)(*Data++);
        if (Data < Stop)
        {
            W |= (uint32)((uint32)(*Data++) << 8);
            if (Data < Stop)
            {
                W |= (uint32)((uint32)(*Data++) << 16);
                if (Data < Stop)
                {
                    W |= (uint32)((uint32)(*Data++) << 24);
                }
            }
        }
        // Write word
        CommandToken->W[StartWord++] = W;
    }
}
static void
HsmToken_Result_ReadByteArray(
        const HsmToken_Result_t * const ResultToken_p,
        uint32 StartWord,
        uint32 DestLenOutBytes,
        uint8 * Dest)
{
    uint8 * const Stop = Dest + DestLenOutBytes;

    if (ResultToken_p == 0 || Dest == 0)
    {
        return;
    }
    while (Dest < Stop)
    {
        uint32 W;

        if (StartWord >= HSMTOKEN_RESULT_WORDS)
        {
            return;
        }
        // Read word
        W = ResultToken_p->W[StartWord++];

        // LSB-first
        *Dest++ = (uint8)W;
        if (Dest < Stop)
        {
            W >>= 8;
            *Dest++ = (uint8)W;
            if (NULL_PTR != Dest)
            {
                W >>= 8;
                *Dest++ = (uint8)W;
                if (Dest < Stop)
                {
                    W >>= 8;
                    *Dest++ = (uint8)W;
                }
            }
        }
    }
}

static inline void HsmToken_Command_Crypto_Operation(
        HsmToken_Command_t * const CommandToken,
        const uint8 Algorithm,
        const uint8 Mode,
        const boolean fEncrypt,
        const uint32 DataLengthInBytes)
{
    CommandToken->W[0] = ((uint32)HSMTOKEN_OPCODE_ENCRYPTION << 24);
    CommandToken->W[2] = DataLengthInBytes;

    // Algorithm, Mode and direction
    CommandToken->W[11] = (uint32)((MASK_4_BITS & Algorithm) + ((MASK_4_BITS & Mode) << 4));
    if (fEncrypt == TRUE)
    {
        CommandToken->W[11] |= BIT_15;
    }
}
static inline void HsmToken_Command_Crypto_SetDataAddresses(
        HsmToken_Command_t * const CommandToken,
        const uint32 InputDataAddress,
        const uint32 InputDataLengthInBytes,
        const uint32 OutputDataAddress,
        const uint32 OutputDataLengthInBytes)
{
    uint64 PhyAddr;

    PhyAddr = Mcal_Virt2PhyAddr(InputDataAddress);
    CommandToken->W[3] = (uint32)PhyAddr;
    CommandToken->W[4] = (uint32)(PhyAddr>>32);
    CommandToken->W[5] = InputDataLengthInBytes;
    PhyAddr = Mcal_Virt2PhyAddr(OutputDataAddress);
    CommandToken->W[6] = (uint32)PhyAddr;
    CommandToken->W[7] = (uint32)(PhyAddr>>32);
    CommandToken->W[8] = OutputDataLengthInBytes;
}
static inline void HsmToken_Command_Crypto_CopyKey(
        HsmToken_Command_t * const CommandToken,
        const uint8 * const Key_p,
        const uint32 KeyLengthInBytes)
{
    HsmToken_Command_WriteByteArray(CommandToken, 17, Key_p, KeyLengthInBytes);
}
static inline void HsmToken_Command_Crypto_SetKeyLength(
        HsmToken_Command_t * const CommandToken,
        const uint32 KeyLengthInBytes)
{
    uint32 CodedKeyLen = 0;
    // Coded key length only needed for AES and ARIA
    switch (KeyLengthInBytes)
    {
    case (128 / 8):
        CodedKeyLen = 1;
        break;

    case (192 / 8):
        CodedKeyLen = 2;
        break;

    case (256 / 8):
        CodedKeyLen = 3;
        break;

    default:
        CodedKeyLen = 0;
        break;
    }
    CommandToken->W[11] |= (CodedKeyLen << 16);
}
static inline void
HsmToken_Command_Crypto_CopyIV(
        HsmToken_Command_t * const CommandToken,
        const uint8 * const IV_p)
{
    HsmToken_Command_WriteByteArray(CommandToken, 13, IV_p, 16);
}

static inline void
HsmToken_Command_Crypto_GCM_CopyIV(
        HsmToken_Command_t * const CommandToken,
        const uint8 * const IV_p)
{
    HsmToken_Command_WriteByteArray(CommandToken, 13, IV_p, 12);
}

static inline void
HsmToken_Command_Crypto_SetGcmMode(
        HsmToken_Command_t * const CommandToken_p,
        const uint8 GCMMode)
{
    CommandToken_p->W[11] |= (uint32)((uint32)GCMMode << 13);
}

static inline void
HsmToken_Command_Crypto_CopyNonce(
        HsmToken_Command_t * const CommandToken_p,
        const uint8 * const Nonce_p,
        const uint32 NonceLengthInBytes)
{
    CommandToken_p->W[11] |= ((MASK_4_BITS & NonceLengthInBytes) << 20);

    HsmToken_Command_WriteByteArray(CommandToken_p, 29,
                                       Nonce_p, NonceLengthInBytes);
}

static inline void
HsmToken_Command_Crypto_CopyTag(
        HsmToken_Command_t * const CommandToken_p,
        const uint8 * const Tag_p,
        const uint32 TagLengthInBytes)
{
    CommandToken_p->W[11] |= ((MASK_5_BITS & TagLengthInBytes) << 24);

    if ((CommandToken_p->W[11] & BIT_15) == 0U)
    {
        // Decrypt operation, so tag is input
        HsmToken_Command_WriteByteArray(CommandToken_p, 33,
                                           Tag_p, TagLengthInBytes);
    }
}

static inline void
HsmToken_Command_Crypto_SetTagLength(
        HsmToken_Command_t * const CommandToken_p,
        const uint32 TagLengthInBytes)
{
    CommandToken_p->W[11] |= ((MASK_5_BITS & TagLengthInBytes) << 24);
}

static inline void
HsmToken_Result_Crypto_CopyTag(
        const HsmToken_Result_t * const ResultToken_p,
        uint8 * Dest_p)
{
    HsmToken_Result_ReadByteArray(ResultToken_p, 6, 16, Dest_p);
}

static inline void
HsmToken_Command_Crypto_SetADAddress(
        HsmToken_Command_t * const CommandToken_p,
        const uint32 InputDataAddress,
        const uint16 DataLengthInBytes)
{
    uint64 PhyAddr;

    PhyAddr = Mcal_Virt2PhyAddr(InputDataAddress);
    CommandToken_p->W[9]  = (uint32)PhyAddr;
    CommandToken_p->W[10] = (uint32)(PhyAddr>>32);
    CommandToken_p->W[25] = DataLengthInBytes;
}

static inline void
HsmToken_Command_Hash(
        HsmToken_Command_t * const CommandToken,
        const uint8 HashAlgo,
        const boolean fInitWithDefault,
        const boolean fFinalize,
        const uint32 InputDataAddress,
        const uint32 InputDataLengthInBytes)
{
    uint64 PhyAddr;

    PhyAddr = Mcal_Virt2PhyAddr(InputDataAddress);
    CommandToken->W[0] = ((uint32)HSMTOKEN_OPCODE_HASH << 24);
    CommandToken->W[2] = InputDataLengthInBytes;
    CommandToken->W[3] = (uint32)PhyAddr;
    CommandToken->W[4] = (uint32)(PhyAddr>>32);
    CommandToken->W[5] = InputDataLengthInBytes;
    CommandToken->W[6] = ((uint32)MASK_4_BITS & HashAlgo);
    if (fInitWithDefault == FALSE)
    {
        CommandToken->W[6] |= BIT_4;
    }
    if (fFinalize == FALSE)
    {
        CommandToken->W[6] |= BIT_5;
    }
}

static inline void
HsmToken_Command_Hash_SetTempDigestASID(HsmToken_Command_t * const CommandToken, const uint32 AssetId)
{
    CommandToken->W[7] = AssetId;
}

static inline void
HsmToken_Command_Hash_SetTotalMessageLength(
        HsmToken_Command_t * const CommandToken,
        const uint32 TotalMessageLengthInBytes)
{
    CommandToken->W[24] = (uint32)TotalMessageLengthInBytes;
    CommandToken->W[25] = 0;
}


static inline void
HsmToken_Command_Hash_CopyDigest(
        HsmToken_Command_t * const CommandToken,
        const uint8 * const Digest_p,
        const uint32 DigestLenInBytes)
{
    HsmToken_Command_WriteByteArray(CommandToken, 8, Digest_p, DigestLenInBytes);
}


static inline void
HsmToken_Result_Hash_CopyDigest(
        HsmToken_Result_t * const ResultToken,
        const uint32 DigestLenInBytes,
        uint8 * Digest)
{
    HsmToken_Result_ReadByteArray(ResultToken, 2,
                                     DigestLenInBytes, Digest);
}

static inline void
HsmToken_Command_Mac(
        HsmToken_Command_t * const CommandToken,
        const uint8 MacAlgo,
        const boolean fInit,
        const boolean fFinalize,
        const uint32 InputDataAddress,
        const uint32 InputDataLengthInBytes)
{
    uint64 PhyAddr;

    PhyAddr = Mcal_Virt2PhyAddr(InputDataAddress);
    CommandToken->W[0] = ((uint32)HSMTOKEN_OPCODE_MAC << 24);
    CommandToken->W[2] = InputDataLengthInBytes;
    CommandToken->W[3] = (uint32)PhyAddr;
    CommandToken->W[4] = (uint32)(PhyAddr>>32);
    CommandToken->W[5] = (uint32)((InputDataLengthInBytes + 3U) & (uint32)~3U);
    CommandToken->W[6] = ((uint32)MASK_4_BITS & MacAlgo);
    if (fInit == FALSE)
    {
        CommandToken->W[6] |= BIT_4;
    }
    if (fFinalize == FALSE)
    {
        CommandToken->W[6] |= BIT_5;
    }
}
static inline void
HsmToken_Command_Mac_SetTotalMessageLength(
        HsmToken_Command_t * const CommandToken,
        const uint32 TotalMessageLengthInBytes)
{
    CommandToken->W[24] = (uint32)(TotalMessageLengthInBytes);
    CommandToken->W[25] = 0;
}
static inline void
HsmToken_Command_Mac_SetASLoadKey(
        HsmToken_Command_t * const CommandToken,
        const uint32 AssetId)
{
    CommandToken->W[6] |= BIT_8;
    CommandToken->W[28] = AssetId;
}
static inline void HsmToken_Command_Mac_SetASTempMAC(
        HsmToken_Command_t * const CommandToken, 
        const uint32 AssetId)
{
    CommandToken->W[7] = AssetId;
}
static inline void
HsmToken_Command_Mac_SetASLoadMAC(
        HsmToken_Command_t * const CommandToken,
        const uint32 AssetId)
{
    CommandToken->W[6] |= BIT_9;
    CommandToken->W[8] = AssetId;
}
static inline void
HsmToken_Command_Mac_CopyKey(
        HsmToken_Command_t * const CommandToken,
        const uint8 * const Key_p,
        const uint32 KeyLengthInBytes)
{
    CommandToken->W[6] |= ((MASK_8_BITS & KeyLengthInBytes) << 16);
    HsmToken_Command_WriteByteArray(CommandToken, 28, Key_p, KeyLengthInBytes);
}
static inline void
HsmToken_Command_Mac_CopyMAC(
        HsmToken_Command_t * const CommandToken,
        const uint8 * const MAC_p,
        const uint32 MACLenInBytes)
{
    HsmToken_Command_WriteByteArray(CommandToken, 8,
                                       MAC_p, MACLenInBytes);
}
static inline void
HsmToken_Result_Mac_CopyMAC(
        HsmToken_Result_t * const ResultToken_p,
        const uint32 MACLenInBytes,
        uint8 * MAC_p)
{
    HsmToken_Result_ReadByteArray(ResultToken_p, 2, MACLenInBytes, MAC_p);
}

static inline void
HsmToken_Command_RandomNumber_Generate(
        HsmToken_Command_t * const CommandToken,
        const uint16 NumberLengthInBytes,
        const uint32 OutputDataAddress)
{
    uint64 PhyAddr;

    PhyAddr = Mcal_Virt2PhyAddr(OutputDataAddress);
    CommandToken->W[0] = ((uint32)HSMTOKEN_OPCODE_TRNG << 24) |
                           ((uint32)HSMTOKEN_SUBCODE_RANDOMNUMBER << 28);
    CommandToken->W[2] = NumberLengthInBytes;
    CommandToken->W[3] = (uint32)PhyAddr;
    CommandToken->W[4] = (uint32)(PhyAddr>>32);
}
static inline void
HsmToken_Command_TRNG_Configure(
        HsmToken_Command_t * const CommandToken,
        const uint8  AutoSeed,
        const uint16 SampleCycles,
        const uint8  SampleDiv,
        const uint8  NoiseBlocks)
{
    CommandToken->W[0] = ((uint32)HSMTOKEN_OPCODE_TRNG << 24) |
                           ((uint32)HSMTOKEN_SUBCODE_TRNGCONFIG << 28);
    CommandToken->W[2] = (uint32)(((uint32)AutoSeed << 8) | BIT_0);
    CommandToken->W[3] = (uint32)(((uint32)SampleCycles << 16) |
                                      (((uint32)SampleDiv & 0x0FU) << 8) |
                                      (uint32)NoiseBlocks);
}
static inline void
HsmToken_Command_AssetCreate(
        HsmToken_Command_t * const CommandToken,
        const uint64 Policy,
        const uint32 LengthInBytes)
{
    CommandToken->W[0] = ((uint32)HSMTOKEN_OPCODE_ASSETMANAGEMENT << 24) |
                           ((uint32)HSMTOKEN_SUBCODE_ASSETCREATE << 28);
    CommandToken->W[2] = (uint32)(Policy & 0xffffffffU);
    CommandToken->W[3] = (uint32)(Policy >> 32);
    CommandToken->W[4] = (LengthInBytes & MASK_10_BITS) | BIT_28;
    CommandToken->W[5] = 0;
    CommandToken->W[6] = 0;
}
static inline void
HsmToken_Command_AssetDelete(
        HsmToken_Command_t * const CommandToken,
        const uint32 AssetId)
{
    CommandToken->W[0] = ((uint32)HSMTOKEN_OPCODE_ASSETMANAGEMENT << 24) |
                           ((uint32)HSMTOKEN_SUBCODE_ASSETDELETE << 28);
    CommandToken->W[2] = AssetId;
}
static inline void
HsmToken_Command_AssetLoad_Plaintext(
        HsmToken_Command_t * const CommandToken,
        const uint32 AssetId)
{
    CommandToken->W[0] = ((uint32)HSMTOKEN_OPCODE_ASSETMANAGEMENT << 24) |
                           ((uint32)HSMTOKEN_SUBCODE_ASSETLOAD << 28);
    CommandToken->W[2] = AssetId;
    CommandToken->W[3] = BIT_27;     // Plaintext
    CommandToken->W[4] = 0;
    CommandToken->W[5] = 0;
    CommandToken->W[6] = 0;
    CommandToken->W[7] = 0;
    CommandToken->W[8] = 0;
}
static inline void
HsmToken_Command_Pk_Asset_Command(
        HsmToken_Command_t * const CommandToken,
        const uint8 Command,
        const uint8 Nwords,
        const uint8 Mwords,
        const uint8 OtherLen,
        const uint32 KeyAssetId,
        const uint32 ParamAssetId,
        const uint32 IOAssetId,
        const uint32 InputDataAddress,
        const uint16 InputDataLengthInBytes,
        const uint32 OutputDataAddress,       // or Signature address
        const uint16 OutputDataLengthInBytes) // or Signature length
{
    uint64 PhyAddr;

    CommandToken->W[0]  = ((uint32)HSMTOKEN_OPCODE_PUBLIC_KEY << 24) |
                            ((uint32)HSMTOKEN_SUBCODE_PK_WITHASSETS << 28);
    CommandToken->W[2]  = (uint32)(Command | // PK operation to perform
                                       ((uint32)Nwords << 16) |
                                       ((uint32)Mwords << 24));
    CommandToken->W[3]  = (uint32)((uint32)OtherLen << 8);
    CommandToken->W[4]  = KeyAssetId; // asset containing x and y coordinates of pk
    CommandToken->W[5]  = ParamAssetId; // public key parameters:
                                          // p, a, b, n, base x, base y[, h]
    CommandToken->W[6]  = IOAssetId;
    CommandToken->W[7]  = (((uint32)MASK_12_BITS & OutputDataLengthInBytes) << 16 ) |
                             ((uint32)MASK_12_BITS & InputDataLengthInBytes);
    PhyAddr = Mcal_Virt2PhyAddr(InputDataAddress);
    CommandToken->W[8]  = (uint32)PhyAddr;
    CommandToken->W[9]  = (uint32)(PhyAddr>>32);
    PhyAddr = Mcal_Virt2PhyAddr(OutputDataAddress);
    CommandToken->W[10] = (uint32)PhyAddr;
    CommandToken->W[11] = (uint32)(PhyAddr>>32);
}
static inline void
HsmToken_Command_AssetLoad_SetInput(
        HsmToken_Command_t * const CommandToken,
        const uint32 DataAddress,
        const uint32 DataLengthInBytes)
{
    uint64 PhyAddr;

    PhyAddr = Mcal_Virt2PhyAddr(DataAddress);
    CommandToken->W[3] |= (DataLengthInBytes & MASK_10_BITS);
    CommandToken->W[4]  = (uint32)PhyAddr;
    CommandToken->W[5]  = (uint32)(PhyAddr>>32);
}
static inline void
HsmToken_Command_Pk_Asset_SetAdditionalLength(
        HsmToken_Command_t * const CommandToken,
        const uint64 AddLength)
{
    uint32 offset = ((CommandToken->W[3] & 0xFFU) + 3U) & (uint32)~3U;
    CommandToken->W[3] &= (uint32)~0xFFU;
    CommandToken->W[3] |= (offset + (2U * (uint32)sizeof(uint32)));
    CommandToken->W[12U + (offset / sizeof(uint32))] = (uint32)(AddLength);
    CommandToken->W[13U + (offset / sizeof(uint32))] = (uint32)(AddLength >> 32);
}

static inline void HsmToken_Command_Crypto_SetASLoadKey(
        HsmToken_Command_t * const CommandToken,
        const uint32 AssetId)
{
    CommandToken->W[11] |= BIT_8;
    CommandToken->W[17] = AssetId;
}

static inline void HsmToken_Command_Crypto_SetASLoadIV(
        HsmToken_Command_t * const CommandToken,
        const uint32 AssetId)
{
    CommandToken->W[11] |= BIT_9;
    CommandToken->W[13]  = AssetId;
}

static inline void HsmToken_Command_AssetLoad_Derive(
        HsmToken_Command_t * const CommandToken,
        const uint32 AssetId,
        const uint32 KdkAssetId,
        const boolean Counter,
        const boolean RFC5869)
{
    CommandToken->W[0] = ((uint32)HSMTOKEN_OPCODE_ASSETMANAGEMENT << 24) |
                           ((uint32)HSMTOKEN_SUBCODE_ASSETLOAD << 28);
    CommandToken->W[2] = AssetId;
    CommandToken->W[3] = BIT_24;      // Derive
    if (Counter == TRUE)
    {
        CommandToken->W[3] |= BIT_14; // Counter mode
    }
    if (RFC5869 == TRUE)
    {
        CommandToken->W[3] |= BIT_15; // RFC5869 method
    }
    CommandToken->W[4] = 0;
    CommandToken->W[5] = 0;
    CommandToken->W[6] = 0;
    CommandToken->W[7] = 0;
    CommandToken->W[8] = 0;
    CommandToken->W[9] = KdkAssetId;
}

static inline void HsmToken_Command_AssetLoad_SetAad(
        HsmToken_Command_t * const CommandToken,
        const uint8 * const AssociatedData_p,
        const uint32 AssociatedDataSizeInBytes)
{
    CommandToken->W[3] |= (AssociatedDataSizeInBytes << 16);

    HsmToken_Command_WriteByteArray(CommandToken, 10,
                                       AssociatedData_p,
                                       AssociatedDataSizeInBytes);
}

static inline void HsmToken_Command_AssetLoad_SetOutput(
        HsmToken_Command_t * const CommandToken,
        const uint32 DataAddress,
        const uint32 DataLengthInBytes)
{
    uint64 PhyAddr;

    PhyAddr = Mcal_Virt2PhyAddr(DataAddress);
    CommandToken->W[8] = (DataLengthInBytes & MASK_10_BITS);
    CommandToken->W[6] = (uint32)PhyAddr;
    CommandToken->W[7] = (uint32)(PhyAddr>>32);
}

static inline void HsmToken_Command_OTPDataWrite(HsmToken_Command_t * const CommandToken_p,
						    const uint16 AssetNumber,
						    const uint16 PolicyNumber,
						    const boolean fCRC,
						    const uint32 InputDataAddress,
						    const uint16 InputDataLengthInBytes, const uint8 * const AssociatedData_p, const uint32 AssociatedDataSizeInBytes)
{
    uint64 PhyAddr;

    PhyAddr = Mcal_Virt2PhyAddr(InputDataAddress);
	CommandToken_p->W[0] = ((uint32)HSMTOKEN_OPCODE_ASSETMANAGEMENT << 24) | ((uint32)HSMTOKEN_SUBCODE_OTPDATAWRITE << 28);
	CommandToken_p->W[2] = (AssetNumber & (uint32)MASK_5_BITS) | ((PolicyNumber & (uint32)MASK_5_BITS) << 16);
	if (fCRC == TRUE) {
		CommandToken_p->W[2] |= BIT_31;
	}
	CommandToken_p->W[3] = ((uint32)InputDataLengthInBytes & MASK_10_BITS) | ((AssociatedDataSizeInBytes & MASK_10_BITS) << 16);
	CommandToken_p->W[4] = (uint32)PhyAddr;
	CommandToken_p->W[5] = (uint32)(PhyAddr>>32);

	HsmToken_Command_WriteByteArray(CommandToken_p, 6, AssociatedData_p, AssociatedDataSizeInBytes);
}

static inline void
HsmToken_Command_ProvisionRandomHUK(HsmToken_Command_t * const CommandToken_p,
				       const uint16 AssetNumber,
				       const boolean f128bit,
				       const boolean fCRC,
				       const uint8 AutoSeed,
				       const uint16 SampleCycles,
				       const uint8 SampleDiv,
				       const uint8 NoiseBlocks,
				       const uint32 OutputDataAddress,
				       const uint16 OutputDataLengthInBytes, const uint8 * const AssociatedData_p, const uint32 AssociatedDataSizeInBytes)
{
    uint64 PhyAddr;

	CommandToken_p->W[0] = ((uint32)HSMTOKEN_OPCODE_ASSETMANAGEMENT << 24) | ((uint32)HSMTOKEN_SUBCODE_PROVISIONRANDOMHUK << 28);
	CommandToken_p->W[2] = ((uint32)AssetNumber & MASK_5_BITS) | (((uint32)AutoSeed & MASK_8_BITS) << 8);
	if (f128bit == TRUE) {
		CommandToken_p->W[2] |= BIT_16;
	} else {
		CommandToken_p->W[2] |= BIT_17;
	}
	if (fCRC == TRUE) {
		CommandToken_p->W[2] |= BIT_30;
	}
	CommandToken_p->W[3] = (uint32) (((uint32)NoiseBlocks) + (((uint32)SampleDiv & MASK_4_BITS) << 8) + ((uint32)SampleCycles << 16));
	if (OutputDataLengthInBytes != 0U) {
		CommandToken_p->W[2] |= BIT_31;
		CommandToken_p->W[4] = ((uint32)OutputDataLengthInBytes & MASK_10_BITS) | ((AssociatedDataSizeInBytes & MASK_8_BITS) << 16);
		PhyAddr = Mcal_Virt2PhyAddr(OutputDataAddress);
        CommandToken_p->W[5] = (uint32)PhyAddr;
		CommandToken_p->W[6] = (uint32)(PhyAddr>>32);

		HsmToken_Command_WriteByteArray(CommandToken_p, 7, AssociatedData_p, AssociatedDataSizeInBytes);
	}
}

static inline void HsmToken_Command_PublicData_Read(HsmToken_Command_t * const CommandToken_p, const uint32 AssetID, const uint32 DataAddress,
						       const uint32 DataLengthInBytes)
{
    uint64 PhyAddr;

	CommandToken_p->W[0] = ((uint32)HSMTOKEN_OPCODE_ASSETMANAGEMENT << 24) | ((uint32)HSMTOKEN_SUBCODE_PUBLICDATA << 28);
	CommandToken_p->W[2] = AssetID;
	CommandToken_p->W[3] = DataLengthInBytes;
    PhyAddr = Mcal_Virt2PhyAddr(DataAddress);
	CommandToken_p->W[4] = (uint32)PhyAddr;
	CommandToken_p->W[5] = (uint32)(PhyAddr>>32);
}

static inline void HsmToken_Command_AssetSearch(HsmToken_Command_t * const CommandToken_p, const uint32 AssetNumber)
{
	CommandToken_p->W[0] = ((uint32)HSMTOKEN_OPCODE_ASSETMANAGEMENT << 24) | ((uint32)HSMTOKEN_SUBCODE_ASSETSEARCH << 28);
	CommandToken_p->W[4] = (MASK_6_BITS & AssetNumber) << 16;
}

static inline void HsmToken_Command_Identity(HsmToken_Command_t * const CommandToken_p, uint32 Identity)
{
	CommandToken_p->W[1] = Identity;
}

static inline void HsmToken_Command_SystemReset(HsmToken_Command_t * const CommandToken_p)
{
	CommandToken_p->W[0] = ((uint32)HSMTOKEN_OPCODE_SYSTEM << 24) | ((uint32)HSMTOKEN_SUBCODE_RESET << 28);
}

static inline void HsmToken_Command_SystemSelfTest(HsmToken_Command_t * const CommandToken_p)
{
	CommandToken_p->W[0] = ((uint32)HSMTOKEN_OPCODE_SYSTEM << 24) |
						((uint32)HSMTOKEN_SUBCODE_SELFTEST << 28);
}

static inline void HsmToken_Command_SecureTimer(HsmToken_Command_t * const CommandToken_p, const uint32 AssetId, const int fSecond, const uint16 Operation)
{
	CommandToken_p->W[0] = ((uint32)HSMTOKEN_OPCODE_ASSETMANAGEMENT << 24) |
						((uint32)HSMTOKEN_SUBCODE_SECURETIMER << 28);
	CommandToken_p->W[2] = AssetId;
	CommandToken_p->W[3] = (uint32)Operation & MASK_2_BITS;
	if (fSecond != 0)
	{
		CommandToken_p->W[3] |= BIT_15;
	}
}

static inline void HsmToken_Result_SecureTimer(const HsmToken_Result_t * const ResultToken_p, uint32 * const AssetId_p, uint32 * const ElapsedTime_p)
{
	if (AssetId_p != NULL_PTR)
	{
		*AssetId_p = ResultToken_p->W[1];
	}
	if (ElapsedTime_p != NULL_PTR)
	{
		*ElapsedTime_p = ResultToken_p->W[2];
	}
}

static inline void
HsmToken_Command_WrapUnwrap(
        HsmToken_Command_t * const CommandToken_p,
        const boolean fWrap,
        const uint32 InputDataAddress,
        const uint16 InputDataLengthInBytes,
        const uint32 OutputDataAddress)
{
    uint64 PhyAddr;

    CommandToken_p->W[0] = ((uint32)HSMTOKEN_OPCODE_AESWRAP << 24);
    CommandToken_p->W[2] = (MASK_11_BITS & (uint32)InputDataLengthInBytes);
    PhyAddr = Mcal_Virt2PhyAddr(InputDataAddress);
    CommandToken_p->W[3] = (uint32)PhyAddr;
    CommandToken_p->W[4] = (uint32)(PhyAddr>>32);
    PhyAddr = Mcal_Virt2PhyAddr(OutputDataAddress);
    CommandToken_p->W[5] = (uint32)PhyAddr;
    CommandToken_p->W[6] = (uint32)(PhyAddr>>32);
    if (fWrap == TRUE)
    {
        CommandToken_p->W[7] = BIT_15;
    }
    else
    {
        CommandToken_p->W[7] = 0;
    }
}

static inline void
HsmToken_Command_WrapUnwrap_SetKeyLength(
        HsmToken_Command_t * const CommandToken_p,
        const uint32 KeyLengthInBytes)
{
    uint32 CodedKeyLen = 0;

    // key length only needed for AES
    switch (KeyLengthInBytes)
    {
    case 128 / 8:
        CodedKeyLen = 1;
        break;

    case 192 / 8:
        CodedKeyLen = 2;
        break;

    case 256 / 8:
        CodedKeyLen = 3;
        break;

    default:
        CodedKeyLen = 0;
        break;
    }
    CommandToken_p->W[7] |= (CodedKeyLen << 16);
}

static inline void
HsmToken_Command_WrapUnwrap_SetASLoadKey(
        HsmToken_Command_t * const CommandToken_p,
        const uint32 AssetId)
{
    CommandToken_p->W[7] |= BIT_8;
    CommandToken_p->W[8] = AssetId;
}

static inline void
HsmToken_Result_WrapUnwrap_GetDataLength(
        const HsmToken_Result_t * const ResultToken_p,
        uint32 * const DataLengthInBytes_p)
{
    *DataLengthInBytes_p = (MASK_11_BITS & ResultToken_p->W[1]);
}

static inline void
HsmToken_Command_AssetLoad_AesUnwrap(
        HsmToken_Command_t * const CommandToken_p,
        const uint32 AssetId,
        const uint32 KekAssetId)
{
    CommandToken_p->W[0] = ((uint32)HSMTOKEN_OPCODE_ASSETMANAGEMENT << 24) |
                           ((uint32)HSMTOKEN_SUBCODE_ASSETLOAD << 28);
    CommandToken_p->W[2] = AssetId;
    CommandToken_p->W[3] = BIT_28;       // AES Unwrap
    CommandToken_p->W[4] = 0;
    CommandToken_p->W[5] = 0;
    CommandToken_p->W[9] = KekAssetId;  // AES Wrap Key Encryption Key
}

static inline void
HsmToken_Command_Nop(
        HsmToken_Command_t * const CommandToken_p,
        const uint32 InputDataAddress,
        const uint32 InputDataLengthInBytes,
        const uint32 OutputDataAddress,
        const uint32 OutputDataLengthInBytes)
{
    uint64 PhyAddr;

    PhyAddr = Mcal_Virt2PhyAddr(InputDataAddress);
    CommandToken_p->W[0] = ((uint32)HSMTOKEN_OPCODE_NOP << 24);
    CommandToken_p->W[2] = InputDataLengthInBytes;
    CommandToken_p->W[3] = (uint32)PhyAddr;
    CommandToken_p->W[4] = (uint32)(PhyAddr >> 32);
    CommandToken_p->W[5] = InputDataLengthInBytes;
    PhyAddr = Mcal_Virt2PhyAddr(OutputDataAddress);
    CommandToken_p->W[6] = (uint32)PhyAddr;
    CommandToken_p->W[7] = (uint32)(PhyAddr >> 32);
    CommandToken_p->W[8] = OutputDataLengthInBytes;
}

static inline void
HsmToken_Command_OTPMonotonicCounter_Read(
        HsmToken_Command_t * const CommandToken_p,
        const uint32 AssetID,
        const uint32 DataAddress,
        const uint32 DataLengthInBytes)
{
    uint64 PhyAddr;

    PhyAddr = Mcal_Virt2PhyAddr(DataAddress);
    CommandToken_p->W[0] = (HSMTOKEN_OPCODE_ASSETMANAGEMENT << 24) |
                           (HSMTOKEN_SUBCODE_MONOTONICREAD << 28);
    CommandToken_p->W[2] = AssetID;
    CommandToken_p->W[3] = DataLengthInBytes;
    CommandToken_p->W[4] = (uint32)(PhyAddr);
    CommandToken_p->W[5] = (uint32)(PhyAddr >> 32);
}

static inline void
HsmToken_Result_OTPMonotonicCounter_Read(
        const HsmToken_Result_t * const ResultToken_p,
        uint32 * const DataLengthInBytes_p)
{
    *DataLengthInBytes_p = ResultToken_p->W[1] & MASK_10_BITS;
}

static inline void
HsmToken_Command_OTPMonotonicCounter_Increment(
        HsmToken_Command_t * const CommandToken_p,
        const uint32 AssetID)
{
    CommandToken_p->W[0] = (HSMTOKEN_OPCODE_ASSETMANAGEMENT << 24) |
                           (HSMTOKEN_SUBCODE_MONOTONICINCR << 28);
    CommandToken_p->W[2] = AssetID;
}

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_HSMTOKEN_H */