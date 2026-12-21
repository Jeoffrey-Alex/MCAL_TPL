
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






#ifndef R5_STL_ARCH_REGS_H
#define R5_STL_ARCH_REGS_H

#include "Std_Types.h"  /*AXERA Adapt*/

typedef uint32 stl_mpuir_t;
typedef uint32 stl_bopts1_t;
typedef uint32 stl_bopts2_t;
typedef uint32 stl_midr_t;

typedef uint32 stl_pmn_userenr_t;
typedef uint32 stl_pmn_evtselx_t;
typedef uint32 stl_pmn_xselr_t;
typedef uint32 stl_pmn_pmnx_t;
typedef uint32 stl_pmn_ccntr_t;
typedef uint32 stl_pmovsr_t;
typedef uint32 stl_pmn_cntens_t;
typedef uint32 stl_pmn_cntenc_t;
typedef uint32 stl_pmn_pmnc_t;
typedef uint32 stl_cflr_t;
typedef uint32 stl_actlr2_t;
typedef uint32 stl_csselr_t;
typedef uint32 stl_sctlr_t;
typedef uint32 stl_dfsr_t;
typedef uint32 stl_adfsr_t;
typedef uint32 stl_aifsr_t;
typedef uint32 stl_ifsr_t;
typedef uint32 stl_dfar_t;
typedef uint32 stl_ifar_t;
typedef uint32 stl_tpidrurw_t;
typedef uint32 stl_tpidruro_t;
typedef uint32 stl_tpidrprw_t;
typedef uint32 stl_slavepctlr_t;
typedef uint32 stl_contextidr_t;
typedef uint32 stl_actlr_t;

typedef uint32 stl_fpu_gpr_t;

typedef uint32 stl_fpscr_t;
typedef uint32 stl_fpexc_t;
typedef uint32 stl_mvfr0_t;
typedef uint32 stl_cpacr_t;

#endif
