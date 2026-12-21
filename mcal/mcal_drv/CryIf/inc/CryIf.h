/**
*   @file    CryIf.c
*
*   @version 1.0.1
*   @brief   AUTOSAR CryIf - Crypto Interface (CRYIF) functions
*   @details Contains functions for accessing CRYIF from the C driver perspective
*
*   @addtogroup  CryIf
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

#ifndef CRYIF_H
#define CRYIF_H


#ifdef __cplusplus
extern "C"{
#endif

/**
* @brief   The service request failed because the service is still busy.
*
* */
#define CRYPTO_E_BUSY                       ((uint8)0x02U)

/**
* @brief   The service request failed because the provided buffer is too small to store the result.
*
* */
#define CRYPTO_E_SMALL_BUFFER               ((uint8)0x03U)

/**
* @brief   The service request failed because the entropy of the random number generator is exhausted.
*
* */
/**
* @violates @ref Crypto_c_REF_3 A project should not contain unused macro declarations.
*/
#define CRYPTO_E_ENTROPY_EXHAUSTION         ((uint8)0x04U)

/**
* @brief   The service request failed because the queue is full.
*
* */
#define CRYPTO_E_QUEUE_FULL                 ((uint8)0x05U)

/**
* @brief   The service request failed because read access failed.
*
* */
#define CRYPTO_E_KEY_READ_FAIL              ((uint8)0x06U)

/**
* @brief   The service request failed because write access failed.
*
* */
#define CRYPTO_E_KEY_WRITE_FAIL             ((uint8)0x07U)

/**
* @brief   The service request failed because the key is not available.
*
* */
#define CRYPTO_E_KEY_NOT_AVAILABLE          ((uint8)0x08U)

/**
* @brief   The service request failed because at least one needed key element is invalid.
*
* */
#define CRYPTO_E_KEY_NOT_VALID              ((uint8)0x09U)

/**
* @brief   The service request failed because the key element is not partially accessible and the provided key element length is too short or too long for that key element.
*
* */
#define CRYPTO_E_KEY_SIZE_MISMATCH          ((uint8)0x0AU)

/**
* @brief   The service request failed because the counter overflowed.
*
* */
/**
* @violates @ref Crypto_c_REF_3 A project should not contain unused macro declarations.
*/
#define CRYPTO_E_COUNTER_OVERFLOW           ((uint8)0x0BU)


/**
* @brief   The service request failed because the Job has been canceled.
*
* */
/**
* @violates @ref Crypto_c_REF_3 A project should not contain unused macro declarations.
*/
#define CRYPTO_E_JOB_CANCELED               ((uint8)0x0CU)

/**
* @brief   The service request failed because of uninitialized source key element.
*
* */
#define CRYPTO_E_KEY_EMPTY                  ((uint8)0x0DU)

#ifdef __cplusplus
}
#endif

#endif
