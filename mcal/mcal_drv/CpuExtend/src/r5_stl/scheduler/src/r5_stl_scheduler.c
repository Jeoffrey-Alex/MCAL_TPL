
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






#include <stddef.h>
#include "r5_stl_scheduler.h"
#include "r5_stl_scheduler_dfa.h"

#define CPU_EXTEND_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "CpuExtend_MemMap.h"

extern const stl_test_t tests[NUM_TESTS];

#define CPU_EXTEND_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "CpuExtend_MemMap.h"

#define MPUIR_DREGION   0x0000FF00u

extern stl_midr_t r5_stl_scheduler_read_midr(void);

#define CPU_EXTEND_START_SEC_CODE
#include "CpuExtend_MemMap.h"

static void Setup_MPU(const uint32 rgn, const uint32 *const base, const uint32 size, const uint32 access) {
    r5_stl_scheduler_write_RGNR(rgn);
    r5_stl_scheduler_write_DRSR(0x0u);
    r5_stl_scheduler_write_DRBAR(base);
    r5_stl_scheduler_write_DRACR(access);
    r5_stl_scheduler_write_DRSR( ((size << 1) | 0x1u) );
}


static uint32 logbase2(uint32 num) {
    uint32 result = 0x0u;
    uint32 val = num;
    if (val != 0x0u) {
        while (val != 0x1u) {
            val     = val >> 1u;
            result  += 1u;
        }
    }
    return result;
}


static stl_ret_t stl_setup(const stl_t *const lib, const sint32 rgn) {

    (void)lib;
    stl_ret_t result = STL_FAIL;
    uint32 size = 0x0u;
    uint32 alignment = 0x1Fu;
    uint32 access = 0x0u;
    stl_mpuir_t mpuir;

    mpuir = r5_stl_scheduler_read_MPUIR();

    if (rgn < (sint32)((mpuir & MPUIR_DREGION) >> 8u)) {
        if (rgn != -1) {
            access = 0x00000129u;
            size = logbase2((uint32)R5_STL_CODE_SIZE - 1u);
            alignment = ((uint32)1u << (size + 1u)) - 1u;
            if (((uint32)R5_STL_CODE_BASE & alignment) == 0x0u) {
                Setup_MPU((const uint32)rgn, (const uint32 *const)R5_STL_CODE_BASE, size, access);
                result = STL_OK;
            }
        }
        else {
            result = STL_OK;
        }
    }
    return result;
}


static stl_ret_t stl_init(stl_t *const lib, const stl_mode_t mode, const uint32 start, const uint32 end) {

    uint32 i = 0u;
    stl_mode_t target_mode = mode;
    stl_ret_t result = STL_FAIL;

    if ((start < NUM_TESTS) &&
        (end >= start) && (end < NUM_TESTS) &&
        ((mode == STL_OoR) || (mode == STL_OnL)) &&
        (r5_stl_scheduler_dfa() == STL_OK)) {

        for (i = start; i <= end; i++) {
            target_mode = ((tests[i].mode & mode) == mode)? target_mode :
                                                            NULL_MODE;
        }

        if (target_mode == mode) {
            lib->start      = start;
            lib->prev_test  = start;
            lib->end        = end;
            lib->mode       = mode;

            result = STL_OK;
        }
    }
    return result;
}


static stl_ret_t stl_alloc(struct stl *const lib, const stl_heap_t *const heap, const sint32 rgn) {
    stl_ret_t result = STL_FAIL;
    uint32 size = 0x0u;
    uint32 alignment = 0x1Fu;
    uint32 access = 0x00000129u;
    stl_mpuir_t mpuir;

    mpuir = r5_stl_scheduler_read_MPUIR();

    if (rgn < (sint32)((mpuir & MPUIR_DREGION) >> 8u)) {
        if (rgn != -1) {
            size = logbase2(HEAP_SIZE - 1u);
            alignment = ((uint32)1u << (size + 1u)) - 1u;
            if (((uint32)heap & alignment) == 0x0u) {
                Setup_MPU((const uint32)rgn, (uint32 const*)heap, size, access);
                result = STL_OK;
            }
        }
        else {
            result = STL_OK;
        }
    }

    if (result == STL_OK) {
        lib->heap = (stl_heap_t *)heap;
    }
    return result;
}


static stl_ret_t stl_cfg(struct stl *const lib, const stl_method_t method, const stl_ctrl_t *const sbistc, const sint32 rgn) {
    stl_ret_t result = STL_FAIL;
    uint32 size = 0x0u;
    uint32 alignment = 0x1Fu;
    uint32 access = 0x0u;
    stl_mpuir_t mpuir;

    mpuir = r5_stl_scheduler_read_MPUIR();

    if ( ((method == M0) || (method == M1)) &&
         (rgn < (sint32)((mpuir & MPUIR_DREGION) >> 8u)) ) {
        if (rgn != -1) {
            access      = (method == M1)?   0x00001110u :
                                            0x00001108u;
            size        = logbase2(SBISTC_SIZE - 1u);
            alignment   = ((uint32)1u << (size + 1u)) - 1u;
            if (((uint32)sbistc & alignment) == 0x0u) {
                Setup_MPU((const uint32)rgn, (const uint32 *const)sbistc, size, access);
                result = STL_OK;
            }
        }
        else {
            result = STL_OK;
        }
    }

    if (result == STL_OK) {
        lib->sbistc = (stl_ctrl_t *)sbistc;
        lib->method = method;
    }
    return result;
}

static stl_ret_t stl_scheduler(struct stl *const lib) {
    uint32 start = lib->prev_test;
    uint32 end = lib->end;
    stl_midr_t midr = 0x0u;
    uint32 i, j;
    stl_ret_t result = STL_FAIL;

    lib->sys_cfg.fpu.val    = ((~r5_stl_scheduler_read_bopts2()) >> BOPT2_FPU) & 0x1u;
    lib->sys_cfg.fpu.sp     = lib->sys_cfg.fpu.val;
    lib->sys_cfg.fpu.dp     = (lib->sys_cfg.fpu.val == 0x1u)? (((~r5_stl_scheduler_read_bopts1()) >> BOPT1_FPU) & 0x1u) : 0x0u;

    stl_part_ctx_t ctx = {  .sbistc = lib->sbistc,
                            .cfg    = &lib->sys_cfg,
                            .heap   = lib->heap,
                            .iter   = 0x0u};

    midr        = r5_stl_scheduler_read_midr();
    if (midr != CPU_ID) {
        goto stl_exit;
    }

    for (i = start; i <= end; i++) {
        lib->prev_test = i;
        for (j = 0u; j < tests[i].iter; j++) {
            ctx.iter    = j;
            result      = tests[i].run(&ctx);
            if (result != STL_OK) {
                result = STL_FAIL;
                goto stl_exit;
            }
        }
    }

stl_exit:
    return result;
}


static stl_t newstl(void) {
    return (stl_t){ .heap       = HEAPINIT,
                    .sbistc     = SBISTCINIT,
                    .sys_cfg    = {.fpu = {.sp  = NULLINIT,
                                           .dp  = NULLINIT,
                                           .val = NULLINIT}},
                    .method     = M0,
                    .mode       = NULL_MODE,
                    .start      = NULLINIT,
                    .end        = NULLINIT,
                    .prev_test  = NULLINIT,
                    .setup      = &stl_setup,
                    .init       = &stl_init,
                    .alloc      = &stl_alloc,
                    .cfg        = &stl_cfg,
                    .run        = &stl_scheduler,
                  };
}

#define CPU_EXTEND_STOP_SEC_CODE
#include "CpuExtend_MemMap.h"

#define CPU_EXTEND_START_SEC_CONST_UNSPECIFIED
#include "CpuExtend_MemMap.h"

const STL R5 = {.new = &newstl};

#define CPU_EXTEND_STOP_SEC_CONST_UNSPECIFIED
#include "CpuExtend_MemMap.h"