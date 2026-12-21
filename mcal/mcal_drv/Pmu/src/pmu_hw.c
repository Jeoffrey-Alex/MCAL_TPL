/**
*   @file    CDD_pmu_hw.c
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
#include "pmu.h"
#include "pmu_type.h"
#include "pmu_reg_sys.h"
#include "Diag.h"
#include "Diag_Cfg.h"
#include "Gpt.h"
#include "Port_Cfg.h"
#include "Port.h"
#include "hwmailbox.h"
#ifdef SUPPORT_CDD_DRV_CLK_MNR
#include "ClkMnr.h"
#endif

#if (SLP_WAKEUP_TIME_CONSUMED_EN == STD_ON)
#include "hw_sync_timer.h"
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
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/
/*save Mcal Delay timer cnt value, for re-ebanle timer after wakeup*/
static Gpt_ValueType Delay_value;

#if (SUPPORT_MAIN_CPU_FORCE_SLEEP == STD_ON)
/*save main cpu sleep state*/
static int main_cpu_slp_state = 0;
#endif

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
                                       GLOBAL FUNCTIONS
==================================================================================================*/
#if (SLP_WAKEUP_TIME_CONSUMED_EN == STD_ON)
extern struct TimeSpec GetCurrentSyncTime(void);
#endif

#define PMU_START_SEC_CODE
#include "Pmu_MemMap.h"

#if (SUPPORT_MAIN_CPU_FORCE_SLEEP == STD_ON)
void Main_Cpu_Force_Sleep_Clear(void)
{
	REG_WRITE32(COMMON_SYS_PMU_SLP_FRC_EN_CLR_ADDR, BIT_PMU_SYS_CPU_SLP_EN_CLR);
	REG_WRITE32(COMMON_SYS_PMU_SLP_FRC_SW_CLR_ADDR, BIT_PMU_SYS_CPU_SLP_EN_CLR);
	__asm__ __volatile__("dsb sy");
	__asm__ __volatile__("isb");
	main_cpu_slp_state = 0;
}

int Main_Cpu_Sleep_Ready_Read(void)
{
	int state = 0;

	if(AXERA_MAIN_PWR_DOWN_RDY_VAL == main_cpu_slp_state)
		return AXERA_MAIN_PWR_DOWN_RDY_VAL;

	state = (int)(REG_READ32(CPU_SYS_OFF_STATE_ADDR));
	if (state == (int)CPU_CORE_SLEEP_REQ_STATE) {
		REG_WRITE32(COMMON_SYS_PMU_SLP_FRC_EN_SET_ADDR, BIT_PMU_SYS_CPU_SLP_EN_CLR);
		REG_WRITE32(COMMON_SYS_PMU_SLP_FRC_SW_SET_ADDR, BIT_PMU_SYS_CPU_SLP_EN_CLR);
		__asm__ __volatile__("dsb sy");
		__asm__ __volatile__("isb");
		main_cpu_slp_state = AXERA_MAIN_PWR_DOWN_RDY_VAL;
		return AXERA_MAIN_PWR_DOWN_RDY_VAL;
	}

	return 0;
}
#endif

/*
 * Function Name : Main_Pwr_Down_Ready_Read
 * Description   : read MAIN Domain power down state
 */
int Main_Pwr_Down_Ready_Read(void)
{
	int state = 0;

	state = (int)((REG_READ32(AXERA_MAIN_PWR_DOWN_RDY) & AXERA_MAIN_PWR_DOWN_RDY_MASK)>> AXERA_MAIN_PWR_DOWN_RDY_BIT);

	return state;
}

/*
 * Function Name : Wakeup_Main_Cpu_Core_Reg_Set
 * Description   : set reg for wakeup main core cpu
 */
void Wakeup_Main_Cpu_Core_Reg_Set(void)
{
	/*en safety pmu en main*/
	REG_WRITE32(SAFETY_SYS_PMU_MCU_WAKEUP_CPU_SET_ADDR, BIT_PMU_SYS_WAKEUP_CPU_EN_SET);

#if (SUPPORT_MAIN_CPU_FORCE_SLEEP == STD_ON)
	/*wait pwr rdy into 0*/
	while (1U == Main_Pwr_Down_Ready_Read());

	Main_Cpu_Force_Sleep_Clear();
#endif

	/*wait pmu state goto power on*/
	while (0U == (REG_READ32(MAIN_READY_ADDR)));

	/*wait pmu state goto power on*/
	while ((REG_READ32(COMMON_SYS_PMU_PWR_STATE_ADDR) & BIT_CPU_SYS_PWR_STATE_MASK) != 0U);

	/*wait cpu sys slp set clr*/
	while ((REG_READ32(COMMON_SYS_PMU_GLB_BASE) & BIT_PMU_SYS_CPU_SLP_EN_CLR) != 0U);

	/*clr safety pmu en main*/
	REG_WRITE32(SAFETY_SYS_PMU_MCU_WAKEUP_CPU_CLR_ADDR, BIT_PMU_SYS_WAKEUP_CPU_EN_CLR);
}

/**
 * @brief Configures the PMU hardware settings.
 *
 * This function sets up the PMU (Power Management Unit) interrupt handlers
 * by writing specific values to the corresponding registers. It enables
 * and clears the power-on and power-off interrupts.
 *
 */
void Pmu_Hw_Config(void)
{
	/*clr safety pmu wakeup a55 en*/
	REG_WRITE32(SAFETY_SYS_PMU_MCU_WAKEUP_CPU_CLR_ADDR, BIT_PMU_SYS_WAKEUP_CPU_EN_CLR);

	/*pmu interrupt set_new_handler*/
	REG_WRITE32(SAFETY_SYS_PMU_INT_MASK_PWRON_SET_ADDR, BIT_PMU_SYS_INT_MASK_EN_SET);
	REG_WRITE32(SAFETY_SYS_PMU_INT_MASK_PWROFF_SET_ADDR, BIT_PMU_SYS_INT_MASK_EN_SET);
	REG_WRITE32(SAFETY_SYS_PMU_INT_CLR_PWRON_SET_ADDR, BIT_PMU_SYS_INT_CLR_SET);
	REG_WRITE32(SAFETY_SYS_PMU_INT_CLR_PWROFF_SET_ADDR, BIT_PMU_SYS_INT_CLR_SET);
}

/**
 * @brief Handles the sleep entry sequence for R5F cores (Core0 and Core1).
 *
 * This function manages the process for putting either Core0 or Core1 into sleep mode,
 * coordinating between the two cores to ensure proper sequencing and wakeup behavior.
 * It configures clock gating, power management unit (PMU) interrupts, low-power configuration,
 * and wakeup sources. The function also handles the enabling/disabling of diagnostic and clock
 * management functions, and ensures that the appropriate core enters the Wait For Interrupt (WFI) state.
 *
 * @note This function assumes the existence of several hardware-specific macros,
 *       register addresses, and external configuration structures (e.g., Pmu_Wakeup_Cfg).
 *       It is intended for use in a dual-core safety island environment.
 */
void R5f_Start_Sleep_Set(void)
{
#if (SLP_WAKEUP_TIME_CONSUMED_EN == STD_ON)
	struct TimeSpec curr_time;
	unsigned long long Tick = 0UL;
#endif

	/*core1 first goto slp, wait boot core wakeup*/
	if(Core_ID_0 == Mcal_GetCoreID()) {
		if ((REG_READ32(SAFETY_SYS_BOND_OPT0) & OPT0_SPLIT_MODE_MASK) != 0U) {
			/*Split mode wait core1 goto slp state*/
			while (((REG_READ32(SAFETY_SYS_R5F_F1_ADDR) & BIT_SAFETY_CORE1_CLK_STOPEPED) != 0x0U)
					&& ((REG_READ32(SAFETY_SYS_R5F_F1_ADDR) & BIT_SAFETY_CORE1_NWFI_STOPEPED) != 0x0U));
		}

		/*Stop timer*/
		Gpt_StopTimer(GptConf_GptChannelConfiguration_Os_Tick);
		Gpt_StopTimer(GptConf_GptChannelConfiguration_GPT_McalDelay);
		Gpt_DisableNotification(GptConf_GptChannelConfiguration_Os_Tick);
		Gpt_DisableNotification(GptConf_GptChannelConfiguration_GPT_McalDelay);
		Delay_value = Gpt_GetTimeRemaining(GptConf_GptChannelConfiguration_GPT_McalDelay);
#ifdef SUPPORT_CDD_DRV_CLK_MNR
		/*disable clk monitor*/
		ClkMnr_Suspend();
#endif

		/*lock-step mode needed core0 disable gic400*/
		if (0U == (REG_READ32(SAFETY_SYS_BOND_OPT0) & OPT0_SPLIT_MODE_MASK)) {
			/*disable gic400*/
			REG_WRITE32(SAFETY_SYS_GLB_SPL_CTRL_SET_ADDR, BIT_SAFETY_GIC400_DISABLE_SET);
		}

		/*Pmu int set*/
		REG_WRITE32(SAFETY_SYS_PMU_INT_MASK_PWRON_SET_ADDR, BIT_PMU_SYS_INT_MASK_EN_SET);
		REG_WRITE32(SAFETY_SYS_PMU_INT_MASK_PWROFF_SET_ADDR, BIT_PMU_SYS_INT_MASK_EN_SET);
		REG_WRITE32(SAFETY_SYS_PMU_INT_CLR_PWRON_SET_ADDR, BIT_PMU_SYS_INT_CLR_SET);
		REG_WRITE32(SAFETY_SYS_PMU_INT_CLR_PWROFF_SET_ADDR, BIT_PMU_SYS_INT_CLR_SET);

		/*lpc clk set*/
		REG_WRITE32(SAFETY_SYS_WRAP_CLK_SW_RST2_CLR_ADDR, BIT_SAFETY_SYS_WRAP_CLK_LPC_SW_CLR);
		REG_WRITE32(SAFETY_SYS_TOP_CLK_G_EB0_SET_ADDR, BIT_SAFETY_SYS_TOP_CLK_LPC_EB_EN);
		REG_WRITE32(SAFETY_SYS_TOP_CLK_SW_RST0_CLR_ADDR, BIT_SAFETY_SYS_TOP_CLK_LPC_SW_RST_CLR);

		/*clk eb clr*/
		REG_WRITE32(SAFETY_SYS_WRAP_CLK_M_EB0_CLR_ADDR, BIT_SAFETY_SYS_RGMII_TX_EB_CLR | BIT_SAFETY_SYS_RMII_PHY_EB_CLR | BIT_SAFETY_SYS_EPHY_REF_EB_CLR | BIT_SAFETY_SYS_EMAC_PTP_EB_CLR);
		REG_WRITE32(SAFETY_SYS_WRAP_CLK_G_EB0_CLR_ADDR, BIT_SAFETY_SYS_EMAC_EB_CLR | BIT_SAFETY_SYS_PCLK_GZIP_EB_CLR | BIT_SAFETY_SYS_ACLK_GZIP_EB_CLR | BIT_SAFETY_SYS_PCLK_CRC_EB_CLR | BIT_SAFETY_SYS_CLK_CRC_EB_CLR);
		REG_WRITE32(SAFETY_SYS_WRAP_CLK_G_EB1_CLR_ADDR, BIT_SAFETY_SYS_PCLK_DMA_PER_EB_CLR | BIT_SAFETY_SYS_CLK_DMA_PER_EB_CLR | BIT_SAFETY_SYS_PCLK_DMA_EB_CLR | BIT_SAFETY_SYS_CLK_DMA_EB_CLR);
		REG_WRITE32(SAFETY_SYS_WRAP_CLK_G_EB3_CLR_ADDR, BIT_SAFETY_SYS_PCLK_CE_EB_CLR | BIT_SAFETY_SYS_CLK_CE_CNT_EB_CLR | BIT_SAFETY_SYS_CLK_CE_EB_CLR);

		/*glb lpc set*/
		REG_WRITE32(SAFETY_SYS_GLB_LPC_CFG_F0_SET_ADDR, BIT_SAFETY_LPC_DATA_BUS_IDLE_EN_SET);
		REG_WRITE32(SAFETY_SYS_GLB_LPC_CFG_F0_SET_ADDR, BIT_SAFETY_LPC_CFG_BUS_IDLE_EN_SET);
		REG_WRITE32(SAFETY_SYS_GLB_LPC_CFG_F0_SET_ADDR, BIT_SAFETY_LPC_DATA_IDLE_EN_SET);
		REG_WRITE32(SAFETY_SYS_GLB_LPC_CFG_F1_SET_ADDR, BIT_SAFETY_LPC_SLP_EN_SET);

		/*enable pmu goto sleep*/
		REG_WRITE32(SAFETY_SYS_PMU_MCU_SYS_SLP_REQ_SET_ADDR, BIT_PMU_SYS_MCU_SYS_SLP_REQ_EN_SET);
		REG_WRITE32(SAFETY_SYS_PMU_SLP_EN_SET_ADDR, BIT_PMU_SYS_CLP_EN_SET);

		/* If the timer is used as the wakeup source, the timeout value needs to be set before entering sleep */
		if((uint8)WAKEUP_TIMER == Pmu_Wakeup_Cfg->Source_Type) {
			Gpt_StartTimer(GptConf_GptChannelConfiguration_GPT_WAKEUP, Pmu_Wakeup_Cfg->Timeout_Value);
		}

#if (SLP_WAKEUP_TIME_CONSUMED_EN == STD_ON)
		/*get suspend start time*/
		curr_time = GetCurrentSyncTime();
		Tick = curr_time.Tick / 1000000UL; /*convert to ms*/
		REG_WRITE32(CHIP_SUSPEND_END_TIMER_BASE, (unsigned long)Tick);
#endif
		/*core0 into WFI*/
		__asm__ __volatile__("dsb sy");
		__asm__ __volatile__("isb");
		__asm__ __volatile__("wfi");

#if (SLP_WAKEUP_TIME_CONSUMED_EN == STD_ON)
		/*get resume start time*/
		curr_time = GetCurrentSyncTime();
		Tick = curr_time.Tick / 1000000UL; /*convert to ms*/
		REG_WRITE32(CHIP_RESUME_START_TIMER_BASE, (unsigned long)Tick);
#endif

		/*reserve clk eb set*/
		REG_WRITE32(SAFETY_SYS_WRAP_CLK_M_EB0_SET_ADDR, BIT_SAFETY_SYS_RGMII_TX_EB_CLR | BIT_SAFETY_SYS_RMII_PHY_EB_CLR | BIT_SAFETY_SYS_EPHY_REF_EB_CLR | BIT_SAFETY_SYS_EMAC_PTP_EB_CLR);
		REG_WRITE32(SAFETY_SYS_WRAP_CLK_G_EB0_SET_ADDR, BIT_SAFETY_SYS_EMAC_EB_CLR | BIT_SAFETY_SYS_PCLK_GZIP_EB_CLR | BIT_SAFETY_SYS_ACLK_GZIP_EB_CLR | BIT_SAFETY_SYS_PCLK_CRC_EB_CLR | BIT_SAFETY_SYS_CLK_CRC_EB_CLR);
		REG_WRITE32(SAFETY_SYS_WRAP_CLK_G_EB1_SET_ADDR, BIT_SAFETY_SYS_PCLK_DMA_PER_EB_CLR | BIT_SAFETY_SYS_CLK_DMA_PER_EB_CLR | BIT_SAFETY_SYS_PCLK_DMA_EB_CLR | BIT_SAFETY_SYS_CLK_DMA_EB_CLR);
		REG_WRITE32(SAFETY_SYS_WRAP_CLK_G_EB3_SET_ADDR, BIT_SAFETY_SYS_PCLK_CE_EB_CLR | BIT_SAFETY_SYS_CLK_CE_CNT_EB_CLR | BIT_SAFETY_SYS_CLK_CE_EB_CLR);

		/*clr lpc set*/
		REG_WRITE32(SAFETY_SYS_GLB_LPC_CFG_F0_CLR_ADDR, BIT_SAFETY_LPC_DATA_BUS_IDLE_EN_SET);
		REG_WRITE32(SAFETY_SYS_GLB_LPC_CFG_F0_CLR_ADDR, BIT_SAFETY_LPC_CFG_BUS_IDLE_EN_SET);
		REG_WRITE32(SAFETY_SYS_GLB_LPC_CFG_F0_CLR_ADDR, BIT_SAFETY_LPC_DATA_IDLE_EN_SET);
		REG_WRITE32(SAFETY_SYS_GLB_LPC_CFG_F1_SET_ADDR, BIT_SAFETY_LPC_SLP_EN_SET);

		/*lock-step mode needed core0 enable gic400 & wakeup main domain*/
		if (0U == (REG_READ32(SAFETY_SYS_BOND_OPT0) & OPT0_SPLIT_MODE_MASK)) {
#if (SLP_POWER_DOWN_MAIN_EN == STD_OFF)
			/*Wake up main domain by software*/
			Wakeup_Main_Cpu_Core_Reg_Set();
#endif
			/*enable gic400*/
			REG_WRITE32(SAFETY_SYS_GLB_SPL_CTRL_CLR_ADDR, BIT_SAFETY_GIC400_DISABLE_CLR);
		}

		/*If in split mode, need to wake up core1*/
		if ((REG_READ32(SAFETY_SYS_BOND_OPT0) & OPT0_SPLIT_MODE_MASK) != 0U) {
			/*Tringger mailbox inttpurt to wakeup core1*/
			(void)IpcMboxTriggerRemote(AXERA_MAILBOX_WAKEUP_CHANNEL, AXERA_MAILBOX_RCORE1_ADDR);
		}

		/*re-enable timer*/
		Gpt_EnableNotification(GptConf_GptChannelConfiguration_Os_Tick);
		Gpt_EnableNotification(GptConf_GptChannelConfiguration_GPT_McalDelay);
		Gpt_StartTimer(GptConf_GptChannelConfiguration_Os_Tick, 24000U);
		Gpt_StartTimer(GptConf_GptChannelConfiguration_GPT_McalDelay, Delay_value);
#ifdef SUPPORT_CDD_DRV_CLK_MNR
		/*enable clk monitor*/
		ClkMnr_Resume();
#endif
	} else 	/*core1 first goto slp, wait boot core wakeup*/ {
		/*Stop timer*/
		Gpt_StopTimer(GptConf_GptChannelConfiguration_Os_Tick_Core1);
		Gpt_DisableNotification(GptConf_GptChannelConfiguration_Os_Tick_Core1);

		/*disable gic400*/
		REG_WRITE32(SAFETY_SYS_GLB_SPL_CTRL_SET_ADDR, BIT_SAFETY_GIC400_DISABLE_SET);

		/*core1 into WFI*/
		__asm__ __volatile__("dsb sy");
		__asm__ __volatile__("isb");
		__asm__ __volatile__("wfi");

		/*Wake up main domain by software*/
		Wakeup_Main_Cpu_Core_Reg_Set();

		/*enable gic400*/
		REG_WRITE32(SAFETY_SYS_GLB_SPL_CTRL_CLR_ADDR, BIT_SAFETY_GIC400_DISABLE_CLR);

		/*re-enable timer*/
		Gpt_EnableNotification(GptConf_GptChannelConfiguration_Os_Tick_Core1);
		Gpt_StartTimer(GptConf_GptChannelConfiguration_Os_Tick_Core1, 24000U);
	}
}

/**
 * @brief Initializes the debounce GPIO as a wakeup source.
 *
 * This function configures a specified GPIO pin as a wakeup source with debounce capability.
 * It sets the pin mode, configures the trigger type, clears and masks interrupts, bypasses
 * XTAL sleep for debounce GPIO, and registers the interrupt handler for the debounce GPIO wakeup.
 *
 * @param[in] Source_Cfg Pointer to the configuration structure specifying the wakeup source index
 *                       and trigger type.
 */
void Wakeup_Deb_Gpio_Init(Wakeup_Source_Cfg *Source_Cfg)
{
	uint8 idx = 0, i = 0;
	int int_type = 0;
	int deb_gpio_group[] = {(int)PortConf_PortContainer_1_PORT_2_PIN_2, (int)PortConf_PortContainer_1_PORT_2_PIN_3,
		(int)PortConf_PortContainer_1_PORT_2_PIN_4, (int)PortConf_PortContainer_1_PORT_2_PIN_5,
		(int)PortConf_PortContainer_1_PORT_2_PIN_6, (int)PortConf_PortContainer_1_PORT_2_PIN_7,
		(int)PortConf_PortContainer_1_PORT_2_PIN_31, (int)PortConf_PortContainer_2_PORT_3_PIN_0};

	/* Find index of Source_Cfg->Source_Index in deb_gpio_group，default use index 0 */
	for (i = 0; i < (sizeof(deb_gpio_group) / sizeof(deb_gpio_group[0])); ++i) {
		if (deb_gpio_group[i] == (int)Source_Cfg->Source_Index) {
			idx = i;
			break;
		}
	}

	/* If not found, use default */
	if(0U == idx) {
		Source_Cfg->Source_Index = PortConf_PortContainer_1_PORT_2_PIN_2;
	}

	/*Select Port fun to DEB_GPIO*/
	Port_SetPinMode(Source_Cfg->Source_Index, PORT_ALT4_FUNC_MODE);

	/*Set Trigger Type*/
	int_type = (int)(Source_Cfg->Trigger_Type << (SAFETY_SYS_DEB_WAKEUP_NUM - idx - 1U) * SAFETY_SYS_DEB_WAKEUP_INT_TYPE_WEIGH);
	REG_WRITE32(SAFETY_SYS_DEB_GPIO_INT_TYPE_SET_ADDR, (uint32)int_type);

	/*Clr Deb_gpio int*/
	REG_WRITE32(SAFETY_SYS_DEB_GPIO_INT_CFG_MASK_ADDR, SAFETY_SYS_DEB_WAKEUP_INT_MASK_EN);
	REG_WRITE32(SAFETY_SYS_DEB_GPIO_INT_CFG_MASK_ADDR, SAFETY_SYS_DEB_WAKEUP_INT_CLR_EN);
	REG_WRITE32(SAFETY_SYS_DEB_GPIO_INT_CFG_CLR_ADDR, SAFETY_SYS_DEB_WAKEUP_INT_CLR_EN);

	/*bypass Xtal sleep for DEB_GPIO*/
	REG_WRITE32(SAFETY_SYS_PMU_SLEEP_CTRL_SET_ADDR, BIT_PMU_SYS_XTAL_SLP_BYPASS_EN_SET);
}

#define PMU_STOP_SEC_CODE
#include "Pmu_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
