//PRQA S 0292, 0380, 1503 EOF

/*==================================================================================================
*   Project              : AUTOSAR 4.4
*   Platform             : M57
*   Peripheral           : DWMAC
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/

/**
*   @file
*
*   @addtogroup DWMAC_DRIVER DWMAC Driver
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Dwmac_Ip_Hw_Access.h"
#include "Dwmac_Ip_Irq.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define DWMAC_IP_IRQ_VENDOR_ID_C                      212
#define DWMAC_IP_IRQ_AR_RELEASE_MAJOR_VERSION_C       4
#define DWMAC_IP_IRQ_AR_RELEASE_MINOR_VERSION_C       4
#define DWMAC_IP_IRQ_AR_RELEASE_REVISION_VERSION_C    0
#define DWMAC_IP_IRQ_SW_MAJOR_VERSION_C               1
#define DWMAC_IP_IRQ_SW_MINOR_VERSION_C               0
#define DWMAC_IP_IRQ_SW_PATCH_VERSION_C               5

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Checks against Dwmac_Ip_Hw_Access.h */
#if (DWMAC_IP_IRQ_VENDOR_ID_C != DWMAC_IP_HW_ACCESS_VENDOR_ID)
	#error "Dwmac_Ip_Irq.c and Dwmac_Ip_Hw_Access.h have different vendor ids"
#endif
#if ((DWMAC_IP_IRQ_AR_RELEASE_MAJOR_VERSION_C    != DWMAC_IP_HW_ACCESS_AR_RELEASE_MAJOR_VERSION) || \
	(DWMAC_IP_IRQ_AR_RELEASE_MINOR_VERSION_C    != DWMAC_IP_HW_ACCESS_AR_RELEASE_MINOR_VERSION) || \
	(DWMAC_IP_IRQ_AR_RELEASE_REVISION_VERSION_C != DWMAC_IP_HW_ACCESS_AR_RELEASE_REVISION_VERSION))
	#error "AUTOSAR Version Numbers of Dwmac_Ip_Irq.c and Dwmac_Ip_Hw_Access.h are different"
#endif
#if ((DWMAC_IP_IRQ_SW_MAJOR_VERSION_C != DWMAC_IP_HW_ACCESS_SW_MAJOR_VERSION) || \
	(DWMAC_IP_IRQ_SW_MINOR_VERSION_C != DWMAC_IP_HW_ACCESS_SW_MINOR_VERSION) || \
	(DWMAC_IP_IRQ_SW_PATCH_VERSION_C != DWMAC_IP_HW_ACCESS_SW_PATCH_VERSION))
	#error "Software Version Numbers of Dwmac_Ip_Irq.c and Dwmac_Ip_Hw_Access.h are different"
#endif

/* Checks against Dwmac_Ip_Irq.h */
#if (DWMAC_IP_IRQ_VENDOR_ID_C != DWMAC_IP_IRQ_VENDOR_ID)
	#error "Dwmac_Ip_Irq.c and Dwmac_Ip_Irq.h have different vendor ids"
#endif
#if ((DWMAC_IP_IRQ_AR_RELEASE_MAJOR_VERSION_C    != DWMAC_IP_IRQ_AR_RELEASE_MAJOR_VERSION) || \
	(DWMAC_IP_IRQ_AR_RELEASE_MINOR_VERSION_C    != DWMAC_IP_IRQ_AR_RELEASE_MINOR_VERSION) || \
	(DWMAC_IP_IRQ_AR_RELEASE_REVISION_VERSION_C != DWMAC_IP_IRQ_AR_RELEASE_REVISION_VERSION))
	#error "AUTOSAR Version Numbers of Dwmac_Ip_Irq.c and Dwmac_Ip_Irq.h are different"
#endif
#if ((DWMAC_IP_IRQ_SW_MAJOR_VERSION_C != DWMAC_IP_IRQ_SW_MAJOR_VERSION) || \
	(DWMAC_IP_IRQ_SW_MINOR_VERSION_C != DWMAC_IP_IRQ_SW_MINOR_VERSION) || \
	(DWMAC_IP_IRQ_SW_PATCH_VERSION_C != DWMAC_IP_IRQ_SW_PATCH_VERSION))
	#error "Software Version Numbers of Dwmac_Ip_Irq.c and Dwmac_Ip_Irq.h are different"
#endif

/*******************************************************************************
 * Code
 ******************************************************************************/
#define ETH_START_SEC_CODE
#include "Eth_MemMap.h"


#if (FEATURE_DWMAC_NUM_INSTANCES > 0U)

#if FEATURE_DWMAC_UNIFIED_CH_IRQS
#if (((ETH_RX_IRQ_ENABLED == STD_ON) || (ETH_TX_IRQ_ENABLED == STD_ON)) && ((ETH_PHC_PPSOUT_IRQ_ENABLED) || (ETH_PHC_PPSIN_IRQ_ENABLED)))
/* Handle common interrupt */
ETH_ISR(DWMAC0_Common_IRQHandler)
{
	DWMAC0_Timestamp_IRQHandler();
	DWMAC0_CH_TX_IRQHandler();
	DWMAC0_CH_RX_IRQHandler();
}
#endif

#if ((ETH_PHC_PPSOUT_IRQ_ENABLED == STD_ON) || (ETH_PHC_PPSIN_IRQ_ENABLED == STD_ON))
ETH_ISR(DWMAC0_Timestamp_IRQHandler)
{
	DWMAC_TimestampIRQHandler(0U);
}
#endif

#if ((ETH_RX_IRQ_ENABLED == STD_ON) || (ETH_TX_IRQ_ENABLED == STD_ON))
/* Find Tx channel flag raised */
ETH_ISR(DWMAC0_CH_TX_IRQHandler)
{
	#if (FEATURE_DWMAC_NUM_CHANNELS > 4U)
	if ((IP_DWMAC_0->DMA_CH4_STATUS & DWMAC_DMA_CH4_STATUS_TI_MASK) != 0U)
	{
		DWMAC_TxIRQHandler(0U, 4U);
	}
	#endif
	#if (FEATURE_DWMAC_NUM_CHANNELS > 3U)
	if ((IP_DWMAC_0->DMA_CH3_STATUS & DWMAC_DMA_CH3_STATUS_TI_MASK) != 0U)
	{
		DWMAC_TxIRQHandler(0U, 3U);
	}
	#endif
	#if (FEATURE_DWMAC_NUM_CHANNELS > 2U)
	if ((IP_DWMAC_0->DMA_CH2_STATUS & DWMAC_DMA_CH2_STATUS_TI_MASK) != 0U)
	{
		DWMAC_TxIRQHandler(0U, 2U);
	}
	#endif
	#if (FEATURE_DWMAC_NUM_CHANNELS > 1U)
	if ((IP_DWMAC_0->DMA_CH1_STATUS & DWMAC_DMA_CH1_STATUS_TI_MASK) != 0U)
	{
		DWMAC_TxIRQHandler(0U, 1U);
	}
	#endif
	#if (FEATURE_DWMAC_NUM_CHANNELS > 0U)
	if ((IP_DWMAC_0->DMA_CH0_STATUS & DWMAC_DMA_CH0_STATUS_TI_MASK) != 0U)
	{
		DWMAC_TxIRQHandler(0U, 0U);
	}
	#endif
}

/* Find Rx channel flag raised */
ETH_ISR(DWMAC0_CH_RX_IRQHandler)
{
	#if (FEATURE_DWMAC_NUM_CHANNELS > 4U)
	if ((IP_DWMAC_0->DMA_CH4_STATUS & DWMAC_DMA_CH4_STATUS_RI_MASK) != 0U)
	{
		DWMAC_RxIRQHandler(0U, 4U);
	}
	#endif
	#if (FEATURE_DWMAC_NUM_CHANNELS > 3U)
	if ((IP_DWMAC_0->DMA_CH3_STATUS  & DWMAC_DMA_CH3_STATUS_RI_MASK) != 0U)
	{
		DWMAC_RxIRQHandler(0U, 3U);
	}
	#endif
	#if (FEATURE_DWMAC_NUM_CHANNELS > 2U)
	if ((IP_DWMAC_0->DMA_CH2_STATUS  & DWMAC_DMA_CH2_STATUS_RI_MASK) != 0U)
	{
		DWMAC_RxIRQHandler(0U, 2U);
	}
	#endif
	#if (FEATURE_DWMAC_NUM_CHANNELS > 1U)
	if ((IP_DWMAC_0->DMA_CH1_STATUS  & DWMAC_DMA_CH1_STATUS_RI_MASK) != 0U)
	{
		DWMAC_RxIRQHandler(0U, 1U);
	}
	#endif
	#if (FEATURE_DWMAC_NUM_CHANNELS > 0U)
	if ((IP_DWMAC_0->DMA_CH0_STATUS  & DWMAC_DMA_CH0_STATUS_RI_MASK) != 0U)
	{
		DWMAC_RxIRQHandler(0U, 0U);
	}
	#endif
}
#endif

#endif /* FEATURE_DWMAC_INDIVIDUAL_CH_IRQS */
#endif /* FEATURE_DWMAC_NUM_INSTANCES > 0U*/

#define ETH_STOP_SEC_CODE
#include "Eth_MemMap.h"


#ifdef __cplusplus
}
#endif
/** @} */

