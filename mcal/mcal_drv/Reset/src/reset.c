//PRQA S 1840 EOF
/**
*   @file    CDD_rst.c
*   @version 1.0.0
*
*   @brief   AUTOSAR RESET - axera safety reset driver.
*   @details This file contains the functions defined by AutoSAR.
*
*   @addtogroup RESET
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : RESET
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
#include "McalLib.h"
#include "reset.h"
#include "reset_hw.h"
#include "core.h"

extern void Reset_Reinit_CallBack(void);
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
#define RST_START_SEC_CODE
#include "Reset_MemMap.h"

/**
 * @brief Performs a software-triggered reset of the main system domain.
 *
 * This function initiates a reset sequence for the main system domain, handling
 * LBIST (Logic Built-In Self-Test) bypass if required, and ensures proper synchronization
 * and polling of power states during the reset process.
 *
 * All register writes are followed by data and instruction synchronization barriers
 * to ensure proper ordering and completion of memory operations.
 */
void Main_Sys_Sw_Reset(void)
{
	/* Disable all interrupts to ensure atomicity during reset */
	SuspendAllInterrupts();

	/*read bond for bist state*/
	if((REG_READ32(BOND_OPT0) & OPT1_LBIST_DISABLE_MASK) != 0U) {
		/*set lbist bypass for reset*/
		REG_WRITE32(MAIN_BIST_BYPASS_SET_ADDR, BIT(0));
		__asm__ __volatile__("dsb sy");
		__asm__ __volatile__("isb");
	}

	/*requeset reset main domain*/
	REG_WRITE32(SAFETY_CTRL_SET_ADDR, BIT(0));
	__asm__ __volatile__("dsb sy");
	__asm__ __volatile__("isb");

	/*clear reset main domain*/
	REG_WRITE32(SAFETY_CTRL_CLR_ADDR, BIT(0));
	__asm__ __volatile__("dsb sy");
	__asm__ __volatile__("isb");

	/*polling main sys power state*/
	while(REG_READ32(MAIN_READY) != 0x1U);

	/*polling common sys pmu*/
	while(REG_READ32(COMMON_SYS_PMU_GLB_BASE + COMMON_SYS_PMU_PWR_STATE) != 0U);

	/*clear lbist bypass for reset*/
	REG_WRITE32(MAIN_BIST_BYPASS_CLR_ADDR, BIT(0));
	__asm__ __volatile__("dsb sy");
	__asm__ __volatile__("isb");

	/* Resume all interrupts after reset */
	ResumeAllInterrupts();
}

/**
 * @brief Performs a software reset of the chip system.
 *
 * This function issues data synchronization and instruction synchronization barriers
 * to ensure all memory accesses and instructions are completed before triggering
 * a software reset of the chip system. The reset is requested by writing to the
 * system reset control register.
 */
void Chip_Sys_Sw_Reset(void)
{
	__asm__ __volatile__("dsb sy");
	__asm__ __volatile__("isb");
	/*requeset reset chip system*/
	REG_WRITE32(SAFETY_RST_CTRL_SET_ADDR, CHIP_RST_SW_MASK);
}
/*Reserved interface, not in use for the time being*/
#if 0
uint32 get_reset_jump_notify_flag(void)
{
	return (REG_READ32(RESET_JUMP_NOTIFY_ADDR) & RESET_JUMP_NOTIFY_FLAG_MASK) >> RESET_JUMP_NOTIFY_FLAG_SHIFT;
}
#endif
static void set_reset_jump_notify_flag(uint32 val)
{
	val &= 0x1U;
	REG_WRITE32(RESET_JUMP_NOTIFY_CLR_ADDR, RESET_JUMP_NOTIFY_FLAG_MASK);
	if (val != 0U)
		REG_WRITE32(RESET_JUMP_NOTIFY_SET_ADDR, val << RESET_JUMP_NOTIFY_FLAG_SHIFT);
}

static uint32 get_reset_jump_notify_addr(void)
{
	return (REG_READ32(RESET_JUMP_NOTIFY_ADDR) & RESET_JUMP_NOTIFY_ADDR_MASK) >> RESET_JUMP_NOTIFY_ADDR_SHIFT;
}
/*Reserved interface, not in use for the time being*/
#if 0
void set_reset_jump_notify_addr(uint32 val)
{
	val &= RESET_JUMP_NOTIFY_ADDR_MASK;
	REG_WRITE32(RESET_JUMP_NOTIFY_CLR_ADDR, RESET_JUMP_NOTIFY_ADDR_MASK);
	if (val != 0U)
		REG_WRITE32(RESET_JUMP_NOTIFY_SET_ADDR, val << RESET_JUMP_NOTIFY_ADDR_SHIFT);
}
#endif
typedef int (*jump_ptr_t)(void);

static int jump_reset_boot(void)
{
	uint32 save_reg_sctrl = 0;
	uint32 save_addr_jump_in = 0;
	sint32 ret = 0;
	jump_ptr_t jump = NULL_PTR;

	/* jump prepare */
	if(Core_ID_1 == Mcal_GetCoreID()) {
		SuspendAllInterrupts();
	}
	save_reg_sctrl = armR5ReadSCTLRReg();
	if((save_reg_sctrl & BIT(2)) != 0U) {
		armR5CacheInvalidateAllDcache();
		armR5CacheEnableDCache(0);
	}

	/* get jump addr */
	save_addr_jump_in = get_reset_jump_notify_addr();
	/* update jump flag */
	set_reset_jump_notify_flag(1);
	/* jump in */
	jump = (jump_ptr_t)(uint32)save_addr_jump_in;
	ret = jump();

	/* jump back restore */
	if((save_reg_sctrl & BIT(2)) != 0U) {
		armR5CacheEnableDCache(1);
	}
	if(Core_ID_1 == Mcal_GetCoreID()) {
		ResumeAllInterrupts();
	}

	return ret;
}

/**
 * @brief Initiates a software restart of the main system.
 *
 * This function sets the restart flag at the specified base address to trigger
 * a software restart of the main system. It writes the value defined by
 * RESTART_MAIN_SYS_START_FLAG to the register located at RESTART_MAIN_SYS_FLAG_BASE.
 */
void Main_Sys_Sw_Restart(void)
{
	REG_WRITE32(RESTART_MAIN_SYS_FLAG_BASE, RESTART_MAIN_SYS_START_FLAG);
}

/**
 * @brief Retrieves the current state of the main system software restart flag.
 *
 * This function reads the value from the RESTART_MAIN_SYS_FLAG_BASE register,
 * which indicates whether a software restart of the main system has been triggered.
 *
 * @return The value of the main system software restart state flag.
 */
uint32 Main_Sys_Sw_Restart_State_Get(void)
{
	return REG_READ32(RESTART_MAIN_SYS_FLAG_BASE);
}

/**
 * @brief Reloads the main system software by performing a restart sequence.
 *
 * This function checks if the system is in split mode and if the current core is Core 0,
 * in which case it returns immediately. It then verifies if the restart flag is set,
 * and if not, exits. If the restart flag is set, it attempts to jump to the reset boot routine.
 * If the jump fails, it writes the error code to the restart flag register and returns.
 * On success, it writes the ready flag to the restart flag register.
 *
 * @note If the jump to reset boot fails, related modules should be deinitialized and reinitialized,
 *       and the main domain should be restarted (to be implemented).
 *
 * @return None.
 */
void Main_Sys_Sw_Reload(void)
{
	int ret = 0;

	/* In split mode, do not perform reload operation on R5F0; R5F1 will handle this operation */
	if (0U != (REG_READ32(SAFETY_SYS_BOND_OPT0) & OPT0_SPLIT_MODE_MASK)) {
		if(Core_ID_0 == Mcal_GetCoreID()) {
			return;
		}
	}

	/* Check whether it is necessary to start restarting the main system.
	   This allows the application to set the timing for restarting the main system as needed,
	   for example, in scenarios such as waiting for temperature to drop after overheating. */
	if(RESTART_MAIN_SYS_START_FLAG != Main_Sys_Sw_Restart_State_Get()) {
		return;
	}

	/* Jump to reset boot */
	ret = jump_reset_boot();
	if(0 != ret) {
		/* To be implemented: deinitialize related modules, restart main domain, reinitialize related modules */
		REG_WRITE32(RESTART_MAIN_SYS_FLAG_BASE, (uint32)ret);
		return;
	}

	/* Indicate that the main system is ready after the restart */
	REG_WRITE32(RESTART_MAIN_SYS_FLAG_BASE, RESTART_MAIN_SYS_READY_FLAG);
}

/**
 * @brief Re-initializes the core software after a system restart.
 *
 * This function checks if the main system is ready for a software restart by
 * comparing the current restart state with the expected ready flag. If the system
 * is not ready, the function returns immediately.
 */
void R_Core_Sw_Reinit(void)
{
	/* Check if the main system is ready for a software restart */
	if(RESTART_MAIN_SYS_READY_FLAG != Main_Sys_Sw_Restart_State_Get()) {
		return;
	}

	//printf("R_Core_Sw_Reinit: main system restart ready\n");

	/* Re-initialize the module software */
	Reset_Reinit_CallBack();
	/*clear restart main sys flag*/
	REG_WRITE32(RESTART_MAIN_SYS_FLAG_BASE, 0);
	/*clear lbist workaround flag*/
	REG_WRITE32(SAFETY_PMU_MCU_WAKEUP_CPU_CLR, 0x1);

	//printf("R_Core_Sw_Reinit: R_Core system reinit done\n");
}

#define RST_STOP_SEC_CODE
#include "Reset_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */

