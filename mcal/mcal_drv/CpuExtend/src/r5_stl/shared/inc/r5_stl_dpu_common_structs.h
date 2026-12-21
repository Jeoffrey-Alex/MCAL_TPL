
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





#ifndef R5_STL_DPU_COMMON_STRUCTS_H
#define R5_STL_DPU_COMMON_STRUCTS_H
#include "r5_stl_arch_regs.h"

typedef struct {
     stl_pmn_userenr_t  pmn_userenr;
     stl_pmn_evtselx_t  pmn_evtselx;
     stl_pmn_xselr_t    pmn_xselr;
     stl_pmn_pmnx_t     pmn_pmnx;
     stl_pmn_ccntr_t    pmn_ccntr;
     stl_pmovsr_t       pmovsr;
     stl_pmn_cntens_t   pmn_cntens;
     stl_pmn_cntenc_t   pmn_cntenc;
     stl_pmn_pmnc_t     pmn_pmnc;
     stl_cflr_t         cflr;
     stl_actlr2_t       actlr2;
     stl_fpscr_t        fpscr;
     stl_fpexc_t        fpexc;
     stl_csselr_t       csselr;
     stl_sctlr_t        sctlr;
     stl_cpacr_t        cpacr;
     stl_dfsr_t         dfsr;
     stl_adfsr_t        adfsr;
     stl_aifsr_t        aifsr;
     stl_ifsr_t         ifsr;
     stl_dfar_t         dfar;
     stl_ifar_t         ifar;
     stl_tpidrurw_t     tpidrurw;
     stl_tpidruro_t     tpidruro;
     stl_tpidrprw_t     tpidrprw;
     stl_slavepctlr_t   slavepctlr;
     stl_contextidr_t   contextidr;
     stl_actlr_t        actlr;
} stl_dpu_ctx_cp15_t;

typedef union {
    stl_dpu_ctx_cp15_t  dpu;
} stl_dpu_heap_t;

#endif

