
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
        .global         r5_stl_fpu_diagnose_p001
        .type           r5_stl_fpu_diagnose_p001, %function

        .thumb
r5_stl_fpu_diagnose_p001:

        push            {r4-r12,lr}

        ldr             lr, =0xABCD0101

        cmp             r0, #0
        beq             phase_1
        cmp             r0, #1
        beq             phase_2
        it              ne
        addne           lr, #0x1

phase_1:
        ldr             r4, =seed1
        ldr             r1, =seed2
        ldr             r2, =operand_factor1

        vldr.f32        s0, [r4]
        vldr.f32        s1, [r1]
        vldr.f32        s2, [r2]

        movw            r10, #0
        movw            r9, #0
        movw            r11, #0
        movw            r12, #0

div_sqrt_loop:

        adds            r10, #1

        vdiv.f32        s3, s0, s1
        vsqrt.f32       s4, s3

        vdiv.f32        s1, s1, s2
        vmov.f32        s0, s3

        vmov            r4, s3
        vmov            r1, s4

        eor             r1, r1, r4
        ror             r12, r1, r10

        cmp             r10, #60
        bne             div_sqrt_loop

        cmp             r0, #1
        beq             part_2_checksum

phase_1_checksum:
        ldr             r11, =iter1_checksum
        ldr             r11, [r11]

        cmp             r12, r11
        it              ne
        addne           lr, #0x1
        b               sig_check

phase_2:

        ldr             r4, =seed3
        ldr             r1, =seed2
        ldr             r2, =operand_factor2

        vldr.f32        s0, [r4]
        vldr.f32        s1, [r1]
        vldr.f32        s2, [r2]

        movw            r10, #0
        movw            r9, #1
        movw            r11, #0
        movw            r12, #0

        b               div_sqrt_loop

part_2_checksum:
        ldr             r11, =iter2_checksum
        ldr             r11, [r11]

        cmp             r12, r11
        it              ne
        addne           lr, #0x1

sig_check:
        ldr             r0, =r5_stl_fpu_signature_fpu_p001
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
iter1_checksum:
        .word           0xE6A701F1
iter2_checksum:
        .word           0x823370D3

        .balign         4
        .ltorg
seed1:
        .word           0x7F700000
seed2:
        .word           0x3FA00000
seed3:
        .word           0x002DB02A
operand_factor1:
        .word           0x3F68F5C3
operand_factor2:
        .word           0x3F8CCCCD

        .end
