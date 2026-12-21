/**
*   @file    Icu_Reg_Ecap.h
*   @implements Icu_Reg_Ecap.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Icu high level header.
*   @details Icu driver header file, containing the Autosar API specification and other variables
*              and functions that are exported by the Icu driver.
*
*   @addtogroup Icu_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : ECAP
*   Dependencies         : none
*
*
*   (c) Copyright 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifndef AXERA_ECAP_REG_H_
#define AXERA_ECAP_REG_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "Reg_eSys.h"

/*==================================================================================================
*                                SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define REG_ESYS_ECAP_VENDOR_ID                       212
#define REG_ESYS_ECAP_MODULE_ID                       122

#define REG_ESYS_ECAP_AR_RELEASE_MAJOR_VERSION        4
#define REG_ESYS_ECAP_AR_RELEASE_MINOR_VERSION        4
#define REG_ESYS_ECAP_AR_RELEASE_REVISION_VERSION     0
#define REG_ESYS_ECAP_SW_MAJOR_VERSION                1
#define REG_ESYS_ECAP_SW_MINOR_VERSION                0
#define REG_ESYS_ECAP_SW_PATCH_VERSION                3

/*==================================================================================================
*                                       FILE VERSION CHECKS
==================================================================================================*/
/* Check if this header file and Reg_eSys.h are of the same version */
#if (REG_ESYS_ECAP_VENDOR_ID != REG_ESYS_VENDOR_ID)
	#error "Reg_eSys_Ecap.h and Reg_eSys.h have different vendor ids"
#endif

#if (( REG_ESYS_ECAP_AR_RELEASE_MAJOR_VERSION    != REG_ESYS_AR_RELEASE_MAJOR_VERSION) || \
	 ( REG_ESYS_ECAP_AR_RELEASE_MINOR_VERSION    != REG_ESYS_AR_RELEASE_MINOR_VERSION) || \
	 ( REG_ESYS_ECAP_AR_RELEASE_REVISION_VERSION != REG_ESYS_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Reg_eSys_Ecap.h and Reg_eSys.h are different"
#endif

/*==================================================================================================
*										   CONSTANTS
==================================================================================================*/
#define ECAP_IRQ_INDEX					(64U)

/* 0x600000 */
#define ECAP_CLK_RST_BASE_ADDR			AXERA_WRAP_CK_RST_BASEADDR
/* 0x55a000 */
#define ECAP_BASE_ADDR					AXERA_ECAP_BASEADDR

/* offset of REG */
#define ECAP_REG_PWM_OE_CTL				0x00
#define ECAP_REG_ECAP_ENABLE			0x0C
#define ECAP_REG_ECAPN_MODE(N)			(0x18 + (N) * 0x88)
#define ECAP_REG_ECAPN_PWM_CFG(N)		(0x24 + (N) * 0x88)
#define ECAP_REG_ECAPN_PWMX_LCNT(N,X)	(0x30 + (N) * 0x88 + (X) * 0x08)
#define ECAP_REG_ECAPN_PWMX_HCNT(N,X)	(0x34 + (N) * 0x88 + (X) * 0x08)
#define ECAP_REG_ECAPN_CAP_CFG(N)		(0x70 + (N) * 0x88)
#define ECAP_REG_ECAPN_CAP_INDEX(N)		(0x7c + (N) * 0x88)
#define ECAP_REG_ECAPN_CAP_TMRX(N,X)	(0x80 + (N) * 0x88 + (X) * 0x04)
//#define ECAP_REG_ECAPN_CAP_TIMEOUT(N)	(0xA4 + (N) * 0x8c)
#define ECAP_REG_ECAP_INT_RAW			0x678
#define ECAP_REG_ECAP_INT_STS			0x67c
#define ECAP_REG_ECAP_INT_CLR			0x680
#define ECAP_REG_ECAP_INT_MASK			0x684
#define ECAP_REG_ECAP_CAP_TIMEOUT0		0x690
#define ECAP_REG_ECAP_CAP_TIMEOUT1		0x694
#define ECAP_REG_TMROUT0_VALUE			0x698
#define ECAP_REG_TMROUT1_VALUE			0x69c
#define ECAP_REG_ECAP_CAP_TIMEOUT_RAW	0x6A0
#define ECAP_REG_ECAP_CAP_TIMEOUT_STS	0x6A4
#define ECAP_REG_ECAP_CAP_TIMEOUT_CLR	0x6A8
#define ECAP_REG_ECAP_CAP_TIMEOUT_MASK	0x6AC

/* bit function of REG */
#define BITF_TMROUT0_EN_ON				BIT28
#define BITF_TMROUT1_EN_ON				BIT29
#define BITF_TMROUT0_EN_OFF				~(BIT28)
#define BITF_TMROUT1_EN_OFF				~(BIT29)

#define BITF_ECAPN_MODE_SINGLE			BIT0
#define BITF_ECAPN_MODE_DOUBLE			(~BIT0)

#define BITF_ECAPN_PWM_CFG_POLAR_H		BIT17
#define BITF_ECAPN_PWM_CFG_POLAR_L		(~BIT17)
#define BITF_ECAPN_PWM_CFG_MODE_CONT	BIT16
#define BITF_ECAPN_PWM_CFG_MODE_SING	(~BIT16)
#define BITF_ECAPN_PWM_CFG_VALID_IDX	0
#define BITF_ECAPN_PWM_CFG_VALID_MASK	GENMASK(2, 0)

#define BITF_ECAPN_CAP_CFG_UPDATE_SEL0	(~BIT11)
#define BITF_ECAPN_CAP_CFG_UPDATE_SEL1	BIT11
#define BITF_ECAPN_CAP_CFG_EDGE_IDX		8
#define BITF_ECAPN_CAP_CFG_POSEDGE		((uint32)0U << BITF_ECAPN_CAP_CFG_EDGE_IDX)
#define BITF_ECAPN_CAP_CFG_DUALEDGE		((uint32)1U << BITF_ECAPN_CAP_CFG_EDGE_IDX)
#define BITF_ECAPN_CAP_CFG_NEGEDGE		((uint32)2U << BITF_ECAPN_CAP_CFG_EDGE_IDX)
#define BITF_ECAPN_CAP_CFG_HIGHLEVEL	((uint32)5U << BITF_ECAPN_CAP_CFG_EDGE_IDX)
#define BITF_ECAPN_CAP_CFG_LOWLEVEL		((uint32)7U << BITF_ECAPN_CAP_CFG_EDGE_IDX)
#define BITF_ECAPN_CAP_CFG_EDGE_MASK	GENMASK(10, 8)
#define BITF_ECAPN_CAP_CFG_SYNC_OFFSET	4
#define BITF_ECAPN_CAP_CFG_SYNC_MASK	GENMASK(7, 4)
#define BITF_ECAPN_CAP_CFG_CAP_MODE_SW	(~BIT3)
#define BITF_ECAPN_CAP_CFG_CAP_MODE_HW	BIT3
#define BITF_ECAPN_CAP_CFG_RX_MASK_IDX	0
#define BITF_ECAPN_CAP_CFG_RX_MASK		GENMASK(2, 0)

#define BITF_ECAP_REG_ECAP_TIMEOUT_DEF	0x1fffff

#ifdef __cplusplus
}
#endif

#endif
