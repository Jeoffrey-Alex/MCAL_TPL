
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




#ifndef STL_DPU_FUNC_DECL_H
#define STL_DPU_FUNC_DECL_H

#include "r5_stl_common_types.h"
#include "r5_stl_defs.h"
#include "r5_stl_dpu_defs.h"
#include "r5_stl_dpu_common_func.h"
#include "r5_stl_part_defs.h"

extern stl_actlr2_t       r5_stl_dpu_read_actlr2(void);
extern stl_csselr_t       r5_stl_dpu_read_csselr(void);
extern stl_sctlr_t        r5_stl_dpu_read_sctlr(void);
extern stl_cpacr_t        r5_stl_dpu_read_cpacr(void);
extern stl_dfsr_t         r5_stl_dpu_read_dfsr(void);
extern stl_adfsr_t        r5_stl_dpu_read_adfsr(void);
extern stl_aifsr_t        r5_stl_dpu_read_aifsr(void);
extern stl_ifsr_t         r5_stl_dpu_read_ifsr(void);
extern stl_dfar_t         r5_stl_dpu_read_dfar(void);
extern stl_ifar_t         r5_stl_dpu_read_ifar(void);
extern stl_tpidrurw_t     r5_stl_dpu_read_tpidrurw(void);
extern stl_tpidruro_t     r5_stl_dpu_read_tpidruro(void);
extern stl_tpidrprw_t     r5_stl_dpu_read_tpidrprw(void);
extern stl_slavepctlr_t   r5_stl_dpu_read_slavepctlr(void);
extern stl_actlr_t        r5_stl_dpu_read_actlr(void);
extern stl_contextidr_t   r5_stl_dpu_read_contextidr(void);
extern stl_cflr_t         r5_stl_dpu_read_cflr(void);

extern void r5_stl_dpu_write_actlr2(stl_actlr2_t restore);
extern void r5_stl_dpu_write_csselr(stl_csselr_t restore);
extern void r5_stl_dpu_write_sctlr(stl_sctlr_t restore);
extern void r5_stl_dpu_write_cpacr(stl_cpacr_t restore);
extern void r5_stl_dpu_write_dfsr(stl_dfsr_t restore);
extern void r5_stl_dpu_write_adfsr(stl_adfsr_t restore);
extern void r5_stl_dpu_write_aifsr(stl_aifsr_t restore);
extern void r5_stl_dpu_write_ifsr(stl_ifsr_t restore);
extern void r5_stl_dpu_write_dfar(stl_dfar_t restore);
extern void r5_stl_dpu_write_ifar(stl_ifar_t restore);
extern void r5_stl_dpu_write_tpidrurw(stl_tpidrurw_t restore);
extern void r5_stl_dpu_write_tpidruro(stl_tpidruro_t restore);
extern void r5_stl_dpu_write_tpidrprw(stl_tpidrprw_t restore);
extern void r5_stl_dpu_write_slavepctlr(stl_slavepctlr_t restore);
extern void r5_stl_dpu_write_actlr(stl_actlr_t restore);
extern void r5_stl_dpu_write_contextidr(stl_contextidr_t restore);
extern void r5_stl_dpu_write_cflr(stl_cflr_t restore);

extern void r5_stl_dpu_optimize_actlr(void);

#endif
