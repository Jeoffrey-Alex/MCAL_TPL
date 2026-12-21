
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



        #include        "r5_stl_fpu_macros.S"

        .syntax         unified


        .section        .text

        .global         r5_stl_fpu_diagnose_p004
        .type           r5_stl_fpu_diagnose_p004, %function

        .thumb
r5_stl_fpu_diagnose_p004:

        push            {r4-r12,lr}

        ldr             lr, =0xABCD0404

        mov             r11, 0
        mov             r12, 0

        ldr             r0, =ones
        ldr             r1, =ones
        ldr             r2, =ones

        vldr            s0,  [r0]
        vmov            s1,  s0
        vmov            s2,  s1
        vmov            s3,  s2
        vmov            s4,  s3
        vmov            s5,  s4
        vmov            s6,  s5
        vmov            s7,  s6
        vmov            s8,  s7
        vmov            s9,  s8
        vmov            s10, s9
        vmov            s11, s10
        vmov            s12, s11
        vmov            s13, s12
        vmov            s14, s13
        vmov            s15, s14
        vmov            s16, s15
        vmov            s17, s16
        vmov            s18, s17
        vmov            s19, s18
        vmov            s20, s19
        vmov            s21, s20
        vmov            s22, s21
        vmov            s23, s22
        vmov            s24, s23
        vmov            s25, s24
        vmov            s26, s25
        vmov            s27, s26
        vmov            s28, s27
        vmov            s29, s28
        vmov            s30, s29
        vmov            s31, s30

        vmov.f32        r0, s0
        vmov.f32        r1, s1
        vmov.f32        r2, s2
        vmov.f32        r3, s3
        vmov.f32        r4, s4
        vmov.f32        r5, s5
        vmov.f32        r6, s6
        vmov.f32        r7, s7
        vmov.f32        r8, s8
        vmov.f32        r9, s9
        vmov.f32        r10, s10
        vmov.f32        r11, s11
        eor             r12, r0
        eor             r12, r1
        eor             r12, r2
        eor             r12, r4
        eor             r12, r5
        eor             r12, r6
        eor             r12, r7
        eor             r12, r8
        eor             r12, r9
        eor             r12, r10
        eor             r12, r11
        ldr             r0, =ones
        ldr             r0, [r0]
        cmp             r0, r12
        it              ne
        addne           lr, #0x1
        vmov.f32        r0, s12
        vmov.f32        r1, s13
        vmov.f32        r2, s14
        vmov.f32        r3, s15
        vmov.f32        r4, s16
        vmov.f32        r5, s17
        vmov.f32        r6, s18
        vmov.f32        r7, s19
        vmov.f32        r8, s20
        vmov.f32        r9, s21
        vmov.f32        r10, s22
        vmov.f32        r11, s23
        mov             r12, #0
        eor             r12, r0
        eor             r12, r1
        eor             r12, r2
        eor             r12, r4
        eor             r12, r5
        eor             r12, r6
        eor             r12, r7
        eor             r12, r8
        eor             r12, r9
        eor             r12, r10
        eor             r12, r11
        ldr             r0, =ones
        ldr             r0, [r0]
        cmp             r0, r12
        it              ne
        addne           lr, #0x1
        vmov.f32        r0, s24
        vmov.f32        r1, s25
        vmov.f32        r2, s26
        vmov.f32        r3, s27
        vmov.f32        r4, s28
        vmov.f32        r5, s29
        vmov.f32        r6, s30
        vmov.f32        r7, s31
        eor             r12, r0
        eor             r12, r1
        eor             r12, r2
        eor             r12, r3
        eor             r12, r4
        eor             r12, r5
        eor             r12, r6
        eor             r12, r7
        ldr             r0, =ones
        ldr             r0, [r0]
        cmp             r0, r12
        it              ne
        addne           lr, #0x1
        ldr             r0, =zeroes
        vldr            s0,  [r0]
        vmov            s1,  s0
        vmov            s2,  s1
        vmov            s3,  s2
        vmov            s4,  s3
        vmov            s5,  s4
        vmov            s6,  s5
        vmov            s7,  s6
        vmov            s8,  s7
        vmov            s9,  s8
        vmov            s10, s9
        vmov            s11, s10
        vmov            s12, s11
        vmov            s13, s12
        vmov            s14, s13
        vmov            s15, s14
        vmov            s16, s15
        vmov            s17, s16
        vmov            s18, s17
        vmov            s19, s18
        vmov            s20, s19
        vmov            s21, s20
        vmov            s22, s21
        vmov            s23, s22
        vmov            s24, s23
        vmov            s25, s24
        vmov            s26, s25
        vmov            s27, s26
        vmov            s28, s27
        vmov            s29, s28
        vmov            s30, s29
        vmov            s31, s30

        vmov.f32        r0, s0
        vmov.f32        r1, s1
        vmov.f32        r2, s2
        vmov.f32        r3, s3
        vmov.f32        r4, s4
        vmov.f32        r5, s5
        vmov.f32        r6, s6
        vmov.f32        r7, s7
        vmov.f32        r8, s8
        vmov.f32        r9, s9
        vmov.f32        r10, s10
        vmov.f32        r11, s11
        eor             r12, r0
        eor             r12, r1
        eor             r12, r2
        eor             r12, r4
        eor             r12, r5
        eor             r12, r6
        eor             r12, r7
        eor             r12, r8
        eor             r12, r9
        eor             r12, r10
        eor             r12, r11
        ldr             r0, =ones
        ldr             r0, [r0]
        cmp             r0, r12
        it              ne
        addne           lr, #0x1
        vmov.f32        r0, s12
        vmov.f32        r1, s13
        vmov.f32        r2, s14
        vmov.f32        r3, s15
        vmov.f32        r4, s16
        vmov.f32        r5, s17
        vmov.f32        r6, s18
        vmov.f32        r7, s19
        vmov.f32        r8, s20
        vmov.f32        r9, s21
        vmov.f32        r10, s22
        vmov.f32        r11, s23
        eor             r12, r0
        eor             r12, r1
        eor             r12, r2
        eor             r12, r4
        eor             r12, r5
        eor             r12, r6
        eor             r12, r7
        eor             r12, r8
        eor             r12, r9
        eor             r12, r10
        eor             r12, r11
        ldr             r0, =ones
        ldr             r0, [r0]
        cmp             r0, r12
        it              ne
        addne           lr, #0x1
        vmov.f32        r0, s24
        vmov.f32        r1, s25
        vmov.f32        r2, s26
        vmov.f32        r3, s27
        vmov.f32        r4, s28
        vmov.f32        r5, s29
        vmov.f32        r6, s30
        vmov.f32        r7, s31
        eor             r12, r0
        eor             r12, r1
        eor             r12, r2
        eor             r12, r3
        eor             r12, r4
        eor             r12, r5
        eor             r12, r6
        eor             r12, r7
        ldr             r0, =ones
        ldr             r0, [r0]
        cmp             r0, r12
        it              ne
        addne           lr, #0x1

sig_check:
        ldr             r0, =r5_stl_fpu_signature_fpu_p004
        ldr             r0, [r0]
        cmp             r0, lr
        bne             stl_fail

stl_pass:
        mov             r0, #STL_OK
        pop             {r4-r12,pc}
stl_fail:
        mov             r0, #STL_FAIL
        pop             {r4-r12,pc}

        .balign         4
ones:
        .word           0xFFFFFFFF
zeroes:
        .word           0x00000000
        .end
