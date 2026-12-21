//PRQA S 0311, 1841, 3200, 4542 EOF

/**
*   @file    CDD_thm.c
*   @version 1.0.0
*
*   @brief   AUTOSAR THERMAL - axera rpmsg thermal driver.
*   @details This file contains the functions defined by AutoSAR.
*
*   @addtogroup THERMAL
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : THERMAL
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifdef __cplusplus
extern "C"
{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "StdRegMacros.h"
#include "Ipc.h"
#include "Ipc_cfg.h"
#include "Det.h"
#include "McalLib.h"
#include "thermal.h"
#include "thermal_type.h"
#include "Adc.h"
#include "Adc_Hw.h"
#include "Adc_Cfg.h"
#include "Thermal_Cfg.h"

#if (CONFIG_ADC_AXERA_STL == STD_ON)
#include "Adc_stl.h"
#endif

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
                                        FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
                              LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/
#define THM_ADC_GROUP_ID    ADC_GROUP_ID_16

/*==================================================================================================
                                       GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
                                       LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
                                       LOCAL FUNCTIONS
==================================================================================================*/
#ifdef THM_DEBUG_PRINT
#define thm_debug_print(fmt, ...) Mcal_Printf("[DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
#define thm_debug_print(fmt, ...) (void)0
#endif

#define THM_START_SEC_VAR_NO_INIT_32
#include "Thm_MemMap.h"

/* THM read buffer */
static Adc_ValueGroupType Adc_ThmReadBuffer[1][3];

#define THM_STOP_SEC_VAR_NO_INIT_32
#include "Thm_MemMap.h"
/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define THM_START_SEC_CODE
#include "Thm_MemMap.h"
/**
 * @brief Converts a step value to a temperature value.
 *
 * This function takes an integer step value and converts it to a temperature
 * value in degrees Celsius. The conversion is based on a specific formula
 * that involves several constants and a reference voltage (vref_vol).
 *
 * @param step The step value to be converted to temperature.
 * @return The calculated temperature in degrees Celsius.
 */
static int step2temp(int step, int vref_step)
{
	/*temp= ((step / step_bg* 0.90)*445.34 – 289.19) * 1000.0 */
	double temp = 0.0;
	temp = ((((double)step / (double)vref_step) * 0.90) * 445.34 - 289.19) * 1000.0;

	return (int)temp;
}

/**
 * @brief Converts a temperature value to a step value.
 *
 * This function takes a temperature value in degrees Celsius and converts it
 * to a corresponding step value based on a specific formula.
 *
 * @param temp The temperature value in degrees Celsius.
 * @return The corresponding step value.
 */
static int temp2step(int temp)
{
	/*step = (int)(((temp / 1000.0) + 273) * (4096.0 * 0.002368492) / 1.8)*/
	const double factor = (4096.0 * 0.002368492) / 1800.0;
	double step_float = 0.0;

	step_float = ((double)temp + 273000.0) * factor;

	return (int)step_float;
}

static Std_ReturnType Thermal_Group_Get(Adc_GroupType Group, struct thermal_virt_msg *msg)
{
	Adc_StatusType status;
#if (ADC_READ_GROUP_API == STD_ON)
	Std_ReturnType retVal = (Std_ReturnType)E_OK;
#endif
	Adc_ValueGroupType Adc_AppReadBuffer[1][3];

	ax_memset(&Adc_AppReadBuffer[0][0], 0U, (uint32)(sizeof (Adc_ValueGroupType) * 3U));

	/* Check group status - it should be COMPLETED state */
	status = Adc_GetGroupStatus(Group);
	if ((status == (Adc_StatusType) ADC_COMPLETED) || (status == (Adc_StatusType) ADC_STREAM_COMPLETED)) {
#if (ADC_READ_GROUP_API == STD_ON)
		/* Read and store the result */
		retVal = Adc_ReadGroup(Group, &Adc_AppReadBuffer[0][0]);
		if (retVal != (Std_ReturnType)E_OK) {
			thm_debug_print("ADC Group %d read buffer failed!!\n", Group);
			return retVal;
		}

		msg->temp = step2temp(Adc_AppReadBuffer[0][msg->channel], Adc_AppReadBuffer[0][2]);
		msg->state = (int)E_OK;
#endif

#if (CONFIG_ADC_AXERA_STL == STD_ON)
		Adc_Temp_Stl_Diagnosis(msg->temp);
		Adc_Temp_Redundance_Check(step2temp(Adc_AppReadBuffer[0][0], Adc_AppReadBuffer[0][2]), step2temp(Adc_AppReadBuffer[0][1], Adc_AppReadBuffer[0][2]));
#endif
	} else {
		retVal = (Std_ReturnType)E_NOT_OK;
	}

	return retVal;
}

/**
* @brief   This function handles Thermal rpmsg messages.
* @details This function reads the Thermal message and processes it
*          Read Thermal rpmsg messages.
*          Check Thermal messages.
*          Processing Thermal messages
*/
int Thermal_Rpmsg_Process(void)
{
	int RxGetLen = 0, ret = 0;
	Adc_GroupType Groupidx = 0;
	Std_ReturnType status;
	const Adc_ConfigType *Adc_ConfigPtr;
	struct thermal_virt_msg thermal_msg_buf;
	struct thermal_virt_msg *pBuffer = &thermal_msg_buf;
	Adc_GroupType GroupId = THM_ADC_GROUP_ID;

	ret = IpcEptLinkStatusCheck((int)SampleEpt_THM_ID);
	if(LINK_UP != ret) {
		return CDD_IPC_NOT_READY;
	}

	RxGetLen = IpcReadData((int)SampleEpt_THM_ID, (char *)pBuffer, (int)sizeof(struct thermal_virt_msg));
	if (RxGetLen > 0) {
		if (RxGetLen != (int)sizeof(thermal_msg_buf)) {
			thm_debug_print("thermal get rpmsg unmatched len, 0x%x\n", RxGetLen);
			return CDD_IPC_NOT_OK;
		}

		if(THM_DATA_GET == pBuffer->cmd) {
#if (STD_ON == ADC_VARIANT_POST_BUILD)
			Adc_ConfigPtr = &AdcConfigSet;
#endif
			Groupidx = Adc_GroupIdx_Get((Adc_ConfigType*)Adc_ConfigPtr, GroupId);
			if(0xFFU == Groupidx) {
				thm_debug_print("Thermal_Rpmsg_Process get groupId %d groupIdx failure\n", GroupId);
				return (int)E_NOT_OK;
			}

			status = Thermal_Group_Get((Adc_GroupType)Groupidx, pBuffer);
			if(status != (Std_ReturnType)E_OK) {
				pBuffer->state = (int)E_NOT_OK;
			}
		}

		ret = IpcSendData((int)SampleEpt_THM_ID, pBuffer, (uint32)RxGetLen);
		if(ret == CDD_IPC_NOT_OK){
			thm_debug_print("endpoint[%d] senddata failure\n", SampleEpt_THM_ID);
			return CDD_IPC_NOT_OK;
		}
	}

	return 0;
}
#if 1
/**
 * @brief Starts the ADC conversion for the specified group.
 *
 * @param grpIdx The index of the ADC group to start the conversion for.
 *
 * @note This function assumes that the ADC group notification capability and the start/stop
 *       group API are enabled through configuration macros.
 *
 * @warning If the ADC group is not idle, a message will be printed indicating that the group
 *          is not idle.
 */
static void Thermal_Start_Conv(uint32 grpIdx)
{
	Adc_StatusType status;

	/* Check group status - it should be idle */
	status = Adc_GetGroupStatus((Adc_GroupType) grpIdx);
	if (status != ADC_IDLE)
	{
		thm_debug_print("ADC Group %d is not IDLE!!\n", grpIdx);
	}

	ax_memset(&Adc_ThmReadBuffer[0][0], 0U, (int)(sizeof (Adc_ValueGroupType) * 2U));
	status = (Adc_StatusType)Adc_SetupResultBuffer((Adc_GroupType) grpIdx, &Adc_ThmReadBuffer[0][0]);
	if (status != (Adc_StatusType)E_OK)
	{
		thm_debug_print("ADC Group %d setup buffer failed!!\n", grpIdx);
	}

#if (ADC_GRP_NOTIF_CAPABILITY_API == STD_ON)
	/* Enable notification */
	Adc_EnableGroupNotification((Adc_GroupType) grpIdx);
#endif  /* #if (ADC_GRP_NOTIF_CAPABILITY_API == STD_ON) */

#if (ADC_ENABLE_START_STOP_GROUP_API == STD_ON)
	/* Start conversion */
	Adc_StartGroupConversion((Adc_GroupType) grpIdx);
#endif  /* #if (ADC_ENABLE_START_STOP_GROUP_API == STD_ON) */
}

/**
 * @brief Configures the thermal abort settings.
 * @details This function sets or clears the thermal abort enable bit in the safety reset control register
 *          based on the THERMAL_ABORT_EN configuration macro.
 */
static void Termal_Abort_Config(void)
{
	uint32 val = 0U;

	/*low temp*/
	val = (uint32)temp2step(THERMAL_TEMP_LOW) & 0xFFF; // Ensure the value fits within 12 bits
	adc_inter_reg_write(AXERA_THM_TEMP_LOW, val);

	/*median temp*/
	val = (uint32)temp2step(THERMAL_TEMP_MEDIAN) & 0xFFF; // Ensure the value fits within 12 bits
	adc_inter_reg_write(AXERA_THM_TEMP_MEDIAN, val);

	/*default high temp*/
	adc_inter_reg_write(AXERA_THM_TEMP_HIGH, 0xFFF);

	/*en thm abort*/
#if (THERMAL_ABORT_EN == STD_ON)
	val = (uint32)temp2step(THERMAL_TEMP_HIGH) & 0xFFF; // Ensure the value fits within 12 bits
	adc_inter_reg_write(AXERA_THM_TEMP_HIGH, val);
	REG_WRITE32(SAFETY_RST_CTRL_SET, ABORT_THM_EN);
#endif
}
#endif
/**
* @brief   This function initializes the Thermal module.
* @details This function initializes the ADC module and starts the conversion for the thermal group.
*/
void Thermal_Init(void)
{
	Adc_GroupType GroupIdx = 0;
	Adc_GroupType GroupId = THM_ADC_GROUP_ID;

#if (STD_ON == ADC_VARIANT_POST_BUILD)
	const Adc_ConfigType *Adc_ConfigPtr = &AdcConfigSet;
#endif
	Adc_Init(Adc_ConfigPtr);

	GroupIdx = Adc_GroupIdx_Get((Adc_ConfigType*)Adc_ConfigPtr, GroupId);
	if(0xFFU == GroupIdx) {
		thm_debug_print("Thermal_Demo get groupId %d groupIdx failure\n", GroupId);
		return;
	}

	/*thm abort config*/
	Termal_Abort_Config();

	/*start thermal two channel conv*/
	Thermal_Start_Conv((uint32)GroupIdx);

	return;
}

#define THM_STOP_SEC_CODE
#include "Thm_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */

