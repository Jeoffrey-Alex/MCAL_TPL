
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




                .syntax             unified
                .section            .text, "ax", %progbits


#ifdef VFP_PRESENT
        .global         stl_system_read_fpscr
        .type           stl_system_read_fpscr, %function
stl_system_read_fpscr:
        vmrs                     r0, fpscr
        bx                       lr

        .global         stl_system_read_fpexc
        .type           stl_system_read_fpexc, %function
stl_system_read_fpexc:
        vmrs                    r0, fpexc
        bx                      lr

        .global         stl_system_write_fpscr
        .type           stl_system_write_fpscr, %function
stl_system_write_fpscr:
        vmsr                     fpscr, r0
        bx                       lr

        .global         stl_system_write_fpexc
        .type           stl_system_write_fpexc, %function
stl_system_write_fpexc:
        vmsr                    fpexc, r0
        bx                      lr

        .global         stl_system_read_cpacr
        .type           stl_system_read_cpacr, %function
stl_system_read_cpacr:
        mrc                     p15, 0, r0, c1, c0, 2
        bx                      lr

        .global         stl_system_write_cpacr
        .type           stl_system_write_cpacr, %function
stl_system_write_cpacr:
        mcr                     p15, 0, r0, c1, c0, 2
        bx                      lr

        .global         stl_system_read_fpu_s0
        .type           stl_system_read_fpu_s0, %function
stl_system_read_fpu_s0:
        vmov.f32                 r0, s0
        bx                       lr

        .global         stl_system_read_fpu_s1
        .type           stl_system_read_fpu_s1, %function
stl_system_read_fpu_s1:
        vmov                     r0, s1
        bx                       lr

        .global         stl_system_read_fpu_s2
        .type           stl_system_read_fpu_s2, %function
stl_system_read_fpu_s2:
        vmov.f32                 r0, s2
        bx                       lr

        .global         stl_system_read_fpu_s3
        .type           stl_system_read_fpu_s3, %function
stl_system_read_fpu_s3:
        vmov.f32                 r0, s3
        bx                       lr

        .global         stl_system_read_fpu_s4
        .type           stl_system_read_fpu_s4, %function
stl_system_read_fpu_s4:
        vmov.f32                 r0, s4
        bx                       lr

        .global         stl_system_read_fpu_s5
        .type           stl_system_read_fpu_s5, %function
stl_system_read_fpu_s5:
        vmov.f32                 r0, s5
        bx                       lr

        .global         stl_system_read_fpu_s6
        .type           stl_system_read_fpu_s6, %function
stl_system_read_fpu_s6:
        vmov                     r0, s6
        bx                       lr

        .global         stl_system_read_fpu_s7
        .type           stl_system_read_fpu_s7, %function
stl_system_read_fpu_s7:
        vmov.f32                 r0, s7
        bx                       lr

        .global         stl_system_read_fpu_s8
        .type           stl_system_read_fpu_s8, %function
stl_system_read_fpu_s8:
        vmov.f32                 r0, s8
        bx                       lr

        .global         stl_system_read_fpu_s9
        .type           stl_system_read_fpu_s9, %function
stl_system_read_fpu_s9:
        vmov.f32                 r0, s9
        bx                       lr

        .global         stl_system_read_fpu_s10
        .type           stl_system_read_fpu_s10, %function
stl_system_read_fpu_s10:
        vmov.f32                 r0, s10
        bx                       lr

        .global         stl_system_read_fpu_s11
        .type           stl_system_read_fpu_s11, %function
stl_system_read_fpu_s11:
        vmov                     r0, s11
        bx                       lr

        .global         stl_system_read_fpu_s12
        .type           stl_system_read_fpu_s12, %function
stl_system_read_fpu_s12:
        vmov.f32                 r0, s12
        bx                       lr

        .global         stl_system_read_fpu_s13
        .type           stl_system_read_fpu_s13, %function
stl_system_read_fpu_s13:
        vmov.f32                 r0, s13
        bx                       lr

        .global         stl_system_read_fpu_s14
        .type           stl_system_read_fpu_s14, %function
stl_system_read_fpu_s14:
        vmov.f32                 r0, s14
        bx                       lr

        .global         stl_system_read_fpu_s15
        .type           stl_system_read_fpu_s15, %function
stl_system_read_fpu_s15:
        vmov.f32                 r0, s15
        bx                       lr

        .global         stl_system_read_fpu_s16
        .type           stl_system_read_fpu_s16, %function
stl_system_read_fpu_s16:
        vmov                     r0, s16
        bx                       lr

        .global         stl_system_read_fpu_s17
        .type           stl_system_read_fpu_s17, %function
stl_system_read_fpu_s17:
        vmov.f32                 r0, s17
        bx                       lr

        .global         stl_system_read_fpu_s18
        .type           stl_system_read_fpu_s18, %function
stl_system_read_fpu_s18:
        vmov.f32                 r0, s18
        bx                       lr

        .global         stl_system_read_fpu_s19
        .type           stl_system_read_fpu_s19, %function
stl_system_read_fpu_s19:
        vmov.f32                 r0, s19
        bx                       lr


        .global         stl_system_read_fpu_s20
        .type           stl_system_read_fpu_s20, %function
stl_system_read_fpu_s20:
        vmov.f32                 r0, s20
        bx                       lr

        .global         stl_system_read_fpu_s21
        .type           stl_system_read_fpu_s21, %function
stl_system_read_fpu_s21:
        vmov                     r0, s21
        bx                       lr

        .global         stl_system_read_fpu_s22
        .type           stl_system_read_fpu_s22, %function
stl_system_read_fpu_s22:
        vmov.f32                 r0, s22
        bx                       lr

        .global         stl_system_read_fpu_s23
        .type           stl_system_read_fpu_s23, %function
stl_system_read_fpu_s23:
        vmov.f32                 r0, s23
        bx                       lr

        .global         stl_system_read_fpu_s24
        .type           stl_system_read_fpu_s24, %function
stl_system_read_fpu_s24:
        vmov.f32                 r0, s24
        bx                       lr

        .global         stl_system_read_fpu_s25
        .type           stl_system_read_fpu_s25, %function
stl_system_read_fpu_s25:
        vmov.f32                 r0, s25
        bx                       lr

        .global         stl_system_read_fpu_s26
        .type           stl_system_read_fpu_s26, %function
stl_system_read_fpu_s26:
        vmov                     r0, s26
        bx                       lr
        .global         stl_system_read_fpu_s27
        .type           stl_system_read_fpu_s27, %function
stl_system_read_fpu_s27:
        vmov.f32                 r0, s27
        bx                       lr
        .global         stl_system_read_fpu_s28
        .type           stl_system_read_fpu_s28, %function
stl_system_read_fpu_s28:
        vmov.f32                 r0, s28
        bx                       lr

        .global         stl_system_read_fpu_s29
        .type           stl_system_read_fpu_s29, %function
stl_system_read_fpu_s29:
        vmov.f32                 r0, s29
        bx                       lr

        .global         stl_system_read_fpu_s30
        .type           stl_system_read_fpu_s30, %function
stl_system_read_fpu_s30:
        vmov.f32                 r0, s30
        bx                       lr

        .global         stl_system_read_fpu_s31
        .type           stl_system_read_fpu_s31, %function
stl_system_read_fpu_s31:
        vmov.f32                 r0, s31
        bx                       lr

        .global         stl_system_write_fpu_s0
        .type           stl_system_write_fpu_s0, %function
stl_system_write_fpu_s0:
        vmov.f32                 s0, r0
        bx                       lr

        .global         stl_system_write_fpu_s1
        .type           stl_system_write_fpu_s1, %function
stl_system_write_fpu_s1:
        vmov                     s1, r0
        bx                       lr

        .global         stl_system_write_fpu_s2
        .type           stl_system_write_fpu_s2, %function
stl_system_write_fpu_s2:
        vmov.f32                 s2, r0
        bx                       lr

        .global         stl_system_write_fpu_s3
        .type           stl_system_write_fpu_s3, %function
stl_system_write_fpu_s3:
        vmov.f32                 s3, r0
        bx                       lr

        .global         stl_system_write_fpu_s4
        .type           stl_system_write_fpu_s4, %function
stl_system_write_fpu_s4:
        vmov.f32                 s4, r0
        bx                       lr
        .global         stl_system_write_fpu_s5
        .type           stl_system_write_fpu_s5, %function
stl_system_write_fpu_s5:
        vmov.f32                 s5, r0
        bx                       lr


        .global         stl_system_write_fpu_s6
        .type           stl_system_write_fpu_s6, %function
stl_system_write_fpu_s6:
        vmov.f32                 s6, r0
        bx                       lr

        .global         stl_system_write_fpu_s7
        .type           stl_system_write_fpu_s7, %function
stl_system_write_fpu_s7:
        vmov.f32                 s7, r0
        bx                       lr

        .global         stl_system_write_fpu_s8
        .type           stl_system_write_fpu_s8, %function
stl_system_write_fpu_s8:
        vmov.f32                 s8, r0
        bx                       lr

        .global         stl_system_write_fpu_s9
        .type           stl_system_write_fpu_s9, %function
stl_system_write_fpu_s9:
        vmov.f32                 s9, r0
        bx                       lr

        .global         stl_system_write_fpu_s10
        .type           stl_system_write_fpu_s10, %function
stl_system_write_fpu_s10:
        vmov.f32                 s10, r0
        bx                       lr

        .global         stl_system_write_fpu_s11
        .type           stl_system_write_fpu_s11, %function
stl_system_write_fpu_s11:
        vmov.f32                 s11, r0
        bx                       lr

        .global         stl_system_write_fpu_s12
        .type           stl_system_write_fpu_s12, %function
stl_system_write_fpu_s12:
        vmov.f32                 s12, r0
        bx                       lr

        .global         stl_system_write_fpu_s13
        .type           stl_system_write_fpu_s13, %function
stl_system_write_fpu_s13:
        vmov.f32                 s13, r0
        bx                       lr

        .global         stl_system_write_fpu_s14
        .type           stl_system_write_fpu_s14, %function
stl_system_write_fpu_s14:
        vmov.f32                 s14, r0
        bx                       lr

        .global         stl_system_write_fpu_s15
        .type           stl_system_write_fpu_s15, %function
stl_system_write_fpu_s15:
        vmov.f32                 s15, r0
        bx                       lr

        .global         stl_system_write_fpu_s16
        .type           stl_system_write_fpu_s16, %function
stl_system_write_fpu_s16:
        vmov.f32                 s16, r0
        bx                       lr


        .global         stl_system_write_fpu_s17
        .type           stl_system_write_fpu_s17, %function
stl_system_write_fpu_s17:
        vmov.f32                 s17, r0
        bx                       lr

        .global         stl_system_write_fpu_s18
        .type           stl_system_write_fpu_s18, %function
stl_system_write_fpu_s18:
        vmov.f32                 s18, r0
        bx                       lr

        .global         stl_system_write_fpu_s19
        .type           stl_system_write_fpu_s19, %function
stl_system_write_fpu_s19:
        vmov.f32                 s19, r0
        bx                       lr

        .global         stl_system_write_fpu_s20
        .type           stl_system_write_fpu_s20, %function
stl_system_write_fpu_s20:
        vmov.f32                 s20, r0
        bx                       lr

        .global         stl_system_write_fpu_s21
        .type           stl_system_write_fpu_s21, %function
stl_system_write_fpu_s21:
        vmov.f32                 s21, r0
        bx                       lr

        .global         stl_system_write_fpu_s22
        .type           stl_system_write_fpu_s22, %function
stl_system_write_fpu_s22:
        vmov.f32                 s22, r0
        bx                       lr

        .global         stl_system_write_fpu_s23
        .type           stl_system_write_fpu_s23, %function
stl_system_write_fpu_s23:
        vmov.f32                 s23, r0
        bx                       lr

        .global         stl_system_write_fpu_s24
        .type           stl_system_write_fpu_s24, %function
stl_system_write_fpu_s24:
        vmov.f32                 s24, r0
        bx                       lr

        .global         stl_system_write_fpu_s25
        .type           stl_system_write_fpu_s25, %function
stl_system_write_fpu_s25:
        vmov.f32                 s25, r0
        bx                       lr

        .global         stl_system_write_fpu_s26
        .type           stl_system_write_fpu_s26, %function
stl_system_write_fpu_s26:
        vmov.f32                 s26, r0
        bx                       lr

        .global         stl_system_write_fpu_s27
        .type           stl_system_write_fpu_s27, %function
stl_system_write_fpu_s27:
        vmov.f32                 s27, r0
        bx                       lr

        .global         stl_system_write_fpu_s28
        .type           stl_system_write_fpu_s28, %function
stl_system_write_fpu_s28:
        vmov.f32                 s28, r0
        bx                       lr

        .global         stl_system_write_fpu_s29
        .type           stl_system_write_fpu_s29, %function
stl_system_write_fpu_s29:
        vmov.f32        s29, r0
        bx              lr

        .global         stl_system_write_fpu_s30
        .type           stl_system_write_fpu_s30, %function
stl_system_write_fpu_s30:
        vmov.f32        s30, r0
        bx              lr

        .global         stl_system_write_fpu_s31
        .type           stl_system_write_fpu_s31, %function
stl_system_write_fpu_s31:
        vmov.f32        s31, r0
        bx              lr
#endif

        .global         stl_system_read_SCTLR
        .type           stl_system_read_SCTLR, %function
stl_system_read_SCTLR:
        mrc             p15, 0, r0, c1, c0, 0
        bx              lr

        .global         stl_system_read_ACTLR
        .type           stl_system_read_ACTLR, %function
stl_system_read_ACTLR:
        mrc             p15, 0, r0, c1, c0, 1
        bx              lr

        .global         stl_system_read_SACTLR
        .type           stl_system_read_SACTLR, %function
stl_system_read_SACTLR:
        mrc             p15, 0, r0, c15, c0, 0
        bx              lr

        .global         stl_system_write_SCTLR
        .type           stl_system_write_SCTLR, %function
stl_system_write_SCTLR:
        mcr             p15, 0, r0, c1, c0, 0
        bx              lr


        .global         stl_system_write_ACTLR
        .type           stl_system_write_ACTLR, %function
stl_system_write_ACTLR:
        mcr             p15, 0, r0, c1, c0, 1
        bx              lr

        .global         stl_system_write_SACTLR
        .type           stl_system_write_SACTLR, %function
stl_system_write_SACTLR:
        mcr             p15, 0, r0, c15, c0, 0
        bx              lr


        .global         stl_system_invl_dcache
        .type           stl_system_invl_dcache, %function
stl_system_invl_dcache:
        mcr             p15, 0, r0, c15, c5, 0
        bx              lr

        .global         stl_system_invl_icache
        .type           stl_system_invl_icache, %function
stl_system_invl_icache:
        mcr             p15, 0, r0, c7, c5, 0
        bx              lr

        .end
