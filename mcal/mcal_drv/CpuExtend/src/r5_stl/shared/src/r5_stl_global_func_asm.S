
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







        .syntax         unified
        .text

        .global         r5_stl_disable_iaf
        .type           r5_stl_disable_iaf, %function
r5_stl_disable_iaf:
        cpsid           iaf
        bx              lr

        .global         r5_stl_enable_iaf
        .type           r5_stl_enable_iaf, %function
r5_stl_enable_iaf:
        cpsie           iaf
        bx              lr

        .global         r5_stl_dmb_barrier
        .type           r5_stl_dmb_barrier, %function
r5_stl_dmb_barrier:
        dmb
        bx              lr

        .end
