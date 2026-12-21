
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

        .global         r5_stl_fpu_diagnose_p011
        .type           r5_stl_fpu_diagnose_p011, %function

        .thumb
r5_stl_fpu_diagnose_p011:

        push            {r4-r12,lr}

        ldr             lr, =0xABCD1111
        push            {r0}
        cmp             r0, #0
        beq             iter1_setup
        cmp             r0, #1
        beq             iter2_setup
        it              ne
        addne           lr, #0x1

iter1_setup:
        ldr             r0, =seed_lower
        ldr             r1, =seed_upper
        vldr.f32        s0, [r0]
        vldr.f32        s1, [r1]
        vldr.f32        s2, [r0]
        vldr.f32        s3, [r1]
        b               reg_setup

iter2_setup:
        ldr             r0, =seed2_lower
        ldr             r1, =seed2_upper
        vldr.f32        s0, [r0]
        vldr.f32        s1, [r1]

        ldr             r0, =seed3_lower
        ldr             r1, =seed3_upper
        vldr.f32        s2, [r0]
        vldr.f32        s3, [r1]

reg_setup:
        ldr             r2, =operand_factor1_lower
        ldr             r3, =operand_factor1_upper

        ldr             r4, =operand_factor2_lower
        ldr             r5, =operand_factor2_upper

        vldr.f32        s4, [r2]
        vldr.f32        s5, [r3]
        vldr.f32        s6, [r4]
        vldr.f32        s7, [r5]

        movw            r10, #0

multiply_loop:
        adds            r10, #1

        vmul.f64        d4, d0, d1

        vmov            r0, r1, d4

        vmul.f64        d0, d0, d2
        vmul.f64        d1, d1, d3

        eor             r1, r0
        ror             r1, r1, r10

        cmp             r10, #100
        bne             multiply_loop

        pop             {r0}

        cmp             r0, #0
        beq             checksum
        cmp             r0, #1
        beq             checksum2
        add             lr, #0x1

checksum:
        ldr             r9, =sigcheck_1_checksum
        ldr             r9, [r9]
        cmp             r1, r9
        it              ne
        addne           lr, #0x1
        b               sig_check

checksum2:
        ldr             r9, =sigcheck_2_checksum
        ldr             r9, [r9]
        cmp             r1, r9
        it              ne
        addne           lr, #0x1

sig_check:
        ldr             r0, =r5_stl_fpu_signature_fpu_p011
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
        .word           0xD37550DF
sigcheck_2_checksum:
        .word           0x433E6623

        .balign         4
        .ltorg
seed_upper:
        .word           0x3FF19999
seed_lower:
        .word           0x3F8CCCCD
seed2_upper:
        .word           0x5522C9DD
seed2_lower:
        .word           0x2A267EB6
seed3_lower:
        .word           0x7E82549B
seed3_upper:
        .word           0x2A3ACDDC

operand_factor1_lower:
        .word           0X47AE147B
operand_factor1_upper:
        .word           0x4024FAE1
operand_factor2_lower:
        .word           0x70A3D70A
operand_factor2_upper:
        .word           0x3FB70A3D

        .end
