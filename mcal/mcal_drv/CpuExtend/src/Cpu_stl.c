/**
*   @file Cpu_stl.c
*   @version 1.0.0
*
*   @brief    This file contains CpuExtend CDD driver CPU STL functions
*   @details  Contains the CPU STL function(CORE, GIC)
*
*   @addtogroup Cpu_stl
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Cpu_stl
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
#include "Cpu_stl.h"
#include "r5_stl_parts.h"
#include "r5_stl.h"
#include "Gic_stl.h"
#include "Diag.h"
#include "Diag_Cfg.h"
#include "McalLib.h"
#include "Reg_eSys_Common.h"
#include "StdRegMacros.h"
#include "Fcu.h"
#include "Ecm.h"
#include "core.h"

/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */
/* Control debug print information output */
//#define  CPU_STL_DEBUG_PRINT

#ifdef CPU_STL_DEBUG_PRINT
#define Cpu_Stl_Debug(fmt, ...) (void)Mcal_Printf("[CPU STL DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
#define Cpu_Stl_Debug(fmt, ...) (void)0
#endif
#define Cpu_Stl_Print(fmt, ...) (void)Mcal_Printf("[CPU STL] " fmt "\n", ##__VA_ARGS__)

//#define STL_OK        0x900Du
#define STL_PASS        0x0u
//#define STL_FAIL      0xBADu

#define STL_OoR         0x1u
#define STL_OnL         0x2u

#define FCTLR_CVAL      0xFFFu
#define FCTLR_FREQ      0x10u

#define SBIST_IDLE      0x0u
#define SBIST_INIT      0x1u
#define SBIST_PING      0x2u
#define SBIST_DONE      0x3u
#define SBIST_FAIL      0x4u
#define SBIST_PDONE     0x5u

#define SBIST_FMODE_EX  0x2u

#define GLB_AON_R5F_LOCKSTEP_CTRL      (0x108u)
#define GLB_AON_R5F_LOCKSTEP_CTRL_SET  (0x10Cu)
#define GLB_AON_R5F_LOCKSTEP_OBJS      (0x114u)
#define GLB_AON_R5F_AXIRESP2INT        (0x124u)
#define GLB_AON_R5F_AXIRESP2INT_SET    (0x128u)
#define GLB_AON_R5F_AXIRESP2INT_CLR    (0x12cu)
#define GLB_AON_R5F_AXIRESP2INT_STS    (0x130u)
#define GLB_LOCKSTEP_GIC400            (0x1ecu)
#define GLB_LOCKSTEP_GIC400_SET        (0x1f0u)
#define GLB_OCM                        (0xe4u)
#define GLB_OCM_SET                    (0xe8u)
#define GLB_OCM_CLR                    (0xecu)
#define GLB_IRAM                       (0xbcu)
#define GLB_IRAM_SET                   (0xc0u)
#define GLB_IRAM_CLR                   (0xc4u)

#define FCU_FAULT_R5F_LOCKSTEP         (87)
#define FCU_FAULT_R5F_RCCU             (88)
#define FCU_FAULT_GIC_LOCKSTEP         (108)
#define FCU_FAULT_R5F_CORE0            (85)
#define FCU_FAULT_R5F_CORE1            (86)
#define ECM_FAULT_OCM                  (0 + 1)
#define ECM_FAULT_IRAM                 (1 + 1)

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
#define CPU_EXTEND_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "CpuExtend_MemMap.h"

/* STL core system manager(stl_heap_t) from ARM */
static uint32  Stl_Core_System_Heap[1024];
/* STL core system manager(stl_ctrl_t) from ARM */
static uint32  Stl_Core_System_Sbistc[20];

#define CPU_EXTEND_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "CpuExtend_MemMap.h"

/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */
#define CPU_EXTEND_START_SEC_CODE
#include "CpuExtend_MemMap.h"

/**
 * @brief Update the sbist register to the SBIST_DONE state to characterize the current successful Core STL test
 *
 * @return STL_OK (uint32)
 */
static uint32 Stl_Core_Sys_Pass(void) {
	uint32 fctlr = SBIST_DONE;
	volatile void *sbistc;

	sbistc = (volatile void *)Stl_Core_System_Sbistc;
	REG_WRITE32((volatile uint32 *)sbistc, fctlr);
	return STL_OK;
}

/**
 * @brief Update the sbist register to the SBIST_FAIL state to characterize the current failed Core STL test
 *
 * @return STL_FAIL (uint32)
 */
static uint32 Stl_Core_Sys_Fail(void) {
	uint32 fctlr = SBIST_FAIL;
	volatile void *sbistc;

	sbistc = (volatile void *)Stl_Core_System_Sbistc;
	REG_WRITE32((volatile uint32 *)sbistc, fctlr);
	return STL_FAIL;
}
#if 0
/**
 * @brief Initializes the Floating Point Unit (FPU) for the stl core.
 *
 * @note The function performs the following steps:
 * - Enables access to the FPU by configuring the CPACR register.
 * - Enables the FPU by setting the FPEXC register.
 * - Resets the FPSCR (Floating Point Status and Control Register).
 * - Clears all single-precision floating-point registers (S0 to S31).
 * - Disables the FPU and resets the CPACR register to its default state.
 *
 * @warning This function should only be called if the VFP_PRESENT macro
 * is defined, indicating the presence of a hardware FPU.
 *
 * @return None.
 */
static void Stl_Core_System_Fpu_Init(void) {
#ifdef VFP_PRESENT
    stl_system_write_cpacr(0x00F00000u);
    stl_system_write_fpexc(0x40000000u);
    stl_system_write_fpscr(0x0u);

    stl_system_write_fpu_s0(0x0u);
    stl_system_write_fpu_s1(0x0u);
    stl_system_write_fpu_s2(0x0u);
    stl_system_write_fpu_s3(0x0u);
    stl_system_write_fpu_s4(0x0u);
    stl_system_write_fpu_s5(0x0u);
    stl_system_write_fpu_s6(0x0u);
    stl_system_write_fpu_s7(0x0u);
    stl_system_write_fpu_s8(0x0u);
    stl_system_write_fpu_s9(0x0u);
    stl_system_write_fpu_s10(0x0u);
    stl_system_write_fpu_s11(0x0u);
    stl_system_write_fpu_s12(0x0u);
    stl_system_write_fpu_s13(0x0u);
    stl_system_write_fpu_s14(0x0u);
    stl_system_write_fpu_s15(0x0u);
    stl_system_write_fpu_s16(0x0u);
    stl_system_write_fpu_s17(0x0u);
    stl_system_write_fpu_s18(0x0u);
    stl_system_write_fpu_s19(0x0u);
    stl_system_write_fpu_s20(0x0u);
    stl_system_write_fpu_s21(0x0u);
    stl_system_write_fpu_s22(0x0u);
    stl_system_write_fpu_s23(0x0u);
    stl_system_write_fpu_s24(0x0u);
    stl_system_write_fpu_s25(0x0u);
    stl_system_write_fpu_s26(0x0u);
    stl_system_write_fpu_s27(0x0u);
    stl_system_write_fpu_s28(0x0u);
    stl_system_write_fpu_s29(0x0u);
    stl_system_write_fpu_s30(0x0u);
    stl_system_write_fpu_s31(0x0u);

    stl_system_write_fpexc(0x00000000u);
    stl_system_write_cpacr(0x00000000u);
#endif
	return;
}
#endif

/**
 * @brief Initializes the stl core system watchdog.
 *
 * This function sets up the stl core system watchdog by configuring the
 * SBISTC (Self-Test Built-In Self-Test Controller)
 *
 */
static void Stl_Core_System_Wdog_Init(void) {
	volatile uint32 *sbistc;

	sbistc = (volatile uint32 *)Stl_Core_System_Sbistc;
	REG_WRITE32((volatile uint32 *)sbistc, (((uint32)FCTLR_CVAL << (uint32)FCTLR_FREQ) | (uint32)SBIST_INIT));
}

/**
 * @brief Initializes the stl core system components.
 *
 * This function performs the initialization of the stl core system components,
 * including the stl core watchdog and the floating-point unit (FPU). It ensures
 * that the system is properly set up before further operations.
 *
 * @return STL_OK on successful initialization.
 */
static uint32 Stl_Core_System_Init(void) {
	Stl_Core_System_Wdog_Init();
	//Stl_Core_System_Fpu_Init();

	return STL_OK;
}


/**
 * @brief Performs the CPU self-test logic (STL) check process.
 *
 * This function is responsible for executing the CPU self-test logic
 * check process, which includes invoking the GIC self-test logic check.
 *
 * @note  The higher-level function CpuExtend_Process of this function should be placed in a 1ms periodic task by APP to ensure the CPU GIC STL check
 */
void Cpu_Stl_CheckProcess(void)
{
	/* cpu stl check for gic check */
	Gic_Stl_CheckProcess();

	 return;
}

/**
 * @brief Performs the Core Self-Test Library (STL) instruction test.
 *
 * This function executes the R5_STL() function to perform a self-test on the core
 * and evaluates the result. If the test passes, it calls Stl_Core_Sys_Pass(),
 * otherwise it calls Stl_Core_Sys_Fail(). If the test fails, an error message
 * is logged with details about the failure. Debug information is also logged
 * regardless of the test result.
 *
 * @return uint32
 *         - STL_OK   if the test passes.
 *         - STL_FAIL if the test fails.
 *
 * The function logs the following information in case of failure or for debugging:
 * - The result of the test.
 * - The values of the system SBIST control registers (fctlr, fpir, ffmir).
 */
static uint32 Core_Stl_Instruct_Test(void) {
	uint32  result = STL_FAIL;

	result = R5_STL();
	result = (result == STL_OK)? Stl_Core_Sys_Pass() : Stl_Core_Sys_Fail();
	if(STL_OK != result) {
		Cpu_Stl_Print("Core Stl Instruct Test failed: result 0x%x  fctlr 0x%x fpir 0x%x ffmir 0x%x\n\n",
						result, Stl_Core_System_Sbistc[0], Stl_Core_System_Sbistc[1], Stl_Core_System_Sbistc[2]);
	}

	Cpu_Stl_Debug("Core Stl Instruct Test:  result 0x%x  fctlr 0x%x fpir 0x%x ffmir 0x%x\n",
					 result, Stl_Core_System_Sbistc[0], Stl_Core_System_Sbistc[1], Stl_Core_System_Sbistc[2]);

	return result;
}

/**
 * @brief Executes the CPU self-test cycle, which includes testing core instruction sets
 *        and GIC register read-back functionality.
 *
 * @param pData Pointer to additional data (currently unused).
 * @return Always returns E_OK to indicate the function execution is complete.
 *
 * This function performs the following steps:
 * 1. Tests the core instruction sets using `Core_Stl_Instruct_Test`.
 *    - If the test fails or an injection error is detected, an error is logged using `Diag_SendError`.
 * 2. Tests the GIC register read-back functionality using `Gic_Stl_Reg_Rback_Test`.
 *    - If the test fails or an injection error is detected, an error is logged using `Diag_SendError`.
 */
static sint32 Cpu_Stl_Cycle(void *pData) {
	uint32  result_core  = STL_FAIL;
	boolean ret_inj_core = FALSE;
	Std_ReturnType result_gic = E_NOT_OK;
	boolean ret_inj_gic = FALSE;

	DIAG_ERROR(core_err, (int)DIAG_MID_SAFETY_CPU, (int)DIAG_EID_SAFETY_CORE_INSTRAUCT_ERROR, (int)0);
	DIAG_ERROR(gic_err,  (int)DIAG_MID_SAFETY_CPU, (int)DIAG_EID_SAFETY_GIC_RBACK_ERROR, (int)0);

	#if 0  /* Debug For Inject */
	static uint32 cnt_inj = 0;
	cnt_inj ++;
	if(cnt_inj > 10) {
		Diag_SetInjection(DIAG_MID_SAFETY_CPU, DIAG_EID_SAFETY_CORE_INSTRAUCT_ERROR, 1);  //1  3
		Diag_SetInjection(DIAG_MID_SAFETY_CPU, DIAG_EID_SAFETY_GIC_RBACK_ERROR, 1);       //1  3
		cnt_inj = 0;
	}
	#endif

	/* CORE instruction sets test  */
	result_core  = Core_Stl_Instruct_Test();
	ret_inj_core = Diag_ShouldInjection(&core_err);
	if (STL_OK != result_core || (boolean)TRUE == ret_inj_core) {
		(void)Diag_SendError(&core_err);
	}
	Cpu_Stl_Debug("Cpu_Stl_Cycle core: result_core 0x%x ret_inj_core 0x%x\n", result_core, ret_inj_core);

	/* GIC register rback test  */
	result_gic  = Gic_Stl_Reg_Rback_Test();
	ret_inj_gic = Diag_ShouldInjection(&gic_err);
	if (E_OK != result_gic || (boolean)TRUE == ret_inj_gic) {
		(void)Diag_SendError(&gic_err);
	}
	Cpu_Stl_Debug("Cpu_Stl_Cycle gic: result_gic 0x%x ret_inj_gic 0x%x \n", result_gic, ret_inj_gic);

	return (sint32)E_OK;
}

/**
 * @brief Performs boot-time self-tests for the CPU and GIC.
 *
 * This function executes self-tests to verify the integrity of the CPU's instruction set
 * and the functionality of the GIC interrupt system.
 *
 * @return Std_ReturnType
 * 		 - E_OK:     Boot-time self-tests passed successfully
 * 		 - E_NOT_OK: Boot-time self-tests failed
 */
static Std_ReturnType Cpu_Stl_Boot_Check(void)
{
	uint32  result_core  = STL_FAIL;
	boolean ret_inj_core = FALSE;
	Std_ReturnType result_gic = E_NOT_OK;
	boolean ret_inj_gic = FALSE;

	DIAG_ERROR(core_err, (int)DIAG_MID_SAFETY_CPU, (int)DIAG_EID_SAFETY_CORE_INSTRAUCT_ERROR, (int)0);
	DIAG_ERROR(gic_err,  (int)DIAG_MID_SAFETY_CPU, (int)DIAG_EID_SAFETY_GIC_INT_MISSING_ERROR, (int)0);

	#if 0  /* Debug For Inject */
	Diag_SetInjection(DIAG_MID_SAFETY_CPU, DIAG_EID_SAFETY_CORE_INSTRAUCT_ERROR, 1);   //1  3
	Diag_SetInjection(DIAG_MID_SAFETY_CPU, DIAG_EID_SAFETY_GIC_INT_MISSING_ERROR, 1);  //1  3
	#endif

	/* CORE instruction sets test  */
	result_core  = Core_Stl_Instruct_Test();
	ret_inj_core = Diag_ShouldInjection(&core_err);
	if (STL_OK != result_core || (boolean)TRUE == ret_inj_core) {
		(void)Diag_SendError(&core_err);
	}
	Cpu_Stl_Debug("Cpu_Stl_Boot_Check core: result_core 0x%x ret_inj_core 0x%x\n", result_core, ret_inj_core);

	/* GIC interrupt function test  */
	result_gic  = Gic_Stl_Int_Func_Check();
	ret_inj_gic = Diag_ShouldInjection(&gic_err);
	if (E_OK != result_gic || (boolean)TRUE == ret_inj_gic) {
		(void)Diag_SendError(&gic_err);
	}
	Cpu_Stl_Debug("Cpu_Stl_Boot_Check gic: result_gic 0x%x ret_inj_gic 0x%x\n", result_gic, ret_inj_gic);

	return E_OK;
}

/**
 * @brief   FCU Service Routine for handling Core Lockstep errors.
 *
 * This function is triggered when a lockstep error is detected in the FCU core.
 *
 * @param hw_code   Fcu Hardware code indicating the source or type of interrupt.
 * @param pdata     Pointer to additional data (unused in this handler).
 *
 * @return Always returns 0.
 */
static sint32 Cpu_Stl_Fcu_Core_Lockstep_Isr(uint32 hw_code, void *pdata)
{
	DIAG_ERROR(core_err, (int)DIAG_MID_SAFETY_CPU, (int)DIAG_EID_SAFETY_LOCKSTEP_ERROR, (int)0);
	boolean ret_inj_core = FALSE;
	uint32 data = 0;

	Cpu_Stl_Print("Enter fcu sub handler(Core Lockstep):  hw_code %d", hw_code);

	data = REG_READ32(AXERA_GLB_AON_BASEADDR + GLB_AON_R5F_LOCKSTEP_OBJS);
	ret_inj_core = Diag_ShouldInjection(&core_err);
	Cpu_Stl_Print("Detected lockstep_obs=0x%x lockstep_ctrl=0x%x  ret_inj_core=%d", data, REG_READ32(AXERA_GLB_AON_BASEADDR + GLB_AON_R5F_LOCKSTEP_CTRL), ret_inj_core);
	if (0U != (data & (BIT(0) | BIT(8))) || (boolean)TRUE == ret_inj_core) {
		(void)Diag_SendError(&core_err);
	}

	REG_WRITE32(AXERA_GLB_AON_BASEADDR + GLB_AON_R5F_LOCKSTEP_CTRL, 0x0);

	data = REG_READ32(AXERA_GLB_AON_BASEADDR + GLB_AON_R5F_LOCKSTEP_OBJS);
	Cpu_Stl_Print("After fault clear  lockstep_obs=0x%x lockstep_ctrl=0x%x", data, REG_READ32(AXERA_GLB_AON_BASEADDR + GLB_AON_R5F_LOCKSTEP_CTRL));

	return 0;
}

/**
 * @brief   FCU Service Routine (ISR) for GIC Compare error.
 *
 * This function handles the GIC (Generic Interrupt Controller) compare error for the lockstep core.
 *
 * @param   hw_code     Fcu Hardware code indicating the source or type of interrupt.
 * @param   pdata       Pointer to additional data (unused).
 *
 * @return  Always returns 0.
 */
static sint32 Cpu_Stl_Fcu_Gic_Compare_Isr(uint32 hw_code, void *pdata)
{
	DIAG_ERROR(core_err, (int)DIAG_MID_SAFETY_CPU, (int)DIAG_EID_SAFETY_GIC_COMPARE_ERROR, (int)0);
	boolean ret_inj_core = FALSE;
	uint32 addr = 0, data = 0;

	Cpu_Stl_Print("Enter fcu sub handler(Gic Compare):  hw_code %d", hw_code);

	addr = AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_LOCKSTEP_GIC400;
	data = REG_READ32(addr);
	ret_inj_core = Diag_ShouldInjection(&core_err);
	Cpu_Stl_Print("Detected lockstep_gic400=0x%x fault_info:0x%x  ret_inj_core=%d", data, data>>3U, ret_inj_core);
	if (((data>>3) > 0x2U) || (boolean)TRUE == ret_inj_core) {
		(void)Diag_SendError(&core_err);
	}

	REG_WRITE32(addr, BIT(0) | BIT(1));
	REG_WRITE32(addr, BIT(0));
	data = REG_READ32(addr);
	Cpu_Stl_Print("After fault clear  lockstep_gic400=0x%x fault_info:0x%x", data, data>>3U);

	return 0;
}

/**
 * @brief ECM (Error Correction Module) service routine for OCM correct errors.
 *
 * This function handles the ECM (Error Correction Module) OCM (On-Chip Memory) ecc interrupt.
 *
 * @param hw_code Hardware code indicating the source or type of interrupt.
 * @param pdata   Pointer to user data or context (unused in this handler).
 * @return Always returns 0.
 */
static sint32 Cpu_Stl_Ecm_Ocm_Correct_Isr (uint32 hw_code, void *pdata)
{
	DIAG_ERROR(ram_err, (int)DIAG_MID_SAFETY_CPU, (int)DIAG_EID_SAFETY_OCM_CORRECT_ECC, (int)0);

	Cpu_Stl_Print("Enter ecm sub handler(ocm correct):  hw_code %d", hw_code);

	Cpu_Stl_Print("Detected ocm=0x%x", REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_OCM));
	(void)Diag_SendError(&ram_err);

	REG_WRITE32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_OCM_CLR, 1);
	Cpu_Stl_Print("After fault clear ocm=0x%x", REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_OCM));
	return 0;
}

/**
 * @brief ECM (Error Correction Module) service routine for OCM uncorrect errors.
 *
 * This function handles the ECM (Error Correction Module) OCM (On-Chip Memory) ecc interrupt.
 *
 * @param hw_code Hardware code indicating the source or type of interrupt.
 * @param pdata   Pointer to user data or context (unused in this handler).
 * @return Always returns 0.
 */
static sint32 Cpu_Stl_Ecm_Ocm_UnCorrect_Isr (uint32 hw_code, void *pdata)
{
	DIAG_ERROR(ram_err, (int)DIAG_MID_SAFETY_CPU, (int)DIAG_EID_SAFETY_OCM_UNCORRECT_ECC, (int)0);

	Cpu_Stl_Print("Enter ecm sub handler(ocm uncorrect):  hw_code %d", hw_code);

	Cpu_Stl_Print("Detected ocm=0x%x", REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_OCM));
	(void)Diag_SendError(&ram_err);

	REG_WRITE32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_OCM_CLR, 1);
	Cpu_Stl_Print("After fault clear ocm=0x%x", REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_OCM));
	return 0;
}


/**
 * @brief ECM (Error Correction Module) service routine for IRAM correct errors.
 *
 * This static function handles IRAM ecc errors detected by the ECM.
 *
 * @param hw_code Hardware error code associated with the interrupt.
 * @param pdata   Pointer to additional data (unused in this handler).
 * @return Always returns 0.
 */
static sint32 Cpu_Stl_Ecm_Iram_Correct_Isr (uint32 hw_code, void *pdata)
{
	DIAG_ERROR(ram_err, (int)DIAG_MID_SAFETY_CPU, (int)DIAG_EID_SAFETY_IRAM_CORRECT_ECC, (int)0);

	Cpu_Stl_Print("Enter ecm sub handler(iram correct):  hw_code %d", hw_code);

	Cpu_Stl_Print("Detected iram=0x%x", REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_IRAM));
	(void)Diag_SendError(&ram_err);

	REG_WRITE32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_IRAM_CLR, 1);
	Cpu_Stl_Print("After fault clear iram=0x%x", REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_IRAM));
	return 0;
}

/**
 * @brief ECM (Error Correction Module) service routine for IRAM uncorrect errors.
 *
 * This static function handles IRAM ecc errors detected by the ECM.
 *
 * @param hw_code Hardware error code associated with the interrupt.
 * @param pdata   Pointer to additional data (unused in this handler).
 * @return Always returns 0.
 */
static sint32 Cpu_Stl_Ecm_Iram_UnCorrect_Isr (uint32 hw_code, void *pdata)
{
	DIAG_ERROR(ram_err, (int)DIAG_MID_SAFETY_CPU, (int)DIAG_EID_SAFETY_IRAM_UNCORRECT_ECC, (int)0);

	Cpu_Stl_Print("Enter ecm sub handler(iram uncorrect):  hw_code %d", hw_code);

	Cpu_Stl_Print("Detected iram=0x%x", REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_IRAM));
	(void)Diag_SendError(&ram_err);

	REG_WRITE32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_IRAM_CLR, 1);
	Cpu_Stl_Print("After fault clear iram=0x%x", REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_IRAM));
	return 0;
}

/**
 * @brief  Fcu Service Routine (ISR) for handling R5F Core Faults(TCM/CACHE ECC).
 *
 * @param[in]  hw_code  The hardware code associated with the fault event.
 * @param[in]  pdata    Pointer to additional data (unused).
 *
 * @return     Always returns 0.
 */
static sint32 Cpu_Stl_Fcu_R5f_Core_Isr(uint32 hw_code, void *pdata)
{
	DIAG_ERROR(core_err, (int)DIAG_MID_SAFETY_CPU, (int)DIAG_EID_SAFETY_CORE_FAULT_ERROR, (int)0);
	uint32 addr = 0, data = 0;

	Cpu_Stl_Print("Enter fcu sub handler(R5f Core Fault):  hw_code %d", hw_code);

	(void)Diag_SendError(&core_err);

	addr = AXERA_GLB_AON_BASEADDR + GLB_AON_R5F_AXIRESP2INT;
	data = REG_READ32(addr);
	/* set r5f0_fault_clear/r5f1_fault_clear */
	data |= (BIT(6) | BIT(20));
	REG_WRITE32(addr, data);
	/* clr r5f0_fault_clear/r5f1_fault_clear */
	data &= ~(BIT(6) | BIT(20));
	REG_WRITE32(addr, data);
	/* clr r5f0_fault_enable/r5f1_fault_enable */
	data &= ~(BIT(7) | BIT(21));
	REG_WRITE32(addr, data);

	Cpu_Stl_Print("After fault clear r5f_axiresp2int = 0x%x", REG_READ32(addr));
	return 0;
}

/**
 * @brief Register Basic STL for Lockstep Compare/GIC Compare error, OCM/IRAM ECC error and TCM/Cache ECC error.
 *
 * @return Always returns 0.
 */
static uint32 Cpu_Stl_Basic_Register(void)
{
	/* Lockstep Compare/GIC Compare error */
	if(REG_BIT_GET32((AXERA_GLB_AON_BASEADDR + (uint32)0xD0UL), BIT16) == 0U)  /* is lockstep mode */
	{
		/* Lockstep Compare stl init */
		REG_WRITE32(AXERA_GLB_AON_BASEADDR + GLB_AON_R5F_LOCKSTEP_CTRL, 0x0);
		Fcu_RequestChannel(FCU_FAULT_R5F_RCCU,     Cpu_Stl_Fcu_Core_Lockstep_Isr, NULL);
		Fcu_RequestChannel(FCU_FAULT_R5F_LOCKSTEP, Cpu_Stl_Fcu_Core_Lockstep_Isr, NULL);

		/* Debug for inject lockstep compare err */
		//REG_WRITE32(AXERA_GLB_AON_BASEADDR + GLB_AON_R5F_LOCKSTEP_CTRL, 0x81);

		/* GIC Compare stl init */
		Fcu_RequestChannel(FCU_FAULT_GIC_LOCKSTEP,  Cpu_Stl_Fcu_Gic_Compare_Isr, NULL);
		REG_WRITE32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_LOCKSTEP_GIC400, BIT(0));

		/* Debug for inject Gic compare err */
		//REG_WRITE32(AXERA_SAFETY_SYS_GLB_BASEADDR + GLB_LOCKSTEP_GIC400_SET, BIT(2));

		Cpu_Stl_Debug("Cpu_Stl_Basic_Register Lockstep Compare/GIC Compare done.");
	}

	/* OCM/IRAM ECC error */
	Ecm_RequestChannel(ECM_FAULT_OCM,  0, Cpu_Stl_Ecm_Ocm_Correct_Isr,  NULL);
	Ecm_RequestChannel(ECM_FAULT_OCM,  1, Cpu_Stl_Ecm_Ocm_UnCorrect_Isr,  NULL);
	Ecm_RequestChannel(ECM_FAULT_IRAM, 0, Cpu_Stl_Ecm_Iram_Correct_Isr, NULL);
	Ecm_RequestChannel(ECM_FAULT_IRAM, 1, Cpu_Stl_Ecm_Iram_UnCorrect_Isr, NULL);

	/* Debug for inject Ocm err */
	//Ecm_FaultInject(ECM_FAULT_OCM);
	/* Debug for inject Iram err */
	//Ecm_FaultInject(ECM_FAULT_IRAM);
	Cpu_Stl_Debug("Cpu_Stl_Basic_Register OCM/IRAM ecc done.");

	/* TCM/Cache ECC stl init */
	Fcu_RequestChannel(FCU_FAULT_R5F_CORE0, Cpu_Stl_Fcu_R5f_Core_Isr, NULL);
	Fcu_RequestChannel(FCU_FAULT_R5F_CORE1, Cpu_Stl_Fcu_R5f_Core_Isr, NULL);
	/* To detect ecc-1b/2b error, enable events export first */
	armR5PmuCfg(0, 1, 1);

	#if 0   /* Debug for inject TCM err */
	uint32 addr = 0, data = 0;
	addr = AXERA_GLB_AON_BASEADDR + GLB_AON_R5F_AXIRESP2INT;
	data = REG_READ32(addr);
	data |= (BIT(7) | BIT(21));
	REG_WRITE32(addr, data);
	REG_WRITE32(0x4000, 0x0);
	armR5TCMECCbitinject(0x4000, 1, BIT(25));
	#endif
	Cpu_Stl_Debug("Cpu_Stl_Basic_Register TCM/Cache ECC done.");

	return 0;
}

/**
 * @brief Initializes the CPU Self-Test Library (STL).
 *
 * @return Std_ReturnType
 *         - E_OK:     Initialization was successful.
 *         - E_NOT_OK: Initialization failed.
 *
 * @details
 * The function performs the following steps:
 * 1. Calls `Stl_Core_System_Init()` to initialize the stl core system.
 * 2. Initializes the STL with `R5_STL_init()` using system-specific parameters.
 * 3. Sets STL parameters using `R5_STL_setParam()`.
 * 4. If any of the above steps fail, it logs an error message and returns `E_NOT_OK`.
 * 5. Executes a boot-time STL check using `Cpu_Stl_Boot_Check()`.
 * 6. Registers a periodic STL cycle callback function to Fusa using `Diag_AddModuleCycleCallback()`.
 *    If this step fails, it logs an error message and returns `E_NOT_OK`.
 *
 * @note If the initialization fails, the system may not be able to
 *          perform self-tests or diagnostics as expected.
 */
Std_ReturnType Cpu_Stl_Init(void)
{
	Std_ReturnType ret = E_NOT_OK;
	uint32 result = STL_FAIL;

	if(REG_BIT_GET32((AXERA_GLB_AON_BASEADDR + (uint32)0xD0UL), BIT16) != 0U)  { /* is split mode */
		result = Stl_Core_System_Init();
		result = (result == STL_OK)? R5_STL_init((const uint32 *const)Stl_Core_System_Sbistc, (const uint32 *const)Stl_Core_System_Heap, 3) : STL_FAIL; //PRQA S 2995,2997
		result = (result == STL_OK)? R5_STL_setParam(STL_OoR, 0, NUM_TESTS-1u) : STL_FAIL;
		if(result != STL_OK) {
			Cpu_Stl_Print("STL initialization failed\n");
			return E_NOT_OK;
		}

		/* Boot STL Check */
		(void)Cpu_Stl_Boot_Check();

		/* Register the periodic STL cycle callback function */
		ret = Diag_AddModuleCycleCallback(DIAG_MID_SAFETY_CPU, Cpu_Stl_Cycle, NULL_PTR);
		if ((Std_ReturnType)E_OK != ret) {
			Cpu_Stl_Print("Failed to register cycle readback callback\n");
			return E_NOT_OK;
		}
	}

	/* Basic STL Register: Lockstep Compare/GIC Compare error, OCM/IRAM ECC error, TCM/Cache ECC error*/
	ret = (Std_ReturnType)Cpu_Stl_Basic_Register();
	if ((Std_ReturnType)E_OK != ret) {
		Cpu_Stl_Print("Failed to do Cpu_Stl_Basic_Register\n");
		return E_NOT_OK;
	}

	return ret;
}

#define CPU_EXTEND_STOP_SEC_CODE
#include "CpuExtend_MemMap.h"

#ifdef __cplusplus
}
#endif
