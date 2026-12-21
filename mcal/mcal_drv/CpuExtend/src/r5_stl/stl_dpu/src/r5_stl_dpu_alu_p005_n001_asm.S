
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

        .global         r5_stl_dpu_diagnose_p005
        .type           r5_stl_dpu_diagnose_p005, %function


        .thumb
r5_stl_dpu_diagnose_p005:

        push            {r4-r12,lr}

        movs            r11, 0
        movs            r12, 0

        ldr             r10, =0xABCD0505

        movw            r9,  #0x0

        movw            r0, #0xABCD
        movt            r0, #0xCDEF
        movw            r1, #0xDBCA
        movt            r1, #0x0EDB



l_sat_loop:
        adds            r9, r9, #0x1
l_sat_begin_DI:
        ssat16          r1, #1, r0
        ssat16          r2, #1, r0
        ssat16          r3, #2, r0
        ssat16          r4, #2, r0
        ssat16          r5, #3, r0
        ssat16          r6, #3, r0
        ssat16          r7, #4, r0
        ssat16          r8, #4, r0
        eors            r11, r11, r1, ror #1
        eors            r12, r12, r2, ror #1
        ssat16          r1, #5, r0
        ssat16          r2, #5, r0
        eors            r11, r11, r3, ror #2
        eors            r12, r12, r4, ror #2
        ssat16          r3, #6, r0
        ssat16          r4, #6, r0
        eors            r11, r11, r5, ror #3
        eors            r12, r12, r6, ror #3
        ssat16          r5, #7, r0
        ssat16          r6, #7, r0
        eors            r11, r11, r7, ror #4
        eors            r12, r12, r8, ror #4
        ssat16          r7, #8, r0
        ssat16          r8, #8, r0
        eors            r11, r11, r1, ror #5
        eors            r12, r12, r2, ror #5
        ssat16          r1, #9, r0
        ssat16          r2, #9, r0
        eors            r11, r11, r3, ror #6
        eors            r12, r12, r4, ror #6
        ssat16          r3, #10, r0
        ssat16          r4, #10, r0
        eors            r11, r11, r5, ror #7
        eors            r12, r12, r6, ror #7
        ssat16          r5, #11, r0
        ssat16          r6, #11, r0
        eors            r11, r11, r7, ror #8
        eors            r12, r12, r8, ror #8
        ssat16          r7, #12, r0
        ssat16          r8, #12, r0
        eors            r11, r11, r1, ror #1
        eors            r12, r12, r2, ror #1
        ssat16          r1, #13, r0
        ssat16          r2, #13, r0
        eors            r11, r11, r3, ror #2
        eors            r12, r12, r4, ror #2
        ssat16          r3, #14, r0
        ssat16          r4, #14, r0
        eors            r11, r11, r5, ror #3
        eors            r12, r12, r6, ror #3
        ssat16          r5, #15, r0
        ssat16          r6, #15, r0
        eors            r11, r11, r7, ror #4
        eors            r12, r12, r8, ror #4
        ssat16          r7, #16, r0
        ssat16          r8, #16, r0
        eors            r11, r11, r1, ror #5
        eors            r12, r12, r2, ror #5
        ssat            r1, #17, r0
        ssat            r2, #17, r0
        eors            r11, r11, r3, ror #6
        eors            r12, r12, r4, ror #6
        ssat            r3, #18, r0
        ssat            r4, #18, r0
        eors            r11, r11, r5, ror #7
        eors            r12, r12, r6, ror #7
        ssat            r5, #19, r0
        ssat            r6, #19, r0
        eors            r11, r11, r7, ror #8
        eors            r12, r12, r8, ror #8
        ssat            r7, #20, r0
        ssat            r8, #20, r0
        eors            r11, r11, r1, ror #1
        eors            r12, r12, r2, ror #1
        ssat            r1, #21, r0
        ssat            r2, #21, r0
        eors            r11, r11, r3, ror #2
        eors            r12, r12, r4, ror #2
        ssat            r3, #22, r0
        ssat            r4, #22, r0
        eors            r11, r11, r5, ror #3
        eors            r12, r12, r6, ror #3
        ssat            r5, #23, r0
        ssat            r6, #23, r0
        eors            r11, r11, r7, ror #4
        eors            r12, r12, r8, ror #4
        ssat            r7, #24, r0
        ssat            r8, #24, r0
        eors            r11, r11, r1, ror #5
        eors            r12, r12, r2, ror #5
        ssat            r1, #25, r0
        ssat            r2, #25, r0
        eors            r11, r11, r3, ror #6
        eors            r12, r12, r4, ror #6
        ssat            r3, #26, r0
        ssat            r4, #26, r0
        eors            r11, r11, r5, ror #7
        eors            r12, r12, r6, ror #7
        ssat            r5, #27, r0
        ssat            r6, #27, r0
        eors            r11, r11, r7, ror #8
        eors            r12, r12, r8, ror #8
        ssat            r7, #28, r0
        ssat            r8, #28, r0
        eors            r11, r11, r1
        eors            r12, r12, r2
        ssat            r1, #29, r0
        ssat            r2, #29, r0
        eors            r11, r11, r3
        eors            r12, r12, r4
        ssat            r3, #30, r0
        ssat            r4, #30, r0
        eors            r11, r11, r5
        eors            r12, r12, r6
        ssat            r5, #31, r0
        ssat            r6, #31, r0
        eors            r11, r11, r7
        eors            r12, r12, r8
        ssat            r7, #32, r0
        ssat            r8, #32, r0
        eors            r11, r11, r1
        eors            r12, r12, r2
        usat16          r1, #0, r0
        usat16          r2, #0, r0
        eors            r11, r11, r3
        eors            r12, r12, r4
        usat16          r3, #1, r0
        usat16          r4, #1, r0
l_sat_mid_DI:
        eors            r11, r11, r5, ror #1
        eors            r12, r12, r6, ror #1
        usat16          r5, #2, r0
        usat16          r6, #2, r0
        eors            r11, r11, r7, ror #2
        eors            r12, r12, r8, ror #2
        usat16          r7, #3, r0
        usat16          r8, #3, r0
        eors            r11, r11, r1, ror #3
        eors            r12, r12, r2, ror #3
        usat16          r1, #4, r0
        usat16          r2, #4, r0
        eors            r11, r11, r3, ror #4
        eors            r12, r12, r4, ror #4
        usat16          r3, #5, r0
        usat16          r4, #5, r0
        eors            r11, r11, r5, ror #5
        eors            r12, r12, r6, ror #5
        usat16          r5, #6, r0
        usat16          r6, #6, r0
        eors            r11, r11, r7, ror #6
        eors            r12, r12, r8, ror #6
        usat16          r7, #7, r0
        usat16          r8, #7, r0
        eors            r11, r11, r1, ror #7
        eors            r12, r12, r2, ror #7
        usat16          r1, #8, r0
        usat16          r2, #8, r0
        eors            r11, r11, r3, ror #8
        eors            r12, r12, r4, ror #8
        usat16          r3, #9, r0
        usat16          r4, #9, r0
        eors            r11, r11, r5, ror #1
        eors            r12, r12, r6, ror #1
        usat16          r5, #10, r0
        usat16          r6, #10, r0
        eors            r11, r11, r7, ror #2
        eors            r12, r12, r8, ror #2
        usat16          r7, #11, r0
        usat16          r8, #11, r0
        eors            r11, r11, r1, ror #3
        eors            r12, r12, r2, ror #3
        usat16          r1, #12, r0
        usat16          r2, #12, r0
        eors            r11, r11, r3, ror #4
        eors            r12, r12, r4, ror #4
        usat16          r3, #13, r0
        usat16          r4, #13, r0
        eors            r11, r11, r5, ror #5
        eors            r12, r12, r6, ror #5
        usat16          r5, #14, r0
        usat16          r6, #14, r0
        eors            r11, r11, r7, ror #6
        eors            r12, r12, r8, ror #6
        usat16          r7, #15, r0
        usat16          r8, #15, r0
        eors            r11, r11, r1, ror #7
        eors            r12, r12, r2, ror #7
        usat            r1, #16, r0
        usat            r2, #16, r0
        eors            r11, r11, r3, ror #8
        eors            r12, r12, r4, ror #8
        usat            r3, #17, r0
        usat            r4, #17, r0
        eors            r11, r11, r5, ror #1
        eors            r12, r12, r6, ror #1
        usat            r5, #18, r0
        usat            r6, #18, r0
        eors            r11, r11, r7, ror #2
        eors            r12, r12, r8, ror #2
        usat            r7, #19, r0
        usat            r8, #19, r0
        eors            r11, r11, r1, ror #3
        eors            r12, r12, r2, ror #3
        usat            r1, #20, r0
        usat            r2, #20, r0
        eors            r11, r11, r3, ror #4
        eors            r12, r12, r4, ror #4
        usat            r3, #21, r0
        usat            r4, #21, r0
        eors            r11, r11, r5, ror #5
        eors            r12, r12, r6, ror #5
        usat            r5, #22, r0
        usat            r6, #22, r0
        eors            r11, r11, r7, ror #6
        eors            r12, r12, r8, ror #6
        usat            r7, #23, r0
        usat            r8, #23, r0
        eors            r11, r11, r1, ror #7
        eors            r12, r12, r2, ror #7
        usat            r1, #24, r0
        usat            r2, #24, r0
        eors            r11, r11, r3, ror #8
        eors            r12, r12, r4, ror #8
        usat            r3, #25, r0
        usat            r4, #25, r0
        eors            r11, r11, r5
        eors            r12, r12, r6
        usat            r5, #26, r0
        usat            r6, #26, r0
        eors            r11, r11, r7
        eors            r12, r12, r8
        usat            r7, #27, r0
        usat            r8, #27, r0
        eors            r11, r11, r1
        eors            r12, r12, r2
        usat            r1, #28, r0
        usat            r2, #28, r0
        eors            r11, r11, r3
        eors            r12, r12, r4
        usat            r3, #29, r0
        usat            r4, #29, r0
        eors            r11, r11, r5
        eors            r12, r12, r6
        usat            r5, #30, r0
        usat            r6, #30, r0
        eors            r11, r11, r7
        eors            r12, r12, r8
        usat            r7, #31, r0
        usat            r8, #31, r0
        eors            r11, r11, r1
        eors            r12, r12, r2
        eors            r11, r11, r3
        eors            r12, r12, r4
        eors            r11, r11, r5
        eors            r12, r12, r6
l_sat_end_DI:
        eors            r11, r11, r7
        eors            r12, r12, r8

        mov             r0, r11
        mov             r1, r12

        cmp             r9, #0xA
        bne             l_sat_loop

        movw            r0, 0x46BC
        movt            r0, 0xFAEC
        cmp             r0, r11
        it              ne
        addne           r10, #0x1
        cmp             r0, r12
        it              ne
        addne           r10, #0x1



        ldr             r1, =signature_p005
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
