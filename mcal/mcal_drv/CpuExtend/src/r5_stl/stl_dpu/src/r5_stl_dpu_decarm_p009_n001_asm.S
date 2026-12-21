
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


        .section        .text

        .global         r5_stl_dpu_diagnose_p009
        .type           r5_stl_dpu_diagnose_p009, %function

        .arm
r5_stl_dpu_diagnose_p009:

        push            {r4-r12,lr}

        msr             cpsr_f, #0x0

        mov             r6, 0x0
        mov             r7, 0x0
        mov             r8, 0x0

        movw            r0, #0x0000
        movw            r5, #0x0000
        movt            r5, #0xF000

        movw            r4, #0

        ldr             lr, =0xABCD0909
        push            {lr}

        movw            r0, #0xABCD
        movt            r0, #0xCDEF
        movw            r1, #0xDBCA
        movt            r1, #0xFEDB
        movw            r2, #0xDEAD
        movt            r2, #0xBEEF
        movw            r3, #0x5555
        movt            r3, #0x5555

        movw            r12, #0

        add             r0, r1 , r2
        add             r3, r4, r5
        and             r1, r2, r3
        and             r5, r6, r7
        bic             r2, r4, #1
        bic             r9, r8, r7
        orr             r3, r0, r1
        orr             r4, r5, r3
        rsb             r2, r1, r0, ror #31
        rsb             r5, r3, r2
        rsc             r6, r5, r2
        mls             r0, r1, r2, r3
        rsc             r9, r4, r1, ror #31
        sbc             r7, r4, r5
        sbc             r5, r1, r9
        mls             r4, r2, r6 ,r3
        sbc             r8, r6, r5, ror #31
        sub             r10, r9, r6, ror #31
        sub             r11, r4, r7
        sub             r1, r2, r3
        teq             r0, r7
        teq             r1, r4
        mrs             r1, apsr
        lsrs            r1, #24
        tst             r2, r4
        mrs             r3, apsr
        lsrs            r3, #24

        bl              r5_stl_dpu_accumulate_reg

        ldr             r0, =checksum_1
        ldr             r0, [r0]

        pop             {lr}
        cmp             r0, r12
        addne           lr, #0x1
        push            {lr}

        add             r0, r1 , r2
        add             r3, r4, r5
        and             r8, r9, r10
        and             r5, r6, r7
        bic             r2, r4, #1
        bic             r9, r8, r7
        orr             r3, r0, r1
        orr             r4, r5, r3
        rsb             r2, r1, r0, ror #31
        rsb             r5, r3, r2
        rsc             r6, r5, r2
        orr             r7, r8, #255
        mls             r0, r1, r2, r3
        rsc             r9, r4, r1, ror #31
        sbc             r7, r4, r5
        sbc             r5, r1, r9
        mls             r4, r2, r6 ,r3
        sbc             r8, r6, r5, ror #31
        sub             r10, r9, r6, ror #31
        orrs            r0, r1, r2, ror r3
        sub             r11, r4, r7
        sub             r1, r2, r3
        teq             r0, r7
        teq             r1, r4
        mrs             r1, apsr
        lsrs            r1, #24
        tst             r2, r4
        mrs             r3, apsr
        lsrs            r3, #24
        rsb             r5, r3, r2
        rsc             r6, r5, r2
        eor             r7, r9, #1000
        mls             r0, r1, r2, r3
        rsc             r9, r4, r1, ror #31
        sbc             r7, r4, r5
        sbc             r9, r1, r9
        mls             r4, r2, r6 ,r3
        sbc             r8, r6, r5, ror #31
        sub             r10, r9, r6, ror #31
        sub             r11, r4, r7
        bic             r2, r4, #1
        bic             r9, r8, r7
        orr             r3, r0, r1
        orr             r4, r5, r3
        rsb             r2, r1, r0, ror #31

        bl              r5_stl_dpu_accumulate_reg

        ldr             r0, =checksum_2
        ldr             r0, [r0]

        pop             {lr}
        cmp             r0, r12
        addne           lr, #0x1
        push            {lr}

        add             r0, r1 , r2
        add             r3, r4, r5
        and             r1, r2, r3
        and             r5, r6, r7
        bic             r2, r4, #1
        bic             r9, r8, r7
        teq             r0, r7
        teq             r1, r4
        mrs             r1, apsr
        lsrs            r1, #24
        tst             r2, r4
        mrs             r3, apsr
        lsrs            r3, #24
        rsc             r6, r5, r2
        mls             r0, r1, r2, r3
        rsc             r9, r4, r1, ror #31
        sbc             r7, r4, r5
        sbc             r5, r1, r9
        orr             r3, r0, r1
        orr             r4, r5, r5
        rsb             r2, r1, r0, ror #31
        rsb             r5, r3, r2
        sbc             r7, r4, r9
        sbc             r5, r1, r9
        mls             r4, r2, r6 ,r3
        sbc             r8, r6, r4, ror #31
        sub             r10, r9, r6, ror #31
        sub             r11, r4, r7
        sub             r1, r2, r3
        teq             r0, r7
        teq             r1, r4
        mrs             r1, apsr
        lsrs            r1, #24
        tst             r2, r4
        mrs             r3, apsr
        lsrs            r3, #24
        rsc             r6, r5, r2
        mls             r0, r1, r2, r3
        rsc             r9, r4, r1, ror #31
        sbc             r7, r4, r5
        sbc             r5, r1, r9
        orr             r3, r0, r1
        mrs             r1, apsr
        lsrs            r1, #24
        tst             r2, r4
        mrs             r3, apsr
        lsrs            r3, #24
        rsc             r6, r5, r2
        mls             r0, r1, r2, r3
        rsc             r9, r4, r1, ror #31
        sbc             r7, r4, r5
        sbc             r5, r1, r9
        mls             r4, r2, r6 ,r3
        sbc             r8, r6, r5, ror #31
        sub             r10, r9, r6, ror #31
        mrs             r3, apsr
        lsrs            r3, #24
        rsc             r6, r5, r2
        mls             r0, r1, r2, r3
        rsc             r9, r4, r1, ror #31
        sbc             r7, r4, r5
        sbc             r5, r1, r9
        mls             r4, r2, r6 ,r3
        sbc             r8, r6, r5, ror #31
        sub             r10, r9, r6, ror #31
        sub             r11, r4, r7
        sub             r1, r2, r3
        teq             r0, r7
        teq             r1, r4
        mrs             r1, apsr
        lsrs            r1, #24
        tst             r2, r4
        mrs             r3, apsr
        lsrs            r3, #24

        bl              r5_stl_dpu_accumulate_reg

        ldr             r0, =checksum_3
        ldr             r0, [r0]

        pop             {lr}
        cmp             r0, r12
        addne           lr, #0x1
        push            {lr}

        pop             {lr}
        ldr             r1, =signature_p009
        ldr             r1, [r1]
        cmp             lr, r1
        bne             stl_fail

        mov             r0, #STL_OK
        b               stl_done

stl_fail:
        mov             r0, #STL_FAIL

stl_done:
        pop             {r4-r12,pc}

        .balign         4
checksum_1:
        .word           0xDF579A46
checksum_2:
        .word           0x315ADEB9
checksum_3:
        .word           0x1FD5073A

        .end
