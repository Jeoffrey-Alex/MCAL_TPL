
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

#define STID (uint32) 0x5u

extern stl_ret_t r5_stl_fpu_diagnose_p005(uint32 iter);

#define CPU_EXTEND_START_SEC_CODE
#include "CpuExtend_MemMap.h"

static stl_ret_t stl_fpu_save_p005(stl_fpu_heap_t *const heap) {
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
    save->reg[12] = r5_stl_fpu_read_s12();
    save->reg[13] = r5_stl_fpu_read_s13();
    save->reg[14] = r5_stl_fpu_read_s14();
    save->reg[15] = r5_stl_fpu_read_s15();
    save->reg[16] = r5_stl_fpu_read_s16();
    save->reg[17] = r5_stl_fpu_read_s17();
    save->reg[18] = r5_stl_fpu_read_s18();
    save->reg[19] = r5_stl_fpu_read_s19();
    save->reg[20] = r5_stl_fpu_read_s20();
    save->reg[21] = r5_stl_fpu_read_s21();
    save->reg[22] = r5_stl_fpu_read_s22();
    save->reg[23] = r5_stl_fpu_read_s23();
    save->reg[24] = r5_stl_fpu_read_s24();
    save->reg[25] = r5_stl_fpu_read_s25();
    save->reg[26] = r5_stl_fpu_read_s26();
    save->reg[27] = r5_stl_fpu_read_s27();
    save->reg[28] = r5_stl_fpu_read_s28();
    save->reg[29] = r5_stl_fpu_read_s29();
    save->reg[30] = r5_stl_fpu_read_s30();
    save->reg[31] = r5_stl_fpu_read_s31();

    return STL_OK;
}

static stl_ret_t stl_fpu_setup_p005(void) {
    r5_stl_fpu_write_fpscr(FPU_RMODE_RN);
    r5_stl_fpu_optimize_actlr();
    r5_stl_fpu_optimize_actlr2();
    return STL_OK;
}

static stl_ret_t stl_fpu_restore_p005(const stl_fpu_heap_t *const heap) {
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
    r5_stl_fpu_write_s12(restore->reg[12]);
    r5_stl_fpu_write_s13(restore->reg[13]);
    r5_stl_fpu_write_s14(restore->reg[14]);
    r5_stl_fpu_write_s15(restore->reg[15]);
    r5_stl_fpu_write_s16(restore->reg[16]);
    r5_stl_fpu_write_s17(restore->reg[17]);
    r5_stl_fpu_write_s18(restore->reg[18]);
    r5_stl_fpu_write_s19(restore->reg[19]);
    r5_stl_fpu_write_s20(restore->reg[20]);
    r5_stl_fpu_write_s21(restore->reg[21]);
    r5_stl_fpu_write_s22(restore->reg[22]);
    r5_stl_fpu_write_s23(restore->reg[23]);
    r5_stl_fpu_write_s24(restore->reg[24]);
    r5_stl_fpu_write_s25(restore->reg[25]);
    r5_stl_fpu_write_s26(restore->reg[26]);
    r5_stl_fpu_write_s27(restore->reg[27]);
    r5_stl_fpu_write_s28(restore->reg[28]);
    r5_stl_fpu_write_s29(restore->reg[29]);
    r5_stl_fpu_write_s30(restore->reg[30]);
    r5_stl_fpu_write_s31(restore->reg[31]);
    r5_stl_fpu_write_actlr(restore->actlr);
    r5_stl_fpu_write_actlr2(restore->actlr2);
    r5_stl_fpu_write_fpscr(restore->fpscr);
    r5_stl_fpu_write_fpexc(restore->fpexc);
    r5_stl_fpu_write_cpacr(restore->cpacr);

    return STL_OK;
}

stl_ret_t r5_stl_fpu_regbank_p005_n002(const stl_part_ctx_t *const ctx) {
    stl_ret_t result = STL_OK;

    if (ctx->cfg->fpu.sp == ((uint32) 0x1u)) {
        result = r5_stl_preamble(ctx->sbistc);
        ctx->sbistc->fpir     = ((FPU_MTID << 24u) | (STID << 16u) | (ctx->iter));
        ctx->sbistc->ffmir    = (STL_FMODE_DC);
        result = (stl_fpu_save_p005(&ctx->heap->fpu) == result)?      result : STL_FAIL;
        result = (stl_fpu_setup_p005() == result)?     result : STL_FAIL;
        result = (r5_stl_fpu_diagnose_p005(ctx->iter) == result)?  result : STL_FAIL;
        result = (stl_fpu_restore_p005(&ctx->heap->fpu) == result)?   result : STL_FAIL;
        result = r5_stl_postamble(ctx->sbistc, result);

    }

    return (result == STL_OK)? STL_OK : STL_FAIL;
}

#define CPU_EXTEND_STOP_SEC_CODE
#include "CpuExtend_MemMap.h"