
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





#ifndef R5_STL_SCHEDULER_DFA_H
#define R5_STL_SCHEDULER_DFA_H

#include <stdint.h>
#include "r5_stl_arch_regs.h"
#include "r5_stl_common_types.h"

#define BOPT1_FPU       1u
#define BOPT2_FPU       22u

#define CPACR_FPU       31u

stl_ret_t r5_stl_scheduler_dfa(void);

extern stl_ret_t    r5_stl_scheduler_dfa_apsr(void);

extern stl_cpacr_t  r5_stl_scheduler_read_cpacr(void);
extern stl_bopts2_t r5_stl_scheduler_read_bopts2(void);

#endif

