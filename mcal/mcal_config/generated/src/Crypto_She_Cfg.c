/**
*   @file    Crypto_She_Cfg.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Crypto - SHE configuration.
*   @details This is the CRYPTO SHE configuration source file.
*
*   @addtogroup CRYPTO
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

#ifdef __cplusplus
extern "C"
{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "Crypto_She_Cfg.h"
#include "Crypto_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define CRYPTO_SHE_VENDOR_ID_CFG_C                      212
#define CRYPTO_SHE_AR_RELEASE_MAJOR_VERSION_CFG_C       4
#define CRYPTO_SHE_AR_RELEASE_MINOR_VERSION_CFG_C       4
#define CRYPTO_SHE_AR_RELEASE_REVISION_VERSION_CFG_C    0
#define CRYPTO_SHE_SW_MAJOR_VERSION_CFG_C               1
#define CRYPTO_SHE_SW_MINOR_VERSION_CFG_C               0
#define CRYPTO_SHE_SW_PATCH_VERSION_CFG_C               6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
#if (CRYPTO_SHE_VENDOR_ID_CFG_C != CRYPTO_SHE_VENDOR_ID_CFG)
    #error "Crypto_She_Cfg.c and Crypto_She_Cfg.h have different vendor ids"
#endif

#if ((CRYPTO_SHE_AR_RELEASE_MAJOR_VERSION_CFG_C    != CRYPTO_SHE_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (CRYPTO_SHE_AR_RELEASE_MINOR_VERSION_CFG_C    != CRYPTO_SHE_AR_RELEASE_MINOR_VERSION_CFG) || \
     (CRYPTO_SHE_AR_RELEASE_REVISION_VERSION_CFG_C != CRYPTO_SHE_AR_RELEASE_REVISION_VERSION_CFG) \
    )
    #error "AutoSar Version Numbers of Crypto_She_Cfg.c and Crypto_She_Cfg.h are different"
#endif

#if ((CRYPTO_SHE_SW_MAJOR_VERSION_CFG_C != CRYPTO_SHE_SW_MAJOR_VERSION_CFG) || \
     (CRYPTO_SHE_SW_MINOR_VERSION_CFG_C != CRYPTO_SHE_SW_MINOR_VERSION_CFG) || \
     (CRYPTO_SHE_SW_PATCH_VERSION_CFG_C != CRYPTO_SHE_SW_PATCH_VERSION_CFG)    \
    )
    #error "Software Version Numbers of Crypto_She_Cfg.c and Crypto_She_Cfg.h are different"
#endif

#if (CRYPTO_SHE_VENDOR_ID_CFG_C != CRYPTO_VENDOR_ID_CFG)
    #error "Crypto_She_Cfg.c and Crypto_Cfg.h have different vendor ids"
#endif

#if ((CRYPTO_SHE_AR_RELEASE_MAJOR_VERSION_CFG_C    != CRYPTO_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (CRYPTO_SHE_AR_RELEASE_MINOR_VERSION_CFG_C    != CRYPTO_AR_RELEASE_MINOR_VERSION_CFG) || \
     (CRYPTO_SHE_AR_RELEASE_REVISION_VERSION_CFG_C != CRYPTO_AR_RELEASE_REVISION_VERSION_CFG) \
    )
    #error "AutoSar Version Numbers of Crypto_She_Cfg.c and Crypto_Cfg.h are different"
#endif

#if ((CRYPTO_SHE_SW_MAJOR_VERSION_CFG_C != CRYPTO_SW_MAJOR_VERSION_CFG) || \
     (CRYPTO_SHE_SW_MINOR_VERSION_CFG_C != CRYPTO_SW_MINOR_VERSION_CFG) || \
     (CRYPTO_SHE_SW_PATCH_VERSION_CFG_C != CRYPTO_SW_PATCH_VERSION_CFG)    \
    )
    #error "Software Version Numbers of Crypto_She_Cfg.c and Crypto_Cfg.h are different"
#endif

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/
extern const Crypto_SheStorageConfigType Crypto_She_Storage;

static const Crypto_SheKeySlotConfigType Crypto_She_aKeySlots[4U] =
{
    { CRYPTO_SHE_MASTER_ECU_KEY_ID, CRYPTO_SHE_MASTER_ECU_KEY_ID, 0U, 0U, CryptoKey_5, TRUE, TRUE },
    { CRYPTO_SHE_KEY_1_ID, CRYPTO_SHE_MASTER_ECU_KEY_ID, 0U, 0U, CryptoKey_6, TRUE, TRUE },
    { CRYPTO_SHE_KEY_2_ID, CRYPTO_SHE_MASTER_ECU_KEY_ID, 0U, 0U, CryptoKey_7, TRUE, TRUE },
    { CRYPTO_SHE_RAM_KEY_ID, CRYPTO_SHE_MASTER_ECU_KEY_ID, 0U, 0U, CryptoKey_8, FALSE, TRUE }
};

static const Crypto_SheBootstrapAuthRuleType Crypto_She_aBootstrapRules[1U] =
{
    {
        CRYPTO_SHE_MASTER_ECU_KEY_ID,
        CRYPTO_SHE_MASTER_ECU_KEY_ID,
        CRYPTO_SHE_AUTH_SOURCE_BOOTSTRAP,
        TRUE
    }
};

static const uint8 Crypto_She_aBootstrapAuthKey[16U] =
{
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U
};

const Crypto_SheConfigType Crypto_She_Config =
{
    Crypto_She_aKeySlots,
    4U,
    Crypto_She_aBootstrapRules,
    1U,
    FALSE,
    &Crypto_She_Storage,
    Crypto_She_aBootstrapAuthKey,
    16U
};

#ifdef __cplusplus
}
#endif

/** @} */
