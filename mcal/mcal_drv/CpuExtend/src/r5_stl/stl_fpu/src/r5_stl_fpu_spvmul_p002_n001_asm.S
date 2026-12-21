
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

        .global         r5_stl_fpu_diagnose_p002
        .type           r5_stl_fpu_diagnose_p002, %function


        .thumb
r5_stl_fpu_diagnose_p002:

        push            {r4-r12,lr}
        ldr             lr, =0xABCD0202
        ldr             r0, =seed1
        ldr             r2, =operand_factor1
        ldr             r3, =operand_factor2

        vldr.f32        s0, [r0]
        vldr.f32        s1, [r0]
        vldr.f32        s2, [r2]
        vldr.f32        s4, [r3]

        movw            r10, #0

        movw            r6, #0

multiply_loop:
        adds            r10, #1
        vmul.f32        s3, s0, s1

        vmov            r5, s3

        vmul.f32        s0, s2, s0
        vmul.f32        s1, s4, s1

        eor             r6, r5
        ror             r6, r6, r10

        cmp             r10, #160
        bne             multiply_loop

        ldr             r9, =checksum
        ldr             r9, [r9]

        cmp             r6, r9
        it              ne
        addne           lr, #0x1
sig_check:
        ldr             r0, =r5_stl_fpu_signature_fpu_p002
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
checksum:
        .word           0x2C4C36EE

        .balign         4
        .ltorg
seed1:
        .word           0x3F8CCCCD
operand_factor1:
        .word           0x3FC00000
operand_factor2:
        .word           0x3F000000

        .end
