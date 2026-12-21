/*
*   (c) Copyright 2024 AXERA
*
*   AXERA Confidential. This software is owned or controlled by AXERA and may only be used strictly
*   in accordance with the applicable license terms.  By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms.  If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
*
*   This file contains sample code only. It is not part of the production code deliverables.
*/

#ifdef __cplusplus
extern "C" {
#endif


/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Mcu.h"
#include "reset.h"
#include "Ipc.h"
#include "reset.h"
#include "reset_hw.h"
#include "Rst_Demo.h"
#include "Diag.h"
#ifdef SUPPORT_CDD_DRV_PMU
#include "pmu.h"
#endif
#ifdef SUPPORT_CDD_DRV_UART
#include "Uart.h"
#endif
#ifdef SUPPORT_MCAL_DRV_PORT
#include "Port.h"
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_FLS
#include "Fls.h"
#endif
#ifdef SUPPORT_MCAL_DRV_DMA
#include "Dma.h"
#endif
#ifdef SUPPORT_MCAL_DRV_AXDMA
#include "Axdma.h"
#endif
#ifdef SUPPORT_MCAL_DRV_CRYPTO
#include "Crypto.h"
#endif
#ifdef SUPPORT_CDD_DRV_FW
#include "Firewall_Demo.h"
#endif
#ifdef SUPPORT_CDD_DRV_DIAG
#include "Diag_Ipc.h"
#endif
/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
static int main_sys_rst_state = MAIN_RUNNING;

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
/**
 * @brief The module is de-initialized before the main domain is reset
**/
void Reset_DeInit(void)
{

#ifdef SUPPORT_CDD_DRV_DIAG
	Diag_StopHeartbeat();
#endif
#ifdef SUPPORT_CDD_DRV_UART
	Uart_DeInit();
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_FLS
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
	uint32 retry = 100;
	do {
		Fls_DeInit();
		if (Fls_DeInitIsRun != FALSE) {
			break;
		}
		Mcal_DelayMs(1);
	} while (--retry > 0U);//wait for Acore release the lock
#else
	Fls_DeInit();
#endif
#endif
#ifdef SUPPORT_MCAL_DRV_CRYPTO
	Crypto_DeInit();
#endif
#ifdef SUPPORT_MCAL_DRV_DMA
	Dma_DeInit();
#endif
#ifdef SUPPORT_MCAL_DRV_AXDMA
	Axdma_DeInit();
#endif
#ifdef SUPPORT_CDD_DRV_IPC
	IpcRpmsgReset((int)ChanRcore0ToKernel_0);
#endif
#ifdef SUPPORT_CDD_DRV_FW
	Firewall_Demo_Deinit();
#endif
}

/**
 * @brief The module is initialized after the main domain is reset
**/
void Reset_Reinit_CallBack(void)
{
#ifdef SUPPORT_CDD_DRV_DIAG
	Diag_E2EInitial();
#endif
#ifdef SUPPORT_CDD_DRV_IPC
	IpcRpmsgReinit((int)ChanRcore0ToKernel_0);
#endif
#ifdef SUPPORT_MCAL_DRV_PORT
	Port_Init(&PortConfigSet);
#endif
#ifdef SUPPORT_CDD_DRV_UART
	Uart_Init(&Uart_Config);
#endif
#ifdef SUPPORT_MCAL_DRV_DMA
	Dma_Init(NULL_PTR);
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_FLS
	Fls_ReInit(&FlsConfigSet);
#endif
#ifdef SUPPORT_MCAL_DRV_CRYPTO
	Crypto_Init(NULL_PTR);
#endif
}

/**
 * @brief Checks the status of the main domain and initiates a software reset if necessary.
 *
 * This function verifies the status of the main domain by calling IpcMainDomainStatusCheck().
 * If the main domain is active (i.e., MAIN_RUNNING), it updates the system reset state to
 * MAIN_RESET_START and triggers a software reset via main_sys_sw_reset().
 *
 * Typical usage scenario:
 * - To ensure the system transitions to a reset state when the main domain is running and a reset is required.
 *
 * @note The function assumes that main_sys_rst_state and main_sys_sw_reset() are properly defined elsewhere.
 */
void Main_Reset_CheckProcess(void)
{
	uint32 MainSta = 0U;
	/* If sleep wake-up is supported, avoid accidentally triggering a software reset of the main domain during the sleep wake-up process */
#ifdef SUPPORT_CDD_DRV_PMU
	if(MAIN_SUSPEND_START != Main_Pmu_Sleep_State_Read()) {
#endif
		MainSta = IpcMainDomainStatusCheck();
		/* Use IPC heartbeat mechanism to detect whether the main domain needs to be reset and restarted, including both active and abnormal reset/restart */
		if (MainSta != 0)
		{
			/* If the high bit is 1, it indicates a full chip reset request */
			if (((MainSta & CHIP_SW_RESET_MASK) != 0) || 
				(MainSta == MAIN_BOOT_TIMEOUT))
			{
				Chip_Sys_Sw_Reset();
			}

			if(MAIN_RUNNING == main_sys_rst_state) {
				/* Update main domain reset state */
				main_sys_rst_state = MAIN_RESET_START;
				/* De-initialize peripherals before reset */
				Reset_DeInit();
				/* Trigger software reset of the main domain */
				Main_Sys_Sw_Reset();
				/* Temporary solution, issue cause not yet identified by DE */
				Mcal_DelayMs(100);
				/* Main sys sw restart start*/
				Main_Sys_Sw_Restart();
				/* Update main domain state */
				main_sys_rst_state = MAIN_RUNNING;
			}
		}
#ifdef SUPPORT_CDD_DRV_PMU
	}
#endif
}


#ifdef __cplusplus
}
#endif
