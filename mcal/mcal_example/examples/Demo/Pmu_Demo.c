/**
*   @file    Pmu_Demo.c
*   @implements     Pmu_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup PMU_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : none
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"
#include "Ipc_cfg.h"
#include "Ipc.h"
#include "Irq.h"
#include "McalLib.h"
#include "pmu.h"
#include "pmu_type.h"
#include "Gpt.h"
#include "pmu_reg_sys.h"
#ifdef SUPPORT_TEST_CASE_DEMO_RST
#include "Rst_Demo.h"
#include "reset.h"
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_DIO
#include "Dio.h"
#endif

/*==================================================================================================
*                                      GLOBAL FUNCTIONS PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANT PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/
extern ISR(TMR32_4_ISR);

/**
 * @brief Initializes the wakeup timer and configures its interrupt.
 *
 * This function enables the notification for the wakeup timer channel,
 * requests the corresponding interrupt, and enables it. It is typically
 * used to set up the timer as a wakeup source in the system.
 *
 * @param Source_Cfg Pointer to the configuration structure for the wakeup source.
 */
static void Wakeup_Timer_Int_Init(Wakeup_Source_Cfg *Source_Cfg)
{
	Gpt_EnableNotification(GptConf_GptChannelConfiguration_GPT_WAKEUP);
	(void)Irq_Request(IRQ_NUM_SAFETY_TMR32_4, TMR32_4_ISR);
	Irq_Enable(IRQ_NUM_SAFETY_TMR32_4);
}

/**
 * @brief Initializes the interrupt for the debounce GPIO wakeup source.
 *
 * This function registers the interrupt handler for the debounce GPIO wakeup source
 * and enables the corresponding interrupt. It is typically used to configure the
 * system to wake up from low-power modes via a GPIO event with debounce logic.
 *
 * @param Source_Cfg Pointer to the wakeup source configuration structure.
 */
static void Wakeup_Deb_Gpio_Int_Init(Wakeup_Source_Cfg *Source_Cfg)
{
	/*register deb_gpio wakeup hardler*/
	Irq_Request(IRQ_NUM_SAFETY_DEB_GPIO, deb_gpio_wakeup_int_Handler);
	Irq_Enable(IRQ_NUM_SAFETY_DEB_GPIO);
}

/**
 * @brief       This is PMU demo function.
 * @details     This function is called user application.
 *
 * @param[in]   None.
 * @return      None.
 *
 * */
void Pmu_Demo(void)
{
	enum pmu_sleep_state state = MAIN_NOT_READY;

	/* Data only interacts with core0 */
	if(Core_ID_0 == Mcal_GetCoreID()) {
		/* Periodic rpmsg message processing, handles interaction with core A */
		Pmu_Rpmsg_Process();
	}

#if (SLP_POWER_DOWN_MAIN_EN == STD_ON)
	if(MAIN_SUSPEND_START == Main_Pmu_Sleep_State_Read()) {
		state = Pmu_Only_Sleep_Mcu_State_Task();
	} else if(MAIN_SUSPEND_COMPLETE == Main_Pmu_Sleep_State_Read()) {
		if(Core_ID_0 == Mcal_GetCoreID()) {
#ifdef SUPPORT_TEST_CASE_DEMO_RST
			/* Deinitialize modules related to the main domain to prepare for main domain restart */
			Reset_DeInit();
#endif
			/* Enable isolation bridge to prevent residual electrical signals from the powered-down main domain affecting the safety domain */
			Power_Down_Iso_Dis_Set(true);
#ifdef SUPPORT_TEST_CASE_MCAL_DIO
			/* Power down the main domain; on the demo board the PMIC is controlled via the PWR_ON pin */
			Dio_WriteChannel(DioConf_DioChannel_DioChannel_TPU254XX_MPQ7920_PWRON, STD_LOW);
#endif
			state = Pmu_Only_Sleep_Mcu_State_Task();
			if(MAIN_RESUME_COMPLETE == state) {
#ifdef SUPPORT_TEST_CASE_MCAL_DIO
				/* Power the main domain back on */
				Dio_WriteChannel(DioConf_DioChannel_DioChannel_TPU254XX_MPQ7920_PWRON, STD_HIGH);
#endif
				/* Allow time for power to stabilize; delay value determined from hardware measurements */
				Mcal_DelayMs(20U);
				/* Clear isolation bridge configuration to restore functionality */
				Power_Down_Iso_Dis_Set(false);
				/* Wake the powered-down main domain and check the main domain state */
				Pmu_Power_Down_Main_Wakeup();
#ifdef SUPPORT_TEST_CASE_DEMO_RST
				/* Main sys sw restart start*/
				Main_Sys_Sw_Restart();
#endif
				printf("M57TEST-SAFETY-PMU-00002 Test Success\n");
			}
		} else {
			(void)Pmu_Only_Sleep_Mcu_State_Task();
		}
	}
#else
	/* Periodic sleep and wake-up state handling process, determines whether sleep is needed based on the state */
	state = Pmu_Sleep_State_Task();
	if(MAIN_RESUME_COMPLETE == state) {
		if(Core_ID_1 == Mcal_GetCoreID()) {
			printf("M57TEST-SAFETY-PMU-00001 Test Success\n");
		}
	} else {
		;
	}
#endif
}

void Pmu_Demo_Init(void)
{
if(Core_ID_0 == Mcal_GetCoreID()) {
	/* Initialize wakeup source information */
	Wakeup_Source_Init(&Wakeup_Source);
	switch (Wakeup_Source.Source_Type)
	{
		case WAKEUP_DEB_GPIO:
			Wakeup_Deb_Gpio_Int_Init(&Wakeup_Source);
			break;
		case WAKEUP_TIMER:
			Wakeup_Timer_Int_Init(&Wakeup_Source);
			break;
		default:
			break;
	}
} else {
	/* Register core1 wakeup resources */
	Irq_Request(IRQ_NUM_SAFETY_MAILBOX1_4, IpcMboxHandler);
	Irq_Enable(IRQ_NUM_SAFETY_MAILBOX1_4);
}
}
#ifdef __cplusplus
}
#endif
