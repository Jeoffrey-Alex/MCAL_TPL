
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

        .global         r5_stl_fpu_diagnose_p012
        .type           r5_stl_fpu_diagnose_p012, %function


        .thumb
r5_stl_fpu_diagnose_p012:

        push            {r4-r12,lr}

        ldr             lr,=0xABCD1212

        push            {r0}
        cmp             r0, #0
        beq             iter1_setup
        cmp             r0, #1
        beq             iter2_setup
        it              ne
        addne           lr, #0x1

iter1_setup:
        ldr             r0, =seed1_lower
        ldr             r1, =seed1_upper
        ldr             r2, =seed2_lower
        ldr             r3, =seed2_upper
        b               reg_setup
iter2_setup:
        ldr             r0, =seed1_lower
        ldr             r1, =seed1_upper
        ldr             r2, =seed3_lower
        ldr             r3, =seed3_upper

reg_setup:
        vldr.f32        s0, [r0]
        vldr.f32        s1, [r1]
        vldr.f32        s2, [r2]
        vldr.f32        s3, [r3]

        movw            r10, #0
        vmov            s4, r10
        vmov            s5, r10
        vmov            s6, r10
        vmov            s7, r10
multiply_loop:
        adds            r10, #1

mul_acc:
        vmla.f64        d1, d0, d1
        vmls.f64        d2, d1, d0
vsub:
        vsub.f64        d3, d1, d2

hash:
        vmov            r0, r1, d1
        vmov            r2, r3, d2
        vmov            r4, r5, d3
        eor             r4, r5
        eor             r2, r3
        eor             r1, r0
        eor             r1, r2
        eor             r1, r4
        ror             r6, r1, r10

        cmp             r10, #50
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
        cmp             r6, r9
        it              ne
        addne           lr, #0x1
        b               sig_check

checksum2:
        ldr             r9, =sigcheck_2_checksum
        ldr             r9, [r9]
        cmp             r6, r9
        it              ne
        addne           lr, #0x1

sig_check:
        ldr             r0, =r5_stl_fpu_signature_fpu_p012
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
        .word           0xEE2E7E6C
sigcheck_2_checksum:
        .word           0xA68F6530

        .balign         4
        .ltorg
seed1_lower:
        .word           0x66666666
seed1_upper:
        .word           0x40590666
seed2_lower:
        .word           0x9999999A
seed2_upper:
        .word           0x3FB99999
seed3_lower:
        .word           0xB3646A5D
seed3_upper:
        .word           0x52748F9A

        .end
