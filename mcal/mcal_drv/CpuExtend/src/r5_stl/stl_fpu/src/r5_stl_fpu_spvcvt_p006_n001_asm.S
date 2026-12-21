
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

        .global         r5_stl_fpu_diagnose_p006
        .type           r5_stl_fpu_diagnose_p006, %function


        .thumb
r5_stl_fpu_diagnose_p006:

        push            {r4-r12,lr}

        ldr             lr, =0xABCD0606

        ldr             r0, =seed1
        ldr             r2, =seed2
        ldr             r1, =operand_factor1

        vldr.f32        s0, [r0]
        vldr.f32        s1, [r1]
        vldr.f32        s2, [r2]

        movw            r10, #0

        movw            r9, #0x0000
        movt            r9, #0x3000

        movw            r12, #0
        movw            r5, #0
        movw            r6, #0

        vmov            s3, r6
        vmov            s4, r6

convert_loop:
        adds            r10, #1

        vcvt.u32.f32    s3, s0
        vcvt.u32.f32    s5, s0
        vcvt.s32.f32    s4, s2
        vcvt.f32.u32    s6, s3

        vcmp.f32        s5, s3
        vmrs            r7, fpscr
        eor             r12, r7

        vmul.f32        s0, s1
        vmul.f32        s2, s1

        vmov.f32        r5, s3
        vmov.f32        r6, s4
        vmov.f32        r7, s6

        eor             r6, r7
        eor             r5, r6
        eor             r12, r5
        ror             r12, r12, r10

        cmp             r10, #75
        bne             convert_loop


checksum:
        ldr             r11, =checksum_data
        ldr             r11, [r11]

        cmp             r12, r11
        it              ne
        addne           lr, #0x1
fixed_conversions:
        ldr             r0, =fixed_seed1
        ldr             r1, =fixed_seed2

        vldr.f32        s0, [r0]
        vldr.f32        s1, [r1]

        vcvt.f32.u32    s2, s0, #5
        vcvt.f32.u32    s3, s1, #5

        vmov            r0, s2
        vmov            r1, s3

        eor             r0, r1
        movw            r2, #0xBB70
        movt            r2, #0x713D
        cmp             r0, r2
        it              ne
        addne           lr, #0x1
nan_arithmetic:
        ldr             r0, =nan
        vldr.f32        s0, [r0]
        vmul.f32        s1, s0, s2
        vdiv.f32        s1, s0, s1
        ldr             r0, =checksum_nan
        ldr             r0, [r0]
        vmov.f32        r1, s1
        cmp             r0, r1
        it              ne
        addne           lr, #0x1
sig_check:
        ldr             r0, =r5_stl_fpu_signature_fpu_p006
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
checksum_data:
        .word           0x8AB08664
checksum_nan:
        .word           0xFFC531EA

        .balign         4
        .ltorg
seed1:
        .word           0x4F7FFFFF
seed2:
        .word           0xCD4CCCCD
operand_factor1:
        .word           0x3F400000
fixed_seed1:
        .word           0x4048F5C3
fixed_seed2:
        .word           0x402EB852
nan:
        .word           0xFFC531EA
        .end
