/**
*   @file    Crypto_Hsm.h
*   @version 1.0.0
*
*   @brief   AUTOSAR Crypto - Separation header layer of high-low level drivers.
*   @details Header interface between common and low level driver.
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

#ifndef CRYPTO_HSM_H
#define CRYPTO_HSM_H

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
* @section Crypto_Hsm_h_REF_1
* Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* This violation is not fixed since the inclusion of MemMap.h is as per Autosar requirement MEMMAP003.
*
* @section Crypto_Hsm_h_REF_2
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

#include "Crypto_Types.h"
#include "Crypto_HsmHost.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define CRYPTO_VENDOR_ID_HSM_H                       212
#define CRYPTO_AR_RELEASE_MAJOR_VERSION_HSM_H        4
#define CRYPTO_AR_RELEASE_MINOR_VERSION_HSM_H        4
#define CRYPTO_AR_RELEASE_REVISION_VERSION_HSM_H     0
#define CRYPTO_SW_MAJOR_VERSION_HSM_H                1
#define CRYPTO_SW_MINOR_VERSION_HSM_H                0
#define CRYPTO_SW_PATCH_VERSION_HSM_H                6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if Crypto Hsm header file and Crypto Types header file are of the same vendor */
#if (CRYPTO_VENDOR_ID_HSM_H != CRYPTO_VENDOR_ID_TYPES)
#error "Crypto_Hsm.h and Crypto_Types.h have different vendor ids"
#endif

/* Check if Crypto Hsm header file and Crypto Types header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_HSM_H != CRYPTO_AR_RELEASE_MAJOR_VERSION_TYPES) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_HSM_H != CRYPTO_AR_RELEASE_MINOR_VERSION_TYPES) || \
     (CRYPTO_AR_RELEASE_REVISION_VERSION_HSM_H != CRYPTO_AR_RELEASE_REVISION_VERSION_TYPES) \
    )
#error "AutoSar Version Numbers of Crypto_Hsm.h and Crypto_Types.h are different"
#endif

/* Check if Crypto Hsm header file and Crypto Types header file are of the same Software version */
#if ((CRYPTO_SW_MAJOR_VERSION_HSM_H != CRYPTO_SW_MAJOR_VERSION_TYPES) || \
     (CRYPTO_SW_MINOR_VERSION_HSM_H != CRYPTO_SW_MINOR_VERSION_TYPES) || \
     (CRYPTO_SW_PATCH_VERSION_HSM_H != CRYPTO_SW_PATCH_VERSION_TYPES) \
    )
#error "Software Version Numbers of Crypto_Hsm.h and Crypto_Types.h are different"
#endif

/* Check if Crypto Hsm source file and Crypto HsmHost header file are of the same vendor */
#if (CRYPTO_VENDOR_ID_HSM_H != CRYPTO_HSMHOST_VENDOR_ID )
#error "Crypt_Hsm.h and Crypto_HsmHost.h have different vendor ids"
#endif

/* Check if Crypto Hsm source file and Crypto HsmHost header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_HSM_H != CRYPTO_HSMHOST_AR_RELEASE_MAJOR_VERSION ) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_HSM_H != CRYPTO_HSMHOST_AR_RELEASE_MINOR_VERSION) || \
     (CRYPTO_AR_RELEASE_REVISION_VERSION_HSM_H != CRYPTO_HSMHOST_AR_RELEASE_REVISION_VERSION) \
    )
#error "AutoSar Version Numbers of Crypto_Hsm.h and Crypto_HsmHost.h are different"
#endif

/* Check if Crypto Hsm source file and Crypto HsmHost header file are of the same Software version */
#if ((CRYPTO_SW_MAJOR_VERSION_HSM_H != CRYPTO_HSMHOST_SW_MAJOR_VERSION) || \
     (CRYPTO_SW_MINOR_VERSION_HSM_H != CRYPTO_HSMHOST_SW_MINOR_VERSION) || \
     (CRYPTO_SW_PATCH_VERSION_HSM_H != CRYPTO_HSMHOST_SW_PATCH_VERSION) \
    )
#error "Software Version Numbers of Crypto_Hsm.h and Crypto_HsmHost.h are different"
#endif
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define      CRYPTO_KE_CIPHER_IV                                 ((uint32)0x5U)
#define      CRYPTO_KE_KEYDERIVATION_SALT                        ((uint32)0xDU)
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define CRYPTO_START_SEC_CODE
/**
* @violates @ref Crypto_Hsm_h_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* @violates @ref Crypto_Hsm_h_REF_2 , Repeated include file MemMap.h
*/
#include "Crypto_MemMap.h"

Std_ReturnType Crypto_Memcpy (const uint8* pSource, uint8* pDest, uint32 u32Size);

Std_ReturnType Crypto_Hsm_Init (void);

Std_ReturnType Crypto_Hsm_DeInit (void);

Std_ReturnType Crypto_Hsm_ProcessJob(uint32 u32ObjectIdx, Crypto_JobType* pJob);

Std_ReturnType Crypto_Hsm_CancelJob(uint32 u32ObjectId, Crypto_JobInfoType* pJobInfo);

Crypto_VerifyKeyType Crypto_Hsm_VerifyKeyId (uint32 u32KeyId);

Crypto_VerifyKeyElementType Crypto_Hsm_VerifyKeyElementId (uint32 u32KeyIndex, uint32 u32keyElementId);

void Crypto_Hsm_MainFunction(void);

Std_ReturnType Crypto_Hsm_LoadKey(Crypto_KeyElementType* pKeyElement, const uint8* pKeyPtr, uint32 u32KeyLength);
Std_ReturnType Crypto_Hsm_ExportRamKey (Crypto_KeyElementType* pKeyElement, uint32* pu32ResultLengthPtr, uint8* pu8ResultPtr);
Std_ReturnType Crypto_Hsm_GenerateRamKeysRandom(Crypto_KeyElementType *pKeyElement, uint32 u32KeyLength);

Std_ReturnType Crypto_Hsm_DeriveKey(uint32 u32KeyIndex, Hsm_Host_DeriveKeyParams *pTargetKeyParams);
Std_ReturnType Crypto_Hsm_RtkDeriveKey(Hsm_Host_DeriveKeyParams *pTargetKeyParams);

Std_ReturnType Crypto_Hsm_PersistedKeyBufferGet(uint8* pBufferPtr, uint32* pBufferSizePtr);
Std_ReturnType Crypto_Hsm_PersistedKeyBufferSet(const uint8* pBufferPtr, uint32 u32BufferSize);
Std_ReturnType Crypto_Hsm_OTPMonotonicCounterRead(uint32 *pCounterValue);
Std_ReturnType Crypto_Hsm_OTPMonotonicCounterIncrement(void);
#define CRYPTO_STOP_SEC_CODE
/**
* @violates @ref Crypto_Hsm_h_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* @violates @ref Crypto_Hsm_h_REF_2 , Repeated include file MemMap.h
*/
#include "Crypto_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_HSM_H */

/** @} */
