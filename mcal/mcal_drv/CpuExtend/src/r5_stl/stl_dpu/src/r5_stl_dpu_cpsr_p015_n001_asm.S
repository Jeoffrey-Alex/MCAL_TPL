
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
        #define         FIQ 0x11
        #define         IRQ 0x12
        #define         SVC 0x13
        #define         ABT 0x17
        #define         UDF 0x1B
        #define         SYS 0x1F

        .syntax         unified

        .section        .text

        .global         r5_stl_dpu_diagnose_p015
        .type           r5_stl_dpu_diagnose_p015, %function
        .thumb

r5_stl_dpu_diagnose_p015:

        push            {r4-r12,lr}

        ldr             r7, =0xABCD1515

        mrs             r3, cpsr

        mrs             r1, cpsr
        lsls            r1, #27
        lsrs            r1, #27
        stmia           r0!, {r1}


        cps             #FIQ
        bl              bitbash_spsr

        cps             #IRQ
        bl              bitbash_spsr

        cps             #SVC
        bl              bitbash_spsr

        cps             #ABT
        bl              bitbash_spsr

        cps             #UDF
        bl              bitbash_spsr


        cps             #SYS

        mrs             r8, cpsr
        lsls            r8, #23
        bcs             load_data_be

load_data_le:
        ldr             r4, =data_le
        b               load_data_done
load_data_be:
        ldr             r4, =data_be
load_data_done:

        STL_READ_REG    SCTLR, r8
        ldr             r9, =0x08000000
        and             r8, r9
        lsr             r8, #21

        ldr             r6, =0xFFFFFFFF
        msr             cpsr_fsxc, r6
        ldr             r4, [r4]
        bic             r4, r8
        iteee           vs
        mrsvs           r11, cpsr
        addvc           r7, #0x1
        addvc           r7, #0x1
        addvc           r7, #0x1
        cmp             r11, r4
        it              ne
        addne           r7, #0x1

        ldr             r6, =0xFFFFFFFF
        msr             cpsr_fsxc, r6
        iteee           ge
        mrsge           r11, cpsr
        addlt           r7, #0x1
        addlt           r7, #0x1
        addlt           r7, #0x1
        cmp             r11, r4
        it              ne
        addne           r7, #0x1


        mov             r6, #0x1C0
        msr             cpsr_fsxc, r6
        mrs             r11, cpsr
        mov             r6, #0x1DF
        bic             r6, r8
        cmp             r11, r6
        it              ne
        addne           r7, #0x1

        ldmdb           r0!, {r1}
        cmp             r1, #0x13
        beq             svc_mode
        cmp             r1, #0x1F
        beq             sys_mode
        cmp             r1, #0x17
        beq             abt_mode
        cmp             r1, #0x1B
        beq             udf_mode
        cmp             r1, #0x12
        beq             irq_mode
        cmp             r1, #0x11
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
        msr             cpsr_fsxc, r3

        ldr             r1, =signature_p015
        ldr             r1, [r1]
        cmp             r7, r1
        bne             stl_fail

        mov             r0, #STL_OK
        b               stl_done

stl_fail:
        mov             r0, #STL_FAIL

stl_done:
        pop             {r4-r12,pc}

        .type           check_spsr, %function
check_spsr:
        push            {lr}
        msr             spsr_fsxc, r6
        mrs             r5, spsr
        cmp             r5, r6
        it              ne
        addne           r7, #0x1
        pop             {pc}

        .type           bitbash_spsr, %function
bitbash_spsr:
        push            {lr}
        mrs             r1, spsr
        stmia           r0!, {r1}
        mov             r6, #0x10
        bl              check_spsr
        ldr             r6, =0xFE0FFFFF
        bl              check_spsr
        ldmdb           r0!, {r1}
        msr             spsr_fsxc, r1
        pop             {pc}

        .align          2
data_le:.word           0xDF030FF8
data_be:.word           0xF80F03DF

        .end
