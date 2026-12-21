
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

        .global         r5_stl_dpu_diagnose_p014
        .type           r5_stl_dpu_diagnose_p014, %function
        .thumb


r5_stl_dpu_diagnose_p014:

        push            {r4-r12,lr}

        mov             r12, r0

        ldr             r7, =0xABCD1414


        mov             r3, #0x3FE2
        mov             r5, #0x4AC4
        addw            r4, r3, #0xAE2
        cmp             r5, r4
        it              ne
        addne           r7, #0x1

        mov             r5, #0x384E
        subw            r4, r3, #0x794
        cmp             r5, r4
        it              ne
        addne           r7, #0x1


        movs            r4, #0x0
        cbz             r4, zero
        add             r7, #0x1
zero:
        movs            r4, #0x1
        cbnz            r4, not_zero
        add             r7, #0x1
not_zero:


        ldr             r3, =0xAAAAAAAA
        ldr             r4, =0x55555555
#if defined(__clang__) && defined(__ARMCC_VERSION) /* AXERA Adapt for defalut armclang */
        orn             r4, r3, lsl #1
#elif defined(__GNUC__) && !defined(__clang__)     /* AXERA Adapt for GNU */
        orn             r4, r4, r3, lsl #1
#endif
        mov             r5, #0xFFFFFFFF
        cmp             r5, r4
        it              ne
        addne           r7, #0x1


        adr             r3, table_byte
        mov             r4, #0x3
        tbb             [r3, r4]
        add             r7, #0x1
        add             r7, #0x1

        adr             r3, table_byte
        add             r3, #0x4
        mov             r4, #0x1
        tbh             [r3, r4, lsl #1]
        add             r7, #0x1

        ldr             r1, =signature_p014
        ldr             r1, [r1]
        cmp             r7, r1
        bne             stl_fail

        mov             r0, #STL_OK
        b               stl_done

stl_fail:
        mov             r0, #STL_FAIL

stl_done:
        pop             {r4-r12,pc}

        .align 2

table_byte:
        .byte           0x0, 0x1, 0x2, 0x5
        .word           0x00010002

        .end
