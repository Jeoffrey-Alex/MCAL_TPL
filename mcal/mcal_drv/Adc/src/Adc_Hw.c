//PRQA S 0311, 3332 EOF

/**
 *  \file     Adc_Hw.c
 *
 *  \brief    This file contains ADC MCAL driver internal functions
 *
 */

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */

#include "Adc_Cfg.h"
#include "Adc.h"
#include "Adc_Hw.h"
#include "Adc_Utils.h"
#include "Adc_Priv.h"
#include "McalLib.h"
#include "Reg_eSys_Common.h"
#include "StdRegMacros.h"
#include "Efuse.h"
#include "Diag.h"
#include "Diag_Cfg.h"

#if (CONFIG_ADC_AXERA_STL == STD_ON)
#include "Adc_stl.h"
#endif


/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */
#define ADC_START_SEC_CONST_UNSPECIFIED
#include "Adc_MemMap.h"

static ADC_Type * const Adc_apxBases[ADC_MAX_HW_UNIT] = IP_ADC_BASE_PTRS;

#define ADC_STOP_SEC_CONST_UNSPECIFIED
#include "Adc_MemMap.h"
/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */

/* None */

/* ========================================================================== */
/*                 Internal Function Declarations                             */
/* ========================================================================== */
static Std_ReturnType Adc_startGroupCheckStatus(const Adc_GroupObjType *groupObj);
static void Adc_scheduleGroup(Adc_GroupObjType *groupObj);
static void Adc_hwStop(Adc_HwUnitObjType *hwUnitObj);
static void Adc_checkAndSchedule(Adc_HwUnitObjType *hwUnitObj);
static void Adc_hwConfig(const Adc_GroupObjType *groupObj, Adc_HwUnitObjType *hwUnitObj);
static void Adc_hwStart(const Adc_GroupObjType *groupObj, Adc_HwUnitObjType *hwUnitObj);

#if (STD_ON == ADC_DEV_ERROR_DETECT)
static Std_ReturnType Adc_checkGroupCfgRangeParameters(
	const Adc_GroupConfigType *groupCfg);
static void Adc_checkChannelParams(const Adc_ChannelConfigType *chCfg);
static Std_ReturnType Adc_checkGroupParameters(
	const Adc_GroupConfigType *groupCfg, const Adc_ConfigType *cfgPtr);
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */

/* ========================================================================== */
/*                            Global Variables                                */
/* ========================================================================== */

/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */

#define ADC_START_SEC_CODE
#include "Adc_MemMap.h"

void adc_inter_reg_write(uint32 set_addr, uint32 set_val)
{
#if (CONFIG_ADC_AXERA_STL == STD_ON)
	adc_stl_rback_written_config(set_addr, set_val);
#else
	REG_WRITE32(set_addr, set_val);
#endif
}

static void Adc_clk_rst_eb_Set(void)
{
	/*en adc clk eb*/
	REG_WRITE32(WRAP_CK_RST_CLK_G_EB_3_SET_ADDR32(), CLK_G_EB_3_CLK_SAFE_THM_ADC_EB_MASK_U32 | CLK_G_EB_3_PCLK_SAFE_THM_ADC_EB_MASK_U32);

	/*en adc en rst eb*/
	REG_WRITE32(WRAP_CK_RST_SW_RST_3_SET_ADDR32(), SW_RST_3_THM_ADC_SW_RST_MASK_U32 | SW_RST_3_THM_ADC_SW_PRST_MASK_U32);

	/*en adc release rst*/
	REG_WRITE32(WRAP_CK_RST_SW_RST_3_CLR_ADDR32(), SW_RST_3_THM_ADC_SW_RST_MASK_U32 | SW_RST_3_THM_ADC_SW_PRST_MASK_U32);
}

static void Adc_clk_rst_eb_Clr(void)
{
	/*en adc clk clr*/
	REG_WRITE32(WRAP_CK_RST_CLK_G_EB_3_CLR_ADDR32(), CLK_G_EB_3_CLK_SAFE_THM_ADC_EB_MASK_U32 | CLK_G_EB_3_PCLK_SAFE_THM_ADC_EB_MASK_U32);

	/*en adc en rst eb*/
	REG_WRITE32(WRAP_CK_RST_SW_RST_3_SET_ADDR32(), SW_RST_3_THM_ADC_SW_RST_MASK_U32 | SW_RST_3_THM_ADC_SW_PRST_MASK_U32);
}

static void Adc_hwVref_Calculate(Adc_HwUnitObjType *hwUnitObj)
{
	uint32 thm_vref = 0, vptatsel = 0;
	uint32 ret = 0;
	ADC_Type *adc_base = Adc_apxBases[hwUnitObj->hwUnitCfg.hwUnitId];

	/*1. get thm_vref from efuse*/
	ret = Efuse_Read(2, &thm_vref);
	if(ret != E_OK) {
#if (STD_ON == ADC_DEV_ERROR_DETECT)
		Adc_reportDetError(ADC_SID_INIT, ADC_E_PARAM_CONFIG);
#endif
	}

	/*2. adc config set*/
	adc_inter_reg_write((uint32)(&(adc_base->ADC_RSTN)), 0U);

	//filter en
	adc_inter_reg_write((uint32)(&(adc_base->FILTER_VOL_TRIGGER_EN)), FILTER_VOL_TRIGGER_EN_MASK);

	//Set the time consumption of a single loop sampling, (MON_INTERVAL << 6) * 41.666 = us
	REG_WRITE32((uint32)(&(adc_base->MON_INTERVAL)), MON_INTERVAL_MASK);

	//set thm_vref
	thm_vref &= THM_VREF_MASK;
	if(thm_vref != 0U) {
		vptatsel = REG_READ32((uint32)(&(adc_base->CRTL)));
		vptatsel &= ADC_VPTATSEL_MASK;
		thm_vref = (THM_VREF_VAL(thm_vref) | vptatsel);
		adc_inter_reg_write((uint32)(&(adc_base->CRTL)), thm_vref);
	}

	//en clk eb
	adc_inter_reg_write((uint32)(&(adc_base->DIV_CLK_EN)), (ADC_DIV_CLK_EN_MASK | THM_DIV_CLK_EN_MASK));

	//release rst
	adc_inter_reg_write((uint32)(&(adc_base->ADC_RSTN)), ADC_RST_EN_MASK);

	/*clr interrupt mask & flag*/
	REG_WRITE32((uint32)(&(adc_base->INTR_MASK_OTHER)), 0U);
	REG_WRITE32((uint32)(&(adc_base->INTR_CLR_OTHER)), ADC_DEFAULT_MASK);

	return;
}

void Adc_hwUnitInit(Adc_HwUnitObjType *hwUnitObj)
{
#if (CONFIG_ADC_AXERA_STL == STD_ON)
	Std_ReturnType ret = E_OK;
#endif
	Adc_utilsInitLinkList(&hwUnitObj->groupList);

	/* init clk&rst setting*/
	Adc_clk_rst_eb_Set();

	/*
	 * Init the HW instance, vref calculate
	 */
	Adc_hwVref_Calculate(hwUnitObj);

#if (CONFIG_ADC_AXERA_STL == STD_ON)
	ret = Adc_Cycle_Stl_Init();
	if (ret != (Std_ReturnType)E_OK) {
		/* Report error */
	}
#endif
	return;
}

void Adc_hwUnitDeInit(Adc_HwUnitObjType *hwUnitObj)
{
	ADC_Type *adc_base = Adc_apxBases[hwUnitObj->hwUnitCfg.hwUnitId];

	/* Power down analog Front End */
	//en clk eb clr
	adc_inter_reg_write((uint32)(&(adc_base->DIV_CLK_EN)), 0U);

	Adc_utilsDeInitLinkList(&hwUnitObj->groupList);

	/*  deinit clr clk&rst eb*/
	Adc_clk_rst_eb_Clr();

	return;
}

Std_ReturnType Adc_startGroup(Adc_GroupObjType *groupObj)
{
	Std_ReturnType retVal = (Std_ReturnType) E_OK;
	Adc_HwUnitObjType *hwUnitObj;
	Adc_GroupObjType *curGroupObj;
	Adc_GroupPriorityType effPriority;

	retVal = Adc_startGroupCheckStatus(groupObj);
	if (((Std_ReturnType) E_OK) == retVal)
	{
		hwUnitObj = groupObj->hwUnitObj;

		/* Check if we have any group already going on in hardware */
		if ((NULL_PTR == hwUnitObj->curGroupObj) || (hwUnitObj->curGroupObj->groupCfg.groupId != groupObj->groupCfg.groupId))
		{
			/* HW is free, schedule this group */
			hwUnitObj->curGroupObj = groupObj;
			groupObj->groupStatus = ADC_BUSY;
			Adc_scheduleGroup(groupObj);
		}
		else
		{
			/* Use priority only when enabled */
			effPriority = groupObj->groupCfg.groupPriority;

			/* Check if this group's priority is more than current group's
			 * priority */
			curGroupObj = hwUnitObj->curGroupObj;
			if (effPriority > curGroupObj->groupCfg.groupPriority)
			{
				/* Stop current group and push back to hardware queue */
				Adc_hwStop(hwUnitObj);
				Adc_utilsLinkNodePri(&hwUnitObj->groupList, &curGroupObj->nodeObj, curGroupObj, curGroupObj->groupCfg.groupPriority);

				/* schedule the new group */
				groupObj->groupStatus = ADC_BUSY;
				hwUnitObj->curGroupObj = groupObj;
				Adc_scheduleGroup(groupObj);
			}
			else
			{
				/* Some high priority group already on-going - queue this to
				 * hardware queue */
				Adc_utilsLinkNodePri(&hwUnitObj->groupList, &groupObj->nodeObj, groupObj, effPriority);
			}

			groupObj->groupStatus = ADC_COMPLETED;
		}
	}

	return retVal;
}

void Adc_stopGroup(Adc_GroupObjType *groupObj)
{
	Adc_HwUnitObjType *hwUnitObj;

	hwUnitObj = groupObj->hwUnitObj;

	/* Check if on-going conversion is same as this group */
	if (groupObj == hwUnitObj->curGroupObj)
	{
		/* Stop ADC */
		Adc_hwStop(hwUnitObj);
		hwUnitObj->curGroupObj = NULL_PTR;

		/* Check and schedule any pending groups for this HW */
		Adc_checkAndSchedule(hwUnitObj);
	}
	else
	{
		/* Just remove request from the hardware queue */
		Adc_utilsUnLinkNodePri(&hwUnitObj->groupList, &groupObj->nodeObj);
	}

	/* Disable group notification */
	groupObj->isNotifyOn = (uint32) FALSE;
	/* Set status to IDLE */
	groupObj->groupStatus = ADC_IDLE;

	return;
}

/**
 *  \brief Returns the the HW object for the corresponding HW unit ID
 */
Adc_HwUnitObjType *Adc_getHwUnitObj(Adc_HWUnitType HWUnit)
{
	uint8 hwUnitIdx;
	Adc_HwUnitObjType *hwObj = (Adc_HwUnitObjType *) NULL_PTR;
	Adc_DriverObjType *drvObj = &Adc_DrvObj;

	/* HW unit ID may not be the index, so search for matching HW unit */
	for (hwUnitIdx = 0U; hwUnitIdx < drvObj->maxHwUnit; hwUnitIdx++)
	{
		if (drvObj->hwUnitObj[hwUnitIdx].hwUnitCfg.hwUnitId == HWUnit)
		{
			hwObj = &drvObj->hwUnitObj[hwUnitIdx];
			break; /* Match found */
		}
	}

	if (hwObj == NULL_PTR)
	{
#if (STD_ON == ADC_DEV_ERROR_DETECT)
		Adc_reportDetError(ADC_SID_INIT, ADC_E_PARAM_CONFIG);
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
	}

	return (hwObj);
}

void Adc_resetDrvObj(Adc_DriverObjType *drvObj)
{
	uint8  grpIdx;
	uint32 chIdx;
	Adc_UtilsNode *nodeObj;

	for (grpIdx = 0U; grpIdx < ADC_MAX_GROUP; grpIdx++)
	{
		drvObj->groupObj[grpIdx].groupStatus = ADC_IDLE;
		drvObj->groupObj[grpIdx].isNotifyOn = (uint32) FALSE;
		drvObj->groupObj[grpIdx].validSampleCount = 0U;
		drvObj->groupObj[grpIdx].curCh = 0U;
		drvObj->groupObj[grpIdx].resultBufPtr = NULL_PTR;
		for (chIdx = 0U; chIdx < ADC_NUM_CHANNEL; chIdx++)
		{
			drvObj->groupObj[grpIdx].chObj[chIdx].chResultBufPtr = NULL_PTR;
			drvObj->groupObj[grpIdx].chObj[chIdx].curResultBufPtr = NULL_PTR;
			drvObj->groupObj[grpIdx].chObj[chIdx].curNumSamples = 0U;
		}

		nodeObj = &drvObj->groupObj[grpIdx].nodeObj;
		Adc_utilsInitNodeObject(nodeObj);
	}

	drvObj->hwUnitObj[0].curGroupObj = NULL_PTR;
	drvObj->maxGroup  = 0U;
	drvObj->maxHwUnit = 0U;

	return;
}

void Adc_copyConfig(Adc_DriverObjType *drvObj, const Adc_ConfigType *cfgPtr)
{
	uint8 hwUnitIdx, grpIdx;
	const Adc_HwUnitConfigType *hwCfg;
	Adc_GroupObjType *groupObj;
	const Adc_GroupConfigType *groupCfg;
#if (STD_ON == ADC_DEV_ERROR_DETECT)
	uint32         chIdx;
	const Adc_ChannelConfigType *chCfg;
	Std_ReturnType retVal;
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */

	drvObj->maxGroup  = cfgPtr->maxGroup;
	drvObj->maxHwUnit = cfgPtr->maxHwUnit;
	for (hwUnitIdx = 0U; hwUnitIdx < cfgPtr->maxHwUnit; hwUnitIdx++)
	{
		hwCfg = &cfgPtr->hwUnitCfg[hwUnitIdx];

		/* Copy configuration */
		(void) ax_memcpy(&drvObj->hwUnitObj[hwUnitIdx].hwUnitCfg, hwCfg, sizeof (Adc_HwUnitConfigType));
	}

	for (grpIdx = 0U; grpIdx < cfgPtr->maxGroup; grpIdx++)
	{
		groupCfg = &cfgPtr->groupCfg[grpIdx];
		groupObj = &drvObj->groupObj[grpIdx];
#if (STD_ON == ADC_DEV_ERROR_DETECT)
		retVal = Adc_checkGroupParameters(groupCfg, cfgPtr);
		if (((Std_ReturnType) E_OK) == retVal)
#endif      /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
		{
			/* Copy configuration */
				(void) ax_memcpy(&groupObj->groupCfg, groupCfg, sizeof (Adc_GroupConfigType));

			/* Store HW object pointer for easy reference */
			groupObj->hwUnitObj = &Adc_DrvObj.hwUnitObj[groupCfg->hwUnitId];

#if (STD_ON == ADC_DEV_ERROR_DETECT)
			/* Check channel configuration */
			for (chIdx = 0U; chIdx < groupCfg->numChannels; chIdx++)
			{
				chCfg = &groupCfg->channelConfig[chIdx];
				Adc_checkChannelParams(chCfg);
			}
#endif      /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
		}
	}

	return;
}

uint32 Adc_checkHwUnitObj(const Adc_ConfigType *cfgPtr)
{
	uint8 hwUnitIdx = 0U;
	const Adc_HwUnitConfigType *hwCfg;
	uint32 found = (uint32) FALSE;

	for (hwUnitIdx = 0U; hwUnitIdx < cfgPtr->maxHwUnit; hwUnitIdx++)
	{
		hwCfg = &cfgPtr->hwUnitCfg[hwUnitIdx];
		if (hwCfg->hwUnitId < ADC_MAX_HW_UNIT)
		{
			found = (uint32) TRUE;
			break;      /* Match found */
		}
	}
	return (found);
}

static Std_ReturnType Adc_startGroupCheckStatus(const Adc_GroupObjType *groupObj)
{
	Std_ReturnType retVal = (Std_ReturnType) E_OK;

	/* For implicit stop mode, group in idle or stream completed status
		* can be started */
	if ((ADC_IDLE != groupObj->groupStatus) &&
		(ADC_STREAM_COMPLETED != groupObj->groupStatus))
	{
		/* Group is already in progress - return error */
		retVal = (Std_ReturnType) E_NOT_OK;
	}

	return retVal;
}

/* check channel parameters */
#if (STD_ON == ADC_DEV_ERROR_DETECT)
static void Adc_checkChannelParams(const Adc_ChannelConfigType *chCfg)
{
	if (chCfg->hwChannelId > ADC_MAX_HW_CHANNEL_ID)
	{
		Adc_reportDetError(ADC_SID_INIT, ADC_E_PARAM_CONFIG);
	}

	return;
}

#endif

#if (STD_ON == ADC_DEV_ERROR_DETECT)
static Std_ReturnType Adc_checkGroupParameters(
	const Adc_GroupConfigType *groupCfg, const Adc_ConfigType *cfgPtr)
{
	Std_ReturnType retVal = (Std_ReturnType) E_OK;
	/* ID is used as index, can't exceed array size */
	if (groupCfg->groupId >= cfgPtr->maxGroup)
	{
		retVal = (Std_ReturnType) E_NOT_OK;
		Adc_reportDetError(ADC_SID_INIT, ADC_E_PARAM_CONFIG);
	}
	/* check group parameters */
	else if ((groupCfg->streamNumSamples == 0U) ||
			 ((ADC_ACCESS_MODE_SINGLE == groupCfg->accessMode) &&
			  (groupCfg->streamNumSamples != 1U)) ||
			 ((ADC_CONV_MODE_ONESHOT == groupCfg->convMode) &&
			  (groupCfg->accessMode != ADC_ACCESS_MODE_SINGLE)))
	{
		retVal = (Std_ReturnType) E_NOT_OK;
		Adc_reportDetError(ADC_SID_INIT, ADC_E_PARAM_CONFIG);

		/* ADC_CoverageGap_02: Dynamic MC/DC coverage for the above 'if' statement is not covered 100%
		 * because MC/DC cannot be achieved for C5. The only combination to achieve
			 * 100% coverage is when both C2 and C5 are either True or False and this
			 * is not possible as the condition C2 and C5 cannot be True or False
			 * at the same time.
		 */
	}
	else if (NULL_PTR == Adc_getHwUnitObj(groupCfg->hwUnitId))
	{
		/* DET already reported by Adc_getHwUnitObj() */
		retVal = (Std_ReturnType) E_NOT_OK;
	}
	else
	{
		retVal = Adc_checkGroupCfgRangeParameters(groupCfg);
	}

	return retVal;
}

#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */

#if (STD_ON == ADC_DEV_ERROR_DETECT)
static Std_ReturnType Adc_checkGroupCfgRangeParameters(
	const Adc_GroupConfigType *groupCfg)
{
	Std_ReturnType retVal = (Std_ReturnType) E_OK;

	if ((0U == groupCfg->numChannels) ||
		(groupCfg->numChannels > ADC_NUM_CHANNEL) ||
		(groupCfg->resolution != ADC_DEF_CHANNEL_RESOLUTION) ||
		(groupCfg->highRange > ADC_MAX_RANGE) ||
		(groupCfg->lowRange > ADC_MAX_RANGE) ||
		(groupCfg->lowRange > groupCfg->highRange))
	{
		retVal = (Std_ReturnType) E_NOT_OK;
		Adc_reportDetError(ADC_SID_INIT, ADC_E_PARAM_CONFIG);
	}

	return retVal;
}

#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */

static void Adc_procIsr(Adc_GroupObjType  *groupObj, Adc_HwUnitObjType *hwUnitObj)
{
	uint32 data;
	Adc_ChannelObjType *chObj;
	uint32 numSamples = 0, channel_num = 0;

	/* Read all samples in the FIFO */
	while (channel_num < groupObj->groupCfg.numChannels)
	{
		numSamples = groupObj->groupCfg.streamNumSamples;
		while (numSamples > 0U)
		{
			/*need efuse data for caiture */
			if(groupObj->groupCfg.channelConfig[channel_num].hwChannelId < 2U) {
				data = *(uint32*)(IP_ADC_0_BASE + MSR_RSLT_VAL_OFFSET + groupObj->groupCfg.channelConfig[channel_num].hwChannelId  * ADC_REG_OFFSET);
			} else {
				data = *(uint32*)(IP_ADC_0_BASE + MSR_RSLT_FILTER_VAL_OFFSET + (groupObj->groupCfg.channelConfig[channel_num].hwChannelId - 2U) * ADC_REG_OFFSET);
				if(VREF_RSLT_CHANNEL == groupObj->groupCfg.channelConfig[channel_num].hwChannelId) {
					data = *(uint32*)(IP_ADC_0_BASE + MSR_RSLT_VREF_VAL);
				}
			}

			chObj = &groupObj->chObj[channel_num];
			*chObj->curResultBufPtr = (int)(data);

			/* Move to next buffer pointer for the channel */
			chObj->curNumSamples++;
			chObj->curResultBufPtr++;
			if ((chObj->curResultBufPtr) >= (chObj->chResultBufPtr + (groupObj->groupCfg.streamNumSamples)))
			{
				chObj->curNumSamples   = 0U;
				chObj->curResultBufPtr = chObj->chResultBufPtr;
			}

			/* Move to next channel */
			groupObj->curCh++;
			if (groupObj->curCh >= groupObj->groupCfg.numChannels)
			{
				/* All channel conversion completed */
				groupObj->curCh = 0U;
				/* Increment valid count and limit to stream max samples */
				groupObj->validSampleCount++;
				if (groupObj->validSampleCount > ((uint32) groupObj->groupCfg.streamNumSamples))
				{
					/* This happens if app fails to read data faster than driver
					* generates */
					groupObj->validSampleCount = (uint32) groupObj->groupCfg.streamNumSamples;
				}
			}

			numSamples--;
		}

		channel_num++;
	}

	return;
}

void Adc_UpdateGroup(Adc_GroupObjType *groupObj, Adc_ValueGroupType * DataBufferPtr)
{
	Adc_ChannelObjType *chObj, *chObjLast;
	Adc_HwUnitObjType *hwUnitObj;
	uint32 offset, chIdx;

	/* update group data from hw reg*/
	hwUnitObj = groupObj->hwUnitObj;
	Adc_procIsr(groupObj, hwUnitObj);

	/*. copy data to databuff*/
	chObjLast = &groupObj->chObj[groupObj->groupCfg.numChannels - 1U];
	if ((chObjLast->curResultBufPtr) <= (chObjLast->chResultBufPtr))
	{
		/* Pointer is at first element, so offset is last sample */
		offset = (uint32) groupObj->groupCfg.streamNumSamples - 1U;
	} else {
		offset = (uint32)chObjLast->curResultBufPtr - (uint32)chObjLast->chResultBufPtr;
		offset--;
	}

	for (chIdx = 0U; chIdx < groupObj->groupCfg.numChannels; chIdx++)
	{
		chObj = &groupObj->chObj[chIdx];
		DataBufferPtr[chIdx] = chObj->chResultBufPtr[offset];
	}
}

static void Adc_scheduleGroup(Adc_GroupObjType *groupObj)
{
	uint32 chIdx;
	Adc_HwUnitObjType *hwUnitObj;
	Adc_ValueGroupType *tempResultBufPtr;

	hwUnitObj = groupObj->hwUnitObj;

	/* Set the states for normal start */
	groupObj->validSampleCount = 0U;
	groupObj->curCh  = 0U;
	tempResultBufPtr = (Adc_ValueGroupType *)groupObj->resultBufPtr;
	for (chIdx = 0U; chIdx < groupObj->groupCfg.numChannels; chIdx++)
	{
		groupObj->chObj[chIdx].chResultBufPtr  = tempResultBufPtr;
		groupObj->chObj[chIdx].curResultBufPtr = tempResultBufPtr;
		groupObj->chObj[chIdx].curNumSamples   = 0U;

		/* Move to next channel buffer */
		tempResultBufPtr += groupObj->groupCfg.streamNumSamples;
	}

	/* Configure ADC steps and start conversion */
	Adc_hwConfig(groupObj, hwUnitObj);
	Adc_hwStart(groupObj, hwUnitObj);

	groupObj->groupStatus = ADC_COMPLETED;

	return;
}

static void Adc_checkAndSchedule(Adc_HwUnitObjType *hwUnitObj)
{
	Adc_UtilsNode *headNodeObj;
	Adc_GroupObjType *nextGroupObj;

	/* Check if any new group is pending */
	headNodeObj = Adc_utilsGetHeadNode(&hwUnitObj->groupList);
	if (NULL_PTR != headNodeObj)
	{
		/* Some group pending - schedule it */
		nextGroupObj = (Adc_GroupObjType *) headNodeObj->data;
		Adc_utilsUnLinkNodePri((&(hwUnitObj->groupList)), headNodeObj);
		hwUnitObj->curGroupObj = nextGroupObj;
		Adc_scheduleGroup(nextGroupObj);
	}

	return;
}

static void Adc_hwConfig(const Adc_GroupObjType *groupObj, Adc_HwUnitObjType *hwUnitObj)
{
	uint32 chIdx = 0, value = 0;
	ADC_Type *adc_base = Adc_apxBases[hwUnitObj->hwUnitCfg.hwUnitId];

	/* Disable MON mode */
	adc_inter_reg_write((uint32)(&(adc_base->MON_EN)), 0U);
	adc_inter_reg_write((uint32)(&(adc_base->ADC_RSTN)), 0U);

	/*config tmep stap*/
	adc_inter_reg_write((uint32)(&(adc_base->STAP_TEMP)), groupObj->groupCfg.stapTemp);

	/*config mon_channel */
	for (chIdx = 0U; chIdx < groupObj->groupCfg.numChannels - 1U; chIdx++)
	{
		value = REG_READ32((uint32)(&(adc_base->MON_CHANNEL)));
		if(groupObj->groupCfg.channelConfig[chIdx].hwChannelId < 2U) {
			value |= MON_CHANNEL_MASK(groupObj->groupCfg.channelConfig[chIdx].hwChannelId);
			adc_inter_reg_write((uint32)(&(adc_base->MON_CHANNEL)), value);
		} else {
			value |= MON_CHANNEL_MASK(groupObj->groupCfg.channelConfig[chIdx].hwChannelId + 3UL);
			adc_inter_reg_write((uint32)(&(adc_base->MON_CHANNEL)), value);
		}
	}

	/* Enable the VREF channel by default when using MON mode */
	value = REG_READ32((uint32)(&(adc_base->MON_CHANNEL)));
	value |= MON_CHANNEL_MASK(MSR_ONE_VREF_SHIFT);
	adc_inter_reg_write((uint32)(&(adc_base->MON_CHANNEL)), value);

	adc_inter_reg_write((uint32)(&(adc_base->ADC_RSTN)), ADC_RST_EN_MASK);

	return;
}

static void Adc_hwStart(const Adc_GroupObjType *groupObj, Adc_HwUnitObjType *hwUnitObj)
{
	ADC_Type *adc_base = Adc_apxBases[hwUnitObj->hwUnitCfg.hwUnitId];

	/*en mon start adc*/
	adc_inter_reg_write((uint32)(&(adc_base->MON_EN)), MON_EN_MASK);

	return;
}

static void Adc_hwStop(Adc_HwUnitObjType *hwUnitObj)
{
	ADC_Type *adc_base = Adc_apxBases[hwUnitObj->hwUnitCfg.hwUnitId];

	/* Stop ADC */
	/*clr mon stop adc*/
	adc_inter_reg_write((uint32)(&(adc_base->MON_EN)), 0U);

	return;
}

#if (STD_ON == ADC_DEV_ERROR_DETECT)
void Adc_reportDetError(uint8 apiId, uint8 errorId)
{
	(void) Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, apiId, errorId);
	return;
}

#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */

void Adc_reportDetRuntimeError(uint8 apiId, uint8 errorId)
{
	(void) Det_ReportRuntimeError(ADC_MODULE_ID, ADC_INSTANCE_ID, apiId, errorId);
	return;
}

#define ADC_STOP_SEC_CODE
#include "Adc_MemMap.h"
