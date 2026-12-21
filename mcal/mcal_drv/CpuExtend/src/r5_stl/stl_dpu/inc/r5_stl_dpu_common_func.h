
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




#ifndef STL_DPU_COMMON_FUNC_H
#define STL_DPU_COMMON_FUNC_H

extern stl_cflr_t        r5_stl_read_cflr(void);
extern stl_contextidr_t  r5_stl_read_contextidr(void);
extern stl_actlr_t       r5_stl_read_actlr(void);

extern void r5_stl_write_cflr(stl_cflr_t reg32);
extern void r5_stl_write_contextidr(stl_contextidr_t reg32);
extern void r5_stl_write_actlr(stl_actlr_t reg32);

#endif
