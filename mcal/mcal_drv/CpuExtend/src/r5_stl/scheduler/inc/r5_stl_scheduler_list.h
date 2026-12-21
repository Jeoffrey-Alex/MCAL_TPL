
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






#ifndef R5_STL_SCHEDULER_LIST_H
#define R5_STL_SCHEDULER_LIST_H

#include "r5_stl_parts.h"

typedef uint32 stl_mode_t;
#define STL_OoR 1u
#define STL_OnL 2u
#define NULL_MODE 0u

typedef struct {
    stl_mode_t  mode;
    uint32    iter;
    stl_ret_t   (*const run)(const stl_part_ctx_t *const ctx);
} stl_test_t;

#endif
