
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

        .global         r5_stl_fpu_diagnose_p003
        .type           r5_stl_fpu_diagnose_p003, %function


        .thumb
r5_stl_fpu_diagnose_p003:

        push            {r4-r12,lr}

        ldr             lr, =0xABCD0303

        ldr             r0, =accumulate_seed1
        ldr             r1, =accumulate_seed2
        vldr.f32        s0, [r0]
        vldr.f32        s1, [r1]

        movw            r10, #0
        movw            r3, #0
        vmov            s2, r3
        vmov            s3, r3
        mov             r6, #0

multiply_loop:
        adds            r10, #1

mul_acc:
        vmla.f32        s2, s0, s1
mul_sub:
        vmls.f32        s3, s2, s1

hash:
        vmov            s1, s2

        vmov            r0, s2
        vmov            r5, s3
        eor             r6, r5
        eor             r6, r0
        ror             r6, r10

        cmp             r10, #67
        bne             multiply_loop

        ldr             r9, =checksum
        ldr             r9, [r9]

        cmp             r6, r9
        it              ne
        addne           lr, #0x1
sig_check:
        ldr             r0, =r5_stl_fpu_signature_fpu_p003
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
        .word           0xF538E646

        .balign         4
        .ltorg
accumulate_seed1:
        .word           0x3F8CCCCD
accumulate_seed2:
        .word           0x3C23D70A

        .end
