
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

        .global         r5_stl_dpu_diagnose_p004
        .type           r5_stl_dpu_diagnose_p004, %function


        .thumb
r5_stl_dpu_diagnose_p004:

        push            {r4-r12,lr}

        movs            r11, 0
        movs            r12, 0

        ldr             r8, =0xABCD0404

        movw            r10, #0xA
        movw            r9,  #0x0

        movw            r0, #0xABCD
        movt            r0, #0xCDEF
        movw            r1, #0xDBCA
        movt            r1, #0xFEDB

l_sat_loop:
        adds            r9, r9, #0x1
l_sat_begin_DI:
        qadd            r2, r0, r1
        qadd            r3, r0, r1
        qadd16          r4, r0, r1
        qadd16          r5, r0, r1
        qadd8           r6, r0, r1
        qadd8           r7, r0, r1
        eors            r11, r11, r2, ror #1
        eors            r12, r12, r3, ror #1
        qasx            r2, r0, r1
        qasx            r3, r0, r1
        eors            r11, r11, r4, ror #2
        eors            r12, r12, r5, ror #2
        qdadd           r4, r0, r1
        qdadd           r5, r0, r1
        eors            r11, r11, r6, ror #3
        eors            r12, r12, r7, ror #3
        qdsub           r6, r0, r1
        qdsub           r7, r0, r1
        eors            r11, r11, r2, ror #4
        eors            r12, r12, r3, ror #4
        qsax            r2, r0, r1
        qsax            r3, r0, r1
        eors            r11, r11, r4, ror #5
        eors            r12, r12, r5, ror #5
        qsub            r4, r0, r1
        qsub            r5, r0, r1
        eors            r11, r11, r6, ror #6
        eors            r12, r12, r7, ror #6
        qsub16          r6, r0, r1
        qsub16          r7, r0, r1
        eors            r11, r11, r2, ror #7
        eors            r12, r12, r3, ror #7
        qsub8           r2, r0, r1
        qsub8           r3, r0, r1
        eors            r11, r11, r4, ror #8
        eors            r12, r12, r5, ror #8
        eors            r11, r11, r6, ror #8
        eors            r12, r12, r7, ror #8
l_sat_end_DI:
        eors            r11, r11, r2
        eors            r12, r12, r3

        mov             r0, r11
        mov             r1, r12

        cmp             r9, r10
        bne             l_sat_loop

        movw            r0, 0x25D4
        movt            r0, 0x38F8
        cmp             r0, r11
        it              ne
        addne           r8, #0x1
        cmp             r0, r12
        it              ne
        addne           r8, #0x1


        movw            r10, #0xA
        movw            r9,  #0x0

l_unsat_loop:
        adds            r9, r9, #0x1
l_unsat_begin_DI:
        rev             r2, r0
        rev             r3, r0
        rbit            r4, r1
        rbit            r5, r1
        rev16           r6, r0
        rev16           r7, r0
        eors            r11, r11, r2, ror #1
        eors            r12, r12, r3, ror #1
        revsh           r2, r1
        revsh           r3, r1
        eors            r11, r11, r4, ror #2
        eors            r12, r12, r5, ror #2
        sadd16          r4, r0, r1
        sadd16          r5, r0, r1
        eors            r11, r11, r6, ror #3
        eors            r12, r12, r7, ror #3
        sadd8           r6, r0, r1
        sadd8           r7, r0, r1
        eors            r11, r11, r2, ror #4
        eors            r12, r12, r3, ror #4
        sasx            r2, r0, r1
        sasx            r3, r0, r1
        eors            r11, r11, r4, ror #5
        eors            r12, r12, r5, ror #5
        ssub16          r4, r0, r1
        ssub16          r5, r0, r1
        eors            r11, r11, r6, ror #6
        eors            r12, r12, r7, ror #6
        ssub8           r6, r0, r1
        ssub8           r7, r0, r1
        eors            r11, r11, r2, ror #7
        eors            r12, r12, r3, ror #7
        uadd16          r2, r0, r1
        uadd16          r3, r0, r1
        eors            r11, r11, r4, ror #8
        eors            r12, r12, r5, ror #8
        uadd8           r4, r0, r1
        uadd8           r5, r0, r1
        eors            r11, r11, r6, ror #1
        eors            r12, r12, r7, ror #1
        uasx            r6, r0, r1
        uasx            r7, r0, r1
        eors            r11, r11, r2, ror #2
        eors            r12, r12, r3, ror #2
        usub16          r2, r0, r1
        usub16          r3, r0, r1
        eors            r11, r11, r4, ror #3
        eors            r12, r12, r5, ror #3
        usub8           r4, r0, r1
        usub8           r5, r0, r1
        eors            r11, r11, r6, ror #4
        eors            r12, r12, r7, ror #4
        shadd16         r6, r0, r1
        shadd16         r7, r0, r1
        eors            r11, r11, r2, ror #5
        eors            r12, r12, r3, ror #5
        shadd8          r2, r0, r1
        shadd8          r3, r0, r1
        eors            r11, r11, r4, ror #6
        eors            r12, r12, r5, ror #6
        shasx           r4, r0, r1
        shasx           r5, r0, r1
        eors            r11, r11, r6, ror #7
        eors            r12, r12, r7, ror #7
        shsub16         r6, r0, r1
        shsub16         r7, r0, r1
        eors            r11, r11, r2, ror #8
        eors            r12, r12, r3, ror #8
        shsub8          r2, r0, r1
        shsub8          r3, r0, r1
        eors            r11, r11, r4, ror #1
        eors            r12, r12, r5, ror #1
        uhadd16         r4, r0, r1
        uhadd16         r5, r0, r1
        eors            r11, r11, r6, ror #2
        eors            r12, r12, r7, ror #2
        uhadd8          r6, r0, r1
        uhadd8          r7, r0, r1
        eors            r11, r11, r2, ror #3
        eors            r12, r12, r3, ror #3
        uhasx           r2, r0, r1
        uhasx           r3, r0, r1
        eors            r11, r11, r4, ror #4
        eors            r12, r12, r5, ror #4
        uhsub16         r4, r0, r1
        uhsub16         r5, r0, r1
        eors            r11, r11, r6, ror #5
        eors            r12, r12, r7, ror #5
        uhsub8          r6, r0, r1
        uhsub8          r7, r0, r1
        eors            r11, r11, r2, ror #6
        eors            r12, r12, r3, ror #6
        add             r2, r0, r1
        add             r3, r0, r1
        eors            r11, r11, r4, ror #7
        eors            r12, r12, r5, ror #7
        sub             r4, r0, r1
        sub             r5, r0, r1
        eors            r11, r11, r6, ror #8
        eors            r12, r12, r7, ror #8
        eors            r11, r11, r2, ror #8
        eors            r12, r12, r3, ror #8
l_unsat_end_DI:
        eors            r11, r11, r4
        eors            r12, r12, r5

        mov             r0, r11
        mov             r1, r12

        cmp             r9, r10
        bne             l_unsat_loop

        movw            r0, 0xD499
        movt            r0, 0x8F48
        cmp             r0, r11
        it              ne
        addne           r8, #0x1
        cmp             r0, r12
        it              ne
        addne           r8, #0x1


        movw            r2, 0xFFFF
        movt            r2, 0xFFFF
        mov             r3, r2
        mov             r4, 33
        mov             r5, 0
        mov             r6, 0

l_clz_loop_DI:
        clz             r0, r2
        clz             r1, r3
        lsr             r2, r2, #1
        lsr             r3, r3, #1
        eors            r5, r5, r0
        eors            r6, r6, r1

        sub             r4, r4, 1
        cmp             r4, 0
        bne             l_clz_loop_DI

        cmp             r5, 0x20
        it              ne
        addne           r8, #0x1
        cmp             r6, 0x20
        it              ne
        addne           r8, #0x1


        ldr             r1, =signature_p004
        ldr             r1, [r1]
        cmp             r8, r1
        bne             stl_fail

        mov             r0, #STL_OK
        b               stl_done

stl_fail:
        mov             r0, #STL_FAIL

stl_done:
        pop             {r4-r12,pc}


        .end
