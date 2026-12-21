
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

        .global         r5_stl_fpu_diagnose_p005
        .type           r5_stl_fpu_diagnose_p005, %function


        .thumb
r5_stl_fpu_diagnose_p005:

        push            {r4-r12,lr}



        ldr             r1, =0xABCD0505
        push            {r0-r1}
        mov             r11, 0
        mov             r12, 0

        ldr             r1,  =l_data
        ldr             r10, =DATA_LEN

        ldr             r0, [r1]
        ldr             r2, [r1, #4]!
        ldr             r3, [r1, #4]!
        ldr             r4, [r1, #4]!
        ldr             r5, [r1, #4]!
        ldr             r6, [r1, #4]!
        ldr             r7, [r1, #4]!
        ldr             r8, [r1, #4]!
        pop             {r0,r1}
        cmp             r0, #0x0
        push            {r0,r1}
        beq             iter1_loop
        bne             iter2_loop

iter1_loop:

        bl              l_init
        bl              l_test_even_DI
        bl              l_checksum

        subs            r10, r10, #1
        bne             iter1_loop
        b               iter1_checksum

iter2_loop:
        bl              l_init
        bl              l_test_odd_DI
        bl              l_checksum

        subs            r10, r10, #1
        bne             iter2_loop
        b               iter2_checksum


iter1_checksum:
        ldr             r0, =checksum_iter1
        ldr             r1, [r0, #4]
        ldr             r0, [r0]

        pop             {r2,lr}

        cmp             r0, r11
        it              ne
        addne           lr, #0x1
        cmp             r1, r12
        it              ne
        addne           lr, #0x1
        b               sig_check

iter2_checksum:
        ldr             r0, =checksum_iter2
        ldr             r1, [r0, #4]
        ldr             r0, [r0]

        pop             {r2,lr}

        cmp             r0, r11
        it              ne
        addne           lr, #0x1
        cmp             r1, r12
        it              ne
        addne           lr, #0x1

sig_check:
        ldr             r0, =r5_stl_fpu_signature_fpu_p005
        ldr             r0, [r0]
        cmp             r0, lr
        bne             stl_fail

stl_pass:
        mov             r0, #STL_OK
        pop             {r4-r12,pc}
stl_fail:
        mov             r0, #STL_FAIL
        pop             {r4-r12,pc}



        .type           l_init, %function
l_init:
        vmov            d0,  r0, r3
        vmov            d1,  r7, r2
        vmov            d2,  r6, r3
        vmov            d3,  r5, r4
        vmov            d4,  r3, r5
        vmov            d5,  r0, r6
        vmov            d6,  r3, r0
        vmov            d7,  r3, r2
        vmov            d8,  r2, r7
        vmov            d9,  r3, r8
        vmov            d10, r4, r7
        vmov            d11, r5, r6
        vmov            d12, r7, r5
        vmov            d13, r3, r2
        vmov            d14, r4, r3
        vmov            d15, r5, r8

        bx              lr


        .type           l_test_even_DI, %function
        .balign         4
l_test_even_DI:
        vadd.f32        s0,  s0,  s0
        vadd.f32        s5,  s5,  s5
        vadd.f32        s2,  s2,  s2
        vadd.f32        s7,  s7,  s7
        vadd.f32        s4,  s4,  s4
        vadd.f32        s9,  s9,  s9
        vadd.f32        s6,  s6,  s6
        vadd.f32        s11, s11, s11
        vadd.f32        s8,  s8,  s8
        vadd.f32        s13, s13, s13
        vadd.f32        s10, s10, s10
        vadd.f32        s15, s15, s15
        vadd.f32        s12, s12, s12
        vadd.f32        s17, s17, s17
        vadd.f32        s14, s14, s14
        vadd.f32        s19, s19, s19
        vadd.f32        s16, s16, s16
        vadd.f32        s21, s21, s21
        vadd.f32        s18, s18, s18
        vadd.f32        s23, s23, s23
        vadd.f32        s20, s20, s20
        vadd.f32        s25, s25, s25
        vadd.f32        s22, s22, s22
        vadd.f32        s27, s27, s27
        vadd.f32        s24, s24, s24
        vadd.f32        s29, s29, s29
        vadd.f32        s26, s26, s26
        vadd.f32        s31, s31, s31
        vadd.f32        s28, s28, s28
        vadd.f32        s1,  s1,  s1
l_test_even_end_DI:
        vadd.f32        s30, s30, s30
        vadd.f32        s3,  s3,  s3

        bx              lr

        .type           l_test_odd_DI, %function
        .balign         4
l_test_odd_DI:
        vsub.f32        s1,  s1,  s3
        vsub.f32        s4,  s4,  s2
        vsub.f32        s3,  s3,  s5
        vsub.f32        s6,  s6,  s8
        vsub.f32        s5,  s5,  s7
        vsub.f32        s8,  s8,  s10
        vsub.f32        s7,  s7,  s9
        vsub.f32        s10, s10, s8
        vsub.f32        s9,  s9,  s7
        vsub.f32        s12, s12, s14
        vsub.f32        s11, s11, s13
        vsub.f32        s14, s14, s16
        vsub.f32        s13, s13, s15
        vsub.f32        s16, s16, s18
        vsub.f32        s15, s15, s13
        vsub.f32        s18, s18, s16
        vsub.f32        s17, s17, s19
        vsub.f32        s20, s20, s22
        vsub.f32        s19, s19, s21
        vsub.f32        s22, s22, s24
        vsub.f32        s21, s21, s19
        vsub.f32        s24, s24, s26
        vsub.f32        s23, s23, s25
        vsub.f32        s26, s26, s28
        vsub.f32        s25, s25, s23
        vsub.f32        s28, s28, s30
        vsub.f32        s27, s27, s29
        vsub.f32        s30, s30, s28
        vsub.f32        s29, s29, s29
        vsub.f32        s0,  s0,  s2
l_test_odd_end_DI:
        vsub.f32        s31, s31, s29
        vsub.f32        s2,  s2,  s4

        bx              lr

        .type           l_checksum_inner_DI, %function
        .balign         4
l_checksum_inner_DI:
        eors            r11, r11, r2, ror #1
        eors            r12, r12, r3, ror #3
        eors            r11, r11, r4, ror #5
        eors            r12, r12, r5, ror #7
        eors            r11, r11, r6, ror #9
        eors            r12, r12, r7, ror #11
        eors            r11, r11, r8, ror #13
        eors            r12, r12, r9, ror #15

        bx              lr
        .type           l_checksum, %function
l_checksum:
        push            {lr}
        vmov            r2, r3, d0
        vmov            r4, r5, d1
        vmov            r6, r7, d2
        vmov            r8, r9, d3
        bl              l_checksum_inner_DI

        vmov            r2, r3, d4
        vmov            r4, r5, d5
        vmov            r6, r7, d6
        vmov            r8, r9, d7
        bl              l_checksum_inner_DI

        vmov            r2, r3, d8
        vmov            r4, r5, d9
        vmov            r6, r7, d10
        vmov            r8, r9, d11
        bl              l_checksum_inner_DI

        vmov            r2, r3, d12
        vmov            r4, r5, d13
        vmov            r6, r7, d14
        vmov            r8, r9, d15
        bl              l_checksum_inner_DI

        pop             {pc}

        .balign         4
        .equ            DATA_LEN, 3

        .balign         4
l_data:
        .word           0x40490FEA
        .word           0x400FD2B6
        .word           0x36D79FFC
        .word           0x2B108A8C
        .word           0x40A7AD08
        .word           0xBF5852F7
        .word           0x52F7BF58
        .word           0xAD0840A7
        .word           0xBF1D39AF

        .balign         4
checksum_iter1:
        .word           0x9BB29AC1
        .word           0x2E5F455D
checksum_iter2:
        .word           0x0CD272B2
        .word           0xB92DA0B1

        .end
