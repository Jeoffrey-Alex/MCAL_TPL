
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






#ifndef R5_STL_CONTROLLER_H
#define R5_STL_CONTROLLER_H

#include "r5_stl_common_types.h"

#define SBIST_IDLE      0x0u
#define SBIST_INIT      0x1u
#define SBIST_PING      0x2u
#define SBIST_DONE      0x3u
#define SBIST_FAIL      0x4u
#define SBIST_PDONE     0x5u
#define STL_WDOG        0xC0u

#define STL_FMODE_EX    0x2u
#define STL_FMODE_PMU   0x3u
#define STL_FMODE_DC    0x4u

typedef uint32 stl_fctlr_t;

typedef uint32 stl_fpir_t;

typedef uint32 stl_ffmir_t;

typedef uint32 stl_fpstr_t;

typedef uint32 stl_fpspr_t;

typedef struct {
    stl_fctlr_t     fctlr;
    stl_fpir_t      fpir;
    stl_ffmir_t     ffmir;
    stl_fpstr_t     fpstr;
    stl_fpspr_t     fpspr;
} stl_ctrl_t;

stl_ret_t r5_stl_idle(stl_ctrl_t *const sbistc);
stl_ret_t r5_stl_ping(stl_ctrl_t *const sbistc, uint32 cval);
stl_ret_t r5_stl_pass(stl_ctrl_t *const sbistc);
stl_ret_t r5_stl_pfail(stl_ctrl_t *const sbistc);
stl_ret_t r5_stl_pdone(stl_ctrl_t *const sbistc);

#endif
