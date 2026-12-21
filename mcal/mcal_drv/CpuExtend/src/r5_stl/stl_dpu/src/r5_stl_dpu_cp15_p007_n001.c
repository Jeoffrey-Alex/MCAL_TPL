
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

#define STID    (uint32) 0x7u

extern stl_ret_t r5_stl_dpu_diagnose_p007(uint32 fpval);

#define CPU_EXTEND_START_SEC_CODE
#include "CpuExtend_MemMap.h"

static stl_ret_t stl_dpu_write_pinfo(const stl_part_ctx_t *const ctx) {
    ctx->sbistc->fpir     = ((DPU_MTID << 24u) | (STID << 16u) | (ctx->iter));
    ctx->sbistc->ffmir    = (STL_FMODE_DC);
    return STL_OK;
}

static stl_ret_t stl_dpu_save_p007(stl_dpu_heap_t *const heap) {
    stl_dpu_ctx_cp15_t *const save = &heap->dpu;

    save->cflr          = r5_stl_dpu_read_cflr();
    save->actlr2        = r5_stl_dpu_read_actlr2();
    save->csselr        = r5_stl_dpu_read_csselr();
    save->cpacr         = r5_stl_dpu_read_cpacr();
    save->dfsr          = r5_stl_dpu_read_dfsr();
    save->adfsr         = r5_stl_dpu_read_adfsr();
    save->aifsr         = r5_stl_dpu_read_aifsr();
    save->ifsr          = r5_stl_dpu_read_ifsr();
    save->dfar          = r5_stl_dpu_read_dfar();
    save->ifar          = r5_stl_dpu_read_ifar();
    save->tpidrurw      = r5_stl_dpu_read_tpidrurw();
    save->tpidruro      = r5_stl_dpu_read_tpidruro();
    save->tpidrprw      = r5_stl_dpu_read_tpidrprw();
    save->slavepctlr    = r5_stl_dpu_read_slavepctlr();
    save->contextidr    = r5_stl_dpu_read_contextidr();
    save->actlr         = r5_stl_dpu_read_actlr();

    return STL_OK;
}

static stl_ret_t stl_dpu_restore_p007(const stl_dpu_heap_t *const heap) {
    const stl_dpu_ctx_cp15_t *const restore = &heap->dpu;

    r5_stl_dpu_write_cflr(restore->cflr);
    r5_stl_dpu_write_actlr2(restore->actlr2);
    r5_stl_dpu_write_csselr(restore->csselr);
    r5_stl_dpu_write_cpacr(restore->cpacr);
    r5_stl_dpu_write_dfsr(restore->dfsr);
    r5_stl_dpu_write_adfsr(restore->adfsr);
    r5_stl_dpu_write_aifsr(restore->aifsr);
    r5_stl_dpu_write_ifsr(restore->ifsr);
    r5_stl_dpu_write_dfar(restore->dfar);
    r5_stl_dpu_write_ifar(restore->ifar);
    r5_stl_dpu_write_tpidrurw(restore->tpidrurw);
    r5_stl_dpu_write_tpidruro(restore->tpidruro);
    r5_stl_dpu_write_tpidrprw(restore->tpidrprw);
    r5_stl_dpu_write_slavepctlr(restore->slavepctlr);
    r5_stl_dpu_write_contextidr(restore->contextidr);
    r5_stl_dpu_write_actlr(restore->actlr);

    return STL_OK;
}

static stl_ret_t stl_dpu_setup_p007(void) {
    r5_stl_dpu_optimize_actlr();
    return STL_OK;
}

stl_ret_t r5_stl_dpu_cp15_p007_n001 (const stl_part_ctx_t *const ctx) {
    stl_ret_t result = STL_FAIL;

    result = r5_stl_preamble(ctx->sbistc);
    result = (stl_dpu_write_pinfo(ctx)          == result)? result : STL_FAIL;
    result = (stl_dpu_save_p007(&ctx->heap->dpu)      == result)? result : STL_FAIL;
    result = (stl_dpu_setup_p007() == result)?              result : STL_FAIL;
    result = (r5_stl_dpu_diagnose_p007(ctx->cfg->fpu.val)           == result)? result : STL_FAIL;
    result = (stl_dpu_restore_p007(&ctx->heap->dpu)   == result)? result : STL_FAIL;
    result = r5_stl_postamble(ctx->sbistc, result);

    return (result == STL_OK)? STL_OK : STL_FAIL;
}

#define CPU_EXTEND_STOP_SEC_CODE
#include "CpuExtend_MemMap.h"