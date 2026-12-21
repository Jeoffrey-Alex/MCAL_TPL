/**
*   @file Cpu_stl.h
*   @version 1.0.0
*
*   @brief    This file contains CpuExtend CDD driver CPU STL functions
*   @details  Contains the CPU STL function(CORE, GIC)
*
*   @addtogroup Cpu_stl
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Cpu_stl
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifndef CPU_STL_H_
#define CPU_STL_H_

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
#ifdef VFP_PRESENT
extern uint32 stl_system_read_fpscr(void);
extern uint32 stl_system_read_fpexc(void);
#endif
extern uint32 stl_system_read_cpacr(void);
#ifdef VFP_PRESENT
extern void stl_system_write_fpscr(uint32 val);
extern void stl_system_write_fpexc(uint32 val);
#endif
extern void stl_system_write_cpacr(uint32 val);
#ifdef VFP_PRESENT
extern void stl_system_write_fpu_s0(uint32 val);
extern void stl_system_write_fpu_s1(uint32 val);
extern void stl_system_write_fpu_s2(uint32 val);
extern void stl_system_write_fpu_s3(uint32 val);
extern void stl_system_write_fpu_s4(uint32 val);
extern void stl_system_write_fpu_s5(uint32 val);
extern void stl_system_write_fpu_s6(uint32 val);
extern void stl_system_write_fpu_s7(uint32 val);
extern void stl_system_write_fpu_s8(uint32 val);
extern void stl_system_write_fpu_s9(uint32 val);
extern void stl_system_write_fpu_s10(uint32 val);
extern void stl_system_write_fpu_s11(uint32 val);
extern void stl_system_write_fpu_s12(uint32 val);
extern void stl_system_write_fpu_s13(uint32 val);
extern void stl_system_write_fpu_s14(uint32 val);
extern void stl_system_write_fpu_s15(uint32 val);
extern void stl_system_write_fpu_s16(uint32 val);
extern void stl_system_write_fpu_s17(uint32 val);
extern void stl_system_write_fpu_s18(uint32 val);
extern void stl_system_write_fpu_s19(uint32 val);
extern void stl_system_write_fpu_s20(uint32 val);
extern void stl_system_write_fpu_s21(uint32 val);
extern void stl_system_write_fpu_s22(uint32 val);
extern void stl_system_write_fpu_s23(uint32 val);
extern void stl_system_write_fpu_s24(uint32 val);
extern void stl_system_write_fpu_s25(uint32 val);
extern void stl_system_write_fpu_s26(uint32 val);
extern void stl_system_write_fpu_s27(uint32 val);
extern void stl_system_write_fpu_s28(uint32 val);
extern void stl_system_write_fpu_s29(uint32 val);
extern void stl_system_write_fpu_s30(uint32 val);
extern void stl_system_write_fpu_s31(uint32 val);
#endif

Std_ReturnType Cpu_Stl_Init(void);
void Cpu_Stl_CheckProcess(void);

#ifdef __cplusplus
}
#endif
#endif  /* CPU_STL_H_ */
