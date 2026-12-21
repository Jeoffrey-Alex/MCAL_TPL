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

[!IF "node:exists(CryptoShe/CryptoSheKeySlots/CryptoSheKeySlot)"!][!//
static const Crypto_SheKeySlotConfigType Crypto_She_aKeySlots[[!"num:i(count(CryptoShe/CryptoSheKeySlots/CryptoSheKeySlot/*))"!]U] =
{
[!VAR "CryptoSheLoopIt" = "count(CryptoShe/CryptoSheKeySlots/CryptoSheKeySlot/*)"!][!//
[!LOOP "CryptoShe/CryptoSheKeySlots/CryptoSheKeySlot/*"!][!//
[!VAR "CryptoSheLoopIt" = "$CryptoSheLoopIt - 1"!][!//
    { [!"node:value(./CryptoSheKeyId)"!], [!"node:value(./CryptoSheAuthId)"!], [!"node:value(./CryptoSheCounter)"!]U, [!"node:value(./CryptoSheFid)"!]U, [!"node:name(as:ref(node:value(./CryptoSheCryptoKeyRef)))"!], [!IF "node:value(./CryptoShePersistent) = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!], [!IF "node:value(./CryptoSheManaged) = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!] }[!IF "$CryptoSheLoopIt != 0"!],[!ENDIF!]
[!ENDLOOP!][!//
};

[!ENDIF!][!//
[!IF "node:exists(CryptoShe/CryptoSheBootstrapAuthRules/CryptoSheBootstrapAuthRule)"!][!//
static const Crypto_SheBootstrapAuthRuleType Crypto_She_aBootstrapRules[[!"num:i(count(CryptoShe/CryptoSheBootstrapAuthRules/CryptoSheBootstrapAuthRule/*))"!]U] =
{
[!VAR "CryptoSheLoopIt" = "count(CryptoShe/CryptoSheBootstrapAuthRules/CryptoSheBootstrapAuthRule/*)"!][!//
[!LOOP "CryptoShe/CryptoSheBootstrapAuthRules/CryptoSheBootstrapAuthRule/*"!][!//
[!VAR "CryptoSheLoopIt" = "$CryptoSheLoopIt - 1"!][!//
    {
        [!"node:value(./CryptoSheTargetKeyId)"!],
        [!"node:value(./CryptoSheAuthId)"!],
        [!"node:value(./CryptoSheAuthSource)"!],
        [!IF "node:value(./CryptoSheOnlyWhenTargetInvalid) = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!]
    }[!IF "$CryptoSheLoopIt != 0"!],[!ENDIF!]
[!ENDLOOP!][!//
};

[!ENDIF!][!//
[!VAR "CryptoSheBootstrapAuthKey" = "node:fallback(CryptoShe/CryptoSheBootstrapAuthKey, '')"!][!//
static const uint8 Crypto_She_aBootstrapAuthKey[16U] =
{
[!FOR "CryptoSheByteIndex" = "num:i(0)" TO "num:i(15)"!][!//
[!VAR "CryptoSheCharIndex" = "num:i(($CryptoSheByteIndex * 2) + 1)"!][!//
    [!IF "num:i(string-length($CryptoSheBootstrapAuthKey)) >= num:i($CryptoSheCharIndex + 1)"!]0x[!"substring($CryptoSheBootstrapAuthKey, $CryptoSheCharIndex, 2)"!]U[!ELSE!]0x00U[!ENDIF!][!IF "$CryptoSheByteIndex != 15"!],[!ENDIF!]
[!ENDFOR!][!//
};

const Crypto_SheConfigType Crypto_She_Config =
{
[!IF "node:exists(CryptoShe/CryptoSheKeySlots/CryptoSheKeySlot)"!][!//
    Crypto_She_aKeySlots,
    [!"num:i(count(CryptoShe/CryptoSheKeySlots/CryptoSheKeySlot/*))"!]U,
[!ELSE!][!//
    NULL_PTR,
    0U,
[!ENDIF!][!//
[!IF "node:exists(CryptoShe/CryptoSheBootstrapAuthRules/CryptoSheBootstrapAuthRule)"!][!//
    Crypto_She_aBootstrapRules,
    [!"num:i(count(CryptoShe/CryptoSheBootstrapAuthRules/CryptoSheBootstrapAuthRule/*))"!]U,
[!ELSE!][!//
    NULL_PTR,
    0U,
[!ENDIF!][!//
[!IF "node:exists(CryptoShe/CryptoSheEnableRollbackProtection) and (node:value(CryptoShe/CryptoSheEnableRollbackProtection) = 'true')"!][!//
    TRUE,
[!ELSE!][!//
    FALSE,
[!ENDIF!][!//
    &Crypto_She_Storage,
    Crypto_She_aBootstrapAuthKey,
    16U
};

#ifdef __cplusplus
}
#endif

/** @} */
