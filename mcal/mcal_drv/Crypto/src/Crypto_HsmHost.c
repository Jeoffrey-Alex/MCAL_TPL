//PRQA S 1863, 2024, 3200, 0311, 3408 EOF
/**
*   @file    Crypto_HsmHost.c
*   @implements Crypto_HsmHost.c_Artifact
*   @version 1.0.0
*   @file    Crypto_HsmHost.c
*
*
*   @brief   AUTOSAR Crypto - module interface
*   @details This is the Hsm source file, mainly implemented for the Hsm hardware IP.
*
*   @addtogroup Crypto
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : HSM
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
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "McalLib.h"
#include "Crypto_Cfg.h"
#include "Crypto_HsmHost.h"
#include "Crypto_HsmToken.h"
#include "StdRegMacros.h"
#include "SchM_Crypto.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define CRYPTO_HSMHOST_VENDOR_ID_C                    212
#define CRYPTO_HSMHOST_AR_RELEASE_MAJOR_VERSION_C     4
#define CRYPTO_HSMHOST_AR_RELEASE_MINOR_VERSION_C     4
#define CRYPTO_HSMHOST_AR_RELEASE_REVISION_VERSION_C  0
#define CRYPTO_HSMHOST_SW_MAJOR_VERSION_C             1
#define CRYPTO_HSMHOST_SW_MINOR_VERSION_C             0
#define CRYPTO_HSMHOST_SW_PATCH_VERSION_C             6
/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
 /* Check if Crypto Hsm source file and Mcal header file are of the same AutoSar version */
 #if ((CRYPTO_HSMHOST_AR_RELEASE_MAJOR_VERSION_C != STDREGMACROS_AR_RELEASE_MAJOR_VERSION) || \
      (CRYPTO_HSMHOST_AR_RELEASE_MINOR_VERSION_C != STDREGMACROS_AR_RELEASE_MINOR_VERSION) \
     )
 #error "AutoSar Version Numbers of Crypto_HsmHost.c and StdRegMacros.h are different"
 #endif
#endif

/* Check if Crypto Hsm source file and Crypto configuration header file are of the same vendor */
#if (CRYPTO_HSMHOST_VENDOR_ID_C != CRYPTO_VENDOR_ID_CFG)
#error "Crypto_HsmHost.c and Crypto_Cfg.h have different vendor ids"
#endif

/* Check if Crypto Hsm source file and Crypto configuration header file are of the same Autosar version */
#if ((CRYPTO_HSMHOST_AR_RELEASE_MAJOR_VERSION_C != CRYPTO_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (CRYPTO_HSMHOST_AR_RELEASE_MINOR_VERSION_C != CRYPTO_AR_RELEASE_MINOR_VERSION_CFG) || \
     (CRYPTO_HSMHOST_AR_RELEASE_REVISION_VERSION_C != CRYPTO_AR_RELEASE_REVISION_VERSION_CFG) \
    )
#error "AutoSar Version Numbers of Crypto_HsmHost.c and Crypto_Cfg.h are different"
#endif

/* Check if Crypto Hsm source file and Crypto configuration header file are of the same Software version */
#if ((CRYPTO_HSMHOST_SW_MAJOR_VERSION_C != CRYPTO_SW_MAJOR_VERSION_CFG) || \
     (CRYPTO_HSMHOST_SW_MINOR_VERSION_C != CRYPTO_SW_MINOR_VERSION_CFG) || \
     (CRYPTO_HSMHOST_SW_PATCH_VERSION_C != CRYPTO_SW_PATCH_VERSION_CFG) \
    )
#error "Software Version Numbers of Crypto_HsmHost.c and Crypto_Cfg.h are different"
#endif

/* Check if Crypto Hsm source file and Crypto configuration header file are of the same vendor */
#if (CRYPTO_HSMHOST_VENDOR_ID_C != CRYPTO_HSMHOST_VENDOR_ID)
#error "Crypto_HsmHost.c and Crypto_HsmHost.h have different vendor ids"
#endif

/* Check if Crypto Hsm source file and Crypto configuration header file are of the same Autosar version */
#if ((CRYPTO_HSMHOST_AR_RELEASE_MAJOR_VERSION_C != CRYPTO_HSMHOST_AR_RELEASE_MAJOR_VERSION) || \
     (CRYPTO_HSMHOST_AR_RELEASE_MINOR_VERSION_C != CRYPTO_HSMHOST_AR_RELEASE_MINOR_VERSION) || \
     (CRYPTO_HSMHOST_AR_RELEASE_REVISION_VERSION_C != CRYPTO_HSMHOST_AR_RELEASE_REVISION_VERSION) \
    )
#error "AutoSar Version Numbers of Crypto_HsmHost.c and Crypto_HsmHost.h are different"
#endif

/* Check if Crypto Hsm source file and Crypto configuration header file are of the same Software version */
#if ((CRYPTO_HSMHOST_SW_MAJOR_VERSION_C != CRYPTO_HSMHOST_SW_MAJOR_VERSION) || \
     (CRYPTO_HSMHOST_SW_MINOR_VERSION_C != CRYPTO_HSMHOST_SW_MINOR_VERSION) || \
     (CRYPTO_HSMHOST_SW_PATCH_VERSION_C != CRYPTO_HSMHOST_SW_PATCH_VERSION) \
    )
#error "Software Version Numbers of Crypto_HsmHost.c and Crypto_HsmHost.h are different"
#endif

/* Check if Crypto Hsm source file and Crypto Hsm Token header file are of the same vendor */
#if (CRYPTO_HSMHOST_VENDOR_ID_C != CRYPTO_HSMTOKEN_VENDOR_ID)
#error "Crypto_HsmHost.c and Crypto_HsmToken.h have different vendor ids"
#endif

/* Check if Crypto Hsm source file and Crypto Hsm Token header file are of the same Autosar version */
#if ((CRYPTO_HSMHOST_AR_RELEASE_MAJOR_VERSION_C != CRYPTO_HSMTOKEN_AR_RELEASE_MAJOR_VERSION) || \
     (CRYPTO_HSMHOST_AR_RELEASE_MINOR_VERSION_C != CRYPTO_HSMTOKEN_AR_RELEASE_MINOR_VERSION) || \
     (CRYPTO_HSMHOST_AR_RELEASE_REVISION_VERSION_C != CRYPTO_HSMTOKEN_AR_RELEASE_REVISION_VERSION) \
    )
#error "AutoSar Version Numbers of Crypto_HsmHost.c and Crypto_HsmToken.h are different"
#endif

/* Check if Crypto Hsm source file and Crypto Hsm Token header file are of the same Software version */
#if ((CRYPTO_HSMHOST_SW_MAJOR_VERSION_C != CRYPTO_HSMTOKEN_SW_MAJOR_VERSION) || \
     (CRYPTO_HSMHOST_SW_MINOR_VERSION_C != CRYPTO_HSMTOKEN_SW_MINOR_VERSION) || \
     (CRYPTO_HSMHOST_SW_PATCH_VERSION_C != CRYPTO_HSMTOKEN_SW_PATCH_VERSION) \
    )
#error "Software Version Numbers of Crypto_HsmHost.c and Crypto_HsmToken.h are different"
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
#define CRYPTO_START_SEC_CONST_8
/**
* @violates @ref Crypto_HsmHost_c_REF_1 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_HsmHost_c_REF_2 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

static const uint8 AssociatedData[] = {
    0xcf, 0x12, 0x45, 0xd9, 0xea, 0x8b, 0xa1, 0x1d, 0xbb, 0xd7, 0x03, 0x8d, 0xea, 0xda, 0x3c, 0x05,
    0xa3, 0x6a, 0x4c, 0x76, 0x9d, 0xe2, 0x55, 0x7c, 0x94, 0x4d, 0xff, 0x18, 0x13, 0x6a, 0xed, 0x55,
    0xd1, 0xea, 0x13, 0x24, 0xdd, 0xb9, 0xce, 0xe8, 0x20, 0x2b, 0xc0, 0x0f, 0xa8, 0x7f, 0xc2, 0xf7,
    0x27, 0x35, 0x71, 0x71, 0x0a, 0x6a, 0xdc, 0x8e, 0x05, 0x1c, 0x0a, 0xb3, 0x14, 0x88, 0x12, 0xce
};

static const uint8 SheStorageMacAssociatedData[] = {
    0x4d, 0x35, 0x37, 0x20, 0x53, 0x48, 0x45, 0x20, 0x53, 0x54, 0x4f, 0x52, 0x41, 0x47, 0x45, 0x20,
    0x43, 0x4d, 0x41, 0x43, 0x20, 0x4b, 0x45, 0x59, 0x20, 0x56, 0x31, 0x00, 0x00, 0x00, 0x00, 0x01,
    0xd1, 0xea, 0x13, 0x24, 0xdd, 0xb9, 0xce, 0xe8, 0x20, 0x2b, 0xc0, 0x0f, 0xa8, 0x7f, 0xc2, 0xf7,
    0x27, 0x35, 0x71, 0x71, 0x0a, 0x6a, 0xdc, 0x8e, 0x05, 0x1c, 0x0a, 0xb3, 0x14, 0x88, 0x12, 0xce
};

#define CRYPTO_STOP_SEC_CONST_8

#define CRYPTO_MAX_DATA_SIZE_IN_BYTES 0x200000U
#define CRYPTO_MAX_BLOCK_SIZE_IN_BYTES 0x100000U

/**
* @violates @ref Crypto_HsmHost_c_REF_1 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_HsmHost_c_REF_2 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"
/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
#define CRYPTO_START_SEC_VAR_INIT_BOOLEAN
/**
* @violates @ref Crypto_HsmHost_c_REF_1 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_HsmHost_c_REF_2 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"
boolean Crypto_Hsm_bCommandInProgressIsAJob = FALSE;
boolean Crypto_Hsm_bCommandInProgress       = FALSE;
boolean Crypto_Hsm_bAsyncCommandSubmitted   = FALSE;
boolean Crypto_Hsm_bHashStarted             = FALSE;
boolean Crypto_Hsm_bMacStarted              = FALSE;
#define CRYPTO_STOP_SEC_VAR_INIT_BOOLEAN
/**
* @violates @ref Crypto_HsmHost_c_REF_1 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_HsmHost_c_REF_2 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

#define CRYPTO_START_SEC_VAR_NO_INIT_8
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"
uint8 Crypto_Hsm_RsaOutputData[388];
uint8 Crypto_Hsm_HashDigest[64];
uint8 Crypto_Hsm_HashLastData[128];
uint8 Crypto_Hsm_MacLastData[128];

#define CRYPTO_STOP_SEC_VAR_NO_INIT_8
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

/**
 * @brief HSM-protected secure buffer for sensitive key data operations.
 *        This memory region should be protected by firewall so that only HSM
 *        can access it via DMA. Host CPU access should be restricted after
 *        firewall configuration is applied.
 */
#define CRYPTO_START_SEC_VAR_NO_INIT_HSM_PROTECTED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"
uint8 Crypto_Hsm_SecureBuffer[4096] __attribute__((section(".crypto_hsm_protected_bss"), aligned(4096)));
#define CRYPTO_STOP_SEC_VAR_NO_INIT_HSM_PROTECTED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

#define CRYPTO_START_SEC_VAR_NO_INIT_32
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"
uint32 Crypto_Hsm_HashDataLen;
uint32 Crypto_Hsm_HashLastDataLen;
uint32 Crypto_Hsm_MacDataLen;
uint32 Crypto_Hsm_MacLastDataLen;
uint32 Crypto_Hsm_MacTempAssetID;

#define CRYPTO_STOP_SEC_VAR_NO_INIT_32
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"
/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#define CRYPTO_START_SEC_CODE
/**
* @violates @ref Crypto_HsmHost_c_REF_1 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_HsmHost_c_REF_2 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

/*==================================================================================================
*                                   LOCAL FUNCTION
==================================================================================================*/

static void Crypto_Memset(void *pStart, uint8 u8Value, uint32 u32u32Size)
{
    uint8 *u8Dest = pStart;

    while (u32u32Size-- != 0U)
        *u8Dest++ = u8Value;
}

static Hsm_StatusType Crypto_Hsm_Host_TokenExchange(HsmToken_Command_t *pCommandToken, HsmToken_Result_t *pResultToken, boolean bIsSync)
{
    Std_ReturnType RetVal = E_NOT_OK;
    Hsm_StatusType HsmSta = HSM_HOST_E_OK;
    boolean bPreviousCommandInProgress;
    boolean bPreviousAsyncSubmitted;

    SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    bPreviousCommandInProgress = Crypto_Hsm_bCommandInProgress;
    bPreviousAsyncSubmitted = Crypto_Hsm_bAsyncCommandSubmitted;
    Crypto_Hsm_bCommandInProgress = TRUE;
    if (bIsSync == FALSE) {
        Crypto_Hsm_bAsyncCommandSubmitted = TRUE;
    }
    SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();

    RetVal = Crypto_HsmPhysicalTokenExchange(pCommandToken->W, pResultToken->W, HSM_MAILBOX_NR, bIsSync);
    if (RetVal != E_OK) {
        HsmSta = HSM_HOST_E_ERROR;
        SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
        Crypto_Hsm_bCommandInProgress = bPreviousCommandInProgress;
        Crypto_Hsm_bAsyncCommandSubmitted = bPreviousAsyncSubmitted;
        SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    }
    if (bIsSync == TRUE) {
        if (RetVal == E_OK && ((pResultToken->W[0] & ((uint32)1U << 31))) != 0U) {
            HsmSta = ((uint8)(pResultToken->W[0] >> 24) & 0x7FU);
        }
        SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
        Crypto_Hsm_bCommandInProgress = bPreviousCommandInProgress;
        SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    }

    return HsmSta;
}

static Hsm_StatusType Crypto_Hsm_Host_AssetAlloc(uint64 u64AssetPolicy, uint32 u32AssetSize, uint32* pAssetID)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;

    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_AssetCreate(&CommandToken, u64AssetPolicy, u32AssetSize);
    RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    *pAssetID = ResultToken.W[1];

    return HSM_HOST_E_OK;
}

static Hsm_StatusType Crypto_Hsm_Host_SystemReset(void)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;

    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_SystemReset(&CommandToken);
    RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }

    return HSM_HOST_E_OK;
}

static Hsm_StatusType Crypto_Hsm_Host_AssetDerive(uint32 u32KdkAssetID, uint32 u32AssetID, const uint8 *pAssociatedData, uint16 u16AssociatedSize)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;

    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_AssetLoad_Derive(&CommandToken, u32AssetID, u32KdkAssetID, FALSE, FALSE);
    HsmToken_Command_AssetLoad_SetInput(&CommandToken, 0, 0);
    HsmToken_Command_AssetLoad_SetOutput(&CommandToken, 0, 0);
    HsmToken_Command_AssetLoad_SetAad(&CommandToken, pAssociatedData, u16AssociatedSize);
    RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }

    return HSM_HOST_E_OK;
}

static Hsm_StatusType Crypto_Hsm_Host_TrustKeyDerive(uint32 *pAssetID)
{
    uint32 u32HukAssetID, u32TkdAssetID;
    uint64 u64AssetPolicy = 0;
    Hsm_StatusType RetVal;

    RetVal = Crypto_Hsm_Host_AssetSearch(0, &u32HukAssetID);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    u64AssetPolicy |= CE_POLICY_TRUSTED_KEY_DERIVE;
    RetVal = Crypto_Hsm_Host_AssetAlloc(u64AssetPolicy, HSM_KDK_SIZE, &u32TkdAssetID);
    if (RetVal != HSM_HOST_E_OK)
        return RetVal;
    RetVal = Crypto_Hsm_Host_AssetDerive(u32HukAssetID, u32TkdAssetID, AssociatedData, sizeof(AssociatedData));
    if (RetVal != HSM_HOST_E_OK) {
        (void)Crypto_Hsm_Host_AssetFree(u32TkdAssetID);
        return RetVal;
    }
    *pAssetID = u32TkdAssetID;

    return RetVal;
}

Hsm_StatusType Crypto_Hsm_Host_SheStorageMacKeyDerive(uint32 *pAssetID)
{
    uint32 u32MacAssetID;
    uint32 u32TkdAssetID;
    uint64 u64AssetPolicy = 0U;
    Hsm_StatusType RetVal;

    if (pAssetID == NULL_PTR)
    {
        return HSM_HOST_E_ERROR;
    }

    RetVal = Crypto_Hsm_Host_TrustKeyDerive(&u32TkdAssetID);
    if (RetVal != HSM_HOST_E_OK)
    {
        return RetVal;
    }

    u64AssetPolicy = CE_POLICY_ALGO_CIPHER_AES | CE_POLICY_CMAC | CE_POLICY_MAC_GENERATE | CE_POLICY_MAC_VERIFY;
    RetVal = Crypto_Hsm_Host_AssetAlloc(u64AssetPolicy, 16U, &u32MacAssetID);
    if (RetVal != HSM_HOST_E_OK)
    {
        (void)Crypto_Hsm_Host_AssetFree(u32TkdAssetID);
        return RetVal;
    }

    RetVal = Crypto_Hsm_Host_AssetDerive(u32TkdAssetID, u32MacAssetID, SheStorageMacAssociatedData, sizeof(SheStorageMacAssociatedData));
    if (RetVal != HSM_HOST_E_OK)
    {
        (void)Crypto_Hsm_Host_AssetFree(u32TkdAssetID);
        (void)Crypto_Hsm_Host_AssetFree(u32MacAssetID);
        return RetVal;
    }

    *pAssetID = u32MacAssetID;
    (void)Crypto_Hsm_Host_AssetFree(u32TkdAssetID);

    return RetVal;
}

#if 0
static Hsm_StatusType Crypto_Hsm_Host_KekDerive(uint32 *pAssetID)
{
    uint32 u32KekAssetID, u32TkdAssetID;
    uint64 u64AssetPolicy = 0;
    Hsm_StatusType RetVal;

    RetVal = Crypto_Hsm_Host_TrustKeyDerive(&u32TkdAssetID);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    u64AssetPolicy |= CE_POLICY_AES_WRAP | CE_POLICY_ENCRYPT | CE_POLICY_DECRYPT;
    RetVal = Crypto_Hsm_Host_AssetAlloc(u64AssetPolicy, HSM_KEK_SIZE, &u32KekAssetID);
    if (RetVal != HSM_HOST_E_OK) {
        Crypto_Hsm_Host_AssetFree(u32TkdAssetID);
        return RetVal;
    }
    RetVal = Crypto_Hsm_Host_AssetDerive(u32TkdAssetID, u32KekAssetID, AssociatedData, sizeof(AssociatedData));
    if (RetVal != HSM_HOST_E_OK) {
        Crypto_Hsm_Host_AssetFree(u32TkdAssetID);
        Crypto_Hsm_Host_AssetFree(u32KekAssetID);
        return RetVal;
    }
    *pAssetID = u32KekAssetID;
    Crypto_Hsm_Host_AssetFree(u32TkdAssetID);

    return RetVal;
}
#else
static Hsm_StatusType Crypto_Hsm_Host_KekDerive(uint32 *pAssetID)
{
    uint32 u32KekAssetID, u32TkdAssetID;
    uint64 u64AssetPolicy = 0;
    Hsm_StatusType RetVal;

    RetVal = Crypto_Hsm_Host_TrustKeyDerive(&u32TkdAssetID);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    u64AssetPolicy |= CE_POLICY_AES_MODE_ECB | CE_POLICY_ENCRYPT | CE_POLICY_DECRYPT;
    RetVal = Crypto_Hsm_Host_AssetAlloc(u64AssetPolicy, HSM_KEK_SIZE, &u32KekAssetID);
    if (RetVal != HSM_HOST_E_OK) {
        (void)Crypto_Hsm_Host_AssetFree(u32TkdAssetID);
        return RetVal;
    }
    RetVal = Crypto_Hsm_Host_AssetDerive(u32TkdAssetID, u32KekAssetID, AssociatedData, sizeof(AssociatedData));
    if (RetVal != HSM_HOST_E_OK) {
        (void)Crypto_Hsm_Host_AssetFree(u32TkdAssetID);
        (void)Crypto_Hsm_Host_AssetFree(u32KekAssetID);
        return RetVal;
    }
    *pAssetID = u32KekAssetID;
    (void)Crypto_Hsm_Host_AssetFree(u32TkdAssetID);

    return RetVal;
}
#endif

static Hsm_StatusType Crypto_Hsm_Host_GetHashType(CRYPTO_HSM_ALGO_E eAlgo, uint8 *pHashType, uint32 *pHashSize)
{
    switch (eAlgo) {
        case CRYPTO_HSM_ALGO_HASH_SHA1:
            *pHashType = HSMTOKEN_HASH_ALGORITHM_SHA1;
            *pHashSize = 20;
            break;
        case CRYPTO_HSM_ALGO_HASH_SHA224:
            *pHashType = HSMTOKEN_HASH_ALGORITHM_SHA224;
            *pHashSize = 28;
            break;
        case CRYPTO_HSM_ALGO_HASH_SHA256:
            *pHashType = HSMTOKEN_HASH_ALGORITHM_SHA256;
            *pHashSize = 32;
            break;
        case CRYPTO_HSM_ALGO_HASH_SHA384:
            *pHashType = HSMTOKEN_HASH_ALGORITHM_SHA384;
            *pHashSize = 48;
            break;
        case CRYPTO_HSM_ALGO_HASH_SHA512:
            *pHashType = HSMTOKEN_HASH_ALGORITHM_SHA512;
            *pHashSize = 64;
            break;
        case CRYPTO_HSM_ALGO_HASH_SM3:
            *pHashType = HSMTOKEN_HASH_ALGORITHM_SM3;
            *pHashSize = 32;
            break;
        default:
            return HSM_HOST_E_INVALID_PARAMETER;
    }

    return HSM_HOST_E_OK;
}

static Hsm_StatusType Crypto_Hsm_Host_GetMacType(CRYPTO_HSM_ALGO_E eAlgo, uint8 *pMacType, uint32 *pDegistSize)
{
    switch (eAlgo) {
        case CRYPTO_HSM_ALGO_HASH_SHA1:
            *pMacType = HSMTOKEN_MAC_ALGORITHM_HMAC_SHA1;
            *pDegistSize = 20;
            break;
        case CRYPTO_HSM_ALGO_HASH_SHA224:
            *pMacType = HSMTOKEN_MAC_ALGORITHM_HMAC_SHA224;
            *pDegistSize = 28;
            break;
        case CRYPTO_HSM_ALGO_HASH_SHA256:
            *pMacType = HSMTOKEN_MAC_ALGORITHM_HMAC_SHA256;
            *pDegistSize = 32;
            break;
        case CRYPTO_HSM_ALGO_HASH_SHA384:
            *pMacType = HSMTOKEN_MAC_ALGORITHM_HMAC_SHA384;
            *pDegistSize = 48;
            break;
        case CRYPTO_HSM_ALGO_HASH_SHA512:
            *pMacType = HSMTOKEN_MAC_ALGORITHM_HMAC_SHA512;
            *pDegistSize = 64;
            break;
        case CRYPTO_HSM_ALGO_HASH_SM3:
            *pMacType = HSMTOKEN_MAC_ALGORITHM_HMAC_SM3;
            *pDegistSize = 32;
            break;
        case CRYPTO_HSM_ALGO_MAC_AES_CMAC:
            *pMacType = HSMTOKEN_MAC_ALGORITHM_AES_CMAC;
            *pDegistSize = 16;
            break;
        case CRYPTO_HSM_ALGO_MAC_AES_CBC_MAC:
            *pMacType = HSMTOKEN_MAC_ALGORITHM_AES_CBC_MAC;
            *pDegistSize = 16;
            break;
        default:
            return HSM_HOST_E_INVALID_PARAMETER;
    }

    return HSM_HOST_E_OK;
}

static uint32 Crypto_Hsm_Host_GetMacBlockSize(uint8 u32MacType)
{
    if (u32MacType == HSMTOKEN_MAC_ALGORITHM_HMAC_SHA384 || u32MacType == HSMTOKEN_MAC_ALGORITHM_HMAC_SHA512) {
        return 128U;
    } else if (u32MacType == HSMTOKEN_MAC_ALGORITHM_AES_CMAC || u32MacType == HSMTOKEN_MAC_ALGORITHM_AES_CBC_MAC) {
        return 16U;
    }
    return 64U;
}

static uint32 Crypto_Hsm_Host_AllocMacAsset(CRYPTO_HSM_ALGO_E AlgoType, uint32 *pMacAssetID)
{
    uint64 u64AssetPolicy = 0;
    uint32 u32AssetSize = 0;

    switch (AlgoType) {
        case CRYPTO_HSM_ALGO_HASH_SHA1:
            u32AssetSize = 20;
            break;
        case CRYPTO_HSM_ALGO_HASH_SHA224:
        case CRYPTO_HSM_ALGO_HASH_SHA256:
        case CRYPTO_HSM_ALGO_HASH_SM3:
            u32AssetSize = 32;
            break;
        case CRYPTO_HSM_ALGO_HASH_SHA384:
        case CRYPTO_HSM_ALGO_HASH_SHA512:
            u32AssetSize = 64;
            break;
        case CRYPTO_HSM_ALGO_MAC_AES_CMAC:
        case CRYPTO_HSM_ALGO_MAC_AES_CBC_MAC:
            u32AssetSize = 16;
            break;
        default:
            return HSM_HOST_E_INVALID_PARAMETER;
    }
    u64AssetPolicy = CE_POLICY_TEMP_MAC;
    return Crypto_Hsm_Host_AssetAlloc(u64AssetPolicy, u32AssetSize, pMacAssetID);
}

static Hsm_StatusType Crypto_Hsm_Host_MacProcessBlock(
    HsmToken_Command_t *pCommandToken, HsmToken_Result_t *pResultToken,
    uint8 u32MacType, uint32 u32KeyID,
    uint32 u32DataAddr, uint32 u32DataLen)
{
    Crypto_Memset(pCommandToken, 0, sizeof(HsmToken_Command_t));
    if (Crypto_Hsm_bMacStarted == FALSE) {
        HsmToken_Command_Mac(pCommandToken, u32MacType, TRUE, FALSE, u32DataAddr, u32DataLen);
        Crypto_Hsm_bMacStarted = TRUE;
    } else {
        HsmToken_Command_Mac(pCommandToken, u32MacType, FALSE, FALSE, u32DataAddr, u32DataLen);
    }
    HsmToken_Command_Mac_SetASLoadKey(pCommandToken, u32KeyID);
    HsmToken_Command_Mac_SetASTempMAC(pCommandToken, Crypto_Hsm_MacTempAssetID);
    return Crypto_Hsm_Host_TokenExchange(pCommandToken, pResultToken, TRUE);
}

static Hsm_StatusType Crypto_Hsm_Host_MacFinalExchange(
    HsmToken_Command_t *pCommandToken, HsmToken_Result_t *pResultToken,
    uint8 u32MacType, uint32 u32KeyID,
    uint32 u32DataAddr, uint32 u32DataLen,
    uint8 *pOutPutMac, uint32 u32DigistLen, boolean bIsVerify, boolean bIsSync)
{
    Hsm_StatusType RetVal;

    if (Crypto_Hsm_bMacStarted == FALSE) {
        HsmToken_Command_Mac(pCommandToken, u32MacType, TRUE, TRUE, u32DataAddr, u32DataLen);
        Crypto_Hsm_bMacStarted = TRUE;
    } else {
        HsmToken_Command_Mac(pCommandToken, u32MacType, FALSE, TRUE, u32DataAddr, u32DataLen);
        HsmToken_Command_Mac_SetASTempMAC(pCommandToken, Crypto_Hsm_MacTempAssetID);
    }
    HsmToken_Command_Mac_SetASLoadKey(pCommandToken, u32KeyID);
    if (bIsVerify == TRUE) {
        HsmToken_Command_Mac_CopyMAC(pCommandToken, pOutPutMac, u32DigistLen);
    }
    RetVal = Crypto_Hsm_Host_TokenExchange(pCommandToken, pResultToken, bIsSync);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    if ((bIsVerify == FALSE) && (bIsSync == TRUE)) {
        HsmToken_Result_Hash_CopyDigest(pResultToken, u32DigistLen, pOutPutMac);
    }
    return HSM_HOST_E_OK;
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
Hsm_StatusType Crypto_Hsm_Host_AssetSearch(uint32 u32AssetNumber, uint32* pAssetID)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;

    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_AssetSearch(&CommandToken, u32AssetNumber);
    RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    *pAssetID = ResultToken.W[1];

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_AssetFree(uint32 u32AssetId)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;

    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_AssetDelete(&CommandToken, u32AssetId);
    RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_ProvisionRandomRootKey(void)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint32 u32OutputData[16] = {0};

    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_ProvisionRandomHUK(&CommandToken, 0, 1, 1, 0, 3, 1, 1, (uint32)u32OutputData, 52, (const uint8 * const)AssociatedData, sizeof(AssociatedData));
    HsmToken_Command_Identity(&CommandToken, 0x4F5A3647);
    RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    (void)Crypto_Hsm_Host_SystemReset();

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_TrngConfig(uint8 u8AutoSeed, uint16 u16SampleCycles, uint8 u8SampleDiv, uint8 u8NoiseBlocks, boolean fReseed)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;

    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    // Configure
    HsmToken_Command_TRNG_Configure(
        &CommandToken, u8AutoSeed, u16SampleCycles,
        u8SampleDiv, u8NoiseBlocks);
    if (fReseed == TRUE) {
        // RRD = Reseed post-processor
        CommandToken.W[2] |= BIT_1;
    }
    CommandToken.W[0] |= 1U;
    RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }

    return HSM_HOST_E_OK;
}

#if 0
Hsm_StatusType Crypto_Hsm_Host_AesWrap(uint8 *pSrcKey, uint32 u32KeySize, uint8 *pDstKey, uint32 *pOutputKeySize, boolean Wrap)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint32 u32KeyID;

    RetVal = Crypto_Hsm_Host_KekDerive(&u32KeyID);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_WrapUnwrap(&CommandToken, Wrap, (uint32)pSrcKey, u32KeySize, (uint32)pDstKey);
    HsmToken_Command_WrapUnwrap_SetKeyLength(&CommandToken, HSM_KEK_SIZE);
    HsmToken_Command_WrapUnwrap_SetASLoadKey(&CommandToken, u32KeyID);
    RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    HsmToken_Result_WrapUnwrap_GetDataLength(&ResultToken, pOutputKeySize);
    Crypto_Hsm_Host_AssetFree(u32KeyID);

    return RetVal;
}
#else
Hsm_StatusType Crypto_Hsm_Host_AesWrap(const uint8 *pSrcKey, uint32 u32KeySize, uint8 *pDstKey, uint32 *pOutputKeySize, boolean Wrap)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint32 u32KeyID;
    uint32 i = 0;

    RetVal = Crypto_Hsm_Host_KekDerive(&u32KeyID);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    for (i = 0; i < u32KeySize; i++)
        pDstKey[i] = pSrcKey[i];
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_Crypto_Operation(&CommandToken, (const uint8)HSMTOKEN_CRYPTO_ALGO_AES, (const uint8)TOKEN_MODE_CIPHER_ECB, Wrap, u32KeySize - (u32KeySize % 16U));
    HsmToken_Command_Crypto_SetDataAddresses(&CommandToken, (const uint32)pSrcKey, u32KeySize - (u32KeySize % 16U), (const uint32)pDstKey, u32KeySize - (u32KeySize % 16U));
    HsmToken_Command_Crypto_SetASLoadKey(&CommandToken, u32KeyID);
    HsmToken_Command_Crypto_SetKeyLength(&CommandToken, HSM_KEK_SIZE);
    RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
    if (RetVal != HSM_HOST_E_OK) {
        (void)Crypto_Hsm_Host_AssetFree(u32KeyID);
        return RetVal;
    }
    *pOutputKeySize = u32KeySize;
    (void)Crypto_Hsm_Host_AssetFree(u32KeyID);

    return RetVal;
}
#endif

#if 0
Hsm_StatusType Crypto_Hsm_Host_WrapKeyLoad(uint64 u64AssetPolicy, uint32 u32KeySize, uint8 *pWrapedKey, uint32 u32WrapedKeySize, uint32 *pKeyID)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint32 u32KeyID, u32KekAssetID;

    RetVal = Crypto_Hsm_Host_KekDerive(&u32KekAssetID);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    RetVal = Crypto_Hsm_Host_AssetAlloc(u64AssetPolicy, u32KeySize, &u32KeyID);
    if (RetVal != HSM_HOST_E_OK) {
        Crypto_Hsm_Host_AssetFree(u32KekAssetID);
        return RetVal;
    }
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_AssetLoad_AesUnwrap(&CommandToken, u32KeyID, u32KekAssetID);
    HsmToken_Command_AssetLoad_SetInput(&CommandToken, (uint32)pWrapedKey, u32WrapedKeySize);
    RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
    if (RetVal != HSM_HOST_E_OK) {
        Crypto_Hsm_Host_AssetFree(u32KeyID);
        Crypto_Hsm_Host_AssetFree(u32KekAssetID);
        return RetVal;
    }
    Crypto_Hsm_Host_AssetFree(u32KekAssetID);
    *pKeyID = u32KeyID;

    return HSM_HOST_E_OK;
}
#else
Hsm_StatusType Crypto_Hsm_Host_WrapKeyLoad(uint64 u64AssetPolicy, uint32 u32KeySize, uint8 *pWrapedKey, uint32 u32WrapedKeySize, uint32 *pKeyID)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint32 u32KeyID, u32KekAssetID;

    RetVal = Crypto_Hsm_Host_KekDerive(&u32KekAssetID);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    RetVal = Crypto_Hsm_Host_AssetAlloc(u64AssetPolicy, u32KeySize, &u32KeyID);
    if (RetVal != HSM_HOST_E_OK) {
        (void)Crypto_Hsm_Host_AssetFree(u32KekAssetID);
        return RetVal;
    }

    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_Crypto_Operation(&CommandToken, (const uint8)HSMTOKEN_CRYPTO_ALGO_AES, (const uint8)TOKEN_MODE_CIPHER_ECB, FALSE, u32WrapedKeySize - (u32WrapedKeySize % 16U));
    HsmToken_Command_Crypto_SetDataAddresses(&CommandToken, (const uint32)pWrapedKey, u32WrapedKeySize - (u32WrapedKeySize % 16U), (const uint32)Crypto_Hsm_SecureBuffer, u32KeySize - (u32KeySize % 16U));
    HsmToken_Command_Crypto_SetASLoadKey(&CommandToken, u32KekAssetID);
    HsmToken_Command_Crypto_SetKeyLength(&CommandToken, HSM_KEK_SIZE);
    RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
    if ((RetVal != E_OK) || ((ResultToken.W[0] & ((uint32)1 << 31))) != 0U) {
        (void)Crypto_Hsm_Host_AssetFree(u32KeyID);
        (void)Crypto_Hsm_Host_AssetFree(u32KekAssetID);
        return (Hsm_StatusType)((ResultToken.W[0] >> 24) & 0x7FU);
    }
    if ((u32WrapedKeySize % 16U) > 0U) {
        Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
        HsmToken_Command_Nop(&CommandToken, (const uint32)(pWrapedKey + (u32WrapedKeySize - (u32WrapedKeySize % 16U))), (u32WrapedKeySize % 16U), (const uint32)Crypto_Hsm_SecureBuffer + (u32KeySize - (u32WrapedKeySize % 16U)), (u32WrapedKeySize % 16U));
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
        if ((RetVal != E_OK) || ((ResultToken.W[0] & ((uint32)1 << 31))) != 0U) {
            (void)Crypto_Hsm_Host_AssetFree(u32KeyID);
            (void)Crypto_Hsm_Host_AssetFree(u32KekAssetID);
            return (Hsm_StatusType)((ResultToken.W[0] >> 24) & 0x7FU);
        }
    }
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_AssetLoad_Plaintext(&CommandToken, u32KeyID);
    HsmToken_Command_AssetLoad_SetInput(&CommandToken, (const uint32)Crypto_Hsm_SecureBuffer, u32KeySize);
    RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
    if (RetVal != HSM_HOST_E_OK) {
        (void)Crypto_Hsm_Host_AssetFree(u32KeyID);
        (void)Crypto_Hsm_Host_AssetFree(u32KekAssetID);
        return RetVal;
    }
    HsmToken_Command_RandomNumber_Generate(&CommandToken, u32KeySize, (const uint32)Crypto_Hsm_SecureBuffer);
    RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
    if (RetVal != HSM_HOST_E_OK) {
        (void)Crypto_Hsm_Host_AssetFree(u32KeyID);
        (void)Crypto_Hsm_Host_AssetFree(u32KekAssetID);
        return RetVal;
    }
    (void)Crypto_Hsm_Host_AssetFree(u32KekAssetID);
    *pKeyID = u32KeyID;

    return HSM_HOST_E_OK;
}
#endif
/*!
 * @brief Returns true if HSMHOST is busy processing a command
 * and false if the command has completed.
 */
boolean  Crypto_Hsm_Host_IsBusy(void)
{
    boolean bCommandInProgress;

    SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    bCommandInProgress = Crypto_Hsm_bCommandInProgress;
    SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();

    /*@violates @ref Crypto_HsmHost_c_REF_4 Violates MISRA 2004 Required Rule 11.1, cast from unsigned int to pointer*/
    /*@violates @ref Crypto_HsmHost_c_REF_5 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed between a pointer type and an integral type*/
    /*@violates @ref Crypto_HsmHost_c_REF_8 Violates MISRA 2004 Required Rule 10.3, The value of a complex expression of integer type*/
    if (bCommandInProgress == TRUE) {
        if (Crypto_HsmMailboxCanReadToken(HSM_MAILBOX_NR) == (Std_ReturnType)E_NOT_OK) {
            return TRUE;
        }
    }
    return FALSE;
}

Std_ReturnType Crypto_Hsm_Host_GetResultToken(uint32 *pResultToken)
{
    Std_ReturnType RetVal = E_NOT_OK;
    boolean bCommandInProgress;

    SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    bCommandInProgress = Crypto_Hsm_bCommandInProgress;
    SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();

    if (bCommandInProgress == TRUE) {
        if (Crypto_HsmMailboxCanReadToken(HSM_MAILBOX_NR) == E_OK) {
            RetVal = Crypto_HsmMailboxReadToken(pResultToken, HSM_MAILBOX_NR);
        } else {
            RetVal = E_NOT_OK;
        }
    }
    return RetVal;
}

Hsm_StatusType Crypto_Hsm_Host_Hash(CRYPTO_HSM_ALGO_E AlgoType, const uint8 *pInputData, uint32 u32InPutLen, uint8 *pOutPutHash, boolean bIsSync)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint32 u32DigistLen;
    uint8 u32HashType;

    RetVal = Crypto_Hsm_Host_GetHashType(AlgoType, &u32HashType, &u32DigistLen);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_Hash(&CommandToken, u32HashType, TRUE, TRUE, (const uint32)pInputData, u32InPutLen);
    HsmToken_Command_Hash_SetTotalMessageLength(&CommandToken, u32InPutLen);
    if (bIsSync == TRUE) {
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
        if (RetVal != HSM_HOST_E_OK) {
            return RetVal;
        }
        HsmToken_Result_Hash_CopyDigest(&ResultToken, u32DigistLen, pOutPutHash);
    } else {
        return Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, FALSE);
    }

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_HashStart(CRYPTO_HSM_ALGO_E AlgoType, const uint8 *pInputData, uint32 u32InPutLen, boolean bIsSync)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint8 u32HashType;
    uint32 u32DigistLen;
    uint32 u32DigistTempLen;
    uint32 u32BlockSize;

    RetVal = Crypto_Hsm_Host_GetHashType(AlgoType, &u32HashType, &u32DigistLen);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    Crypto_Hsm_HashDataLen = 0;
    Crypto_Hsm_HashLastDataLen = 0;
    Crypto_Hsm_bHashStarted = FALSE;
    if (0U == u32InPutLen) {
        return HSM_HOST_E_OK;
    }
    if (pInputData == NULL_PTR) {
        return HSM_HOST_E_INVALID_PARAMETER;
    }
    if (u32HashType == HSMTOKEN_HASH_ALGORITHM_SHA384 || u32HashType == HSMTOKEN_HASH_ALGORITHM_SHA512) {
        u32BlockSize = 128;
    } else {
        u32BlockSize = 64;
    }
    if (u32HashType == HSMTOKEN_HASH_ALGORITHM_SHA224) {
        u32DigistTempLen = 32;
    } else if (u32HashType == HSMTOKEN_HASH_ALGORITHM_SHA384) {
        u32DigistTempLen = 64;
    } else {
        u32DigistTempLen = u32DigistLen;
    }
    if (u32InPutLen > u32BlockSize) {
        if (u32InPutLen % u32BlockSize != 0U) {
            memcpy(Crypto_Hsm_HashLastData, (const void *)(pInputData + (u32InPutLen - (u32InPutLen % u32BlockSize))), u32InPutLen % u32BlockSize);
            Crypto_Hsm_HashLastDataLen = u32InPutLen % u32BlockSize;
        } else {
            memcpy(Crypto_Hsm_HashLastData, (const void *)(pInputData + (u32InPutLen - u32BlockSize)), u32BlockSize);
            Crypto_Hsm_HashLastDataLen = u32BlockSize;
        }
    } else {
        memcpy(Crypto_Hsm_HashLastData, (const void *)pInputData, u32InPutLen);
        Crypto_Hsm_HashLastDataLen = u32InPutLen;
        return HSM_HOST_E_OK;
    }

    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_Hash(&CommandToken, u32HashType, TRUE, FALSE, (const uint32)pInputData, u32InPutLen - Crypto_Hsm_HashLastDataLen);
    Crypto_Hsm_bHashStarted = TRUE;
    if (bIsSync == TRUE) {
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
        if (RetVal != HSM_HOST_E_OK) {
            return RetVal;
        }
        Crypto_Hsm_HashDataLen = u32InPutLen - Crypto_Hsm_HashLastDataLen;
        Crypto_Memset(Crypto_Hsm_HashDigest, 0, sizeof(Crypto_Hsm_HashDigest));
        HsmToken_Result_Hash_CopyDigest(&ResultToken, u32DigistTempLen, Crypto_Hsm_HashDigest);
    } else {
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, FALSE);
        if (RetVal == HSM_HOST_E_OK) {
            Crypto_Hsm_HashDataLen = u32InPutLen - Crypto_Hsm_HashLastDataLen;
        }
        return RetVal;
    }

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_HashUpdate(CRYPTO_HSM_ALGO_E AlgoType, const uint8 *pInputData, uint32 u32InPutLen, boolean bIsSync)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint8 u32HashType;
    uint32 u32DigistLen;
    uint32 u32DigistTempLen;
    uint32 u32BlockSize;
    uint8 HashBlock[128] = {0};
    uint8 *pHashData = (uint8 *)pInputData;

    RetVal = Crypto_Hsm_Host_GetHashType(AlgoType, &u32HashType, &u32DigistLen);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    if (u32HashType == HSMTOKEN_HASH_ALGORITHM_SHA384 || u32HashType == HSMTOKEN_HASH_ALGORITHM_SHA512) {
        u32BlockSize = 128;
    } else {
        u32BlockSize = 64;
    }
    if (u32HashType == HSMTOKEN_HASH_ALGORITHM_SHA224) {
        u32DigistTempLen = 32;
    } else if (u32HashType == HSMTOKEN_HASH_ALGORITHM_SHA384) {
        u32DigistTempLen = 64;
    } else {
        u32DigistTempLen = u32DigistLen;
    }
    if (Crypto_Hsm_HashLastDataLen > 0U) {
        memcpy(HashBlock, Crypto_Hsm_HashLastData, Crypto_Hsm_HashLastDataLen);
        if (u32InPutLen + Crypto_Hsm_HashLastDataLen > u32BlockSize) {
            memcpy(HashBlock + Crypto_Hsm_HashLastDataLen, pHashData, u32BlockSize - Crypto_Hsm_HashLastDataLen);
            Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
            if (Crypto_Hsm_bHashStarted == FALSE) {
                HsmToken_Command_Hash(&CommandToken, u32HashType, TRUE, FALSE, (const uint32)HashBlock, u32BlockSize);
                Crypto_Hsm_bHashStarted = TRUE;
            } else {
                HsmToken_Command_Hash(&CommandToken, u32HashType, FALSE, FALSE, (const uint32)HashBlock, u32BlockSize);
                HsmToken_Command_Hash_CopyDigest(&CommandToken, Crypto_Hsm_HashDigest, u32DigistTempLen);
            }
            RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
            if (RetVal != HSM_HOST_E_OK) {
                return RetVal;
            }
            Crypto_Hsm_HashDataLen += u32BlockSize;
            Crypto_Memset(Crypto_Hsm_HashDigest, 0, sizeof(Crypto_Hsm_HashDigest));
            HsmToken_Result_Hash_CopyDigest(&ResultToken, u32DigistTempLen, Crypto_Hsm_HashDigest);
            pHashData += (u32BlockSize - Crypto_Hsm_HashLastDataLen);
            u32InPutLen -= (u32BlockSize - Crypto_Hsm_HashLastDataLen);
        } else {
            memcpy(HashBlock + Crypto_Hsm_HashLastDataLen, pHashData, u32InPutLen);
            memcpy(Crypto_Hsm_HashLastData, HashBlock, Crypto_Hsm_HashLastDataLen + u32InPutLen);
            Crypto_Hsm_HashLastDataLen += u32InPutLen;
            return HSM_HOST_E_OK;
        }
    }
    if (u32InPutLen > u32BlockSize) {
        if (u32InPutLen % u32BlockSize != 0U) {
            memcpy(Crypto_Hsm_HashLastData, (const void *)(pHashData + (u32InPutLen - (u32InPutLen % u32BlockSize))), u32InPutLen % u32BlockSize);
            Crypto_Hsm_HashLastDataLen = u32InPutLen % u32BlockSize;
        } else {
            memcpy(Crypto_Hsm_HashLastData, (const void *)(pHashData + (u32InPutLen - u32BlockSize)), u32BlockSize);
            Crypto_Hsm_HashLastDataLen = u32BlockSize;
        }
    } else {
        memcpy(Crypto_Hsm_HashLastData, (const void *)pHashData, u32InPutLen);
        Crypto_Hsm_HashLastDataLen = u32InPutLen;
        return HSM_HOST_E_OK;
    }

    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    if (Crypto_Hsm_bHashStarted == FALSE) {
        HsmToken_Command_Hash(&CommandToken, u32HashType, TRUE, FALSE, (const uint32)pHashData, u32InPutLen - Crypto_Hsm_HashLastDataLen);
        Crypto_Hsm_bHashStarted = TRUE;
    } else {
        HsmToken_Command_Hash(&CommandToken, u32HashType, FALSE, FALSE, (const uint32)pHashData, u32InPutLen - Crypto_Hsm_HashLastDataLen);
        HsmToken_Command_Hash_CopyDigest(&CommandToken, Crypto_Hsm_HashDigest, u32DigistTempLen);
    }
    if (bIsSync == TRUE) {
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
        if (RetVal != HSM_HOST_E_OK) {
            return RetVal;
        }
        Crypto_Hsm_HashDataLen += (u32InPutLen - Crypto_Hsm_HashLastDataLen);
        Crypto_Memset(Crypto_Hsm_HashDigest, 0, sizeof(Crypto_Hsm_HashDigest));
        HsmToken_Result_Hash_CopyDigest(&ResultToken, u32DigistTempLen, Crypto_Hsm_HashDigest);
    } else {
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, FALSE);
        if (RetVal == HSM_HOST_E_OK) {
            Crypto_Hsm_HashDataLen += (u32InPutLen - Crypto_Hsm_HashLastDataLen);
        }
        return RetVal;
    }

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_HashFinal(CRYPTO_HSM_ALGO_E AlgoType, const uint8 *pInputData, uint32 u32InPutLen, uint8 *pOutPutHash, boolean bIsSync)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint8 u32HashType;
    uint32 u32DigistLen;
    uint32 u32DigistTempLen;
    uint32 u32BlockSize;
    uint8 HashBlock[128] = {0};
    uint8 *pHashData = (uint8 *)pInputData;

    RetVal = Crypto_Hsm_Host_GetHashType(AlgoType, &u32HashType, &u32DigistLen);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    if (u32HashType == HSMTOKEN_HASH_ALGORITHM_SHA384 || u32HashType == HSMTOKEN_HASH_ALGORITHM_SHA512) {
        u32BlockSize = 128;
    } else {
        u32BlockSize = 64;
    }
    if (u32HashType == HSMTOKEN_HASH_ALGORITHM_SHA224) {
        u32DigistTempLen = 32;
    } else if (u32HashType == HSMTOKEN_HASH_ALGORITHM_SHA384) {
        u32DigistTempLen = 64;
    } else {
        u32DigistTempLen = u32DigistLen;
    }
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    if (Crypto_Hsm_HashLastDataLen > 0U) {
        memcpy(HashBlock, Crypto_Hsm_HashLastData, Crypto_Hsm_HashLastDataLen);
        if (u32InPutLen + Crypto_Hsm_HashLastDataLen > u32BlockSize) {
            memcpy(HashBlock + Crypto_Hsm_HashLastDataLen, pHashData, u32BlockSize - Crypto_Hsm_HashLastDataLen);
            if (Crypto_Hsm_bHashStarted == FALSE) {
                HsmToken_Command_Hash(&CommandToken, u32HashType, TRUE, FALSE, (const uint32)HashBlock, u32BlockSize);
                Crypto_Hsm_bHashStarted = TRUE;
            } else {
                HsmToken_Command_Hash(&CommandToken, u32HashType, FALSE, FALSE, (const uint32)HashBlock, u32BlockSize);
                HsmToken_Command_Hash_CopyDigest(&CommandToken, Crypto_Hsm_HashDigest, u32DigistTempLen);
            }
            RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
            if (RetVal != HSM_HOST_E_OK) {
                return RetVal;
            }
            Crypto_Hsm_HashDataLen += u32BlockSize;
            Crypto_Memset(Crypto_Hsm_HashDigest, 0, sizeof(Crypto_Hsm_HashDigest));
            HsmToken_Result_Hash_CopyDigest(&ResultToken, u32DigistTempLen, Crypto_Hsm_HashDigest);
            pHashData += (u32BlockSize - Crypto_Hsm_HashLastDataLen);
            u32InPutLen -= (u32BlockSize - Crypto_Hsm_HashLastDataLen);
        } else {
            memcpy(HashBlock + Crypto_Hsm_HashLastDataLen, pHashData, u32InPutLen);
            memcpy(Crypto_Hsm_HashLastData, HashBlock, Crypto_Hsm_HashLastDataLen + u32InPutLen);
            Crypto_Hsm_HashLastDataLen += u32InPutLen;
            if (Crypto_Hsm_bHashStarted == FALSE) {
                HsmToken_Command_Hash(&CommandToken, u32HashType, TRUE, TRUE, (const uint32)Crypto_Hsm_HashLastData, Crypto_Hsm_HashLastDataLen);
                Crypto_Hsm_bHashStarted = TRUE;
            } else {
                HsmToken_Command_Hash(&CommandToken, u32HashType, FALSE, TRUE, (const uint32)Crypto_Hsm_HashLastData, Crypto_Hsm_HashLastDataLen);
                HsmToken_Command_Hash_CopyDigest(&CommandToken, Crypto_Hsm_HashDigest, u32DigistTempLen);
            }
            Crypto_Hsm_HashDataLen += Crypto_Hsm_HashLastDataLen;
            HsmToken_Command_Hash_SetTotalMessageLength(&CommandToken, Crypto_Hsm_HashDataLen);
            RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, bIsSync);
            if (RetVal != HSM_HOST_E_OK) {
                return RetVal;
            }
            if (bIsSync == TRUE) {
                HsmToken_Result_Hash_CopyDigest(&ResultToken, u32DigistLen, pOutPutHash);
            }
            return HSM_HOST_E_OK;
        }
    }

    if (Crypto_Hsm_bHashStarted == FALSE) {
        HsmToken_Command_Hash(&CommandToken, u32HashType, TRUE, TRUE, (const uint32)pHashData, u32InPutLen);
        Crypto_Hsm_bHashStarted = TRUE;
    } else {
        HsmToken_Command_Hash(&CommandToken, u32HashType, FALSE, TRUE, (const uint32)pHashData, u32InPutLen);
        HsmToken_Command_Hash_CopyDigest(&CommandToken, Crypto_Hsm_HashDigest, u32DigistTempLen);
    }
    Crypto_Hsm_HashDataLen += u32InPutLen;
    HsmToken_Command_Hash_SetTotalMessageLength(&CommandToken, Crypto_Hsm_HashDataLen);
    if (bIsSync == TRUE) {
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
        if (RetVal != HSM_HOST_E_OK) {
            return RetVal;
        }
        Crypto_Memset(Crypto_Hsm_HashDigest, 0, sizeof(Crypto_Hsm_HashDigest));
        HsmToken_Result_Hash_CopyDigest(&ResultToken, u32DigistLen, pOutPutHash);
    } else {
        return Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, FALSE);
    }

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_HMacGenerate(CRYPTO_HSM_ALGO_E AlgoType, uint32 u32KeyID, const uint8 *pInputData, uint32 u32InPutLen, uint8 *pOutPutMac, boolean bIsSync)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint32 u32DigistLen;
    uint8 u32MacType;

    RetVal = Crypto_Hsm_Host_GetMacType(AlgoType, &u32MacType, &u32DigistLen);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_Mac(&CommandToken, u32MacType, TRUE, TRUE, (const uint32)pInputData, u32InPutLen);
    HsmToken_Command_Mac_SetTotalMessageLength(&CommandToken, u32InPutLen);
    HsmToken_Command_Mac_SetASLoadKey(&CommandToken, u32KeyID);
    if (bIsSync == TRUE) {
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
        if (RetVal != HSM_HOST_E_OK) {
            return RetVal;
        }
        HsmToken_Result_Hash_CopyDigest(&ResultToken, u32DigistLen, pOutPutMac);
    } else {
        return Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, FALSE);
    }

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_HMacVerify(CRYPTO_HSM_ALGO_E AlgoType, uint32 u32KeyID, const uint8 *pInputData, uint32 u32InPutLen, const uint8 *pInPutMac, boolean bIsSync)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint32 u32DigistLen;
    uint8 u32MacType;

    RetVal = Crypto_Hsm_Host_GetMacType(AlgoType, &u32MacType, &u32DigistLen);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_Mac(&CommandToken, u32MacType, TRUE, TRUE, (const uint32)pInputData, u32InPutLen);
    HsmToken_Command_Mac_SetTotalMessageLength(&CommandToken, u32InPutLen);
    HsmToken_Command_Mac_SetASLoadKey(&CommandToken, u32KeyID);
    HsmToken_Command_Mac_CopyMAC(&CommandToken, pInPutMac, u32DigistLen);
    if (bIsSync == TRUE) {
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
        if (RetVal != HSM_HOST_E_OK) {
            return RetVal;
        }
    } else {
        return Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, FALSE);
    }

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_MacStart(CRYPTO_HSM_ALGO_E AlgoType, uint32 u32KeyID, const uint8 *pInputData, uint32 u32InPutLen, boolean bIsSync)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint8 u32MacType;
    uint32 u32DigistLen;
    uint32 u32BlockSize;

    RetVal = Crypto_Hsm_Host_GetMacType(AlgoType, &u32MacType, &u32DigistLen);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    Crypto_Hsm_MacDataLen = 0;
    Crypto_Hsm_MacLastDataLen = 0;
    Crypto_Hsm_bMacStarted = FALSE;

    u32BlockSize = Crypto_Hsm_Host_GetMacBlockSize(u32MacType);
    RetVal = Crypto_Hsm_Host_AllocMacAsset(AlgoType, &Crypto_Hsm_MacTempAssetID); /* PRQA S 4461 */
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    memset(Crypto_Hsm_MacLastData, 0, u32BlockSize);
    if (u32InPutLen > u32BlockSize) {
        if (u32InPutLen % u32BlockSize != 0U) {
            memcpy(Crypto_Hsm_MacLastData, (const void *)(pInputData + (u32InPutLen - (u32InPutLen % u32BlockSize))), u32InPutLen % u32BlockSize);
            Crypto_Hsm_MacLastDataLen = u32InPutLen % u32BlockSize;
        } else {
            memcpy(Crypto_Hsm_MacLastData, (const void *)(pInputData + (u32InPutLen - u32BlockSize)), u32BlockSize);
            Crypto_Hsm_MacLastDataLen = u32BlockSize;
        }
    } else {
        memcpy(Crypto_Hsm_MacLastData, (const void *)pInputData, u32InPutLen);
        Crypto_Hsm_MacLastDataLen = u32InPutLen;
        return HSM_HOST_E_OK;
    }

    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_Mac(&CommandToken, u32MacType, TRUE, FALSE, (const uint32)pInputData, u32InPutLen - Crypto_Hsm_MacLastDataLen);
    HsmToken_Command_Mac_SetASLoadKey(&CommandToken, u32KeyID);
    HsmToken_Command_Mac_SetASTempMAC(&CommandToken, Crypto_Hsm_MacTempAssetID);
    Crypto_Hsm_bMacStarted = TRUE;
    if (bIsSync == TRUE) {
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
        if (RetVal != HSM_HOST_E_OK) {
            Crypto_Hsm_Host_AssetFree(Crypto_Hsm_MacTempAssetID);
            return RetVal;
        }
        Crypto_Hsm_MacDataLen = u32InPutLen - Crypto_Hsm_MacLastDataLen;
    } else {
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, FALSE);
        if (RetVal == HSM_HOST_E_OK) {
            Crypto_Hsm_MacDataLen = u32InPutLen - Crypto_Hsm_MacLastDataLen;
        }
        return RetVal;
    }

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_MacUpdate(CRYPTO_HSM_ALGO_E AlgoType, uint32 u32KeyID, const uint8 *pInputData, uint32 u32InPutLen, boolean bIsSync)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint8 u32MacType;
    uint32 u32DigistLen;
    uint32 u32BlockSize;
    uint8 MacBlock[128] = {0};
    uint8 *pMacData = (uint8 *)pInputData;

    RetVal = Crypto_Hsm_Host_GetMacType(AlgoType, &u32MacType, &u32DigistLen);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    u32BlockSize = Crypto_Hsm_Host_GetMacBlockSize(u32MacType);
    if (Crypto_Hsm_MacLastDataLen > 0U) {
        memcpy(MacBlock, Crypto_Hsm_MacLastData, Crypto_Hsm_MacLastDataLen);
        if (u32InPutLen + Crypto_Hsm_MacLastDataLen > u32BlockSize) {
            memcpy(MacBlock + Crypto_Hsm_MacLastDataLen, pMacData, u32BlockSize - Crypto_Hsm_MacLastDataLen);
            RetVal = Crypto_Hsm_Host_MacProcessBlock(&CommandToken, &ResultToken, u32MacType, u32KeyID,
                                                     (const uint32)MacBlock, u32BlockSize);
            if (RetVal != HSM_HOST_E_OK) {
                Crypto_Hsm_Host_AssetFree(Crypto_Hsm_MacTempAssetID);
                return RetVal;
            }
            Crypto_Hsm_MacDataLen += u32BlockSize;
            pMacData += (u32BlockSize - Crypto_Hsm_MacLastDataLen);
            u32InPutLen -= (u32BlockSize - Crypto_Hsm_MacLastDataLen);
        } else {
            memcpy(MacBlock + Crypto_Hsm_MacLastDataLen, pMacData, u32InPutLen);
            memset(Crypto_Hsm_MacLastData, 0, u32BlockSize);
            memcpy(Crypto_Hsm_MacLastData, MacBlock, Crypto_Hsm_MacLastDataLen + u32InPutLen);
            Crypto_Hsm_MacLastDataLen += u32InPutLen;
            return HSM_HOST_E_OK;
        }
    }
    if (u32InPutLen > u32BlockSize) {
        if (u32InPutLen % u32BlockSize != 0U) {
            memset(Crypto_Hsm_MacLastData, 0, u32BlockSize);
            memcpy(Crypto_Hsm_MacLastData, (const void *)(pMacData + (u32InPutLen - (u32InPutLen % u32BlockSize))), u32InPutLen % u32BlockSize);
            Crypto_Hsm_MacLastDataLen = u32InPutLen % u32BlockSize;
        } else {
            memset(Crypto_Hsm_MacLastData, 0, u32BlockSize);
            memcpy(Crypto_Hsm_MacLastData, (const void *)(pMacData + (u32InPutLen - u32BlockSize)), u32BlockSize);
            Crypto_Hsm_MacLastDataLen = u32BlockSize;
        }
    } else {
        memset(Crypto_Hsm_MacLastData, 0, u32BlockSize);
        memcpy(Crypto_Hsm_MacLastData, (const void *)pMacData, u32InPutLen);
        Crypto_Hsm_MacLastDataLen = u32InPutLen;
        return HSM_HOST_E_OK;
    }

    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    if (Crypto_Hsm_bMacStarted == FALSE) {
        HsmToken_Command_Mac(&CommandToken, u32MacType, TRUE, FALSE, (const uint32)pMacData, u32InPutLen - Crypto_Hsm_MacLastDataLen);
        Crypto_Hsm_bMacStarted = TRUE;
    } else {
        HsmToken_Command_Mac(&CommandToken, u32MacType, FALSE, FALSE, (const uint32)pMacData, u32InPutLen - Crypto_Hsm_MacLastDataLen);
    }
    HsmToken_Command_Mac_SetASLoadKey(&CommandToken, u32KeyID);
    HsmToken_Command_Mac_SetASTempMAC(&CommandToken, Crypto_Hsm_MacTempAssetID);
    if (bIsSync == TRUE) {
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
        if (RetVal != HSM_HOST_E_OK) {
            Crypto_Hsm_Host_AssetFree(Crypto_Hsm_MacTempAssetID);
            return RetVal;
        }
        Crypto_Hsm_MacDataLen += (u32InPutLen - Crypto_Hsm_MacLastDataLen);
    } else {
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, FALSE);
        if (RetVal == HSM_HOST_E_OK) {
            Crypto_Hsm_MacDataLen += (u32InPutLen - Crypto_Hsm_MacLastDataLen);
        }
        return RetVal;
    }

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_MacFinal(CRYPTO_HSM_ALGO_E AlgoType, uint32 u32KeyID, const uint8 *pInputData, uint32 u32InPutLen, uint8 *pOutPutMac, boolean bIsVerify, boolean bIsSync)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint8 u32MacType;
    uint32 u32DigistLen;
    uint32 u32BlockSize;
    uint8 MacBlock[128] = {0};
    uint8 *pMacData = (uint8 *)pInputData;
    uint8 cmac_pad[16] = {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    boolean bIsCmac;
    uint32 u32PadLen;
    uint32 u32Remainder;

    RetVal = Crypto_Hsm_Host_GetMacType(AlgoType, &u32MacType, &u32DigistLen);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    u32BlockSize = Crypto_Hsm_Host_GetMacBlockSize(u32MacType);
    bIsCmac = (boolean)((u32MacType == HSMTOKEN_MAC_ALGORITHM_AES_CMAC || u32MacType == HSMTOKEN_MAC_ALGORITHM_AES_CBC_MAC) ? TRUE : FALSE);

    /* Step 1: Merge buffered last data with new input */
    if (Crypto_Hsm_MacLastDataLen > 0U) {
        memcpy(MacBlock, Crypto_Hsm_MacLastData, Crypto_Hsm_MacLastDataLen);
        if (u32InPutLen + Crypto_Hsm_MacLastDataLen > u32BlockSize) {
            /* Merged data exceeds one block: flush one intermediate block */
            memcpy(MacBlock + Crypto_Hsm_MacLastDataLen, pMacData, u32BlockSize - Crypto_Hsm_MacLastDataLen);
            RetVal = Crypto_Hsm_Host_MacProcessBlock(&CommandToken, &ResultToken, u32MacType, u32KeyID,
                                                     (const uint32)MacBlock, u32BlockSize);
            if (RetVal != HSM_HOST_E_OK) {
                Crypto_Hsm_Host_AssetFree(Crypto_Hsm_MacTempAssetID);
                return RetVal;
            }
            Crypto_Hsm_MacDataLen += u32BlockSize;
            pMacData += (u32BlockSize - Crypto_Hsm_MacLastDataLen);
            u32InPutLen -= (u32BlockSize - Crypto_Hsm_MacLastDataLen);
        } else {
            /* Merged data fits within one block: finalize directly */
            memcpy(MacBlock + Crypto_Hsm_MacLastDataLen, pMacData, u32InPutLen);
            pMacData = MacBlock;
            u32InPutLen = Crypto_Hsm_MacLastDataLen + u32InPutLen;
        }
    }

    /* Step 2: Process remaining input after buffer merge */
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    if (bIsCmac == TRUE) {
        u32Remainder = u32InPutLen % u32BlockSize;
        if (u32Remainder != 0U) {
            /* Partial last block: copy tail + pad */
            u32PadLen = u32BlockSize - u32Remainder;
            memcpy(Crypto_Hsm_MacLastData, (const void *)(pMacData + (u32InPutLen - u32Remainder)), u32Remainder);
            memcpy(Crypto_Hsm_MacLastData + u32Remainder, cmac_pad, u32PadLen);
            /* Process full blocks before the padded last block */
            if (u32InPutLen > u32BlockSize) {
                RetVal = Crypto_Hsm_Host_MacProcessBlock(&CommandToken, &ResultToken, u32MacType, u32KeyID,
                                                         (const uint32)pMacData, u32InPutLen - u32Remainder);
                if (RetVal != HSM_HOST_E_OK) {
                    Crypto_Hsm_Host_AssetFree(Crypto_Hsm_MacTempAssetID);
                    return RetVal;
                }
            }
            /* Finalize with the padded last block */
            Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
            HsmToken_Command_Hash_SetTotalMessageLength(&CommandToken, u32PadLen);
            RetVal = Crypto_Hsm_Host_MacFinalExchange(&CommandToken, &ResultToken, u32MacType, u32KeyID,
                                                       (const uint32)Crypto_Hsm_MacLastData, u32BlockSize,
                                                       pOutPutMac, u32DigistLen, bIsVerify, bIsSync);
        } else if (u32InPutLen == 0U) {
            /* Empty input with CMAC: use full padding block */
            memset(Crypto_Hsm_MacLastData, 0, u32BlockSize);
            memcpy(Crypto_Hsm_MacLastData, cmac_pad, u32BlockSize);
            if (Crypto_Hsm_bMacStarted == FALSE) {
                HsmToken_Command_Mac(&CommandToken, u32MacType, TRUE, TRUE, (const uint32)Crypto_Hsm_MacLastData, u32BlockSize);
                Crypto_Hsm_bMacStarted = TRUE;
            } else {
                Crypto_Hsm_Host_AssetFree(Crypto_Hsm_MacTempAssetID);
                return HSM_HOST_E_INVALID_PARAMETER;
            }
            HsmToken_Command_Mac_SetASLoadKey(&CommandToken, u32KeyID);
            HsmToken_Command_Hash_SetTotalMessageLength(&CommandToken, 0xf);
            if (bIsVerify == TRUE) {
                HsmToken_Command_Mac_CopyMAC(&CommandToken, pOutPutMac, u32DigistLen);
            }
            RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, bIsSync);
            if (RetVal != HSM_HOST_E_OK) {
                Crypto_Hsm_Host_AssetFree(Crypto_Hsm_MacTempAssetID);
                return RetVal;
            }
            if ((bIsVerify == FALSE) && (bIsSync == TRUE)) {
                HsmToken_Result_Hash_CopyDigest(&ResultToken, u32DigistLen, pOutPutMac);
            }
        } else {
            /* Block-aligned CMAC input */
            RetVal = Crypto_Hsm_Host_MacFinalExchange(&CommandToken, &ResultToken, u32MacType, u32KeyID,
                                                       (const uint32)pMacData, u32InPutLen,
                                                       pOutPutMac, u32DigistLen, bIsVerify, bIsSync);
        }
    } else {
        /* HMAC path */
        Crypto_Hsm_MacDataLen += u32InPutLen;
        HsmToken_Command_Hash_SetTotalMessageLength(&CommandToken, Crypto_Hsm_MacDataLen);
        RetVal = Crypto_Hsm_Host_MacFinalExchange(&CommandToken, &ResultToken, u32MacType, u32KeyID,
                                                   (const uint32)pMacData, u32InPutLen,
                                                   pOutPutMac, u32DigistLen, bIsVerify, bIsSync);
    }
    if (RetVal != HSM_HOST_E_OK) {
        Crypto_Hsm_Host_AssetFree(Crypto_Hsm_MacTempAssetID);
        return RetVal;
    }
    if (bIsSync == TRUE) {
        Crypto_Hsm_Host_AssetFree(Crypto_Hsm_MacTempAssetID);
    }

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_CMacGenerate(CRYPTO_HSM_ALGO_E AlgoType, uint32 u32KeyID, uint8 *pInputData, uint32 u32InPutLen, uint8 *pOutPutMac, boolean bIsSync)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint32 u32DigistLen;
    uint32 u32BlockSize = 16;
    uint8 u32MacType;
    uint8 cmac_pad[16] = {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    uint32 i, j;
    uint32 u32TempMacID = 0;
    uint32 u32BlockNum = 0;

    RetVal = Crypto_Hsm_Host_GetMacType(AlgoType, &u32MacType, &u32DigistLen);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    if (u32InPutLen < CRYPTO_MAX_DATA_SIZE_IN_BYTES) {
        if ((u32InPutLen >= u32BlockSize) && ((u32InPutLen % u32BlockSize) == 0U)) {
            HsmToken_Command_Mac(&CommandToken, u32MacType, TRUE, TRUE, (const uint32)pInputData, u32InPutLen);
            HsmToken_Command_Mac_SetTotalMessageLength(&CommandToken, 0);
        } else if (u32InPutLen == 0U) {
            HsmToken_Command_Mac(&CommandToken, u32MacType, TRUE, TRUE, (const uint32)cmac_pad, u32BlockSize);
            HsmToken_Command_Mac_SetTotalMessageLength(&CommandToken, 0xf);
        } else {
            for (i = 0; i < (u32BlockSize - (u32InPutLen % u32BlockSize)); i++) {
                pInputData[u32InPutLen+i] = cmac_pad[i];
            }
            HsmToken_Command_Mac(&CommandToken, u32MacType, TRUE, TRUE, (const uint32)pInputData, u32InPutLen + u32BlockSize - (u32InPutLen % u32BlockSize));
            HsmToken_Command_Mac_SetTotalMessageLength(&CommandToken, u32BlockSize - (u32InPutLen % u32BlockSize));
        }
        HsmToken_Command_Mac_SetASLoadKey(&CommandToken, u32KeyID);
        if (bIsSync == TRUE) {
            RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
            if ((RetVal != E_OK) || ((ResultToken.W[0] & ((uint32)1U << 31))) != 0U) {
                return (Hsm_StatusType)((ResultToken.W[0] >> 24) & 0x7FU);
            }
            HsmToken_Result_Hash_CopyDigest(&ResultToken, u32DigistLen, pOutPutMac);
        } else {
            return Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, FALSE);
        }
    } else {
        RetVal = Crypto_Hsm_Host_AssetAlloc(CE_POLICY_CMAC | CE_POLICY_ALGO_CIPHER_AES | CE_POLICY_MAC_GENERATE | CE_POLICY_TEMP_MAC, u32DigistLen, &u32TempMacID);
        if (RetVal != HSM_HOST_E_OK) {
            return RetVal;
        }
        u32BlockNum = u32InPutLen / CRYPTO_MAX_BLOCK_SIZE_IN_BYTES;
        for (i = 0U; i < u32BlockNum - 1U; i++) {
            if (i == 0U) {
                HsmToken_Command_Mac(&CommandToken, u32MacType, TRUE, FALSE, (const uint32)(pInputData + i * CRYPTO_MAX_BLOCK_SIZE_IN_BYTES), CRYPTO_MAX_BLOCK_SIZE_IN_BYTES);
            } else {
                HsmToken_Command_Mac(&CommandToken, u32MacType, FALSE, FALSE, (const uint32)(pInputData + i * CRYPTO_MAX_BLOCK_SIZE_IN_BYTES), CRYPTO_MAX_BLOCK_SIZE_IN_BYTES);
            }
            HsmToken_Command_Mac_SetASLoadKey(&CommandToken, u32KeyID);
            HsmToken_Command_Mac_SetASTempMAC(&CommandToken, u32TempMacID);
            RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
            if ((RetVal != E_OK) || ((ResultToken.W[0] & ((uint32)1U << 31)) != 0U)) {
                (void)Crypto_Hsm_Host_AssetFree(u32TempMacID);
                return (Hsm_StatusType)((ResultToken.W[0] >> 24) & 0x7FU);
            }
            Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
        }
        if ((u32InPutLen % u32BlockSize) == 0U) {
            HsmToken_Command_Mac(&CommandToken, u32MacType, FALSE, TRUE, (const uint32)(pInputData + i * CRYPTO_MAX_BLOCK_SIZE_IN_BYTES), u32InPutLen - i * CRYPTO_MAX_BLOCK_SIZE_IN_BYTES);
            HsmToken_Command_Mac_SetTotalMessageLength(&CommandToken, 0);
        } else {
            for (j = 0; j < (u32BlockSize - (u32InPutLen % u32BlockSize)); j++) {
                pInputData[u32InPutLen+j] = cmac_pad[j];
            }
            HsmToken_Command_Mac(&CommandToken, u32MacType, FALSE, TRUE, (const uint32)(pInputData + i * CRYPTO_MAX_BLOCK_SIZE_IN_BYTES), u32InPutLen - i * CRYPTO_MAX_BLOCK_SIZE_IN_BYTES + u32BlockSize - (u32InPutLen % u32BlockSize));
            HsmToken_Command_Mac_SetTotalMessageLength(&CommandToken, u32BlockSize - (u32InPutLen % u32BlockSize));
        }
        HsmToken_Command_Mac_SetASLoadKey(&CommandToken, u32KeyID);
        HsmToken_Command_Mac_SetASTempMAC(&CommandToken, u32TempMacID);
        if (bIsSync == TRUE) {
            RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
            (void)Crypto_Hsm_Host_AssetFree(u32TempMacID);
            if ((RetVal != E_OK) || ((ResultToken.W[0] & ((uint32)1U << 31)) != 0U)) {
                return (Hsm_StatusType)((ResultToken.W[0] >> 24) & 0x7FU);
            }
            HsmToken_Result_Hash_CopyDigest(&ResultToken, u32DigistLen, pOutPutMac);
        } else {
            RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, FALSE);
            (void)Crypto_Hsm_Host_AssetFree(u32TempMacID);
            return RetVal;
        }
    }

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_CMacVerify(CRYPTO_HSM_ALGO_E AlgoType, uint32 u32KeyID, uint8 *pInputData, uint32 u32InPutLen, const uint8 *pInPutMac, boolean bIsSync)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint32 u32DigistLen;
    uint32 u32BlockSize = 16;
    uint8 u32MacType;
    uint8 cmac_pad[16] = {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    uint32 i, j;
    uint32 u32TempMacID = 0;
    uint32 u32BlockNum = 0;

    RetVal = Crypto_Hsm_Host_GetMacType(AlgoType, &u32MacType, &u32DigistLen);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    if (u32InPutLen < CRYPTO_MAX_DATA_SIZE_IN_BYTES) {
        if ((u32InPutLen >= u32BlockSize) && ((u32InPutLen % u32BlockSize) == 0U)) {
            HsmToken_Command_Mac(&CommandToken, u32MacType, TRUE, TRUE, (const uint32)pInputData, u32InPutLen);
            HsmToken_Command_Mac_SetTotalMessageLength(&CommandToken, 0);
        } else if (u32InPutLen == 0U) {
            HsmToken_Command_Mac(&CommandToken, u32MacType, TRUE, TRUE, (const uint32)cmac_pad, u32BlockSize);
            HsmToken_Command_Mac_SetTotalMessageLength(&CommandToken, 0xf);
        } else {
            for (i = 0; i < (u32BlockSize - (u32InPutLen % u32BlockSize)); i++) {
                pInputData[u32InPutLen+i] = cmac_pad[i];
            }
            HsmToken_Command_Mac(&CommandToken, u32MacType, TRUE, TRUE, (const uint32)pInputData, u32InPutLen + u32BlockSize - (u32InPutLen % u32BlockSize));
            HsmToken_Command_Mac_SetTotalMessageLength(&CommandToken, u32BlockSize - (u32InPutLen % u32BlockSize));
        }
        HsmToken_Command_Mac_SetASLoadKey(&CommandToken, u32KeyID);
        HsmToken_Command_Mac_CopyMAC(&CommandToken, pInPutMac, u32DigistLen);
        if (bIsSync == TRUE) {
            RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
            if (RetVal != HSM_HOST_E_OK) {
                return RetVal;
            }
        } else {
            return Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, FALSE);
        }
    } else {
        RetVal = Crypto_Hsm_Host_AssetAlloc(CE_POLICY_CMAC | CE_POLICY_ALGO_CIPHER_AES | CE_POLICY_MAC_VERIFY | CE_POLICY_TEMP_MAC, u32DigistLen, &u32TempMacID);
        if (RetVal != HSM_HOST_E_OK) {
            return RetVal;
        }
        u32BlockNum = u32InPutLen / CRYPTO_MAX_BLOCK_SIZE_IN_BYTES;
        for (i = 0U; i < u32BlockNum - 1U; i++) {
            if (i == 0U) {
                HsmToken_Command_Mac(&CommandToken, u32MacType, TRUE, FALSE, (const uint32)(pInputData + i * CRYPTO_MAX_BLOCK_SIZE_IN_BYTES), CRYPTO_MAX_BLOCK_SIZE_IN_BYTES);
            } else {
                HsmToken_Command_Mac(&CommandToken, u32MacType, FALSE, FALSE, (const uint32)(pInputData + i * CRYPTO_MAX_BLOCK_SIZE_IN_BYTES), CRYPTO_MAX_BLOCK_SIZE_IN_BYTES);
            }
            HsmToken_Command_Mac_SetASLoadKey(&CommandToken, u32KeyID);
            HsmToken_Command_Mac_SetASTempMAC(&CommandToken, u32TempMacID);
            RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
            if (RetVal != HSM_HOST_E_OK) {
                (void)Crypto_Hsm_Host_AssetFree(u32TempMacID);
                return RetVal;
            }
            Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
        }
        if ((u32InPutLen % u32BlockSize) == 0U) {
            HsmToken_Command_Mac(&CommandToken, u32MacType, FALSE, TRUE, (const uint32)(pInputData + i * CRYPTO_MAX_BLOCK_SIZE_IN_BYTES), u32InPutLen - i * CRYPTO_MAX_BLOCK_SIZE_IN_BYTES);
            HsmToken_Command_Mac_SetTotalMessageLength(&CommandToken, 0);
        } else {
            for (j = 0; j < (u32BlockSize - (u32InPutLen % u32BlockSize)); j++) {
                pInputData[u32InPutLen+j] = cmac_pad[j];
            }
            HsmToken_Command_Mac(&CommandToken, u32MacType, FALSE, TRUE, (const uint32)(pInputData + i * CRYPTO_MAX_BLOCK_SIZE_IN_BYTES), u32InPutLen - i * CRYPTO_MAX_BLOCK_SIZE_IN_BYTES + u32BlockSize - (u32InPutLen % u32BlockSize));
            HsmToken_Command_Mac_SetTotalMessageLength(&CommandToken, u32BlockSize - (u32InPutLen % u32BlockSize));
        }
        HsmToken_Command_Mac_SetASLoadKey(&CommandToken, u32KeyID);
        HsmToken_Command_Mac_SetASTempMAC(&CommandToken, u32TempMacID);
        HsmToken_Command_Mac_CopyMAC(&CommandToken, pInPutMac, u32DigistLen);
        if (bIsSync == TRUE) {
            RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
            (void)Crypto_Hsm_Host_AssetFree(u32TempMacID);
            if (RetVal != HSM_HOST_E_OK) {
                return RetVal;
            }
        } else {
            RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, FALSE);
            (void)Crypto_Hsm_Host_AssetFree(u32TempMacID);
            return RetVal;
        }
    }

    return HSM_HOST_E_OK;
}

#if 0
Hsm_StatusType Crypto_Hsm_Host_EcbEncrypt(uint32 u32KeyID, uint32 u32KeySize, uint8 *pInputData, uint32 u32InPutLen, uint8 *pOutPutData, boolean bIsSync)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;

    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_Crypto_Operation(&CommandToken, HSMTOKEN_CRYPTO_ALGO_AES, TOKEN_MODE_CIPHER_ECB, TRUE, u32InPutLen);
    HsmToken_Command_Crypto_SetDataAddresses(&CommandToken, (const uint32)pInputData, u32InPutLen, (const uint32)pOutPutData, u32InPutLen);
    HsmToken_Command_Crypto_SetASLoadKey(&CommandToken, u32KeyID);
    HsmToken_Command_Crypto_SetKeyLength(&CommandToken, u32KeySize);
    if (bIsSync) {
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
        if (RetVal != HSM_HOST_E_OK) {
            return RetVal;
        }
    } else {
        return Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, FALSE);
    }

    return HSM_HOST_E_OK;
}
#endif

Hsm_StatusType Crypto_Hsm_Host_Encrypt(CRYPTO_HSM_ENCRYPT_CTRL_S *pCryptoCtrl, const uint8 *pInputData, uint32 u32InPutLen, uint8 *pOutPutData, boolean bIsEncrypt, boolean bIsSync)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    uint8 Algorithm;
    uint8 Mode;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;

    switch (pCryptoCtrl->alg) {
        case CRYPTO_HSM_ALGO_CIPHER_AES:
            Algorithm = (uint8)HSMTOKEN_CRYPTO_ALGO_AES;
            break;
        case CRYPTO_HSM_ALGO_CIPHER_DES:
            Algorithm = (uint8)HSMTOKEN_CRYPTO_ALGO_3DES;
            break;
        default:
            RetVal = HSM_HOST_E_INVALID_PARAMETER;
            break;
    }
    if (RetVal == HSM_HOST_E_INVALID_PARAMETER) {
        return RetVal;
    }
    switch (pCryptoCtrl->workMode) {
        case CRYPTO_HSM_MODE_CIPHER_ECB:
            Mode = (uint8)TOKEN_MODE_CIPHER_ECB;
            break;
        case CRYPTO_HSM_MODE_CIPHER_CBC:
            Mode = (uint8)TOKEN_MODE_CIPHER_CBC;
            break;
        case CRYPTO_HSM_MODE_CIPHER_CTR:
            Mode = (uint8)TOKEN_MODE_CIPHER_CTR;
            break;
        case CRYPTO_HSM_MODE_CIPHER_ICM:
            Mode = (uint8)TOKEN_MODE_CIPHER_ICM;
            break;
        case CRYPTO_HSM_MODE_CIPHER_XTS:
            Mode = (uint8)TOKEN_MODE_CIPHER_XTS;
            break;
        default:
            RetVal = HSM_HOST_E_INVALID_PARAMETER;
            break;
    }
    if (RetVal == HSM_HOST_E_INVALID_PARAMETER) {
        return RetVal;
    }
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_Crypto_Operation(&CommandToken, Algorithm, Mode, bIsEncrypt, u32InPutLen);
    HsmToken_Command_Crypto_SetDataAddresses(&CommandToken, (const uint32)pInputData, u32InPutLen, (const uint32)pOutPutData, u32InPutLen);
    HsmToken_Command_Crypto_SetASLoadKey(&CommandToken, pCryptoCtrl->keyID);
    if (Mode == (uint8)TOKEN_MODE_CIPHER_XTS) {
        HsmToken_Command_Crypto_SetKeyLength(&CommandToken, pCryptoCtrl->keySize/2U);
    } else {
        HsmToken_Command_Crypto_SetKeyLength(&CommandToken, pCryptoCtrl->keySize);
    }
    if (Mode != (uint8)TOKEN_MODE_CIPHER_ECB) {
        HsmToken_Command_Crypto_CopyIV(&CommandToken, pCryptoCtrl->pIV);
    }
    if (bIsSync == TRUE) {
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
        if (RetVal != HSM_HOST_E_OK) {
            return RetVal;
        }
    } else {
        return Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, FALSE);
    }

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_AEAD_Encrypt(CRYPTO_HSM_AEAD_CTRL_S *pCryptoCtrl, const uint8 *pInputData, uint32 u32InPutLen, uint8 *pOutPutData, uint8 *pTagData, uint32 u32TagLen, boolean bIsEncrypt, boolean bIsSync)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    uint8 Algorithm;
    uint8 Mode;
    uint32 u32DataAlignedLen;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;

    Algorithm = (uint8)HSMTOKEN_CRYPTO_ALGO_AES;
    switch (pCryptoCtrl->workMode) {
        case CRYPTO_HSM_MODE_CIPHER_CCM:
            Mode = (uint8)TOKEN_MODE_CIPHER_CCM;
            break;
        case CRYPTO_HSM_MODE_CIPHER_GCM:
            Mode = (uint8)TOKEN_MODE_CIPHER_GCM;
            break;
        default:
            RetVal = HSM_HOST_E_INVALID_PARAMETER;
            break;
    }
    if (RetVal == HSM_HOST_E_INVALID_PARAMETER) {
        return RetVal;
    }
    u32DataAlignedLen = ((u32InPutLen + 15U) / 16U) * 16U;
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_Crypto_Operation(&CommandToken, Algorithm, Mode, bIsEncrypt, u32InPutLen);
    HsmToken_Command_Crypto_SetDataAddresses(&CommandToken, (const uint32)pInputData, u32DataAlignedLen, (const uint32)pOutPutData, u32DataAlignedLen);
    HsmToken_Command_Crypto_SetASLoadKey(&CommandToken, pCryptoCtrl->keyID);
    HsmToken_Command_Crypto_SetKeyLength(&CommandToken, pCryptoCtrl->keySize);
    if (Mode == (uint8)TOKEN_MODE_CIPHER_GCM) {
        HsmToken_Command_Crypto_SetGcmMode(&CommandToken, 3);
        HsmToken_Command_Crypto_CopyIV(&CommandToken, pCryptoCtrl->pNonce);
    } else {
        HsmToken_Command_Crypto_CopyNonce(&CommandToken, pCryptoCtrl->pNonce, pCryptoCtrl->NonceSize);
    }
    HsmToken_Command_Crypto_SetADAddress(&CommandToken, (const uint32)pCryptoCtrl->pAssociatedData, (const uint16)pCryptoCtrl->AssociatedDataLength);
    if (bIsEncrypt == FALSE) {
        HsmToken_Command_Crypto_CopyTag(&CommandToken, pTagData, u32TagLen);
    } else {
        HsmToken_Command_Crypto_SetTagLength(&CommandToken, u32TagLen);
    }
    if (bIsSync == TRUE) {
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
        if (RetVal != HSM_HOST_E_OK) {
            return RetVal;
        }
        HsmToken_Result_Crypto_CopyTag(&ResultToken, pTagData);
    } else {
        return Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, FALSE);
    }

    return HSM_HOST_E_OK;
}

#define HSM_DATA_SIZE_B2WB(x)  (4U*((x+31U)/32U))
#define HSM_DATA_WORD_B2WB(x)  (((x+31U)/32U))
#define HSM_DATA_SIZE_B2B(x)   ((x+7U)/8U)

static void *Crypto_Hsm_Host_ReverseMemCpy(void *Dest, const void *Src, uint32 Size)
{
    uint8 *dp = Dest;
    const uint8 *sp = Src;
    sp += (Size - 1U);
    while (Size-- != 0U) {
        *dp++ = *sp--;
    }
    return Dest;
}

static void Crypto_Hsm_Host_BigIntToHW(uint8 *BigInt_p, uint32 ModulusSizeBits, uint8 BeginItem, uint8 Items, uint8 *const Blob_p, uint32 CopySize)
{
    uint8 *ptr = (uint8 *)Blob_p;
    uint32 RemainingLength = (uint32)HSM_DATA_SIZE_B2WB((ModulusSizeBits));

    // Convert big integer from application to HW format
    // - Initialize header
    *ptr++ = (uint8)(ModulusSizeBits);
    *ptr++ = (uint8)(ModulusSizeBits >> 8);
    *ptr++ = (uint8)(BeginItem);
    *ptr++ = (uint8)(Items);
    (void)Crypto_Hsm_Host_ReverseMemCpy(ptr, BigInt_p, CopySize);
    RemainingLength -= CopySize;
    if (RemainingLength != 0U) {
        ptr += CopySize;
        Crypto_Memset(ptr, 0, RemainingLength);
    }
}

void Crypto_Hsm_Host_BigIntFromHW(uint8 *const Blob_p, uint8 *const Data_p)
{
    uint16 Size = *(uint16 *)Blob_p;

    (void)Crypto_Hsm_Host_ReverseMemCpy(Data_p, (Blob_p + 4U), (uint32)Size/8U);
}

Hsm_StatusType Crypto_Hsm_Host_RSA_SignVerify(uint32 u32KeyID, uint32 u32ModulusSizeBits, CRYPTO_HSM_RSA_SCHEME_E scheme, const uint8 *pDigestData, uint32 u32DigestLen, uint8 *pSignData, uint32 u32SignLen, boolean bIsSign, boolean bIsSync)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    uint8 u8Mode;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint8 sig_data[388];
    uint8 u8Mwords, u8Nwords, u8SaltSize;
    const uint32 *hashResult;
    uint8 *pOutputData;
    uint32 i;

    switch (scheme) {
        case CRYPTO_HSM_RSA_RSASSA_PKCS1_V15:
            if (bIsSign == TRUE) {
                u8Mode = HSMTOKEN_PKASSET_RSA_PKCS1V1_5_SIGN;
            } else {
                u8Mode = HSMTOKEN_PKASSET_RSA_PKCS1V1_5_VERIFY;
            }
            u8SaltSize = 0;
            break;
        case CRYPTO_HSM_RSA_RSASSA_PSS:
            if (bIsSign == TRUE) {
                u8Mode = HSMTOKEN_PKASSET_RSA_PSS_SIGN;
            } else {
                u8Mode = HSMTOKEN_PKASSET_RSA_PSS_VERIFY;
            }
            u8SaltSize = (uint8)u32DigestLen;
            break;
        default:
            RetVal = HSM_HOST_E_INVALID_PARAMETER;
            break;
    }
    if (RetVal == HSM_HOST_E_INVALID_PARAMETER) {
        return RetVal;
    }
    if (1024U == u32ModulusSizeBits) {
        u8Nwords = HSM_DATA_WORD_B2WB((1024U));
        if (bIsSign == TRUE) {
            u8Mwords = HSM_DATA_WORD_B2WB((1024U));
        } else {
            u8Mwords = HSM_DATA_WORD_B2WB((3U * 8U));
        }
    } else if (2048U == u32ModulusSizeBits) {
        u8Nwords = HSM_DATA_WORD_B2WB((2048U));
        if (bIsSign == TRUE) {
            u8Mwords = HSM_DATA_WORD_B2WB((2048U));
        } else {
            u8Mwords = HSM_DATA_WORD_B2WB((3U * 8U));
        }
    } else if (3072U == u32ModulusSizeBits) {
        u8Nwords = HSM_DATA_WORD_B2WB((3072U));
        if (bIsSign == TRUE) {
            u8Mwords = HSM_DATA_WORD_B2WB((3072U));
        } else {
            u8Mwords = HSM_DATA_WORD_B2WB((3U * 8U));
        }
    } else {
        return HSM_HOST_E_INVALID_PARAMETER;
    }
    if (bIsSign == FALSE) {
        Crypto_Hsm_Host_BigIntToHW(pSignData, u32ModulusSizeBits, 0, 1, sig_data, u32SignLen);
        pOutputData = sig_data;
    } else {
        pOutputData = Crypto_Hsm_RsaOutputData;
    }
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_Pk_Asset_Command(&CommandToken, u8Mode,
                                         u8Nwords, u8Mwords, u8SaltSize,
                                         u32KeyID, 0, 0, 0, 0,
                                         (const uint32)pOutputData, (uint16)(u32ModulusSizeBits / 8U + 4U));
    hashResult = (const uint32 *)pDigestData;
    for (i = 0; i < (u32DigestLen / 4U); i++) {
        CommandToken.W[12U + i] = hashResult[i];
    }
    CommandToken.W[3] |= u32DigestLen | ((uint32)1U << 30);
    if (bIsSync == TRUE) {
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
        if (RetVal != HSM_HOST_E_OK) {
            return RetVal;
        }
        if (bIsSign == TRUE) {
            Crypto_Hsm_Host_BigIntFromHW(pOutputData, pSignData);
        }
    } else {
        return Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, FALSE);
    }

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_GetRandomNumber(uint32 *pRandomNumber, uint32 u32Size, boolean bIsSync)
{
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;

    if (NULL_PTR == pRandomNumber || 0U == u32Size || (u32Size > HSM_RANDOM_MAX_BLK_SIZE)) {
        return RetVal;
    }
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_RandomNumber_Generate(&CommandToken, (uint16)u32Size, (uint32)pRandomNumber);
    if (bIsSync == TRUE) {
        RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
        if (RetVal != HSM_HOST_E_OK) {
            return RetVal;
        }
    } else {
        return Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, FALSE);
    }

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_KeyLoad(uint64 u64AssetPolicy, uint8 *pKey, uint32 u32KeySize, uint32 *pKeyID)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint32 u32KeyID;

    RetVal = Crypto_Hsm_Host_AssetAlloc(u64AssetPolicy, u32KeySize, &u32KeyID);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_AssetLoad_Plaintext(&CommandToken, u32KeyID);
    HsmToken_Command_AssetLoad_SetInput(&CommandToken, (const uint32)pKey, u32KeySize);
    RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
    if (RetVal != HSM_HOST_E_OK) {
        (void)Crypto_Hsm_Host_AssetFree(u32KeyID);
        return RetVal;
    }
    *pKeyID = u32KeyID;

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_KeyDerive(uint64 u64AssetPolicy, uint32 u32KeySize, uint32 u32PasswdKeyID, uint8 *pSalt, uint32 u32SaltSize, uint32 *pKeyID)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint32 u32KeyID;

    RetVal = Crypto_Hsm_Host_AssetAlloc(u64AssetPolicy, u32KeySize, &u32KeyID);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_AssetLoad_Derive(&CommandToken, u32KeyID, u32PasswdKeyID, FALSE, FALSE);
    HsmToken_Command_AssetLoad_SetInput(&CommandToken, (const uint32)pSalt, u32SaltSize);
    HsmToken_Command_AssetLoad_SetOutput(&CommandToken, 0, 0);
    HsmToken_Command_AssetLoad_SetAad(&CommandToken, AssociatedData, sizeof(AssociatedData));
    RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
    if (RetVal != HSM_HOST_E_OK) {
        (void)Crypto_Hsm_Host_AssetFree(u32KeyID);
        return RetVal;
    }
    *pKeyID = u32KeyID;

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_OTPMonotonicCounterRead(uint32 *pCounterValue)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint32 u32AssetID = 0;
    uint8 u8CounterValue[16] = {0};
    uint32 u32CounterValue = 0;

    if (pCounterValue == NULL_PTR) {
        return HSM_HOST_E_INVALID_PARAMETER;
    }

    RetVal = Crypto_Hsm_Host_AssetSearch(32, &u32AssetID);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_OTPMonotonicCounter_Read(&CommandToken, u32AssetID, (uint32)&u8CounterValue, sizeof(u8CounterValue));
    RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
    if (RetVal != HSM_HOST_E_OK) {
        (void)Crypto_Hsm_Host_AssetFree(u32AssetID);
        return RetVal;
    }
    for (uint32 i = 0; i < sizeof(u8CounterValue); i++) {
        //printf("%02x ", u8CounterValue[i]);
        for (uint32 j = 0; j < 8; j++) {
            if ((u8CounterValue[i] & (1U << j)) != 0U) {
                u32CounterValue++;
            }
        }
    }
    //printf("\n");

    *pCounterValue = u32CounterValue;
    (void)Crypto_Hsm_Host_AssetFree(u32AssetID);

    return HSM_HOST_E_OK;
}

Hsm_StatusType Crypto_Hsm_Host_OTPMonotonicCounterIncrement(void)
{
    HsmToken_Command_t CommandToken;
    HsmToken_Result_t ResultToken;
    Hsm_StatusType RetVal = HSM_HOST_E_ERROR;
    uint32 u32AssetID = 0;

    RetVal = Crypto_Hsm_Host_AssetSearch(32, &u32AssetID);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }
    Crypto_Memset(&CommandToken, 0, sizeof(CommandToken));
    HsmToken_Command_OTPMonotonicCounter_Increment(&CommandToken, u32AssetID);
    HsmToken_Command_Identity(&CommandToken, 0x4F5A3647);
    RetVal = Crypto_Hsm_Host_TokenExchange(&CommandToken, &ResultToken, TRUE);
    (void)Crypto_Hsm_Host_AssetFree(u32AssetID);
    if (RetVal != HSM_HOST_E_OK) {
        return RetVal;
    }

    return HSM_HOST_E_OK;
}


#define CRYPTO_STOP_SEC_CODE
/**
* @violates @ref Crypto_HsmHost_c_REF_1 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_HsmHost_c_REF_2 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"
#ifdef __cplusplus
}
#endif
