//PRQA S 3332 EOF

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

#ifndef DWMAC_IP_IRQ_H
#define DWMAC_IP_IRQ_H

/**
*   @file
*
*   @addtogroup DWMAC_DRIVER DWMAC Driver
*   @{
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
#include "Dwmac_Ip_Features.h"
#include "Mcal.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define DWMAC_IP_IRQ_VENDOR_ID                      212
#define DWMAC_IP_IRQ_AR_RELEASE_MAJOR_VERSION       4
#define DWMAC_IP_IRQ_AR_RELEASE_MINOR_VERSION       4
#define DWMAC_IP_IRQ_AR_RELEASE_REVISION_VERSION    0
#define DWMAC_IP_IRQ_SW_MAJOR_VERSION               1
#define DWMAC_IP_IRQ_SW_MINOR_VERSION               0
#define DWMAC_IP_IRQ_SW_PATCH_VERSION               5

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Checks against Dwmac_Ip_Features.h */
#if (DWMAC_IP_IRQ_VENDOR_ID != DWMAC_IP_FEATURES_VENDOR_ID)
	#error "Dwmac_Ip_Irq.h and Dwmac_Ip_Features.h have different vendor ids"
#endif
#if (( DWMAC_IP_IRQ_AR_RELEASE_MAJOR_VERSION    != DWMAC_IP_FEATURES_AR_RELEASE_MAJOR_VERSION) || \
	( DWMAC_IP_IRQ_AR_RELEASE_MINOR_VERSION    != DWMAC_IP_FEATURES_AR_RELEASE_MINOR_VERSION) || \
	( DWMAC_IP_IRQ_AR_RELEASE_REVISION_VERSION != DWMAC_IP_FEATURES_AR_RELEASE_REVISION_VERSION))
	#error "AUTOSAR Version Numbers of Dwmac_Ip_Irq.h and Dwmac_Ip_Features.h are different"
#endif
#if (( DWMAC_IP_IRQ_SW_MAJOR_VERSION != DWMAC_IP_FEATURES_SW_MAJOR_VERSION) || \
	( DWMAC_IP_IRQ_SW_MINOR_VERSION != DWMAC_IP_FEATURES_SW_MINOR_VERSION) || \
	( DWMAC_IP_IRQ_SW_PATCH_VERSION != DWMAC_IP_FEATURES_SW_PATCH_VERSION))
	#error "Software Version Numbers of Dwmac_Ip_Irq.h and Dwmac_Ip_Features.h are different"
#endif

/*******************************************************************************
 * API
 ******************************************************************************/
#define ETH_START_SEC_CODE
#include "Eth_MemMap.h"
#define ETH_ISR(IsrName)       ISR(IsrName)

#if (FEATURE_DWMAC_NUM_INSTANCES > 0U)
#if (((ETH_RX_IRQ_ENABLED == STD_ON) || (ETH_TX_IRQ_ENABLED == STD_ON)) && ((ETH_PHC_PPSOUT_IRQ_ENABLED == STD_ON) || (ETH_PHC_PPSIN_IRQ_ENABLED == STD_ON)))
ETH_ISR(DWMAC0_Common_IRQHandler);
#endif

#if ((ETH_PHC_PPSOUT_IRQ_ENABLED == STD_ON) || (ETH_PHC_PPSIN_IRQ_ENABLED == STD_ON))
ETH_ISR(DWMAC0_Timestamp_IRQHandler);
#endif

#if FEATURE_DWMAC_UNIFIED_CH_IRQS
#if ((ETH_RX_IRQ_ENABLED == STD_ON) || (ETH_TX_IRQ_ENABLED == STD_ON))
ETH_ISR(DWMAC0_CH_TX_IRQHandler);
ETH_ISR(DWMAC0_CH_RX_IRQHandler);
#endif
#endif /* FEATURE_DWMAC_INDIVIDUAL_CH_IRQS */

#endif /* FEATURE_DWMAC_NUM_INSTANCES > 0U*/

#define ETH_STOP_SEC_CODE
#include "Eth_MemMap.h"


#ifdef __cplusplus
}
#endif

/** @} */

#endif /* DWMAC_IP_IRQ_H */
