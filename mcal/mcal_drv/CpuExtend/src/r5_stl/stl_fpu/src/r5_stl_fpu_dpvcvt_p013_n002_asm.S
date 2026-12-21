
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

        .global         r5_stl_fpu_diagnose_p013
        .type           r5_stl_fpu_diagnose_p013, %function

        .thumb
r5_stl_fpu_diagnose_p013:

        push            {r4-r12,lr}

        ldr             lr, =0xABCD1313

        push            {r0}
        cmp             r0, #0
        beq             iter1_setup
        cmp             r0, #1
        beq             iter2_setup

        it              ne
        addne           lr, #0x1
        pop             {r0}

iter1_setup:
        ldr             r2, =factor_lower
        ldr             r3, =factor_upper
        vldr.f32        s0, [r2]
        vldr.f32        s1, [r3]
        vldr.f32        s4, [r2]
        vldr.f32        s5, [r3]
        b               reg_setup

iter2_setup:
        ldr             r2, =seed2_lower
        ldr             r3, =seed2_upper
        vldr.f32        s0, [r2]
        vldr.f32        s1, [r3]
        ldr             r2, =factor_lower
        ldr             r3, =factor_upper
        vldr.f32        s4, [r2]
        vldr.f32        s5, [r3]

reg_setup:
        movw            r10, #0

        movw            r12, #0
        movw            r5, #0
        movw            r6, #0
        movw            r8, #0
        movw            r9, #0

convert_loop:
        adds            r10, #1

        vcvt.f32.f64    s6, d0
        vcvt.f64.f32    d1, s6
        vcvt.s32.f64    s7, d1
        vcvt.f64.u32    d4, s7

        vmov.f64        d5, d1
        vcvt.u32.f64    d5, d5, #16


        vcmp.f64        d0, d1
        vmrs            r7, fpscr
        asr             r7, r7, #4
        eor             r12, r7

        vdiv.f64        d0, d2

        vmov.f32        r0, s6
        vmov.f64        r1, r3, d1
        vmov.f64        r2, r4, d5
        vmov.f32        r5, s7
        vmov.f64        r6, r7, d4

        eor             r6, r7
        eor             r8, r6
        eor             r8, r5

        eor             r2, r1
        eor             r3, r4
        eor             r2, r3
        eor             r0, r2
        ror             r12, r0, r10

        cmp             r10, #25
        bne             convert_loop

        pop             {r0}

        cmp             r0, #0
        beq             checksum1
        cmp             r0, #1
        beq             checksum2
        add             lr, #0x1

checksum1:
        ldr             r11, =sigcheck_1_checksum
        ldr             r11, [r11]
        cmp             r12, r11
        it              ne
        addne           lr, #0x1

        ldr             r11, =sigcheck_2_checksum
        ldr             r11, [r11]

        cmp             r8, r11
        it              ne
        addne           lr, #0x1

        b               sig_check

checksum2:

        ldr             r11, =sigcheck_3_checksum
        ldr             r11, [r11]

        cmp             r12, r11
        it              ne
        addne           lr, #0x1

        ldr             r11, =sigcheck_4_checksum
        ldr             r11, [r11]

        cmp             r8, r11
        it              ne
        addne           lr, #0x1

sig_check:
        ldr             r0, =r5_stl_fpu_signature_fpu_p013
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
        .ltorg
sigcheck_1_checksum:
        .word           0x1AF98BB4
sigcheck_2_checksum:
        .word           0x00C812F4
sigcheck_3_checksum:
        .word           0x42961F38
sigcheck_4_checksum:
        .word           0x37BD8F14

        .balign         4
        .ltorg
factor_lower:
        .word           0xCCCCCCCD
factor_upper:
        .word           0x3FE4CCCC
seed2_lower:
        .word           0x86C90E7C
seed2_upper:
        .word           0x40E737F6
        .end
