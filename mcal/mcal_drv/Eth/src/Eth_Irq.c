//PRQA S 0292, 0380 EOF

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
*   @addtogroup ETH_DRIVER Ethernet Driver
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
#include "Eth.h"
#include "Eth_Internal.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ETH_IRQ_VENDOR_ID_C                      212
#define ETH_IRQ_MODULE_ID_C                      88
#define ETH_IRQ_AR_RELEASE_MAJOR_VERSION_C       4
#define ETH_IRQ_AR_RELEASE_MINOR_VERSION_C       4
#define ETH_IRQ_AR_RELEASE_REVISION_VERSION_C    0
#define ETH_IRQ_SW_MAJOR_VERSION_C               1
#define ETH_IRQ_SW_MINOR_VERSION_C               0
#define ETH_IRQ_SW_PATCH_VERSION_C               5

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Checks against Eth.h */
#if (ETH_IRQ_VENDOR_ID_C != ETH_VENDOR_ID)
	#error "Eth_Irq.c and Eth.h have different vendor ids"
#endif
#if ((ETH_IRQ_AR_RELEASE_MAJOR_VERSION_C    != ETH_AR_RELEASE_MAJOR_VERSION) || \
	(ETH_IRQ_AR_RELEASE_MINOR_VERSION_C    != ETH_AR_RELEASE_MINOR_VERSION) || \
	(ETH_IRQ_AR_RELEASE_REVISION_VERSION_C != ETH_AR_RELEASE_REVISION_VERSION))
	#error "AUTOSAR Version Numbers of Eth_Irq.c and Eth.h are different"
#endif
#if ((ETH_IRQ_SW_MAJOR_VERSION_C != ETH_SW_MAJOR_VERSION) || \
	(ETH_IRQ_SW_MINOR_VERSION_C != ETH_SW_MINOR_VERSION) || \
	(ETH_IRQ_SW_PATCH_VERSION_C != ETH_SW_PATCH_VERSION) \
	)
	#error "Software Version Numbers of Eth_Irq.c and Eth.h are different"
#endif

/* Checks against Eth_Internal.h */
#if (ETH_IRQ_VENDOR_ID_C != ETH_INTERNAL_VENDOR_ID)
	#error "Eth_Irq.c and Eth_Internal.h have different vendor ids"
#endif
#if ((ETH_IRQ_AR_RELEASE_MAJOR_VERSION_C    != ETH_INTERNAL_AR_RELEASE_MAJOR_VERSION) || \
	(ETH_IRQ_AR_RELEASE_MINOR_VERSION_C    != ETH_INTERNAL_AR_RELEASE_MINOR_VERSION) || \
	(ETH_IRQ_AR_RELEASE_REVISION_VERSION_C != ETH_INTERNAL_AR_RELEASE_REVISION_VERSION))
	#error "AUTOSAR Version Numbers of Eth_Irq.c and Eth_Internal.h are different"
#endif
#if ((ETH_IRQ_SW_MAJOR_VERSION_C != ETH_INTERNAL_SW_MAJOR_VERSION) || \
	(ETH_IRQ_SW_MINOR_VERSION_C != ETH_INTERNAL_SW_MINOR_VERSION) || \
	(ETH_IRQ_SW_PATCH_VERSION_C != ETH_INTERNAL_SW_PATCH_VERSION) \
	)
	#error "Software Version Numbers of Eth_Irq.c and Eth_Internal.h are different"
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
#define ETH_START_SEC_CODE
#include "Eth_MemMap.h"

#if (STD_ON == ETH_RX_IRQ_ENABLED)
void Eth_RxIrqCallback(const uint8 CtrlIdx, const uint8 DMAChannel);
void Eth_RxIrqCallback(const uint8 CtrlIdx, const uint8 DMAChannel)
{
	Eth_RxStatusType RxStatus = ETH_NOT_RECEIVED;
	/* Driver initialization and spurious IRQ verification is done at the IP level */

	do
	{
		/* Assume there's a 1:1 mapping between Rx Queues and Rx DMA Channels */
		Eth_Receive(CtrlIdx, DMAChannel, &RxStatus);
	} while (ETH_NOT_RECEIVED != RxStatus);

	/* Do we need a timeout mechanism here? */
}
#endif


#if (STD_ON == ETH_TX_IRQ_ENABLED)
void Eth_TxIrqCallback(const uint8 CtrlIdx, const uint8 DMAChannel);
void Eth_TxIrqCallback(const uint8 CtrlIdx, const uint8 DMAChannel)
{
	/* Driver initialization and spurious IRQ verification is done at the IP level */
	/* Assume there's a 1:1 mapping between Tx Queues and Tx DMA Channels */
	Eth_ReportTransmission(CtrlIdx, DMAChannel);
}
#endif


#define ETH_STOP_SEC_CODE
#include "Eth_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
