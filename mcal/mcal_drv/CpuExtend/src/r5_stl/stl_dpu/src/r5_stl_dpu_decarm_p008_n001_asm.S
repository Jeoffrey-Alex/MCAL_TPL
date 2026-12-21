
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

        .global         r5_stl_dpu_diagnose_p008
        .type           r5_stl_dpu_diagnose_p008, %function

        .arm
r5_stl_dpu_diagnose_p008:

        push            {r4-r12,lr}

        msr             cpsr_f, #0x0

        movw            r0, #0xABCD
        movt            r0, #0xCDEF
        movw            r1, #0xDBCA
        movt            r1, #0xFEDB
        movw            r2, #0xDEAD
        movt            r2, #0xBEEF
        movw            r3, #0x5555
        movt            r3, #0x5555

        ldr             lr, =0xABCD0808
        push            {lr}

        movw            r12, #0

        mul             r4, r0, r1
        mul             r5, r0, r1
        mul             r6, r0, r1

        mla             r7, r0, r1, r3
        mla             r8, r4, r5, r3
        mla             r9, r6, r0, r3

        smlal           r0, r1, r8, r9
        smlal           r2, r3, r7, r6
        smlal           r0, r1, r8, r9
        smlal           r2, r3, r7, r6
        smull           r10, r11, r4, r5
        smull           r7, r6, r10, r11
        smull           r10, r11, r4, r5
        smull           r7, r6, r10, r11
        umaal           r2, r3, r10, r11
        umaal           r8, r9, r0, r1
        umaal           r2, r3, r10, r11
        umaal           r8, r9, r0, r1
        umlal           r4, r5, r6, r7
        umlal           r0, r1, r7, r6
        umlal           r4, r5, r6, r7
        umlal           r0, r1, r7, r6
        umull           r10, r11, r2, r3
        umull           r6, r7, r3, r8
        umull           r10, r11, r2, r3
        umull           r6, r7, r3, r8
        bl              r5_stl_dpu_accumulate_reg

        ldr             r0, =checksum_1
        ldr             r0, [r0]

        pop             {lr}
        cmp             r0, r12
        addne           lr, #0x1

        push            {r12}
        push            {lr}

        qadd            r11, r0, r1
        qadd            r8, r0, r1
        qadd            r11, r0, r1
        qadd            r8, r0, r1
        qadd16          r10, r0, r1
        qadd8           r9, r0, r1
        qadd16          r10, r0, r1
        qadd8           r9, r0, r1
        qdadd           r7, r4, r5
        qasx            r6, r0, r1
        qdadd           r7, r4, r5
        qasx            r6, r0, r1

        qdsub           r5, r1, r0
        qsax            r4, r0, r1
        qdsub           r5, r1, r0
        qsax            r4, r0, r1
        qsub            r3, r0, r1
        qsub16          r2, r1, r0
        qsub            r3, r0, r1
        qsub16          r2, r1, r0

        bl              r5_stl_dpu_accumulate_reg

        ldr             r0, =checksum_2
        ldr             r0, [r0]

        pop             {lr}
        cmp             r0, r12
        addne           lr, #0x1

        push            {r12}
        push            {lr}

        shadd16         r11, r0, r1
        shadd8          r10, r1, r0
        shadd16         r11, r0, r1
        shadd8          r10, r1, r0
        shasx           r9, r1, r0
        shsub16         r8, r1, r0
        shsub8          r7, r1, r0
        shasx           r9, r1, r0
        shsub16         r8, r1, r0
        shsub8          r7, r1, r0

        bl              r5_stl_dpu_accumulate_reg

        ldr             r0, =checksum_3
        ldr             r0, [r0]

        pop             {lr}
        cmp             r0, r12
        addne           lr, #0x1

        push            {r12}
        push            {lr}

        pkhtb           r0, r1, r2, asr #1
        pkhbt           r3, r2, r1, lsl #1

        ssat            r2, #30, r2, asr #31
        usat            r1, #30, r3
        ssat16          r5, #15, r0
        usat16          r6, #15, r2

        sxtab           r7, r8, r9, ror #24
        sxtab16         r8, r10, r11, ror #16
        sxtah           r0, r1, r2, ror #8
        sxtb16          r3, r4
        sxtb            r11, r1, ror #24
        sxth            r10, r4, ror  #8

        bl              r5_stl_dpu_accumulate_reg

        ldr             r0, =checksum_4
        ldr             r0, [r0]

        pop             {lr}
        cmp             r0, r12
        addne           lr, #0x1

        push            {r12}
        push            {lr}

        usad8           r10,r8, r9
        usada8          r3, r9, r8, r12

        smmul           r0, r8, r7
        smmla           r1, r7, r8, r7
        smmls           r2, r3, r1, r8
        smuad           r3, r5, r0
        smlad           r4, r0, r2, r1
        smusd           r5, r7, r8
        smlsd           r6, r8, r7, r3
        smlald          r7, r8, r4, r5
        smlsld          r8, r9, r5, r6

        udiv            r9, r7, r6
        sdiv            r10, r4, r5

        bl              r5_stl_dpu_accumulate_reg

        ldr             r0, =checksum_5
        ldr             r0, [r0]

        pop             {lr}
        cmp             r0, r12
        addne           lr, #0x1

        push            {r12}
        push            {lr}

        msr             apsr, r0
        mrs             r0, apsr
        clz             r1, r0
        lsrs            r0, #24
        qadd            r2, r1, r0
        qsub            r3, r5, r6
        qdadd           r4, r1, r2
        qdsub           r5, r0, r3
        smlalbb         r6, r7, r4, r3
        smlalbt         r8, r9, r5, r4
        smlaltt         r10, r11, r6, r7
        smlaltb         r0, r1, r4, r3
        smlawb          r2, r3, r4, r1
        smlawt          r3, r5, r5, r2
        nop

        bl              r5_stl_dpu_accumulate_reg

        ldr             r0, =checksum_6
        ldr             r0, [r0]

        pop             {lr}
        cmp             r0, r12
        addne           lr, #0x1
        push            {lr}

        add             r0, r1 , r2
        and             r1, r2, r3
        bic             r2, r4, #1
        orr             r3, r0, r1
        rsb             r4, r2, r1, ror #31
        rsb             r5, r3, r2
        rsc             r6, r5, r2
        mls             r0, r1, r2, r3
        rsc             r9, r4, r1, ror #31
        sbc             r7, r4, r5
        mls             r4, r5, r6 ,r3
        sbc             r8, r6, r5, ror #31
        sub             r10, r9, r6, ror #31
        sub             r11, r4, r7
        teq             r0, r7
        mrs             r1, apsr
        lsrs            r1, #24
        tst             r2, r4
        mrs             r3, apsr
        lsrs            r3, #24

        bl              r5_stl_dpu_accumulate_reg

        ldr             r0, =checksum_7
        ldr             r0, [r0]

        pop             {lr}
        cmp             r0, r12
        addne           lr, #0x1
        push            {lr}

        ldr             r0, =checksum_1
        ldm             r0, {r1-r7}
        pop             {lr}
        pop             {r8-r12}

        cmp             r8, r5
        addne           lr, #0x1
        cmp             r9, r4
        addne           lr, #0x1
        cmp             r10, r3
        addne           lr, #0x1
        cmp             r11, r2
        addne           lr, #0x1
        cmp             r12, r1
        addne           lr, #0x1
        push            {lr}

        uqadd16         r0, r1, r2
        uqadd8          r1, r2, r3
        uqasx           r2, r3, r4
        uqsub16         r3, r4, r5
        uqsub8          r4, r5, r6
        uqsax           r5, r6, r7
        usax            r6, r7, r8

        smulbb          r7, r8, r9
        smulbt          r8, r9, r10
        smultb          r9, r10, r11
        smultt          r10, r11, r12
        smulwt          r11, r12, r0

        bl              r5_stl_dpu_accumulate_reg

        ldr             r0, =checksum_8
        ldr             r0, [r0]

        pop             {lr}
        cmp             r0, r12
        addne           lr, #0x1
        push            {lr}

        cmn             r0, r1
        cmn             r1, r2, ror #15
        cmn             r2, r3, lsl #1
        mrs             r3, apsr
        lsrs            r3, #24
        bfc             r4, #15, #10
        bfc             r5, #20, #5
        bfi             r6, r7, #0, #15
        bfi             r8, r7, #0, #31
        bfi             r9, r7, #5, #20

        bl              r5_stl_dpu_accumulate_reg

        ldr             r0, =checksum_9
        ldr             r0, [r0]

        pop             {lr}
        cmp             r0, r12
        addne           lr, #0x1

        ldr             r1, =signature_p008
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
        .word           0x02F3C908
checksum_2:
        .word           0xF878D1B5
checksum_3:
        .word           0xCAD55EAF
checksum_4:
        .word           0x36690334
checksum_5:
        .word           0x0E989657
checksum_6:
        .word           0x87C5000C
checksum_7:
        .word           0x7730E08C
checksum_8:
        .word           0x3288C605
checksum_9:
        .word           0xE683E162


        .end
