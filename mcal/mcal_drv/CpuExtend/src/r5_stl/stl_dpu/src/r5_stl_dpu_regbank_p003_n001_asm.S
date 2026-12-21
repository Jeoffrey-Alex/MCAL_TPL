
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

        .global         r5_stl_dpu_diagnose_p003
        .type           r5_stl_dpu_diagnose_p003, %function
        .arm

r5_stl_dpu_diagnose_p003:

        push            {r4-r12,lr}

        mov             r12, r0



        mov             r4, 0xE69D
        movt            r4, 0xD733
        mvn             r5, r4

        mov             r3, r12

        stm             r3!, {r4,r5}
        stm             r3!, {r4,r5}
        stm             r3!, {r4,r5}
        stm             r3!, {r4,r5}
        stm             r3!, {r4,r5}
        stm             r3!, {r4,r5}
        stm             r3!, {r4,r5}

        mov             r5, r3

        mrs             r6, cpsr
        lsls            r6, #27
        lsrs            r6, #27
        stm             r5!, {r6}

        mov             r3, r12

        mov             r6, 0
        mov             r7, 0


        cps             #0x13

        stm             r5!, {sp,lr}

        mov             sp, r4
        bl              l_test_sp

        mvn             r4, r4
        mov             sp, r4
        bl              l_test_sp

        mvn             r4, r4
        mov             r0, r4
        bl              l_test_lr

        mvn             r4, r4
        mov             r0, r4
        bl              l_test_lr

        bl              l_test_sp_lr_writes

        ldmdb           r5!, {sp,lr}


        cps             #0x1F

        stm             r5!, {sp,lr}

        mvn             r4, r4
        mov             sp, r4
        bl              l_test_sp

        mvn             r4, r4
        mov             sp, r4
        bl              l_test_sp

        mvn             r4, r4
        mov             r0, r4
        bl              l_test_lr

        mvn             r4, r4
        mov             r0, r4
        bl              l_test_lr

        bl              l_test_sp_lr_writes

        ldmdb           r5!, {sp,lr}


        cps             #0x17

        stm             r5!, {sp,lr}

        mvn             r4, r4
        mov             sp, r4
        bl              l_test_sp

        mvn             r4, r4
        mov             sp, r4
        bl              l_test_sp

        mvn             r4, r4
        mov             r0, r4
        bl              l_test_lr

        mvn             r4, r4
        mov             r0, r4
        bl              l_test_lr

        bl              l_test_sp_lr_writes

        ldmdb           r5!, {sp,lr}


        cps             #0x1B

        stm             r5!, {sp,lr}

        mvn             r4, r4
        mov             sp, r4
        bl              l_test_sp

        mvn             r4, r4
        mov             sp, r4
        bl              l_test_sp

        mvn             r4, r4
        mov             r0, r4
        bl              l_test_lr

        mvn             r4, r4
        mov             r0, r4
        bl              l_test_lr

        bl              l_test_sp_lr_writes

        ldmdb           r5!, {sp,lr}


        cps             #0x12

        stm             r5!, {sp,lr}

        mvn             r4, r4
        mov             sp, r4
        bl              l_test_sp

        mvn             r4, r4
        mov             sp, r4
        bl              l_test_sp

        mvn             r4, r4
        mov             r0, r4
        bl              l_test_lr

        mvn             r4, r4
        mov             r0, r4
        bl              l_test_lr

        bl              l_test_sp_lr_writes

        ldmdb           r5!, {sp,lr}


        cps             #0x11

        stm             r5!, {r8-r12,sp,lr}

        mvn             r4, r4
        mov             sp, r4
        bl              l_test_sp

        mvn             r4, r4
        mov             sp, r4
        bl              l_test_sp

        mvn             r4, r4
        mov             r0, r4
        bl              l_test_lr

        mvn             r4, r4
        mov             r0, r4
        bl              l_test_lr

        mvn             r4, r4
        mov             r8, r4
        mov             r9, r4
        mov             r10, r4
        mov             r11, r4
        mov             r12, r4
        bl              l_test_r8_r12

        mvn             r4, r4
        mov             r8, r4
        mov             r9, r4
        mov             r10, r4
        mov             r11, r4
        mov             r12, r4
        bl              l_test_r8_r12

        bl              l_test_sp_lr_writes

        ldrd            r8,  r9,  [r3, #8]
        ldrd            r10, r11, [r3, #8]
        ldrd            r12, sp,  [r3, #8]
        nop
        nop
        eors            r6, r6, r8, ror #0x1
        eors            r7, r7, r9, ror #0x2
        eors            r6, r6, r10, ror #0x3
        eors            r7, r7, r11, ror #0x4
        eors            r6, r6, r12, ror #0x5

        add             r3, #0x4
        bl              test_r8_r12_port1
        subs            r3, #0x18
        bl              test_r8_r12_port1

        subs            r3, #0x14
        bl              test_r8_r12_port2
        subs            r3, #0x14
        bl              test_r8_r12_port2

        ldmdb           r5!, {r8-r12,sp,lr}

        b               r8_r12_test_done

        .type           test_r8_r12_port1, %function
test_r8_r12_port1:
        ldm             r3!, {r8-r12}
        nop
        nop
        nop
        nop
        nop
        nop
        eors            r6, r6, r8, ror #0x1
        eors            r7, r7, r9, ror #0x2
        eors            r6, r6, r10, ror #0x3
        eors            r7, r7, r11, ror #0x4
        eors            r6, r6, r12, ror #0x5
        bx              lr

        .type           test_r8_r12_port2, %function
test_r8_r12_port2:
        ldm             r3!, {r0,r8-r12}
        nop
        nop
        nop
        nop
        nop
        nop
        eors            r6, r6, r8, ror #0x6
        eors            r7, r7, r9, ror #0x7
        eors            r6, r6, r10, ror #0x8
        eors            r7, r7, r11, ror #0x9
        eors            r6, r6, r12, ror #0x10
        bx              lr

r8_r12_test_done:

        sub             r3, #0x1C

        ldmdb           r5!, {r0}
        cmp             r0, #0x13
        beq             svc_mode
        cmp             r0, #0x1F
        beq             sys_mode
        cmp             r0, #0x17
        beq             abt_mode
        cmp             r0, #0x1B
        beq             udf_mode
        cmp             r0, #0x12
        beq             irq_mode
        cmp             r0, #0x11
        beq             fiq_mode

sys_mode:
        cps             #0x1F
        b               result_check

svc_mode:
        cps             #0x13
        b               result_check

abt_mode:
        cps             #0x17
        b               result_check

udf_mode:
        cps             #0x1B
        b               result_check

irq_mode:
        cps             #0x12
        b               result_check

fiq_mode:
        cps             #0x11

result_check:
        ldr             r12, =0xABCD0303

        ldr             r0, final_checksum_r0
        ldr             r1, final_checksum_r1
        cmp             r0, r6
        addne           r12, #0x1
        cmp             r1, r7
        addne           r12, #0x1

        mov             r0, r5

        stm             r0!, {r8-r12,sp,lr}


        mov             sp, r3
        ldm             sp!, {r2-r11}
        bl              compare_reg

        sub             sp, #0x24
        ldm             sp!, {r2-r11}
        bl              compare_reg

        sub             sp, #0x28
        ldm             sp!, {r1-r11}
        cmp             r1, r3
        addne           r12, #0x1
        bl              compare_reg

        sub             sp, #0x28
        ldm             sp!, {r1-r11}
        cmp             r1, r3
        addne           r12, #0x1
        bl              compare_reg

        ldmdb           r0!, {r8-r12,sp,lr}

        ldr             r1, =signature_p003
        ldr             r1, [r1]
        cmp             r12, r1
        bne             stl_fail

        mov             r0, #STL_OK
        b               stl_done

        .type           compare_reg, %function
compare_reg:
        cmp             r3, r5
        addne           r12, #0x1
        cmp             r5, r7
        addne           r12, #0x1
        cmp             r7, r9
        addne           r12, #0x1
        cmp             r9, r11
        addne           r12, #0x1

        cmp             r2, r4
        addne           r12, #0x1
        cmp             r4, r6
        addne           r12, #0x1
        cmp             r6, r8
        addne           r12, #0x1
        cmp             r8, r10
        addne           r12, #0x1
        bx              lr

stl_fail:
        mov             r0, #STL_FAIL

stl_done:
        pop             {r4-r12,pc}


        .type           l_test_sp, %function
l_test_sp:
        nop.w
        nop.w
        nop.w
        nop.w
        nop.w
        nop.w
l_test_sp_DI:
        usada8          r0, sp, sp, sp
        uhsax           r1, sp, sp
        eors            r6, r6, r0, ror #0x6
        eors            r7, r7, r1, ror #0x7
        bx              lr

        .type           l_test_lr, %function
l_test_lr:
        mov.w           r2, lr
        mov.w           lr, r0
        nop.w
        nop.w
        nop.w
        nop.w
        nop.w
        nop.w
l_test_lr_DI:
        usada8          r0, lr, lr, lr
        shsax           r1, lr, lr
        eors            r6, r6, r0, ror #0x8
        eors            r7, r7, r1, ror #0x9

        mov             lr, r2
        bx              lr


        .type           l_test_r8_r12, %function
l_test_r8_r12:
        nop.w
        nop.w
l_test_r8_r12_begin_DI:
        usada8          r0, r8, r8, r8
        shsax           r1, r8, r8
        eors            r6, r6, r0, ror #0xA
        eors            r7, r7, r1, ror #0xB
        usada8          r0, r9, r9, r9
        shsax           r1, r9, r9
        eors            r6, r6, r0, ror #0xC
        eors            r7, r7, r1, ror #0xD
        usada8          r0, r10, r10, r10
        uhsax           r1, r10, r10
        eors            r6, r6, r0, ror #0xE
        eors            r7, r7, r1, ror #0x1F
        usada8          r0, r11, r11, r11
        uhsax           r1, r11, r11
        eors            r6, r6, r0, ror #0x10
        eors            r7, r7, r1, ror #0x11
l_test_r8_r12_end_DI:
        usada8          r0, r12, r12, r12
        shsax           r1, r12, r12
        eors            r6, r6, r0, ror #0x12
        eors            r7, r7, r1, ror #0x13
        bx              lr


        .type           l_test_sp_lr_writes, %function
l_test_sp_lr_writes:
        mov             r1, sp
        mov             r2, lr

        ldm             r3!, {lr,sp}
        nop
        nop
        nop
        nop
        nop
        nop
        eors            r6, r6, sp, ror #0x14
        eors            r7, r7, lr, ror #0x15

        sub             r3, #0x8
        ldm             r3!, {r9,lr,sp}
        nop
        nop
        nop
        nop
        nop
        nop
        eors            r6, r6, sp, ror #0x16
        eors            r7, r7, lr, ror #0x17

        sub             r3, #12

        mov             sp, r1
        mov             lr, r2
        bx              lr

        .align 2
final_checksum_r0: .word 0x4039EF56
final_checksum_r1: .word 0xF7423819

        .end
