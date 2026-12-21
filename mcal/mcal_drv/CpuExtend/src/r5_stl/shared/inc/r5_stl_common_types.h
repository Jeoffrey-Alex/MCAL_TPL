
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






#ifndef R5_STL_COMMON_TYPES_H
#define R5_STL_COMMON_TYPES_H

#include <stdint.h>
#include "Std_Types.h"  /*AXERA Adapt*/

typedef uint32 stl_ret_t;

#define STL_OK      (stl_ret_t)0x900Du
#define STL_FAIL    (stl_ret_t)0xBADu

typedef struct {
    uint32        sp;
    uint32        dp;
    uint32        val;
} stl_fpu_cfg_t;

typedef struct {
    stl_fpu_cfg_t   fpu;
} stl_syscfg_t;

#endif
