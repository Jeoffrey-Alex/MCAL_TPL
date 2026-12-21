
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






#include "r5_stl_scheduler_dfa.h"

#define CPU_EXTEND_START_SEC_CODE
#include "CpuExtend_MemMap.h"

static stl_ret_t stl_scheduler_apsr_dfa(void) {
    stl_ret_t result = STL_FAIL;

    result = (r5_stl_scheduler_dfa_apsr() == STL_OK)? STL_OK : STL_FAIL;

    return result;
}



static stl_ret_t stl_scheduler_bopts_dfa(void) {
    stl_ret_t   result = STL_FAIL;
    uint32    boptsfpu = 0x0u;
    uint32    cpacrfpu = 0x1u;

    boptsfpu    = ((~r5_stl_scheduler_read_bopts2()) >> BOPT2_FPU) & 0x1u;
    cpacrfpu    = (r5_stl_scheduler_read_cpacr() >> CPACR_FPU) & 0x1u;

    result = (boptsfpu == cpacrfpu)? STL_OK : STL_FAIL;

    return result;
}



stl_ret_t r5_stl_scheduler_dfa(void) {
    stl_ret_t result = STL_FAIL;

    result  = ((stl_scheduler_apsr_dfa()    == STL_OK) &&
               (stl_scheduler_bopts_dfa()   == STL_OK))? STL_OK : STL_FAIL;

    return (result == STL_OK)? STL_OK : STL_FAIL;
}

#define CPU_EXTEND_STOP_SEC_CODE
#include "CpuExtend_MemMap.h"