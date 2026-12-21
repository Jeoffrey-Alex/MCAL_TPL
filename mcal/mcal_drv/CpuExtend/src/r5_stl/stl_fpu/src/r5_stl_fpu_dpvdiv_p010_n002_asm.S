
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
        .global         r5_stl_fpu_diagnose_p010
        .type           r5_stl_fpu_diagnose_p010, %function

        .thumb
r5_stl_fpu_diagnose_p010:

        push            {r4-r12,lr}
        ldr             lr,=0xABCD1010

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
        ldr             r4, =opfactor_lower
        ldr             r5, =opfactor_upper
        b               reg_setup
iter2_setup:
        ldr             r0, =seed3_lower
        ldr             r1, =seed3_upper
        ldr             r2, =seed4_lower
        ldr             r3, =seed4_upper
        ldr             r4, =opfactor_lower
        ldr             r5, =opfactor_upper
reg_setup:
        vldr.f32        s0, [r0]
        vldr.f32        s1, [r1]
        vldr.f32        s2, [r2]
        vldr.f32        s3, [r3]
        vldr.f32        s4, [r4]
        vldr.f32        s5, [r5]

        movw            r0, #0
        movw            r1, #0
        vmov            d5, r0, r1

        movw            r10, #0
        movw            r9, #0
        movw            r11, #0
        movw            r12, #0

div_sqrt_loop:
        adds            r10, #1

        vdiv.f64        d3, d0, d1
        vsqrt.f64       d4, d3

        vdiv.f64        d1, d1, d2
        vadd.f64        d0, d3, d5

        vmov            r0, r1, d3
        vmov            r2, r3, d4

        eor             r0, r1
        eor             r2, r3
        eor             r0, r2, r0
        ror             r12, r0, r10

        cmp             r10, #13
        bne             div_sqrt_loop

        pop             {r0}

        cmp             r0, #0
        beq             checksum
        cmp             r0, #1
        beq             checksum2
        add             lr, #0x1

checksum:
        ldr             r11, =sigcheck_1_checksum
        ldr             r11, [r11]

        cmp             r12, r11
        it              ne
        addne           lr, #0x1

        b               sig_check

checksum2:
        ldr             r11, =sigcheck_2_checksum
        ldr             r11, [r11]

        cmp             r12, r11
        it              ne
        addne           lr, #0x1

sig_check:
        ldr             r1, =r5_stl_fpu_signature_fpu_p010
        ldr             r1, [r1]
        cmp             r1, lr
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
        .word           0xF7695AD0
sigcheck_2_checksum:
        .word           0xF3D1CC6A

        .balign         4
        .ltorg
seed1_upper:
        .word           0x73F3BAFF
seed1_lower:
        .word           0x0E38DAC8
seed2_upper:
        .word           0x4024FAE1
seed2_lower:
        .word           0x47AE147B
seed3_upper:
        .word           0x5F75B522
seed3_lower:
        .word           0xE7BACE1F
seed4_upper:
        .word           0x436850E7
seed4_lower:
        .word           0xA146E270

opfactor_upper:
        .word           0x3FA91687
opfactor_lower:
        .word           0x2B020C4A
        .end
