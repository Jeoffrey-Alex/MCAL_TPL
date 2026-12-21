/**
*   @file       Crypto.h
*   @implements Crypto.h_Artifact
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

#ifndef CRYPTO_H
#define CRYPTO_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
* @section Crypto_h_REF_1
* Violates MISRA 2004 Required Rule 1.4, Identifier clash.
* This violation is due to the requirement that request to have a file version check.
*
* @section Crypto_h_REF_2
* Violates MISRA 2004 Required Rule 5.1, External identifiers shall be distinct.
* The used compilers use more than 31 chars for identifiers.
*
* @section Crypto_h_REF_3
* Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
* of a header file being included more than once. This comes from the order of includes in the .c file
* and from include dependencies. As a safe approach, any file must include all its dependencies.
* Header files are already protected against double inclusions. The inclusion of Crypto_MemMap.h is as
* per AUTOSAR requirement [SWS_MemMap_00003].
* @section Crypto_h_REF_4
* Violates MISRA 2004 Required Rule 8.8, Normally this will mean declaring an external identifier in a header file,
* that will be included in any file where the identifier is defined or used
* @section Crypto_h_REF_5
* Violates MISRA 2004 Required Rule 8.7, could define variable at block scope.
*/


/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/


#include "Mcal.h"
#include "Crypto_Cfg.h"
#include "Csm_Types.h"
#include "CryIf.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Crypto.h
*/
#define CRYPTO_VENDOR_ID                       212
#define CRYPTO_MODULE_ID                       114
/**
* @violates @ref Crypto_h_REF_1 Violates MISRA 2004 Required Rule 1.4,  Identifier clash
*/
/**
* @violates @ref Crypto_h_REF_2 Violates MISRA 2004 Required Rule 5.1, External identifiers shall be distinct.
*/
#define CRYPTO_AR_RELEASE_MAJOR_VERSION        4
/**
* @violates @ref Crypto_h_REF_1 Violates MISRA 2004 Required Rule 1.4,  Identifier clash
*/
/**
* @violates @ref Crypto_h_REF_2 Violates MISRA 2004 Required Rule 5.1, External identifiers shall be distinct.
*/
#define CRYPTO_AR_RELEASE_MINOR_VERSION        4
/**
* @violates @ref Crypto_h_REF_1 Violates MISRA 2004 Required Rule 1.4,  Identifier clash
*/
/**
* @violates @ref Crypto_h_REF_2 Violates MISRA 2004 Required Rule 5.1, External identifiers shall be distinct.
*/
#define CRYPTO_AR_RELEASE_REVISION_VERSION     0
#define CRYPTO_SW_MAJOR_VERSION                1
#define CRYPTO_SW_MINOR_VERSION                0
#define CRYPTO_SW_PATCH_VERSION                6

/*==================================================================================================
*                                    FILE VERSION CHECKS
==================================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
 /* Check if header file and Mcal header file are of the same AutoSar version */
 #if ((CRYPTO_AR_RELEASE_MAJOR_VERSION != MCAL_AR_RELEASE_MAJOR_VERSION) || \
      (CRYPTO_AR_RELEASE_MINOR_VERSION != MCAL_AR_RELEASE_MINOR_VERSION) \
     )
 #error "AutoSar Version Numbers of Crypto.h and Mcal.h are different"
 #endif
#endif


/* Check if Crypto header file and Crypto configuration header file are of the same vendor */
#if (CRYPTO_VENDOR_ID != CRYPTO_VENDOR_ID_CFG)
#error "Crypto.h and Crypto_Cfg.h have different vendor ids"
#endif

/* Check if Crypto source file and Crypto configuration header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION != CRYPTO_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION != CRYPTO_AR_RELEASE_MINOR_VERSION_CFG) || \
     (CRYPTO_AR_RELEASE_REVISION_VERSION != CRYPTO_AR_RELEASE_REVISION_VERSION_CFG) \
    )
#error "AutoSar Version Numbers of Crypto.h and Crypto_Cfg.h are different"
#endif

/* Check if Crypto source file and Crypto configuration header file are of the same Software version */
#if ((CRYPTO_SW_MAJOR_VERSION != CRYPTO_SW_MAJOR_VERSION_CFG) || \
     (CRYPTO_SW_MINOR_VERSION != CRYPTO_SW_MINOR_VERSION_CFG) || \
     (CRYPTO_SW_PATCH_VERSION != CRYPTO_SW_PATCH_VERSION_CFG) \
    )
#error "Software Version Numbers of Crypto.h and Crypto_Cfg.h are different"
#endif

#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
/* Check if Crypto source file and Csm types header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION != CSM_AR_RELEASE_MAJOR_VERSION_TYPES) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION != CSM_AR_RELEASE_MINOR_VERSION_TYPES) \
    )
#error "AutoSar Version Numbers of Crypto.h and Csm_Types.h are different"
#endif
#endif /*DISABLE_MCAL_INTERMODULE_ASR_CHECK*/

/*==================================================================================================
*                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/
/**
* @brief          Development error codes (passed to DET).
* @implements     DETERRORCODE_enumeration
*/

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /**
    * @brief   API request called before initialization of Crypto Driver.
    *
    * */
    #define CRYPTO_E_UNINIT                    ((uint8)0x00U)

    /**
    * @brief   Initiation of Crypto Driver failed
    *
    * */
    #define CRYPTO_E_INIT_FAILED               ((uint8)0x01U)

    /**
    * @brief   API request called with invalid parameter (Nullpointer).
    *
    * */
    #define CRYPTO_E_PARAM_POINTER             ((uint8)0x02U)

    /**
    * @brief   API request called with invalid parameter (out of range).
    *
    * */
    #define CRYPTO_E_PARAM_HANDLE              ((uint8)0x04U)

    /**
    * @brief   API request called with invalid parameter (invalid value).
    *
    * */
    #define CRYPTO_E_PARAM_VALUE               ((uint8)0x05U)
#endif /* (CRYPTO_DEV_ERROR_DETECT == 1U) */


/* DET Runtime errors */

/**
* @brief Buffer is too small for operation
* */
#define CRYPTO_E_RE_SMALL_BUFFER             ((uint8)0x00U)

#if (CRYPTO_KEYS_EXIST == 1U)
/**
* @brief Requested key is not available
* */
#define CRYPTO_E_RE_KEY_NOT_AVAILABLE        ((uint8)0x01U)

/**
* @brief Key cannot be read
* */
#define CRYPTO_E_RE_KEY_READ_FAIL            ((uint8)0x02U)
#endif /* (CRYPTO_KEYS_EXIST == 1U) */

/**
* @brief Entropy is too low
* */
/**
* @violates @ref Crypto_c_REF_3 A project should not contain unused macro declarations.
*/
#define CRYPTO_E_RE_ENTROPY_EXHAUSTED        ((uint8)0x03U)


/**
          AUTOSAR API's service IDs
*/

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
/**
* @brief API service ID for Crypto_Init function
* */
#define CRYPTO_INIT_ID            ((uint8)0x01U)
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
/**
* @brief API service ID for Crypto_GetVersionInfo function
* */
#define CRYPTO_GETVERSIONINFO_ID            ((uint8)0x01U)
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
/**
* @brief API service ID for Crypto_ProcessJob function
* */
#define CRYPTO_PROCESSJOB_ID                ((uint8)0x03U)

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
/**
* @brief API service ID for Crypto_CancelJob function
* */
#define CRYPTO_CANCELJOB_ID                 ((uint8)0x0EU)

#if (CRYPTO_KEYS_EXIST == 1U)
/**
* @brief API service ID for Crypto_KeyElementSet function
* */
#define CRYPTO_KEYELEMENTSET_ID             ((uint8)0x04U)

/**
* @brief API service ID for Crypto_KeyValidSet function
* */
#define CRYPTO_KEYVALIDSET_ID               ((uint8)0x05U)
#endif /* (CRYPTO_KEYS_EXIST == 1U) */
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */

#if (CRYPTO_KEYS_EXIST == 1U)
/**
* @brief API service ID for Crypto_KeyElementGet function
* */
#define CRYPTO_KEYELEMENTGET_ID             ((uint8)0x06U)
#endif /* (CRYPTO_KEYS_EXIST == 1U) */

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
#if (CRYPTO_KEYS_EXIST == 1U)
/**
* @brief API service ID for Crypto_KeyElementCopy function
* */
#define CRYPTO_KEYELEMENTCOPY_ID            ((uint8)0x0FU)
#endif /* (CRYPTO_KEYS_EXIST == 1U) */

#if (CRYPTO_KEYS_EXIST == 1U)
/**
* @brief API service ID for Crypto_KeyCopy function
* */
#define CRYPTO_KEYCOPY_ID                   ((uint8)0x10U)
#endif /* (CRYPTO_KEYS_EXIST == 1U) */

#if (CRYPTO_KEYS_EXIST == 1U)
/**
* @brief API service ID for Crypto_KeyElementIdsGet function
* */
#define CRYPTO_KEYELEMENTIDSGET_ID          ((uint8)0x11U)
#endif /* (CRYPTO_KEYS_EXIST == 1U) */

/**
* @brief API service ID for Crypto_RandomSeed function
* */
#define CRYPTO_RANDOMSEED_ID                ((uint8)0x0DU)

/**
* @brief API service ID for Crypto_KeyGenerate function
* */
#define CRYPTO_KEYGENERATE_ID               ((uint8)0x07U)

/**
* @brief API service ID for Crypto_KeyDerive function
* */
#define CRYPTO_KEYDERIVE_ID                 ((uint8)0x08U)

/**
* @brief API service ID for Crypto_KeyExchangeCalcPubVal function
* */
#define CRYPTO_KEYEXCHANGECALCPUBVAL_ID     ((uint8)0x09U)

/**
* @brief API service ID for Crypto_KeyExchangeCalcSecret function
* */
#define CRYPTO_KEYEXCHANGECALCSECRET_ID     ((uint8)0x0AU)

/**
* @brief API service ID for Crypto_CertificateParse function
* */
#define CRYPTO_CERTIFICATEPARSE_ID          ((uint8)0x0BU)

/**
* @brief API service ID for Crypto_CertificateVerify function
* */
#define CRYPTO_CERTIFICATEVERIFY_ID         ((uint8)0x12U)

/**
* @brief API service ID for Crypto_KeyBuffer function
* */
#define CRYPTO_KEYBUFFER_ID                 ((uint8)0x20U)
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
typedef struct
{
    uint8 u8ConfigId;
} Crypto_ConfigType;
/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
/**
*@violates @ref Crypto_h_REF_4 Violates MISRA 2004 Required Rule 8.8 An external object or function shall be declared in one and only one file
*@violates @ref Crypto_h_REF_5 Violates MISRA 2004 Required Rule 8.7, Objects shall be defined at block scope
*/
extern Crypto_InitStateType Crypto_eDriverStatus;
/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/

#define CRYPTO_START_SEC_CODE
/**
* @violates @ref Crypto_h_REF_3 , Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

void Crypto_Init(const Crypto_ConfigType* pconfigPtr);

void Crypto_DeInit(void);

#if ( CRYPTO_VERSION_INFO_API == STD_ON )
void Crypto_GetVersionInfo (Std_VersionInfoType* versioninfo);
#endif  /* CRYPTO_VERSION_INFO_API == STD_ON */

Std_ReturnType Crypto_ProcessJob(uint32 u32ObjectId, Crypto_JobType* pJob);

Std_ReturnType Crypto_CancelJob(uint32 u32ObjectId, Crypto_JobInfoType* pJob);

Std_ReturnType Crypto_KeyElementSet(uint32 u32CryptoKeyId, uint32 u32KeyElementId, const uint8* pKeyPtr, uint32 u32KeyLength);

Std_ReturnType Crypto_KeySetValid(uint32 u32CryptoKeyId);

Std_ReturnType Crypto_KeyElementGet(uint32 u32CryptoKeyId, uint32 u32KeyElementId, uint8* pResultPtr, uint32* pResultLengthPtr);

Std_ReturnType Crypto_KeyElementCopy(uint32 u32CryptoKeyId, uint32 u32KeyElementId, uint32 u32TargetCryptoKeyId, uint32 u32TargetKeyElementId);

Std_ReturnType Crypto_KeyElementCopyPartial(uint32 u32CryptoKeyId, uint32 u32KeyElementId, uint32 u32KeyElementSourceOffset, uint32 u32KeyElementTargetOffset, uint32 u32KeyElementCopyLength, uint32 u32TargetCryptoKeyId, uint32 u32TargetKeyElementId);

Std_ReturnType Crypto_KeyCopy(uint32 u32CryptoKeyId, uint32 u32TargetCryptoKeyId);

Std_ReturnType Crypto_KeyElementIdsGet(uint32 u32CryptoKeyId, uint32* pKeyElementIdsPtr, uint32* pKeyElementIdsLengthPtr);

Std_ReturnType Crypto_RandomSeed(uint32 u32CryptoKeyId, const uint8* pSeedPtr, uint32 u32SeedLength);

Std_ReturnType Crypto_KeyGenerate(uint32 u32CryptoKeyId);

Std_ReturnType Crypto_KeyDerive(uint32 u32CryptoKeyId, uint32 u32TargetCryptoKeyId);

Std_ReturnType Crypto_KeyExchangeCalcPubVal(uint32 u32CryptoKeyId, uint8* pPublicValuePtr, uint32* pPublicValueLengthPtr);

Std_ReturnType Crypto_KeyExchangeCalcSecret(uint32 u32CryptoKeyId, const uint8* pPartnerPublicValuePtr, uint32 u32PartnerPublicValueLength);

Std_ReturnType Crypto_CertificateParse(uint32 u32CryptoKeyId);

Std_ReturnType Crypto_CertificateVerify(uint32 u32CryptoKeyId, uint32 u32VerifyCryptoKeyId, Crypto_VerifyResultType* pVerifyPtr);

void Crypto_MainFunction(void);

Std_ReturnType Crypto_PersistedKeyBufferGet(uint8* pBufferPtr, uint32* pBufferSizePtr);

Std_ReturnType Crypto_PersistedKeyRestore(const uint8* pBufferPtr, uint32 bufferSize);

Std_ReturnType Crypto_RtkKeyDerive(uint32 u32TargetCryptoKeyId);

#define CRYPTO_STOP_SEC_CODE
/**
* @violates @ref Crypto_h_REF_3 , Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_H */

/** @} */
