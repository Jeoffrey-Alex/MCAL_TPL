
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






#ifndef R5_STL_H
#define R5_STL_H

#include "r5_stl_common_types.h"

#define CPU_NUM         2u

uint32 R5_STL_init(const uint32 *const sbistc, const uint32 *const heap, sint32 mpurgn);
uint32 R5_STL_setParam(uint32 mode, uint32 start, uint32 end);
uint32 R5_STL(void);

#endif
