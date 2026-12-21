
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

        .global         r5_stl_dpu_diagnose_p012
        .type           r5_stl_dpu_diagnose_p012, %function
        .arm


r5_stl_dpu_diagnose_p012:

        push            {r4-r12,lr}

        mov             r12, r0
        ldr             r2, =0x17AC83BE
        ldr             r3, =0xAC129876
        ldr             r4, =0x1A7C45DE
        ldr             r5, =0xE123CA48

        mov             r1, #0x0
        mov             r6, #0x0
        mov             r9, #0x0
        mov             r10, #0x0
        mrs             r10, cpsr

        msr             cpsr_f, r6
        mov             r7, #0x0
        add             r11, r3, r2
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        and             r11, r3, r2
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        bfi             r11, r2, #15, #15
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        bic             r11, r2
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        cmn             r11, #7
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        cmp             r11, #7
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        eor             r11, r4
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        mov             r11, r5
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        movw            r11, #0x1425
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        movt            r11, #0xA03B
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        mvn             r11, r4
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        orr             r11, r5
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        pkhbt           r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        pkhtb           r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        qadd            r11, r5, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        qadd16          r11, r5, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        qadd8           r11, r5, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        qasx            r11, r5, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        qsub            r11, r5, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        qsub16          r11, r5, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        qsub8           r11, r5, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        qsax            r11, r5, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        sadd16          r11, r5, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        sadd8           r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        sasx            r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        sbc             r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        sbfx            r11, r4, #0x3, #0x3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        shadd16         r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        shadd8          r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        shasx           r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        shsub16         r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        shsub8          r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        sel             r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        shsax           r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        ssat            r11, #0x2, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        ssat16          r11, #0x2, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        ssub16          r11, r3, r5
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        ssub8           r11, r3, r5
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        ssax            r11, r2, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        sub             r11, r2, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        sxtab           r11, r2, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        sxtab16         r11, r2, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        sxtah           r11, r2, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        teq             r11, #0xD3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        tst             r11, #0x9C
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uadd16          r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uadd8           r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uasx            r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        ubfx            r11, r4, #5, #4
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uhadd16         r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uhadd8          r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uhasx           r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uhsub16         r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uhsub8          r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uhsax           r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uqadd16         r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uqadd8          r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uqasx           r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uqsub16         r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uqsub8          r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uqsax           r11, r4, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        usat            r11, #0x2, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        usat16          r11, #0x2, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        usub16          r11, r2, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        usub8           r11, r2, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        usax            r11, r2, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uxtab           r11, r2, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uxtab16         r11, r2, r3
        bl              checksum

        msr             cpsr_f, r6
        mov             r7, #0x0
        uxtah           r11, r2, r3
        bl              checksum

        ldr             r8, =0xABCD1212

        ldr             r7, final_result
        cmp             r9, r7
        addne           r8, #0x1

        ldr             r1, =signature_p012
        ldr             r1, [r1]
        cmp             r8, r1
        bne             stl_fail

        mov             r0, #STL_OK
        b               stl_done

stl_fail:
        mov             r0, #STL_FAIL

stl_done:
        pop             {r4-r12,pc}

        .type           checksum, %function
checksum:
        mrs             r10, cpsr
        lsrs            r10, #24
        add             r1, #1
        eor             r9, r10, r11, ror r1
        bx              lr

        .align 2
final_result:
        .word           0xA0BD68E1

        .end
