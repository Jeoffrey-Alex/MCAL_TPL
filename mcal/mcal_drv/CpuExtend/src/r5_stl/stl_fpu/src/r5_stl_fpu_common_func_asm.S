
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
        .arm

        .global         r5_stl_fpu_read_cpacr
        .type           r5_stl_fpu_read_cpacr, %function
r5_stl_fpu_read_cpacr:
        mrc             p15, 0, r0, c1, c0, 2
        bx              lr

        .global         r5_stl_fpu_read_fpscr
        .type           r5_stl_fpu_read_fpscr, %function
r5_stl_fpu_read_fpscr:
        vmrs            r0, fpscr
        bx              lr

        .global         r5_stl_fpu_read_fpexc
        .type           r5_stl_fpu_read_fpexc, %function
r5_stl_fpu_read_fpexc:
        vmrs            r0, fpexc
        bx              lr

        .global         r5_stl_fpu_read_s0
        .type           r5_stl_fpu_read_s0, %function
r5_stl_fpu_read_s0:
        vmov.f32        r0, s0
        bx              lr

        .global         r5_stl_fpu_read_s1
        .type           r5_stl_fpu_read_s1, %function
r5_stl_fpu_read_s1:
        vmov            r0, s1
        bx              lr

        .global         r5_stl_fpu_read_s2
        .type           r5_stl_fpu_read_s2, %function
r5_stl_fpu_read_s2:
        vmov.f32        r0, s2
        bx              lr

        .global         r5_stl_fpu_read_s3
        .type           r5_stl_fpu_read_s3, %function
r5_stl_fpu_read_s3:
        vmov.f32        r0, s3
        bx              lr

        .global         r5_stl_fpu_read_s4
        .type           r5_stl_fpu_read_s4, %function
r5_stl_fpu_read_s4:
        vmov.f32        r0, s4
        bx              lr

        .global         r5_stl_fpu_read_s5
        .type           r5_stl_fpu_read_s5, %function
r5_stl_fpu_read_s5:
        vmov.f32        r0, s5
        bx              lr

        .global         r5_stl_fpu_read_s6
        .type           r5_stl_fpu_read_s6, %function
r5_stl_fpu_read_s6:
        vmov            r0, s6
        bx              lr

        .global         r5_stl_fpu_read_s7
        .type           r5_stl_fpu_read_s7, %function
r5_stl_fpu_read_s7:
        vmov.f32        r0, s7
        bx              lr

        .global         r5_stl_fpu_read_s8
        .type           r5_stl_fpu_read_s8, %function
r5_stl_fpu_read_s8:
        vmov.f32        r0, s8
        bx              lr

        .global         r5_stl_fpu_read_s9
        .type           r5_stl_fpu_read_s9, %function
r5_stl_fpu_read_s9:
        vmov.f32        r0, s9
        bx              lr

        .global         r5_stl_fpu_read_s10
        .type           r5_stl_fpu_read_s10, %function
r5_stl_fpu_read_s10:
        vmov.f32        r0, s10
        bx              lr

        .global         r5_stl_fpu_read_s11
        .type           r5_stl_fpu_read_s11, %function
r5_stl_fpu_read_s11:
        vmov            r0, s11
        bx              lr

        .global         r5_stl_fpu_read_s12
        .type           r5_stl_fpu_read_s12, %function
r5_stl_fpu_read_s12:
        vmov.f32        r0, s12
        bx              lr

        .global         r5_stl_fpu_read_s13
        .type           r5_stl_fpu_read_s13, %function
r5_stl_fpu_read_s13:
        vmov.f32        r0, s13
        bx              lr

        .global         r5_stl_fpu_read_s14
        .type           r5_stl_fpu_read_s14, %function
r5_stl_fpu_read_s14:
        vmov.f32        r0, s14
        bx              lr

        .global         r5_stl_fpu_read_s15
        .type           r5_stl_fpu_read_s15, %function
r5_stl_fpu_read_s15:
        vmov.f32        r0, s15
        bx              lr

        .global         r5_stl_fpu_read_s16
        .type           r5_stl_fpu_read_s16, %function
r5_stl_fpu_read_s16:
        vmov            r0, s16
        bx              lr

        .global         r5_stl_fpu_read_s17
        .type           r5_stl_fpu_read_s17, %function
r5_stl_fpu_read_s17:
        vmov.f32        r0, s17
        bx              lr

        .global         r5_stl_fpu_read_s18
        .type           r5_stl_fpu_read_s18, %function
r5_stl_fpu_read_s18:
        vmov.f32        r0, s18
        bx              lr

        .global         r5_stl_fpu_read_s19
        .type           r5_stl_fpu_read_s19, %function
r5_stl_fpu_read_s19:
        vmov.f32        r0, s19
        bx              lr

        .global         r5_stl_fpu_read_s20
        .type           r5_stl_fpu_read_s20, %function
r5_stl_fpu_read_s20:
        vmov.f32        r0, s20
        bx              lr

        .global         r5_stl_fpu_read_s21
        .type           r5_stl_fpu_read_s21, %function
r5_stl_fpu_read_s21:
        vmov            r0, s21
        bx              lr

        .global         r5_stl_fpu_read_s22
        .type           r5_stl_fpu_read_s22, %function
r5_stl_fpu_read_s22:
        vmov.f32        r0, s22
        bx              lr

        .global         r5_stl_fpu_read_s23
        .type           r5_stl_fpu_read_s23, %function
r5_stl_fpu_read_s23:
        vmov.f32        r0, s23
        bx              lr

        .global         r5_stl_fpu_read_s24
        .type           r5_stl_fpu_read_s24, %function
r5_stl_fpu_read_s24:
        vmov.f32        r0, s24
        bx              lr

        .global         r5_stl_fpu_read_s25
        .type           r5_stl_fpu_read_s25, %function
r5_stl_fpu_read_s25:
        vmov.f32        r0, s25
        bx              lr

        .global         r5_stl_fpu_read_s26
        .type           r5_stl_fpu_read_s26, %function
r5_stl_fpu_read_s26:
        vmov            r0, s26
        bx              lr

        .global         r5_stl_fpu_read_s27
        .type           r5_stl_fpu_read_s27, %function
r5_stl_fpu_read_s27:
        vmov.f32        r0, s27
        bx              lr

        .global         r5_stl_fpu_read_s28
        .type           r5_stl_fpu_read_s28, %function
r5_stl_fpu_read_s28:
        vmov.f32        r0, s28
        bx              lr

        .global         r5_stl_fpu_read_s29
        .type           r5_stl_fpu_read_s29, %function
r5_stl_fpu_read_s29:
        vmov.f32        r0, s29
        bx              lr

        .global         r5_stl_fpu_read_s30
        .type           r5_stl_fpu_read_s30, %function
r5_stl_fpu_read_s30:
        vmov.f32        r0, s30
        bx              lr

        .global         r5_stl_fpu_read_s31
        .type           r5_stl_fpu_read_s31, %function
r5_stl_fpu_read_s31:
        vmov.f32        r0, s31
        bx              lr

        .global         r5_stl_fpu_write_cpacr
        .type           r5_stl_fpu_write_cpacr, %function
r5_stl_fpu_write_cpacr:
        mcr             p15, 0, r0, c1, c0, 2
        bx              lr

        .global         r5_stl_fpu_write_fpscr
        .type           r5_stl_fpu_write_fpscr, %function
r5_stl_fpu_write_fpscr:
        vmsr            fpscr, r0
        bx              lr

        .global         r5_stl_fpu_write_fpexc
        .type           r5_stl_fpu_write_fpexc, %function
r5_stl_fpu_write_fpexc:
        vmsr            fpexc, r0
        bx              lr

        .global         r5_stl_fpu_write_s0
        .type           r5_stl_fpu_write_s0, %function
r5_stl_fpu_write_s0:
        vmov.f32        s0, r0
        bx              lr

        .global         r5_stl_fpu_write_s1
        .type           r5_stl_fpu_write_s1, %function
r5_stl_fpu_write_s1:
        vmov            s1, r0
        bx              lr

        .global         r5_stl_fpu_write_s2
        .type           r5_stl_fpu_write_s2, %function
r5_stl_fpu_write_s2:
        vmov.f32        s2, r0
        bx              lr

        .global         r5_stl_fpu_write_s3
        .type           r5_stl_fpu_write_s3, %function
r5_stl_fpu_write_s3:
        vmov.f32        s3, r0
        bx              lr

        .global         r5_stl_fpu_write_s4
        .type           r5_stl_fpu_write_s4, %function
r5_stl_fpu_write_s4:
        vmov.f32        s4, r0
        bx              lr

        .global         r5_stl_fpu_write_s5
        .type           r5_stl_fpu_write_s5, %function
r5_stl_fpu_write_s5:
        vmov.f32        s5, r0
        bx              lr


        .global         r5_stl_fpu_write_s6
        .type           r5_stl_fpu_write_s6, %function
r5_stl_fpu_write_s6:
        vmov.f32        s6, r0
        bx              lr

        .global         r5_stl_fpu_write_s7
        .type           r5_stl_fpu_write_s7, %function
r5_stl_fpu_write_s7:
        vmov.f32        s7, r0
        bx              lr

        .global         r5_stl_fpu_write_s8
        .type           r5_stl_fpu_write_s8, %function
r5_stl_fpu_write_s8:
        vmov.f32        s8, r0
        bx              lr

        .global         r5_stl_fpu_write_s9
        .type           r5_stl_fpu_write_s9, %function
r5_stl_fpu_write_s9:
        vmov.f32        s9, r0
        bx              lr

        .global         r5_stl_fpu_write_s10
        .type           r5_stl_fpu_write_s10, %function
r5_stl_fpu_write_s10:
        vmov.f32        s10, r0
        bx              lr

        .global         r5_stl_fpu_write_s11
        .type           r5_stl_fpu_write_s11, %function
r5_stl_fpu_write_s11:
        vmov.f32        s11, r0
        bx              lr

        .global         r5_stl_fpu_write_s12
        .type           r5_stl_fpu_write_s12, %function
r5_stl_fpu_write_s12:
        vmov.f32        s12, r0
        bx              lr

        .global         r5_stl_fpu_write_s13
        .type           r5_stl_fpu_write_s13, %function
r5_stl_fpu_write_s13:
        vmov.f32        s13, r0
        bx              lr

        .global         r5_stl_fpu_write_s14
        .type           r5_stl_fpu_write_s14, %function
r5_stl_fpu_write_s14:
        vmov.f32        s14, r0
        bx              lr

        .global         r5_stl_fpu_write_s15
        .type           r5_stl_fpu_write_s15, %function
r5_stl_fpu_write_s15:
        vmov.f32        s15, r0
        bx              lr

        .global         r5_stl_fpu_write_s16
        .type           r5_stl_fpu_write_s16, %function
r5_stl_fpu_write_s16:
        vmov.f32        s16, r0
        bx              lr


        .global         r5_stl_fpu_write_s17
        .type           r5_stl_fpu_write_s17, %function
r5_stl_fpu_write_s17:
        vmov.f32        s17, r0
        bx              lr

        .global         r5_stl_fpu_write_s18
        .type           r5_stl_fpu_write_s18, %function
r5_stl_fpu_write_s18:
        vmov.f32        s18, r0
        bx              lr

        .global         r5_stl_fpu_write_s19
        .type           r5_stl_fpu_write_s19, %function
r5_stl_fpu_write_s19:
        vmov.f32        s19, r0
        bx              lr

        .global         r5_stl_fpu_write_s20
        .type           r5_stl_fpu_write_s20, %function
r5_stl_fpu_write_s20:
        vmov.f32        s20, r0
        bx              lr

        .global         r5_stl_fpu_write_s21
        .type           r5_stl_fpu_write_s21, %function
r5_stl_fpu_write_s21:
        vmov.f32        s21, r0
        bx              lr

        .global         r5_stl_fpu_write_s22
        .type           r5_stl_fpu_write_s22, %function
r5_stl_fpu_write_s22:
        vmov.f32        s22, r0
        bx              lr

        .global         r5_stl_fpu_write_s23
        .type           r5_stl_fpu_write_s23, %function
r5_stl_fpu_write_s23:
        vmov.f32        s23, r0
        bx              lr

        .global         r5_stl_fpu_write_s24
        .type           r5_stl_fpu_write_s24, %function
r5_stl_fpu_write_s24:
        vmov.f32        s24, r0
        bx              lr

        .global         r5_stl_fpu_write_s25
        .type           r5_stl_fpu_write_s25, %function
r5_stl_fpu_write_s25:
        vmov.f32        s25, r0
        bx              lr

        .global         r5_stl_fpu_write_s26
        .type           r5_stl_fpu_write_s26, %function
r5_stl_fpu_write_s26:
        vmov.f32        s26, r0
        bx              lr

        .global         r5_stl_fpu_write_s27
        .type           r5_stl_fpu_write_s27, %function
r5_stl_fpu_write_s27:
        vmov.f32        s27, r0
        bx              lr

        .global         r5_stl_fpu_write_s28
        .type           r5_stl_fpu_write_s28, %function
r5_stl_fpu_write_s28:
        vmov.f32        s28, r0
        bx              lr

        .global         r5_stl_fpu_write_s29
        .type           r5_stl_fpu_write_s29, %function
r5_stl_fpu_write_s29:
        vmov.f32        s29, r0
        bx              lr

        .global         r5_stl_fpu_write_s30
        .type           r5_stl_fpu_write_s30, %function
r5_stl_fpu_write_s30:
        vmov.f32        s30, r0
        bx              lr

        .global         r5_stl_fpu_write_s31
        .type           r5_stl_fpu_write_s31, %function
r5_stl_fpu_write_s31:
        vmov.f32        s31, r0
        bx              lr

        .global         r5_stl_fpu_read_actlr
        .type           r5_stl_fpu_read_actlr, %function
r5_stl_fpu_read_actlr:
        mrc             p15, 0, r0, c1, c0, 1
        bx              lr

        .global         r5_stl_fpu_write_actlr
        .type           r5_stl_fpu_write_actlr, %function
r5_stl_fpu_write_actlr:
        mcr             p15, 0, r0, c1, c0, 1
        bx              lr

        .global         r5_stl_fpu_read_actlr2
        .type           r5_stl_fpu_read_actlr2, %function
r5_stl_fpu_read_actlr2:
        mrc             p15, 0, r0, c15, c0, 0
        bx              lr

        .global         r5_stl_fpu_write_actlr2
        .type           r5_stl_fpu_write_actlr2, %function
r5_stl_fpu_write_actlr2:
        mcr             p15, 0, r0, c15, c0, 0
        bx              lr
        .end
