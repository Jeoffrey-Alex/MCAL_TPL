/**
*	@file	 SchM_Tsync.h
*	@version 1.0.0
*
*	@brief	 AUTOSAR Rte - module interface
*	@details This file contains the functions prototypes and data types of the AUTOSAR Rte.
*			 This file contains sample code only. It is not part of the production code deliverables.
*
*	@addtogroup RTE_MODULE
*	@{
*/
/*==================================================================================================
*	Project				 : AUTOSAR 4.4 MCAL
*	Platform			 : M57
*	Peripheral			 : tsync
*	Dependencies		 : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*	All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef SCHM_TSYNC_H_
#define SCHM_TSYNC_H_

#ifdef __cplusplus
extern "C"
{
#endif

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */

/* ========================================================================== */
/*                          Function Declarations                             */
/* ========================================================================== */
#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"

extern void  SchM_Enter_Tsync_EXCLUSIVE_AREA_0(void);
extern void  SchM_Exit_Tsync_EXCLUSIVE_AREA_0(void);

#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* SCHM_IPC_H_ */