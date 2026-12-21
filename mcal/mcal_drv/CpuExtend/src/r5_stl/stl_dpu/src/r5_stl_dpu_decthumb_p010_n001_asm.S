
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

        .global         r5_stl_dpu_diagnose_p010
        .type           r5_stl_dpu_diagnose_p010, %function

        .thumb
r5_stl_dpu_diagnose_p010:

        push            {r4-r12,lr}

        mrs             r0, cpsr
        lsls            r0, #23
        bcc             setend_le

setend_be:
        setend          be
        b               setend_done

setend_le:
        setend          le

setend_done:
        mrs             r0, cpsr
        ldr             r1, =0xFF000000
        bic             r0, r1
        msr             cpsr_f, r0

        movw            r0, #0xABCD
        movt            r0, #0xCDEF
        movw            r1, #0xDBCA
        movt            r1, #0xFEDB
        movw            r2, #0xDEAD
        movt            r2, #0xBEEF
        movw            r3, #0x5555
        movt            r3, #0x5555

        movw            r12, #0

        mov             r10, #0

        mov             r11, #0

        mul             r4, r0, r1
        mul             r5, r2, r1
        mul             r6, r4, r3
        mul             r4, r1

        mul             r8, r5, r6
        mul             r9, r4, r5
        mul             r12, r8, r9

        movw            r4, #0

        mul             r7, r4, r6
        mul             r9, r8, r5
        mul             r12, r8

        ittet           eq
        muleq           r10, r4, r6
        muleq           r11, r8, r5
        mulne           r12, r8
        muleq           r1, r7

        bl              checksum

        ldr             r7, =0xABCD1010

        ldr             r0, =checksum_1
        ldr             r0, [r0]
        cmp             r0, r12
        it              ne
        addne           r7, #0x1

        ldr             r1, =signature_p010
        ldr             r1, [r1]
        cmp             r7, r1
        bne             stl_fail

        mov             r0, #STL_OK
        b               stl_done

        .type           checksum, %function
checksum:
        eor             r12, r0
        eor             r12, r1
        eor             r12, r2
        eor             r12, r3
        eor             r12, r4
        eor             r12, r5
        eor             r12, r6
        eor             r12, r7
        eor             r12, r8
        eor             r12, r9
        eor             r12, r10
        eor             r12, r11

        bx              lr

stl_fail:
        mov             r0, #STL_FAIL

stl_done:
        pop             {r4-r12,pc}

        .balign         4
checksum_1:
        .word           0xDEBDC46B

        .end
