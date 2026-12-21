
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

        .global         r5_stl_dpu_diagnose_p007
        .type           r5_stl_dpu_diagnose_p007, %function

        .arm
r5_stl_dpu_diagnose_p007:

        push            {r4-r12,lr}

        ldr             r5, =0xABCD0707

        mov             r7, r0
        cmp             r7, #0x0
        beq             valid_fpu_cfg
        cmp             r7, #0x1
        beq             valid_fpu_cfg
        add             r5, #0x1

valid_fpu_cfg:
        ldr             r0, =0x00000000
        ldr             r1, =0xFFFFFFFF


        STL_WRITE_REG   DFSR, r1
        STL_READ_REG    DFSR, r2
        mov             r3, #0x1C0F
        cmp             r3, r2
        addne           r5, #0x1

        STL_WRITE_REG   DFSR, r0
        STL_READ_REG    DFSR, r2
        cmp             r2, #0x0
        addne           r5, #0x1



        STL_WRITE_REG   ADFSR, r1
        STL_READ_REG    ADFSR, r2
        ldr             r3, =0x0FF03FE0
        cmp             r3, r2
        addne           r5, #0x1

        STL_WRITE_REG   ADFSR, r0
        STL_READ_REG    ADFSR, r2
        cmp             r2, #0x0
        addne           r5, #0x1


        STL_WRITE_REG   AIFSR, r1
        STL_READ_REG    AIFSR, r2
        ldr             r3, =0x0FE00000
        cmp             r3, r2
        addne           r5, #0x1

        STL_WRITE_REG   AIFSR, r0
        STL_READ_REG    AIFSR, r2
        cmp             r2, #0x0
        addne           r5, #0x1


        STL_WRITE_REG   IFSR, r1
        STL_READ_REG    IFSR, r2
        ldr             r3, =0x140F
        cmp             r3, r2
        addne           r5, #0x1

        STL_WRITE_REG   IFSR, r0
        STL_READ_REG    IFSR, r2
        cmp             r2, #0x0
        addne           r5, #0x1


        STL_WRITE_REG   DFAR, r1
        STL_READ_REG    DFAR, r2
        ldr             r3, =0xFFFFFFFF
        cmp             r3, r2
        addne           r5, #0x1

        STL_WRITE_REG   DFAR, r0
        STL_READ_REG    DFAR, r2
        cmp             r2, #0x0
        addne           r5, #0x1


        STL_WRITE_REG   IFAR, r1
        STL_READ_REG    IFAR, r2
        ldr             r3, =0xFFFFFFFF
        cmp             r3, r2
        addne           r5, #0x1

        STL_WRITE_REG   IFAR, r0
        STL_READ_REG    IFAR, r2
        cmp             r2, #0x0
        addne           r5, #0x1


        STL_WRITE_REG   TPIDRURW, r1
        STL_READ_REG    TPIDRURW, r2
        ldr             r3, =0xFFFFFFFF
        cmp             r3, r2
        addne           r5, #0x1

        STL_WRITE_REG   TPIDRURW, r0
        STL_READ_REG    TPIDRURW, r2
        cmp             r2, #0x0
        addne           r5, #0x1


        STL_WRITE_REG   TPIDRURO, r1
        STL_READ_REG    TPIDRURO, r2
        ldr             r3, =0xFFFFFFFF
        cmp             r3, r2
        addne           r5, #0x1

        STL_WRITE_REG   TPIDRURO, r0
        STL_READ_REG    TPIDRURO, r2
        cmp             r2, #0x0
        addne           r5, #0x1


        STL_WRITE_REG   TPIDRPRW, r1
        STL_READ_REG    TPIDRPRW, r2
        ldr             r3, =0xFFFFFFFF
        cmp             r3, r2
        addne           r5, #0x1

        STL_WRITE_REG   TPIDRPRW, r0
        STL_READ_REG    TPIDRPRW, r2
        cmp             r2, #0x0
        addne           r5, #0x1


        STL_WRITE_REG   CONTEXTIDR, r1
        STL_READ_REG    CONTEXTIDR, r2
        ldr             r3, =0xFFFFFFFF
        cmp             r3, r2
        addne           r5, #0x1

        STL_WRITE_REG   CONTEXTIDR, r0
        STL_READ_REG    CONTEXTIDR, r2
        cmp             r2, #0x0
        addne           r5, #0x1



        STL_READ_REG    MIDR, r2
        ldr             r3, =0x411FC153

        mov             r6, #0x1
        bic             r3, r6
        bic             r2, r6

        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    CTR, r2
        ldr             r3, =0x8003C003
        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    REVIDR, r2
        ldr             r3, =0x411FC153

        mov             r6, #0x1
        bic             r3, r6
        bic             r2, r6

        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    ID_PFR0, r2
        ldr             r3, =0x131
        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    ID_PFR1, r2
        ldr             r3, =0x1
        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    ID_DFR0, r2
        ldr             r3, =0x00010400
        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    ID_AFR0, r2
        ldr             r3, =0x0
        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    ID_MMFR0, r2
        ldr             r3, =0x00210030
        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    ID_MMFR1, r2
        cmp             r2, #0x0
        addne           r5, #0x1


        STL_READ_REG    ID_MMFR2, r2
        ldr             r3, =0x01200000
        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    ID_MMFR3, r2
        ldr             r3, =0x00000211
        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    ID_ISAR0, r2
        ldr             r3, =0x02101111
        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    ID_ISAR1, r2
        ldr             r3, =0x13112111
        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    ID_ISAR2, r2
        ldr             r3, =0x21232141
        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    ID_ISAR3, r2
        ldr             r3, =0x01112131
        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    ID_ISAR4, r2
        ldr             r3, =0x00010142
        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    ID_ISAR5, r2
        ldr             r3, =0x0
        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    IDCR3, r2
        ldr             r3, =0x411FC153

        mov             r6, #0x1
        bic             r3, r6
        bic             r2, r6

        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    IDCR7, r2
        ldr             r3, =0x411FC153

        mov             r6, #0x1
        bic             r3, r6
        bic             r2, r6

        cmp             r3, r2
        addne           r5, #0x1


        STL_READ_REG    TCMSR, r2
        ldr             r3, =0x00010001
        cmp             r3, r2
        addne           r5, #0x1

        ldr             r1, =signature_p007
        ldr             r1, [r1]
        cmp             r5, r1
        bne             stl_fail

        mov             r0, #STL_OK
        b               stl_done

stl_fail:
        mov             r0, #STL_FAIL

stl_done:
        pop             {r4-r12,pc}

        .end
