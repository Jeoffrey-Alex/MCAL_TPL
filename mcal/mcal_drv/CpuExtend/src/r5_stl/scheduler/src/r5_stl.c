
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
//#include "r5_stl_common_types.h"
#include "r5_stl_scheduler.h"
#include "r5_stl.h"

extern const STL R5;
extern uint32 r5_stl_scheduler_get_cpunum(void);

#define CPU_EXTEND_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "CpuExtend_MemMap.h"

static stl_t r5_stl_inst[CPU_NUM];

#define CPU_EXTEND_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "CpuExtend_MemMap.h"

#define CPU_EXTEND_START_SEC_CODE
#include "CpuExtend_MemMap.h"

#if 1  /*AXERA Adapt*/
uint32 R5_STL_init(const uint32 *const sbistc, const uint32 *const heap, sint32 mpurgn) {
    stl_ret_t result = STL_OK;
    uint32 cpuid;

    cpuid = r5_stl_scheduler_get_cpunum();
    r5_stl_inst[cpuid] = R5.new();

	/*AXERA Adapt*/
	r5_stl_inst[cpuid].heap   = (stl_heap_t *)heap;
	r5_stl_inst[cpuid].sbistc = (stl_ctrl_t *)sbistc;
	r5_stl_inst[cpuid].method = M0;

    return (uint32)result;
}
#else
#define SETUP   0
#define ALLOC   1
#define CFG     2

uint32 R5_STL_init(const uint32 *const sbistc, const uint32 *const heap, sint32 mpurgn) {
    stl_ret_t result = STL_FAIL;
    uint32 cpuid;
    const stl_method_t method = M0;
    sint32 mpu[3u];

    mpu[SETUP]  = (mpurgn != -1)? (mpurgn + SETUP) : mpurgn;
    mpu[ALLOC]  = (mpurgn != -1)? (mpurgn + ALLOC) : mpurgn;
    mpu[CFG]    = (mpurgn != -1)? (mpurgn + CFG)   : mpurgn;

    cpuid = r5_stl_scheduler_get_cpunum();
    r5_stl_inst[cpuid] = R5.new();
    result = r5_stl_inst[cpuid].setup(&r5_stl_inst[cpuid], mpu[SETUP]);
    result = (result == STL_OK)? r5_stl_inst[cpuid].alloc(&r5_stl_inst[cpuid], (const stl_heap_t *const)heap, mpu[ALLOC])        : STL_FAIL;
    result = (result == STL_OK)? r5_stl_inst[cpuid].cfg(&r5_stl_inst[cpuid], method, (const stl_ctrl_t *const)sbistc, mpu[CFG])  : STL_FAIL;

    return (uint32)result;
}
#endif

uint32 R5_STL_setParam(uint32 mode, uint32 start, uint32 end) {
    stl_ret_t result = STL_FAIL;
    uint32 cpuid;

    cpuid = r5_stl_scheduler_get_cpunum();
    result = r5_stl_inst[cpuid].init(&r5_stl_inst[cpuid], mode, start, end);

    return (uint32)result;
}


uint32 R5_STL(void) {
    stl_ret_t result = STL_FAIL;
    uint32 cpuid;

    cpuid = r5_stl_scheduler_get_cpunum();
    result = r5_stl_inst[cpuid].run(&r5_stl_inst[cpuid]);

    return (uint32)result;
}

#define CPU_EXTEND_STOP_SEC_CODE
#include "CpuExtend_MemMap.h"