/**
*   @file CpuExtend.h
*   @version 1.0.0
*
*   @brief    This file contains CpuExtend CDD driver
*   @details  Contains the CPU STL function(Core, GIC) and other possible extended functions of the CPU in the future
*
*   @addtogroup CpuExtend
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : CpuExtend
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifndef CPU_EXTEND_H_
#define CPU_EXTEND_H_

#ifdef __cplusplus
extern "C"
{
#endif

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */
#include "Std_Types.h"


/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */


/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */


/* ========================================================================== */
/*                          Function Declarations                             */
/* ========================================================================== */
void CpuExtend_Init(void);
void CpuExtend_Process(void);


#ifdef __cplusplus
}
#endif

#endif  /* #ifndef CPU_EXTEND_H_ */

/* @} */
