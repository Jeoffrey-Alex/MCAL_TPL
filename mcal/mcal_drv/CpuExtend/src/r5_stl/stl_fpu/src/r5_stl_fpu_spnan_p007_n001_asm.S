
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

        .global         r5_stl_fpu_diagnose_p007
        .type           r5_stl_fpu_diagnose_p007, %function


        .thumb
r5_stl_fpu_diagnose_p007:

        push            {r4-r12,lr}

        ldr             lr, =0xABCD0707
        push            {lr}
        movw            r12, #0

        ldr             r0, =seed1
        ldr             r3, =seed2
        ldr             r1, =operand_factor1

        vldr.f32        s0, [r0]
        vldr.f32        s1, [r1]

        vmul.f32        s2, s0, s1
        vdiv.f32        s3, s0, s2

        bl              hash_function

        vldr.f32        s0, [r3]

        vmul.f32        s2, s0, s1
        vdiv.f32        s3, s0, s2

        bl              hash_function

        ldr             r0, =seed3

        vldr.f32        s0, [r0]
        vldr.f32        s1, [r1]

        vmul.f32        s2, s0, s1
        vdiv.f32        s3, s2, s0

        bl              hash_function

        ldr             r0, =seed4

        vldr.f32        s0, [r0]

        vmul.f32        s2, s0, s1
        vdiv.f32        s3, s2, s0

        bl              hash_function

        ldr             r11, =l_checksum_data
        ldr             r11, [r11]

        pop             {lr}
        cmp             r11, r12
        it              ne
        addne           lr, #0x1

sig_check:
        ldr             r0, =r5_stl_fpu_signature_fpu_p007
        ldr             r0, [r0]
        cmp             r0, lr
        bne             stl_fail

stl_pass:
        mov             r0, #STL_OK
        pop             {r4-r12,pc}
stl_fail:
        mov             r0, #STL_FAIL
        pop             {r4-r12,pc}

        .type           hash_function, %function
hash_function:
        vmov            r5, s2
        vmov            r4, s3

        eor             r5, r4
        eor             r12, r5
        ror             r12, r12, r10
        bx              lr

        .balign         4
        .ltorg
l_checksum_data:
        .word           0x00000000

        .balign         4
        .ltorg
seed1:
        .word           0x7FD55555
seed2:
        .word           0x7FDAAAAA
seed3:
        .word           0x7F555555
seed4:
        .word           0x7FAAAAAA
operand_factor1:
        .word           0x3FC00000
operand_factor2:
        .word           0x3F000000

        .end
