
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
#include "r5_stl_global_func.h"
#include "core.h"  /*AXERA Adapt*/

extern void r5_stl_enable_iaf(void);
extern void r5_stl_disable_iaf(void);
extern void r5_stl_dmb_barrier(void);

#define CPU_EXTEND_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "CpuExtend_MemMap.h"

/*AXERA Adapt*/
unsigned long stl_irq_flags = 0;

#define CPU_EXTEND_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "CpuExtend_MemMap.h"

#define CPU_EXTEND_START_SEC_CODE
#include "CpuExtend_MemMap.h"

stl_ret_t r5_stl_preamble(stl_ctrl_t *const sbistc) {
    stl_ret_t result = STL_FAIL;

	/*AXERA Adapt*/
    //r5_stl_disable_iaf();
	stl_irq_flags = local_irq_save();

    result = r5_stl_ping(sbistc, STL_WDOG);
    r5_stl_dmb_barrier();
    return (result == STL_OK)? STL_OK : STL_FAIL;
}

stl_ret_t r5_stl_postamble(stl_ctrl_t *const sbistc, stl_ret_t presult) {
    stl_ret_t result;

    result = (presult == STL_OK)? r5_stl_pdone(sbistc) : r5_stl_pfail(sbistc);

    r5_stl_dmb_barrier();

	/*AXERA Adapt*/
	//r5_stl_enable_iaf();
	local_irq_restore(stl_irq_flags);

    return (result == STL_OK)? STL_OK : STL_FAIL;
}

#define CPU_EXTEND_STOP_SEC_CODE
#include "CpuExtend_MemMap.h"