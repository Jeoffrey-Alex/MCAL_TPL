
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
        .arm

        .global         r5_stl_dpu_accumulate_reg
        .type           r5_stl_dpu_accumulate_reg, %function
#if defined(__clang__) && defined(__ARMCC_VERSION) /* AXERA Adapt for defalut armclang */
r5_stl_dpu_accumulate_reg:
        eor             r12, r0, ror r12
        eor             r12, r1, ror r12
        eor             r12, r2, ror r12
        eor             r12, r3, ror r12
        eor             r12, r4, ror r12
        eor             r12, r5, ror r12
        eor             r12, r6, ror r12
        eor             r12, r7, ror r12
        eor             r12, r8, ror r12
        eor             r12, r9, ror r12
        eor             r12, r10, ror r12
        eor             r12, r11, ror r12

        bx              lr
#elif defined(__GNUC__) && !defined(__clang__)   /* AXERA Adapt for GNU */
r5_stl_dpu_accumulate_reg:
        eor             r12, r12, r0, ror r12
        eor             r12, r12, r1, ror r12
        eor             r12, r12, r2, ror r12
        eor             r12, r12, r3, ror r12
        eor             r12, r12, r4, ror r12
        eor             r12, r12, r5, ror r12
        eor             r12, r12, r6, ror r12
        eor             r12, r12, r7, ror r12
        eor             r12, r12, r8, ror r12
        eor             r12, r12, r9, ror r12
        eor             r12, r12, r10, ror r12
        eor             r12, r12, r11, ror r12

        bx              lr
#endif


        .global         r5_stl_dpu_read_cflr
        .type           r5_stl_dpu_read_cflr, %function
r5_stl_dpu_read_cflr:
        STL_READ_REG    CFLR, r0
        bx              lr

        .global         r5_stl_dpu_read_actlr2
        .type           r5_stl_dpu_read_actlr2, %function
r5_stl_dpu_read_actlr2:
        STL_READ_REG    ACTLR2, r0
        bx              lr

        .global         r5_stl_dpu_read_csselr
        .type           r5_stl_dpu_read_csselr, %function
r5_stl_dpu_read_csselr:
        STL_READ_REG    CSSELR, r0
        bx              lr

        .global         r5_stl_dpu_read_sctlr
        .type           r5_stl_dpu_read_sctlr, %function
r5_stl_dpu_read_sctlr:
        STL_READ_REG    SCTLR, r0
        bx              lr

        .global         r5_stl_dpu_read_cpacr
        .type           r5_stl_dpu_read_cpacr, %function
r5_stl_dpu_read_cpacr:
        STL_READ_REG    CPACR, r0
        bx              lr

        .global         r5_stl_dpu_read_dfsr
        .type           r5_stl_dpu_read_dfsr, %function
r5_stl_dpu_read_dfsr:
        STL_READ_REG    DFSR, r0
        bx              lr

        .global         r5_stl_dpu_read_adfsr
        .type           r5_stl_dpu_read_adfsr, %function
r5_stl_dpu_read_adfsr:
        STL_READ_REG    ADFSR, r0
        bx              lr

        .global         r5_stl_dpu_read_aifsr
        .type           r5_stl_dpu_read_aifsr, %function
r5_stl_dpu_read_aifsr:
        STL_READ_REG    AIFSR, r0
        bx              lr

        .global         r5_stl_dpu_read_ifsr
        .type           r5_stl_dpu_read_ifsr, %function
r5_stl_dpu_read_ifsr:
        STL_READ_REG    IFSR, r0
        bx              lr

        .global         r5_stl_dpu_read_dfar
        .type           r5_stl_dpu_read_dfar, %function
r5_stl_dpu_read_dfar:
        STL_READ_REG    DFAR, r0
        bx              lr

        .global         r5_stl_dpu_read_ifar
        .type           r5_stl_dpu_read_ifar, %function
r5_stl_dpu_read_ifar:
        STL_READ_REG    IFAR, r0
        bx              lr

        .global         r5_stl_dpu_read_tpidrurw
        .type           r5_stl_dpu_read_tpidrurw, %function
r5_stl_dpu_read_tpidrurw:
        STL_READ_REG    TPIDRURW, r0
        bx              lr

        .global         r5_stl_dpu_read_tpidruro
        .type           r5_stl_dpu_read_tpidruro, %function
r5_stl_dpu_read_tpidruro:
        STL_READ_REG    TPIDRURO, r0
        bx              lr

        .global         r5_stl_dpu_read_tpidrprw
        .type           r5_stl_dpu_read_tpidrprw, %function
r5_stl_dpu_read_tpidrprw:
        STL_READ_REG    TPIDRPRW, r0
        bx              lr

        .global         r5_stl_dpu_read_slavepctlr
        .type           r5_stl_dpu_read_slavepctlr, %function
r5_stl_dpu_read_slavepctlr:
        STL_READ_REG    SLAVEPCTLR, r0
        bx              lr

        .global         r5_stl_dpu_read_contextidr
        .type           r5_stl_dpu_read_contextidr, %function
r5_stl_dpu_read_contextidr:
        STL_READ_REG    CONTEXTIDR, r0
        bx              lr

        .global         r5_stl_dpu_read_actlr
        .type           r5_stl_dpu_read_actlr, %function
r5_stl_dpu_read_actlr:
        STL_READ_REG    ACTLR, r0
        bx              lr



        .global         r5_stl_dpu_write_cflr
        .type           r5_stl_dpu_write_cflr, %function
r5_stl_dpu_write_cflr:
        STL_WRITE_REG   CFLR, r0
        bx              lr

        .global         r5_stl_dpu_write_actlr2
        .type           r5_stl_dpu_write_actlr2, %function
r5_stl_dpu_write_actlr2:
        STL_WRITE_REG   ACTLR2, r0
        bx              lr

        .global         r5_stl_dpu_write_csselr
        .type           r5_stl_dpu_write_csselr, %function
r5_stl_dpu_write_csselr:
        STL_WRITE_REG   CSSELR, r0
        bx              lr

        .global         r5_stl_dpu_write_sctlr
        .type           r5_stl_dpu_write_sctlr, %function
r5_stl_dpu_write_sctlr:
        STL_WRITE_REG   SCTLR, r0
        bx              lr

        .global         r5_stl_dpu_write_cpacr
        .type           r5_stl_dpu_write_cpacr, %function
r5_stl_dpu_write_cpacr:
        STL_WRITE_REG   CPACR, r0
        bx              lr

        .global         r5_stl_dpu_write_dfsr
        .type           r5_stl_dpu_write_dfsr, %function
r5_stl_dpu_write_dfsr:
        STL_WRITE_REG   DFSR, r0
        bx              lr

        .global         r5_stl_dpu_write_adfsr
        .type           r5_stl_dpu_write_adfsr, %function
r5_stl_dpu_write_adfsr:
        STL_WRITE_REG   ADFSR, r0
        bx              lr

        .global         r5_stl_dpu_write_aifsr
        .type           r5_stl_dpu_write_aifsr, %function
r5_stl_dpu_write_aifsr:
        STL_WRITE_REG   AIFSR, r0
        bx              lr

        .global         r5_stl_dpu_write_ifsr
        .type           r5_stl_dpu_write_ifsr, %function
r5_stl_dpu_write_ifsr:
        STL_WRITE_REG   IFSR, r0
        bx              lr

        .global         r5_stl_dpu_write_dfar
        .type           r5_stl_dpu_write_dfar, %function
r5_stl_dpu_write_dfar:
        STL_WRITE_REG   DFAR, r0
        bx              lr

        .global         r5_stl_dpu_write_ifar
        .type           r5_stl_dpu_write_ifar, %function
r5_stl_dpu_write_ifar:
        STL_WRITE_REG   IFAR, r0
        bx              lr

        .global         r5_stl_dpu_write_tpidrurw
        .type           r5_stl_dpu_write_tpidrurw, %function
r5_stl_dpu_write_tpidrurw:
        STL_WRITE_REG   TPIDRURW, r0
        bx              lr

        .global         r5_stl_dpu_write_tpidruro
        .type           r5_stl_dpu_write_tpidruro, %function
r5_stl_dpu_write_tpidruro:
        STL_WRITE_REG   TPIDRURO, r0
        bx              lr

        .global         r5_stl_dpu_write_tpidrprw
        .type           r5_stl_dpu_write_tpidrprw, %function
r5_stl_dpu_write_tpidrprw:
        STL_WRITE_REG   TPIDRPRW, r0
        bx              lr

        .global         r5_stl_dpu_write_slavepctlr
        .type           r5_stl_dpu_write_slavepctlr, %function
r5_stl_dpu_write_slavepctlr:
        STL_WRITE_REG   SLAVEPCTLR, r0
        bx              lr

        .global         r5_stl_dpu_write_contextidr
        .type           r5_stl_dpu_write_contextidr, %function
r5_stl_dpu_write_contextidr:
        STL_WRITE_REG   CONTEXTIDR, r0
        bx              lr

        .global         r5_stl_dpu_write_actlr
        .type           r5_stl_dpu_write_actlr, %function
r5_stl_dpu_write_actlr:
        STL_WRITE_REG   ACTLR, r0
        bx              lr

        .global         r5_stl_dpu_mac
        .type           r5_stl_dpu_mac, %function
r5_stl_dpu_mac:
        ldr             r10, =r5_stl_dpu_l_smulls_size
        ldr             r9, =r5_stl_dpu_l_smulls_data
        add             r10, r9, r10

l_smulls_loop:
        ldrd            r0, r1, [r9], 8

        smulls          r2, r3, r0, r1

        eors            r11, r11, r2, ror #0x1
        eors            r11, r11, r3, ror #0x1
        mrs             r4, apsr
        and             r4, r4, 0xF8000000
        eors            r11, r11, r4, ror #0x1

        cmp             r9, r10
        bne             l_smulls_loop


        ldr             r10, =r5_stl_dpu_l_smusdx_size
        ldr             r9, =r5_stl_dpu_l_smusdx_data
        add             r10, r9, r10

l_smusdx_loop:
        ldrd            r0, r1, [r9], 8

        smusdx          r2, r0, r1

        eors            r11, r11, r2, ror #0x1

        cmp             r9, r10
        bne             l_smusdx_loop


        ldr             r10, =r5_stl_dpu_l_smmlsr_size
        ldr             r9, =r5_stl_dpu_l_smmlsr_data
        add             r10, r9, r10

l_smmlsr_loop:
        ldrd            r0, r1, [r9], 8
        ldr             r2, [r9], 4

        smmlsr          r3, r0, r1, r2

        eors            r11, r11, r3, ror #0x1

        cmp             r9, r10
        bne             l_smmlsr_loop


        ldr             r10, =r5_stl_dpu_l_usad8_size
        ldr             r9, =r5_stl_dpu_l_usad8_data
        add             r10, r9, r10

l_usad8_loop:
        ldrd            r0, r1, [r9], 8

        usad8           r2, r0, r1

        eors            r11, r11, r2, ror #0x1

        cmp             r9, r10
        bne             l_usad8_loop


        ldr             r10, =r5_stl_dpu_l_smulwb_size
        ldr             r9, =r5_stl_dpu_l_smulwb_data
        add             r10, r9, r10

l_smulwb_loop:
        ldrd            r0, r1, [r9], 8

        smulwb          r2, r0, r1

        eors            r11, r11, r2, ror #0x1

        cmp             r9, r10
        bne             l_smulwb_loop


        ldr             r10, =r5_stl_dpu_l_smlatb_size
        ldr             r9, =r5_stl_dpu_l_smlatb_data
        add             r10, r9, r10

l_smlatb_loop:
        ldrd            r0, r1, [r9], 8
        ldr             r2, [r9], 4

        msr             cpsr_f, 0
        smlatb          r3, r0, r1, r2

        eors            r11, r11, r3, ror #0x1
        mrs             r4, apsr
        and             r4, r4, 0xF8000000
        eors            r11, r11, r4, ror #0x1

        cmp             r9, r10
        bne             l_smlatb_loop


        ldr             r10, =r5_stl_dpu_l_smlabt_size
        ldr             r9, =r5_stl_dpu_l_smlabt_data
        add             r10, r9, r10

l_smlabt_loop:
        ldrd            r0, r1, [r9], 8
        ldr             r2, [r9], 4

        msr             cpsr_f, 0
        smlabt          r3, r0, r1, r2

        eors            r11, r11, r3, ror #0x1
        mrs             r4, apsr
        and             r4, r4, 0xF8000000
        eors            r11, r11, r4, ror #0x1

        cmp             r9, r10
        bne             l_smlabt_loop


        movw            r0, 0xC584
        movt            r0, 0x0FA7
        cmp             r0, r11
        addne           r5, #0x1

        bx              lr

        .global         r5_stl_dpu_mac_port
        .type           r5_stl_dpu_mac_port, %function
r5_stl_dpu_mac_port:
        ldr             r10, =r5_stl_dpu_l_smulls_size
        ldr             r9, =r5_stl_dpu_l_smulls_data
        add             r10, r9, r10

l_smulls_port_loop:
        ldrd            r0, r1, [r9], 8

        smulls          r2, r3, r1, r0

        eors            r11, r11, r2, ror #0x1
        eors            r11, r11, r3, ror #0x1
        mrs             r4, apsr
        and             r4, r4, 0xF8000000
        eors            r11, r11, r4, ror #0x1

        cmp             r9, r10
        bne             l_smulls_port_loop


        ldr             r10, =r5_stl_dpu_l_smusdx_size
        ldr             r9, =r5_stl_dpu_l_smusdx_data
        add             r10, r9, r10

l_smusdx_port_loop:
        ldrd            r0, r1, [r9], 8

        smusdx          r2, r1, r0

        eors            r11, r11, r2, ror #0x1

        cmp             r9, r10
        bne             l_smusdx_port_loop


        ldr             r10, =r5_stl_dpu_l_smmlsr_size
        ldr             r9, =r5_stl_dpu_l_smmlsr_data
        add             r10, r9, r10

l_smmlsr_port_loop:
        ldrd            r0, r1, [r9], 8
        ldr             r2, [r9], 4

        smmlsr          r3, r1, r0, r2

        eors            r11, r11, r3, ror #0x1

        cmp             r9, r10
        bne             l_smmlsr_port_loop


        ldr             r10, =r5_stl_dpu_l_usad8_size
        ldr             r9, =r5_stl_dpu_l_usad8_data
        add             r10, r9, r10

l_usad8_port_loop:
        ldrd            r0, r1, [r9], 8

        usad8           r2, r1, r0

        eors            r11, r11, r2, ror #0x1

        cmp             r9, r10
        bne             l_usad8_port_loop


        ldr             r10, =r5_stl_dpu_l_smulwb_size
        ldr             r9, =r5_stl_dpu_l_smulwb_data
        add             r10, r9, r10

l_smulwb_port_loop:
        ldrd            r0, r1, [r9], 8

        smulwb          r2, r1, r0

        eors            r11, r11, r2, ror #0x1

        cmp             r9, r10
        bne             l_smulwb_port_loop


        ldr             r10, =r5_stl_dpu_l_smlatb_size
        ldr             r9, =r5_stl_dpu_l_smlatb_data
        add             r10, r9, r10

l_smlatb_port_loop:
        ldrd            r0, r1, [r9], 8
        ldr             r2, [r9], 4

        msr             cpsr_f, 0
        smlatb          r3, r1, r0, r2

        eors            r11, r11, r3, ror #0x1
        mrs             r4, apsr
        and             r4, r4, 0xF8000000
        eors            r11, r11, r4, ror #0x1

        cmp             r9, r10
        bne             l_smlatb_port_loop


        ldr             r10, =r5_stl_dpu_l_smlabt_size
        ldr             r9, =r5_stl_dpu_l_smlabt_data
        add             r10, r9, r10

l_smlabt_port_loop:
        ldrd            r0, r1, [r9], 8
        ldr             r2, [r9], 4

        msr             cpsr_f, 0
        smlabt          r3, r1, r0, r2

        eors            r11, r11, r3, ror #0x1
        mrs             r4, apsr
        and             r4, r4, 0xF8000000
        eors            r11, r11, r4, ror #0x1

        cmp             r9, r10
        bne             l_smlabt_port_loop


        movw            r0, 0x5338
        movt            r0, 0x62DA
        cmp             r0, r11
        addne           r5, #0x1

        bx              lr

        .global         r5_stl_dpu_mac_inv
        .type           r5_stl_dpu_mac_inv, %function
r5_stl_dpu_mac_inv:
        ldr             r10, =r5_stl_dpu_l_smulls_size
        ldr             r9, =r5_stl_dpu_l_smulls_data
        add             r10, r9, r10

l_smulls_inv_loop:
        ldrd            r0, r1, [r9], 8

        mvn             r0, r0
        mvn             r1, r1
        smulls          r2, r3, r0, r1

        eors            r11, r11, r2, ror #0x1
        eors            r11, r11, r3, ror #0x1
        mrs             r4, apsr
        and             r4, r4, 0xF8000000
        eors            r11, r11, r4, ror #0x1

        cmp             r9, r10
        bne             l_smulls_inv_loop


        ldr             r10, =r5_stl_dpu_l_smusdx_size
        ldr             r9, =r5_stl_dpu_l_smusdx_data
        add             r10, r9, r10

l_smusdx_inv_loop:
        ldrd            r0, r1, [r9], 8

        mvn             r0, r0
        mvn             r1, r1
        smusdx          r2, r0, r1

        eors            r11, r11, r2, ror #0x1

        cmp             r9, r10
        bne             l_smusdx_inv_loop


        ldr             r10, =r5_stl_dpu_l_smmlsr_size
        ldr             r9, =r5_stl_dpu_l_smmlsr_data
        add             r10, r9, r10

l_smmlsr_inv_loop:
        ldrd            r0, r1, [r9], 8
        ldr             r2, [r9], 4

        mvn             r0, r0
        mvn             r1, r1
        smmlsr          r3, r0, r1, r2

        eors            r11, r11, r3, ror #0x1

        cmp             r9, r10
        bne             l_smmlsr_inv_loop


        ldr             r10, =r5_stl_dpu_l_usad8_size
        ldr             r9, =r5_stl_dpu_l_usad8_data
        add             r10, r9, r10

l_usad8_inv_loop:
        ldrd            r0, r1, [r9], 8

        mvn             r0, r0
        mvn             r1, r1
        usad8           r2, r0, r1

        eors            r11, r11, r2, ror #0x1

        cmp             r9, r10
        bne             l_usad8_inv_loop


        ldr             r10, =r5_stl_dpu_l_smulwb_size
        ldr             r9, =r5_stl_dpu_l_smulwb_data
        add             r10, r9, r10

l_smulwb_inv_loop:
        ldrd            r0, r1, [r9], 8

        mvn             r0, r0
        mvn             r1, r1
        smulwb          r2, r0, r1

        eors            r11, r11, r2, ror #0x1

        cmp             r9, r10
        bne             l_smulwb_inv_loop


        ldr             r10, =r5_stl_dpu_l_smlatb_size
        ldr             r9, =r5_stl_dpu_l_smlatb_data
        add             r10, r9, r10

l_smlatb_inv_loop:
        ldrd            r0, r1, [r9], 8
        ldr             r2, [r9], 4

        mvn             r0, r0
        mvn             r1, r1
        msr             cpsr_f, 0
        smlatb          r3, r0, r1, r2

        eors            r11, r11, r3, ror #0x1
        mrs             r4, apsr
        and             r4, r4, 0xF8000000
        eors            r11, r11, r4, ror #0x1

        cmp             r9, r10
        bne             l_smlatb_inv_loop


        ldr             r10, =r5_stl_dpu_l_smlabt_size
        ldr             r9, =r5_stl_dpu_l_smlabt_data
        add             r10, r9, r10

l_smlabt_inv_loop:
        ldrd            r0, r1, [r9], 8
        ldr             r2, [r9], 4

        mvn             r0, r0
        mvn             r1, r1
        msr             cpsr_f, 0
        smlabt          r3, r0, r1, r2

        eors            r11, r11, r3, ror #0x1
        mrs             r4, apsr
        and             r4, r4, 0xF8000000
        eors            r11, r11, r4, ror #0x1

        cmp             r9, r10
        bne             l_smlabt_inv_loop


        movw            r0, 0x87E1
        movt            r0, 0x6F0A
        cmp             r0, r11
        addne           r5, #0x1

        bx              lr

        .global         r5_stl_dpu_mac_port_inv
        .type           r5_stl_dpu_mac_port_inv, %function
r5_stl_dpu_mac_port_inv:
        ldr             r10, =r5_stl_dpu_l_smulls_size
        ldr             r9, =r5_stl_dpu_l_smulls_data
        add             r10, r9, r10

l_smulls_port_inv_loop:
        ldrd            r0, r1, [r9], 8

        mvn             r0, r0
        mvn             r1, r1
        smulls          r2, r3, r1, r0

        eors            r11, r11, r2, ror #0x1
        eors            r11, r11, r3, ror #0x1
        mrs             r4, apsr
        and             r4, r4, 0xF8000000
        eors            r11, r11, r4, ror #0x1

        cmp             r9, r10
        bne             l_smulls_port_inv_loop


        ldr             r10, =r5_stl_dpu_l_smusdx_size
        ldr             r9, =r5_stl_dpu_l_smusdx_data
        add             r10, r9, r10

l_smusdx_port_inv_loop:
        ldrd            r0, r1, [r9], 8

        mvn             r0, r0
        mvn             r1, r1
        smusdx          r2, r1, r0

        eors            r11, r11, r2, ror #0x1

        cmp             r9, r10
        bne             l_smusdx_port_inv_loop


        ldr             r10, =r5_stl_dpu_l_smmlsr_size
        ldr             r9, =r5_stl_dpu_l_smmlsr_data
        add             r10, r9, r10

l_smmlsr_port_inv_loop:
        ldrd            r0, r1, [r9], 8
        ldr             r2, [r9], 4

        mvn             r0, r0
        mvn             r1, r1
        smmlsr          r3, r1, r0, r2

        eors            r11, r11, r3, ror #0x1

        cmp             r9, r10
        bne             l_smmlsr_port_inv_loop


        ldr             r10, =r5_stl_dpu_l_usad8_size
        ldr             r9, =r5_stl_dpu_l_usad8_data
        add             r10, r9, r10

l_usad8_port_inv_loop:
        ldrd            r0, r1, [r9], 8

        mvn             r0, r0
        mvn             r1, r1
        usad8           r2, r1, r0

        eors            r11, r11, r2, ror #0x1

        cmp             r9, r10
        bne             l_usad8_port_inv_loop


        ldr             r10, =r5_stl_dpu_l_smulwb_size
        ldr             r9, =r5_stl_dpu_l_smulwb_data
        add             r10, r9, r10

l_smulwb_port_inv_loop:
        ldrd            r0, r1, [r9], 8

        mvn             r0, r0
        mvn             r1, r1
        smulwb          r2, r1, r0

        eors            r11, r11, r2, ror #0x1

        cmp             r9, r10
        bne             l_smulwb_port_inv_loop


        ldr             r10, =r5_stl_dpu_l_smlatb_size
        ldr             r9, =r5_stl_dpu_l_smlatb_data
        add             r10, r9, r10

l_smlatb_port_inv_loop:
        ldrd            r0, r1, [r9], 8
        ldr             r2, [r9], 4

        mvn             r0, r0
        mvn             r1, r1
        msr             cpsr_f, 0
        smlatb          r3, r1, r0, r2

        eors            r11, r11, r3, ror #0x1
        mrs             r4, apsr
        and             r4, r4, 0xF8000000
        eors            r11, r11, r4, ror #0x1

        cmp             r9, r10
        bne             l_smlatb_port_inv_loop


        ldr             r10, =r5_stl_dpu_l_smlabt_size
        ldr             r9, =r5_stl_dpu_l_smlabt_data
        add             r10, r9, r10

l_smlabt_port_inv_loop:
        ldrd            r0, r1, [r9], 8
        ldr             r2, [r9], 4

        mvn             r0, r0
        mvn             r1, r1
        msr             cpsr_f, 0
        smlabt          r3, r1, r0, r2

        eors            r11, r11, r3, ror #0x1
        mrs             r4, apsr
        and             r4, r4, 0xF8000000
        eors            r11, r11, r4, ror #0x1

        cmp             r9, r10
        bne             l_smlabt_port_inv_loop


        movw            r0, 0x43BE
        movt            r0, 0x1278
        cmp             r0, r11
        addne           r5, #0x1

        bx              lr

        .end
