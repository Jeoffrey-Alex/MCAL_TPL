/**
*	@file	 Icu_Demo.c
*	@implements		Icu_Demo.c_Artifact
*	@version 1.0.0
*
*	@brief
*	@details
*
*	@addtogroup ICU_MODULE
*	@{
*/
/*=================================================================================================
*	Project				 : AUTOSAR 4.4 MCAL
*	Platform			 : M57
*	Peripheral			 : ECAP WKUP EXTIRQ
*	Dependencies		 : none
*
*
*	(c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*		Copyright 2019-2024 AXERA.
*	All Rights Reserved.
=================================================================================================*/

/*==================================================================================================
*										 INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Mcal.h"
#include "Icu.h"
#include "Icu_Cfg.h"
#include "Icu_Demo.h"
#include "StdRegMacros.h"
#include "Irq.h"
#include "Icu_Irq.h"

#include "McalLib.h"

#ifdef __cplusplus
extern "C"{
#endif

#define AXERA_ECAP_USS_TEST		1U
#define AXERA_ECAP_CAP_CH_CNT	12U
#define AXERA_ECAP_CAP_BUF_SIZE	96U
/*==================================================================================================
*									   GLOBAL FUNCTIONS PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*									   GLOBAL CONSTANT PROTOTYPES
==================================================================================================*/
#define ICU_START_SEC_CONFIG_DATA_UNSPECIFIED
/** @violates @ref ICU_PBCFG_C_REF_1 Only preprocessor statements and comments before '#include' */
/** @violates @ref ICU_PBCFG_C_REF_2 Precautions to prevent the contents of a header file being included twice.*/
#include "Icu_MemMap.h"


#define ICU_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/** @violates @ref ICU_PBCFG_C_REF_1 Only preprocessor statements and comments before '#include' */
/** @violates @ref ICU_PBCFG_C_REF_2 Precautions to prevent the contents of a header file being included twice.*/
#include "Icu_MemMap.h"

/*==================================================================================================
*									   LOCAL VARIABLES
==================================================================================================*/

#define ICU_START_SEC_VAR_INIT_8
#include "Icu_MemMap.h"

static ICU_DEMO_RUNNING_STATE Icu_Demo_Status = ICU_DEMO_IDLE_STATE;
#if (ICU_ECAP_EN == STD_ON)
static Icu_ValueType Icu_DemoEcapRecvBuf[AXERA_ECAP_CAP_CH_CNT][AXERA_ECAP_CAP_BUF_SIZE] = {0};

#if AXERA_ECAP_USS_TEST
#define TEST_ECAP_USS_CHS	2
#define TEST_ECAP_USS_PWMS	1
/* pwm output parameters, test for uss CMD.
 * Its sequence corresponds to the configured TX channels in EB in ascending order, such as ecap-ch1, ecap-ch6.
 * This address will be passed to MCAL and must be defined as a global variable. */
static uint32 Icu_DemoTest_PluseUs[TEST_ECAP_USS_CHS][TEST_ECAP_USS_PWMS] =
	{
		/* first is AK1 TYPE-A SEND CMD, second is AK1 TYPE-A RECV CMD */
		{100},	/* pwm of first ecap channel configured in EB in ascending order, such as ch1 */
		{150}	/* pwm of second ecap channel configured in EB in ascending order, such as ch6 */
	};
static uint32 Icu_DemoTest_PeriodUs[TEST_ECAP_USS_CHS][TEST_ECAP_USS_PWMS] =
	{
		{150},
		{200}
	};
static uint32 Icu_DemoTest_PwmNum[TEST_ECAP_USS_CHS] ={TEST_ECAP_USS_PWMS,TEST_ECAP_USS_PWMS};
#else
#define TEST_ECAP_USS_CHS	2
#define TEST_ECAP_USS_PWMS	8
/* pwm output parameters, test for normal pwm output.
 * Its sequence corresponds to the configured TX channels in EB in ascending order, such as ecap-ch1, ecap-ch6. */
static uint32 Icu_DemoTest_PluseUs[TEST_ECAP_USS_CHS][TEST_ECAP_USS_PWMS] =
	{
		{50,100,150,200,250,300,350,400},
		{50,100,150,200,250,300,350,400}
	};
static uint32 Icu_DemoTest_PeriodUs[TEST_ECAP_USS_CHS][TEST_ECAP_USS_PWMS] =
	{
		{350,400,450,500,550,600,650,700},
		{350,400,450,500,550,600,650,700}
	};
static uint32 Icu_DemoTest_PwmNum[TEST_ECAP_USS_CHS] = {TEST_ECAP_USS_PWMS,TEST_ECAP_USS_PWMS};
#endif
/* This address will be passed to MCAL and must be defined as a global variable. */
static Icu_UserConfigEcapPwmType Icu_nUserEmiosCfg[TEST_ECAP_USS_CHS];
#endif
#define ICU_STOP_SEC_VAR_INIT_8
#include "Icu_MemMap.h"

/*==================================================================================================
*									   GLOBAL FUNCTIONS
==================================================================================================*/
#define ICU_START_SEC_CODE
/* @violates @ref ICU_PBCFG_C_REF_1 Only preprocessor statements and comments before '#include'
* @violates @ref ICU_PBCFG_C_REF_2 MISRA 2004 Required Rule 19.15, precautions to prevent the
*	contents of a header file being included twice.*/
#include "Icu_MemMap.h"

void Icu_PrintBuf(uint32 *Buf, uint32 Length)
{
	int i;
	for (i=0; i<Length; i++) {
		printf(" %d", Buf[i]);
		if (i % 8 ==7) {
			printf("\r\n");
		}
	}
	printf("\r\n");
}

void myIcuEcapNotification0(void)
{
#if (ICU_ECAP_EN == STD_ON)
	int i;
	Icu_Demo_Status |= ICU_DEMO_ECAP_END;
	printf("Icu Ecap callback!\r\n");
	for (i = 0; i < AXERA_ECAP_CAP_CH_CNT; i++) {
		if (Icu_DemoEcapRecvBuf[i][0] > 0) {
			printf("ECAP ch%d recv %d data[us]:\r\n", i, Icu_DemoEcapRecvBuf[i][0]);
			Icu_PrintBuf(&Icu_DemoEcapRecvBuf[i][1], Icu_DemoEcapRecvBuf[i][0]);
			memset(&Icu_DemoEcapRecvBuf[i][0], 0, Icu_DemoEcapRecvBuf[i][0] + 1);
		}
	}
#endif
}

void myIcuExtIrqNotification0(void)
{
#if (ICU_EDGE_DETECT_API == STD_ON)
	Icu_Demo_Status |= ICU_DEMO_EXTIRQ_END;
	printf("Icu ExtIRQ callback!\r\n");
#endif
}

#if (ICU_ECAP_EN == STD_ON)
/* Please config Icu Channel-0 for ecap test */
void Icu_EcapTest(void)
{
	Icu_UserConfigType nUserCfg;
	int i,j;
	//check pwm parameter
	for(i = 0; i < TEST_ECAP_USS_CHS; i++) {
		if((Icu_DemoTest_PwmNum[i] != sizeof(Icu_DemoTest_PluseUs[i]) / sizeof(Icu_DemoTest_PluseUs[i][0])) ||
			(Icu_DemoTest_PwmNum[i] != sizeof(Icu_DemoTest_PeriodUs[i]) / sizeof(Icu_DemoTest_PeriodUs[i][0]))) {
			printf("%s length config error\n", __func__);
			return;
		}
		for(j = 0; j < TEST_ECAP_USS_PWMS; j++) {
			if((Icu_DemoTest_PluseUs[i][j] >= Icu_DemoTest_PeriodUs[i][j]) ||
				(Icu_DemoTest_PeriodUs[i][j] == 0) || (Icu_DemoTest_PluseUs[i][j] == 0)) {
				printf("%s pwm parameter config error\n", __func__);
				return;
			}
		}
	}

	//config ecap
	Icu_Demo_Status |= ICU_DEMO_ECAP_RUNING;
	nUserCfg.pUserEcapPwmPtr = &Icu_nUserEmiosCfg[0];
	for(i = 0; i < TEST_ECAP_USS_CHS; i++) {
		nUserCfg.pUserEcapPwmPtr[i].u32PwmCycleNum = Icu_DemoTest_PwmNum[i];
		nUserCfg.pUserEcapPwmPtr[i].pPeriodUs = &Icu_DemoTest_PeriodUs[i][0];
		nUserCfg.pUserEcapPwmPtr[i].pPulseUs = &Icu_DemoTest_PluseUs[i][0];
	}
#if (ICU_TIMESTAMP_API == STD_ON)
	Icu_SetUserConfigInfo(0, &nUserCfg); //set channel-0
#endif

#if (ICU_TIMESTAMP_API == STD_ON)
	/* enable channel0 notification */
	Icu_EnableNotification(0);
	/* start */
	Icu_StartTimestamp(0, &Icu_DemoEcapRecvBuf[0][0], AXERA_ECAP_CAP_BUF_SIZE, 1); //start channel-0
#endif
}
#endif

#if (ICU_EDGE_DETECT_API == STD_ON)
/* Please config Icu Channel-1 for ext-irq test */
void Icu_ExtIrqTest(void)
{
	Icu_Demo_Status |= ICU_DEMO_EXTIRQ_RUNING;
	Icu_EnableNotification(1);
	Icu_EnableEdgeDetection(1);
}
#endif

void Icu_Demo(void)
{
#if (ICU_ECAP_EN == STD_ON) || (ICU_EDGE_DETECT_API == STD_ON)
	uint32 u32Val = 0U;
#endif
#if (ICU_GET_VERSION_INFO_API == STD_ON)
	Std_VersionInfoType Icu_Version;
#endif

#if (ICU_EXTIRQ_PORT_G1_EN == STD_ON)
	Irq_Request(IRQ_NUM_SAFETY_NSEC_GPIO_1, ExtIsr_Port_G1_Isr);
	Irq_Enable(IRQ_NUM_SAFETY_NSEC_GPIO_1);
#endif
#if (ICU_ECAP_EN == STD_ON)
	Irq_Request(IRQ_NUM_SAFETY_ECAP, Icu_AxeraEcap_Isr);
	Irq_Enable(IRQ_NUM_SAFETY_ECAP);
#endif

#if (ICU_GET_VERSION_INFO_API == STD_ON)
	Icu_GetVersionInfo(&Icu_Version);

	/*printf("Icu vendor Id is:%d, module id is:%d, major version is:%d, minor version is:%d, patch version is:%d.\r\n",
		   Icu_Version.vendorID, Icu_Version.moduleID, Icu_Version.sw_major_version, Icu_Version.sw_minor_version,
		   Icu_Version.sw_patch_version);*/
#endif

#ifdef ICU_PRECOMPILE_SUPPORT
	Icu_Init(NULL_PTR);
#else
	Icu_Init(&Icu_PBCfgVariantPredefined);
#endif

#if (ICU_ECAP_EN == STD_ON)
	Icu_EcapTest();
#endif
#if (ICU_EDGE_DETECT_API == STD_ON)
	Icu_ExtIrqTest();
#endif
#if (ICU_ECAP_EN == STD_ON) || (ICU_EDGE_DETECT_API == STD_ON)
	while ((ICU_DEMO_ALL_END != Icu_Demo_Status) && u32Val++ < 10)
	{
#if (ICU_EXTIRQ_PORT_G1_EN == STD_ON)
		/* gpio1_a5 output */
		Icu_ExtIrq_PortOutputTest(0, 5, (boolean)TRUE);
		Mcal_DelayMs(10);
		Icu_ExtIrq_PortOutputTest(0, 5, (boolean)FALSE);
#endif
		Mcal_DelayMs(10);
		if ((Icu_Demo_Status & ICU_DEMO_ECAP_END) && (Icu_Demo_Status & ICU_DEMO_EXTIRQ_END)){
			Icu_Demo_Status = ICU_DEMO_ALL_END;
		}
	}
#endif
#if (ICU_ECAP_EN == STD_ON) || (ICU_EDGE_DETECT_API == STD_ON)
#if (ICU_DE_INIT_API == STD_ON)
	Icu_DeInit();
#endif
#endif
	printf("M57TEST-SAFETY-ICU-0001 Test %s \r\n", Icu_Demo_Status == ICU_DEMO_ALL_END ? "Success" : "Fail");
}

#define ICU_STOP_SEC_CODE
/** @violates @ref ICU_PBCFG_C_REF_1 Only preprocessor statements and comments before '#include' */
/** @violates @ref ICU_PBCFG_C_REF_2 MISRA 2004 Required Rule 19.15, precautions to prevent the
*	contents of a header file being included twice.*/
#include "Icu_MemMap.h"

#ifdef __cplusplus
}
#endif

