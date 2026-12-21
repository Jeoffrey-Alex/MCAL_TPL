//PRQA S 0404 EOF
/**
*   @file Bus_stl.c
*   @version 1.0.0
*
*   @brief    This file contains Bus CDD driver STL functions
*   @details  Contains the BUS STL function
*
*   @addtogroup Bus_stl
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Bus_stl
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifdef __cplusplus
extern "C"{
#endif

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */
#include "Bus_stl.h"
#include "Bus_Hw.h"
#include "Diag.h"
#include "Diag_Cfg.h"
#include "McalLib.h"
#include "Reg_eSys_Common.h"
#include "StdRegMacros.h"
#include "Ecm.h"

/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */
/* Control debug print information output */
//#define BUS_STL_DEBUG_PRINT

#ifdef BUS_STL_DEBUG_PRINT
#define Bus_Stl_Debug(fmt, ...) (void)Mcal_Printf("[BUS STL DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
#define Bus_Stl_Debug(fmt, ...) (void)0
#endif
#define Bus_Stl_Print(fmt, ...) (void)Mcal_Printf("[BUS STL] " fmt "\n", ##__VA_ARGS__)


#define AXERA_DEBUG_SYS_GLB_BASE             ((uint32)0x4000000)
#define AXERA_CPU_SYS_GLB_BASE               ((uint32)0x8010000)

#define GLB_AON_R5F_AXIRESP2INT_SET         (0x128u)
#define GLB_AON_R5F_AXIRESP2INT_CLR         (0x12cu)
#define GLB_AON_R5F_AXIRESP2INT_STS         (0x130u)

#define GLB_FAB_INT_INFO_F0                 (0x12cu)
#define GLB_FAB_INT_CLR                     (0x120u)
#define DEBUG_SYS_GLB_FAB_IRQ_CTRL          (0x20u)
#define DEBUG_SYS_GLB_IRQ_CLR_SET           (0x424u)
#define DEBUG_SYS_GLB_IRQ_CLR_CLR           (0x824u)

#define GLB_FAB_ERR_INJ_F0                  (0x1c0u)
#define GLB_FAB_ERR_INJ_F0_SET              (0x1c4u)
#define GLB_FAB_ERR_INJ_F0_CLR              (0x1c8u)
#define GLB_FAB_ERR_INJ_F1                  (0x1ccu)
#define GLB_FAB_ERR_INJ_F1_SET              (0x1d0u)
#define GLB_FAB_ERR_INJ_F1_CLR              (0x1d4u)

#define DEBUG_SYS_GLB_DUMMY_SW1             (0x30u)
#define CPU_SYS_GLB_DUMMY_SW3               (0xbcu)

#define ECM_FAULT_FAB_START               (23u + 1u)
#define ECM_FAULT_FAB_END                 (60u + 1u)

/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */

/* ========================================================================== */
/*                 Internal Function Declarations                             */
/* ========================================================================== */


/* ========================================================================== */
/*                            Global Variables                                */
/* ========================================================================== */

/* ========================================================================== */
/*                            Local Variables                                */
/* ========================================================================== */

/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */
#define BUS_START_SEC_CODE
#include "Bus_MemMap.h"

/**
 * @brief Executes the Bus Safety Test Logic (STL) cycle.
 *
 * This function performs diagnostic checks
 *
 * @param pData Pointer to data (currently unused in this function).
 *
 * @return E_OK Always returns E_OK to indicate successful execution.
 *
 */
static sint32 Bus_Stl_Cycle(void *pData)
{
	boolean ret_inj_bus_m10 = FALSE, ret_inj_bus_s1 = FALSE, ret_inj_bus_m9 = FALSE, ret_inj_bus_s0 = FALSE, ret_inj_bus_m7 = FALSE;

	DIAG_ERROR(bus_err_m10, (int)DIAG_MID_SAFETY_BUS, (int)DIAG_EID_SAFETY_BUS_SCIC_OUT_M10_ERROR, (int)0);
	DIAG_ERROR(bus_err_s1,  (int)DIAG_MID_SAFETY_BUS, (int)DIAG_EID_SAFETY_BUS_SCIC_OUT_S1_ERROR,  (int)0);
	DIAG_ERROR(bus_err_m9,  (int)DIAG_MID_SAFETY_BUS, (int)DIAG_EID_SAFETY_BUS_SCIC_IN_M9_ERROR,   (int)0);
	DIAG_ERROR(bus_err_s0,  (int)DIAG_MID_SAFETY_BUS, (int)DIAG_EID_SAFETY_BUS_SCIC_IN_S0_ERROR,   (int)0);
	DIAG_ERROR(bus_err_m7,  (int)DIAG_MID_SAFETY_BUS, (int)DIAG_EID_SAFETY_BUS_CE_M7_ERROR,        (int)0);

	ret_inj_bus_m10 = Diag_ShouldInjection(&bus_err_m10);
	if((boolean)TRUE == ret_inj_bus_m10) {
		Bus_Stl_Print("Bus_Stl_Cycle: inject to m10  sw enter flush mode \n");
		REG_WRITE32((uint32 *)(AXERA_ISO_M_10_BASEADDR +  ISO_M_MISC_FLUSH_SET), ISO_M_MISC_FLUSH_SET_MASK_ENTER_SW_SET);
	}

	ret_inj_bus_s1 = Diag_ShouldInjection(&bus_err_s1);
	if((boolean)TRUE == ret_inj_bus_s1) {
		Bus_Stl_Print("Bus_Stl_Cycle: inject to s1  sw enter flush mode \n");
		REG_WRITE32((uint32 *)(AXERA_ISO_S_1_BASEADDR +  ISO_S_MISC_FLUSH_SET), ISO_S_MISC_FLUSH_SET_MASK_ENTER_SET);
	}

	ret_inj_bus_m9 = Diag_ShouldInjection(&bus_err_m9);
	if((boolean)TRUE == ret_inj_bus_m9) {
		Bus_Stl_Print("Bus_Stl_Cycle: inject to m9  sw enter flush mode \n");
		REG_WRITE32((uint32 *)(AXERA_ISO_M_9_BASEADDR +  ISO_M_MISC_FLUSH_SET), ISO_M_MISC_FLUSH_SET_MASK_ENTER_SW_SET);
	}

	ret_inj_bus_s0 = Diag_ShouldInjection(&bus_err_s0);
	if((boolean)TRUE == ret_inj_bus_s0) {
		Bus_Stl_Print("Bus_Stl_Cycle: inject to s0  sw enter flush mode \n");
		REG_WRITE32((uint32 *)(AXERA_ISO_S_0_BASEADDR +  ISO_S_MISC_FLUSH_SET), ISO_S_MISC_FLUSH_SET_MASK_ENTER_SET);
	}

	ret_inj_bus_m7 = Diag_ShouldInjection(&bus_err_m7);
	if((boolean)TRUE == ret_inj_bus_m7) {
		Bus_Stl_Print("Bus_Stl_Cycle: inject to m7  sw enter flush mode \n");
		REG_WRITE32((uint32 *)(AXERA_ISO_M_7_BASEADDR +  ISO_M_MISC_FLUSH_SET), ISO_M_MISC_FLUSH_SET_MASK_ENTER_SW_SET);
	}

	return (sint32)E_OK;
}

/**
 * @brief Handler for Safety Bus Reserve Access errors.
 *
 * The function checks and handles:
 *   - Safety fabric interrupt errors.
 *   - AXI response error interrupts.
 *   - Debug fabric interrupt errors.
 *
 * No parameters or return value.
 */
void Safety_Bus_Reserver_Access_Handler(void)
{
	DIAG_ERROR(bus_err, (int)DIAG_MID_SAFETY_BUS, (int)DIAG_EID_SAFETY_BUS_RESERVE_ACCESS_ERROR, (int)0);
	uint32 bus_info = 0;

	bus_info = REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_FAB_INT_INFO_F0);
	if(0U != (bus_info & 0x3ffffffu)) {
		Bus_Stl_Print("Detected safe fab int, fab_int_info_f0:0x%x", bus_info);
		(void)Diag_SendError(&bus_err);
		REG_WRITE32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_FAB_INT_CLR, 0x7fffffffu);
		REG_WRITE32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_FAB_INT_CLR, 0x0u);
		Bus_Stl_Print("After fault clear, fab_int_info_f0:0x%x", REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_FAB_INT_INFO_F0));
	}

	bus_info = REG_READ32(AXERA_GLB_AON_BASEADDR + GLB_AON_R5F_AXIRESP2INT_STS);
	if(0U != (bus_info & (BIT(0)|BIT(1)))) {
		Bus_Stl_Print("Detected core0 axiresp err int, axiresp2int_sts:0x%x", bus_info);
		(void)Diag_SendError(&bus_err);
		REG_WRITE32(AXERA_GLB_AON_BASEADDR + GLB_AON_R5F_AXIRESP2INT_SET, (BIT(2)|BIT(3)));
		REG_WRITE32(AXERA_GLB_AON_BASEADDR + GLB_AON_R5F_AXIRESP2INT_CLR, (BIT(2)|BIT(3)));
		Bus_Stl_Print("After fault clear, axiresp2int_sts:0x%x", REG_READ32(AXERA_GLB_AON_BASEADDR + GLB_AON_R5F_AXIRESP2INT_STS));
	}
	if(0U != (bus_info & (BIT(4)|BIT(5)))) {
		Bus_Stl_Print("Detected core1 axiresp err int, axiresp2int_sts:0x%x", bus_info);
		(void)Diag_SendError(&bus_err);
		REG_WRITE32(AXERA_GLB_AON_BASEADDR + GLB_AON_R5F_AXIRESP2INT_SET, (BIT(14)|BIT(15)));
		REG_WRITE32(AXERA_GLB_AON_BASEADDR + GLB_AON_R5F_AXIRESP2INT_CLR, (BIT(14)|BIT(15)));
		Bus_Stl_Print("After fault clear, axiresp2int_sts:0x%x", REG_READ32(AXERA_GLB_AON_BASEADDR + GLB_AON_R5F_AXIRESP2INT_STS));
	}

	bus_info = REG_READ32(AXERA_DEBUG_SYS_GLB_BASE + DEBUG_SYS_GLB_FAB_IRQ_CTRL);
	if(0U != (bus_info & (BIT(4)|BIT(5)))) {
		Bus_Stl_Print("Detected debug fab int, fab_irq_ctrl:0x%x", bus_info);
		(void)Diag_SendError(&bus_err);
		REG_WRITE32(AXERA_DEBUG_SYS_GLB_BASE + DEBUG_SYS_GLB_IRQ_CLR_SET, BIT(8));
		REG_WRITE32(AXERA_DEBUG_SYS_GLB_BASE + DEBUG_SYS_GLB_IRQ_CLR_CLR, BIT(8));
		Bus_Stl_Print("After fault clear, fab_irq_ctrl:0x%x", REG_READ32(AXERA_DEBUG_SYS_GLB_BASE + DEBUG_SYS_GLB_FAB_IRQ_CTRL));
	}

	return;
}

/**
 * @brief   ECM (Error Correction Module) service routine for Safety Bus ECC correct errors.
 *
 * This function handles ECC (Error Correction Code) errors detected on the bus by the ECM (Error Correction Module).
 *
 * @param   hw_code     Hardware code associated with the interrupt/event.
 * @param   pdata       Pointer to additional data (unused).
 *
 * @return  Always returns 0.
 */
static sint32 Bus_Stl_Ecm_Bus_Ecc_Correct_Isr (uint32 hw_code, void *pdata)
{
	DIAG_ERROR(bus_ecc_err, (int)DIAG_MID_SAFETY_BUS, (int)DIAG_EID_SAFETY_BUS_CORRECT_ECC_ERROR, (int)0);

	Bus_Stl_Print("Enter ecm sub handler(bus ecc correct):  hw_code %d", hw_code);

	Bus_Stl_Print("Detected ecm bus ecc and now ERR_INJ_F0:0x%x ERR_INJ_F1:0x%x", REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_FAB_ERR_INJ_F0), REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_FAB_ERR_INJ_F1));
	(void)Diag_SendError(&bus_ecc_err);

	REG_WRITE32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_FAB_ERR_INJ_F0, 0x0);
	REG_WRITE32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_FAB_ERR_INJ_F1, 0x0);
	Bus_Stl_Print("After fault clear and now ERR_INJ_F0:0x%x ERR_INJ_F1:0x%x", REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_FAB_ERR_INJ_F0), REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_FAB_ERR_INJ_F1));
	return 0;
}

/**
 * @brief   ECM (Error Correction Module) service routine for Safety Bus ECC uncorrect errors.
 *
 * This function handles ECC (Error Correction Code) errors detected on the bus by the ECM (Error Correction Module).
 *
 * @param   hw_code     Hardware code associated with the interrupt/event.
 * @param   pdata       Pointer to additional data (unused).
 *
 * @return  Always returns 0.
 */
static sint32 Bus_Stl_Ecm_Bus_Ecc_UnCorrect_Isr (uint32 hw_code, void *pdata)
{
	DIAG_ERROR(bus_ecc_err, (int)DIAG_MID_SAFETY_BUS, (int)DIAG_EID_SAFETY_BUS_UNCORRECT_ECC_ERROR, (int)0);

	Bus_Stl_Print("Enter ecm sub handler(bus ecc uncorrect):  hw_code %d", hw_code);

	Bus_Stl_Print("Detected ecm bus ecc and now ERR_INJ_F0:0x%x ERR_INJ_F1:0x%x", REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_FAB_ERR_INJ_F0), REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_FAB_ERR_INJ_F1));
	(void)Diag_SendError(&bus_ecc_err);

	REG_WRITE32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_FAB_ERR_INJ_F0, 0x0);
	REG_WRITE32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_FAB_ERR_INJ_F1, 0x0);
	Bus_Stl_Print("After fault clear and now ERR_INJ_F0:0x%x ERR_INJ_F1:0x%x", REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_FAB_ERR_INJ_F0), REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_FAB_ERR_INJ_F1));
	return 0;
}

/**
 * @brief Register Basic STL for reserver space access monitor, bus ecc monitor.
 *
 * @return Always returns 0.
 */
static uint32 Bus_Stl_Basic_Register(void)
{
	/* reserver space access monitor stl init */
	REG_WRITE32(AXERA_GLB_AON_BASEADDR + GLB_AON_R5F_AXIRESP2INT_CLR, BIT(0)|BIT(1)|BIT(18)|BIT(19)); /* core axiresp_err bypass=0 */

	/* Debug for inject reserver space access err */
	//REG_READ32(0x520100);

	Bus_Stl_Debug("Bus_Stl_Basic_Register reserver space access monitor done.");


	/* bus ecc stl init */
	uint32 channel = 0;
	for(channel = ECM_FAULT_FAB_START;channel < ECM_FAULT_FAB_END; channel++) {
		Ecm_RequestChannel(channel, 0, Bus_Stl_Ecm_Bus_Ecc_Correct_Isr, NULL);
		Ecm_RequestChannel(channel, 1, Bus_Stl_Ecm_Bus_Ecc_UnCorrect_Isr, NULL);
	}

	/* Debug for inject bus ecc err */
	//REG_WRITE32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_FAB_ERR_INJ_F0_SET, BIT(29));
	//REG_READ32(0x40f000); // safety_r5f_0_m -> safety_iram inject + readl access iram

	Bus_Stl_Debug("Bus_Stl_Basic_Register bus ecc monitor done.");

	return 0;
}

/**
 * @brief Initializes the Bus Safety Test Library (STL) module.
 *
 * This function registers the periodic STL cycle callback function with the diagnostic
 * module. If the registration fails, an error message is printed, and the function
 * returns an error status.
 *
 * @return Std_ReturnType
 *         - E_OK:     Initialization successful.
 *         - E_NOT_OK: Initialization failed.
 */
Std_ReturnType Bus_Stl_Init(void)
{
	Std_ReturnType ret = E_NOT_OK;

	/* Register the periodic STL cycle callback function */
	ret = Diag_AddModuleCycleCallback(DIAG_MID_SAFETY_BUS, Bus_Stl_Cycle, NULL_PTR);
	if ((Std_ReturnType)E_OK != ret) {
		Bus_Stl_Print("Failed to register bus stl cycle readback callback\n");
		return E_NOT_OK;
	}

	#if 0  /* Debug For Inject */
	Diag_SetInjection(DIAG_MID_SAFETY_BUS, DIAG_EID_SAFETY_BUS_SCIC_OUT_M10_ERROR, 1);
	//Diag_SetInjection(DIAG_MID_SAFETY_BUS, DIAG_EID_SAFETY_BUS_SCIC_OUT_S1_ERROR, 1);
	//Diag_SetInjection(DIAG_MID_SAFETY_BUS, DIAG_EID_SAFETY_BUS_SCIC_IN_M9_ERROR, 1);
	//Diag_SetInjection(DIAG_MID_SAFETY_BUS, DIAG_EID_SAFETY_BUS_SCIC_IN_S0_ERROR, 1);
	//Diag_SetInjection(DIAG_MID_SAFETY_BUS, DIAG_EID_SAFETY_BUS_CE_M7_ERROR, 1);
	#endif

	/* Basic STL Register: bus reserver space access monitor, bus ecc monitor */
	ret = (Std_ReturnType)Bus_Stl_Basic_Register();
	if ((Std_ReturnType)E_OK != ret) {
		Bus_Stl_Print("Failed to do Bus_Stl_Basic_Register\n");
		return E_NOT_OK;
	}

	return ret;
}

#define BUS_STOP_SEC_CODE
#include "Bus_MemMap.h"


#ifdef __cplusplus
}
#endif
