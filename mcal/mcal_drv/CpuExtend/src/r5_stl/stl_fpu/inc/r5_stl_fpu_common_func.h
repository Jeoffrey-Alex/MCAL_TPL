
//------------------------------------------------------------------------------
//  The confidential and proprietary information contained in this file may
//  only be used by a person authorised under and to the extent permitted
//  by a subsisting licensing agreement from ARM Limited or its affiliates.
//
//         (C) COPYRIGHT 2018-2022 ARM Limited or its affiliates.
//             ALL RIGHTS RESERVED
//
//  This entire notice must be reproduced on all copies of this file
//  and copies of this file may only be made by a person if such person is
//  permitted to do so under the terms of a subsisting license agreement
//  from ARM Limited or its affiliates.
//
//  Release Information : Cortex-R5 STL-r0p0-00rel0
//
//------------------------------------------------------------------------------


#ifndef STL_FPU_COMMON_FUNC_H
#define STL_FPU_COMMON_FUNC_H

#define SET_CPACR       0x00500000u
#define SET_FPEXC       0x40000000u

#include "r5_stl_arch_regs.h"

extern stl_cpacr_t r5_stl_fpu_read_cpacr(void);
extern void r5_stl_fpu_write_cpacr(stl_cpacr_t reg);

extern stl_fpscr_t r5_stl_fpu_read_fpscr(void);
extern stl_fpexc_t r5_stl_fpu_read_fpexc(void);
extern stl_mvfr0_t r5_stl_fpu_read_mvfr0(void);

extern void r5_stl_fpu_write_fpscr(stl_fpscr_t reg);
extern void r5_stl_fpu_write_fpexc(stl_fpexc_t reg);

extern void r5_stl_fpu_write_actlr(stl_actlr_t reg);
extern stl_actlr_t r5_stl_fpu_read_actlr(void);
extern void r5_stl_fpu_write_actlr2(stl_actlr2_t reg);
extern stl_actlr2_t r5_stl_fpu_read_actlr2(void);

extern stl_fpu_gpr_t r5_stl_fpu_read_s0(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s1(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s2(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s3(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s4(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s5(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s6(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s7(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s8(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s9(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s10(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s11(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s12(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s13(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s14(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s15(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s16(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s17(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s18(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s19(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s20(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s21(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s22(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s23(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s24(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s25(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s26(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s27(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s28(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s29(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s30(void);
extern stl_fpu_gpr_t r5_stl_fpu_read_s31(void);

extern void r5_stl_fpu_write_s0(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s1(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s2(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s3(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s4(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s5(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s6(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s7(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s8(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s9(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s10(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s11(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s12(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s13(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s14(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s15(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s16(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s17(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s18(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s19(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s20(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s21(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s22(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s23(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s24(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s25(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s26(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s27(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s28(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s29(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s30(stl_fpu_gpr_t reg);
extern void r5_stl_fpu_write_s31(stl_fpu_gpr_t reg);

extern void r5_stl_fpu_optimize_actlr(void);
extern void r5_stl_fpu_optimize_actlr2(void);
#endif
