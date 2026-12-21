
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

        .global         r5_stl_dpu_diagnose_p002
        .type           r5_stl_dpu_diagnose_p002, %function

        .arm
r5_stl_dpu_diagnose_p002:

        push            {r4-r12,lr}

        msr             cpsr_f, 0

        movs            r11, 0

        ldr             r5, =0xABCD0202

iter_0:
        cmp             r0, #0x0
        bne             iter_1
        bl              r5_stl_dpu_mac
        b               mac_test_done

iter_1:
        cmp             r0, #0x1
        bne             iter_2
        bl              r5_stl_dpu_mac_port
        b               mac_test_done

iter_2:
        cmp             r0, #0x2
        bne             iter_3
        bl              r5_stl_dpu_mac_inv
        b               mac_test_done

iter_3:
        cmp             r0, #0x3
        bne             iter_n
        bl              r5_stl_dpu_mac_port_inv
        b               mac_test_done

iter_n:
        add             r5, #0x1

mac_test_done:
        ldr             r1, =signature_p002
        ldr             r1, [r1]
        cmp             r5, r1
        bne             stl_fail

        mov             r0, #STL_OK
        b               stl_done

stl_fail:
        mov             r0, #STL_FAIL

stl_done:
        pop             {r4-r12,pc}

        .global         r5_stl_dpu_l_smlabt_data
        .global         r5_stl_dpu_l_smlabt_size
        .global         r5_stl_dpu_l_smlatb_data
        .global         r5_stl_dpu_l_smlatb_size
        .global         r5_stl_dpu_l_smmlsr_data
        .global         r5_stl_dpu_l_smmlsr_size
        .global         r5_stl_dpu_l_smulls_data
        .global         r5_stl_dpu_l_smulls_size
        .global         r5_stl_dpu_l_smulwb_data
        .global         r5_stl_dpu_l_smulwb_size
        .global         r5_stl_dpu_l_smusdx_data
        .global         r5_stl_dpu_l_smusdx_size
        .global         r5_stl_dpu_l_usad8_data
        .global         r5_stl_dpu_l_usad8_size

        .equ            r5_stl_dpu_l_smulls_size, (41 *  8)
        .equ            r5_stl_dpu_l_smusdx_size, (19 *  8)
        .equ            r5_stl_dpu_l_smmlsr_size, (34 * 12)
        .equ            r5_stl_dpu_l_usad8_size,  (19 *  8)
        .equ            r5_stl_dpu_l_smulwb_size, ( 2 *  8)
        .equ            r5_stl_dpu_l_smlatb_size, (10 *  12)
        .equ            r5_stl_dpu_l_smlabt_size, ( 5 *  12)

        .balign         8
        .ltorg
r5_stl_dpu_l_smulls_data:
        .word           0x012FC6DB
        .word           0x7C124A0A
        .word           0x01699B07
        .word           0x193109A9
        .word           0x0D7A3E9B
        .word           0x8F4DE28D
        .word           0x2298F002
        .word           0x913C2800
        .word           0x27820271
        .word           0x281BDB75
        .word           0x35EB14D0
        .word           0x952B0100
        .word           0x3927BD46
        .word           0xA751C897
        .word           0x39A94382
        .word           0xCA9E6CAD
        .word           0x3F81494A
        .word           0x664190D8
        .word           0x51099A0E
        .word           0xD17C0EE5
        .word           0x51DD093F
        .word           0xAFD932DF
        .word           0x5BD3ED01
        .word           0x0091E74A
        .word           0x6A8F5345
        .word           0x00B66995
        .word           0x6ADB3A2C
        .word           0xA73AADC9
        .word           0x6B0143AF
        .word           0x9A698810
        .word           0x6B969DCE
        .word           0x61363F58
        .word           0x6E1E4D4D
        .word           0x6F93E623
        .word           0x7BBDD001
        .word           0x38CDCF41
        .word           0x7DFC6B30
        .word           0xFFC2450C
        .word           0x80001B7C
        .word           0xAE95A84E
        .word           0x837EE7EF
        .word           0x0EA59D73
        .word           0x83F2111B
        .word           0x1C303E6B
        .word           0x8B98F9B0
        .word           0x2373FD4A
        .word           0x90D50F79
        .word           0x3787CD93
        .word           0x9127A3A5
        .word           0xC1D4F53E
        .word           0x9BAE85CE
        .word           0x6366B881
        .word           0x9FEFD807
        .word           0xF9CDBEA9
        .word           0xAA9316E6
        .word           0x06AAD1E5
        .word           0xB2A4E5CB
        .word           0xD4A87445
        .word           0xBCDE0000
        .word           0x92DD0021
        .word           0xC41B2FA0
        .word           0x3F9A5CAD
        .word           0xC6F7957C
        .word           0x7BC0EC13
        .word           0xC7C8F23C
        .word           0xB1F555BA
        .word           0xCF2802E4
        .word           0x23950B14
        .word           0xE15E8CBF
        .word           0x3294123B
        .word           0xEBF65418
        .word           0xCB48851F
        .word           0xEC3C079E
        .word           0xC2474459
        .word           0xF49B9D01
        .word           0x8B9F0016
        .word           0xF7098DB3
        .word           0x9BB5AA00
        .word           0xFB8D02F0
        .word           0x7CA7E1C7
        .word           0xFF4DA507
        .word           0x39C25A9A


        .balign         8
r5_stl_dpu_l_smusdx_data:
        .word           0x00B38546
        .word           0x46086798
        .word           0x0B71D80E
        .word           0xA4014B08
        .word           0x0DBDBB3F
        .word           0x9401628F
        .word           0x3741C185
        .word           0x8D23A32B
        .word           0x460770C6
        .word           0x4C2052A9
        .word           0x46963D4D
        .word           0x2214FE1D
        .word           0x4DE87DDB
        .word           0x952D90FF
        .word           0x60BB9FE7
        .word           0xC40450CD
        .word           0x68267CE2
        .word           0x2377B362
        .word           0x7247FD76
        .word           0x8CD32526
        .word           0x98853AE3
        .word           0xDCD36CE0
        .word           0xA30F7833
        .word           0x0F5A09EE
        .word           0xA87F20B9
        .word           0x0F6B0D01
        .word           0xB2BE36BE
        .word           0x81BC72F6
        .word           0xBFFF77F7
        .word           0xFE07F9FF
        .word           0xC008715D
        .word           0xA196212E
        .word           0xD800BF6B
        .word           0xA5205100
        .word           0xF0621BB7
        .word           0x5B2E2704
        .word           0xFCFF7FFD
        .word           0xFFFFFAFF


        .balign         4
r5_stl_dpu_l_smmlsr_data:
        .word           0x0336898F
        .word           0xF88892F4
        .word           0x9FE80284
        .word           0x081F6CB9
        .word           0x6CA0FB78
        .word           0xB7625D7C
        .word           0x083763F0
        .word           0x9ADE86C4
        .word           0x3CBBDC73
        .word           0x0F680F7E
        .word           0x1D0AA770
        .word           0x7F363EBE
        .word           0x131A91D0
        .word           0xC262F31B
        .word           0x0B1EE247
        .word           0x1B9E0FEE
        .word           0x61F0D053
        .word           0x8F105762
        .word           0x268BAD26
        .word           0x32B272B2
        .word           0xE7E225DB
        .word           0x3DAFC0ED
        .word           0xE2C61C1A
        .word           0x74F565FB
        .word           0x50658608
        .word           0x178CB275
        .word           0x8D253D19
        .word           0x5AE21847
        .word           0x49AA6286
        .word           0x3664F60A
        .word           0x5EC26671
        .word           0x22122929
        .word           0xA176CAF6
        .word           0x6238E23B
        .word           0x4F5F2E69
        .word           0xA17412FD
        .word           0x6681F321
        .word           0x69E21889
        .word           0x0AFC5542
        .word           0x6BF68FC5
        .word           0xCBA62488
        .word           0x19EC0559
        .word           0x7054A10F
        .word           0xA033CFC9
        .word           0xFFFFFFBF
        .word           0x7279CEF7
        .word           0x74B663E4
        .word           0xFFFF7EFE
        .word           0x73C725E0
        .word           0x9207F2BD
        .word           0x62040A6C
        .word           0x74784210
        .word           0x5DAB7409
        .word           0xFFFFFFFD
        .word           0x7761B60E
        .word           0xC8DE9D4E
        .word           0x763A7044
        .word           0x8041BC1F
        .word           0x67CF0000
        .word           0x1AC6EFFD
        .word           0x82FFC94F
        .word           0x590C0000
        .word           0x25C4C159
        .word           0x88CAD2CE
        .word           0xA35F7B23
        .word           0x419DDAD7
        .word           0x8DB0AE51
        .word           0x5E001B40
        .word           0xE8C5D221
        .word           0x9182EEC0
        .word           0xC9664DE2
        .word           0xFFC7F743
        .word           0x9E1FEAC5
        .word           0x9B0997C0
        .word           0x2699BD7C
        .word           0xB24AEDB2
        .word           0xC0E453AC
        .word           0x1327F5E8
        .word           0xBD8C52F1
        .word           0x25FDDC60
        .word           0x18E0361F
        .word           0xC3CEF1A2
        .word           0x7260A2D0
        .word           0x71AF2E64
        .word           0xCD88FF2C
        .word           0x18FD0C75
        .word           0xFB10FFB9
        .word           0xD260F93C
        .word           0x8C6FB199
        .word           0x72ABC488
        .word           0xD9811862
        .word           0x39C8B313
        .word           0x77441074
        .word           0xE2B2A3E7
        .word           0xB358C8F9
        .word           0xECC7B39B
        .word           0xF6EDA022
        .word           0x1EFF9B70
        .word           0xC9ED1A12
        .word           0xFA7B4FA7
        .word           0xC59D999D
        .word           0x05422D54

        .balign         8
r5_stl_dpu_l_usad8_data:
        .word           0x01AF4E29
        .word           0xFEA8E4CD
        .word           0x1BEAAFDE
        .word           0x7C52FD7B
        .word           0x21852304
        .word           0x6DFFF867
        .word           0x2187B278
        .word           0xD8B60EE1
        .word           0x399D496B
        .word           0x39CB3707
        .word           0x4200B815
        .word           0x2CDE6FFD
        .word           0x46479BA5
        .word           0xB7EE0919
        .word           0x5C730037
        .word           0xC4F3BA37
        .word           0x700DA00A
        .word           0x8B70C006
        .word           0x7585DFA6
        .word           0x95FA0424
        .word           0x83AD8000
        .word           0x830AC436
        .word           0x900F7D4F
        .word           0x77CF058F
        .word           0xA60A0057
        .word           0xD7D380E2
        .word           0xC8BFF3C6
        .word           0xC8418450
        .word           0xD4B2A71F
        .word           0x579DE0EB
        .word           0xDFA1AB8F
        .word           0xA742E55D
        .word           0xE91A8107
        .word           0x0FE23E3A
        .word           0xFB2864D9
        .word           0xCB4BC149
        .word           0xFF2500E0
        .word           0x34A6C037

        .balign         8
r5_stl_dpu_l_smulwb_data:
        .word           0x20C97FF2
        .word           0x776976E9
        .word           0xDB59EDA7
        .word           0xFFFB620D

        .balign         4
r5_stl_dpu_l_smlatb_data:
        .word           0x19521C9A
        .word           0xEF467576
        .word           0xCF9FD9B3
        .word           0x1E5E1C9A
        .word           0xA91CBB75
        .word           0x07E17679
        .word           0x20001C9A
        .word           0xA8EBAB80
        .word           0x7A8F4AF6
        .word           0x50043E9A
        .word           0xFB87FB97
        .word           0x484FDE00
        .word           0xAA413C9A
        .word           0xDD49994D
        .word           0xD3868003
        .word           0xAB1A3C9A
        .word           0x456B456F
        .word           0x8D16C511
        .word           0xAFFF7C9A
        .word           0xDD53D953
        .word           0x0571DA40
        .word           0xC9281C9A
        .word           0xE2F3B791
        .word           0x5F17B7C9
        .word           0xD3033CDA
        .word           0x7E2D76F5
        .word           0xED68234E
        .word           0xFD389C9A
        .word           0xDB1CDFD9
        .word           0xBFE6939B

        .balign         4
r5_stl_dpu_l_smlabt_data:
        .word           0x6F31954F
        .word           0x6656954D
        .word           0x04617984
        .word           0x80018001
        .word           0x00085700
        .word           0x11C7FFF8
        .word           0x832382B1
        .word           0xB2DDD2EF
        .word           0x04A10010
        .word           0xDE8FDE8F
        .word           0x3DF63DF6
        .word           0xC62949C2
        .word           0xEC396C39
        .word           0x60A970AB
        .word           0xEEC441DF


        .end
