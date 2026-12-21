//PRQA S 0292, 0311 EOF

/**
 *  \file     Adc.c
 *
 *  \brief    This file contains ADC MCAL driver
 *
 */

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */
#include "Adc.h"
#include "Adc_Priv.h"

/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */

/** \brief Driver Implementation Major Version */
#define ADC_SW_MAJOR_VERSION_C            (1)
/** \brief Driver Implementation Minor Version */
#define ADC_SW_MINOR_VERSION_C            (0)
/** \brief Driver Implementation Patch Version */
#define ADC_SW_PATCH_VERSION_C            (4)

/** \brief AUTOSAR Major version specification implemented by ADC Driver */
#define ADC_AR_RELEASE_MAJOR_VERSION_C    (4)
/** \brief AUTOSAR Minor  version specification implemented by ADC Driver */
#define ADC_AR_RELEASE_MINOR_VERSION_C    (4)
/** \brief AUTOSAR Patch version specification implemented by ADC Driver */
#define ADC_AR_RELEASE_REVISION_VERSION_C (0)

/* AUTOSAR version information check has to match definition in header file */
#if ((ADC_AR_RELEASE_MAJOR_VERSION != ADC_AR_RELEASE_MAJOR_VERSION_C) || \
	(ADC_AR_RELEASE_MINOR_VERSION != ADC_AR_RELEASE_MINOR_VERSION_C) ||  \
	(ADC_AR_RELEASE_REVISION_VERSION != ADC_AR_RELEASE_REVISION_VERSION_C))
	#error "Adc: AUTOSAR Version Numbers of Adc are different!!"
#endif

/* AUTOSAR version information check has to match definition in header file */
#if ((ADC_SW_MAJOR_VERSION != ADC_SW_MAJOR_VERSION_C) || \
	(ADC_SW_MINOR_VERSION != ADC_SW_MINOR_VERSION_C) ||  \
	(ADC_SW_PATCH_VERSION != ADC_SW_PATCH_VERSION_C))

	#error "Adc: Software Version Numbers are inconsistent!!"
#endif

/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */

/* None */

/* ========================================================================== */
/*                 Internal Function Declarations                             */
/* ========================================================================== */


/* ========================================================================== */
/*                            Global Variables                                */
/* ========================================================================== */
#define ADC_START_SEC_VAR_INIT_32
#include "Adc_MemMap.h"
/** \brief ADC driver init status */
static volatile uint32 Adc_DrvIsInit = (uint32) FALSE;
#define ADC_STOP_SEC_VAR_INIT_32
#include "Adc_MemMap.h"

#define ADC_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Adc_MemMap.h"
/** \brief ADC driver object */
Adc_DriverObjType Adc_DrvObj;
#define ADC_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Adc_MemMap.h"

/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */

#define ADC_START_SEC_CODE
#include "Adc_MemMap.h"

/*================================================================================================*/
/**
* @brief         Initializes the ADC hardware units and driver.
* @param[in]     Pointer to configuration set in Variant PB
* @param[inout]  None
* @param[out]    None
* @Return value  None
*/
/*================================================================================================*/
void Adc_Init(const Adc_ConfigType* ConfigPtr)
{
	uint8 hwUnitIdx;

#if (STD_ON == ADC_VARIANT_PRE_COMPILE)
	ConfigPtr = &ADC_INIT_CONFIG_PC;
#endif  /* (STD_ON == ADC_PRE_COMPILE_VARIANT) */

#if (STD_ON == ADC_DEV_ERROR_DETECT)
	if (((uint32) FALSE) != Adc_DrvIsInit)
	{
		Adc_reportDetError(ADC_SID_INIT, ADC_E_ALREADY_INITIALIZED);
	}
	else if (NULL_PTR == ConfigPtr)
	{
		Adc_reportDetError(ADC_SID_INIT, ADC_E_PARAM_CONFIG);
	}
	else if ((ConfigPtr->maxGroup > ADC_MAX_GROUP) ||
			 (ConfigPtr->maxHwUnit > ADC_MAX_HW_UNIT))
	{
		Adc_reportDetError(ADC_SID_INIT, ADC_E_PARAM_CONFIG);
	}
	else if (((uint32) TRUE) != Adc_checkHwUnitObj(ConfigPtr))
	{
		Adc_reportDetError(ADC_SID_INIT, ADC_E_PARAM_CONFIG);
	}
	else
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
	{
		Adc_resetDrvObj(&Adc_DrvObj);

		/* Copy the configuration */
		Adc_copyConfig(&Adc_DrvObj, ConfigPtr);

		/* Init HW once all config is copied */
		for (hwUnitIdx = 0U; hwUnitIdx < ConfigPtr->maxHwUnit; hwUnitIdx++)
		{
			Adc_HwUnitObjType *hwObj = &(Adc_DrvObj.hwUnitObj[hwUnitIdx]);
			Adc_hwUnitInit(hwObj);
		}
		/* Initialize driver status and object */
		Adc_DrvIsInit = (uint32) TRUE;
	}

	return;
}

#if (STD_ON == ADC_DEINIT_API)
/*================================================================================================*/
/**
* @brief         Returns all ADC HW Units to a state comparable to their power on reset state.
* @param[in]     None
* @param[inout]  None
* @param[out]    None
* @Return value  None
*/
/*================================================================================================*/
void Adc_DeInit(void)
{
	uint8 hwUnitIdx;
	uint32 isError = (uint32) FALSE;
	uint8 grpIdx;
	Adc_GroupObjType *groupObj;

#if (STD_ON == ADC_DEV_ERROR_DETECT)
	if (((uint32) FALSE) == Adc_DrvIsInit)
	{
		Adc_reportDetError(ADC_SID_DEINIT, ADC_E_UNINIT);
	}
	else
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
	{
		SchM_Enter_Adc_ADC_EXCLUSIVE_AREA_0();
		for (grpIdx = 0U; grpIdx < Adc_DrvObj.maxGroup; grpIdx++)
		{
			groupObj = &Adc_DrvObj.groupObj[grpIdx];
			if ((ADC_BUSY == groupObj->groupStatus) ||
				(ADC_COMPLETED == groupObj->groupStatus))
			{
				/* These states indicate, that the group is still converting */
				isError = (uint32) TRUE;
			}
			else
			{
				/* This group is not converting: continue */
			}

			if (((uint32) TRUE) == isError)
			{
				Adc_reportDetRuntimeError(ADC_SID_DEINIT, ADC_E_BUSY);
			}
		}

		if (((uint32) FALSE) == isError)
		{
			Adc_DrvIsInit = (uint32) FALSE;
			/* Deinit the hardware modules */
			for (hwUnitIdx = 0U; hwUnitIdx < Adc_DrvObj.maxHwUnit; hwUnitIdx++)
			{
				Adc_hwUnitDeInit(&Adc_DrvObj.hwUnitObj[hwUnitIdx]);
			}
			Adc_resetDrvObj(&Adc_DrvObj);
		}
		SchM_Exit_Adc_ADC_EXCLUSIVE_AREA_0();
	}

	return;
}
#endif  /* #if (STD_ON == ADC_DEINIT_API) */

/*================================================================================================*/
/**
* @brief         Initializes ADC driver with the group specific result buffer start address where the
                 conversion results will be stored. The application has to ensure that the application
                 buffer, where DataBufferPtr points to, can hold all the conversion results of the
                 specified group. The initialization with Adc_SetupResultBuffer is required after
                 reset, before a group conversion can be started.
* @param[in]     Group Numeric ID of requested ADC channel group.
* @param[in]     DataBufferPtr pointer to result data buffer
* @param[inout]  None
* @param[out]    None
* @Return value  E_OK: result buffer pointer initialized correctly
                 E_NOT_OK: operation failed or development error occured
*/
/*================================================================================================*/
Std_ReturnType Adc_SetupResultBuffer(Adc_GroupType Group, const Adc_ValueGroupType * DataBufferPtr)
{
	Std_ReturnType retVal = (Std_ReturnType) E_OK;
	Adc_GroupObjType *groupObj;

#if (STD_ON == ADC_DEV_ERROR_DETECT)
	if (((uint32) FALSE) == Adc_DrvIsInit)
	{
		Adc_reportDetError(ADC_SID_SETUP_RESULT_BUFFER, ADC_E_UNINIT);
		retVal = (Std_ReturnType) E_NOT_OK;
	}
	else if (Group >= Adc_DrvObj.maxGroup)
	{
		Adc_reportDetError(ADC_SID_SETUP_RESULT_BUFFER, ADC_E_PARAM_GROUP);
		retVal = (Std_ReturnType) E_NOT_OK;
	}
	else if (NULL_PTR == DataBufferPtr)
	{
		Adc_reportDetError(ADC_SID_SETUP_RESULT_BUFFER, ADC_E_PARAM_POINTER);
		retVal = (Std_ReturnType) E_NOT_OK;
	}
	else
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
	{
		groupObj = &Adc_DrvObj.groupObj[Group];

		SchM_Enter_Adc_ADC_EXCLUSIVE_AREA_0();

		/* Check group status */
		if (ADC_IDLE != groupObj->groupStatus)
		{
			Adc_reportDetRuntimeError(ADC_SID_SETUP_RESULT_BUFFER, ADC_E_BUSY);
			retVal = (Std_ReturnType) E_NOT_OK;
		}
		else
		{
			groupObj->resultBufPtr = DataBufferPtr;
		}

		SchM_Exit_Adc_ADC_EXCLUSIVE_AREA_0();
	}

	return retVal;
}

/*================================================================================================*/
/**
* @brief         Returns the conversion status of the requested ADC Channel group.
* @param[in]     Group Numeric ID of requested ADC Channel group
* @param[inout]  None
* @param[out]    None
* @Return value  Adc_StatusType Conversion status for the requested group
*/
/*================================================================================================*/
Adc_StatusType Adc_GetGroupStatus(Adc_GroupType Group)
{
	Adc_StatusType groupStatus = ADC_IDLE;
	Adc_GroupObjType *groupObj;

#if (STD_ON == ADC_DEV_ERROR_DETECT)
	if (((uint32) FALSE) == Adc_DrvIsInit)
	{
		Adc_reportDetError(ADC_SID_GET_GROUP_STATUS, ADC_E_UNINIT);
	}
	else if (Group >= Adc_DrvObj.maxGroup)
	{
		Adc_reportDetError(ADC_SID_GET_GROUP_STATUS, ADC_E_PARAM_GROUP);
	}
	else
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
	{
		groupObj = &Adc_DrvObj.groupObj[Group];

		SchM_Enter_Adc_ADC_EXCLUSIVE_AREA_0();

		groupStatus = groupObj->groupStatus;

		SchM_Exit_Adc_ADC_EXCLUSIVE_AREA_0();
	}

	return groupStatus;
}

static Std_ReturnType Adc_getStreamPtrCheckDetError(Adc_GroupType Group, Adc_ValueGroupType **PtrToSamplePtr)
{
	Std_ReturnType retVal = (Std_ReturnType) E_OK;
	Adc_GroupObjType *groupObj;

#if (STD_ON == ADC_DEV_ERROR_DETECT)
	if ((((uint32) FALSE)) == Adc_DrvIsInit)
	{
		if (NULL_PTR != PtrToSamplePtr)
		{
			*PtrToSamplePtr = NULL_PTR;
		}
		retVal = (Std_ReturnType) E_NOT_OK;
		Adc_reportDetError(ADC_SID_GET_STREAM_LAST_POINTER, ADC_E_UNINIT);
	}
	else if (Group >= Adc_DrvObj.maxGroup)
	{
		if (NULL_PTR != PtrToSamplePtr)
		{
			*PtrToSamplePtr = NULL_PTR;
		}
		retVal = (Std_ReturnType) E_NOT_OK;
		Adc_reportDetError(ADC_SID_GET_STREAM_LAST_POINTER, ADC_E_PARAM_GROUP);
	}
	else if (NULL_PTR == PtrToSamplePtr)
	{
		/* Note: This error return is not mentioned in spec */
		retVal = (Std_ReturnType) E_NOT_OK;
		Adc_reportDetError(
			ADC_SID_GET_STREAM_LAST_POINTER, ADC_E_PARAM_GROUP);
	}
	else
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
	{
		groupObj = &Adc_DrvObj.groupObj[Group];
		if (ADC_IDLE == groupObj->groupStatus)
		{
			*PtrToSamplePtr = NULL_PTR;
			retVal = (Std_ReturnType) E_NOT_OK;
			Adc_reportDetRuntimeError(ADC_SID_GET_STREAM_LAST_POINTER, ADC_E_IDLE);
		}
	}


	return retVal;
}

/*================================================================================================*/
/**
* @brief         Returns the number of valid samples per channel, stored in the result buffer.
                 Reads a pointer, pointing to a position in the group result buffer. With the pointer
                 position, the results of all group channels of the last completed conversion round
                 can be accessed.With the pointer and the return value, all valid group conversion
                 results can be accessed.
* @param[in]     Group Numeric ID of requested ADC Channel group
* @param[inout]  None
* @param[out]    PtrToSamplePtr Pointer to result buffer pointer
* @Return value  Adc_StreamNumSampleType Number of valid samples per channel
*/
/*================================================================================================*/
Adc_StreamNumSampleType Adc_GetStreamLastPointer(Adc_GroupType Group, Adc_ValueGroupType * *PtrToSamplePtr)
{
	Adc_GroupObjType *groupObj;
	Adc_StreamNumSampleType numSamples = 0U;
	Adc_ChannelObjType *chObjLast;
	uint32 offset;
	Std_ReturnType retVal = (Std_ReturnType) E_OK;

	SchM_Enter_Adc_ADC_EXCLUSIVE_AREA_0();

	retVal = Adc_getStreamPtrCheckDetError(Group, PtrToSamplePtr);
	if (((Std_ReturnType) E_OK) == retVal)
	{
		groupObj = &Adc_DrvObj.groupObj[Group];
		if (ADC_BUSY == groupObj->groupStatus)
		{
			*PtrToSamplePtr = NULL_PTR;
		}
		else
		{
			numSamples = (Adc_StreamNumSampleType) groupObj->validSampleCount;
			/* Reset ValidSampleCount after read process */
			groupObj->validSampleCount = 0U;

			chObjLast = &groupObj->chObj[groupObj->groupCfg.numChannels - 1U];
			if ((chObjLast->curResultBufPtr) <= (chObjLast->chResultBufPtr))
			{
				/* Pointer is at first element, so offset is last sample */
				offset = (uint32) groupObj->groupCfg.streamNumSamples - 1U;
			}
			else
			{
				offset =  (uint32)chObjLast->curResultBufPtr -  (uint32)chObjLast->chResultBufPtr;
				offset--;
			}

			*PtrToSamplePtr = (Adc_ValueGroupType *) &groupObj->resultBufPtr[offset];

			/* State transition after getting StreamLastPointer */
			if (ADC_COMPLETED == groupObj->groupStatus)
			{
				/* Conversion has not been finished, when the group
				 * was read. State transition to ADC_BUSY */
				groupObj->groupStatus = ADC_BUSY;
			}
			else
			{
				/* Group stops implicitly when ADC_STREAM_COMPLETED is
					* reached and the group is read. */
				groupObj->groupStatus = ADC_IDLE;
			}
		}
	}

	SchM_Exit_Adc_ADC_EXCLUSIVE_AREA_0();

	return numSamples;
}

#if (STD_ON == ADC_ENABLE_START_STOP_GROUP_API)
/*================================================================================================*/
/**
* @brief         Starts the conversion of all channels of the requested ADC Channel group.
* @param[in]     Group Numeric ID of requested ADC Channel group
* @param[inout]  None
* @param[out]    None
* @Return value  None
*/
/*================================================================================================*/
void Adc_StartGroupConversion(Adc_GroupType Group)
{
	Std_ReturnType retVal;
	Adc_GroupObjType *groupObj;

#if (STD_ON == ADC_DEV_ERROR_DETECT)
	if (((uint32) FALSE) == Adc_DrvIsInit)
	{
		Adc_reportDetError(ADC_SID_START_GROUP_CONVERSION, ADC_E_UNINIT);
	}
	else if (Group >= Adc_DrvObj.maxGroup)
	{
		Adc_reportDetError(ADC_SID_START_GROUP_CONVERSION, ADC_E_PARAM_GROUP);
	}
	else
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
	{
		groupObj = &Adc_DrvObj.groupObj[Group];

		SchM_Enter_Adc_ADC_EXCLUSIVE_AREA_0();

#if (STD_ON == ADC_DEV_ERROR_DETECT)
		if (NULL_PTR == groupObj->resultBufPtr)
		{
			Adc_reportDetError(
				ADC_SID_START_GROUP_CONVERSION, ADC_E_BUFFER_UNINIT);
		}
		else if (ADC_TRIGG_SRC_HW == groupObj->groupCfg.triggSrc)
		{
			Adc_reportDetError(
				ADC_SID_START_GROUP_CONVERSION, ADC_E_WRONG_TRIGG_SRC);
		}
		else
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
		{
			/* Call the start group API */
			retVal = Adc_startGroup(groupObj);
			if (((Std_ReturnType) E_NOT_OK) == retVal)
			{
				Adc_reportDetRuntimeError(ADC_SID_START_GROUP_CONVERSION, ADC_E_BUSY);
			}
		}

		SchM_Exit_Adc_ADC_EXCLUSIVE_AREA_0();
	}

	return;
}

/*================================================================================================*/
/**
* @brief         Stops the conversion of the requested ADC Channel group.
* @param[in]     Group Numeric ID of requested ADC Channel group
* @param[inout]  None
* @param[out]    None
* @Return value  None
*/
/*================================================================================================*/
void Adc_StopGroupConversion(Adc_GroupType Group)
{
	Adc_GroupObjType *groupObj;
	Std_ReturnType retVal = (Std_ReturnType) E_OK;

#if (STD_ON == ADC_DEV_ERROR_DETECT)
	if (((uint32) FALSE) == Adc_DrvIsInit)
	{
		Adc_reportDetError(ADC_SID_STOP_GROUP_CONVERSION, ADC_E_UNINIT);
	}
	else if (Group >= Adc_DrvObj.maxGroup)
	{
		Adc_reportDetError(ADC_SID_STOP_GROUP_CONVERSION, ADC_E_PARAM_GROUP);
	}
	else
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
	{
		groupObj = &Adc_DrvObj.groupObj[Group];

		SchM_Enter_Adc_ADC_EXCLUSIVE_AREA_0();

		if (ADC_TRIGG_SRC_HW == groupObj->groupCfg.triggSrc)
		{
#if (STD_ON == ADC_DEV_ERROR_DETECT)
			Adc_reportDetError(ADC_SID_STOP_GROUP_CONVERSION, ADC_E_WRONG_TRIGG_SRC);
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
			retVal = (Std_ReturnType) E_NOT_OK;
		}

		if (retVal == (Std_ReturnType) E_OK)
		{
			if (ADC_IDLE == groupObj->groupStatus)
			{
				Adc_reportDetRuntimeError(ADC_SID_STOP_GROUP_CONVERSION, ADC_E_IDLE);
			}
			else
			{
				/* Call the stop group API */
				Adc_stopGroup(groupObj);
			}
		}

		SchM_Exit_Adc_ADC_EXCLUSIVE_AREA_0();
	}

	return;
}
#endif  /* #if (STD_ON == ADC_ENABLE_START_STOP_GROUP_API) */

#if (STD_ON == ADC_READ_GROUP_API)
/*================================================================================================*/
/**
* @brief         Reads the group conversion result of the last completed conversion round of the
                 requested group and stores the channel values starting at the DataBufferPtr
                 address. The group channel values are stored in ascending channel number order.
* @param[in]     Group Numeric ID of requested ADC Channel group
* @param[inout]  None
* @param[out]    Reads the group conversion result of the last completed conversion round of the
                 requested group and stores the channel values starting at the DataBufferPtr
                 address. The group channel values are stored in ascending channel number order
* @Return value  E_OK: results are available and written to the data buffer
                 E_NOT_OK: no results are available or development error occured
*/
/*================================================================================================*/
Std_ReturnType Adc_ReadGroup(Adc_GroupType Group, Adc_ValueGroupType * DataBufferPtr)
{
	Std_ReturnType retVal = (Std_ReturnType) E_OK;
	Adc_GroupObjType *groupObj;

#if (STD_ON == ADC_DEV_ERROR_DETECT)
	if (((uint32) FALSE) == Adc_DrvIsInit)
	{
		Adc_reportDetError(ADC_SID_READ_GROUP, ADC_E_UNINIT);
		retVal = (Std_ReturnType) E_NOT_OK;
	}
	else if (Group >= Adc_DrvObj.maxGroup)
	{
		Adc_reportDetError(ADC_SID_READ_GROUP, ADC_E_PARAM_GROUP);
		retVal = (Std_ReturnType) E_NOT_OK;
	}
	else if (NULL_PTR == DataBufferPtr)
	{
		/* Note: This error return is not mentioned in spec */
		Adc_reportDetError(ADC_SID_READ_GROUP, ADC_E_PARAM_GROUP);
		retVal = (Std_ReturnType) E_NOT_OK;
	}
	else
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
	{
		groupObj = &Adc_DrvObj.groupObj[Group];

		SchM_Enter_Adc_ADC_EXCLUSIVE_AREA_0();

		if (ADC_IDLE == groupObj->groupStatus)
		{
			Adc_reportDetRuntimeError(ADC_SID_READ_GROUP, ADC_E_IDLE);
			retVal = (Std_ReturnType) E_NOT_OK;
		}
		else
		{
			if (ADC_BUSY == groupObj->groupStatus)
			{
				retVal = (Std_ReturnType) E_NOT_OK;
			}
			else
			{
				Adc_UpdateGroup(groupObj, DataBufferPtr);
			}
		}

		SchM_Exit_Adc_ADC_EXCLUSIVE_AREA_0();
	}

	return retVal;
}
#endif  /* #if (STD_ON == ADC_READ_GROUP_API) */

#if (STD_ON == ADC_GRP_NOTIF_CAPABILITY_API)
/*================================================================================================*/
/**
* @brief         Enables the notification mechanism for the requested ADC Channel group.
* @param[in]     Group Numeric ID of requested ADC Channel group
* @param[inout]  None
* @param[out]    None
* @Return value  None
*/
/*================================================================================================*/
void Adc_EnableGroupNotification(Adc_GroupType Group)
{
	Adc_GroupObjType *groupObj;

#if (STD_ON == ADC_DEV_ERROR_DETECT)
	if (((uint32) FALSE) == Adc_DrvIsInit)
	{
		Adc_reportDetError(ADC_SID_ENABLE_GROUP_NOTIFICATION, ADC_E_UNINIT);
	}
	else if (Group >= Adc_DrvObj.maxGroup)
	{
		Adc_reportDetError(
			ADC_SID_ENABLE_GROUP_NOTIFICATION, ADC_E_PARAM_GROUP);
	}
	else
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
	{
		groupObj = &Adc_DrvObj.groupObj[Group];

#if (STD_ON == ADC_DEV_ERROR_DETECT)
		/* Check group status */
		if ((Adc_GroupEndNotifyType)NULL_PTR ==
				groupObj->groupCfg.Adc_GroupEndNotification)
		{
			Adc_reportDetError(
				ADC_SID_ENABLE_GROUP_NOTIFICATION, ADC_E_NOTIF_CAPABILITY);
		}
		else
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
		{
			SchM_Enter_Adc_ADC_EXCLUSIVE_AREA_0();

			groupObj->isNotifyOn = (uint32) TRUE;

			SchM_Exit_Adc_ADC_EXCLUSIVE_AREA_0();
		}
	}

	return;
}

/*================================================================================================*/
/**
* @brief         Disables the notification mechanism for the requested ADC Channel group.
* @param[in]     Group Numeric ID of requested ADC Channel group
* @param[inout]  None
* @param[out]    None
* @Return value  None
*/
/*================================================================================================*/
void Adc_DisableGroupNotification(Adc_GroupType Group)
{
	Adc_GroupObjType *groupObj;

#if (STD_ON == ADC_DEV_ERROR_DETECT)
	if (((uint32) FALSE) == Adc_DrvIsInit)
	{
		Adc_reportDetError(ADC_SID_DISABLE_GROUP_NOTIFICATION, ADC_E_UNINIT);
	}
	else if (Group >= Adc_DrvObj.maxGroup)
	{
		Adc_reportDetError(
			ADC_SID_DISABLE_GROUP_NOTIFICATION, ADC_E_PARAM_GROUP);
	}
	else
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
	{
		groupObj = &Adc_DrvObj.groupObj[Group];

#if (STD_ON == ADC_DEV_ERROR_DETECT)
		/* Check group status */
		if ((Adc_GroupEndNotifyType)NULL_PTR ==
				groupObj->groupCfg.Adc_GroupEndNotification)
		{
			Adc_reportDetError(
				ADC_SID_DISABLE_GROUP_NOTIFICATION, ADC_E_NOTIF_CAPABILITY);
		}
		else
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
		{
			SchM_Enter_Adc_ADC_EXCLUSIVE_AREA_0();

			groupObj->isNotifyOn = (uint32) FALSE;

			SchM_Exit_Adc_ADC_EXCLUSIVE_AREA_0();
		}
	}

	return;
}
#endif  /* #if (STD_ON == ADC_GRP_NOTIF_CAPABILITY_API) */

#if (STD_ON == ADC_VERSION_INFO_API)
/*================================================================================================*/
/**
* @brief         Returns the version information of this module.
* @param[in]     None
* @param[inout]  None
* @param[out]    versioninfo Pointer to where to store the version information of this module
* @Return value  None
*/
/*================================================================================================*/
void Adc_GetVersionInfo(Std_VersionInfoType* versioninfo)
{
#if (STD_ON == ADC_DEV_ERROR_DETECT)
	if (NULL_PTR == versioninfo)
	{
		Adc_reportDetError(ADC_SID_GET_VERSION_INFO, ADC_E_PARAM_POINTER);
	}
	else
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
	{
		versioninfo->vendorID = ADC_VENDOR_ID;
		versioninfo->moduleID = ADC_MODULE_ID;
		versioninfo->sw_major_version = (uint8) ADC_SW_MAJOR_VERSION;
		versioninfo->sw_minor_version = (uint8) ADC_SW_MINOR_VERSION;
		versioninfo->sw_patch_version = (uint8) ADC_SW_PATCH_VERSION;
	}

	return;
}
#endif  /* #if (STD_ON == ADC_VERSION_INFO_API) */

/*================================================================================================*/
/**
* @brief         Obtain the corresponding group index via the group ID.
* @param[in]     Pointer to configuration set
* @param[in]     groupId
* @Return value  groupIndex
*/
/*================================================================================================*/
Adc_GroupType Adc_GroupIdx_Get(Adc_ConfigType* ConfigPtr,  Adc_GroupType groupId)
{
	uint8 grpIdx = 0;
	const Adc_GroupConfigType *grpCfg;
	Adc_GroupObjType *groupObj;
	Adc_HwUnitObjType *hwUnitObj;

#if (STD_ON == ADC_VARIANT_PRE_COMPILE)
	ConfigPtr = &ADC_INIT_CONFIG_PC;
#endif  /* (STD_ON == ADC_PRE_COMPILE_VARIANT) */

	for (grpIdx = 0U; grpIdx < ConfigPtr->maxGroup; grpIdx++) {
		grpCfg  = &ConfigPtr->groupCfg[grpIdx];
		groupObj = &Adc_DrvObj.groupObj[grpIdx];

		if(groupId == grpCfg->groupId) {
			hwUnitObj = groupObj->hwUnitObj;
			ConfigPtr->hwUnitCfg[ADC_HW_UNIT_ID_0].hwVref = hwUnitObj->hwUnitCfg.hwVref;
			break;
		}
	}
	if(grpIdx >= ConfigPtr->maxGroup) {
		return 0xFFU;
	}

	return grpIdx;
}

#define ADC_STOP_SEC_CODE
#include "Adc_MemMap.h"
