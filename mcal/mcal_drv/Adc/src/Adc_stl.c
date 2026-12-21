//PRQA S 0311, 3200 EOF
/**
 *  \file     Adc_stl.c
 *
 *  \brief    This file contains ADC MCAL driver stl functions
 *
 */

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */
#ifdef PRODUCT_AUTOSAR
#include "Adc_Cfg.h"
#include "Adc.h"
#include "Adc_Hw.h"
#include "Adc_Utils.h"
#include "Adc_Priv.h"
#include "McalLib.h"
#include "Reg_eSys_Common.h"
#include "StdRegMacros.h"
#else
#include "ax_adc_hw.h"
#include "printf.h"
#endif
#include "Thermal_Cfg.h"
#include "Adc_stl.h"

/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */

/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */

/* ========================================================================== */
/*                 Internal Function Declarations                             */
/* ========================================================================== */

/* Control debug print information output */
#ifdef ADC_STL_DEBUG_PRINT
#define adc_stl_debug_print(fmt, ...) Mcal_Printf("[DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
#define adc_stl_debug_print(fmt, ...) (void)0
#endif

/* ========================================================================== */
/*                            Global Variables                                */
/* ========================================================================== */

/* ========================================================================== */
/*                            Local Variables                                */
/* ========================================================================== */
#ifdef PRODUCT_AUTOSAR
#define ADC_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Adc_MemMap.h"

/* Save the group index corresponding to the voltage monitoring channel */
static Adc_GroupType Vol_GroupIdx = 0;

/* STL read buffer */
static Adc_ValueGroupType Adc_StlReadBuffer[1][5];

#define ADC_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Adc_MemMap.h"

#define ADC_START_SEC_VAR_INIT_UNSPECIFIED
#include "Adc_MemMap.h"
#endif

/* Used to save the register values that need to be periodically read back */
static struct adc_register_info ax_thermal_regs[] = {
	{AXERA_DIV_CLK_EN, 0x0},
	{AXERA_ADC_RSTN, 0x0},
	{AXERA_FILTER_VOL_TRIGGER_EN, 0x0},
	{AXERA_STAP_TEMP, 0x0},
	{AXERA_THM_MON_CH, 0x0},
	{AXERA_THM_TEMP_HIGH, 0x0},
	{AXERA_THM_TEMP_MEDIAN, 0x0},
	{AXERA_THM_TEMP_LOW, 0x0},
};

#ifdef PRODUCT_AUTOSAR
#define ADC_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Adc_MemMap.h"

#define ADC_START_SEC_CODE
#include "Adc_MemMap.h"
#endif
/**
 * @brief Converts an ADC step value to a voltage.
 *
 * This function takes an ADC step value and converts it to a corresponding voltage.
 * The conversion is based on the formula: vol = 900 * step.
 *
 * @param step The ADC step value, which is calculated as sample/vref * 4096.
 * @return The corresponding voltage value.
 */
static int step2vol(int step, int vref_step)
{
	double vol = 0.0;

	/* vol(mv) = step_meas/step_bg * 900 */
	vol = ((double)step / (double)vref_step) * 900.0;

	return (int)vol;
}

/**
 * @brief This function adc module Write-Rback implementation.
 *
 * @param set_addr The address to which the value should be written.
 * @param set_val The value to be written to the specified address.
 *
 */
void adc_stl_rback_written_config(uint32 set_addr, uint32 set_val)
{
	uint32 rback_val = 0, i = 0, j = 0;
	struct adc_register_info *reg_info = NULL_PTR;
	boolean ret, ret2;
	DIAG_ERROR(adc_write_rback_err, (int)DIAG_MID_ADC, (int)DIAG_EID_ADC_WRITE_RBACK_CHECK_ERROR, (int)0);
	DIAG_ERROR(adc_write_rback_odds_err, (int)DIAG_MID_ADC, (int)DIAG_EID_ADC_WRITE_RBACK_CHECK_ODDS_ERROR, (int)0);

	/* Keep trying until the maximum number of attempts */
	for (i = 0; i < AX_ADC_RBACK_RETRY; i++) {
#ifdef PRODUCT_AUTOSAR
		REG_WRITE32(set_addr, set_val);
		rback_val = REG_READ32(set_addr);
#else
		writel(set_val, set_addr);
		rback_val = readl(set_addr);
#endif
		/* (A & mask) != (B & mask) <==> (A ^ B) & mask */
		if (0U == (rback_val ^ set_val))
			break;
	}

	/* If it is a periodic readback register in the register table, update the periodic readback check value */
	for (j = 0; j < ARRAY_SIZE(ax_thermal_regs); j++) {
		if (ax_thermal_regs[j].reg_addr == set_addr) {
			reg_info = &ax_thermal_regs[j];
			reg_info->rd_val = rback_val;
			break;
		}
	}

	/* If the maximum number of attempts is reached, send an error to the diagnostic module */
	ret = Diag_ShouldInjection(&adc_write_rback_err);
	/* If the write-back is successful, report an occasional write-back read failure */
	ret2 = Diag_ShouldInjection(&adc_write_rback_odds_err);
	if (AX_ADC_RBACK_RETRY == i || (boolean)TRUE == ret) {
		(void)Diag_SendError(&adc_write_rback_err);
	} else if (i > 0U || (boolean)TRUE == ret2) {
		(void)Diag_SendError(&adc_write_rback_odds_err);
	}
}

/**
 * @brief Callback function for ADC cycle voltage monitoring.
 *
 * This function is called to monitor the voltage during an ADC cycle. It checks the status of the ADC group
 * and reads the group values if the status is completed. It then verifies the read values against expected
 * voltage levels and sends an error diagnostic if the values do not match or if an injection condition is met.
 *
 * @param pData Pointer to the data (unused in this function).
 * @return Returns E_OK if the operation is successful, otherwise returns an error code.
 */
static sint32 Adc_CycleVolMonitorSTLCallback(void *pData)
{
#ifdef PRODUCT_AUTOSAR
	boolean ret;
	Adc_StatusType status;
#if (ADC_READ_GROUP_API == STD_ON)
	Std_ReturnType retVal = (Std_ReturnType)E_OK;
#endif
	Adc_ValueGroupType Adc_AppReadBuffer[1][5];
	DIAG_ERROR(adc_vol_monitor_cycle_err, (int)DIAG_MID_ADC, (int)DIAG_EID_ADC_VOLTAGE_MONITOR_ERROR, (int)0);

	ax_memset(&Adc_AppReadBuffer[0][0], 0U, (int)(sizeof(Adc_ValueGroupType) * 5U));

	/* Check group status - it should be COMPLETED state */
	status = Adc_GetGroupStatus(Vol_GroupIdx);
	if ((status == (Adc_StatusType) ADC_COMPLETED) || (status == (Adc_StatusType) ADC_STREAM_COMPLETED)) {
#if (ADC_READ_GROUP_API == STD_ON)
		/* Read and store the result */
		retVal = Adc_ReadGroup(Vol_GroupIdx, &Adc_AppReadBuffer[0][0]);
		if (retVal != (Std_ReturnType)E_OK) {
			adc_stl_debug_print("ADC Group %d read buffer failed!!\n", Vol_GroupIdx);
			return (sint32)retVal;
		}

		/*channel idx 0 <----> 0.0v, VSS
		 *channel idx 1 <----> 0.8v, VDD_SAFETY
		 *channel idx 2 <----> 0.8v, VDD_MAIN
		 *channel idx 3 <----> 0.8v, VDD_NPU
		 *Error range within +-5%
		*/
		ret = Diag_ShouldInjection(&adc_vol_monitor_cycle_err);
		if(step2vol(Adc_AppReadBuffer[0][0], Adc_AppReadBuffer[0][4]) > 50 || \
				(step2vol(Adc_AppReadBuffer[0][1], Adc_AppReadBuffer[0][4]) < 760 || step2vol(Adc_AppReadBuffer[0][1], Adc_AppReadBuffer[0][4]) > 840) || \
				(step2vol(Adc_AppReadBuffer[0][2], Adc_AppReadBuffer[0][4]) < 760 || step2vol(Adc_AppReadBuffer[0][2], Adc_AppReadBuffer[0][4]) > 840) || \
				(step2vol(Adc_AppReadBuffer[0][3], Adc_AppReadBuffer[0][4]) < 760 || step2vol(Adc_AppReadBuffer[0][3], Adc_AppReadBuffer[0][4]) > 840) || \
				(boolean)TRUE == ret) {
			(void)Diag_SendError(&adc_vol_monitor_cycle_err);
		}
#endif
	}
#else
	boolean ret;
	int Adc_AppReadBuffer[1][5], i = 0;
	DIAG_ERROR(adc_vol_monitor_cycle_err, DIAG_MID_ADC, DIAG_EID_ADC_VOLTAGE_MONITOR_ERROR, 0);
	int vol_channel_group[] = {AX_THM_VSS_VOL_HW_CHN, AX_THM_VDD_SAF_VOL_HW_CHN, AX_THM_VDD_MAIN_VOL_HW_CHN, AX_THM_VDD_NPU_VOL_HW_CHN, AX_THM_VREF_HW_CHN};

	ax_memset(&Adc_AppReadBuffer[0][0], 0U, sizeof(int) * 5);
	for (i = 0; i < 5; i++) {
		Adc_AppReadBuffer[0][i] = ax_adc_monitor_mode_simple_get(vol_channel_group[i]);
	}
	/*channel idx 0 <----> 0.0v, VSS
	 *channel idx 1 <----> 0.8v, VDD_SAFETY
	 *channel idx 2 <----> 0.8v, VDD_MAIN
	 *channel idx 3 <----> 0.8v, VDD_NPU
	 *Error range within +-5%
	*/
	ret = Diag_ShouldInjection(&adc_vol_monitor_cycle_err);
	if(step2vol(Adc_AppReadBuffer[0][0], Adc_AppReadBuffer[0][4]) > 50 || \
				(step2vol(Adc_AppReadBuffer[0][1], Adc_AppReadBuffer[0][4]) < 760 || step2vol(Adc_AppReadBuffer[0][1], Adc_AppReadBuffer[0][4]) > 840) || \
				(step2vol(Adc_AppReadBuffer[0][2], Adc_AppReadBuffer[0][4]) < 760 || step2vol(Adc_AppReadBuffer[0][2], Adc_AppReadBuffer[0][4]) > 840) || \
				(step2vol(Adc_AppReadBuffer[0][3], Adc_AppReadBuffer[0][4]) < 760 || step2vol(Adc_AppReadBuffer[0][3], Adc_AppReadBuffer[0][4]) > 840) || \
				(boolean)TRUE == ret) {
		(void)Diag_SendError(&adc_vol_monitor_cycle_err);
	}
#endif

	return (sint32)E_OK;
}

#ifdef PRODUCT_AUTOSAR
/**
 * @brief Starts the voltage monitoring conversion for the specified ADC group.
 *
 * This function initializes the ADC configuration pointer, retrieves the group index
 * for the specified group ID, and starts the ADC group conversion if the group index
 * is valid. It also enables group notifications if the capability is enabled.
 *
 * @param GroupId The ID of the ADC group to start the conversion for.
 *
 * @return E_NOT_OK if the group index is invalid, otherwise no return value.
 *
 * @note This function is dependent on the ADC variant being post-build and the
 *       availability of the start/stop group API and group notification capability.
 */
static void Voltage_Monitor_Start_Conv(Adc_GroupType GroupId)
{
	static const Adc_ConfigType *Adc_ConfigPtr;
	Adc_GroupType GroupIdx = 0;
	Adc_StatusType status;

	#if (STD_ON == ADC_VARIANT_POST_BUILD)
	Adc_ConfigPtr = &AdcConfigSet;
#endif
	GroupIdx = Adc_GroupIdx_Get((Adc_ConfigType*)Adc_ConfigPtr, GroupId);
	if(0xFFU == GroupIdx) {
		adc_stl_debug_print("Invalid Group ID %d\n", GroupId);
	}

	/*save voltage channel group index*/
	Vol_GroupIdx = GroupIdx;

	ax_memset(&Adc_StlReadBuffer[0][0], 0U, (int)(sizeof (Adc_ValueGroupType) * 5U));
	status = (Adc_StatusType)Adc_SetupResultBuffer((Adc_GroupType) GroupIdx, &Adc_StlReadBuffer[0][0]);
	if (status != (Adc_StatusType)E_OK)
	{
		adc_stl_debug_print("ADC Group %d setup buffer failed!!\n", GroupIdx);
	}

#if (ADC_GRP_NOTIF_CAPABILITY_API == STD_ON)
	/* Enable notification */
	Adc_EnableGroupNotification(GroupIdx);
#endif

#if (ADC_ENABLE_START_STOP_GROUP_API == STD_ON)
	/* Start conversion */
	Adc_StartGroupConversion(GroupIdx);
#endif
}
#endif

/**
 * @brief Callback function for ADC cycle readback.
 *
 * This function performs a self-test by reading back ADC register values and comparing them
 * with expected values. If a mismatch is detected or if an error injection is requested,
 * an error is reported.
 *
 * @param pData Pointer to data (unused in this function).
 * @return E_OK on success.
 *
 */
static sint32 Adc_CycleRbackSTLCallback(void *pData)
{
	struct adc_register_info *reg_info = NULL_PTR;
	uint32 i = 0;
	sint32 ret = 0;
	DIAG_ERROR(adc_rback_cycle_err, (int)DIAG_MID_ADC, (int)DIAG_EID_ADC_PERIOD_RBACK_CHECK_ERROR, (int)0);
	boolean retw;

	for (i = 0; i < ARRAY_SIZE(ax_thermal_regs); i++) {
		reg_info = &ax_thermal_regs[i];
		retw = Diag_ShouldInjection(&adc_rback_cycle_err);
#ifdef PRODUCT_AUTOSAR
		if (reg_info->rd_val != REG_READ32(reg_info->reg_addr) || (boolean)TRUE == retw) {
#else
		if (reg_info->rd_val != readl(reg_info->reg_addr) || (boolean)TRUE == retw) {
#endif
			(void)Diag_SendError(&adc_rback_cycle_err);
		}
	}

	/* Start the voltage monitoring conversion */
	ret = Adc_CycleVolMonitorSTLCallback(NULL_PTR);

	return ret;
}

/**
 * @brief Performs temperature diagnosis for the ADC module.
 *
 * This function checks the provided temperature value against predefined thresholds
 * and reports errors if the temperature exceeds the high alarm value or falls outside
 * the acceptable range. It also handles error injection scenarios.
 *
 * @param temp The temperature value to be diagnosed.
 */
void Adc_Temp_Stl_Diagnosis(int temp)
{
	boolean ret;
	DIAG_ERROR(adc_over_temp_monitor_err, (int)DIAG_MID_ADC, (int)DIAG_EID_ADC_OVER_TEMP_MONITOR_ERROR, (int)0);
	DIAG_ERROR(adc_thm_range_check_err, (int)DIAG_MID_ADC, (int)DIAG_EID_ADC_THM_RANGE_CHECK_ERROR, (int)0);

	/* If the temperature exceeds the set high temperature alarm value, report an over-temperature error */
	ret = Diag_ShouldInjection(&adc_over_temp_monitor_err);
	if(temp > THM_TRIGGER_REPORT_TEMP || (boolean)TRUE == ret) {
		(void)Diag_SendError(&adc_over_temp_monitor_err);
	}

	/* If the temperature value exceeds the upper limit of the range or is below the lower limit of the range, report a range error */
	ret = Diag_ShouldInjection(&adc_thm_range_check_err);
	if(temp > THM_UPPER_RANGE_LIMIT || temp < THM_LOW_RANGE_LIMIT || (boolean)TRUE == ret) {
		(void)Diag_SendError(&adc_thm_range_check_err);
	}
}

/**
 * @brief Performs a redundancy check on two temperature readings.
 *
 * This function calculates the absolute difference between two temperature
 * readings and checks if the difference exceeds a predefined threshold. If the
 * threshold is exceeded or if a diagnostic injection condition is met, a
 * redundancy error is reported.
 *
 * @param temp0 The first temperature reading.
 * @param temp1 The second temperature reading.
 *
 * @note The function uses a diagnostic mechanism to determine if an error
 *       should be injected and reports the error accordingly.
 */
void Adc_Temp_Redundance_Check(int temp0, int temp1)
{
	boolean ret;
	int temp_diff = 0;
	DIAG_ERROR(adc_thm_redundance_err, (int)DIAG_MID_ADC, (int)DIAG_EID_ADC_THM_REDUNDANCE_ERROR, (int)0);

	/* Calculate the absolute value of the temperature difference */
	temp_diff = temp0 - temp1;
	if(temp_diff < 0) {
		temp_diff = -temp_diff;
	}

	/* If the temperature difference exceeds the set threshold, report a redundancy error */
	ret = Diag_ShouldInjection(&adc_thm_redundance_err);
	if(temp_diff > THM_REDUNDANCE_DIFF || (boolean)TRUE == ret) {
		(void)Diag_SendError(&adc_thm_redundance_err);
	}
}

/**
 * @brief Initializes the ADC Cycle self-test library (STL).
 *
 * This function registers the periodic readback and voltage monitor STL cycle
 * callback functions with the diagnostic module. It also enables four internal
 * voltage monitoring channels to start sampling.
 *
 * @return Std_ReturnType
 *         - E_OK: Initialization successful.
 *         - E_NOT_OK: Initialization failed.
 */
Std_ReturnType Adc_Cycle_Stl_Init(void)
{
	Std_ReturnType ret;

	/* Register the periodic readback STL cycle callback function */
	ret = Diag_AddModuleCycleCallback(DIAG_MID_ADC, Adc_CycleRbackSTLCallback, NULL_PTR);
	if ((Std_ReturnType)E_OK != ret) {
		adc_stl_debug_print("Failed to register cycle readback callback\n");
		return E_NOT_OK;
	}

#ifdef PRODUCT_AUTOSAR
	/* Enable four internal voltage monitoring channels to start sampling */
	Voltage_Monitor_Start_Conv(VOL_ADC_GROUP_ID);
#endif

	return ret;
}

#ifdef PRODUCT_AUTOSAR
#define ADC_STOP_SEC_CODE
#include "Adc_MemMap.h"
#endif