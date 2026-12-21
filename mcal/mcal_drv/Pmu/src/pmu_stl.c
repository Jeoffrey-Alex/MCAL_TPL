/**
*   @file    pmu_stl.c
*   @version 1.0.0
*
*   @brief   AUTOSAR PMU - axera rpmsg pmu stl driver.
*   @details This file contains the functions defined by AutoSAR.
*
*   @addtogroup PMU
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : PMU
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
#include "pmu.h"
#include "pmu_type.h"
#include "pmu_reg_sys.h"
#include "Diag.h"
#include "Diag_Cfg.h"
#include "pmu_stl.h"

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

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/

#define PMU_START_SEC_CODE
#include "Pmu_MemMap.h"
/**
 * @brief Callback function for PMU cycle STL.
 * This function is called as a callback for the PMU cycle STL. It checks for
 *
 * errors in the PMU cycle and sends a diagnostic error if an error is detected.
 * @param pData Pointer to the data passed to the callback function.
 * @return E_OK (0) if the function executes successfully.
 */
static sint32 Pmu_CycleSTLCallback(void *pData)
{
	DIAG_ERROR(pmu_cycle_err,(int) DIAG_MID_PMU, (int)DIAG_EID_PMU_WRITE_RBACK_CHECK_ERROR, (int)0);
	DIAG_ERROR(pmu_main_power_err,(int) DIAG_MID_PMU, (int)DIAG_EID_PMU_MAIN_POWER_OFF, (int)0);
	boolean ret;

	enum pmu_sleep_state pmuSleepState = Main_Pmu_Sleep_State_Read();
	if ( (MAIN_SUSPEND_START == pmuSleepState) ||
		 (MAIN_SUSPEND_COMPLETE == pmuSleepState) ||
		 (MAIN_NOT_READY == pmuSleepState) ||
		 (MAIN_RESUME_START == pmuSleepState) ) {
		/* If the PMU is in suspend complete resume start or suspend start state, return E_OK */
		return (int)E_OK;
	}

	/* Check the dummy register to determine if an A-core PMU STL error has occurred */
	ret = Diag_ShouldInjection(&pmu_cycle_err);
	if ((AXERA_PMU_STL_ERR_MAGIC == REG_READ32(COMMON_SYS_GLB_DUMMY_SW2)) || ((boolean)TRUE == ret)) {
		(void)Diag_SendError(&pmu_cycle_err);
		/* Clear the dummy register as no other software can recover from this error */
		REG_WRITE32(COMMON_SYS_GLB_DUMMY_SW2, 0);
	}

	/* Check main power status */
	ret = Diag_ShouldInjection(&pmu_main_power_err);
	if (0U == (REG_READ32(MAIN_READY_ADDR)) || ((boolean)TRUE == ret)) {
		(void)Diag_SendError(&pmu_main_power_err);
	}

	return (int)E_OK;
}

/**
 * @brief Initializes the PMU STL module.
 *
 * This function registers the PMU STL callback with the diagnostic module.
 *
 * @return Std_ReturnType
 *         - E_OK: Initialization successful.
 *         - E_NOT_OK: Initialization failed.
 */
Std_ReturnType Pmu_Stl_Init(void)
{
	Std_ReturnType ret;

	ret = Diag_AddModuleCycleCallback(DIAG_MID_PMU, Pmu_CycleSTLCallback, NULL_PTR);
	if ((Std_ReturnType)E_OK != ret) {
		return E_NOT_OK;
	}

	return ret;
}

#define PMU_STOP_SEC_CODE
#include "Pmu_MemMap.h"
#ifdef __cplusplus
}
#endif
/** @} */

