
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

        #define         FPSCR_DNM_MASK        ((0x1 << 27) | (0x1 << 26) | (0x1 << 19) | (0x1 << 14) | (0x1 << 13) | (0x1 << 6) | (0x1 << 5))

        .section        .text
        .global         r5_stl_fpu_diagnose_p009
        .type           r5_stl_fpu_diagnose_p009, %function

        .arm
r5_stl_fpu_diagnose_p009:

        push            {r4-r12,lr}
        ldr             r5, =0xABCD0909

        ldr             r0, =0x00000000
        ldr             r1, =0xFFFFFFFF

        ldr             r4, =FPSCR_DNM_MASK
        mvn             r8, r4

        vmrs            r7, fpscr
        and             r7, r4
        orr             r6, r7, r8
        vmsr            fpscr, r6

        vmrs            r2, fpscr
        bic             r2, r4
        ldr             r3, =0xF3F7009F
        cmp             r2, r3
        addne           r5, #0x1

        vmrs            r7, fpscr
        and             r7, r4
        vmsr            fpscr, r7

        vmrs            r2, fpscr
        bic             r2, r4
        cmp             r2, #0x0
        addne           r5, #0x1

        vmrs            r4, fpexc

        vmsr            fpexc, r1
        vmrs            r2, fpexc
        ldr             r3, =0x60000000
        cmp             r2, r3
        addne           r5, #0x1

        vmsr            fpexc, r0
        vmrs            r2, fpexc
        cmp             r2, r0
        addne           r5, #0x1

        vmsr            fpexc, r4


        vmrs            r2, fpsid
        ldr             r3, =0x41023154

        mov             r4, #0xF
        bic             r2, r4
        bic             r3, r4

        cmp             r2, r3
        addne           r5, #0x1



        vmrs            r2, mvfr0
        ldr             r3, =0x10110221

        mov             r4, #0xF00
        bic             r2, r4
        bic             r3, r4

        cmp             r2, r3
        addne           r5, #0x1


        vmrs            r2, mvfr1
        ldr             r3, =0x11
        cmp             r2, r3
        addne           r5, #0x1


        ldr             r6, =r5_stl_fpu_signature_fpu_p009
        ldr             r6, [r6]
        cmp             r5, r6
        bne             stl_fail

stl_pass:
        mov             r0, #STL_OK
        pop             {r4-r12,pc}
stl_fail:
        mov             r0, #STL_FAIL
        pop             {r4-r12,pc}

        .end
