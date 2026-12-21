//PRQA S 0380, 3200 EOF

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
#include "Port.h"
#include "Eth.h"
#include "McalLib.h"
#include "Dwmac_Ip_Irq.h"
#include "Dwmac_Ip_Hw_Access.h"
#include "Eth_Demo.h"
#include "Phy_Device.h"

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

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
#if (STD_OFF == ETH_PRECOMPILE_SUPPORT)
extern const Eth_ConfigType Eth_Config;
#endif

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
#ifdef ETH_DEBUG_PRINT
#define eth_debug_print(fmt, ...) Mcal_Printf("[DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
#define eth_debug_print(fmt, ...) (void)0
#endif

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

extern Std_ReturnType Match_Phy_Driver(uint8 CtrlIdx);

static Std_ReturnType Eth_Phy_Init(uint8 CtrlIdx)
{
	return Match_Phy_Driver(CtrlIdx);
}

boolean Eth_Test(void)
{
	Eth_RxStatsType RxStatus;
	Eth_BufIdxType BufferIndex;
	uint8 *PayloadBuffer;
	uint16 PayloadLength = 46U;
	uint8 Dwmac_0_MacAddr[6U] = {0};
	Eth_RxStatusType Status;
	boolean Pass = TRUE;
	Std_ReturnType ret = E_NOT_OK;
	BufReq_ReturnType FunctionSuccess = BUFREQ_E_NOT_OK;
	int TimeoutTicks = 0U;

#if (STD_OFF == ETH_PRECOMPILE_SUPPORT)
	Eth_Init(&Eth_Config);
#else
	Eth_Init(NULL_PTR);
#endif

	ret = Eth_Phy_Init(EthConf_EthCtrlConfig_EthCtrlConfig_0);
	if((Std_ReturnType)E_PHY_ADDR == ret) {
		eth_debug_print("Eth_Demo_Main: Eth Phy Init Failure\n");
		return FALSE;
	}

	ret = Eth_SetControllerMode(EthConf_EthCtrlConfig_EthCtrlConfig_0, ETH_MODE_ACTIVE);
	if(ret != (Std_ReturnType)E_OK) {
		eth_debug_print("Eth_Demo_Main: Eth_SetControllerMode Failure\n");
		return FALSE;
	}
	eth_debug_print("Eth_Demo_Main: Eth Controller Init %s, Work On Active Mode\n", "Successful");

	/* Wait for Mac Update Link State. */
	TimeoutTicks = DWMAC_TIMEOUT_VALUE_US;
	while(1) {
		if(DWMAC_MAC_PHYIF_CONTROL_STATUS_LNKSTS_MASK == (Dwmac_apxBases[EthConf_EthCtrlConfig_EthCtrlConfig_0]->MAC_PHYIF_CONTROL_STATUS & DWMAC_MAC_PHYIF_CONTROL_STATUS_LNKSTS_MASK)) {
			break;
		}
		if (TimeoutTicks-- <= 0) {
			break;
		}
		Mcal_DelayMs(10);
	}

	if(TimeoutTicks <= 0) {
		eth_debug_print("Eth_Demo_Main: Eth Controller Init Link State Timeout\n");
		return FALSE;
	}

	FunctionSuccess = Eth_ProvideTxBuffer(EthConf_EthCtrlConfig_EthCtrlConfig_0, 0U, &BufferIndex, &PayloadBuffer, &PayloadLength);
	if(FunctionSuccess != BUFREQ_OK) {
		eth_debug_print("Eth_Demo_Main: Eth_ProvideTxBuffer Failure\n");
		return FALSE;
	}
	Eth_GetPhysAddr(EthConf_EthCtrlConfig_EthCtrlConfig_0, Dwmac_0_MacAddr);
	ret = Eth_Transmit(EthConf_EthCtrlConfig_EthCtrlConfig_0, BufferIndex, (Eth_FrameType)46U, TRUE, 46U, Dwmac_0_MacAddr);
	if(ret != (Std_ReturnType)E_OK) {
		eth_debug_print("Eth_Demo_Main: Eth_Transmit Failure\n");
		return FALSE;
	}

	Eth_TxConfirmation(EthConf_EthCtrlConfig_EthCtrlConfig_0);

	/* Wait for frames to be received. */
	TimeoutTicks = DWMAC_TIMEOUT_VALUE_US;
	while(1) {
		ret = Eth_GetRxStats(EthConf_EthCtrlConfig_EthCtrlConfig_0, &RxStatus);
		if(ret != (Std_ReturnType)E_OK) {
			eth_debug_print("Eth_Demo_Main: EthConf_EthCtrlConfig_EthCtrlConfig_0 Failure\n");
			return FALSE;
		}
		if(RxStatus.RxStatsPkts > 0U) {
			break;
		}
		if (TimeoutTicks-- <= 0U) {
			break;
		}
		Mcal_DelayMs(10);
	}

	if(TimeoutTicks <= 0) {
		eth_debug_print("Eth_Demo_Main: Eth Receive Timeout\n");
		return FALSE;
	}

	eth_debug_print("Eth_Demo_Main: Eth Receive Mac Start Receive Packets, Start Buff Receive...\n");

	Eth_Receive(EthConf_EthCtrlConfig_EthCtrlConfig_0, 0U, &Status);
	if (ETH_RECEIVED != Status) 
	{
		Pass = FALSE;
	}

	Eth_SetControllerMode(EthConf_EthCtrlConfig_EthCtrlConfig_0, ETH_MODE_DOWN);

	return Pass;
}

void Eth_Demo(void)
{
	boolean Pass = TRUE;

	Pass =  Eth_Test();

	printf("M57TEST-SAFETY-ETH-0001 Test %s\n", (boolean)TRUE == Pass ? "Success" : "Fail");
}

#ifdef __cplusplus
}
#endif
