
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
#include <r5_stl_arch_regs.h>
#include <r5_stl_fpu_common_func.h>

#define CPU_EXTEND_START_SEC_CODE
#include "CpuExtend_MemMap.h"

void r5_stl_fpu_optimize_actlr(void) {
    stl_actlr_t actlr = r5_stl_fpu_read_actlr();
    actlr &= ~( ((uint32) 0xFu << 28u) | ((uint32) 0x3u << 15u));
    r5_stl_fpu_write_actlr(actlr);

    return;
}


void r5_stl_fpu_optimize_actlr2(void) {
    stl_actlr_t actlr2 = r5_stl_fpu_read_actlr2();
    actlr2 &= ~( ((uint32) 0x1Fu << 16u));
    r5_stl_fpu_write_actlr2(actlr2);

    return;
}

#define CPU_EXTEND_STOP_SEC_CODE
#include "CpuExtend_MemMap.h"
