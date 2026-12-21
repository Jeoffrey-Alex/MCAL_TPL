//PRQA S 0292, 3200 EOF

/*
*   (c) Copyright 2024 AXERA
*
*   AXERA Confidential. This software is owned or controlled by AXERA and may only be used strictly
*   in accordance with the applicable license terms.  By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms.  If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
*
*   This file contains sample code only. It is not part of the production code deliverables.
*/

#ifdef __cplusplus
extern "C" {
#endif


/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Mcu.h"
#include "Port.h"
#include "Adc.h"
#include "Adc_Demo.h"
#include "Adc_Cfg.h"
#include "McalLib.h"

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/** \brief Each group buffer size in samples */
#define ADC_APP_BUF_SIZE_WORD          10U
static const Adc_ConfigType *Adc_ConfigPtr;
/**< No of Samples Counter */
static volatile uint32                   Adc_AppGroupDone[ADC_MAX_GROUP];
/**< SetUp Result Buffer passed to driver */
static Adc_ValueGroupType                Adc_AppReadBuffer[ADC_MAX_GROUP][ADC_MAX_CHANNEL * ADC_APP_BUF_SIZE_WORD];
/**< Number of times App runs */
static Adc_ValueGroupType                Adc_AppBuffer[ADC_MAX_GROUP][ADC_APP_BUF_SIZE_WORD * ADC_APP_BUF_SIZE_WORD];
static uint32                            Adc_TestPassed = E_OK;

#define VOL_ADC_GROUP_ID    ADC_GROUP_ID_0

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
static int AdcApp_Test(void);

#ifdef ADC_DEBUG_PRINT
#define adc_debug_print(fmt, ...) Mcal_Printf("[DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
#define adc_debug_print(fmt, ...) (void)0
#endif

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
#ifdef ADC_DEBUG_PRINT

static uint32 AppUtils_GetAdcVoltage(uint32 adcValue, uint32 vref_adcValue)
{
	double vol = 0;

	/* vol(mv) = step_meas/step_bg * 900 */
	vol = ((double)adcValue / (double)vref_adcValue) * 900.0;

	return (uint32)vol;
}
#endif

static void AdcApp_procIsr(uint32 grpIdx)
{
	Adc_StatusType status;
#if (ADC_READ_GROUP_API == STD_ON)
	Std_ReturnType retVal;
#endif  /* #if (ADC_READ_GROUP_API == STD_ON) */

	/* Check group status - it should be COMPLETED state */
	status = Adc_GetGroupStatus((Adc_GroupType)grpIdx);
	if ((status == (Adc_StatusType) ADC_COMPLETED) || (status == (Adc_StatusType) ADC_STREAM_COMPLETED))
	{
#if (ADC_READ_GROUP_API == STD_ON)
		/* Read and store the result */
		retVal = Adc_ReadGroup((Adc_GroupType)grpIdx, &Adc_AppReadBuffer[grpIdx][0]);
		if (retVal != (Std_ReturnType)E_OK)
		{
			Adc_TestPassed = E_NOT_OK;
			adc_debug_print("ADC Group %d read buffer failed!!\n", grpIdx);

		}

		Adc_AppGroupDone[grpIdx] = TRUE;
#endif  /* #if (ADC_READ_GROUP_API == STD_ON) */
	}
	else
	{
		Adc_TestPassed = E_NOT_OK;
		adc_debug_print("ADC Group %d is not in read state!!\n", grpIdx);
	}

	return;
}

void AdcApp_HwUnit0_Group0EndNotification(void)
{
	AdcApp_procIsr(ADC_GROUP_ID_0);
}

void AdcApp_HwUnit0_Group1EndNotification(void)
{
	AdcApp_procIsr(ADC_GROUP_ID_1);
}

static void AdcApp_PrintVersionInfo(void)
{
#if (ADC_VERSION_INFO_API == STD_ON)
	Std_VersionInfoType versioninfo;
#endif  /* #if (ADC_VERSION_INFO_API == STD_ON) */

	/* Print test case information */
	adc_debug_print(" \n");
	adc_debug_print("ADC_APP: GROUPs %d: HWUNIT %d: LOOP COUNT %d: NUM STREAMS %d:!!!\n",
		Adc_ConfigPtr->maxGroup,
		Adc_ConfigPtr->maxHwUnit,
		1,
		Adc_ConfigPtr->groupCfg[0U].streamNumSamples);

#if (ADC_VERSION_INFO_API == STD_ON)
	/* Get and print version */
	Adc_GetVersionInfo(&versioninfo);
	adc_debug_print(" \n");
	adc_debug_print(" ADC_APP:  ADC MCAL Version Info\n");
	adc_debug_print(" ADC_APP: ---------------------\n");
	adc_debug_print(" ADC_APP:  Vendor ID           : %d\n",
												versioninfo.vendorID);
	adc_debug_print(" ADC_APP:  Module ID           : %d\n",
												versioninfo.moduleID);
	adc_debug_print(" ADC_APP:  SW Major Version    : %d\n",
												versioninfo.sw_major_version);
	adc_debug_print(" ADC_APP:  SW Minor Version    : %d\n",
												versioninfo.sw_minor_version);
	adc_debug_print(" ADC_APP:  SW Patch Version    : %d\n",
												versioninfo.sw_patch_version);
	adc_debug_print(" \n");
#endif  /* #if (ADC_VERSION_INFO_API == STD_ON) */
}

static uint32 AdcApp_procExplicitStop(uint32 grpIdx)
{
	uint32 testPassed = E_OK, isPending;
#ifndef SUPPORT_CDD_DRV_THM
	Adc_StatusType status;
#endif

	/* Reset flags */
	Adc_AppGroupDone[grpIdx] = FALSE;

	/* Memset result buffer and give to driver */
	ax_memset(&Adc_AppBuffer[grpIdx][0], 0U, (sizeof (Adc_ValueGroupType) * ADC_APP_BUF_SIZE_WORD));

#if (ADC_GRP_NOTIF_CAPABILITY_API == STD_ON)
	/* Enable notification */
	Adc_EnableGroupNotification((Adc_GroupType) grpIdx);
#endif  /* #if (ADC_GRP_NOTIF_CAPABILITY_API == STD_ON) */

#if (ADC_ENABLE_START_STOP_GROUP_API == STD_ON)
	/* Start conversion */
	Adc_StartGroupConversion((Adc_GroupType) grpIdx);
#endif  /* #if (ADC_ENABLE_START_STOP_GROUP_API == STD_ON) */

	/*wait adc MON mode complete*/
	Mcal_DelayMs(2U);

	/* Wait for all group conversion to get over for all loopcount */
	while (1)
	{
		isPending = FALSE;

		if (Adc_AppGroupDone[grpIdx] == (uint32)FALSE)
		{
			isPending = TRUE;
			/*For example, Not support interrupt, The APP is needed to trigger the data read*/
			AdcApp_procIsr(grpIdx);
		}
		if ((uint32)FALSE == isPending)
		{
			break;
		}
	}

#ifndef SUPPORT_CDD_DRV_THM
#if (ADC_ENABLE_START_STOP_GROUP_API == STD_ON)
	/* Stop conversion */
	Adc_StopGroupConversion((Adc_GroupType) grpIdx);
#endif  /* #if (ADC_ENABLE_START_STOP_GROUP_API == STD_ON) */

#if (ADC_GRP_NOTIF_CAPABILITY_API == STD_ON)
	Adc_DisableGroupNotification((Adc_GroupType) grpIdx);
#endif  /* #if (ADC_GRP_NOTIF_CAPABILITY_API == STD_ON) */

	/* Check group status - it should be idle */
	status = Adc_GetGroupStatus((Adc_GroupType) grpIdx);
	if (status != ADC_IDLE)
	{
		testPassed = E_NOT_OK;
		adc_debug_print("ADC Group %d is not IDLE!!\n", grpIdx);
	}
#endif

	return testPassed;
}

#ifdef ADC_DEBUG_PRINT
static void AdcApp_PrintResult(void)
{
	uint32 chIdx;
	uint32 strmIdx, strmOffset;
	uint32 setOffset;
	const Adc_GroupConfigType   *grpCfg;
	const Adc_ChannelConfigType *chCfg;
	const Adc_ValueGroupType    *tempResultPtr;
	uint32 voltage;
	Adc_GroupType GroupId = VOL_ADC_GROUP_ID;
	int grpIdx = 0;

	grpIdx = Adc_GroupIdx_Get((Adc_ConfigType*)Adc_ConfigPtr, GroupId);
	if(-1 == grpIdx) {
		adc_debug_print("Thermal_Demo get groupId %d groupIdx failure\n", grpIdx);
		return;
	}

	adc_debug_print(" \n");
	adc_debug_print(" Result Buffer Content\n");
	adc_debug_print(" ---------------------\n");

	grpCfg = &Adc_ConfigPtr->groupCfg[grpIdx];

	adc_debug_print(" ADC Group %d ,num = %d Log:\n", grpIdx, grpCfg->numChannels);
	for (chIdx = 0U; chIdx < grpCfg->numChannels; chIdx++)
	{
		chCfg = &grpCfg->channelConfig[chIdx];
		for (strmIdx = 0U; strmIdx < grpCfg->streamNumSamples;
			strmIdx++)
		{
			strmOffset = (grpCfg->streamNumSamples * chIdx) + strmIdx;
			tempResultPtr = &Adc_AppBuffer[grpIdx][strmOffset];
			voltage = AppUtils_GetAdcVoltage(*tempResultPtr, Adc_AppBuffer[grpIdx][grpCfg->numChannels * grpCfg->streamNumSamples - 1U]);

			adc_debug_print(" ChIdx(%d), Stream(%d), HW_CH(%d), ADC Value(0x%x), Volt(%dmV)\n",
				chIdx, strmIdx, chCfg->hwChannelId, *tempResultPtr, voltage);
		}
	}

	adc_debug_print(" \n");
	adc_debug_print(" Read Buffer Content\n");
	adc_debug_print(" -------------------\n");
	grpCfg  = &Adc_ConfigPtr->groupCfg[grpIdx];

	for (chIdx = 0U; chIdx < grpCfg->numChannels; chIdx++)
	{
		chCfg = &grpCfg->channelConfig[chIdx];
		setOffset = chIdx;
		tempResultPtr = &Adc_AppReadBuffer[grpIdx][setOffset];
		voltage = AppUtils_GetAdcVoltage(*tempResultPtr, Adc_AppReadBuffer[grpIdx][grpCfg->numChannels - 1U]);

		adc_debug_print(" ChIdx(%d),  HW_CH(%d), ADC Value(0x%x), Volt(%dmV)\n",
			chIdx, chCfg->hwChannelId, *tempResultPtr, voltage);
	}

	adc_debug_print(" \n");

	return;
}
#endif

static int AdcApp_Test(void)
{
	int grpIdx = 0;
	uint32 testPassed = E_OK;
	Adc_StatusType status;
	Std_ReturnType retVal;
	Adc_GroupType GroupId = VOL_ADC_GROUP_ID;
	const Adc_GroupConfigType   *grpCfg;
	const Adc_ValueGroupType    *tempResultPtr;

	grpIdx = Adc_GroupIdx_Get((Adc_ConfigType*)Adc_ConfigPtr, GroupId);
	if(-1 == grpIdx) {
		adc_debug_print("Thermal_Demo get groupId %d groupIdx failure\n", grpIdx);
		return E_NOT_OK;
	}

	ax_memset(&Adc_AppReadBuffer[grpIdx][0], 0U, (sizeof (Adc_ValueGroupType) * ADC_APP_BUF_SIZE_WORD));

	/* Check group status - it should be idle */
	status = Adc_GetGroupStatus((Adc_GroupType) grpIdx);
	if (status != ADC_IDLE)
	{
		testPassed = E_NOT_OK;
		adc_debug_print("ADC Group %d is not IDLE!!\n", grpIdx);
	}

	/* Memset result buffer and give to driver */
	ax_memset(&Adc_AppBuffer[grpIdx][0], 0U, (sizeof (Adc_ValueGroupType) * ADC_APP_BUF_SIZE_WORD));
	retVal = Adc_SetupResultBuffer((Adc_GroupType) grpIdx, &Adc_AppBuffer[grpIdx][0]);
	if (retVal != (Std_ReturnType)E_OK)
	{
		testPassed = E_NOT_OK;
		adc_debug_print("ADC Group %d setup buffer failed!!\n", grpIdx);
	}

	grpCfg = &Adc_ConfigPtr->groupCfg[grpIdx];
	testPassed = AdcApp_procExplicitStop(grpIdx);
	tempResultPtr = &Adc_AppReadBuffer[grpIdx][grpCfg->numChannels - 1U];
	if(0U == *tempResultPtr) {
		testPassed = E_NOT_OK;
	}

#ifdef ADC_DEBUG_PRINT
	AdcApp_PrintResult();
#endif
	return (int)testPassed;
}

void Adc_Demo(void)
{
	int testPassed = E_OK;

	/* If thermal has already been initialized, there is no need to initialize ADC again, just use it */

#if (STD_ON == ADC_VARIANT_POST_BUILD)
	Adc_ConfigPtr = &AdcConfigSet;
#endif
#ifndef SUPPORT_CDD_DRV_THM
	Adc_Init(Adc_ConfigPtr);
#endif
	AdcApp_PrintVersionInfo();
	testPassed = AdcApp_Test();

	printf("M57TEST-SAFETY-ADC-0001 Test %s\n", 0 == testPassed ? "Success" : "Fail");

	/* If thermal needs to be used, ADC deinitialization cannot be performed */
#ifndef SUPPORT_CDD_DRV_THM
#if (ADC_DEINIT_API == STD_ON)
	/* DeInit */
	Adc_DeInit();
#endif  /* #if (ADC_DEINIT_API == STD_ON) */
#endif

	return;
}

#ifdef __cplusplus
}
#endif

/** @} */
