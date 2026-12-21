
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
#include "r5_stl_common_types.h"
#include "r5_stl_defs.h"
#include "r5_stl_fpu_defs.h"
#include "r5_stl_fpu_common_func.h"
#include "r5_stl_fpu_common_structs.h"

#define STID (uint32) 0xAu

extern stl_ret_t r5_stl_fpu_diagnose_p010(uint32 iter);

#define CPU_EXTEND_START_SEC_CODE
#include "CpuExtend_MemMap.h"

static stl_ret_t stl_fpu_save_p010(stl_fpu_heap_t *const heap) {
    stl_fpu_ctx_p00x_t *const save = &heap->fpu;

    save->cpacr = r5_stl_fpu_read_cpacr();
    r5_stl_fpu_write_cpacr(SET_CPACR);

    save->fpexc = r5_stl_fpu_read_fpexc();
    r5_stl_fpu_write_fpexc(SET_FPEXC);

    save->fpscr = r5_stl_fpu_read_fpscr();
    save->actlr = r5_stl_fpu_read_actlr();
    save->actlr2 = r5_stl_fpu_read_actlr2();

    save->reg[0] = r5_stl_fpu_read_s0();
    save->reg[1] = r5_stl_fpu_read_s1();
    save->reg[2] = r5_stl_fpu_read_s2();
    save->reg[3] = r5_stl_fpu_read_s3();
    save->reg[4] = r5_stl_fpu_read_s4();
    save->reg[5] = r5_stl_fpu_read_s5();
    save->reg[6] = r5_stl_fpu_read_s6();
    save->reg[7] = r5_stl_fpu_read_s7();
    save->reg[8] = r5_stl_fpu_read_s8();
    save->reg[9] = r5_stl_fpu_read_s9();
    save->reg[10] = r5_stl_fpu_read_s10();
    save->reg[11] = r5_stl_fpu_read_s11();

    return STL_OK;
}

static stl_ret_t stl_fpu_setup_p010(void) {
    r5_stl_fpu_write_fpscr(FPU_RMODE_RN);
    r5_stl_fpu_optimize_actlr();
    r5_stl_fpu_optimize_actlr2();
    return STL_OK;
}

static stl_ret_t stl_fpu_restore_p010(const stl_fpu_heap_t *const heap) {
    const stl_fpu_ctx_p00x_t *const restore = &heap->fpu;


    r5_stl_fpu_write_s0(restore->reg[0]);
    r5_stl_fpu_write_s1(restore->reg[1]);
    r5_stl_fpu_write_s2(restore->reg[2]);
    r5_stl_fpu_write_s3(restore->reg[3]);
    r5_stl_fpu_write_s4(restore->reg[4]);
    r5_stl_fpu_write_s5(restore->reg[5]);
    r5_stl_fpu_write_s6(restore->reg[6]);
    r5_stl_fpu_write_s7(restore->reg[7]);
    r5_stl_fpu_write_s8(restore->reg[8]);
    r5_stl_fpu_write_s9(restore->reg[9]);
    r5_stl_fpu_write_s10(restore->reg[10]);
    r5_stl_fpu_write_s11(restore->reg[11]);

    r5_stl_fpu_write_fpscr(restore->fpscr);
    r5_stl_fpu_write_fpexc(restore->fpexc);
    r5_stl_fpu_write_cpacr(restore->cpacr);

    r5_stl_fpu_write_actlr(restore->actlr);
    r5_stl_fpu_write_actlr2(restore->actlr2);
    return STL_OK;
}

stl_ret_t r5_stl_fpu_dpvdiv_p010_n002(const stl_part_ctx_t *const ctx) {
    stl_ret_t result = STL_OK;

    if (ctx->cfg->fpu.dp == ((uint32) 0x1u)) {

        result = r5_stl_preamble(ctx->sbistc);
        ctx->sbistc->fpir     = ((FPU_MTID << 24u) | (STID << 16u) | (ctx->iter));
        ctx->sbistc->ffmir    = (STL_FMODE_DC);
        result = (stl_fpu_save_p010(&ctx->heap->fpu) == result)?      result : STL_FAIL;
        result = (stl_fpu_setup_p010() == result)?     result : STL_FAIL;
        result = (r5_stl_fpu_diagnose_p010(ctx->iter) == result)?  result : STL_FAIL;
        result = (stl_fpu_restore_p010(&ctx->heap->fpu) == result)?   result : STL_FAIL;
        result = r5_stl_postamble(ctx->sbistc, result);

    }



    return (result == STL_OK)? STL_OK : STL_FAIL;
}

#define CPU_EXTEND_STOP_SEC_CODE
#include "CpuExtend_MemMap.h"