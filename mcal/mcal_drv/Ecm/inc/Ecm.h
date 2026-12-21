/**
*   @file   Ecm.h
*   @implements Ecm.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Ecm - contains the data exported by the watchodg module
*   @details Contains the information that will be exported by the module, as requested by Autosar.
*
*   @addtogroup  Ecm
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Ecm
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef ECM_H
#define ECM_H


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
* @file           Ecm.h
*/
#include "Mcal.h"
#include "Diag.h"
#include "Diag_Cfg.h"
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
typedef sint32 (*Ecm_HandlerPtrType) (uint32 HwCode, void *Data);

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/* Allocate defined section for Ecm code */
#define ECM_START_SEC_CODE
/**
* @violates @ref Ecm_H_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
* MemMap.h
*/
#include "Ecm_MemMap.h"
#ifdef SUPPORT_AX_DIAG

/**
* @brief   This function initializes the ECM.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*/
uint32 Ecm_Init(void);

/**
* @brief   This function registers the ECM error handling function.
*
* @param[in] HwCode Number of ECM channel.
* @param[in] Uncorrectable Number of ECM is Uncorrectable.
* @param[in] Handler of callback.
* @param[in] data of error private data, passed in when calling callback.
*
* @return   void
*
*/
void Ecm_RequestChannel(uint32 HwCode, uint32 Uncorrectable, Ecm_HandlerPtrType Handler, void *Data);

/**
* @brief   This function Inject hardware errors
*
* @param[in] HwCode Number of ECM channel.
*
* @return   void
*
*/
void Ecm_FaultInject(uint32 HwCode);

#if (CDD_ECM_STL == STD_ON)
void Ecm_Stl_Wrback_Check(uint32 Set_Addr, uint32 Set_Val);
Std_ReturnType Ecm_StlInit(uint32 Base_Addr);
#endif

#else
static inline uint32 Ecm_Init(void) { return 0; };
static inline void Ecm_RequestChannel(uint32 HwCode, uint32 Uncorrectable, Ecm_HandlerPtrType Handler, void *Data) {};
static inline void Ecm_FaultInject(uint32 HwCode) {};
static inline void Ecm_Stl_Wrback_Check(uint32 Set_Addr, uint32 Set_Val) {};
static inline Std_ReturnType Ecm_StlInit(uint32 Base_Addr) { return 0; };
#endif
#define ECM_STOP_SEC_CODE
/**
* @violates @ref Ecm_H_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
* MemMap.h
*/
#include "Ecm_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* ECM_H*/
