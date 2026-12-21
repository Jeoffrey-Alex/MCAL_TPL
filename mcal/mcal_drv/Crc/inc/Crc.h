/**
*   @file   Crc.h
*   @implements Crc.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Crc - contains the data exported by the watchodg module
*   @details Contains the information that will be exported by the module, as requested by Autosar.
*
*   @addtogroup  Crc
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Crc
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef CRC_H
#define CRC_H


#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Crc.h
*/
#include "Mcal.h"
#include "Crc_Cfg.h"
#include "Diag_Cfg.h"
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define CRC_E_TIMEOUT  -1
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

#if (CRC_ASYNC_API == STD_ON)
typedef Std_ReturnType (*Crc_Crc8PtrType)(uint8 data);
typedef Std_ReturnType (*Crc_Crc16PtrType)(uint16 data);
typedef Std_ReturnType (*Crc_Crc32PtrType)(uint32 data);
typedef Std_ReturnType (*Crc_Crc64PtrType)(uint64 data);
#endif

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/* Allocate defined section for Crc code */
#define CRC_START_SEC_CODE
/**
* @violates @ref Crc_H_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
* MemMap.h
*/
#include "Crc_MemMap.h"

/*******************************************************************************
** Traceability   :                                                           **
** Syntax     : void Crc_Init(void)                                           **
**                                                                            **
** Sync/Async     : Synchronous                                               **
**                                                                            **
** Reentrancy     : conditionally reentrant                                   **
**                                                                            **
** Parameters(in)   :  none                                                   **
**                                                                            **
** Parameters (out) : none                                                    **
**                                                                            **
** Return value   : none                                                      **
**                                                                            **
** Description    : This function:                                            **
** - This function initializes the hardware CRC                               **
*******************************************************************************/

void Crc_Init(void);

#if (CRC_SYNC_API == STD_ON)
/*******************************************************************************
** Traceability   :                                                           **
** Syntax     : uint8 Crc_CalculateCRC8                                **
**      (                                                                     **
**       const uint8* const Crc_DataPtr,                                      **
**         const uint32 Crc_Length,                                           **
**       const uint8 Crc_StartValue8,                                         **
**       const boolean Crc_IsFirstCall                                        **
**      )                                                                     **
**                                                                            **
** Sync/Async     : Synchronous                                               **
**                                                                            **
** Reentrancy     : conditionally reentrant                                   **
**                                                                            **
** Parameters(in)   :  Crc_DataPtr  - Pointer to the start of the datablock   **
**        Crc_Length - Length of the input data to be fetched                 **
**        Crc_StartValue8 -Start value for CRC Calculation                    **
**        Crc_IsFirstCall -Boolean to decIDe the start value                  **
**                                                                            **
** Parameters (out) : none                                                    **
**                                                                            **
** Return value   : uint8                                                     **
**                                                                            **
** Description    : This function:                                            **
** - This function takes the value of input data pointer, start value and     **
**   polynomial, calculates the crc taking the precomputed                    **
**    and reversed xor value  and returns the CRC xored with XOR value        **
*******************************************************************************/

#ifdef CRC_8_MODE
uint8 Crc_CalculateCRC8
(
  const uint8* const Crc_DataPtr,
  const uint32 Crc_Length,
  const uint8 Crc_StartValue8,
  const boolean Crc_IsFirstCall
);
#endif

/*******************************************************************************
** Traceability   :                                                           **
** Syntax     : uint8 Crc_CalculateCRC8H2F                             **
**      (                                                                     **
**       const uint8* const Crc_DataPtr,                                      **
**       const uint32 Crc_Length,                                             **
**       const uint8 Crc_StartValue8H2F,                                      **
**       const boolean Crc_IsFirstCall                                        **
**      )                                                                     **
**                                                                            **
** Sync/Async     : Synchronous                                               **
**                                                                            **
** Reentrancy     : reentrant                                                 **
**                                                                            **
** Parameters(in)   :  Crc_DataPtr  - Pointer to the start of the datablock   **
**        Crc_Length - Length of the input data to be fetched                 **
**        Crc_StartValue8H2F -Start value for CRC Calculation                 **
**        Crc_IsFirstCall -Boolean to decIDe the start value                  **
**                                                                            **
** Parameters (out) : none                                                    **
**                                                                            **
** Return value   : uint8                                                     **
**                                                                            **
** Description    : This function:                                            **
** - This function takes the value of input data pointer, start value and     **
**   polynomial, calculates the crc taking the precomputed                    **
**    and reversed xor value  and returns the CRC xored with XOR value        **
*******************************************************************************/

#ifdef CRC_8H2F_MODE
uint8 Crc_CalculateCRC8H2F
(
  const uint8* const Crc_DataPtr,
  const uint32 Crc_Length,
  const uint8 Crc_StartValue8H2F,
  const boolean Crc_IsFirstCall
);
#endif

/*******************************************************************************
** Traceability                                                               **
** Syntax     : uint16 Crc_CalculateCRC16                              **
**      (                                                                     **
**       const uint8* const Crc_DataPtr,                                      **
**       const uint32 Crc_Length,                                             **
**       const uint16 Crc_StartValue16,                                       **
**       const boolean Crc_IsFirstCall                                        **
**      )                                                                     **
**                                                                            **
** Sync/Async     : Synchronous                                               **
**                                                                            **
** Reentrancy     : conditionally reentrant                                   **
**                                                                            **
** Parameters(in)   :  Crc_DataPtr  - Pointer to the start of the datablock   **
**        Crc_Length - Length of the input data to be fetched                 **
**        Crc_StartValue16 -Start value for CRC Calculation                   **
**        Crc_IsFirstCall -Boolean to decIDe the start value                  **
**                                                                            **
** Parameters (out) : none                                                    **
**                                                                            **
** Return value   : uint16                                                    **
**                                                                            **
** Description    : This function:                                            **
** - This function takes the value of input data pointer, start value and     **
**   polynomial, calculates the crc taking the precomputed                    **
**    and reversed xor value  and returns the CRC xored with XOR value        **
*******************************************************************************/

#ifdef CRC_16_MODE
uint16 Crc_CalculateCRC16
(
  const uint8* const Crc_DataPtr,
  const uint32 Crc_Length,
  const uint16 Crc_StartValue16,
  const boolean Crc_IsFirstCall
);
#endif

/*******************************************************************************
** Traceability                                                               **
** Syntax     : uint16 Crc_CalculateCRC16ARC                           **
**      (                                                                     **
**       const uint8* const Crc_DataPtr,                                      **
**       const uint32 Crc_Length,                                             **
**       const uint16 Crc_StartValue16,                                       **
**       const boolean Crc_IsFirstCall                                        **
**      )                                                                     **
**                                                                            **
** Sync/Async     : Synchronous                                               **
**                                                                            **
** Reentrancy     : conditionally reentrant                                   **
**                                                                            **
** Parameters(in)   :  Crc_DataPtr  - Pointer to the start of the datablock   **
**        Crc_Length - Length of the input data to be fetched                 **
**        Crc_StartValue16 -Start value for CRC Calculation                   **
**        Crc_IsFirstCall -Boolean to decIDe the start value                  **
**                                                                            **
** Parameters (out) : none                                                    **
**                                                                            **
** Return value   : uint16                                                    **
**                                                                            **
** Description    : This function:                                            **
** - This function takes the value of input data pointer, start value and     **
**   polynomial, calculates the crc taking the precomputed                    **
**    and reversed xor value  and returns the CRC xored with XOR value        **
*******************************************************************************/

#ifdef CRC_16ARC_MODE
uint16 Crc_CalculateCRC16ARC
(
  const uint8* const Crc_DataPtr,
  const uint32 Crc_Length,
  const uint16 Crc_StartValue16,
  const boolean Crc_IsFirstCall
);
#endif

/*******************************************************************************
** Traceability   :                                                           **
** Syntax     : uint32 Crc_CalculateCRC32                              **
**      (                                                                     **
**       const uint8* Crc_DataPtr,                                            **
**       const uint32 Crc_Length,                                             **
**       const uint32 Crc_StartValue32,                                       **
**       const boolean Crc_IsFirstCall                                        **
**      )                                                                     **
**                                                                            **
** Sync/Async     : Synchronous                                               **
**                                                                            **
** Reentrancy     : conditionally reentrant                                   **
**                                                                            **
** Parameters(in)   :  Crc_DataPtr  - Pointer to the start of the datablock   **
**        Crc_Length - Length of the input data to be fetched                 **
**        Crc_StartValue32 -Start value for CRC Calculation                   **
**        Crc_IsFirstCall -Boolean to decIDe the start value                  **
**                                                                            **
** Parameters (out) : none                                                    **
**                                                                            **
** Return value   : uint32                                                    **
**                                                                            **
** Description    : This function:                                            **
** - This function takes the value of input data pointer, start value and     **
**   polynomial, calculates the crc taking the precomputed                    **
**    and reversed xor value  and returns the CRC xored with XOR value        **
*******************************************************************************/

#ifdef CRC_32_MODE
uint32 Crc_CalculateCRC32
(
  const uint8* const Crc_DataPtr,
  const uint32 Crc_Length,
  const uint32 Crc_StartValue32,
  const boolean Crc_IsFirstCall
);
#endif


/*******************************************************************************
** Traceability   :                                                           **
** Syntax     : uint32 Crc_CalculateCRC32P4                                   **
**      (                                                                     **
**       const uint8* const Crc_DataPtr,                                      **
**       const uint32 Crc_Length,                                             **
**       const uint32 Crc_StartValue32,                                       **
**       const boolean Crc_IsFirstCall                                        **
**      )                                                                     **
**                                                                            **
** Sync/Async     : Synchronous                                               **
**                                                                            **
** Reentrancy     : reentrant                                                 **
**                                                                            **
** Parameters(in)   :  Crc_DataPtr  - Pointer to the start of the datablock   **
**        Crc_Length - Length of the input data to be fetched                 **
**        Crc_StartValue32 -Start value for CRC Calculation                   **
**        Crc_IsFirstCall -Boolean to decIDe the start value                  **
**                                                                            **
** Parameters (out) : none                                                    **
**                                                                            **
** Return value   : uint32                                                    **
**                                                                            **
** Description    : This function:                                            **
** - This function takes the value of input data pointer, start value and     **
**   polynomial, calculates the crc taking the precomputed                    **
**    and reversed xor value  and returns the CRC xored with XOR value        **
*******************************************************************************/

#ifdef CRC_32P4_MODE
uint32 Crc_CalculateCRC32P4
(
  const uint8* const Crc_DataPtr,
  const uint32 Crc_Length,
  const uint32 Crc_StartValue32,
  const boolean Crc_IsFirstCall
);
#endif

/*******************************************************************************
** Traceability   :                                                           **
** Syntax     : uint64 Crc_CalculateCRC64                                     **
**      (                                                                     **
**       const uint8* const Crc_DataPtr,                                      **
**       const uint32 Crc_Length,                                             **
**       const uint64 Crc_StartValue64,                                       **
**       const boolean Crc_IsFirstCall                                        **
**      )                                                                     **
**                                                                            **
** Sync/Async     : Synchronous                                               **
**                                                                            **
** Reentrancy     : reentrant                                                 **
**                                                                            **
** Parameters(in)   :  Crc_DataPtr  - Pointer to the start of the datablock   **
**        Crc_Length - Length of the input data to be fetched                 **
**        Crc_StartValue32 -Start value for CRC Calculation                   **
**        Crc_IsFirstCall -Boolean to decIDe the start value                  **
**                                                                            **
** Parameters (out) : none                                                    **
**                                                                            **
** Return value   : uint64                                                    **
**                                                                            **
** Description    : This function:                                            **
** - This function takes the value of input data pointer, start value and     **
**   polynomial, calculates the crc taking the precomputed                    **
**    and reversed xor value  and returns the CRC xored with XOR value        **
*******************************************************************************/

#ifdef CRC_64_MODE
uint64 Crc_CalculateCRC64
(
  const uint8* const Crc_DataPtr,
  const uint32 Crc_Length,
  const uint64 Crc_StartValue64,
  const boolean Crc_IsFirstCall
);
#endif
#endif

#if (CRC_ASYNC_API == STD_ON)
/*******************************************************************************
** Traceability   :                                                           **
** Syntax     : Std_ReturnType Crc_AsyncCalculateCRC8                         **
**      (                                                                     **
**       const uint8* const Crc_DataPtr,                                      **
**       const uint32 Crc_Length,                                             **
**       const uint8 Crc_StartValue8,                                         **
**       const boolean Crc_IsFirstCall,                                       **
**       const Crc_Crc8PtrType Crc_AsyncCallbcak                              **
**      )                                                                     **
**                                                                            **
** Sync/Async     : Asynchronous                                              **
**                                                                            **
** Reentrancy     : reentrant                                                 **
**                                                                            **
** Parameters(in)   :  Crc_DataPtr  - Pointer to the start of the datablock   **
**        Crc_Length - Length of the input data to be fetched                 **
**        Crc_StartValue8 -Start value for CRC Calculation                    **
**        Crc_IsFirstCall -Boolean to decIDe the start value                  **
**        Crc_AsyncCallbcak -Asynchronous calculation result return callback  **
**                                                                            **
** Parameters (out) : none                                                    **
**                                                                            **
** Return value   : Std_ReturnType                                            **
**                                                                            **
** Description    : This function:                                            **
** - This function takes the value of input data pointer, start value and     **
**   polynomial, calculates the crc taking the precomputed                    **
**    and reversed xor value  and returns the CRC xored with XOR value        **
*******************************************************************************/

#ifdef CRC_8_MODE
Std_ReturnType Crc_AsyncCalculateCRC8
(
  const uint8* const Crc_DataPtr,
  const uint32 Crc_Length,
  const uint8 Crc_StartValue8,
  const boolean Crc_IsFirstCall,
  const Crc_Crc8PtrType Crc_AsyncCallbcak
);
#endif

/*******************************************************************************
** Traceability   :                                                           **
** Syntax     : Std_ReturnType Crc_AsyncCalculateCRC8H2F                      **
**      (                                                                     **
**       const uint8* const Crc_DataPtr,                                      **
**       const uint32 Crc_Length,                                             **
**       const uint8 Crc_StartValue8H2F,                                      **
**       const boolean Crc_IsFirstCall,                                       **
**       const Crc_Crc8PtrType Crc_AsyncCallbcak                              **
**      )                                                                     **
**                                                                            **
** Sync/Async     : Asynchronous                                              **
**                                                                            **
** Reentrancy     : reentrant                                                 **
**                                                                            **
** Parameters(in)   :  Crc_DataPtr  - Pointer to the start of the datablock   **
**        Crc_Length - Length of the input data to be fetched                 **
**        Crc_StartValue8H2F -Start value for CRC Calculation                 **
**        Crc_IsFirstCall -Boolean to decIDe the start value                  **
**        Crc_AsyncCallbcak -Asynchronous calculation result return callback  **
**                                                                            **
** Parameters (out) : none                                                    **
**                                                                            **
** Return value   : Std_ReturnType                                                     **
**                                                                            **
** Description    : This function:                                            **
** - This function takes the value of input data pointer, start value and     **
**   polynomial, calculates the crc taking the precomputed                    **
**    and reversed xor value  and returns the CRC xored with XOR value        **
*******************************************************************************/

#ifdef CRC_8H2F_MODE
Std_ReturnType Crc_AsyncCalculateCRC8H2F
(
  const uint8* const Crc_DataPtr,
  const uint32 Crc_Length,
  const uint8 Crc_StartValue8H2F,
  const boolean Crc_IsFirstCall,
  const Crc_Crc8PtrType Crc_AsyncCallbcak
);
#endif

/*******************************************************************************
** Traceability                                                               **
** Syntax     : Std_ReturnType Crc_AsyncCalculateCRC16                        **
**      (                                                                     **
**       const uint8* const Crc_DataPtr,                                      **
**       const uint32 Crc_Length,                                             **
**       const uint16 Crc_StartValue16,                                       **
**       const boolean Crc_IsFirstCall,                                       **
**       const Crc_Crc16PtrType Crc_AsyncCallbcak                             **
**      )                                                                     **
**                                                                            **
** Sync/Async     : Asynchronous                                              **
**                                                                            **
** Reentrancy     : reentrant                                                 **
**                                                                            **
** Parameters(in)   :  Crc_DataPtr  - Pointer to the start of the datablock   **
**        Crc_Length - Length of the input data to be fetched                 **
**        Crc_StartValue16 -Start value for CRC Calculation                   **
**        Crc_IsFirstCall -Boolean to decIDe the start value                  **
**        Crc_AsyncCallbcak -Asynchronous calculation result return callback  **
**                                                                            **
** Parameters (out) : none                                                    **
**                                                                            **
** Return value   : Std_ReturnType                                                    **
**                                                                            **
** Description    : This function:                                            **
** - This function takes the value of input data pointer, start value and     **
**   polynomial, calculates the crc taking the precomputed                    **
**    and reversed xor value  and returns the CRC xored with XOR value        **
*******************************************************************************/

#ifdef CRC_16_MODE
Std_ReturnType Crc_AsyncCalculateCRC16
(
  const uint8* const Crc_DataPtr,
  const uint32 Crc_Length,
  const uint16 Crc_StartValue16,
  const boolean Crc_IsFirstCall,
  const Crc_Crc16PtrType Crc_AsyncCallbcak
);
#endif

/*******************************************************************************
** Traceability                                                               **
** Syntax     : Std_ReturnType Crc_AsyncCalculateCRC16ARC                     **
**      (                                                                     **
**       const uint8* const Crc_DataPtr,                                      **
**       const uint32 Crc_Length,                                             **
**       const uint16 Crc_StartValue16,                                       **
**       const boolean Crc_IsFirstCall,                                       **
**       const Crc_Crc16PtrType Crc_AsyncCallbcak                             **
**      )                                                                     **
**                                                                            **
** Sync/Async     : Asynchronous                                              **
**                                                                            **
** Reentrancy     : reentrant                                                 **
**                                                                            **
** Parameters(in)   :  Crc_DataPtr  - Pointer to the start of the datablock   **
**        Crc_Length - Length of the input data to be fetched                 **
**        Crc_StartValue16 -Start value for CRC Calculation                   **
**        Crc_IsFirstCall -Boolean to decIDe the start value                  **
**        Crc_AsyncCallbcak -Asynchronous calculation result return callback  **
**                                                                            **
** Parameters (out) : none                                                    **
**                                                                            **
** Return value   : Std_ReturnType                                            **
**                                                                            **
** Description    : This function:                                            **
** - This function takes the value of input data pointer, start value and     **
**   polynomial, calculates the crc taking the precomputed                    **
**    and reversed xor value  and returns the CRC xored with XOR value        **
*******************************************************************************/

#ifdef CRC_16ARC_MODE
Std_ReturnType Crc_AsyncCalculateCRC16ARC
(
  const uint8* const Crc_DataPtr,
  const uint32 Crc_Length,
  const uint16 Crc_StartValue16,
  const boolean Crc_IsFirstCall,
  const Crc_Crc16PtrType Crc_AsyncCallbcak
);
#endif

/*******************************************************************************
** Traceability   :                                                           **
** Syntax     : Std_ReturnType Crc_AsyncCalculateCRC32                        **
**      (                                                                     **
**       const uint8* Crc_DataPtr,                                            **
**       const uint32 Crc_Length,                                             **
**       const uint32 Crc_StartValue32,                                       **
**       const boolean Crc_IsFirstCall,                                       **
**       const Crc_Crc32PtrType Crc_AsyncCallbcak                             **
**      )                                                                     **
**                                                                            **
** Sync/Async     : Asynchronous                                              **
**                                                                            **
** Reentrancy     : reentrant                                                 **
**                                                                            **
** Parameters(in)   :  Crc_DataPtr  - Pointer to the start of the datablock   **
**        Crc_Length - Length of the input data to be fetched                 **
**        Crc_StartValue32 -Start value for CRC Calculation                   **
**        Crc_IsFirstCall -Boolean to decIDe the start value                  **
**        Crc_AsyncCallbcak -Asynchronous calculation result return callback  **
**                                                                            **
** Parameters (out) : none                                                    **
**                                                                            **
** Return value   : Std_ReturnType                                            **
**                                                                            **
** Description    : This function:                                            **
** - This function takes the value of input data pointer, start value and     **
**   polynomial, calculates the crc taking the precomputed                    **
**    and reversed xor value  and returns the CRC xored with XOR value        **
*******************************************************************************/

#ifdef CRC_32_MODE
Std_ReturnType Crc_AsyncCalculateCRC32
(
  const uint8* const Crc_DataPtr,
  const uint32 Crc_Length,
  const uint32 Crc_StartValue32,
  const boolean Crc_IsFirstCall,
  const Crc_Crc32PtrType Crc_AsyncCallbcak
);
#endif


/*******************************************************************************
** Traceability   :                                                           **
** Syntax     : Std_ReturnType Crc_AsyncCalculateCRC32P4                      **
**      (                                                                     **
**       const uint8* const Crc_DataPtr,                                      **
**       const uint32 Crc_Length,                                             **
**       const uint32 Crc_StartValue32,                                       **
**       const boolean Crc_IsFirstCall,                                       **
**       const Crc_Crc32PtrType Crc_AsyncCallbcak                             **
**      )                                                                     **
**                                                                            **
** Sync/Async     : Asynchronous                                              **
**                                                                            **
** Reentrancy     : reentrant                                                 **
**                                                                            **
** Parameters(in)   :  Crc_DataPtr  - Pointer to the start of the datablock   **
**        Crc_Length - Length of the input data to be fetched                 **
**        Crc_StartValue32 -Start value for CRC Calculation                   **
**        Crc_IsFirstCall -Boolean to decIDe the start value                  **
**        Crc_AsyncCallbcak -Asynchronous calculation result return callback  **
**                                                                            **
** Parameters (out) : none                                                    **
**                                                                            **
** Return value   : Std_ReturnType                                            **
**                                                                            **
** Description    : This function:                                            **
** - This function takes the value of input data pointer, start value and     **
**   polynomial, calculates the crc taking the precomputed                    **
**    and reversed xor value  and returns the CRC xored with XOR value        **
*******************************************************************************/

#ifdef CRC_32P4_MODE
Std_ReturnType Crc_AsyncCalculateCRC32P4
(
  const uint8* const Crc_DataPtr,
  const uint32 Crc_Length,
  const uint32 Crc_StartValue32,
  const boolean Crc_IsFirstCall,
  const Crc_Crc32PtrType Crc_AsyncCallbcak
);
#endif

/*******************************************************************************
** Traceability   :                                                           **
** Syntax     : Std_ReturnType Crc_AsyncCalculateCRC64                        **
**      (                                                                     **
**       const uint8* const Crc_DataPtr,                                      **
**       const uint32 Crc_Length,                                             **
**       const uint64 Crc_StartValue64,                                       **
**       const boolean Crc_IsFirstCall,                                       **
**       const Crc_Crc64PtrType Crc_AsyncCallbcak                             **
**      )                                                                     **
**                                                                            **
** Sync/Async     : Asynchronous                                              **
**                                                                            **
** Reentrancy     : reentrant                                                 **
**                                                                            **
** Parameters(in)   :  Crc_DataPtr  - Pointer to the start of the datablock   **
**        Crc_Length - Length of the input data to be fetched                 **
**        Crc_StartValue32 -Start value for CRC Calculation                   **
**        Crc_IsFirstCall -Boolean to decIDe the start value                  **
**        Crc_AsyncCallbcak -Asynchronous calculation result return callback  **
**                                                                            **
** Parameters (out) : none                                                    **
**                                                                            **
** Return value   : Std_ReturnType                                            **
**                                                                            **
** Description    : This function:                                            **
** - This function takes the value of input data pointer, start value and     **
**   polynomial, calculates the crc taking the precomputed                    **
**    and reversed xor value  and returns the CRC xored with XOR value        **
*******************************************************************************/

#ifdef CRC_64_MODE
Std_ReturnType Crc_AsyncCalculateCRC64
(
  const uint8* const Crc_DataPtr,
  const uint32 Crc_Length,
  const uint64 Crc_StartValue64,
  const boolean Crc_IsFirstCall,
  const Crc_Crc64PtrType Crc_AsyncCallbcak
);
#endif
#endif

/**
 * @brief Interrupt handler for CRC (Cyclic Redundancy Check) operations.
 *
 * This function handles the interrupt generated by the CRC hardware module. It reads the interrupt
 * status, processes the CRC result if the interrupt is due to a completed CRC calculation, and
 * invokes the appropriate callback function if the operation was asynchronous.
 *
 * @details The function performs the following steps:
 * 1. Reads the masked interrupt status register to determine the cause of the interrupt.
 * 2. If the interrupt is due to a completed CRC calculation (indicated by BIT(0)):
 *    - Combines the lower and upper 32-bit CRC results into a 64-bit value.
 *    - Clears the interrupt flag.
 *    - Marks the CRC operation as not busy.
 *    - If the operation was asynchronous, invokes the appropriate callback function based on the CRC algorithm.
 *
 * @note This function assumes that the CRC hardware module and its registers are properly initialized
 * and that the callback functions are set up correctly for asynchronous operations.
 *
 * @param None
 * @return None
 *
 * @see Crc_Readl, Crc_Writel, Crc_HardDesc
 */
ISR(Crc_IrqHandler);

#if (CDD_CRC_STL == STD_ON)
void Crc_Stl_Wrback_Check(uint32 Set_Addr, uint32 Set_Val);
Std_ReturnType Crc_StlInit(uint32 Base_Addr);
#endif

#define CRC_STOP_SEC_CODE
/**
* @violates @ref Crc_H_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
* MemMap.h
*/
#include "Crc_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* Crc_H*/
