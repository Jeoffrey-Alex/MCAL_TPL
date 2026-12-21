/**
* @file    Crypto_She_Cfg.h
* @version 1.0.0
* @brief   AUTOSAR Crypto - SHE configuration.
* @details This is the CRYPTO SHE configuration header.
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

#ifndef CRYPTO_SHE_CFG_H
#define CRYPTO_SHE_CFG_H

#ifdef __cplusplus
extern "C"{
#endif

/*=================================================================================================
                                         INCLUDE FILES
=================================================================================================*/
#include "Crypto_SheStorageIf.h"

/*=================================================================================================
*                              SOURCE FILE VERSION INFORMATION
=================================================================================================*/
#define CRYPTO_SHE_VENDOR_ID_CFG                       212
#define CRYPTO_SHE_AR_RELEASE_MAJOR_VERSION_CFG        4
#define CRYPTO_SHE_AR_RELEASE_MINOR_VERSION_CFG        4
#define CRYPTO_SHE_AR_RELEASE_REVISION_VERSION_CFG     0
#define CRYPTO_SHE_SW_MAJOR_VERSION_CFG                1
#define CRYPTO_SHE_SW_MINOR_VERSION_CFG                0
#define CRYPTO_SHE_SW_PATCH_VERSION_CFG                6

/*=================================================================================================
*                               FILE VERSION CHECKS
=================================================================================================*/
#if (CRYPTO_SHE_VENDOR_ID_CFG != CRYPTO_VENDOR_ID_TYPES)
    #error "Crypto_She_Cfg.h and Crypto_Types.h have different vendor ids"
#endif

#if ((CRYPTO_SHE_AR_RELEASE_MAJOR_VERSION_CFG    != CRYPTO_AR_RELEASE_MAJOR_VERSION_TYPES) || \
     (CRYPTO_SHE_AR_RELEASE_MINOR_VERSION_CFG    != CRYPTO_AR_RELEASE_MINOR_VERSION_TYPES) || \
     (CRYPTO_SHE_AR_RELEASE_REVISION_VERSION_CFG != CRYPTO_AR_RELEASE_REVISION_VERSION_TYPES) \
    )
    #error "AutoSar Version Numbers of Crypto_She_Cfg.h and Crypto_Types.h are different"
#endif

#if ((CRYPTO_SHE_SW_MAJOR_VERSION_CFG != CRYPTO_SW_MAJOR_VERSION_TYPES) || \
     (CRYPTO_SHE_SW_MINOR_VERSION_CFG != CRYPTO_SW_MINOR_VERSION_TYPES) || \
     (CRYPTO_SHE_SW_PATCH_VERSION_CFG != CRYPTO_SW_PATCH_VERSION_TYPES)    \
    )
    #error "Software Version Numbers of Crypto_She_Cfg.h and Crypto_Types.h are different"
#endif

/*=================================================================================================
*                                      DEFINES AND MACROS
=================================================================================================*/
[!IF "node:exists(CryptoShe/CryptoSheKeySlots/CryptoSheKeySlot)"!][!//
#define CRYPTO_SHE_MAX_KEY_SLOTS            ([!"num:i(count(CryptoShe/CryptoSheKeySlots/CryptoSheKeySlot/*))"!]U)
[!ELSE!][!//
#define CRYPTO_SHE_MAX_KEY_SLOTS            (0U)
[!ENDIF!][!//
#define CRYPTO_SHE_BOOTSTRAP_AUTH_SIZE      (16U)

/*=================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
=================================================================================================*/
typedef struct
{
    const Crypto_SheKeySlotConfigType *pKeySlots;
    uint32 u32KeySlotCount;
    const Crypto_SheBootstrapAuthRuleType *pBootstrapRules;
    uint32 u32BootstrapRuleCount;
    boolean bEnableRollbackProtection;
    const Crypto_SheStorageConfigType *pStorage;
    const uint8 *pBootstrapAuthKey;
    uint32 u32BootstrapAuthKeyLength;
} Crypto_SheConfigType;

/*=================================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
=================================================================================================*/
extern const Crypto_SheConfigType Crypto_She_Config;

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_SHE_CFG_H */

/** @} */
