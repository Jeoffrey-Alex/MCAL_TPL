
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




        #define STL_OK        0x900D
        #define STL_FAIL      0xBAD

.macro STL_READ_REG reg_name, reg_l=r0, reg_h=r1, cond=""

        .set match,0

        .ifc \reg_name, DFSR
        mrc\cond p15,0,\reg_l,c5,c0,0
        .set match, match+1
        .endif

        .ifc \reg_name, ADFSR
        mrc\cond p15,0,\reg_l,c5,c1,0
        .set match, match+1
        .endif

        .ifc \reg_name, AIFSR
        mrc\cond p15,0,\reg_l,c5,c1,1
        .set match, match+1
        .endif

        .ifc \reg_name, IFSR
        mrc\cond p15,0,\reg_l,c5,c0,1
        .set match, match+1
        .endif

        .ifc \reg_name, DFAR
        mrc\cond p15,0,\reg_l,c6,c0,0
        .set match, match+1
        .endif

        .ifc \reg_name, IFAR
        mrc\cond p15,0,\reg_l,c6,c0,2
        .set match, match+1
        .endif

        .ifc \reg_name, TPIDRURW
        mrc\cond p15,0,\reg_l,c13,c0,2
        .set match, match+1
        .endif

        .ifc \reg_name, TPIDRURO
        mrc\cond p15,0,\reg_l,c13,c0,3
        .set match, match+1
        .endif

        .ifc \reg_name, TPIDRPRW
        mrc\cond p15,0,\reg_l,c13,c0,4
        .set match, match+1
        .endif

        .ifc \reg_name, SLAVEPCTLR
        mrc\cond p15,0,\reg_l,c11,c0,0
        .set match, match+1
        .endif

        .ifc \reg_name, MIDR
        mrc\cond p15,0,\reg_l,c0,c0,0
        .set match, match+1
        .endif

        .ifc \reg_name, CTR
        mrc\cond p15,0,\reg_l,c0,c0,1
        .set match, match+1
        .endif
        .ifc \reg_name, REVIDR
        mrc\cond p15,0,\reg_l,c0,c0,6
        .set match, match+1
        .endif

        .ifc \reg_name, ID_PFR0
        mrc\cond p15,0,\reg_l,c0,c1,0
        .set match, match+1
        .endif

        .ifc \reg_name, ID_PFR1
        mrc\cond p15,0,\reg_l,c0,c1,1
        .set match, match+1
        .endif

        .ifc \reg_name, ID_DFR0
        mrc\cond p15,0,\reg_l,c0,c1,2
        .set match, match+1
        .endif

        .ifc \reg_name, ID_MMFR0
        mrc\cond p15,0,\reg_l,c0,c1,4
        .set match, match+1
        .endif

        .ifc \reg_name, ID_MMFR1
        mrc\cond p15,0,\reg_l,c0,c1,5
        .set match, match+1
        .endif

        .ifc \reg_name, ID_MMFR2
        mrc\cond p15,0,\reg_l,c0,c1,6
        .set match, match+1
        .endif

        .ifc \reg_name, ID_MMFR3
        mrc\cond p15,0,\reg_l,c0,c1,7
        .set match, match+1
        .endif

        .ifc \reg_name, ID_MMFR4
        mrc\cond p15,0,\reg_l,c0,c2,6
        .set match, match+1
        .endif

        .ifc \reg_name, ID_ISAR0
        mrc\cond p15,0,\reg_l,c0,c2,0
        .set match, match+1
        .endif

        .ifc \reg_name, ID_ISAR1
        mrc\cond p15,0,\reg_l,c0,c2,1
        .set match, match+1
        .endif

        .ifc \reg_name, ID_ISAR2
        mrc\cond p15,0,\reg_l,c0,c2,2
        .set match, match+1
        .endif

        .ifc \reg_name, ID_ISAR3
        mrc\cond p15,0,\reg_l,c0,c2,3
        .set match, match+1
        .endif

        .ifc \reg_name, ID_ISAR4
        mrc\cond p15,0,\reg_l,c0,c2,4
        .set match, match+1
        .endif

        .ifc \reg_name, ID_ISAR5
        mrc\cond p15,0,\reg_l,c0,c2,5
        .set match, match+1
        .endif

        .ifc \reg_name, MPIDR
        mrc\cond p15,0,\reg_l,c0,c0,5
        .set match, match+1
        .endif

        .ifc \reg_name, CCSIDR
        mrc\cond p15,1,\reg_l,c0,c0,0
        .set match, match+1
        .endif

        .ifc \reg_name, CONTEXTIDR
        mrc\cond p15,0,\reg_l,c13,c0,1
        .set match, match+1
        .endif

        .ifc \reg_name, MPUIR
        mrc\cond p15,0,\reg_l,c0,c0,4
        .set match, match+1
        .endif

        .ifc \reg_name, ACTLR
        mrc\cond p15,0,\reg_l,c1,c0,1
        .set match, match+1
        .endif

        .ifc \reg_name, ACTLR2
        mrc\cond p15,0,\reg_l,c15,c0,0
        .set match, match+1
        .endif

        .ifc \reg_name, DBGDIDR
        mrc\cond p14,0,\reg_l,c0,c0,0
        .set match, match+1
        .endif

        .ifc \reg_name, DBGDRAR
        mrc\cond p14,0,\reg_l,c1,c0,0
        .set match, match+1
        .endif

        .ifc \reg_name, DBGDSAR
        mrc\cond p14,0,\reg_l,c2,c0,0
        .set match, match+1
        .endif

        .ifc \reg_name, DSCR
        mrc\cond p14,0,\reg_l,c0,c1,0
        .set match, match+1
        .endif

        .ifc \reg_name, ID_AFR0
        mrc\cond p15,0,\reg_l,c0,c1,3
        .set match, match+1
        .endif

        .ifc \reg_name, CLIDR
        mrc\cond p15,1,\reg_l,c0,c0,1
        .set match, match+1
        .endif

        .ifc \reg_name, BOR1
        mrc\cond p15,0,\reg_l,c15,c2,0
        .set match, match+1
        .endif

        .ifc \reg_name, BOR2
        mrc\cond p15,0,\reg_l,c15,c2,1
        .set match, match+1
        .endif

        .ifc \reg_name, POR
        mrc\cond p15,0,\reg_l,c15,c2,7
        .set match, match+1
        .endif

        .ifc \reg_name, CFLR
        mrc\cond p15,0,\reg_l,c15,c3,0
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_PMNC
        mrc\cond p15,0,\reg_l,c9,c12,0
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_CNTENS
        mrc\cond p15,0,\reg_l,c9,c12,1
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_CNTENC
        mrc\cond p15,0,\reg_l,c9,c12,2
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_INTENS
        mrc\cond p15,0,\reg_l,c9,c14,1
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_INTENC
        mrc\cond p15,0,\reg_l,c9,c14,2
        .set match, match+1
        .endif

        .ifc \reg_name, PMOVSR
        mrc\cond p15,0,\reg_l,c9,c12,3
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_CCNTR
        mrc\cond p15,0,\reg_l,c9,c13,0
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_XSELR
        mrc\cond p15,0,\reg_l,c9,c12,5
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_EVTSELX
        mrc\cond p15,0,\reg_l,c9,c13,1
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_USERENR
        mrc\cond p15,0,\reg_l,c9,c14,0
        .set match, match+1
        .endif

        .ifc \reg_name, IDCR3
        mrc\cond p15,0,\reg_l,c0,c0,3
        .set match, match+1
        .endif

        .ifc \reg_name, IDCR7
        mrc\cond p15,0,\reg_l,c0,c0,7
        .set match, match+1
        .endif

        .ifc \reg_name, TCMSR
        mrc\cond p15,0,\reg_l,c0,c0,2
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_PMNX
        mrc\cond p15,0,\reg_l,c9,c13,2
        .set match, match+1
        .endif

        .ifc \reg_name, CSSELR
        mrc\cond p15,2,\reg_l,c0,c0,0
        .set match, match+1
        .endif

        .ifc \reg_name, SCTLR
        mrc\cond p15,0,\reg_l,c1,c0,0
        .set match, match+1
        .endif

        .ifc \reg_name, CPACR
        mrc\cond p15,0,\reg_l,c1,c0,2
        .set match, match+1
        .endif

        .if match < 1
        .err Unrecognised system register name \reg_name
        .elseif match > 1
        .err System register \reg_name defined multiple times
        .endif
.endm

.macro STL_WRITE_REG reg_name, reg_l=r0, reg_h=r1, cond=""

        .set match,0

        .ifc \reg_name, DFSR
        mcr\cond p15,0,\reg_l,c5,c0,0
        .set match, match+1
        .endif

        .ifc \reg_name, ADFSR
        mcr\cond p15,0,\reg_l,c5,c1,0
        .set match, match+1
        .endif

        .ifc \reg_name, AIFSR
        mcr\cond p15,0,\reg_l,c5,c1,1
        .set match, match+1
        .endif

        .ifc \reg_name, IFSR
        mcr\cond p15,0,\reg_l,c5,c0,1
        .set match, match+1
        .endif

        .ifc \reg_name, DFAR
        mcr\cond p15,0,\reg_l,c6,c0,0
        .set match, match+1
        .endif

        .ifc \reg_name, IFAR
        mcr\cond p15,0,\reg_l,c6,c0,2
        .set match, match+1
        .endif

        .ifc \reg_name, TPIDRURW
        mcr\cond p15,0,\reg_l,c13,c0,2
        .set match, match+1
        .endif

        .ifc \reg_name, TPIDRURO
        mcr\cond p15,0,\reg_l,c13,c0,3
        .set match, match+1
        .endif

        .ifc \reg_name, TPIDRPRW
        mcr\cond p15,0,\reg_l,c13,c0,4
        .set match, match+1
        .endif

        .ifc \reg_name, SLAVEPCTLR
        mcr\cond p15,0,\reg_l,c11,c0,0
        .set match, match+1
        .endif

        .ifc \reg_name, CONTEXTIDR
        mcr\cond p15,0,\reg_l,c13,c0,1
        .set match, match+1
        .endif

        .ifc \reg_name, ACTLR
        mcr\cond p15,0,\reg_l,c1,c0,1
        .set match, match+1
        .endif

        .ifc \reg_name, ACTLR2
        mcr\cond p15,0,\reg_l,c15,c0,0
        .set match, match+1
        .endif

        .ifc \reg_name, CFLR
        mcr\cond p15,0,\reg_l,c15,c3,0
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_PMNC
        mcr\cond p15,0,\reg_l,c9,c12,0
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_CNTENS
        mcr\cond p15,0,\reg_l,c9,c12,1
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_CNTENC
        mcr\cond p15,0,\reg_l,c9,c12,2
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_INTENS
        mcr\cond p15,0,\reg_l,c9,c14,1
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_INTENC
        mcr\cond p15,0,\reg_l,c9,c14,2
        .set match, match+1
        .endif

        .ifc \reg_name, PMOVSR
        mcr\cond p15,0,\reg_l,c9,c12,3
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_CCNTR
        mcr\cond p15,0,\reg_l,c9,c13,0
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_XSELR
        mcr\cond p15,0,\reg_l,c9,c12,5
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_EVTSELX
        mcr\cond p15,0,\reg_l,c9,c13,1
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_USERENR
        mcr\cond p15,0,\reg_l,c9,c14,0
        .set match, match+1
        .endif

        .ifc \reg_name, PMN_PMNX
        mcr\cond p15,0,\reg_l,c9,c13,2
        .set match, match+1
        .endif

        .ifc \reg_name, CSSELR
        mcr\cond p15,2,\reg_l,c0,c0,0
        .set match, match+1
        .endif

        .ifc \reg_name, SCTLR
        mcr\cond p15,0,\reg_l,c1,c0,0
        .set match, match+1
        .endif

        .ifc \reg_name, CPACR
        mcr\cond p15,0,\reg_l,c1,c0,2
        .set match, match+1
        .endif

        .if match < 1
        .err Unrecognised system register name \reg_name
        .elseif match > 1
        .err System register \reg_name defined multiple times
        .endif
.endm
