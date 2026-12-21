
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




#include <stdint.h>
#include "r5_stl_dpu_func_decl.h"

#define STID    (uint32) 0x1u


extern stl_ret_t r5_stl_dpu_diagnose_p001(uint32 iter);

#define CPU_EXTEND_START_SEC_CODE
#include "CpuExtend_MemMap.h"

static stl_ret_t stl_dpu_save_p001(stl_dpu_heap_t *const heap) {
    stl_dpu_ctx_cp15_t *const save = &heap->dpu;
    save->sctlr         = r5_stl_dpu_read_sctlr();
    save->actlr         = r5_stl_dpu_read_actlr();
    return STL_OK;
}

static stl_ret_t stl_dpu_restore_p001(const stl_dpu_heap_t *const heap) {
    const stl_dpu_ctx_cp15_t *const restore = &heap->dpu;
    r5_stl_dpu_write_sctlr(restore->sctlr);
    r5_stl_dpu_write_actlr(restore->actlr);
    return STL_OK;
}

static stl_ret_t stl_dpu_setup_p001(void) {
    stl_sctlr_t sctlr = r5_stl_dpu_read_sctlr();
    sctlr &= ~( (uint32) 0x1u << 19u);
    r5_stl_dpu_write_sctlr(sctlr);

    r5_stl_dpu_optimize_actlr();

    return STL_OK;
}


stl_ret_t r5_stl_dpu_div_p001_n002 (const stl_part_ctx_t *const ctx) {
    stl_ret_t result = STL_FAIL;

    result = r5_stl_preamble(ctx->sbistc);
    ctx->sbistc->fpir     = ((DPU_MTID << 24u) | (STID << 16u) | (ctx->iter));
    ctx->sbistc->ffmir    = (STL_FMODE_DC);
    result = (stl_dpu_save_p001(&ctx->heap->dpu)      == result)? result : STL_FAIL;
    result = (stl_dpu_setup_p001() == result)?              result : STL_FAIL;
	result = (r5_stl_dpu_diagnose_p001(ctx->iter)   == result)? result : STL_FAIL;

    result = (stl_dpu_restore_p001(&ctx->heap->dpu)      == result)? result : STL_FAIL;
    result = r5_stl_postamble(ctx->sbistc, result);

    return (result == STL_OK)? STL_OK : STL_FAIL;
}

#define CPU_EXTEND_STOP_SEC_CODE
#include "CpuExtend_MemMap.h"