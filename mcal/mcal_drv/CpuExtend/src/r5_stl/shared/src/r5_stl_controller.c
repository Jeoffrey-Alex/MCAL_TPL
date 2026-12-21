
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
#include "r5_stl_controller.h"

#define CPU_EXTEND_START_SEC_CODE
#include "CpuExtend_MemMap.h"

stl_ret_t r5_stl_idle(stl_ctrl_t *const sbistc) {
    uint32 fctlr;
    fctlr = sbistc->fctlr;
    fctlr |= SBIST_IDLE;
    sbistc->fctlr = fctlr;
    return STL_FAIL;
}

stl_ret_t r5_stl_ping(stl_ctrl_t *const sbistc, uint32 cval) {
    uint32 fctlr = (cval << 16) | SBIST_PING;
    sbistc->fctlr = fctlr;
    return STL_OK;
}

stl_ret_t r5_stl_pass(stl_ctrl_t *const sbistc) {
    uint32 fctlr = SBIST_DONE;
    sbistc->fctlr = fctlr;
    return STL_OK;
}

stl_ret_t r5_stl_pfail(stl_ctrl_t *const sbistc) {
    uint32 fctlr = SBIST_FAIL;
    sbistc->fctlr = fctlr;
    return STL_FAIL;
}

stl_ret_t r5_stl_pdone(stl_ctrl_t *const sbistc) {
    uint32 fctlr = SBIST_PDONE;
    sbistc->fctlr = fctlr;
    return STL_OK;
}

#define CPU_EXTEND_STOP_SEC_CODE
#include "CpuExtend_MemMap.h"