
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






#ifndef R5_STL_SCHEDULER_H
#define R5_STL_SCHEDULER_H

#include <stdint.h>
#include "r5_stl_common_types.h"
#include "r5_stl_defs.h"
#include "r5_stl_arch_regs.h"
#include "r5_stl_global_defs.h"
#include "r5_stl_scheduler_dfa.h"
#include "r5_stl_scheduler_list.h"

#define CPU_ID      (stl_midr_t)0x411FC153u

extern stl_mpuir_t  r5_stl_scheduler_read_MPUIR(void);
extern stl_bopts1_t r5_stl_scheduler_read_bopts1(void);

extern void r5_stl_scheduler_write_RGNR(const uint32 rgnr);
extern void r5_stl_scheduler_write_DRBAR(const uint32 *const drbar);
extern void r5_stl_scheduler_write_DRSR(const uint32 drsr);
extern void r5_stl_scheduler_write_DRACR(const uint32 dracr);

typedef uint32 stl_method_t;
#define M0 (stl_method_t)0x0u
#define M1 (stl_method_t)0x1u
#define M2 (stl_method_t)0x2u

#define SBISTC_SIZE 20u
#define HEAP_SIZE   1024u

#define NULLINIT        0x0
#define HEAPINIT        (stl_heap_t *)NULLINIT
#define SBISTCINIT      (stl_ctrl_t *)NULLINIT

typedef struct stl {
    stl_heap_t      *heap;
    stl_ctrl_t      *sbistc;
    stl_mode_t      mode;
    stl_method_t    method;
    stl_syscfg_t    sys_cfg;
    uint32        start;
    uint32        end;
    uint32        prev_test;
    stl_ret_t       (*setup)(const struct stl *const lib, const sint32 rgn);
    stl_ret_t       (*init)(struct stl *const lib, const stl_mode_t mode, const uint32 start, const uint32 last);
    stl_ret_t       (*alloc)(struct stl *const lib, const stl_heap_t *const heap, const sint32 rgn);
    stl_ret_t       (*cfg)(struct stl *const lib, const stl_method_t method, const stl_ctrl_t *const sbistc, const sint32 rgn);
    stl_ret_t       (*run)(struct stl *const lib);
} stl_t;

typedef struct {
    stl_t (*new)(void);
} STL;


#endif
