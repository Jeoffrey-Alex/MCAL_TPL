/**
*   @file    Crypto.c
*   @implements Crypto.c_Artifact
*   @version 1.0.0
*   @brief   AUTOSAR Crypto - Cryptographic Services Engine (CRYPTO) functions
*   @details Contains functions for accessing CRYPTO from the CRYPTO driver perspective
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

#ifdef __cplusplus
extern "C"{
#endif

/**
*  @page misra_violations MISRA-C:2004 violations
*
* @section Crypto_c_REF_1
* Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* This violation is not fixed since the inclusion of MemMap.h is as per Autosar requirement MEMMAP003.
*
* @section Crypto_c_REF_2
* Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
* of a header file being included more than once. This comes from the order of includes in the .c file
* and from include dependencies. As a safe approach, any file must include all its dependencies.
* Header files are already protected against double inclusions. The inclusion of Crypto_MemMap.h is as
* per AUTOSAR requirement [SWS_MemMap_00003].
*
* @section Crypto_c_REF_3
* Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer
* arithmetic but used due to the code complexity.
* they are referenced in only one translation unit.
* These functions represent the API of the driver. External linkage is needed to "export" the API.
*
* @section Crypto_c_REF_4
* Violates MISRA 2004 Required Rule 16.9, A function identifier shall only be used with either
* preceding &, or with a parenthesised parameter list which may be empty.
*
* @section Crypto_c_REF_5
* Violates MISRA 2004 Required Rule 1.4, Identifier clash.
* This violation is due to the requirement that request to have a file version check.
*
* @section Crypto_c_REF_6
* Violates MISRA 2004 Required Rule 5.1, External identifiers shall be distinct.
* The used compilers use more than 31 chars for identifiers.
*
* @section Crypto_c_REF_7
*          Violates MISRA 2004 Required Rule 8.10, could be made static The respective code could not be made
*          static because of layers architecture design of the driver.
*
*/



/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/**
* @file           Crypto.c
*/
#include "Crypto.h"
#include "CryIf_Cbk.h"
#include "Det.h"
#include "Crypto_Hsm.h"
#include "Crypto_She.h"
#include "Crypto_Private.h"
#include "McalLib.h"
/*==================================================================================================
*                                       SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Crypto.c
*/
#define CRYPTO_VENDOR_ID_C                     212
/*
* @violates @ref Crypto_c_REF_5 Violates MISRA 2004 Required Rule 1.4,  Identifier clash
*/
/*
* @violates @ref Crypto_c_REF_6 Violates MISRA 2012 Required Rule 5.1, External identifiers shall be distinct.
*/
#define CRYPTO_AR_RELEASE_MAJOR_VERSION_C      4
/*
* @violates @ref Crypto_c_REF_5 Violates MISRA 2004 Required Rule 1.4,  Identifier clash
*/
/*
* @violates @ref Crypto_c_REF_6 Violates MISRA 2012 Required Rule 5.1, External identifiers shall be distinct.
*/
#define CRYPTO_AR_RELEASE_MINOR_VERSION_C      4
/*
* @violates @ref Crypto_c_REF_5 Violates MISRA 2004 Required Rule 1.4,  Identifier clash
*/
/*
* @violates @ref Crypto_c_REF_6 Violates MISRA 2012 Required Rule 5.1, External identifiers shall be distinct.
*/
#define CRYPTO_AR_RELEASE_REVISION_VERSION_C   0
#define CRYPTO_SW_MAJOR_VERSION_C              1
#define CRYPTO_SW_MINOR_VERSION_C              0
#define CRYPTO_SW_PATCH_VERSION_C              6
/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/

/* Check if Crypto source file and Crypto header file are of the same vendor */
#if (CRYPTO_VENDOR_ID_C != CRYPTO_VENDOR_ID)
#error "Crypto.c and Crypto.h have different vendor ids"
#endif

/* Check if Crypto source file and Crypto header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_C != CRYPTO_AR_RELEASE_MAJOR_VERSION) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_C != CRYPTO_AR_RELEASE_MINOR_VERSION) || \
     (CRYPTO_AR_RELEASE_REVISION_VERSION_C != CRYPTO_AR_RELEASE_REVISION_VERSION) \
    )
#error "AutoSar Version Numbers of Crypto.c and Crypto.h are different"
#endif

/* Check if Crypto source file and Crypto header file are of the same Software version */
#if ((CRYPTO_SW_MAJOR_VERSION_C != CRYPTO_SW_MAJOR_VERSION) || \
     (CRYPTO_SW_MINOR_VERSION_C != CRYPTO_SW_MINOR_VERSION) || \
     (CRYPTO_SW_PATCH_VERSION_C != CRYPTO_SW_PATCH_VERSION) \
    )
#error "Software Version Numbers of Crypto.c and Crypto.h are different"
#endif

/* Check if Crypto source file and Crypto types header file are of the same vendor */
#if (CRYPTO_VENDOR_ID_C != CRYPTO_VENDOR_ID_TYPES)
#error "Crypto.c and Crypto_Types.h have different vendor ids"
#endif

/* Check if Crypto source file and Crypto types header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_C != CRYPTO_AR_RELEASE_MAJOR_VERSION_TYPES) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_C != CRYPTO_AR_RELEASE_MINOR_VERSION_TYPES) || \
     (CRYPTO_AR_RELEASE_REVISION_VERSION_C != CRYPTO_AR_RELEASE_REVISION_VERSION_TYPES) \
    )
#error "AutoSar Version Numbers of Crypto.c and Crypto_Types.h are different"
#endif

/* Check if Crypto source file and Crypto types header file are of the same Software version */
#if ((CRYPTO_SW_MAJOR_VERSION_C != CRYPTO_SW_MAJOR_VERSION_TYPES) || \
     (CRYPTO_SW_MINOR_VERSION_C != CRYPTO_SW_MINOR_VERSION_TYPES) || \
     (CRYPTO_SW_PATCH_VERSION_C != CRYPTO_SW_PATCH_VERSION_TYPES) \
    )
#error "Software Version Numbers of Crypto.c and Crypto_Types.h are different"
#endif

#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
/* Check if Crypto source file and CryIf Callback header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_C != CRYIF_CBK_AR_RELEASE_MAJOR_VERSION) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_C != CRYIF_CBK_AR_RELEASE_MINOR_VERSION)\
    )
#error "AutoSar Version Numbers of Crypto.c and CryIf_Cbk.h are different"
#endif
#endif /*DISABLE_MCAL_INTERMODULE_ASR_CHECK*/

#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
 #if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    #if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_C != DET_AR_RELEASE_MAJOR_VERSION) || \
         (CRYPTO_AR_RELEASE_MINOR_VERSION_C != DET_AR_RELEASE_MINOR_VERSION) \
        )
    #error "AutoSar Version Numbers of Crypto.c and Det.h are different"
    #endif
 #endif
#endif /*DISABLE_MCAL_INTERMODULE_ASR_CHECK*/

/* Check if Crypto source file and Crypto Hsm header file are of the same vendor */
#if (CRYPTO_VENDOR_ID_C != CRYPTO_VENDOR_ID_HSM_H)
#error "Crypto.c and Crypto_Hsm.h have different vendor ids"
#endif

/* Check if Crypto source file and Crypto Hsm header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_C != CRYPTO_AR_RELEASE_MAJOR_VERSION_HSM_H) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_C != CRYPTO_AR_RELEASE_MINOR_VERSION_HSM_H) || \
     (CRYPTO_AR_RELEASE_REVISION_VERSION_C != CRYPTO_AR_RELEASE_REVISION_VERSION_HSM_H) \
    )
#error "AutoSar Version Numbers of Crypto.c and Crypto_Hsm.h are different"
#endif

/* Check if Crypto source file and Crypto Hsm header file are of the same Software version */
#if ((CRYPTO_SW_MAJOR_VERSION_C != CRYPTO_SW_MAJOR_VERSION_HSM_H) || \
     (CRYPTO_SW_MINOR_VERSION_C != CRYPTO_SW_MINOR_VERSION_HSM_H) || \
     (CRYPTO_SW_PATCH_VERSION_C != CRYPTO_SW_PATCH_VERSION_HSM_H) \
    )
#error "Software Version Numbers of Crypto.c and Crypto_Hsm.h are different"
#endif

/* Check if Crypto source file and Crypto private header file are of the same vendor */
#if (CRYPTO_VENDOR_ID_C != CRYPTO_VENDOR_ID_PRIVATE)
    #error "Crypto.c and Crypto_Private.h have different vendor ids"
#endif

/* Check if Crypto source file and Crypto private header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_C    != CRYPTO_AR_RELEASE_MAJOR_VERSION_PRIVATE) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_C    != CRYPTO_AR_RELEASE_MINOR_VERSION_PRIVATE) || \
     (CRYPTO_AR_RELEASE_REVISION_VERSION_C != CRYPTO_AR_RELEASE_REVISION_VERSION_PRIVATE) \
    )
    #error "AutoSar Version Numbers of Crypto.c and Crypto_Private.h are different"
#endif

/* Check if Crypto source file and Crypto private header file are of the same Software version */
#if ((CRYPTO_SW_MAJOR_VERSION_C != CRYPTO_SW_MAJOR_VERSION_PRIVATE) || \
     (CRYPTO_SW_MINOR_VERSION_C != CRYPTO_SW_MINOR_VERSION_PRIVATE) || \
     (CRYPTO_SW_PATCH_VERSION_C != CRYPTO_SW_PATCH_VERSION_PRIVATE)    \
    )
    #error "Software Version Numbers of Crypto.c and Crypto_Private.h are different"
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

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/


#define CRYPTO_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* @violates @ref Crypto_c_REF_2 , Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"


/**
* @brief          This variable holds the state of the driver.
* @details        This variable holds the state of the driver. After reset is UNINIT. The output of Crypto_Init() function
*                 should set this variable into IDLE state.
*                  CRYPTO_UNINIT = The CRYPTO controller is not initialized. All registers belonging to the CRYPTO module are in reset state.
*
*/
/**
* @violates @ref Crypto_c_REF_7 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Crypto_InitStateType Crypto_eDriverStatus = CRYPTO_UNINIT;

#define CRYPTO_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* @violates @ref Crypto_c_REF_2 , Repeated include file MemMap.h
*/
#include "Crypto_MemMap.h"

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#define CRYPTO_START_SEC_CODE
/**
* @violates @ref Crypto_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* @violates @ref Crypto_c_REF_2 , Repeated include file MemMap.h
*/
#include "Crypto_MemMap.h"

/**
* @brief           Verify if an object ID is valid
* @details         Verify if an object ID is valid (found inside the array of all crypto object IDs supported by the Crypto driver)
*
* @param[in]       u32objectId - obejctId to be verified
* @param[inout]    none
* @param[out]      u32Index - indicated the position in the array where the object ID was found
* @returns         E_OK: Request succesful, object ID found
*                  E_NOT_OK: Request failed, object ID not found
* @api
*
* @pre
*
*/
static Crypto_VerifyObjectIdType Crypto_VerifyObjectId(uint32 u32objectId);

#if (CRYPTO_KEYS_EXIST == 1U)
/**
* @brief           Verify if a key ID is valid
* @details         Verify if a key ID is valid  (found inside the array of all key IDs supported by the Crypto driver)
*
* @param[in]       pJob - structure containing the key ID
* @param[inout]    none
* @param[out]      none
* @returns         E_OK: Request succesful, key ID found
*                  E_NOT_OK: Request failed, key ID not found
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_VerifyKeyValidity(const Crypto_JobType* pjob);

#endif

// PRQA S 2877 EOF
/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
/**
* @brief           Verify if an object ID is valid
* @details         Verify if an object ID is valid (found inside the array of all crypto object IDs supported by the Crypto driver)
*
* @param[in]       u32objectId - obejctId to be verified
* @param[inout]    none
* @param[out]      u32Index - indicated the position in the array where the object ID was found
* @returns         E_OK: Request succesful, object ID found
*                  E_NOT_OK: Request failed, object ID not found
* @api
*
* @pre
*
*/
static Crypto_VerifyObjectIdType Crypto_VerifyObjectId (uint32 u32objectId)
{
    Crypto_VerifyObjectIdType sVerifyId = {(Std_ReturnType)E_NOT_OK, 0U};
    uint32 u32Counter = 0U;

    for (u32Counter = 0U; ((u32Counter < CRYPTO_NUMBER_OF_DRIVER_OBJECTS ) &&  ((Std_ReturnType)E_NOT_OK == sVerifyId.eFound)); u32Counter++ )
    {
        if (u32objectId == Crypto_aObjectList[u32Counter]->u32CryptoDriverObjectId) {
            sVerifyId.eFound = (Std_ReturnType)E_OK;
            sVerifyId.u32ObjectIndex = u32Counter;
            break;
        }
    }

    return sVerifyId;
}


#if (CRYPTO_KEYS_EXIST == 1U)
/**
* @brief           Verify if a key ID is valid
* @details         Verify if a key ID is valid  (found inside the array of all key IDs supported by the Crypto driver)
*
* @param[in]       pJob - structure containing the key ID
* @param[inout]    none
* @returns         E_OK: Request succesful, key ID found
*                  E_NOT_OK: Request failed, key ID not found
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_VerifyKeyValidity(const Crypto_JobType* pjob)
{
    uint32 u32KeyIndex;
    Std_ReturnType eOutResponse = (Std_ReturnType)E_OK;
    Crypto_VerifyKeyType sVerifyKey;

    /* All crypto services listed in Crypto_ServiceInfoType except of CRYPTO_HASH and CRYPTO_RANDOMGENERATE require a key
       represented as a key identifier. */
    if ((CRYPTO_RANDOMGENERATE != pjob->jobPrimitiveInfo->primitiveInfo->service) &&
         (CRYPTO_HASH != pjob->jobPrimitiveInfo->primitiveInfo->service)) {
        sVerifyKey = Crypto_Hsm_VerifyKeyId(pjob->cryptoKeyId);
        if ( (Std_ReturnType)E_OK == sVerifyKey.eFound )
        {
            /* Check if the key is valid */
            u32KeyIndex = sVerifyKey.u32Counter;
            if ( 0U == Crypto_aKeyList[u32KeyIndex]->bCryptoKeyValid )
            {
                eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_NOT_VALID;
            }
        }
        else
        {
            eOutResponse = (Std_ReturnType)E_NOT_OK;
        }
    }

    return eOutResponse;
}
#endif

#if (STD_ON == CRYPTO_DEV_ERROR_DETECT)
/**
* @brief           Verify if certain parameters of one job are incorrect (null ptr, invalid length)
* @details         Verify if certain parameters of one job are incorrect (null ptr, invalid length)
*
* @param[in]       pJob - Pointer to the configuration of the job. Contains structures with job and primitive relevant information but also pointer to result buffers.
*
* @return          CRYPTO_NOT_OK:       Request failed, only singlecall mode supported
*                  CRYPTO_NULL_PTR:     NULL PTR found
*                  CRYPTO_INVALID_LEN:  Invalid length found
*                  CRYPTO_NO_ERROR :    Request successful
* @api
*
* @pre
*
*/
static Crypto_ErrorType Crypto_VerifySvcParamsHashMacGenSignGen(Crypto_JobType* pJob)
{
    Crypto_ErrorType eRetVal  = CRYPTO_NO_ERROR;
    Crypto_OperationModeType eJobMode = pJob->jobPrimitiveInputOutput.mode;

    if (
        (CRYPTO_OPERATIONMODE_SINGLECALL  == eJobMode) || \
        (CRYPTO_OPERATIONMODE_UPDATE      == eJobMode) || \
        (CRYPTO_OPERATIONMODE_STREAMSTART == eJobMode)
       )
    {
        if (NULL_PTR == pJob->jobPrimitiveInputOutput.inputPtr)
        {
            eRetVal = CRYPTO_NULL_PTR;
        }
        else
        {
            if (0U == pJob->jobPrimitiveInputOutput.inputLength)
            {
                eRetVal = CRYPTO_INVALID_LEN;
            }
        }
    }
    if ((CRYPTO_NO_ERROR == eRetVal) && \
        ((CRYPTO_OPERATIONMODE_SINGLECALL  == eJobMode) || \
         (CRYPTO_OPERATIONMODE_FINISH      == eJobMode) || \
         (CRYPTO_OPERATIONMODE_STREAMSTART == eJobMode)
        )
       )
    {
        if ((NULL_PTR == pJob->jobPrimitiveInputOutput.outputPtr) || (NULL_PTR == pJob->jobPrimitiveInputOutput.outputLengthPtr))
        {
            eRetVal = CRYPTO_NULL_PTR;
        }
        else
        {
            if (0U == *pJob->jobPrimitiveInputOutput.outputLengthPtr)
            {
                eRetVal = CRYPTO_INVALID_LEN;
            }
        }
    }

    return eRetVal;
}

/**
* @brief           Verify if certain parameters of one job are incorrect (null ptr, invalid length)
* @details         Verify if certain parameters of one job are incorrect (null ptr, invalid length)
*
* @param[in]       pJob - Pointer to the configuration of the job. Contains structures with job and primitive relevant information but also pointer to result buffers.
*
* @return          CRYPTO_NOT_OK:       Request failed, only singlecall mode supported
*                  CRYPTO_NULL_PTR:     NULL PTR found
*                  CRYPTO_INVALID_LEN:  Invalid length found
*                  CRYPTO_NO_ERROR :    Request successful
* @api
*
* @pre
*
*/
static Crypto_ErrorType Crypto_VerifySvcParamsMacVerifSignVerif(Crypto_JobType* pJob)
{
    Crypto_ErrorType eRetVal  = CRYPTO_NO_ERROR;
    Crypto_OperationModeType eJobMode = pJob->jobPrimitiveInputOutput.mode;

    if (
        (CRYPTO_OPERATIONMODE_SINGLECALL  == eJobMode) || \
        (CRYPTO_OPERATIONMODE_UPDATE      == eJobMode) || \
        (CRYPTO_OPERATIONMODE_STREAMSTART == eJobMode)
       )
    {
        if (NULL_PTR == pJob->jobPrimitiveInputOutput.inputPtr)
        {
            eRetVal = CRYPTO_NULL_PTR;
        }
        else
        {
            if (0U == pJob->jobPrimitiveInputOutput.inputLength)
            {
                eRetVal = CRYPTO_INVALID_LEN;
            }
        }
    }
    if ((CRYPTO_NO_ERROR == eRetVal) && \
        ((CRYPTO_OPERATIONMODE_SINGLECALL  == eJobMode) || \
         (CRYPTO_OPERATIONMODE_FINISH      == eJobMode) || \
         (CRYPTO_OPERATIONMODE_STREAMSTART == eJobMode)
        )
       )
    {
        if (NULL_PTR == pJob->jobPrimitiveInputOutput.secondaryInputPtr)
        {
            eRetVal = CRYPTO_NULL_PTR;
        }
        else
        {
            if (0U == pJob->jobPrimitiveInputOutput.secondaryInputLength)
            {
                eRetVal = CRYPTO_INVALID_LEN;
            }
        }
    }

    return eRetVal;
}

/**
* @brief           Verify if certain parameters of one job are incorrect (null ptr, invalid length)
* @details         Verify if certain parameters of one job are incorrect (null ptr, invalid length)
*
* @param[in]       pJob - Pointer to the configuration of the job. Contains structures with job and primitive relevant information but also pointer to result buffers.
*
* @return          CRYPTO_NOT_OK:       Request failed, only singlecall mode supported
*                  CRYPTO_NULL_PTR:     NULL PTR found
*                  CRYPTO_INVALID_LEN:  Invalid length found
*                  CRYPTO_NO_ERROR :    Request successful
* @api
*
* @pre
*
*/
static Crypto_ErrorType Crypto_VerifySvcParamsInOutPtrAndLengths(Crypto_JobType* pJob)
{
    Crypto_ErrorType eRetVal  = CRYPTO_NO_ERROR;
    Crypto_OperationModeType eJobMode = pJob->jobPrimitiveInputOutput.mode;

    if (
        (CRYPTO_OPERATIONMODE_SINGLECALL  == eJobMode) || \
        (CRYPTO_OPERATIONMODE_UPDATE      == eJobMode) || \
        (CRYPTO_OPERATIONMODE_STREAMSTART == eJobMode)
       )
    {
        if ((NULL_PTR == pJob->jobPrimitiveInputOutput.inputPtr) || (NULL_PTR == pJob->jobPrimitiveInputOutput.outputPtr) || (NULL_PTR == pJob->jobPrimitiveInputOutput.outputLengthPtr))
        {
            eRetVal = CRYPTO_NULL_PTR;
        }
        else
        {
            if ((0U == pJob->jobPrimitiveInputOutput.inputLength) || (0U == *pJob->jobPrimitiveInputOutput.outputLengthPtr))
            {
                eRetVal = CRYPTO_INVALID_LEN;
            }
        }
    }

    return eRetVal;
}


/**
* @brief           Verify if certain parameters of one job are incorrect (null ptr, invalid length)
* @details         Verify if certain parameters of one job are incorrect (null ptr, invalid length)
*
* @param[in]       pJob - Pointer to the configuration of the job. Contains structures with job and primitive relevant information but also pointer to result buffers.
*
* @return          CRYPTO_NOT_OK:       Request failed, only singlecall mode supported
*                  CRYPTO_NULL_PTR:     NULL PTR found
*                  CRYPTO_INVALID_LEN:  Invalid length found
*                  CRYPTO_NO_ERROR :    Request successful
* @api
*
* @pre
*
*/
static Crypto_ErrorType Crypto_VerifySvcParamsEncryptDecrypt(Crypto_JobType* pJob)
{
    Crypto_ErrorType eRetVal  = Crypto_VerifySvcParamsInOutPtrAndLengths(pJob);
    Crypto_OperationModeType eJobMode = pJob->jobPrimitiveInputOutput.mode;

    if ((CRYPTO_NO_ERROR == eRetVal) && \
        ((CRYPTO_OPERATIONMODE_SINGLECALL  == eJobMode) || \
         (CRYPTO_OPERATIONMODE_FINISH      == eJobMode) || \
         (CRYPTO_OPERATIONMODE_STREAMSTART == eJobMode)
        )
       )
    {
        if ((NULL_PTR == pJob->jobPrimitiveInputOutput.outputPtr) || (NULL_PTR == pJob->jobPrimitiveInputOutput.outputLengthPtr))
        {
            eRetVal = CRYPTO_NULL_PTR;
        }
        else
        {
            if (0U == *pJob->jobPrimitiveInputOutput.outputLengthPtr)
            {
                eRetVal = CRYPTO_INVALID_LEN;
            }
        }
    }

    return eRetVal;
}

/**
* @brief           Verify if certain parameters of one job are incorrect (null ptr, invalid length)
* @details         Verify if certain parameters of one job are incorrect (null ptr, invalid length)
*
* @param[in]       pJob - Pointer to the configuration of the job. Contains structures with job and primitive relevant information but also pointer to result buffers.
*
* @return          CRYPTO_NOT_OK:       Request failed, only singlecall mode supported
*                  CRYPTO_NULL_PTR:     NULL PTR found
*                  CRYPTO_INVALID_LEN:  Invalid length found
*                  CRYPTO_NO_ERROR :    Request successful
* @api
*
* @pre
*
*/
static Crypto_ErrorType Crypto_VerifySvcParamsAeadEncrypt(Crypto_JobType* pJob)
{
    Crypto_ErrorType eRetVal  = Crypto_VerifySvcParamsInOutPtrAndLengths(pJob);
    Crypto_OperationModeType eJobMode = pJob->jobPrimitiveInputOutput.mode;

    if ((CRYPTO_NO_ERROR == eRetVal) && \
        ((CRYPTO_OPERATIONMODE_SINGLECALL  == eJobMode) || \
         (CRYPTO_OPERATIONMODE_FINISH      == eJobMode) || \
         (CRYPTO_OPERATIONMODE_STREAMSTART == eJobMode)
        )
       )
    {
        if (
             (NULL_PTR == pJob->jobPrimitiveInputOutput.secondaryInputPtr)  || (NULL_PTR == pJob->jobPrimitiveInputOutput.outputPtr)       || \
             (NULL_PTR == pJob->jobPrimitiveInputOutput.secondaryOutputPtr) || (NULL_PTR == pJob->jobPrimitiveInputOutput.outputLengthPtr) || \
             (NULL_PTR == pJob->jobPrimitiveInputOutput.secondaryOutputLengthPtr)
            )
        {
            eRetVal = CRYPTO_NULL_PTR;
        }
        else
        {
            if (
                 (0U ==  pJob->jobPrimitiveInputOutput.secondaryInputLength)     ||
                 (0U == *pJob->jobPrimitiveInputOutput.secondaryOutputLengthPtr)
                )
            {
                eRetVal = CRYPTO_INVALID_LEN;
            }
        }
    }

    return eRetVal;
}

/**
* @brief           Verify if certain parameters of one job are incorrect (null ptr, invalid length)
* @details         Verify if certain parameters of one job are incorrect (null ptr, invalid length)
*
* @param[in]       pJob - Pointer to the configuration of the job. Contains structures with job and primitive relevant information but also pointer to result buffers.
*
* @return          CRYPTO_NOT_OK:       Request failed, only singlecall mode supported
*                  CRYPTO_NULL_PTR:     NULL PTR found
*                  CRYPTO_INVALID_LEN:  Invalid length found
*                  CRYPTO_NO_ERROR :    Request successful
* @api
*
* @pre
*
*/
static Crypto_ErrorType Crypto_VerifySvcParamsAeadDecrypt(Crypto_JobType* pJob)
{
    Crypto_ErrorType eRetVal  = Crypto_VerifySvcParamsInOutPtrAndLengths(pJob);
    Crypto_OperationModeType eJobMode = pJob->jobPrimitiveInputOutput.mode;

    if ((CRYPTO_NO_ERROR == eRetVal) && \
        ((CRYPTO_OPERATIONMODE_SINGLECALL  == eJobMode) || \
         (CRYPTO_OPERATIONMODE_FINISH      == eJobMode) || \
         (CRYPTO_OPERATIONMODE_STREAMSTART == eJobMode)
        )
       )
    {
        if (
             (NULL_PTR == pJob->jobPrimitiveInputOutput.secondaryInputPtr)  || (NULL_PTR == pJob->jobPrimitiveInputOutput.tertiaryInputPtr) || \
             (NULL_PTR == pJob->jobPrimitiveInputOutput.outputPtr)          || (NULL_PTR == pJob->jobPrimitiveInputOutput.verifyPtr)        || \
             (NULL_PTR == pJob->jobPrimitiveInputOutput.outputLengthPtr)
            )
        {
            eRetVal = CRYPTO_NULL_PTR;
        }
        else
        {
            if (
                 (0U ==  pJob->jobPrimitiveInputOutput.secondaryInputLength) || \
                 (0U ==  pJob->jobPrimitiveInputOutput.tertiaryInputLength)  || \
                 (0U == *pJob->jobPrimitiveInputOutput.outputLengthPtr)
                )
            {
                eRetVal = CRYPTO_INVALID_LEN;
            }
        }
    }

    return eRetVal;
}

/**
* @brief           Verify if certain parameters of one job are incorrect (null ptr, invalid length)
* @details         Verify if certain parameters of one job are incorrect (null ptr, invalid length)
*
* @param[in]       pJob - Pointer to the configuration of the job. Contains structures with job and primitive relevant information but also pointer to result buffers.
*
* @return          CRYPTO_NOT_OK:       Request failed, only singlecall mode supported
*                  CRYPTO_NULL_PTR:     NULL PTR found
*                  CRYPTO_INVALID_LEN:  Invalid length found
*                  CRYPTO_NO_ERROR :    Request successful
* @api
*
* @pre
*
*/
static Crypto_ErrorType Crypto_VerifyServiceParameters(Crypto_JobType* pJob)
{
    Crypto_ErrorType eRetVal  = CRYPTO_NO_ERROR;
    Crypto_OperationModeType eJobMode = pJob->jobPrimitiveInputOutput.mode;

    switch (pJob->jobPrimitiveInfo->primitiveInfo->service)
    {
        case CRYPTO_HASH:
        case CRYPTO_MACGENERATE:
        case CRYPTO_SIGNATUREGENERATE:
            eRetVal = Crypto_VerifySvcParamsHashMacGenSignGen(pJob);
            break;
        case CRYPTO_MACVERIFY:
        case CRYPTO_SIGNATUREVERIFY:
            eRetVal = Crypto_VerifySvcParamsMacVerifSignVerif(pJob);
            break;
        case CRYPTO_ENCRYPT:
        case CRYPTO_DECRYPT:
            eRetVal = Crypto_VerifySvcParamsEncryptDecrypt(pJob);
            break;
        case CRYPTO_AEADENCRYPT:
            eRetVal = Crypto_VerifySvcParamsAeadEncrypt(pJob);
            break;
        case CRYPTO_AEADDECRYPT:
            eRetVal = Crypto_VerifySvcParamsAeadDecrypt(pJob);
            break;
        case CRYPTO_RANDOMGENERATE:
            /* Only single call is available for random function (start, update, finish not possible)*/
            if (CRYPTO_OPERATIONMODE_SINGLECALL == eJobMode)
            {
                if  ((NULL_PTR == pJob->jobPrimitiveInputOutput.outputPtr) || (NULL_PTR == pJob->jobPrimitiveInputOutput.outputLengthPtr))
                {
                    eRetVal = CRYPTO_NULL_PTR;
                }
                else if (0U == *pJob->jobPrimitiveInputOutput.outputLengthPtr)
                {
                    eRetVal = CRYPTO_INVALID_LEN;
                }
                else
                {
                    /* Do nothing */
                }
            }
            else
            {
                /* Only single call is available for random function (start, update, finish not possible) - return an error in this case */
                eRetVal = CRYPTO_NOT_OK;
            }
            break;

        default:
            /* Should never get here */
            eRetVal = CRYPTO_NOT_OK;
            break;
    }

    return eRetVal;
}


/**
* @brief           Verify if a certain primitive is supported by a crypto driver object
* @details         Verify if a certain primitive is supported by a crypto driver object specified by u32objectIndex
*
* @param[in]       u32ObjectId - Holds the identifier of the Crypto Driver Object.
* @param[in]       pJob - Pointer to the configuration of the job. Contains structures with job and primitive relevant information but also pointer to result buffers.
*
* @return          E_OK:     Request successful, primitive found
*                  E_NOT_OK: Request failed, primitive not found
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_VerifyPrimitive(uint32 u32ObjectId, Crypto_JobType* pJob)
{
    Std_ReturnType RetVal            = (Std_ReturnType)E_NOT_OK;
    const Crypto_PrimitiveInfoType* pJobPrimitiveInfo = pJob->jobPrimitiveInfo->primitiveInfo;
    uint32 u32Counter;
    Crypto_PrimitiveType* pCryptoKeyPrimitive;

    for (u32Counter = 0U; u32Counter < Crypto_aObjectList[u32ObjectId]->u32NoCryptoPrimitives; u32Counter++)
    {
       /*@violates @ref Crypto_c_REF_3 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
        pCryptoKeyPrimitive = (Crypto_PrimitiveType*)&Crypto_aObjectList[u32ObjectId]->pCryptoKeyPrimitives[u32Counter]; //PRQA S 0311
        if (
            (pJobPrimitiveInfo->service          == pCryptoKeyPrimitive->eService) && \
            (pJobPrimitiveInfo->algorithm.family == pCryptoKeyPrimitive->eFamily)  && \
            (pJobPrimitiveInfo->algorithm.mode   == pCryptoKeyPrimitive->eMode)
           )
        {
            RetVal = (Std_ReturnType)E_OK;
            break;
        }
    }

    return RetVal;
}

#endif /* (STD_ON == CRYPTO_DEV_ERROR_DETECT) */

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
/**
* @brief           Initializes the Crypto Driver.
* @details         Initializes the Crypto Driver.
*
* @param[in]       pconfigPtr - Pointer to a selected configuration structure
* @param[inout]    None
* @param[out]      None
*
* @api
*
* @pre
*
* @implements     Crypto_Init_Activity
*
*/
/**
* @violates @ref Crypto_c_REF_7 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
void Crypto_Init(const Crypto_ConfigType* pconfigPtr)
{
    Std_ReturnType eStatus = (Std_ReturnType)E_NOT_OK;

    /* Initialize the driver only if the driver was not already initialized */
    if (CRYPTO_UNINIT == Crypto_eDriverStatus) {
        eStatus = Crypto_Hsm_Init();

        if((Std_ReturnType)E_OK == eStatus) {
            (void)Crypto_She_Init();
            /* After initialization the crypto driver is in IDLE state */
            Crypto_eDriverStatus = CRYPTO_IDLE;
        }
#if( CRYPTO_DEV_ERROR_DETECT == STD_ON )
        else {
            (void) Det_ReportError((uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_INIT_ID, (uint8)CRYPTO_E_INIT_FAILED);
        }
#endif /* CRYPTO_DEV_ERROR_DETECT == STD_ON */
    }

}

/**
* @brief           Deinitializes the Crypto Driver.
* @details         Deinitializes the Crypto Driver.
*
* @param[in]       None
* @param[inout]    None
* @param[out]      None
*
* @api
*
* @pre
*
* @implements     Crypto_DeInit_Activity
*
*/
/**
* @violates @ref Crypto_c_REF_7 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
void Crypto_DeInit(void)
{
    if (CRYPTO_UNINIT != Crypto_eDriverStatus) {
        Crypto_She_DeInit();
        (void) Crypto_Hsm_DeInit();
        Crypto_eDriverStatus = CRYPTO_UNINIT;
    }
}
#if (CRYPTO_VERSION_INFO_API == STD_ON)
/**
* @brief           Returns the version information of this module.
* @details         Returns the version information of this module.
*
* @param[in]       pVersioninfo  - Pointer to where to store the version information of this module.
* @param[inout]    None
* @param[out]      None
*
* @api
*
* @pre
*
* @implements     Crypto_GetVersionInfo_Activity
*
*/
/**
* @violates @ref Crypto_c_REF_7 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
void Crypto_GetVersionInfo (Std_VersionInfoType* pVersioninfo)
{
#if( CRYPTO_DEV_ERROR_DETECT == STD_ON )
    if ( NULL_PTR == pVersioninfo )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_GETVERSIONINFO_ID, (uint8)CRYPTO_E_PARAM_POINTER );
    }
    else
    {
#endif /* CRYPTO_DEV_ERROR_DETECT == STD_ON */
        pVersioninfo->moduleID           = (uint16)CRYPTO_MODULE_ID;
        pVersioninfo->vendorID           = (uint16)CRYPTO_VENDOR_ID;
        pVersioninfo->sw_major_version   = (uint8)CRYPTO_SW_MAJOR_VERSION;
        pVersioninfo->sw_minor_version   = (uint8)CRYPTO_SW_MINOR_VERSION;
        pVersioninfo->sw_patch_version   = (uint8)CRYPTO_SW_PATCH_VERSION;
#if( CRYPTO_DEV_ERROR_DETECT == STD_ON )
    }
#endif /* CRYPTO_DEV_ERROR_DETECT == STD_ON */
}
#endif /* (CRYPTO_VERSION_INFO_API == STD_ON) */

/**
* @brief           Performs the crypto primitive, that is configured in the job parameter.
* @details         Performs the crypto primitive, that is configured in the job parameter.
*
* @param[in]       objectId - Holds the identifier of the Crypto Driver Object.
* @param[inout]    pJob - Pointer to the configuration of the job. Contains structures with job and primitive relevant information but also pointer to result buffers.
* @param[out]      None
* @returns         E_OK: Request successful
*                  E_NOT_OK: Request Failed
*                  CRYPTO_E_BUSY: Request Failed, Crypro Driver Object is Busy
*                  CRYPTO_E_KEY_NOT_VALID, Request failed, the key is not valid
*                  CRYPTO_E_KEY_SIZE_MISMATCH, Request failed, a key element has the wrong size
*                  CRYPTO_E_QUEUE_FULL: Request failed, the queue is full
*                  CRYPTO_E_ENTROPY_EXHAUSTION: Request failed, the entropy is exhausted
*                  CRYPTO_E_SMALL_BUFFER: The provided buffer is too small to store the result
*                  CRYPTO_E_COUNTER_OVERFLOW: The counter is overflowed.
*                  CRYPTO_E_JOB_CANCELED: The service request failed because the synchronous Job has been canceled.
* @api
*
* @pre
*
* @implements     Crypto_ProcessJob_Activity
*
*/
/**
* @violates @ref Crypto_c_REF_7 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Std_ReturnType Crypto_ProcessJob (uint32 u32ObjectId, Crypto_JobType* pJob)
{
    Crypto_VerifyObjectIdType u32ObjectStaus;

    u32ObjectStaus = Crypto_VerifyObjectId(u32ObjectId);
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /* Check whether the Crypto driver is in CRYPTO_UNINIT state */
    if ( CRYPTO_UNINIT == Crypto_eDriverStatus )
    {
        /* Crypto driver has been already initialized */
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_PROCESSJOB_ID, (uint8)CRYPTO_E_UNINIT );
        u32ObjectStaus.eFound = (Std_ReturnType)E_NOT_OK;
    }
    /* If the parameter pJob is a null pointer and if development error detection for the Crypto Driver is enabled,
       the function Crypto_ProcessJob shall report CRYPTO_E_PARAM_POINTER to the DET and return E_NOT_OK. */
    else if ( NULL_PTR == pJob )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_PROCESSJOB_ID, (uint8)CRYPTO_E_PARAM_POINTER );
        u32ObjectStaus.eFound = (Std_ReturnType)E_NOT_OK;
    }
    /* If the parameter u32ObjectId is out of range and if development error detection for the Crypto Driver is enabled,
       the function Crypto_ProcessJob shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
    else if ( (Std_ReturnType)E_NOT_OK == u32ObjectStaus.eFound )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_PROCESSJOB_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
        u32ObjectStaus.eFound = (Std_ReturnType)E_NOT_OK;
    }
    /* If the parameter pJob->jobPrimitiveInfo->primitiveInfo->service is not supported by the Crypto Driver Object and
      if development error detection for the Crypto Driver is enabled, the function Crypto_ProcessJob shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK */
    else if ( (Std_ReturnType)E_NOT_OK == Crypto_VerifyPrimitive ( u32ObjectStaus.u32ObjectIndex, pJob ) )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_PROCESSJOB_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
        u32ObjectStaus.eFound = (Std_ReturnType)E_NOT_OK;
    }
    /* If a pointer is required as an argument, but it is a null pointer, the Crypto_ProcessJob() function shall report CRYPTO_E_PARAM_POINTER. */
    else if ( CRYPTO_NULL_PTR == Crypto_VerifyServiceParameters(pJob) )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_PROCESSJOB_ID, (uint8)CRYPTO_E_PARAM_POINTER );
        u32ObjectStaus.eFound = (Std_ReturnType)E_NOT_OK;
    }
    /* If the value, which is pointed by a length pointer, is zero, and if development error detection for the Crypto Driver is enabled, the Crypto_ProcessJob() function report CRYPTO_E_PARAM_VALUE to the DET and return E_NOT_OK.
       If a length pointer is required as an argument, but the value, which is pointed by the length pointer is zero, and if development error detection for the Crypto Driver is enabled, the Crypto_ProcessJob() function report CRYPTO_E_PARAM_VALUE to the DET and return E_NOT_OK.    */
    else if ( CRYPTO_INVALID_LEN == Crypto_VerifyServiceParameters(pJob) )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_PROCESSJOB_ID, (uint8)CRYPTO_E_PARAM_VALUE );
        u32ObjectStaus.eFound = (Std_ReturnType)E_NOT_OK;
    }
    else
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
    {
#if (CRYPTO_KEYS_EXIST == 1U)
        if ( (Std_ReturnType)E_OK == u32ObjectStaus.eFound )
        {
            /* All crypto services listed in Crypto_ServiceInfoType except of CRYPTO_HASH, CRYPTO_SECCOUNTERINCREMENT, CRYPTO_SECCOUNTERREAD and CRYPTO_RANDOMGENERATE require a key represented as a key identifier. */
            u32ObjectStaus.eFound = Crypto_VerifyKeyValidity(pJob);
#endif
            if ( (Std_ReturnType)E_OK == u32ObjectStaus.eFound )
            {
                u32ObjectStaus.eFound = Crypto_Hsm_ProcessJob(u32ObjectStaus.u32ObjectIndex, pJob);
            }
#if (CRYPTO_KEYS_EXIST == 1U)
        }
#endif
    }
    /* If the buffer pJob->jobPrimitiveInput.outputPtr or pJob->jobPrimitiveInput.secondaryOutputPtr is too small to store the result of the request,
    CRYPTO_E_SMALL_BUFFER shall be returned and the function shall additionally report the runtime error CRYPTO_E_RE_SMALL_BUFFER */
    if ( (Std_ReturnType)CRYPTO_E_SMALL_BUFFER == u32ObjectStaus.eFound )
    {
        (void) Det_ReportRuntimeError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_PROCESSJOB_ID, (uint8)CRYPTO_E_RE_SMALL_BUFFER );
    }

    return u32ObjectStaus.eFound;
}

/**
* @brief           This interface removes the provided job from the queue and cancels the processing of the job if possible.
* @details         This interface removes the provided job from the queue and cancels the processing of the job if possible.
*
* @param[in]       objectId - Holds the identifier of the Crypto Driver Object.
* @param[inout]    pJob - Pointer to the configuration of the job. Contains structures with job and primitive relevant information.
* @param[out]      None
* @returns         E_OK: E_OK: Request successful, job has been removed
*                  E_NOT_OK: Request Failed, job couldn't be removed
* @api
*
* @pre
*
* @implements     Crypto_CancelJob_Activity
*
*/
/**
* @violates @ref Crypto_c_REF_7 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Std_ReturnType Crypto_CancelJob (uint32 u32ObjectId, Crypto_JobInfoType* pJob)
{
    Crypto_VerifyObjectIdType u32ObjectStaus;

    u32ObjectStaus = Crypto_VerifyObjectId(u32ObjectId);

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /* Check whether the Crypto driver is in CRYPTO_UNINIT state */
    if ( CRYPTO_UNINIT == Crypto_eDriverStatus )
    {
        /* If development error detection for the Crypto Driver is enabled: The function Crypto_CancelJob shall raise the error CRYPTO_E_UNINIT and return E_NOT_OK if the module is not yet initialized. */
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_CANCELJOB_ID, (uint8)CRYPTO_E_UNINIT );
        u32ObjectStaus.eFound = (Std_ReturnType)E_NOT_OK;
    }
    /* If development error detection for the Crypto Driver is enabled: The function Crypto_CancelJob shall raise the error CRYPTO_E_PARAM_POINTER and return E_NOT_OK if the parameter pJob is a null pointer. */
    else if ( NULL_PTR == pJob )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_CANCELJOB_ID, (uint8)CRYPTO_E_PARAM_POINTER );
        u32ObjectStaus.eFound = (Std_ReturnType)E_NOT_OK;
    }
    /* If development error detection for the Crypto Driver is enabled: The function Crypto_CancelJob shall raise the error CRYPTO_E_PARAM_HANDLE and return E_NOT_OK if the parameter ObjectId is out or range. */
    else if ( (Std_ReturnType)E_NOT_OK == u32ObjectStaus.eFound )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_CANCELJOB_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
        u32ObjectStaus.eFound = (Std_ReturnType)E_NOT_OK;
    }
    else
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
    {
        u32ObjectStaus.eFound = Crypto_Hsm_CancelJob(u32ObjectStaus.u32ObjectIndex, pJob);
        (void)pJob;
    }

    return u32ObjectStaus.eFound;
}

/**
* @brief           If asynchronous job processing is configured and there are job queues, the function is called cyclically to process queued jobs.
* @details         If asynchronous job processing is configured and there are job queues, the function is called cyclically to process queued jobs.
*
* @param[in]       None
* @param[inout]    None
* @param[out]      None
*
* @api
*
* @pre
*
* @implements  Crypto_MainFunction_Activity
*
*/
/**
* @violates @ref Crypto_c_REF_7 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
void Crypto_MainFunction (void)
{
    Crypto_Hsm_MainFunction();
}

/**
* @brief           Sets the given key element bytes to the key identified by u32CryptoKeyId.
* @details         Sets the given key element bytes to the key identified by u32CryptoKeyId.
*
* @param[in]       u32CryptoKeyId -  Holds the identifier of the key whose key element shall be set.
* @param[in]       u32KeyElementId - Holds the identifier of the key element which shall be set.
* @param[in]       pKeyPtr - Holds the pointer to the key data which shall be set as key element.
* @param[in]       u32KeyLength - Contains the length of the key element in bytes.
* @param[inout]    None
* @param[out]      None
* @returns         E_OK: E_OK: Request successful
*                  E_NOT_OK: Request Failed
*                  CRYPTO_E_BUSY: Request Failed, Crypto Driver Object is Busy
*                  CRYPTO_E_KEY_WRITE_FAIL:Request failed because write access was denied
*                  CRYPTO_E_KEY_NOT_AVAILABLE: Request failed because the key is not available
*                  CRYPTO_E_KEY_SIZE_MISMATCH: Request failed, key element size does not match size of provided data.
* @api
*
* @pre
*
* @implements     Crypto_KeyElementSet_Activity
*
*/
/**
* @violates @ref Crypto_KeyManagement_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Std_ReturnType Crypto_KeyElementSet(uint32 u32CryptoKeyId, uint32 u32KeyElementId, const uint8* pKeyPtr, uint32 u32KeyLength)
{
    Std_ReturnType eOutResponse = (Std_ReturnType)E_NOT_OK;
#if (CRYPTO_KEYS_EXIST == 1U)
    Crypto_VerifyKeyType sVerifyKey;
    Crypto_VerifyKeyElementType sVerifyKeyElement;

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /* If the Crypto Driver is not yet initialized and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementSet shall report CRYPTO_E_UNINIT to the DET and return E_NOT_OK. */
    if ( CRYPTO_UNINIT == Crypto_eDriverStatus )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTSET_ID, (uint8)CRYPTO_E_UNINIT );
    }
    /* If the parameter pKeyPtr is a null pointer and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementSet shall report CRYPTO_E_PARAM_POINTER to the DET and return E_NOT_OK. */
    else if ( NULL_PTR == pKeyPtr )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTSET_ID, (uint8)CRYPTO_E_PARAM_POINTER );
    }
    /* If u32KeyLength is zero and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementSet shall report CRYPTO_E_PARAM_VALUE to the DET and return E_NOT_OK. */
    else if ( 0U == u32KeyLength )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTSET_ID, (uint8)CRYPTO_E_PARAM_VALUE );
    }
    else
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
    {
        /* If u32CryptoKeyId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementSet shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
        /* If parameter u32KeyElementId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementSet shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
        sVerifyKey = Crypto_Hsm_VerifyKeyId(u32CryptoKeyId);
        if ((Std_ReturnType)E_OK == sVerifyKey.eFound)
        {
            if ((1U == u32KeyElementId) && ((Std_ReturnType)E_OK == Crypto_She_IsKeyManaged(u32CryptoKeyId)))
            {
                eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_WRITE_FAIL;
            }
            else
            {
            sVerifyKeyElement = Crypto_Hsm_VerifyKeyElementId(sVerifyKey.u32Counter, u32KeyElementId);
            if ((Std_ReturnType)E_OK == sVerifyKeyElement.eFound)
            {
                /* If keylength parameter of the function is smaller than the size of the key element and the key element is not configured to allow partial access
                   or if is greater than the key length configured in Tresos */
                if ( ( ( 0U == Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->bCryptoKeyElementAllowPartialAccess ) && ( u32KeyLength < Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementMaxSize ) ) ||
                    ( u32KeyLength > Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementMaxSize )
                    )
                {
                    eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_SIZE_MISMATCH;
                }
                /* If the key does not allow write access - request failed because write access was denied */
                else if ( CRYPTO_WA_DENIED == Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->eCryptoKeyElementWriteAccess )
                {
                    eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_WRITE_FAIL;
                }
                else
                {
                    /* When the KeyElementSet is called, the key state is set to invalid */
                    Crypto_aKeyList[sVerifyKey.u32Counter]->bCryptoKeyValid = 0U;
                    /* If the key element is key material, send it to HSM to store it */
                    if ( 1U == u32KeyElementId )
                    {
                        eOutResponse = Crypto_Hsm_LoadKey(Crypto_aKeyElementList[sVerifyKeyElement.u32Counter], pKeyPtr, u32KeyLength );
                    }
                    /* If the key element is different from key material (IV, seed) - store it */
                    else
                    {
                        eOutResponse = Crypto_Memcpy(pKeyPtr, Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->pCryptoElementArray, u32KeyLength);
                    }
                    /* Store the actual size of the key element */
                    if ( (Std_ReturnType)E_OK == eOutResponse )
                    {
                        Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize = u32KeyLength;
                        if (Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyAssetId != 0U)
                        {
                            (void)Crypto_Hsm_Host_AssetFree(Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyAssetId);
                            Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyAssetId = 0U;
                        }
                    }
                }
            }
            else
            {
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTSET_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
            }
            }
        }
        else
        {
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTSET_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
        }
    }
#else
    (void) u32CryptoKeyId;
    (void) u32KeyElementId;
    (void) pKeyPtr;
    (void) u32KeyLength;
#endif /* CRYPTO_KEYS_EXIST == 1 */

    return eOutResponse;
}

/**
* @brief           Sets the key state of the key identified by u32CryptoKeyId to valid.
* @details         Sets the key state of the key identified by u32CryptoKeyId to valid.
*
* @param[in]       u32CryptoKeyId - Holds the identifier of the key which shall be set to valid.
* @param[inout]    None
* @param[out]      None
* @returns         E_OK: E_OK: Request successful
*                  E_NOT_OK: Request Failed
*                  CRYPTO_E_BUSY: Request Failed, Crypto Driver Object is Busy
* @api
*
* @pre
*
* @implements     Crypto_KeySetValid_Activity
*
*/
/**
* @violates @ref Crypto_KeyManagement_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Std_ReturnType Crypto_KeySetValid (uint32 u32CryptoKeyId)
{
    Std_ReturnType eOutResponse = (Std_ReturnType)E_NOT_OK;
#if (CRYPTO_KEYS_EXIST == 1U)
    Crypto_VerifyKeyType sVerifyKey;
    uint32 u32KeyIndex = 0U;

    /* If the key is valid, save the position of the key */
    sVerifyKey = Crypto_Hsm_VerifyKeyId ( u32CryptoKeyId );
    if ( (Std_ReturnType)E_OK == sVerifyKey.eFound )
    {
        u32KeyIndex = sVerifyKey.u32Counter;
    }
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /* If the module is not yet initialized and development error detection for the Crypto Driver is enabled, the function Crypto_KeySetValid shall report CRYPTO_E_UNINIT to the DET and return E_NOT_OK. */
    if ( CRYPTO_UNINIT == Crypto_eDriverStatus )
    {
        /* Crypto driver has been already initialized */
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYVALIDSET_ID, (uint8)CRYPTO_E_UNINIT );
        eOutResponse = (Std_ReturnType)E_NOT_OK;
    }
    /* If parameter u32CryptoKeyId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeySetValid shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
    else if ( (Std_ReturnType)E_NOT_OK == sVerifyKey.eFound )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYVALIDSET_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
        eOutResponse = (Std_ReturnType)E_NOT_OK;
    }
    else
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
    {
        /* set the key to be valid */
        Crypto_aKeyList[u32KeyIndex]->bCryptoKeyValid = 1U;
        eOutResponse = (Std_ReturnType)E_OK;
    }
#else
    (void) u32CryptoKeyId;
#endif /* CRYPTO_KEYS_EXIST == 1 */

    return eOutResponse;
}

/**
* @brief           This interface shall be used to get a key element of the key identified by the u32CryptoKeyId and store the key element in the memory location pointed by the result pointer.
* @details         This interface shall be used to get a key element of the key identified by the u32CryptoKeyId and store the key element in the memory location pointed by the result pointer.
*                  Note: If the actual key element is directly mapped to flash memory, there could be a bigger delay when calling this function (synchronous operation).
*
* @param[in]       u32CryptoKeyId -     Holds the identifier of the key whose key element shall be returned.
* @param[in]       u32KeyElementId -    Holds the identifier of the key element which shall be returned.
* @param[inout]    pResultLengthPtr - Holds a pointer to a memory location in which the length information is stored. On calling this function this parameter shall contain the size of the buffer provided by pResultPtr.
*                                    If the key element is configured to allow partial access, this parameter contains the amount of data which should be read from the key element.
*                                    The size may not be equal to the size of the provided buffer anymore. When the request has finished, the amount of data that has been stored shall be stored.
* @param[out]      pResultPtr         Holds the pointer of the buffer for the returned key element
* @returns         E_OK: E_OK: Request successful
*                  E_NOT_OK: Request Failed
*                  CRYPTO_E_BUSY: Request Failed, Crypto Driver Object is Busy
*                  CRYPTO_E_KEY_NOT_AVAILABLE: Request failed, the requested key element is not available
*                  CRYPTO_E_KEY_READ_FAIL: Request failed because read access was denied
*                  CRYPTO_E_SMALL_BUFFER: The provided buffer is too small to store the result
* @api
*
* @pre
*
* @implements     Crypto_KeyElementGet_Activity
*
*/
/**
* @violates @ref Crypto_KeyManagement_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Std_ReturnType Crypto_KeyElementGet(uint32 u32CryptoKeyId, uint32 u32KeyElementId, uint8* pResultPtr, uint32* pResultLengthPtr)
{
    Std_ReturnType eOutResponse = (uint8)E_NOT_OK;
#if (CRYPTO_KEYS_EXIST == 1U)
    Crypto_VerifyKeyType sVerifyKey;
    Crypto_VerifyKeyElementType sVerifyKeyElement;

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /* If the module is not yet initialized and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementGet shall report CRYPTO_E_UNINIT to the DET and return E_NOT_OK. */
    if ( CRYPTO_UNINIT == Crypto_eDriverStatus )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTGET_ID, (uint8)CRYPTO_E_UNINIT );
    }
    /* If the parameter pResultPtr is a null pointer and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementGet shall report CRYPTO_E_PARAM_POINTER the DET and return E_NOT_OK. */
    /* If the parameter pResultLengthPtr is a null pointer and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementGet shall report CRYPTO_E_PARAM_POINTER to the DET and return E_NOT_OK. */
    else if ( ( NULL_PTR == pResultPtr ) || ( NULL_PTR == pResultLengthPtr ) )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTGET_ID, (uint8)CRYPTO_E_PARAM_POINTER );
    }
    /* If the value, which is pointed by pResultLengthPtr is zero and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementGet shall report CRYPTO_E_PARAM_VALUE to the DET and return E_NOT_OK. */
    else if (0U == *pResultLengthPtr)
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTGET_ID, (uint8)CRYPTO_E_PARAM_VALUE );
    }
    else
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
    {
        /* If the parameter u32CryptoKeyId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementGet shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
        /* If the parameter u32KeyElementId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementGet shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
        sVerifyKey = Crypto_Hsm_VerifyKeyId (u32CryptoKeyId);
        if ( (Std_ReturnType)E_OK == sVerifyKey.eFound )
        {
            if ((1U == u32KeyElementId) && ((Std_ReturnType)E_OK == Crypto_She_IsKeyManaged(u32CryptoKeyId)))
            {
                eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_READ_FAIL;
            }
            else
            {
            /* Check if the key is valid */
            sVerifyKeyElement = Crypto_Hsm_VerifyKeyElementId (sVerifyKey.u32Counter, u32KeyElementId);
            if ( (Std_ReturnType)E_OK == sVerifyKeyElement.eFound )
            {
                /* Request failed because read acces was denied */
                if ( CRYPTO_RA_DENIED ==  Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->eCryptoKeyElementReadAccess )
                {
                    eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_READ_FAIL;
                }
                /* If the buffer pResultPtr is too small to store the result of the request, CRYPTO_E_SMALL_BUFFER shall be returned and if development error detection is enabled, CRYPTO_E_SMALL_BUFFER shall be reported to the DET. */
                else if ( *pResultLengthPtr < Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize )
                {
                    eOutResponse = (Std_ReturnType)CRYPTO_E_SMALL_BUFFER;
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
                    (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTGET_ID, (uint8)CRYPTO_E_SMALL_BUFFER );
#endif
                }
                else
                {
                    /* If the key element is key material, HSM will retrieve the key */
                    if (1U == u32KeyElementId)
                    {
                        eOutResponse = Crypto_Hsm_ExportRamKey (Crypto_aKeyElementList[sVerifyKeyElement.u32Counter], pResultLengthPtr, pResultPtr);
                    }
                    /* If the key element is different from key material (IV, seed) */
                    else
                    {
                        eOutResponse = Crypto_Memcpy (Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->pCryptoElementArray, pResultPtr, Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize);
                        if ( (Std_ReturnType)E_OK == eOutResponse )
                        {
                            /* When the request has finished, the amount of data that has been stored shall be stored. */
                            *pResultLengthPtr = Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize;
                        }
                    }
                }
            }
            else
            {
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTGET_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
            }
            }
        }
        else
        {
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTGET_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
        }
    }

    /* If the function Crypto_KeyElementGet returns CRYPTO_E_KEY_NOT_AVAILABLE, the function shall additionally report the runtime error CRYPTO_E_RE_KEY_NOT_AVAILABLE */
    if ( (Std_ReturnType)CRYPTO_E_KEY_NOT_AVAILABLE == eOutResponse )
    {
        (void) Det_ReportRuntimeError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTGET_ID, (uint8)CRYPTO_E_RE_KEY_NOT_AVAILABLE );
    }
    /* If the function Crypto_KeyElementGet returns CRYPTO_E_KEY_READ_FAIL, the function shall additionally report the runtime error CRYPTO_E_RE_KEY_READ_FAIL. */
    else if ( (Std_ReturnType)CRYPTO_E_KEY_READ_FAIL == eOutResponse )
    {
        (void) Det_ReportRuntimeError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTGET_ID, (uint8)CRYPTO_E_RE_KEY_READ_FAIL );
    }
    else
    {
        /* do nothing */
    }
#else
    (void) u32CryptoKeyId;
    (void) u32KeyElementId;
    (void) pResultPtr;
    (void) pResultLengthPtr;
#endif /* CRYPTO_KEYS_EXIST == 1 */

    return eOutResponse;
}

/**
* @brief           Copies a key element to another key element in the same crypto driver.
* @details         Copies a key element to another key element in the same crypto driver.
*                  Note: If the actual key element is directly mapped to flash memory, there could be a bigger delay when calling this function (synchronous operation)
*
* @param[in]       u32CryptoKeyId -         Holds the identifier of the key whose key element shall be the source element.
* @param[in]       u32KeyElementId -        Holds the identifier of the key element which shall be the source for the copy operation.
* @param[in]       u32TargetCryptoKeyId -   Holds the identifier of the key whose key element shall be the destination element.
* @param[in]       u32TargetKeyElementId -  Holds the identifier of the key element which shall be the destination for the copy operation.
* @param[inout]    None
* @param[out]      None
* @returns         E_OK: E_OK: Request successful
*                  E_NOT_OK: Request Failed
*                  CRYPTO_E_BUSY: Request Failed, Crypto Driver Object is Busy
*                  CRYPTO_E_KEY_NOT_AVAILABLE: Request failed, the requested key element is not available
*                  CRYPTO_E_KEY_READ_FAIL: Request failed, not allowed to extract key element
*                  CRYPTO_E_KEY_WRITE_FAIL: Request failed, not allowed to write key element.
*                  CRYPTO_E_KEY_SIZE_MISMATCH: Request failed, key element sizes are not compatible.
* @api
*
* @pre
*
* @implements     Crypto_KeyElementCopy_Activity
*
*/
/**
* @violates @ref Crypto_KeyManagement_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Std_ReturnType Crypto_KeyElementCopy(uint32 u32CryptoKeyId, uint32 u32KeyElementId, uint32 u32TargetCryptoKeyId, uint32 u32TargetKeyElementId)
{
    Std_ReturnType eOutResponse = (uint8)E_NOT_OK;
#if (CRYPTO_KEYS_EXIST == 1U)
    Crypto_VerifyKeyType sVerifyKey;
    Crypto_VerifyKeyType sVerifyTargetKey;
    Crypto_VerifyKeyElementType sVerifyKeyElement;
    Crypto_VerifyKeyElementType sVerifyTargetKeyElement;

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /* If the Crypto Driver is not yet initialized and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementCopy shall report CRYPTO_E_UNINIT to the DET and return E_NOT_OK. */
    if ( CRYPTO_UNINIT == Crypto_eDriverStatus )
    {
        /* Crypto driver has been already initialized */
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTCOPY_ID, (uint8)CRYPTO_E_UNINIT );
    }
    else
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
    {
        /* If u32CryptoKeyId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementCopy shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
        /* If u32TargetCryptoKeyId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementCopy shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
        /* If parameter u32KeyElementId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementCopy shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
        /* If parameter u32TargetKeyElementId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementCopy shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
        sVerifyKey = Crypto_Hsm_VerifyKeyId ( u32CryptoKeyId );
        sVerifyTargetKey = Crypto_Hsm_VerifyKeyId ( u32TargetCryptoKeyId );
        if ( ( (Std_ReturnType)E_OK == sVerifyKey.eFound ) && ( (Std_ReturnType)E_OK == sVerifyTargetKey.eFound ) )
        {
            if ((1U == u32KeyElementId) && ((Std_ReturnType)E_OK == Crypto_She_IsKeyManaged(u32CryptoKeyId)))
            {
                eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_READ_FAIL;
            }
            else if ((1U == u32TargetKeyElementId) && ((Std_ReturnType)E_OK == Crypto_She_IsKeyManaged(u32TargetCryptoKeyId)))
            {
                eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_WRITE_FAIL;
            }
            else
            {
            sVerifyKeyElement = Crypto_Hsm_VerifyKeyElementId ( sVerifyKey.u32Counter, u32KeyElementId );
            sVerifyTargetKeyElement = Crypto_Hsm_VerifyKeyElementId ( sVerifyTargetKey.u32Counter, u32TargetKeyElementId );
            if ( ( (Std_ReturnType)E_OK == sVerifyKeyElement.eFound ) && ( (Std_ReturnType)E_OK == sVerifyTargetKeyElement.eFound ) )
            {
                /* Request failed, not allowed to extract key element */
                if ( CRYPTO_RA_DENIED == Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->eCryptoKeyElementReadAccess )
                {
                    eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_READ_FAIL;
                }
                /* Request failed, not allowed to write key element */
                else if ( CRYPTO_WA_DENIED == Crypto_aKeyElementList[sVerifyTargetKeyElement.u32Counter]->eCryptoKeyElementWriteAccess )
                {
                    eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_WRITE_FAIL;
                }
                /* Incompatible sizes between key elements */
                else if (
                          ( Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize > Crypto_aKeyElementList[sVerifyTargetKeyElement.u32Counter]->u32CryptoKeyElementMaxSize ) || \
                          (
                            ( Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize != Crypto_aKeyElementList[sVerifyTargetKeyElement.u32Counter]->u32CryptoKeyElementMaxSize ) && \
                            ( 0U == Crypto_aKeyElementList[sVerifyTargetKeyElement.u32Counter]->bCryptoKeyElementAllowPartialAccess )
                          )
                         )
                {
                    eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_SIZE_MISMATCH;
                }
                else
                {
                    eOutResponse = Crypto_Memcpy(Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->pCryptoElementArray, Crypto_aKeyElementList[sVerifyTargetKeyElement.u32Counter]->pCryptoElementArray , Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize);
                    /* If everything went fine, store the actual size of the element */
                    if ( (Std_ReturnType)E_OK == eOutResponse )
                    {
                        Crypto_aKeyElementList[sVerifyTargetKeyElement.u32Counter]->u32CryptoKeyElementActualSize = Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize;
                    }
                }
            }
            else
            {
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTCOPY_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
            }
            }
        }
        else
        {
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTCOPY_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
        }
    }

#else
    (void) u32CryptoKeyId;
    (void) u32KeyElementId;
    (void) u32TargetCryptoKeyId;
    (void) u32TargetKeyElementId;
#endif /* CRYPTO_KEYS_EXIST == 1 */

    return eOutResponse;
}

Std_ReturnType Crypto_KeyElementCopyPartial(uint32 u32CryptoKeyId, uint32 u32KeyElementId, uint32 u32KeyElementSourceOffset, uint32 u32KeyElementTargetOffset, uint32 u32KeyElementCopyLength, uint32 u32TargetCryptoKeyId, uint32 u32TargetKeyElementId)
{
    Std_ReturnType eOutResponse = (uint8)E_NOT_OK;
#if (CRYPTO_KEYS_EXIST == 1U)
    Crypto_VerifyKeyType sVerifyKey;
    Crypto_VerifyKeyType sVerifyTargetKey;
    Crypto_VerifyKeyElementType sVerifyKeyElement;
    Crypto_VerifyKeyElementType sVerifyTargetKeyElement;

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /* If the Crypto Driver is not yet initialized and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementCopy shall report CRYPTO_E_UNINIT to the DET and return E_NOT_OK. */
    if ( CRYPTO_UNINIT == Crypto_eDriverStatus )
    {
        /* Crypto driver has been already initialized */
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTCOPY_ID, (uint8)CRYPTO_E_UNINIT );
    }
    else
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
    {
        /* If u32CryptoKeyId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementCopy shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
        /* If u32TargetCryptoKeyId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementCopy shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
        /* If parameter u32KeyElementId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementCopy shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
        /* If parameter u32TargetKeyElementId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementCopy shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
        sVerifyKey = Crypto_Hsm_VerifyKeyId ( u32CryptoKeyId );
        sVerifyTargetKey = Crypto_Hsm_VerifyKeyId ( u32TargetCryptoKeyId );
        if ( ( (Std_ReturnType)E_OK == sVerifyKey.eFound ) && ( (Std_ReturnType)E_OK == sVerifyTargetKey.eFound ) )
        {
            if ((1U == u32KeyElementId) && ((Std_ReturnType)E_OK == Crypto_She_IsKeyManaged(u32CryptoKeyId)))
            {
                eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_READ_FAIL;
            }
            else if ((1U == u32TargetKeyElementId) && ((Std_ReturnType)E_OK == Crypto_She_IsKeyManaged(u32TargetCryptoKeyId)))
            {
                eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_WRITE_FAIL;
            }
            else
            {
            sVerifyKeyElement = Crypto_Hsm_VerifyKeyElementId ( sVerifyKey.u32Counter, u32KeyElementId );
            sVerifyTargetKeyElement = Crypto_Hsm_VerifyKeyElementId ( sVerifyTargetKey.u32Counter, u32TargetKeyElementId );
            if ( ( (Std_ReturnType)E_OK == sVerifyKeyElement.eFound ) && ( (Std_ReturnType)E_OK == sVerifyTargetKeyElement.eFound ) )
            {
                /* Request failed, not allowed to extract key element */
                if ( CRYPTO_RA_DENIED == Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->eCryptoKeyElementReadAccess )
                {
                    eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_READ_FAIL;
                }
                /* Request failed, not allowed to write key element */
                else if ( CRYPTO_WA_DENIED == Crypto_aKeyElementList[sVerifyTargetKeyElement.u32Counter]->eCryptoKeyElementWriteAccess )
                {
                    eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_WRITE_FAIL;
                }
                /* Incompatible sizes between key elements */
                else if (
                          ( Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize > Crypto_aKeyElementList[sVerifyTargetKeyElement.u32Counter]->u32CryptoKeyElementMaxSize ) || \
                          (
                            ( Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize != Crypto_aKeyElementList[sVerifyTargetKeyElement.u32Counter]->u32CryptoKeyElementMaxSize ) && \
                            ( 0U == Crypto_aKeyElementList[sVerifyTargetKeyElement.u32Counter]->bCryptoKeyElementAllowPartialAccess )
                          )
                         )
                {
                    eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_SIZE_MISMATCH;
                }
                else
                {
                    eOutResponse = E_NOT_OK;
                }
            }
            else
            {
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTCOPY_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
            }
            }
        }
        else
        {
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTCOPY_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
        }
    }


#else
    (void) u32CryptoKeyId;
    (void) u32KeyElementId;
    (void) u32TargetCryptoKeyId;
    (void) u32TargetKeyElementId;
#endif /* CRYPTO_KEYS_EXIST == 1 */

    return eOutResponse;
}

/**
* @brief           Copies a key with all its elements to another key in the same crypto driver.
* @details         Copies a key with all its elements to another key in the same crypto driver.
*                  Note: If the actual key element is directly mapped to flash memory, there could be a bigger delay when calling this function (synchronous operation)
*
* @param[in]       u32CryptoKeyId -         Holds the identifier of the key whose key element shall be the source element.
* @param[in]       u32TargetCryptoKeyId -   Holds the identifier of the key whose key element shall be the destination element.
* @param[inout]    None
* @param[out]      None
* @returns         E_OK: E_OK: Request successful
*                  E_NOT_OK: Request Failed
*                  CRYPTO_E_BUSY: Request Failed, Crypto Driver Object is Busy
*                  CRYPTO_E_KEY_NOT_AVAILABLE: Request failed, the requested key element is not available
*                  CRYPTO_E_KEY_READ_FAIL: Request failed, not allowed to extract key element
*                  CRYPTO_E_KEY_WRITE_FAIL: Request failed, not allowed to write key element.
*                  CRYPTO_E_KEY_SIZE_MISMATCH: Request failed, key element sizes are not compatible.
* @api
*
* @pre
*
* @implements     Crypto_KeyCopy_Activity
*
*/
/**
* @violates @ref Crypto_KeyManagement_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Std_ReturnType Crypto_KeyCopy(uint32 u32CryptoKeyId, uint32 u32TargetCryptoKeyId)
{
    Std_ReturnType eOutResponse = (Std_ReturnType)E_OK;
#if (CRYPTO_KEYS_EXIST == 1U)
    uint32 u32KeyIndex = 0U;
    uint32 u32TargetCryptoKeyIndex = 0U;
    uint32 u32Counter1 = 0U;
    uint32 u32Counter2 = 0U;
    boolean bFound = (boolean)FALSE;
    Crypto_VerifyKeyType sVerifyKey;
    Crypto_VerifyKeyType sVerifyTargetKey;

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /* If the Crypto Driver is not yet initialized and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyCopy shall report CRYPTO_E_UNINIT to the DET and return E_NOT_OK. */
    if ( CRYPTO_UNINIT == Crypto_eDriverStatus )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYCOPY_ID, (uint8)CRYPTO_E_UNINIT );
        eOutResponse = (Std_ReturnType)E_NOT_OK;
    /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
    }
    else
#endif
    {
        /* If u32CryptoKeyId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyCopy shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
        /* If u32TargetCryptoKeyId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyCopy shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
        sVerifyKey = Crypto_Hsm_VerifyKeyId ( u32CryptoKeyId );
        if ( (Std_ReturnType)E_OK == sVerifyKey.eFound )
        {
            u32KeyIndex = sVerifyKey.u32Counter;
            sVerifyTargetKey = Crypto_Hsm_VerifyKeyId ( u32TargetCryptoKeyId );
            if ( (Std_ReturnType)E_OK == sVerifyTargetKey.eFound )
            {
                u32TargetCryptoKeyIndex = sVerifyTargetKey.u32Counter;
                if ((Std_ReturnType)E_OK == Crypto_She_IsKeyManaged(u32CryptoKeyId))
                {
                    eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_READ_FAIL;
                }
                else if ((Std_ReturnType)E_OK == Crypto_She_IsKeyManaged(u32TargetCryptoKeyId))
                {
                    eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_WRITE_FAIL;
                }
                else
                {
                /* Verify if all the key elements are compatible (have the same key element ID) and have read/write access */
                if ( Crypto_aKeyList[u32KeyIndex]->pCryptoKeyElementList->u32NoCryptoKeyElements > Crypto_aKeyList[u32TargetCryptoKeyIndex]->pCryptoKeyElementList->u32NoCryptoKeyElements )
                {
                    eOutResponse = (Std_ReturnType)E_NOT_OK;
                }
                else
                {
                    for ( u32Counter1 = 0U; u32Counter1 < Crypto_aKeyList[u32KeyIndex]->pCryptoKeyElementList->u32NoCryptoKeyElements; u32Counter1++ )
                    {
                        bFound = (boolean)FALSE;
                        for ( u32Counter2 = 0U; ( ( u32Counter2 < Crypto_aKeyList[u32TargetCryptoKeyIndex]->pCryptoKeyElementList->u32NoCryptoKeyElements ) && ( (boolean)FALSE == bFound ) ); u32Counter2++ )
                        {
                            /*@violates @ref Crypto_KeyManagement_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
                            if (Crypto_aKeyElementList[Crypto_aKeyList[u32KeyIndex]->pCryptoKeyElementList->u32CryptoKeyElements[u32Counter1]]->u32CryptoKeyElementId ==  \
                                /*@violates @ref Crypto_KeyManagement_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
                                Crypto_aKeyElementList[Crypto_aKeyList[u32TargetCryptoKeyIndex]->pCryptoKeyElementList->u32CryptoKeyElements[u32Counter2]]->u32CryptoKeyElementId)
                            {
                                bFound = (boolean)TRUE;
                                /*@violates @ref Crypto_KeyManagement_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
                                (void) Crypto_Memcpy(Crypto_aKeyElementList[Crypto_aKeyList[u32KeyIndex]->pCryptoKeyElementList->u32CryptoKeyElements[u32Counter1]]->pCryptoElementArray, Crypto_aKeyElementList[Crypto_aKeyList[u32TargetCryptoKeyIndex]->pCryptoKeyElementList->u32CryptoKeyElements[u32Counter2]]->pCryptoElementArray , Crypto_aKeyElementList[Crypto_aKeyList[u32KeyIndex]->pCryptoKeyElementList->u32CryptoKeyElements[u32Counter1]]->u32CryptoKeyElementActualSize);
                                /*@violates @ref Crypto_KeyManagement_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
                                Crypto_aKeyElementList[Crypto_aKeyList[u32TargetCryptoKeyIndex]->pCryptoKeyElementList->u32CryptoKeyElements[u32Counter2]]->u32CryptoKeyElementActualSize = Crypto_aKeyElementList[Crypto_aKeyList[u32KeyIndex]->pCryptoKeyElementList->u32CryptoKeyElements[u32Counter1]]->u32CryptoKeyElementActualSize;
                            }
                        }
                    }
                }
                }
            }
            else
            {
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYCOPY_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
                eOutResponse = (Std_ReturnType)E_NOT_OK;
            }
        }
        else
        {
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYCOPY_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
            eOutResponse = (Std_ReturnType)E_NOT_OK;
        }
    }
#else
    (void) u32CryptoKeyId;
    (void) u32TargetCryptoKeyId;
#endif /* CRYPTO_KEYS_EXIST == 1 */

    return eOutResponse;
}

/**
* @brief           Used to retrieve information which key elements are available in a given key.
* @details         Used to retrieve information which key elements are available in a given key.
*
* @param[in]       u32CryptoKeyId            -   Holds the identifier of the key whose available element ids shall be exported.
* @param[in]       pKeyElementIdsLengthPtr -   Holds a pointer to the memory location in which the number of key elements in the given key is stored.
*                                             On calling this function, this parameter shall contain the size of the buffer provided by pKeyElementIdsPtr.
*                                             When the request has finished, the actual number of key elements shall be stored.
* @param[inout]    None
* @param[out]      pKeyElementIdsPtr       -   Contains the pointer to the array where the ids of the key elements shall be stored.
* @returns         E_OK: E_OK: Request successful
*                  E_NOT_OK: Request Failed
*                  CRYPTO_E_BUSY: Request Failed, Crypto Driver Object is Busy
*                  CRYPTO_E_SMALL_BUFFER: The provided buffer is too small to store the result
*
* @api
*
* @pre
*
* @implements     Crypto_KeyElementIdsGet_Activity
*
*/
/**
* @violates @ref Crypto_KeyManagement_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Std_ReturnType Crypto_KeyElementIdsGet (uint32 u32CryptoKeyId, uint32* pKeyElementIdsPtr, uint32* pKeyElementIdsLengthPtr)
{
    Std_ReturnType eOutResponse = (Std_ReturnType)E_NOT_OK;
#if (CRYPTO_KEYS_EXIST == 1U)
    uint32 u32KeyIndex = 0U;
    uint32 u32Index = 0U;
    Crypto_VerifyKeyType sVerifyKey;

    sVerifyKey = Crypto_Hsm_VerifyKeyId (u32CryptoKeyId);
    if ( (Std_ReturnType)E_OK == sVerifyKey.eFound )
    {
        u32KeyIndex = sVerifyKey.u32Counter;
    }
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /* If the Crypto Driver is not yet initialized and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyElementIdsGet shall report CRYPTO_E_UNINIT to the DET and return E_NOT_OK. */
    if ( CRYPTO_UNINIT == Crypto_eDriverStatus )
    {
        /* Crypto driver has been already initialized */
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTIDSGET_ID, (uint8)CRYPTO_E_UNINIT );
        eOutResponse = (Std_ReturnType)E_NOT_OK;
    }
    /* If u32CryptoKeyId is out of range and if development error detection for the Crypto Driver is enabled,
    the function Crypto_KeyElementIdsGet shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
    else if ( (Std_ReturnType)E_NOT_OK == sVerifyKey.eFound )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTIDSGET_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
        eOutResponse = (Std_ReturnType)E_NOT_OK;
    }
    /* If the buffer pKeyElementIdsPtr is too small to store the result of the request,
    CRYPTO_E_SMALL_BUFFER shall be returned and if development error detection is enabled, CRYPTO_E_SMALL_BUFFER shall be reported to the DET. */
    else if ( Crypto_aKeyList[u32KeyIndex]->pCryptoKeyElementList->u32NoCryptoKeyElements > *pKeyElementIdsLengthPtr ) //PRQA S 2812
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYELEMENTIDSGET_ID, (uint8)CRYPTO_E_SMALL_BUFFER );
        eOutResponse = (Std_ReturnType)CRYPTO_E_SMALL_BUFFER;
    }
    else
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
    {
        if ( ( NULL_PTR != pKeyElementIdsPtr ) && ( NULL_PTR != pKeyElementIdsLengthPtr ) )
        {
            *pKeyElementIdsLengthPtr = Crypto_aKeyList[u32KeyIndex]->pCryptoKeyElementList->u32NoCryptoKeyElements;
            for (u32Index = 0U; u32Index < Crypto_aKeyList[u32KeyIndex]->pCryptoKeyElementList->u32NoCryptoKeyElements; u32Index++ )
            {
                /*@violates @ref Crypto_KeyManagement_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
                *pKeyElementIdsPtr = Crypto_aKeyElementList[Crypto_aKeyList[u32KeyIndex]->pCryptoKeyElementList->u32CryptoKeyElements[u32Index]]->u32CryptoKeyElementId;
                /*@violates @ref Crypto_KeyManagement_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
                pKeyElementIdsPtr++;
            }
            eOutResponse = (Std_ReturnType)E_OK;
        }
    }
#else
    (void) u32CryptoKeyId;
    (void) pKeyElementIdsPtr;
    (void) pKeyElementIdsLengthPtr;
#endif /* CRYPTO_KEYS_EXIST == 1 */

    return eOutResponse;
}

/**
* @brief           This function generates the internal seed state using the provided entropy source. Furthermore, this function can be used to update the seed state with new entropy.
* @details         This function generates the internal seed state using the provided entropy source. Furthermore, this function can be used to update the seed state with new entropy.
*
* @param[in]       u32CryptoKeyId            -   Holds the identifier of the key for which a new seed shall be generated.
* @param[in]       pSeedPtr                -   Holds a pointer to the memory location which contains the data to feed the entropy.
* @param[in]       u32SeedLength             -   Contains the length of the entropy in bytes.
*
* @param[inout]    None
* @param[out]      None
* @returns         E_OK: E_OK: Request successful
*                  E_NOT_OK: Request Failed
*
* @api
*
* @pre
*
* @implements     Crypto_RandomSeed_Activity
*
*/
/**
* @violates @ref Crypto_KeyManagement_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Std_ReturnType Crypto_RandomSeed(uint32 u32CryptoKeyId,  const uint8* pSeedPtr, uint32 u32SeedLength)
{
    Std_ReturnType eOutResponse = (Std_ReturnType)E_NOT_OK;
    Crypto_VerifyKeyType sVerifyKey;

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /* If the module is not yet initialized and if development error detection for the Crypto Driver is enabled, the function Crypto_RandomSeed shall report CRYPTO_E_UNINIT to the DET and return E_NOT_OK. */
    if ( CRYPTO_UNINIT == Crypto_eDriverStatus )
    {
        /* Crypto driver has been already initialized */
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_RANDOMSEED_ID, (uint8)CRYPTO_E_UNINIT );
    }
    /* If the parameter pSeedPtr is a null pointer and if development error detection for the Crypto Driver is enabled, the function Crypto_RandomSeed shall report CRYPTO_E_PARAM_POINTER to the DET and return E_NOT_OK. */
    else if ( NULL_PTR == pSeedPtr )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_RANDOMSEED_ID, (uint8)CRYPTO_E_PARAM_POINTER );
    }
    /* If u32SeedLength is zero and if development error detection for the Crypto Driver is enabled, the function Crypto_RandomSeed shall report CRYPTO_E_PARAM_VALUE to the DET and return E_NOT_OK. */
    else if  ( 0U == u32SeedLength )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_RANDOMSEED_ID, (uint8)CRYPTO_E_PARAM_VALUE );
    }
    else
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
    {
        /* If the parameter u32CryptoKeyId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_RandomSeed shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
        sVerifyKey = Crypto_Hsm_VerifyKeyId ( u32CryptoKeyId );
        if ( (Std_ReturnType)E_OK == sVerifyKey.eFound )
        {
            eOutResponse = E_OK;
        }
        else
        {
            (void)pSeedPtr;
            (void)u32SeedLength;
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_RANDOMSEED_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
#endif
        }
    }

    return eOutResponse;
}

/**
* @brief           Generates new key material store it in the key identified by u32CryptoKeyId.
* @details         Generates new key material store it in the key identified by u32CryptoKeyId.
*
* @param[in]       u32CryptoKeyId            -   Holds the identifier of the key which is to be updated with the generated value.
* @param[inout]    None
* @param[out]      None
* @returns         E_OK: E_OK: Request successful
*                  E_NOT_OK: Request Failed
*                  E_BUSY: Request Failed, Crypto Driver Object is Busy
*
* @api
*
* @pre
*
* @implements     Crypto_KeyGenerate_Activity
*
*/
/**
* @violates @ref Crypto_KeyManagement_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Std_ReturnType Crypto_KeyGenerate(uint32 u32CryptoKeyId)
{
    Std_ReturnType eOutResponse = (Std_ReturnType)E_NOT_OK;
#if (CRYPTO_KEYS_EXIST == 1U && CRYPTO_KEY_GEN_EXIST == 1U)
    Crypto_VerifyKeyType sVerifyKey;
    sVerifyKey = Crypto_Hsm_VerifyKeyId (u32CryptoKeyId);
    Crypto_VerifyKeyElementType sVerifyKeyElement;
    uint32 u32Counter = 0U;
    boolean eFound = (boolean)FALSE;

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /* If the module is not yet initialized and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyGenerate shall report CRYPTO_E_UNINIT to the DET and return E_NOT_OK. */
    if ( CRYPTO_UNINIT == Crypto_eDriverStatus )
    {
        /* Crypto driver has been already initialized */
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYGENERATE_ID, (uint8)CRYPTO_E_UNINIT );
        eOutResponse = (Std_ReturnType)E_NOT_OK;
    }
    /* If the parameter u32CryptoKeyId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyGenerate shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
    else if ( (Std_ReturnType)E_NOT_OK == sVerifyKey.eFound )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYGENERATE_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
        eOutResponse = (Std_ReturnType)E_NOT_OK;
    }
    else
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
    {
        if ( (Std_ReturnType)E_OK == sVerifyKey.eFound )
        {
            if ((Std_ReturnType)E_OK == Crypto_She_IsKeyManaged(u32CryptoKeyId))
            {
                eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_WRITE_FAIL;
            }
            else
            {
                for ( u32Counter = 0U; ( u32Counter < CRYPTO_NUMBER_OF_KEY_GEN_ELEMENTS ); u32Counter++ )
                {
                    if (u32CryptoKeyId == Crypto_aKeyGenerateList[u32Counter]->pCryptoKeyList->u32CryptoKeyId)
                    {
                        eFound = (boolean)TRUE;
                        break;
                    }
                }
                if ((boolean)TRUE == eFound)
                {
                    /* Check if the key is valid */
                    sVerifyKeyElement = Crypto_Hsm_VerifyKeyElementId (sVerifyKey.u32Counter, 1);
                    if ( (Std_ReturnType)E_OK == sVerifyKeyElement.eFound )
                    {
                        /* Request failed because read acces was denied */
                        if ( CRYPTO_WA_DENIED == Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->eCryptoKeyElementWriteAccess )
                        {
                            eOutResponse = (Std_ReturnType)CRYPTO_E_KEY_WRITE_FAIL;
                        }
                        else
                        {
                            eOutResponse = Crypto_Hsm_GenerateRamKeysRandom(Crypto_aKeyElementList[sVerifyKeyElement.u32Counter], Crypto_aKeyGenerateList[u32Counter]->keySecretSize);
                            if (Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyAssetId != 0U)
                            {
                                (void)Crypto_Hsm_Host_AssetFree(Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyAssetId);
                                Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyAssetId = 0U;
                            }
                        }
                    }
                    else
                    {
                        eOutResponse = (Std_ReturnType)E_NOT_OK;
                    }
                }
                else
                {
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
                    (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYGENERATE_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
#endif
                    eOutResponse = (Std_ReturnType)E_NOT_OK;
                }
            }
        }
        else
        {
            (void)u32CryptoKeyId;
        }
    }
#else
    (void) u32CryptoKeyId;
#endif /* CRYPTO_KEYS_EXIST == 1U && CRYPTO_KEY_GEN_EXIST == 1U */

    return eOutResponse;
}

/**
* @brief           Derives a new key by using the key elements in the given key identified by the u32CryptoKeyId.
* @details         Derives a new key by using the key elements in the given key identified by the u32CryptoKeyId. The given key contains the key elements for the password, salt.
*                  The derived key is stored in the key element with the id 1 of the key identified by u32TargetCryptoKeyId. The number of iterations is given in the key element CRYPTO_KE_KEYDERIVATION_ITERATIONS.
*
* @param[in]       u32CryptoKeyId            -   Holds the identifier of the key which is used for key derivation.
* @param[in]       u32TargetCryptoKeyId      -   Holds the identifier of the key which is used to store the derived key.
* @param[inout]    None
* @param[out]      None
* @returns         E_OK: E_OK: Request successful
*                  E_NOT_OK: Request Failed
*                  E_BUSY: Request Failed, Crypto Driver Object is Busy
*
* @api
*
* @pre
*
* @implements     Crypto_KeyDerive_Activity
*
*/
/**
* @violates @ref Crypto_KeyManagement_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Std_ReturnType Crypto_KeyDerive(uint32 u32CryptoKeyId, uint32 u32TargetCryptoKeyId)
{
    Std_ReturnType eOutResponse = (Std_ReturnType)E_NOT_OK;
#if (CRYPTO_KEYS_EXIST == 1U && CRYPTO_KEY_DERIVE_EXIST == 1U)
    Crypto_VerifyKeyType sVerifyKey;
    Crypto_VerifyKeyType sVerifyTargetKey;
    uint32 u32Counter = 0U;
    boolean eFound = (boolean)FALSE;

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /* If the module is not yet initialized and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyDerive shall report CRYPTO_E_UNINIT to the DET and return E_NOT_OK. */
    if ( CRYPTO_UNINIT == Crypto_eDriverStatus )
    {
        /* Crypto driver has been already initialized */
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYDERIVE_ID, (uint8)CRYPTO_E_UNINIT );
    }
    else
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
    {
        /* If the parameter u32CryptoKeyId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyDerive shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
        /* If the parameter u32TargetCryptoKeyId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyDerive shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK.*/
        sVerifyKey = Crypto_Hsm_VerifyKeyId ( u32CryptoKeyId );
        if ( (Std_ReturnType)E_OK == sVerifyKey.eFound )
        {
            sVerifyTargetKey = Crypto_Hsm_VerifyKeyId ( u32TargetCryptoKeyId );
            if ((Std_ReturnType)E_OK == sVerifyTargetKey.eFound)
            {
                for ( u32Counter = 0U; ( u32Counter < CRYPTO_NUMBER_OF_KEY_DERIVE_ELEMENTS ); u32Counter++ )
                {
                    if (u32TargetCryptoKeyId == Crypto_aKeyDeriveList[u32Counter]->pCryptoKeyList->u32CryptoKeyId)
                    {
                        eFound = (boolean)TRUE;
                        break;
                    }
                }
                if ((boolean)TRUE == eFound)
                {
                    eOutResponse = Crypto_Hsm_DeriveKey(sVerifyKey.u32Counter, Crypto_aKeyDeriveList[u32Counter]);
                }
                else
                {
                    eOutResponse = (Std_ReturnType)E_NOT_OK;
                }
            }
            else
            {
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYDERIVE_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
            }
        }
        else
        {
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYDERIVE_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
        }
    }
#else
    (void) u32CryptoKeyId;
    (void) u32TargetCryptoKeyId;
#endif /* CRYPTO_KEYS_EXIST == 1U && CRYPTO_KEY_DERIVE_EXIST == 1U */

    return eOutResponse;
}

/**
* @violates @ref Crypto_KeyManagement_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Std_ReturnType Crypto_RtkKeyDerive(uint32 u32TargetCryptoKeyId)
{
    Std_ReturnType eOutResponse = (Std_ReturnType)E_NOT_OK;
#if (CRYPTO_KEYS_EXIST == 1U && CRYPTO_KEY_DERIVE_EXIST == 1U)
    Crypto_VerifyKeyType sVerifyTargetKey;
    uint32 u32Counter = 0U;
    boolean eFound = (boolean)FALSE;

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /* If the module is not yet initialized and if development error detection for the Crypto Driver is enabled, the function Crypto_KeyDerive shall report CRYPTO_E_UNINIT to the DET and return E_NOT_OK. */
    if ( CRYPTO_UNINIT == Crypto_eDriverStatus )
    {
        /* Crypto driver has been already initialized */
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYDERIVE_ID, (uint8)CRYPTO_E_UNINIT );
    }
    else
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
    {
        sVerifyTargetKey = Crypto_Hsm_VerifyKeyId ( u32TargetCryptoKeyId );
        if ((Std_ReturnType)E_OK == sVerifyTargetKey.eFound)
        {
            for ( u32Counter = 0U; ( u32Counter < CRYPTO_NUMBER_OF_KEY_DERIVE_ELEMENTS ); u32Counter++ )
            {
                if (u32TargetCryptoKeyId == Crypto_aKeyDeriveList[u32Counter]->pCryptoKeyList->u32CryptoKeyId)
                {
                    eFound = (boolean)TRUE;
                    break;
                }
            }
            if ((boolean)TRUE == eFound)
            {
                eOutResponse = Crypto_Hsm_RtkDeriveKey(Crypto_aKeyDeriveList[u32Counter]);
            }
            else
            {
                eOutResponse = (Std_ReturnType)E_NOT_OK;
            }
        }
        else
        {
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYDERIVE_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
        }
    }
#else
    (void) u32CryptoKeyId;
    (void) u32TargetCryptoKeyId;
#endif /* CRYPTO_KEYS_EXIST == 1U && CRYPTO_KEY_DERIVE_EXIST == 1U */

    return eOutResponse;
}
/**
* @brief           Calculates the public value for the key exchange and stores the public key in the memory location pointed by the public value pointer.
* @details         Calculates the public value for the key exchange and stores the public key in the memory location pointed by the public value pointer.
*
* @param[in]       u32CryptoKeyId            -   Holds the identifier of the key which shall be used for the key exchange protocol.
* @param[inout]    pPublicValueLengthPtr   -   Holds a pointer to the memory location in which the public value length information is stored.
*                                             On calling this function, this parameter shall contain the size of the buffer provided by pPublicValuePtr.
*                                             When the request has finished, the actual length of the returned value shall be stored.
* @param[out]      pPublicValuePtr         -   Contains the pointer to the data where the public value shall be stored.
* @returns         E_OK: E_OK: Request successful
*                  E_NOT_OK: Request Failed
*                  E_BUSY: Request Failed, Crypto Driver Object is Busy
*                  CRYPTO_E_SMALL_BUFFER: The provided buffer is too small to store the result
*
* @api
*
* @pre
*
* @implements     Crypto_KeyExchangeCalcPubVal_Activity
*
*/
/**
* @violates @ref Crypto_KeyManagement_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Std_ReturnType Crypto_KeyExchangeCalcPubVal(uint32 u32CryptoKeyId, uint8* pPublicValuePtr, uint32* pPublicValueLengthPtr)
{
    return (Std_ReturnType)E_NOT_OK;
}

/**
* @brief           Calculates the public value for the key exchange and stores the public key in the memory location pointed by the public value pointer.
* @details         Calculates the public value for the key exchange and stores the public key in the memory location pointed by the public value pointer.
*
* @param[in]       u32CryptoKeyId                -   Holds the identifier of the key which shall be used for the key exchange protocol.
* @param[in]       pPartnerPublicValuePtr      -   Holds the pointer to the memory location which contains the partner's public value.
* @param[in]       pPartnerPublicValueLength   -   Contains the length of the partner's public value in bytes.
*                                                 On calling this function, this parameter shall contain the size of the buffer provided by pPublicValuePtr.
*                                                 When the request has finished, the actual length of the returned value shall be stored.
* @param[inout]    None
* @param[out]      None
* @returns         E_OK: E_OK: Request successful
*                  E_NOT_OK: Request Failed
*                  E_BUSY: Request Failed, Crypto Driver Object is Busy
*                  CRYPTO_E_SMALL_BUFFER: The provided buffer is too small to store the result
*
* @api
*
* @pre
*
* @implements     Crypto_KeyExchangeCalcSecret_Activity
*
*/
/**
* @violates @ref Crypto_KeyManagement_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Std_ReturnType Crypto_KeyExchangeCalcSecret(uint32 u32CryptoKeyId, const uint8* pPartnerPublicValuePtr, uint32 u32PartnerPublicValueLength)
{
    return (Std_ReturnType)E_NOT_OK;
}

/**
* @brief           Parses the certificate data stored in the key element CRYPTO_KE_CERT_DATA and fills the key elements CRYPTO_KE_CERT_SIGNEDDATA, CRYPTO_KE_CERT_PARSEDPUBLICKEY and CRYPTO_KE_CERT_SIGNATURE.
* @details         Parses the certificate data stored in the key element CRYPTO_KE_CERT_DATA and fills the key elements CRYPTO_KE_CERT_SIGNEDDATA, CRYPTO_KE_CERT_PARSEDPUBLICKEY and CRYPTO_KE_CERT_SIGNATURE.
*
* @param[in]       u32CryptoKeyId  -   Holds the identifier of the key which shall be parsed.
* @param[inout]    None
* @param[out]      None
* @returns         E_OK: E_OK: Request successful
*                  E_NOT_OK: Request Failed
*                  E_BUSY: Request Failed, Crypto Driver Object is Busy
*
* @api
*
* @pre
*
* @implements  Crypto_CertificateParse_Activity
*
*/
/**
* @violates @ref Crypto_c_REF_7 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Std_ReturnType Crypto_CertificateParse (uint32 u32CryptoKeyId)
{
    Std_ReturnType eOutResponse = (Std_ReturnType)E_NOT_OK;
    uint32 u32KeyIndex = 0U;
    Crypto_VerifyKeyType sVerifyKey;

    sVerifyKey = Crypto_Hsm_VerifyKeyId(u32CryptoKeyId);
    if ((Std_ReturnType)E_OK == sVerifyKey.eFound)
    {
        u32KeyIndex = sVerifyKey.u32Counter;
    }

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /* If the module is not yet initialized and if development error detection for the Crypto Driver is enabled, the function Crypto_CertificateParse shall report CRYPTO_E_UNINIT to the DET and return E_NOT_OK. */
    if ( CRYPTO_UNINIT == Crypto_eDriverStatus )
    {
        /* Crypto driver has been already initialized */
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_CERTIFICATEPARSE_ID, (uint8)CRYPTO_E_UNINIT );
        eOutResponse = (Std_ReturnType)E_NOT_OK;
    }
    /* If the parameter u32CryptoKeyId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_CertificateParse shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
    else if ( (Std_ReturnType)E_NOT_OK == sVerifyKey.eFound )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_CERTIFICATEPARSE_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
        eOutResponse = (Std_ReturnType)E_NOT_OK;
    }
    else
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
    {
        (void)u32CryptoKeyId;
        (void)u32KeyIndex;
    }

    return eOutResponse;
}


/**
* @brief           Verifies the certificate stored in the key referenced by cryptoValidateKeyId with the certificate stored in the key referenced by u32CryptoKeyId.
* @details         Verifies the certificate stored in the key referenced by cryptoValidateKeyId with the certificate stored in the key referenced by u32CryptoKeyId.
*
* @param[in]       u32CryptoKeyId            -   Holds the identifier of the key which shall be used to validate the certificate.
* @param[in]       verifyCryptoKeyId      -   Holds the identifier of the key contain.
* @param[inout]    None
* @param[out]      pVerifyPtr              -   Holds a pointer to the memory location which will contain the result of the certificate verification.
* @returns         E_OK: E_OK: Request successful
*                  E_NOT_OK: Request Failed
*                  E_BUSY: Request Failed, Crypto Driver Object is Busy
*
* @api
*
* @pre
*
* @implements  Crypto_CertificateVerify_Activity
*
*/
/**
* @violates @ref Crypto_c_REF_7 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Std_ReturnType Crypto_CertificateVerify (uint32 u32CryptoKeyId, uint32 u32VerifyCryptoKeyId, Crypto_VerifyResultType* pVerifyPtr)
{
    Std_ReturnType eOutResponse = (Std_ReturnType)E_NOT_OK;
    Crypto_VerifyKeyType sVerifyKey;
    Crypto_VerifyKeyType sVerifyTargetKey;

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /* If the module is not yet initialized and if development error detection for the Crypto Driver is enabled, the function Crypto_CertificateVerify shall report CRYPTO_E_UNINIT to the DET and return E_NOT_OK. */
    if ( CRYPTO_UNINIT == Crypto_eDriverStatus )
    {
        /* Crypto driver has been already initialized */
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_CERTIFICATEVERIFY_ID, (uint8)CRYPTO_E_UNINIT );
    }
    /* If the parameter pVerifyPtr is a null pointer and if development error detection for the Crypto Driver is enabled, the function Crypto_CertificateVerify shall report CRYPTO_E_PARAM_POINTER to the DET and return E_NOT_OK. */
    else if ( NULL_PTR == pVerifyPtr )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_CERTIFICATEVERIFY_ID, (uint8)CRYPTO_E_PARAM_POINTER );
    }
    else
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
    {
        /* If the parameter u32CryptoKeyId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_CertificateVerify shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK. */
        /* If the parameter u32VerifyCryptoKeyId is out of range and if development error detection for the Crypto Driver is enabled, the function Crypto_CertificateVerify shall report CRYPTO_E_PARAM_HANDLE to the DET and return E_NOT_OK.*/
        sVerifyKey = Crypto_Hsm_VerifyKeyId(u32CryptoKeyId);
        if ( (Std_ReturnType)E_OK == sVerifyKey.eFound )
        {
            /* Check if the key is valid */
            sVerifyTargetKey = Crypto_Hsm_VerifyKeyId(u32VerifyCryptoKeyId);
            if ( (Std_ReturnType)E_OK == sVerifyTargetKey.eFound )
            {
                eOutResponse = (Std_ReturnType)E_OK;
                /* This function is not supported for this release due to missing support inside HSM core */
            }
            else
            {
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_CERTIFICATEVERIFY_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
            }
        }
        else
        {
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_CERTIFICATEVERIFY_ID, (uint8)CRYPTO_E_PARAM_HANDLE );
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
            (void)u32CryptoKeyId;
            (void)u32VerifyCryptoKeyId;
            (void)pVerifyPtr;
        }
    }

    return eOutResponse;
}

/**
* @brief           Gets the key buffer data.
* @details         This function retrieves the key buffer data and its size.
*
* @param[in]       pBufferPtr      - Pointer to the buffer to store the key data.
* @param[inout]    pBufferSizePtr  - Pointer to the size of the buffer. On input, contains the size of the buffer provided by pBufferPtr. On output, contains the actual size of the data stored.
* @param[out]      None
* @returns         E_OK: Request successful
*                  E_NOT_OK: Request failed
* @api
*
* @pre
*
* @implements     Crypto_PersistedKeyBufferGet_Activity
*/
Std_ReturnType Crypto_PersistedKeyBufferGet(uint8* pBufferPtr, uint32* pBufferSizePtr)
{
    Std_ReturnType eOutResponse = (Std_ReturnType)E_NOT_OK;

#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /* If parameter pBufferSizePtr is NULL and development error detection is enabled, report CRYPTO_E_PARAM_POINTER and return E_NOT_OK. */
    if ( NULL_PTR == pBufferSizePtr )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYBUFFER_ID, (uint8)CRYPTO_E_PARAM_POINTER );
    }
    else
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
    {
        eOutResponse = Crypto_Hsm_PersistedKeyBufferGet(pBufferPtr, pBufferSizePtr);
    }
    return eOutResponse;
}

/**
* @brief           Sets the key buffer data.
* @details         This function sets the key buffer data and its size.
*
* @param[in]       pBufferPtr      - Pointer to the buffer containing the key data to set.
* @param[in]       bufferSize      - Size of the buffer to set.
* @param[out]      None
* @returns         E_OK: Request successful
*                  E_NOT_OK: Request failed
* @api
*
* @pre
*
* @implements     Crypto_PersistedKeyRestore_Activity
*/
Std_ReturnType Crypto_PersistedKeyRestore(const uint8* pBufferPtr, uint32 bufferSize)
{
    Std_ReturnType eOutResponse = (Std_ReturnType)E_NOT_OK;
#if (CRYPTO_DEV_ERROR_DETECT == STD_ON)
    /* If parameter pBufferPtr is NULL and development error detection is enabled, report CRYPTO_E_PARAM_POINTER and return E_NOT_OK. */
    if ( NULL_PTR == pBufferPtr )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYBUFFER_ID, (uint8)CRYPTO_E_PARAM_POINTER );
    }
    /* If bufferSize is zero and development error detection is enabled, report CRYPTO_E_PARAM_VALUE and return E_NOT_OK. */
    else if ( 0U == bufferSize )
    {
        (void) Det_ReportError( (uint16)CRYPTO_MODULE_ID, (uint8)CRYPTO_INSTANCE_ID, (uint8)CRYPTO_KEYBUFFER_ID, (uint8)CRYPTO_E_PARAM_VALUE );
    }
    else
#endif /* (CRYPTO_DEV_ERROR_DETECT == STD_ON) */
    {
        eOutResponse = Crypto_Hsm_PersistedKeyBufferSet(pBufferPtr, bufferSize);
    }
    return eOutResponse;
}
#define CRYPTO_STOP_SEC_CODE
/**
* @violates @ref Crypto_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* @violates @ref Crypto_c_REF_2 , Repeated include file MemMap.h
*/
#include "Crypto_MemMap.h"

#ifdef __cplusplus
}
#endif

/** @} */
