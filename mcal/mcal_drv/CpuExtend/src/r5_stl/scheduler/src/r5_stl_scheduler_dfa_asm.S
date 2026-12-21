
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





        #include        "r5_stl_scheduler_dfa_macros.S"

        .syntax         unified
        .section        .text

        .global         r5_stl_scheduler_dfa_apsr
        .type           r5_stl_scheduler_dfa_apsr, %function
r5_stl_scheduler_dfa_apsr:
        mov             r0, #0xF
        lsls            r0, #28
        r5_stl_scheduler_dfa   eq
        r5_stl_scheduler_dfa   cs
        r5_stl_scheduler_dfa   mi
        r5_stl_scheduler_dfa   vs
        r5_stl_scheduler_dfa   ge, n1v1
        r5_stl_scheduler_dfa   ls, z1
        r5_stl_scheduler_dfa   le, z1
        mov             r0, #0x0
        lsls            r0, #28
        r5_stl_scheduler_dfa   ne
        r5_stl_scheduler_dfa   cc
        r5_stl_scheduler_dfa   pl
        r5_stl_scheduler_dfa   vc
        r5_stl_scheduler_dfa   ls, cy0
        r5_stl_scheduler_dfa   ge, n0v0
        r5_stl_scheduler_dfa   gt, z0n0v0
        mov             r0, #0x3
        lsls            r0, #28
        r5_stl_scheduler_dfa   hi, c1z0
        r5_stl_scheduler_dfa   lt, n0v1
        mov             r0, #0xC
        lsls            r0, #28
        r5_stl_scheduler_dfa   lt, n1v0
        mov             r0, #0x8
        lsls            r0, #28
        r5_stl_scheduler_dfa   le, z0n1v0
        mov             r0, #0x9
        lsls            r0, #28
        r5_stl_scheduler_dfa   gt, z0n1v1
        mov             r0, #0x1
        lsls            r0, #28
        r5_stl_scheduler_dfa   le, z0n0v1
        r5_stl_scheduler_dfa   al

        mov             r0, #0x900D
        b               dfa_exit
        dfa_fail:
        mov             r0, #0xBAD
        dfa_exit:
        bx              lr


        .end
