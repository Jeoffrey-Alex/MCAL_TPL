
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




        #include        "r5_stl_dpu_macros.S"

        .syntax         unified

        .global         r5_stl_dpu_diagnose_p006
        .type           r5_stl_dpu_diagnose_p006, %function


        .thumb
r5_stl_dpu_diagnose_p006:

        push            {r4-r12,lr}

        ldr             r10, =0xABCD0606

        cmp             r0, #0x0
        beq             iter0_xtract_test
        cmp             r0, #0x1
        beq             iter1_bfx_test
        add             r10, #0x1

iter0_xtract_test:
        movs            r11, 0
        movs            r12, 0

        movw            r9,  #0x0
        movw            r0, #0xABCD
        movt            r0, #0xCDEF
        movw            r1, #0xDBCA
        movt            r1, #0x0EDB

        isb
l_xtract_loop_DI:
        adds            r9, r9, #0x1
        sxtab           r2, r0, r1
        sxtab           r3, r0, r1
        sxtab           r4, r0, r1, ror #8
        sxtab           r5, r0, r1, ror #8
        sxtab           r6, r0, r1, ror #16
        sxtab           r7, r0, r1, ror #16
        eors            r11, r11, r2
        eors            r12, r12, r3
        sxtab           r2, r0, r1, ror #24
        sxtab           r3, r0, r1, ror #24
        eors            r11, r11, r4
        eors            r12, r12, r5
        sxtab16         r4, r0, r1
        sxtab16         r5, r0, r1
        eors            r11, r11, r6
        eors            r12, r12, r7
        sxtab16         r6, r0, r1, ror #8
        sxtab16         r7, r0, r1, ror #8
        eors            r11, r11, r2
        eors            r12, r12, r3
        sxtab16         r2, r0, r1, ror #16
        sxtab16         r3, r0, r1, ror #16
        eors            r11, r11, r4
        eors            r12, r12, r5
        sxtab16         r4, r0, r1, ror #24
        sxtab16         r5, r0, r1, ror #24
        eors            r11, r11, r6
        eors            r12, r12, r7
        sxtah           r6, r0, r1
        sxtah           r7, r0, r1
        eors            r11, r11, r2
        eors            r12, r12, r3
        sxtah           r2, r0, r1, ror #8
        sxtah           r3, r0, r1, ror #8
        eors            r11, r11, r4
        eors            r12, r12, r5
        sxtah           r4, r0, r1, ror #16
        sxtah           r5, r0, r1, ror #16
        eors            r11, r11, r6
        eors            r12, r12, r7
        sxtah           r6, r0, r1, ror #24
        sxtah           r7, r0, r1, ror #24
        eors            r11, r11, r2
        eors            r12, r12, r3
        sxtb            r2, r0
        sxtb            r3, r0
        eors            r11, r11, r4
        eors            r12, r12, r5
        sxtb            r4, r0, ror #8
        sxtb            r5, r0, ror #8
        eors            r11, r11, r6
        eors            r12, r12, r7
        sxtb            r6, r0, ror #16
        sxtb            r7, r0, ror #16
        eors            r11, r11, r2
        eors            r12, r12, r3
        sxtb            r2, r0, ror #24
        sxtb            r3, r0, ror #24
        eors            r11, r11, r4
        eors            r12, r12, r5
        sxtb16          r4, r0
        sxtb16          r5, r0
        eors            r11, r11, r6
        eors            r12, r12, r7
        sxth            r6, r0
        sxth            r7, r0
        eors            r11, r11, r2
        eors            r12, r12, r3
        uxtab           r2, r0, r1
        uxtab           r3, r0, r1
        eors            r11, r11, r4
        eors            r12, r12, r5
l_xtract_mid_DI:
        uxtab           r4, r0, r1, ror #8
        uxtab           r5, r0, r1, ror #8
        eors            r11, r11, r6
        eors            r12, r12, r7
        uxtab           r6, r0, r1, ror #16
        uxtab           r7, r0, r1, ror #16
        eors            r11, r11, r2
        eors            r12, r12, r3
        uxtab           r2, r0, r1, ror #24
        uxtab           r3, r0, r1, ror #24
        eors            r11, r11, r4
        eors            r12, r12, r5
        uxtab16         r4, r0, r1
        uxtab16         r5, r0, r1
        eors            r11, r11, r6
        eors            r12, r12, r7
        uxtab16         r6, r0, r1, ror #8
        uxtab16         r7, r0, r1, ror #8
        eors            r11, r11, r2
        eors            r12, r12, r3
        uxtab16         r2, r0, r1, ror #16
        uxtab16         r3, r0, r1, ror #16
        eors            r11, r11, r4
        eors            r12, r12, r5
        uxtab16         r4, r0, r1, ror #24
        uxtab16         r5, r0, r1, ror #24
        eors            r11, r11, r6
        eors            r12, r12, r7
        uxtah           r6, r0, r1
        uxtah           r7, r0, r1
        eors            r11, r11, r2
        eors            r12, r12, r3
        uxtah           r2, r0, r1, ror #8
        uxtah           r3, r0, r1, ror #8
        eors            r11, r11, r4
        eors            r12, r12, r5
        uxtah           r4, r0, r1, ror #16
        uxtah           r5, r0, r1, ror #16
        eors            r11, r11, r6
        eors            r12, r12, r7
        uxtah           r6, r0, r1, ror #24
        uxtah           r7, r0, r1, ror #24
        eors            r11, r11, r2
        eors            r12, r12, r3
        uxtb            r2, r0
        uxtb            r3, r0
        eors            r11, r11, r4
        eors            r12, r12, r5
        uxtb            r4, r0, ror #8
        uxtb            r5, r0, ror #8
        eors            r11, r11, r6
        eors            r12, r12, r7
        uxtb            r6, r0, ror #16
        uxtb            r7, r0, ror #16
        eors            r11, r11, r2
        eors            r12, r12, r3
        uxtb            r2, r0, ror #24
        uxtb            r3, r0, ror #24
        eors            r11, r11, r4
        eors            r12, r12, r5
        uxtb16          r4, r0
        uxtb16          r5, r0
        eors            r11, r11, r6
        eors            r12, r12, r7
        uxth            r6, r0
        uxth            r7, r0
        eors            r11, r11, r2
        eors            r12, r12, r3
        eors            r11, r11, r4
        eors            r12, r12, r5
l_xtract_end_DI:
        eors            r11, r11, r6
        eors            r12, r12, r7
        mov             r0, r11
        mov             r1, r12

        cmp             r9, #0xA
        bne             l_xtract_loop_DI

        movw            r0, 0x0000
        movt            r0, 0x0420
        cmp             r0, r11
        it              ne
        addne           r10, #0x1
        cmp             r0, r12
        it              ne
        addne           r10, #0x1

        b               test_done

iter1_bfx_test:
        ldr             r0, =0x04200000
        mov             r1, r0
        mov             r2, 0x4
        mov             r3, 0x4
        ldr             r4, =0x00200000
        mov             r5, r4
        mov             r6, 0x0
        mov             r7, 0x0
        mov             r8, 0x0
        mov             r9, 0x0
        mov             r11, r0
        mov             r12, r0

        movw            r9,  #0x0

        mov             r0, r11
        mov             r1, r12

l_bfx_loop_DI:
        adds            r9, r9, #0x1
        sbfx            r1, r0, #0, #1
        sbfx            r2, r0, #0, #1
        sbfx            r3, r0, #1, #1
        sbfx            r4, r0, #1, #1
        sbfx            r5, r0, #2, #1
        sbfx            r6, r0, #2, #1
        sbfx            r7, r0, #3, #1
        sbfx            r8, r0, #3, #1
        eors            r11, r11, r1
        eors            r12, r12, r2
        sbfx            r1, r0, #4, #1
        sbfx            r2, r0, #4, #1
        eors            r11, r11, r3
        eors            r12, r12, r4
        sbfx            r3, r0, #5, #1
        sbfx            r4, r0, #5, #1
        eors            r11, r11, r5
        eors            r12, r12, r6
        sbfx            r5, r0, #6, #1
        sbfx            r6, r0, #6, #1
        eors            r11, r11, r7
        eors            r12, r12, r8
        sbfx            r7, r0, #7, #1
        sbfx            r8, r0, #7, #1
        eors            r11, r11, r1
        eors            r12, r12, r2
        sbfx            r1, r0, #8, #1
        sbfx            r2, r0, #8, #1
        eors            r11, r11, r3
        eors            r12, r12, r4
        sbfx            r3, r0, #9, #1
        sbfx            r4, r0, #9, #1
        eors            r11, r11, r5
        eors            r12, r12, r6
        sbfx            r5, r0, #10, #1
        sbfx            r6, r0, #10, #1
        eors            r11, r11, r7
        eors            r12, r12, r8
        sbfx            r7, r0, #11, #1
        sbfx            r8, r0, #11, #1
        eors            r11, r11, r1
        eors            r12, r12, r2
        sbfx            r1, r0, #12, #1
        sbfx            r2, r0, #12, #1
        eors            r11, r11, r3
        eors            r12, r12, r4
        sbfx            r3, r0, #13, #1
        sbfx            r4, r0, #13, #1
        eors            r11, r11, r5
        eors            r12, r12, r6
        sbfx            r5, r0, #14, #1
        sbfx            r6, r0, #14, #1
        eors            r11, r11, r7
        eors            r12, r12, r8
        sbfx            r7, r0, #15, #1
        sbfx            r8, r0, #15, #1
        eors            r11, r11, r1
        eors            r12, r12, r2
        sbfx            r1, r0, #16, #1
        sbfx            r2, r0, #16, #1
        eors            r11, r11, r3
        eors            r12, r12, r4
        sbfx            r3, r0, #17, #1
        sbfx            r4, r0, #17, #1
        eors            r11, r11, r5
        eors            r12, r12, r6
        sbfx            r5, r0, #18, #1
        sbfx            r6, r0, #18, #1
        eors            r11, r11, r7
        eors            r12, r12, r8
        sbfx            r7, r0, #19, #1
        sbfx            r8, r0, #19, #1
        eors            r11, r11, r1
        eors            r12, r12, r2
        sbfx            r1, r0, #20, #1
        sbfx            r2, r0, #20, #1
        eors            r11, r11, r3
        eors            r12, r12, r4
        sbfx            r3, r0, #21, #1
        sbfx            r4, r0, #21, #1
        eors            r11, r11, r5
        eors            r12, r12, r6
        sbfx            r5, r0, #22, #1
        sbfx            r6, r0, #22, #1
        eors            r11, r11, r7
        eors            r12, r12, r8
        sbfx            r7, r0, #23, #1
        sbfx            r8, r0, #23, #1
        eors            r11, r11, r1
        eors            r12, r12, r2
        sbfx            r1, r0, #24, #1
        sbfx            r2, r0, #24, #1
        eors            r11, r11, r3
        eors            r12, r12, r4
        sbfx            r3, r0, #25, #1
        sbfx            r4, r0, #25, #1
        eors            r11, r11, r5
        eors            r12, r12, r6
        sbfx            r5, r0, #26, #1
        sbfx            r6, r0, #26, #1
        eors            r11, r11, r7
        eors            r12, r12, r8
        sbfx            r7, r0, #27, #1
        sbfx            r8, r0, #27, #1
        eors            r11, r11, r1
        eors            r12, r12, r2
        sbfx            r1, r0, #28, #1
        sbfx            r2, r0, #28, #1
        eors            r11, r11, r3
        eors            r12, r12, r4
        sbfx            r3, r0, #29, #1
        sbfx            r4, r0, #29, #1
        eors            r11, r11, r5
        eors            r12, r12, r6
        sbfx            r5, r0, #30, #1
        sbfx            r6, r0, #30, #1
        eors            r11, r11, r7
        eors            r12, r12, r8
        sbfx            r7, r0, #31, #1
        sbfx            r8, r0, #31, #1
        eors            r11, r11, r1
        eors            r12, r12, r2
        ubfx            r1, r0, #0, #2
        ubfx            r2, r0, #0, #2
        eors            r11, r11, r3
        eors            r12, r12, r4
        ubfx            r3, r0, #1, #3
        ubfx            r4, r0, #1, #3
l_bfx_mid_DI:
        eors            r11, r11, r5
        eors            r12, r12, r6
        ubfx            r5, r0, #2, #5
        ubfx            r6, r0, #2, #5
        eors            r11, r11, r7
        eors            r12, r12, r8
        ubfx            r7, r0, #3, #7
        ubfx            r8, r0, #3, #7
        eors            r11, r11, r1
        eors            r12, r12, r2
        ubfx            r1, r0, #4, #8
        ubfx            r2, r0, #4, #8
        eors            r11, r11, r3
        eors            r12, r12, r4
        ubfx            r3, r0, #5, #9
        ubfx            r4, r0, #5, #9
        eors            r11, r11, r5
        eors            r12, r12, r6
        ubfx            r5, r0, #6, #11
        ubfx            r6, r0, #6, #11
        eors            r11, r11, r7
        eors            r12, r12, r8
        ubfx            r7, r0, #7, #13
        ubfx            r8, r0, #7, #13
        eors            r11, r11, r1
        eors            r12, r12, r2
        ubfx            r1, r0, #8, #15
        ubfx            r2, r0, #8, #15
        eors            r11, r11, r3
        eors            r12, r12, r4
        ubfx            r3, r0, #9, #16
        ubfx            r4, r0, #9, #16
        eors            r11, r11, r5
        eors            r12, r12, r6
        ubfx            r5, r0, #10, #17
        ubfx            r6, r0, #10, #17
        eors            r11, r11, r7
        eors            r12, r12, r8
        ubfx            r7, r0, #11, #19
        ubfx            r8, r0, #11, #19
        eors            r11, r11, r1
        eors            r12, r12, r2
        ubfx            r1, r0, #12, #20
        ubfx            r2, r0, #12, #20
        eors            r11, r11, r3
        eors            r12, r12, r4
        ubfx            r3, r0, #13, #18
        ubfx            r4, r0, #13, #18
        eors            r11, r11, r5
        eors            r12, r12, r6
        ubfx            r5, r0, #14, #17
        ubfx            r6, r0, #14, #17
        eors            r11, r11, r7
        eors            r12, r12, r8
        ubfx            r7, r0, #15, #14
        ubfx            r8, r0, #15, #14
        eors            r11, r11, r1
        eors            r12, r12, r2
        ubfx            r1, r0, #16, #14
        ubfx            r2, r0, #16, #14
        eors            r11, r11, r3
        eors            r12, r12, r4
        ubfx            r3, r0, #17, #13
        ubfx            r4, r0, #17, #13
        eors            r11, r11, r5
        eors            r12, r12, r6
        ubfx            r5, r0, #18, #12
        ubfx            r6, r0, #18, #12
        eors            r11, r11, r7
        eors            r12, r12, r8
        ubfx            r7, r0, #19, #12
        ubfx            r8, r0, #19, #12
        eors            r11, r11, r1
        eors            r12, r12, r2
        ubfx            r1, r0, #20, #11
        ubfx            r2, r0, #20, #11
        eors            r11, r11, r3
        eors            r12, r12, r4
        ubfx            r3, r0, #21, #11
        ubfx            r4, r0, #21, #11
        eors            r11, r11, r5
        eors            r12, r12, r6
        ubfx            r5, r0, #22, #10
        ubfx            r6, r0, #22, #10
        eors            r11, r11, r7
        eors            r12, r12, r8
        ubfx            r7, r0, #23, #9
        ubfx            r8, r0, #23, #9
        eors            r11, r11, r1
        eors            r12, r12, r2
        ubfx            r1, r0, #24, #8
        ubfx            r2, r0, #24, #8
        eors            r11, r11, r3
        eors            r12, r12, r4
        ubfx            r3, r0, #25, #7
        ubfx            r4, r0, #25, #7
        eors            r11, r11, r5
        eors            r12, r12, r6
        ubfx            r5, r0, #26, #6
        ubfx            r6, r0, #26, #6
        eors            r11, r11, r7
        eors            r12, r12, r8
        ubfx            r7, r0, #27, #5
        ubfx            r8, r0, #27, #5
        eors            r11, r11, r1
        eors            r12, r12, r2
        ubfx            r1, r0, #28, #4
        ubfx            r2, r0, #28, #4
        eors            r11, r11, r3
        eors            r12, r12, r4
        ubfx            r3, r0, #29, #3
        ubfx            r4, r0, #29, #3
        eors            r11, r11, r5
        eors            r12, r12, r6
        ubfx            r5, r0, #30, #2
        ubfx            r6, r0, #30, #2
        eors            r11, r11, r7
        eors            r12, r12, r8
        ubfx            r7, r0, #31, #1
        ubfx            r8, r0, #31, #1
        eors            r11, r11, r1
        eors            r12, r12, r2
        eors            r11, r11, r3
        eors            r12, r12, r4
        eors            r11, r11, r5
        eors            r12, r12, r6
l_bfx_end_DI:
        eors            r11, r11, r7
        eors            r12, r12, r8
        mov             r0, r11
        mov             r1, r12

        cmp             r9, #0x3
        bne             l_bfx_loop_DI


        movw            r0, 0x4180
        movt            r0, 0xFBD5
        cmp             r0, r11
        it              ne
        addne           r10, #0x1
        cmp             r0, r12
        it              ne
        addne           r10, #0x1


        mov             r0, 0
        mov             r1, 0x0001
        movt            r1, 0xFFFF

        movw            r9, #0x5555
        movt            r9, #0x5555
        movw            r8, #0xAAAA
        movt            r8, #0xAAAA

        lsl             r8, r9, #1

        isb
        ssax            r2, r0, r0
        sel             r3, r9, r8
        sel             r4, r8, r9

        ssax            r5, r0, r0
        sel             r6, r9, r8
        sel             r7, r8, r9

        eors            r11, r11, r2
        eors            r12, r12, r3
        eors            r11, r11, r4
        eors            r12, r12, r5
        eors            r11, r11, r6
        eors            r12, r12, r7

        isb
        ssax            r2, r0, r1
        sel             r3, r9, r8
        sel             r4, r8, r9
        ssax            r5, r0, r1
        sel             r6, r9, r8
        sel             r7, r8, r9

        eors            r11, r11, r2
        eors            r12, r12, r3
        eors            r11, r11, r4
        eors            r12, r12, r5
        eors            r11, r11, r6
        eors            r12, r12, r7


        movw            r1, 0xBE7F
        movt            r1, 0x042A
        cmp             r1, r11
        it              ne
        addne           r10, #0x1
        cmp             r1, r12
        it              ne
        addne           r10, #0x1


        movw            r8, #0xA
        movw            r9,  #0x0

        movw            r0, #0xBCEA
        movt            r0, #0xFEDE


l_shift_loop:
        adds            r9, r9, #0x1
        and             r1, r1, #0x1F

        asr             r2, r0, r1
l_shift_begin_DI:
        lsr             r3, r0, r1
        eors            r11, r11, r2
        lsl             r4, r0, r1
        eors            r11, r11, r3
        ror             r5, r0, r1
        eors            r11, r11, r4
l_shift_mid_DI:
        eors            r11, r11, r5
        asr             r2, r0, r1
        eors            r12, r12, r2
        lsr             r3, r0, r1
        eors            r12, r12, r3
        lsl             r4, r0, r1
l_shift_end_DI:
        eors            r12, r12, r4
        ror             r5, r0, r1
        eors            r12, r12, r5

        mov             r1, r12

        cmp             r9, r8
        bne             l_shift_loop

        movw            r0, 0xDC15
        movt            r0, 0x7B73
        movw            r1, 0xDC15
        movt            r1, 0x7B73
        cmp             r0, r11
        it              ne
        addne           r10, #0x1
        cmp             r1, r12
        it              ne
        addne           r10, #0x1


        movw            r8, #0xA
        movw            r9,  #0x0

l_lu_loop:
        mov.w           r0, 0xFF000000
        adds            r0, r0, r0, rrx
        nop.w
        adds            r9, r9, #0x1

l_lu_begin_DI:
        adc             r0, r0, #1
        adc             r1, r1, #1
        and             r2, r0, r1
        and             r3, r0, r1
        adc             r0, r0, #2
        adc             r1, r1, #2
        bic             r4, r0, r1
        bic             r5, r0, r1
        sbc             r0, r0, #3
        sbc             r1, r1, #3
        eor             r6, r0, r1
        eor             r7, r0, r1
        eors            r11, r11, r2
        eors            r12, r12, r3
        sbc             r0, r0, #4
        sbc             r1, r1, #4
        mvn             r2, r0
        mvn             r3, r0
        eors            r11, r11, r4
        eors            r12, r12, r5
        adc             r0, r0, #5
        adc             r1, r1, #5
        orr             r4, r0, r1
        orr             r5, r0, r1
        eors            r11, r11, r6
        eors            r12, r12, r7
        eors            r11, r11, r2
        eors            r12, r12, r3
        eors            r11, r11, r4
        eors            r12, r12, r5

l_lu_mid_DI:
        and             r2, r0, r1
        and             r3, r0, r1
        bic             r4, r0, r1
        bic             r5, r0, r1
        eor             r6, r0, r1
        eor             r7, r0, r1
        eors            r11, r11, r2
        eors            r12, r12, r3
        mvn             r2, r0
        mvn             r3, r0
        eors            r11, r11, r4
        eors            r12, r12, r5
        orr             r4, r0, r1
        orr             r5, r0, r1
        eors            r11, r11, r6
        eors            r12, r12, r7
        eors            r11, r11, r2
        eors            r12, r12, r3
        eors            r11, r11, r4
        eors            r12, r12, r5

        mov             r0, r11
        mov             r1, r12

        cmp             r9, r8
        bne             l_lu_loop


        movw            r0, 0xDC17
        movt            r0, 0x7B73
        movw            r1, 0xDC17
        movt            r1, 0x7B73
        cmp             r0, r11
        it              ne
        addne           r10, #0x1
        cmp             r1, r12
        it              ne
        addne           r10, #0x1

test_done:
        ldr             r1, =signature_p006
        ldr             r1, [r1]
        cmp             r10, r1
        bne             stl_fail

        mov             r0, #STL_OK
        b               stl_done

stl_fail:
        mov             r0, #STL_FAIL

stl_done:
        pop             {r4-r12,pc}

        .end
