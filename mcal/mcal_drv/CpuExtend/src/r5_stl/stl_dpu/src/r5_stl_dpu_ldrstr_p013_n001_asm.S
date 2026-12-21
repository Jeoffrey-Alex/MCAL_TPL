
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

        .global         r5_stl_dpu_diagnose_p013
        .type           r5_stl_dpu_diagnose_p013, %function
        .arm


r5_stl_dpu_diagnose_p013:

        push            {r4-r12,lr}

        mov             r12, r0

        mov             r0, r12

        ldr             r12, =0xABCD1313


        ldr             r14, =data_low
        ldm             r14!, {r1-r5}
        stmia           r0!, {r1-r5}
        ldmdb           r0!, {r7-r11}
        bl              compare_reg

        ldr             r14, =data_high
        ldm             r14!, {r7-r11}
        stmib           r0!, {r7-r11}
        ldmda           r0!, {r1-r5}
        bl              compare_reg

        add             r0, #6*4
        ldr             r14, =data_low
        ldm             r14!, {r1-r5}
        stmda           r0!, {r1-r5}
        ldmib           r0!, {r7-r11}
        bl              compare_reg

        ldr             r14, =data_high
        ldm             r14!, {r7-r11}
        stmdb           r0!, {r7-r11}
        ldmia           r0!, {r1-r5}
        bl              compare_reg



        strd            r4, r5, [r0]
        ldrd            r6, r7, [r0]
        cmp             r4, r6
        addne           r12, #0x1
        cmp             r5, r7
        addne           r12, #0x1

        mov             r5, #0x44
        strb            r5, [r0]
        ldrb            r4, [r0]
        cmp             r5, r4
        addne           r12, #0x1

        mov             r5, #0xABCD
        strh            r5, [r0]
        ldrh            r4, [r0]
        cmp             r5, r4
        addne           r12, #0x1

        ldr             r1, =signature_p013
        ldr             r1, [r1]
        cmp             r12, r1
        bne             stl_fail

        mov             r0, #STL_OK
        b               stl_done

stl_fail:
        mov             r0, #STL_FAIL

stl_done:
        pop             {r4-r12,pc}

        .type           compare_reg, %function
compare_reg:
        cmp             r1, r7
        addne           r12, #0x1
        cmp             r2, r8
        addne           r12, #0x1
        cmp             r3, r9
        addne           r12, #0x1
        cmp             r4, r10
        addne           r12, #0x1
        cmp             r5, r11
        addne           r12, #0x1
        bx              lr

        .align 2
data_low:
        .word           0x11111111
        .word           0x22222222
        .word           0x33333333
        .word           0x44444444
        .word           0x55555555
        .word           0x66666666
data_high:
        .word           0x88888888
        .word           0x99999999
        .word           0xAAAAAAAA
        .word           0xBBBBBBBB
        .word           0xCCCCCCCC
        .word           0xDDDDDDDD

        .end
