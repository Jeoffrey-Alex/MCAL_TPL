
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

        .global         r5_stl_dpu_diagnose_p011
        .type           r5_stl_dpu_diagnose_p011, %function
        .arm


r5_stl_dpu_diagnose_p011:

        push            {r4-r12,lr}

        mov             r12, r0

        ldr             r5, =0xABCD1111

        mov             r7, #0x0
        str             r7, [r12]

        mov             r11, #0x0

        mov             r3, #0x0
        msr             cpsr_f, r3

        ldr             r3, =0xF0000000
        ldr             r4, =0x10000000
loop:
        msr             cpsr_f, r3
        bl              exercise_conditions
        bl              exercise_conditions_ldr
        bl              exercise_conditions_mov
        cmp             r3, #0x0
        sub             r3, r4
        bne             loop
signature_check:
        mov             r9, #0xBB8
        cmp             r11, r9
        addne           r5, #0x1

        ldr             r1, =signature_p011
        ldr             r1, [r1]
        cmp             r5, r1
        bne             stl_fail

        mov             r0, #STL_OK
        b               stl_done

stl_fail:
        mov             r0, #STL_FAIL

stl_done:
        pop             {r4-r12,pc}

        .type           exercise_conditions_ldr, %function
exercise_conditions_ldr:

        ldr             r7, [r12]
        addeq           r11, #7
        ldr             r7, [r12]
        addne           r11, #3
        ldr             r7, [r12]
        addcs           r11, #15
        ldr             r7, [r12]
        addcc           r11, #8
        ldr             r7, [r12]
        addmi           r11, #12
        ldr             r7, [r12]
        addpl           r11, #2
        ldr             r7, [r12]
        addvs           r11, #4
        ldr             r7, [r12]
        addvc           r11, #9
        ldr             r7, [r12]
        addhi           r11, #11
        ldr             r7, [r12]
        addls           r11, #1
        ldr             r7, [r12]
        addge           r11, #10
        ldr             r7, [r12]
        addlt           r11, #6
        ldr             r7, [r12]
        addgt           r11, #13
        ldr             r7, [r12]
        addle           r11, #5
        ldr             r7, [r12]
        addal           r11, #14
        bx              lr

        .type           exercise_conditions_mov, %function
exercise_conditions_mov:

        mov             r7, #0x0
        addeq           r11, #7
        mov             r7, #0x0
        addne           r11, #3
        mov             r7, #0x0
        addcs           r11, #15
        mov             r7, #0x0
        addcc           r11, #8
        mov             r7, #0x0
        addmi           r11, #12
        mov             r7, #0x0
        addpl           r11, #2
        mov             r7, #0x0
        addvs           r11, #4
        mov             r7, #0x0
        addvc           r11, #9
        mov             r7, #0x0
        addhi           r11, #11
        mov             r7, #0x0
        addls           r11, #1
        mov             r7, #0x0
        addge           r11, #10
        mov             r7, #0x0
        addlt           r11, #6
        mov             r7, #0x0
        addgt           r11, #13
        mov             r7, #0x0
        addle           r11, #5
        mov             r7, #0x0
        addal           r11, #14
        bx              lr

        .type           exercise_conditions, %function
exercise_conditions:

        addeq           r11, #7
        addne           r11, #3
        addcs           r11, #15
        addcc           r11, #8
        addmi           r11, #12
        addpl           r11, #2
        addvs           r11, #4
        addvc           r11, #9
        addhi           r11, #11
        addls           r11, #1
        addge           r11, #10
        addlt           r11, #6
        addgt           r11, #13
        addle           r11, #5
        addal           r11, #14
        bx              lr

        .end
