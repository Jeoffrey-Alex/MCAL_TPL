/**
*   @file Gic_stl.h
*   @version 1.0.0
*
*   @brief    This file contains CpuExtend CDD driver CPU GIC STL functions
*   @details  Contains the CPU GIC STL function
*
*   @addtogroup Gic_stl
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Gic_stl
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifndef CIC_STL_H_
#define CIC_STL_H_

#ifdef __cplusplus
extern "C"
{
#endif

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */
#include "Std_Types.h"

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                      FUNCTION PROTOTYPES
==================================================================================================*/
Std_ReturnType Gic_Stl_Int_Func_Check(void);
void Gic_Stl_CheckProcess(void);
Std_ReturnType Gic_Stl_Reg_Rback_Test(void);

#ifdef __cplusplus
}
#endif
#endif  /* CIC_STL_H_ */
