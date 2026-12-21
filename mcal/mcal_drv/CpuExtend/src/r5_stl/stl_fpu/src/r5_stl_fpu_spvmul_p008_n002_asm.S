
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

        .global         r5_stl_fpu_diagnose_p008
        .type           r5_stl_fpu_diagnose_p008, %function

        .thumb
r5_stl_fpu_diagnose_p008:

        push            {r4-r12,lr}
        ldr             lr, =0xABCD0808
        push            {r0}
        cmp             r0, #0
        beq             phase_1
        cmp             r0, #1
        beq             phase_2
        it              ne
        addne           lr, #0x1

phase_1:
        ldr             r0, =seed1
        ldr             r1, =seed2
        b               reg_load
phase_2:
        ldr             r0, =seed3
        ldr             r1, =seed4

reg_load:
        vldr.f32        s0, [r0]
        vldr.f32        s1, [r1]

        movw            r10, #0
        movw            r6, #0
multiply_loop:
        adds            r10, #1
        vmul.f32        s2, s0, s1

        vmov            r5, s2
        vmov            s1, s2
        eor             r6, r5
        ror             r6, r6, r10

        movt            r6, 0x3F70
        vmov            s0, r6

        cmp             r10, #100
        bne             multiply_loop

        pop             {r0}

        cmp             r0, #0
        beq             checksum
        cmp             r0, #1
        beq             checksum2
        add             lr, #0x1

checksum:
        ldr             r9, =l_checksum
        ldr             r9, [r9]

        cmp             r6, r9
        it              ne
        addne           lr, #0x1
        b               sig_check
checksum2:
        ldr             r9, =l_checksum_2
        ldr             r9, [r9]

        cmp             r6, r9
        it              ne
        addne           lr, #0x1

sig_check:
        ldr             r0, =r5_stl_fpu_signature_fpu_p008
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
l_checksum:
        .word           0x3F70B489
l_checksum_2:
        .word           0x3F705DD5

        .balign         4
        .ltorg
seed1:
        .word           0x3F6BAD74
seed2:
        .word           0x3F7BAD74

seed3:
        .word           0x3F70B439
seed4:
        .word           0x3AEB0F34

        .end
