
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

        .global         r5_stl_dpu_diagnose_p001
        .type           r5_stl_dpu_diagnose_p001, %function



        .thumb

r5_stl_dpu_diagnose_p001:
        push            {r4-r12,lr}

        movs            r11, 0

        ldr             r5, =0xABCD0101

        cmp             r0, #0x0
        beq             iter0_sdiv_test
        cmp             r0, #0x1
        beq             iter1_udiv_test
        add             r5, #0x1

iter0_sdiv_test:
        ldr             r10, =l_sdiv_size
        ldr             r9, =l_sdiv_data
        add             r10, r9, r10

l_sdiv_loop:
        ldrd            r0, r1, [r9], 8

        sdiv            r2, r0, r1

        eors            r11, r11, r2, ror #0x1

        cmp             r9, r10
        bne             l_sdiv_loop

        ldr             r0, =0x7F4A7C8A
        cmp             r0, r11
        it              ne
        addne           r5, #0x1
        b               check_result

iter1_udiv_test:
        ldr             r10, =l_udiv_size
        ldr             r9, =l_udiv_data
        add             r10, r9, r10

l_udiv_loop:
        ldrd            r0, r1, [r9], 8

        udiv            r2, r0, r1

        eors            r11, r11, r2, ror #0x1

        cmp             r9, r10
        bne             l_udiv_loop

        ldr             r0, =0x005F2955
        cmp             r0, r11
        it              ne
        addne           r5, #0x1
        b               check_result


check_result:
        it              ne
        addne           r5, #0x1

        ldr             r1, =signature_p001
        ldr             r1, [r1]
        cmp             r5, r1
        bne             stl_fail

        mov             r0, #STL_OK
        b               stl_done


stl_fail:
        mov             r0, #STL_FAIL

stl_done:
        pop             {r4-r12,pc}


        .equ            l_sdiv_size, (93 * 8)
        .equ            l_udiv_size, (144 * 8)

        .balign         4
        .ltorg
l_sdiv_data:
        .word           0x10D80100
        .word           0x00000015
        .word           0x00048041
        .word           0x0000000A
        .word           0xFFFFEF20
        .word           0xFFFFF808
        .word           0x0C040004
        .word           0xFFFFF7F0
        .word           0xFFFFC000
        .word           0x00002002
        .word           0x0000005D
        .word           0x00000001
        .word           0xBFFFFFF1
        .word           0xFFEF5C18
        .word           0x80000000
        .word           0xFFFF7F80
        .word           0xBFFFBF7C
        .word           0xE0000000
        .word           0xEFFFFFE1
        .word           0xFFFFFFEC
        .word           0x0001C328
        .word           0x00009663
        .word           0x60000000
        .word           0xE07FFF80
        .word           0x00006FFE
        .word           0x00007000
        .word           0xFFFB0004
        .word           0xFFFD0000
        .word           0xDFFFFF02
        .word           0xFFFFFF80
        .word           0x00000020
        .word           0xFFFFFFF8
        .word           0x02000002
        .word           0x0000000F
        .word           0x1E63721D
        .word           0x00ACE067
        .word           0x017F6245
        .word           0xFFE80000
        .word           0x00000008
        .word           0xFF7FFFFF
        .word           0x00019CE6
        .word           0x000089A6
        .word           0x000011F1
        .word           0xFFFFFC00
        .word           0xFFFFFE20
        .word           0xFFFFFF20
        .word           0x5800006C
        .word           0x01F001A2
        .word           0xE03FE000
        .word           0xF3FFF3D8
        .word           0xFFFFFFFC
        .word           0xFFFFFFFD
        .word           0xFFFDFFFE
        .word           0x00008001
        .word           0x754600C7
        .word           0x754600C6
        .word           0x00000420
        .word           0x000000F0
        .word           0x18055FD6
        .word           0x1805700B
        .word           0x00000454
        .word           0x00000A0A
        .word           0x000006D7
        .word           0x000006E5
        .word           0x00000002
        .word           0xFFFFFFFD
        .word           0x000D0258
        .word           0x0000000D
        .word           0x00000401
        .word           0xFFFFFE80
        .word           0x00030012
        .word           0xFFFF2000
        .word           0xFFE00000
        .word           0xFFEFFFAA
        .word           0x3CE9881E
        .word           0x3CE98855
        .word           0xFFFFFFE1
        .word           0xFFFFFFF9
        .word           0x018F2001
        .word           0x000FF6F9
        .word           0xFDFF8200
        .word           0xFF200000
        .word           0x7800000B
        .word           0xAFFFFFFE
        .word           0x053FEFFD
        .word           0x0540083C
        .word           0x24000000
        .word           0x02020000
        .word           0x00000454
        .word           0x00000A0A
        .word           0xE0400000
        .word           0xF3FFF800
        .word           0xFE000000
        .word           0xFFFFF800
        .word           0x0030608D
        .word           0x00005834
        .word           0x0000002A
        .word           0xFFFFFFF2
        .word           0x80080000
        .word           0xC6000002
        .word           0x00040004
        .word           0xFEFFDFFD
        .word           0x000007F5
        .word           0x00000068
        .word           0x76BFFFFF
        .word           0x04C00000
        .word           0xA1FF00C0
        .word           0xE0000300
        .word           0x00000000
        .word           0x00020000
        .word           0x57FFFFFF
        .word           0x58000001
        .word           0xFEFFFF40
        .word           0xFFC00000
        .word           0xFFC80000
        .word           0xFFF00004
        .word           0xFFFFFFFE
        .word           0x00000001
        .word           0x02040088
        .word           0xFFFFFFC0
        .word           0x00000007
        .word           0xFFFFFFFE
        .word           0xFFFF3000
        .word           0xFFFFF008
        .word           0x0000000A
        .word           0xFFFFFDFD
        .word           0xFFFFA000
        .word           0xFFFFEC00
        .word           0xFF808000
        .word           0xFFCF7FD8
        .word           0x00000520
        .word           0xFFFFFD00
        .word           0xFFFFFFF0
        .word           0xFFFFFFF8
        .word           0xCFC00000
        .word           0xF8000000
        .word           0xFF800080
        .word           0xFFCB7FD8
        .word           0xFD000000
        .word           0xFF800000
        .word           0x00040007
        .word           0xFFFE0010
        .word           0xFFFFF400
        .word           0xFFFFFC50
        .word           0x0000808A
        .word           0x00008021
        .word           0xFFFFF880
        .word           0xFFFFFC80
        .word           0xFFFFFFF4
        .word           0x00000003
        .word           0xFFFF0F4F
        .word           0xFFFFAFC5
        .word           0x00B81081
        .word           0x003D5AD5
        .word           0xFFFE2000
        .word           0xFFFF4000
        .word           0x0000783F
        .word           0x00003754
        .word           0x0000000A
        .word           0xFFFFFFFC
        .word           0x00000661
        .word           0x00000668
        .word           0x20040000
        .word           0xFFFFFFE0
        .word           0xFC000000
        .word           0xFD800000
        .word           0xE0010001
        .word           0xF8100000
        .word           0x00000000
        .word           0x00020000
        .word           0xFFE40000
        .word           0xFFF60000
        .word           0xC0000000
        .word           0xD607FE40
        .word           0xFF801000
        .word           0xFFCF7FD8
        .word           0xFF800800
        .word           0xFFCF7FD8
        .word           0xFF804000
        .word           0xFFCF7FD8
        .word           0xFFFFFF88
        .word           0xFFFFFFD8
        .word           0x88000000
        .word           0xCBFFBF00
        .word           0x00010EE2
        .word           0x00008B40

        .balign         4
l_udiv_data:
        .word           0x001A0090
        .word           0x0000BE30
        .word           0x011FC310
        .word           0x000010DB
        .word           0x794B6D66
        .word           0x286E79CD
        .word           0x1BC7F7F0
        .word           0x0000044B
        .word           0x00001BAC
        .word           0x000003F4
        .word           0x8A000000
        .word           0x00098000
        .word           0x35FFFFFC
        .word           0x09000000
        .word           0x6A48AC17
        .word           0x236D8EB2
        .word           0x6BFFFFFC
        .word           0x24000004
        .word           0x80000400
        .word           0x80000001
        .word           0x23623FEB
        .word           0x2362406B
        .word           0xCC00453F
        .word           0x660022A0
        .word           0x7927C4CC
        .word           0x286296F1
        .word           0x39743B99
        .word           0x01A43C37
        .word           0x0B555CED
        .word           0x03C71EFF
        .word           0xF14B85DA
        .word           0x0947D3EB
        .word           0x000817F2
        .word           0x000817F2
        .word           0x0000F6BB
        .word           0x00000836
        .word           0xE300813A
        .word           0x00F8F140
        .word           0x00000631
        .word           0x00000004
        .word           0x0002F565
        .word           0x0002F56D
        .word           0x00000EF6
        .word           0x000004FD
        .word           0x00005586
        .word           0x00001C82
        .word           0x0060402B
        .word           0x00000006
        .word           0x05225B87
        .word           0x05225B82
        .word           0x00003973
        .word           0x00000835
        .word           0x001A8874
        .word           0x0001657F
        .word           0x7422F1CA
        .word           0x26B65092
        .word           0x3DB5C1F6
        .word           0x00041D2F
        .word           0x844C440A
        .word           0x0EB323FF
        .word           0x0342BAB6
        .word           0x01163E3D
        .word           0x0015DE00
        .word           0x00006530
        .word           0x00075005
        .word           0x000086DA
        .word           0x75098A8E
        .word           0x27032E2E
        .word           0xC70BE570
        .word           0x27CF2DE4
        .word           0xD4E2802C
        .word           0x0B345798
        .word           0x535DFCF7
        .word           0x535E0000
        .word           0x01D1DD61
        .word           0x00002436
        .word           0x00E6C000
        .word           0x004CEAC5
        .word           0x006C5282
        .word           0x0015AA17
        .word           0x7F62DA3E
        .word           0x2A7648C0
        .word           0x000FFBF0
        .word           0x000FFBF0
        .word           0x947FFFFE
        .word           0x06C00000
        .word           0x6122682E
        .word           0x2060CD64
        .word           0x000D440F
        .word           0x000D440F
        .word           0xF6CEF790
        .word           0x097E2009
        .word           0x000007BA
        .word           0x000003DA
        .word           0xEDDC7CAA
        .word           0xEE440DAA
        .word           0x05F00511
        .word           0x00000009
        .word           0x77A5D001
        .word           0x0001117B
        .word           0x57DBD5DD
        .word           0x0EA4A3A5
        .word           0x8FFFE800
        .word           0x900022F5
        .word           0x5CBF1003
        .word           0x0204274E
        .word           0x448008FF
        .word           0x44800900
        .word           0x5F1CBA67
        .word           0x200988F6
        .word           0x7B23137E
        .word           0x290C5680
        .word           0x6DC2F1C5
        .word           0x24965096
        .word           0x06F00531
        .word           0x00929380
        .word           0x895BCF54
        .word           0x1B78C311
        .word           0xBCB5D48C
        .word           0x08346D6D
        .word           0x001D1EFF
        .word           0x001D1F80
        .word           0x1BC40001
        .word           0x0000ECDF
        .word           0xE2628BE8
        .word           0x06DC32C9
        .word           0x41330610
        .word           0x00FB8479
        .word           0x0000DF61
        .word           0x00004A76
        .word           0x00000004
        .word           0x00000001
        .word           0x30407FA3
        .word           0x09A68005
        .word           0x6A298EC5
        .word           0x23632F97
        .word           0x98FE3DF1
        .word           0x1E993F97
        .word           0x173EC603
        .word           0x00393373
        .word           0x72E3177E
        .word           0x264B4C80
        .word           0x07100001
        .word           0x00C80001
        .word           0x00003DDB
        .word           0x00000405
        .word           0x46DD130F
        .word           0x0202A664
        .word           0x0457FF0E
        .word           0x022C0086
        .word           0x80000200
        .word           0x00000000
        .word           0x00000033
        .word           0x00000005
        .word           0x88300000
        .word           0xA0000004
        .word           0x00000012
        .word           0x00000001
        .word           0x80000000
        .word           0x80000001
        .word           0x00002EB0
        .word           0x00000025
        .word           0x17FCEE60
        .word           0x022E4437
        .word           0x4934DBCB
        .word           0x4934DBC8
        .word           0x00294E41
        .word           0x0001CBCE
        .word           0x3C92BE66
        .word           0x01606D0E
        .word           0xE2800001
        .word           0xE2800000
        .word           0x0687470F
        .word           0x002523B5
        .word           0xA9F901E0
        .word           0x00061209
        .word           0xF735AC0A
        .word           0x52673959
        .word           0x000002A8
        .word           0x00000022
        .word           0x9F85D480
        .word           0x0000EDFC
        .word           0x941A15CF
        .word           0x1074AD17
        .word           0x72E7822E
        .word           0x264D2601
        .word           0xDE9962AD
        .word           0x4A3320E5
        .word           0x7F934B44
        .word           0x02741010
        .word           0x00017FF7
        .word           0x00018004
        .word           0x0027FFEF
        .word           0x00280008
        .word           0x0489409E
        .word           0x04894091
        .word           0x01008093
        .word           0x0080404B
        .word           0x053F6A2A
        .word           0x05412A29
        .word           0x0002F76C
        .word           0x00003F49
        .word           0x0179E019
        .word           0x0025C99C
        .word           0xF41E8044
        .word           0x00854DB0
        .word           0xF80931DC
        .word           0x0DC79F37
        .word           0x0000EF6A
        .word           0x00000154
        .word           0x0000EF6A
        .word           0x00000154
        .word           0x001EAAF5
        .word           0x000F5484
        .word           0x00005E1A
        .word           0x01800080
        .word           0x76CFE001
        .word           0x76C56004
        .word           0xB70AF4F8
        .word           0x0E1488FF
        .word           0xED124E9F
        .word           0x044F75CB
        .word           0xDBFFFFFF
        .word           0xDC000000
        .word           0x754B2A3F
        .word           0x271B837F
        .word           0x7C160000
        .word           0x0A572AA8
        .word           0x6EF4CBD6
        .word           0x24E01948
        .word           0xD3C8E63C
        .word           0x07D80887
        .word           0x04000801
        .word           0x04000000
        .word           0x3C8700D1
        .word           0x02164F7A
        .word           0x00F5ADC0
        .word           0x00043C60
        .word           0xE3F26309
        .word           0x0D689C6A
        .word           0x0000C87E
        .word           0x000042D5
        .word           0x01820769
        .word           0x00C103B5
        .word           0x1FAC4582
        .word           0x00896DA7
        .word           0x00000039
        .word           0x00000013
        .word           0x000006F7
        .word           0x0000001F
        .word           0x7B5FFFFC
        .word           0x29200000
        .word           0x000008E8
        .word           0x00000010
        .word           0x00028009
        .word           0x00004080
        .word           0x02507882
        .word           0x00767E7F
        .word           0x89108B3B
        .word           0x4488459D
        .word           0x0000FF8E
        .word           0x00000C2B
        .word           0x59D70000
        .word           0x0295EDFE
        .word           0x073C050B
        .word           0x002927EF
        .word           0xDEB66539
        .word           0x4A3CCC68
        .word           0x7FF87196
        .word           0x12412A38
        .word           0x30FE0358
        .word           0x017C0F90
        .word           0x00000071
        .word           0x00000074
        .word           0x0BE4D3BE
        .word           0x007EDE28
        .word           0x0032FFFE
        .word           0x00110000
        .word           0x3CB26BE9
        .word           0x08ABC645
        .word           0x1A30224E
        .word           0x0261777E
        .word           0x0007C7B3
        .word           0x0000780E
        .word           0x2FFFFFFD
        .word           0x30000004
        .word           0x3D3FC2F5
        .word           0x01337241

        .end
