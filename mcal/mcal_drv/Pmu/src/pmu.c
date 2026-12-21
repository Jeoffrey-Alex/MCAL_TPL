/**
*   @file    CDD_pmu.c
*   @version 1.0.0
*
*   @brief   AUTOSAR PMU - axera rpmsg pmu driver.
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

#if (CONFIG_PMU_AXERA_STL == STD_ON)
#include "pmu_stl.h"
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
#define PMU_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Pmu_MemMap.h"
/**
* @brief         State of the PMU controllers
*/
static enum pmu_sleep_state Main_Domain_Pmu_State;

/**
* @brief         State of the secondary core slp state
*/
static int sec_core_slp_state = (int)PMU_HANDSHAKE;
#define PMU_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Pmu_MemMap.h"

/*==================================================================================================
                                       GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/
const Wakeup_Source_Cfg *Pmu_Wakeup_Cfg;

/*==================================================================================================
                                       LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
                                       LOCAL FUNCTIONS
==================================================================================================*/
#ifdef PMU_DEBUG_PRINT
#define pmu_debug_print(fmt, ...) Mcal_Printf("[DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
#define pmu_debug_print(fmt, ...) (void)0
#endif

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define PMU_START_SEC_CODE
#include "Pmu_MemMap.h"

static void pmu_rpmsg_handler(struct pmu_virt_msg *pmu_msg)
{
	pmu_debug_print("Endpoint[%d] get one msg, msg cmd %d\n", SampleEpt_PMU_ID, (int)pmu_msg->cmd);

	switch (pmu_msg->cmd)
	{
		case PMU_HANDSHAKE:
			Main_Domain_Pmu_State = MAIN_HANDSHAKE;
			break;
		case PMU_SUSPEND_START:
			Main_Domain_Pmu_State = MAIN_SUSPEND_START;
			break;
		case PMU_SUSPEND_FAIL:
#if (SUPPORT_MAIN_CPU_FORCE_SLEEP == STD_ON)
			Main_Cpu_Force_Sleep_Clear();
#endif
			Main_Domain_Pmu_State = MAIN_SUSPEND_FAIL;
			break;
		case PMU_RESUMNE_END:
			Main_Domain_Pmu_State = MAIN_RESUME_COMPLETE;
			break;
		default:
			pmu_debug_print("pmu recv unknow cmd: %d !\n", (int)pmu_msg->cmd);
			break;
	}
}

/**
 * @brief Interrupt handler for debounced GPIO wakeup event.
 *
 * This function handles the interrupt triggered by a debounced GPIO wakeup event.
 * It clears the wakeup interrupt flag by writing to the appropriate hardware registers.
 *
 */
void deb_gpio_wakeup_int_Handler(void)
{
	/*clr wakeup int flag*/
	REG_WRITE32(SAFETY_SYS_DEB_GPIO_INT_CFG_MASK_ADDR, SAFETY_SYS_DEB_WAKEUP_INT_CLR_EN);
	REG_WRITE32(SAFETY_SYS_DEB_GPIO_INT_CFG_CLR_ADDR, SAFETY_SYS_DEB_WAKEUP_INT_CLR_EN);
}

void Wakeup_Source_Init(Wakeup_Source_Cfg *Source_Cfg)
{
	uint32 eic = 0;

	Pmu_Wakeup_Cfg = Source_Cfg;
	switch (Source_Cfg->Source_Type)
	{
		case (int)WAKEUP_DEB_GPIO:
			Wakeup_Deb_Gpio_Init(Source_Cfg);
			eic = BIT_PMU_SYS_DEB_GPIO_EN_SET;
			break;
		case (int)WAKEUP_TIMER:
			eic = BIT_PMU_SYS_TIMER_INT_EN_SET;
			break;
		default:
			/*Nothing to do*/
			break;
	}

	/* Set the wakeup source; only one wakeup source can be set at a time */
	REG_WRITE32(SAFETY_SYS_PMU_SLEEP_EIC_ADDR, eic);
}

/**
 * @brief Reads the current sleep state of the main domain PMU.
 *
 * This function returns the current value of the main domain PMU (Power Management Unit) sleep state.
 *
 * @return The current sleep state of the main domain PMU as an enum pmu_sleep_state.
 */
enum pmu_sleep_state Main_Pmu_Sleep_State_Read(void)
{
	/*read main domain pmu state*/
	return Main_Domain_Pmu_State;
}

/**
* @brief   This function read main domian slepp state.
           This function needs to create a task for periodic
		   scheduling after initiating the request for the main domain to start sleeping
		   timeout 1s
* @return pmu_sleep_state
*/
enum pmu_sleep_state Pmu_Sleep_State_Task(void)
{
	/*recv suspend msg start cmd ,start read ready value*/
	if(Core_ID_0 == Mcal_GetCoreID()) {
		if(MAIN_SUSPEND_START == Main_Domain_Pmu_State) {
#if (SUPPORT_MAIN_CPU_FORCE_SLEEP == STD_ON)
			if(AXERA_MAIN_PWR_DOWN_RDY_VAL == Main_Cpu_Sleep_Ready_Read()) {
#endif
				if(AXERA_MAIN_PWR_DOWN_RDY_VAL == Main_Pwr_Down_Ready_Read()) {
					Main_Domain_Pmu_State = MAIN_SUSPEND_COMPLETE;
					sec_core_slp_state = (int)PMU_SUSPEND_START;
					R5f_Start_Sleep_Set();
					return MAIN_RESUME_COMPLETE;
				}
#if (SUPPORT_MAIN_CPU_FORCE_SLEEP == STD_ON)
			}
#endif
		}
	} else {
		if((int)PMU_SUSPEND_START == sec_core_slp_state) {
			if(AXERA_MAIN_PWR_DOWN_RDY_VAL == Main_Pwr_Down_Ready_Read()) {
				R5f_Start_Sleep_Set();
				sec_core_slp_state = (int)PMU_HANDSHAKE;
				return MAIN_RESUME_COMPLETE;
			}
		}
	}

	return MAIN_NOT_READY;
}

/**
* @brief   This function handles PMU rpmsg messages.
* @details This function reads the pmu message and processes it
*          driver:
*          - Read PMU rpmsg messages.
*          - Check PMU messages.
*          - Processing pmu messages
*/
int Pmu_Rpmsg_Process(void)
{
	int RxGetLen = 0;
	struct pmu_virt_msg pmu_msg_buf;
	struct pmu_virt_msg *pBuffer = &pmu_msg_buf;

	if (LINK_UP != IpcEptLinkStatusCheck((int)SampleEpt_PMU_ID)) {
		return CDD_IPC_NOT_READY;
	}

	RxGetLen = IpcReadData((int)SampleEpt_PMU_ID, (char *)pBuffer, (int)sizeof(struct pmu_virt_msg));
	if (RxGetLen > 0) {
		if (RxGetLen != (int)sizeof(pmu_msg_buf)) {
			pmu_debug_print("pmu get rpmsg unmatched len, 0x%x\n", RxGetLen);
			return CDD_IPC_NOT_OK;
		}

		pmu_rpmsg_handler(pBuffer);
	}

	return 0;
}

/**
* @brief   This function for software wakeup A55 cpu sys.
* @return        status
* @retval        E_OK Success, no error has occurred.
* @retval        E_NOT_OK Failure, Results that do not meet expectations.
*/
int Wakeup_Main_Cpu_Core_Sw(void)
{
	/*check main cpu core state, If it is not powered off, the system returns*/
	if(0x0 == Main_Pwr_Down_Ready_Read()) {
		return (int)E_NOT_OK;
	}

	/*wakeup main cpu core, through sw set reg */
	Wakeup_Main_Cpu_Core_Reg_Set();

	return (int)E_OK;
}

/**
 * @brief Handles the MCU-only low-power (PMU) handshake state-machine task.
 *
 * This function performs different handshake steps based on the current core ID
 * (returned by Mcal_GetCoreID()) and global state variables:
 * - On the primary core (Core_ID_0):
 *   - If Main_Domain_Pmu_State == MAIN_SUSPEND_START:
 *     - Read the ready flag from Main_Pwr_Down_Ready_Read() and compare it to
 *       AXERA_MAIN_PWR_DOWN_RDY_VAL.
 *     - If ready, set Main_Domain_Pmu_State to MAIN_SUSPEND_COMPLETE and return
 *       MAIN_SUSPEND_COMPLETE.
 *   - Else if Main_Domain_Pmu_State == MAIN_SUSPEND_COMPLETE:
 *     - Set sec_core_slp_state to PMU_SUSPEND_START, call R5f_Start_Sleep_Set()
 *       to trigger entering sleep, set Main_Domain_Pmu_State to
 *       MAIN_RESUME_COMPLETE, and return MAIN_RESUME_COMPLETE.
 * - On other (secondary) cores:
 *   - If sec_core_slp_state == PMU_SUSPEND_START:
 *     - Call R5f_Start_Sleep_Set() to trigger entering sleep.
 *     - Set Main_Domain_Pmu_State to MAIN_RESUME_COMPLETE, set
 *       sec_core_slp_state to PMU_HANDSHAKE, and return MAIN_RESUME_COMPLETE.
 * - In all other cases, return MAIN_NOT_READY.
 *
 * Return values (enum pmu_sleep_state):
 * - MAIN_SUSPEND_COMPLETE : Primary domain has confirmed suspend completion.
 * - MAIN_RESUME_COMPLETE  : Resume/wakeup flow has been triggered and confirmed.
 * - MAIN_NOT_READY        : No progress; continue waiting/retrying.
 */
enum pmu_sleep_state Pmu_Only_Sleep_Mcu_State_Task(void)
{
	/*recv suspend msg start cmd ,start read ready value*/
	if(Core_ID_0 == Mcal_GetCoreID()) {
			if(MAIN_SUSPEND_START == Main_Domain_Pmu_State) {
#if (SUPPORT_MAIN_CPU_FORCE_SLEEP == STD_ON)
				if(AXERA_MAIN_PWR_DOWN_RDY_VAL == Main_Cpu_Sleep_Ready_Read()) {
#endif
					if(AXERA_MAIN_PWR_DOWN_RDY_VAL == Main_Pwr_Down_Ready_Read()) {
						Main_Domain_Pmu_State = MAIN_SUSPEND_COMPLETE;
						return MAIN_SUSPEND_COMPLETE;
					}
#if (SUPPORT_MAIN_CPU_FORCE_SLEEP == STD_ON)
				}
#endif
			} else if(MAIN_SUSPEND_COMPLETE == Main_Domain_Pmu_State) {
				sec_core_slp_state = (int)PMU_SUSPEND_START;
				R5f_Start_Sleep_Set();
				Main_Domain_Pmu_State = MAIN_RESUME_COMPLETE;
				return MAIN_RESUME_COMPLETE;
			}
	} else {
		if((int)PMU_SUSPEND_START == sec_core_slp_state) {
				R5f_Start_Sleep_Set();
				Main_Domain_Pmu_State = MAIN_RESUME_COMPLETE;
				sec_core_slp_state = (int)PMU_HANDSHAKE;
				return MAIN_RESUME_COMPLETE;
		}
	}

	return MAIN_NOT_READY;
}

/**
 * @brief Configure wakeup registers for main CPU prior to power-down.
 *
 * Sets up the main CPU core wakeup control registers so that the CPU
 * can be resumed after a power-down event. Internally calls
 * Wakeup_Main_Cpu_Core_Reg_Set() to perform the register programming.
 *
 */
void Pmu_Power_Down_Main_Wakeup(void)
{
	Wakeup_Main_Cpu_Core_Reg_Set();
}

/**
 * @brief Set/clear power-down related isolation and power control register bits
 *
 * Based on the provided enable parameter, writes the corresponding bits to the
 * safety/power control registers to change the state of the main bus disconnect
 * (SW_DISCONN_MAIN_BUS) and the main peripheral power enable (SWCTRL_MAIN_PERON).
 *
 * @retval void No return value
 */
void Power_Down_Iso_Dis_Set(int enable)
{
	if((int)true == enable) {
		REG_WRITE32(SAFETY_SW_DIS_MAIN_SET_SET_ADDR, SW_DISCONN_MAIN_BUS_SET);
		REG_WRITE32(SAFETY_SYS_POWER_SET_CLR_ADDR, SWCTRL_MAIN_PERON_SET);
	} else {
		REG_WRITE32(SAFETY_SW_DIS_MAIN_SET_CLR_ADDR, SW_DISCONN_MAIN_BUS_SET);
		REG_WRITE32(SAFETY_SYS_POWER_SET_SET_ADDR, SWCTRL_MAIN_PERON_SET);
	}
}

/**
 * @brief Initializes the Power Management Unit (PMU).
 *
 * This function performs the initialization of the PMU by configuring
 * hardware-related resources and, if the CONFIG_PMU_AXERA_STL macro is defined,
 * it also initializes the STL for the PMU.
 *
 * @return void
 */
void Pmu_Init(void)
{
if(Core_ID_0 == Mcal_GetCoreID()) {
	#if (CONFIG_PMU_AXERA_STL == STD_ON)
		Std_ReturnType ret = E_OK;
	#endif

		/* Hardware-related resource initialization */
		Pmu_Hw_Config();

	#if (CONFIG_PMU_AXERA_STL == STD_ON)
		ret = Pmu_Stl_Init();
		if(ret != (Std_ReturnType)E_OK) {
			pmu_debug_print("Pmu_Stl_Init error\n");
		}
	#endif
}
}

#define PMU_STOP_SEC_CODE
#include "Pmu_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */

