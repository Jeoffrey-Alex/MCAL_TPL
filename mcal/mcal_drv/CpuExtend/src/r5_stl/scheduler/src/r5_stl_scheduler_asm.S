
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
        .section        .text

        .global         r5_stl_scheduler_read_midr
        .type           r5_stl_scheduler_read_midr, %function
r5_stl_scheduler_read_midr:
        mrc             p15, 0, r0, c0, c0, 0
        bx              lr
        .global         r5_stl_scheduler_read_MPUIR
        .type           r5_stl_scheduler_read_MPUIR, %function
r5_stl_scheduler_read_MPUIR:
        mrc             p15, 0, r0, c0, c0, 4
        bx              lr


        .global         r5_stl_scheduler_write_RGNR
        .type           r5_stl_scheduler_write_RGNR, %function
r5_stl_scheduler_write_RGNR:
        mcr             p15, 0, r0, c6, c2, 0
        bx              lr


        .global         r5_stl_scheduler_write_DRBAR
        .type           r5_stl_scheduler_write_DRBAR, %function
r5_stl_scheduler_write_DRBAR:
        mcr             p15, 0, r0, c6, c1, 0
        bx              lr

        .global         r5_stl_scheduler_write_DRSR
        .type           r5_stl_scheduler_write_DRSR, %function
r5_stl_scheduler_write_DRSR:
        mcr             p15, 0, r0, c6, c1, 2
        bx              lr


        .global         r5_stl_scheduler_write_DRACR
        .type           r5_stl_scheduler_write_DRACR, %function
r5_stl_scheduler_write_DRACR:
        mcr             p15, 0, r0, c6, c1, 4
        bx              lr


        .global         r5_stl_scheduler_get_cpunum
        .type           r5_stl_scheduler_get_cpunum, %function
r5_stl_scheduler_get_cpunum:
        mrc             p15, 0, r0, c0, c0, 5
        and             r0, r0, #0xFF
        bx              lr


        .global         r5_stl_scheduler_read_cpacr
        .type           r5_stl_scheduler_read_cpacr, %function
r5_stl_scheduler_read_cpacr:
        mrc             p15, 0, r0, c1, c0, 2
        bx              lr


        .global         r5_stl_scheduler_read_bopts1
        .type           r5_stl_scheduler_read_bopts1, %function
r5_stl_scheduler_read_bopts1:
        mrc             p15, 0, r0, c15, c2, 0
        bx              lr


        .global         r5_stl_scheduler_read_bopts2
        .type           r5_stl_scheduler_read_bopts2, %function
r5_stl_scheduler_read_bopts2:
        mrc             p15, 0, r0, c15, c2, 1
        bx              lr

        .end
