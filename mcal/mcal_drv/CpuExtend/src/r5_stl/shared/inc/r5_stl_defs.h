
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






#ifndef R5_STL_DEFS_H
#define R5_STL_DEFS_H

#include <stdint.h>
#include "r5_stl_controller.h"
#include "r5_stl_common_types.h"
#include "r5_stl_dpu_common_structs.h"
#include "r5_stl_fpu_common_structs.h"

typedef union {
    stl_fpu_heap_t  fpu;
    stl_dpu_heap_t  dpu;
} stl_heap_t;

typedef struct {
    stl_ctrl_t      *sbistc;
    stl_syscfg_t    *cfg;
    stl_heap_t      *heap;
    uint32        iter;
} stl_part_ctx_t;

#endif
