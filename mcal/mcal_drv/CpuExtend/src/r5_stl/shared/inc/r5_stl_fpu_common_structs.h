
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






#ifndef STL_FPU_COMMON_STRUCTS_H
#define STL_FPU_COMMON_STRUCTS_H

typedef struct {
    stl_fpu_gpr_t        reg[32];
    stl_fpu_gpr_t        fpscr;
    stl_fpu_gpr_t        fpexc;
    stl_cpacr_t          cpacr;
    stl_actlr_t          actlr;
    stl_actlr2_t          actlr2;
} stl_fpu_ctx_p00x_t;

typedef union {
    stl_fpu_ctx_p00x_t  fpu;
} stl_fpu_heap_t;

#endif
