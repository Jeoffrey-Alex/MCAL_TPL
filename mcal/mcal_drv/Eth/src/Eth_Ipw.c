//PRQA S 0404, 0292, 0380, 1881, 2877 EOF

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
#include "Eth_Ipw.h"
#include "Dwmac_Ip.h"
#include "Reg_eSys_Common.h"
#include "StdRegMacros.h"
#include "Dwmac_Ip_Hw_Access.h"
#include "McalLib.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ETH_IPW_VENDOR_ID_C                      212
#define ETH_IPW_AR_RELEASE_MAJOR_VERSION_C       4
#define ETH_IPW_AR_RELEASE_MINOR_VERSION_C       4
#define ETH_IPW_AR_RELEASE_REVISION_VERSION_C    0
#define ETH_IPW_SW_MAJOR_VERSION_C               1
#define ETH_IPW_SW_MINOR_VERSION_C               0
#define ETH_IPW_SW_PATCH_VERSION_C               5

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Checks against Eth_Ipw.h */
#if (ETH_IPW_VENDOR_ID_C != ETH_IPW_VENDOR_ID)
	#error "Eth_Ipw.c and Eth_Ipw.h have different vendor ids"
#endif
#if ((ETH_IPW_AR_RELEASE_MAJOR_VERSION_C    != ETH_IPW_AR_RELEASE_MAJOR_VERSION) || \
	(ETH_IPW_AR_RELEASE_MINOR_VERSION_C    != ETH_IPW_AR_RELEASE_MINOR_VERSION) || \
	(ETH_IPW_AR_RELEASE_REVISION_VERSION_C != ETH_IPW_AR_RELEASE_REVISION_VERSION))
	#error "AUTOSAR Version Numbers of Eth_Ipw.c and Eth_Ipw.h are different"
#endif
#if ((ETH_IPW_SW_MAJOR_VERSION_C != ETH_IPW_SW_MAJOR_VERSION) || \
	(ETH_IPW_SW_MINOR_VERSION_C != ETH_IPW_SW_MINOR_VERSION) || \
	(ETH_IPW_SW_PATCH_VERSION_C != ETH_IPW_SW_PATCH_VERSION) \
	)
	#error "Software Version Numbers of Eth_Ipw.c and Eth_Ipw.h are different"
#endif

/* Checks against Dwmac_Ip.h */
#if (ETH_IPW_VENDOR_ID_C != DWMAC_IP_VENDOR_ID)
	#error "Eth_Ipw.c and Dwmac_Ip.h have different vendor ids"
#endif
#if ((ETH_IPW_AR_RELEASE_MAJOR_VERSION_C    != DWMAC_IP_AR_RELEASE_MAJOR_VERSION) || \
	(ETH_IPW_AR_RELEASE_MINOR_VERSION_C    != DWMAC_IP_AR_RELEASE_MINOR_VERSION) || \
	(ETH_IPW_AR_RELEASE_REVISION_VERSION_C != DWMAC_IP_AR_RELEASE_REVISION_VERSION))
	#error "AUTOSAR Version Numbers of Eth_Ipw.c and Dwmac_Ip.h are different"
#endif
#if ((ETH_IPW_SW_MAJOR_VERSION_C != DWMAC_IP_SW_MAJOR_VERSION) || \
	(ETH_IPW_SW_MINOR_VERSION_C != DWMAC_IP_SW_MINOR_VERSION) || \
	(ETH_IPW_SW_PATCH_VERSION_C != DWMAC_IP_SW_PATCH_VERSION) \
	)
	#error "Software Version Numbers of Eth_Ipw.c and Dwmac_Ip.h are different"
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
#define ETH_IPW_TIMEOUT_1MS_U32                 ((uint32)1U)
#define ETH_IPW_MAX_DEM_ERRORS_U32              ((uint32)ETH_NUMBER_OF_DEM_IDS)
#define ETH_IPW_DEM_ERROR_UNUSED_U32            ((uint32)0U)

#define ETH_IPW_STONS_U64(Seconds)           ((uint64)((uint64)(Seconds) * ((uint64)1000000000UL)))

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
#define ETH_START_SEC_VAR_NO_INIT_32
#include "Eth_MemMap.h"

#if (STD_ON == ETH_DEM_EVENT_DETECT)
	static uint32 Eth_Ipw_au32DemErrorCounters[ETH_MAX_CTRLIDX_SUPPORTED][ETH_IPW_MAX_DEM_ERRORS_U32];
#endif

static Eth_BufIdxType Eth_Ipw_axFirstTxBufferIdxInFifo[ETH_MAX_CTRLIDX_SUPPORTED][ETH_MAX_TXFIFO_SUPPORTED];

#define ETH_STOP_SEC_VAR_NO_INIT_32
#include "Eth_MemMap.h"


#define ETH_START_SEC_CONST_32
#include "Eth_MemMap.h"

#if (STD_ON == ETH_DEM_EVENT_DETECT)
	/* Map between Eth_DemErrorIdType and Dwmac_Ip_CounterType */
	static const Dwmac_Ip_CounterType Eth_Ipw_axDemErrIdToMmcCnt[ETH_IPW_MAX_DEM_ERRORS_U32] =
	{
		(Dwmac_Ip_CounterType)ETH_IPW_DEM_ERROR_UNUSED_U32,
		DWMAC_CTR_RX_FIFO_OVERFLOW_PACKETS,
		DWMAC_CTR_RX_CRC_ERROR_PACKETS,
		DWMAC_CTR_RX_UNDERSIZE_PACKETS_GOOD,
		DWMAC_CTR_RX_OVERSIZE_PACKETS_GOOD,
		DWMAC_CTR_RX_ALIGNMENT_ERROR_PACKETS,
		DWMAC_CTR_TX_SINGLE_COLLISION_GOOD_PACKETS,
		DWMAC_CTR_TX_MULTIPLE_COLLISION_GOOD_PACKETS,
		DWMAC_CTR_TX_LATE_COLLISION_PACKETS
	};
#endif

#define ETH_STOP_SEC_CONST_32
#include "Eth_MemMap.h"


#define ETH_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Eth_MemMap.h"

/* Eth_Receive is reentrant for different FIFOs so we need a pair of (Dwmac_Ip_BufferType, Dwmac_Ip_RxInfoType) for each FIFO */
static Dwmac_Ip_BufferType Eth_Ipw_axRxFrameBuffer[ETH_MAX_CTRLIDX_SUPPORTED][ETH_MAX_RXFIFO_SUPPORTED];
static Dwmac_Ip_RxInfoType Eth_Ipw_axRxFrameInfo[ETH_MAX_CTRLIDX_SUPPORTED][ETH_MAX_RXFIFO_SUPPORTED];

/* We cannot guarantee reentrancy in Eth_Transmit for different buffer indexes */
/* Make Eth_Transmit reentrant for different FIFOs so we need (Dwmac_Ip_TxInfoType) for each FIFO */
static Dwmac_Ip_TxInfoType Eth_Ipw_axTxFrameInfo[ETH_MAX_CTRLIDX_SUPPORTED][ETH_MAX_TXFIFO_SUPPORTED];

#define ETH_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Eth_MemMap.h"

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#define ETH_START_SEC_CODE
#include "Eth_MemMap.h"

#if (STD_ON == ETH_UPDATE_PHYS_ADDR_FILTER_API)
static inline boolean Eth_Ipw_Local_IsOpenFilterPattern(const uint8 *PhyAddr);
static inline boolean Eth_Ipw_Local_IsCloseFilterPattern(const uint8 *PhyAddr);
static inline boolean Eth_Ipw_Local_IsMulticastAddress(const uint8 *PhyAddr);
#endif
/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

#if (STD_ON == ETH_UPDATE_PHYS_ADDR_FILTER_API)
/* Check whether address filtering is totally open or not */
static inline boolean Eth_Ipw_Local_IsOpenFilterPattern(const uint8 *PhyAddr)
{
	return ((PhyAddr[0U] == 0xFFU) && (PhyAddr[1U] == 0xFFU) && (PhyAddr[2U] == 0xFFU) && (PhyAddr[3U] == 0xFFU) && (PhyAddr[4U] == 0xFFU) && (PhyAddr[5U] == 0xFFU));
}

/* Check whether address filtering is totally close or not */
static inline boolean Eth_Ipw_Local_IsCloseFilterPattern(const uint8 *PhyAddr)
{
	return ((PhyAddr[0U] == 0U) && (PhyAddr[1U] == 0U) && (PhyAddr[2U] == 0U) && (PhyAddr[3U] == 0U) && (PhyAddr[4U] == 0U) && (PhyAddr[5U] == 0U));
}

static inline boolean Eth_Ipw_Local_IsMulticastAddress(const uint8 *PhyAddr)
{
	/* Check if I/G bit is set (indicates a multicast address) */
	return (1U == (PhyAddr[0] & 1U));
}
#endif
/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

/*================================================================================================*/
/**
* @brief         Select Phy interface
*
* @param[in]     ModeSelect     Mode select.
*
* @return        void
*/
static void Eth_Ipw_SelectPhyInterface(Dwmac_Ip_MiiModeType ModeSelect)
{
	if(DWMAC_RGMII_MODE == ModeSelect) {
		*IP_DWMAC_GLB |= SRC_DWMAC_0_CTRL_STS_PHY_INTF_SEL(ModeSelect);
	} else {
		*IP_DWMAC_GLB &= ~SRC_DWMAC_0_CTRL_STS_PHY_INTF_SEL(DWMAC_RGMII_MODE);
	}
}

/**
* @brief         Set Dwmac clk & rst
*
* @param[in]     ClkCfg     Clk config.
* @param[in]     pCtrlConfig     ctrl config.
*
* @return        void
*/
static Dwmac_Ip_StatusType Eth_Ipw_ClkrstConfig(const Eth_ClockCfgType *ClkCfg, const struct sDwmac_Ip_ConfigType *pCtrlConfig)
{
	uint32 value = 0;
	uint32 pos = 0;
	Dwmac_Ip_StatusType state = DWMAC_STATUS_SUCCESS;

	/*dwmac rst release*/
	REG_WRITE32(WRAP_CK_RST_SW_RST_0_CLR_ADDR32(), SW_RST_0_SAFE_EMAC_SW_ARST_MASK_U32);

	/*dwmac aclk eb*/
	REG_WRITE32(WRAP_CK_RST_CLK_G_EB_0_SET_ADDR32(), CLK_G_EB_0_ACLK_SAFE_EMAC_EB_MASK_U32);

	/*dwamc ptp clk eb*/
#if STD_ON == ETH_GLOBAL_TIME_API
	REG_WRITE32(WRAP_CK_RST_CLK_M_EB_0_SET_ADDR32(), CLK_M_EB_0_SAFE_EMAC_PTP_EB_MASK_U32);
#endif

	if(DWMAC_RGMII_MODE == pCtrlConfig->MiiMode) {
		/*rgmii tx clk eb*/
		REG_WRITE32(WRAP_CK_RST_CLK_M_EB_0_SET_ADDR32(), CLK_M_EB_0_SAFE_RGMII_TX_EB_MASK_U32);

		/*select rgmii mac speed*/
		pos = SAFE_DWMAC_RGMII_TX_SEL_SHIFT;
		switch (pCtrlConfig->Speed) {
			case DWMAC_SPEED_10M:
				value |= (0x0UL << pos);
				break;
			case DWMAC_SPEED_100M:
				value |= (0x1UL << pos);
				break;
			case DWMAC_SPEED_1G:
				value |= (0x2UL << pos);
				break;
			default:
				state = DWMAC_STATUS_UNSUPPORTED;
				break;
		}

		if(DWMAC_STATUS_UNSUPPORTED == state) {
			return (Dwmac_Ip_StatusType)E_NOT_OK;
		}
		REG_WRITE32(WRAP_CK_RST_CLK_MUX_0_SET_ADDR32(), value);
	} else if (DWMAC_RMII_MODE == pCtrlConfig->MiiMode) {
		/*rmii rx clk eb*/
		REG_WRITE32(WRAP_CK_RST_CLK_SAFE_EMAC_RMII_RX_EB_SET_ADDR32(), CLK_SAFE_EMAC_RMII_RX_EB_MASK_U32);

#if STD_ON == FEATURE_DWMAC_RMII_REF_CLK_OUTPUT
		/*rmii ref clk dir, MAC->PHY*/
		REG_WRITE32(WRAP_CK_RST_CLK_M_EB_0_SET_ADDR32(), CLK_M_EB_0_SAFE_RMII_PHY_EB_MASK_U32);
		/*Enable rmii clk loopback*/
		REG_WRITE32(SAFE_RMII_REF_CLK_CTRL, TXCLK_LPBK_RXCLK_EN);
#else
		/*rmii ref clk dir, default PHY->MAC*/
		REG_WRITE32(WRAP_CK_RST_CLK_M_EB_0_CLR_ADDR32(), CLK_M_EB_0_SAFE_RMII_PHY_EB_MASK_U32);
#endif

		/*select rmii mac speed*/
		pos = SAFE_DWMAC_RMII_RX_DIVN;
		switch (pCtrlConfig->Speed) {
			case DWMAC_SPEED_10M:
				value |= (10UL << pos);
				break;
			case DWMAC_SPEED_100M:
				value |= (0x1UL << pos);
				break;
			default:
				state = DWMAC_STATUS_UNSUPPORTED;
				break;
		}

		if(DWMAC_STATUS_UNSUPPORTED == state) {
			return (Dwmac_Ip_StatusType)E_NOT_OK;
		}
		REG_WRITE32(WRAP_CK_RST_CLK_SAFE_EMAC_RMII_RX_DIV_SET_ADDR32(), value | CLK_SAFE_EMAC_RMII_RX_DIV_UPDATE_MASK_U32);
	} else {
		return (Dwmac_Ip_StatusType)E_NOT_OK;
	}

	return (Dwmac_Ip_StatusType)E_OK;
}

#if (STD_ON == FEATURE_DWMAC_RGMII_DELAY_AUTO)
/**
 * @brief Performs RGMII RX/TX delay training for Ethernet hardware.
 *
 * This function configures and trains the RGMII RX and TX delay lines to ensure
 * proper timing alignment for Ethernet communication. It involves resetting and
 * configuring DLL (Delay Locked Loop) components, waiting for lock signals, and
 * applying calculated delay values.
 *
 * @return Dwmac_Ip_StatusType
 *         - DWMAC_STATUS_SUCCESS: Training completed successfully.
 *         - DWMAC_STATUS_TIMEOUT: Training failed due to timeout.
 *
 * @warning Ensure that the hardware registers and macros used in this function
 *          are properly defined and accessible in the target environment.
 */
static Dwmac_Ip_StatusType Eth_Rgmii_Rx_Tx_Dly_Training(void)
{
	uint32 val = 0, dll_lock_value = 0;
	uint32 TimeoutTicks;
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_TIMEOUT;

	/*Open rgmii tx clk, for auto dll, must work on 250M*/
	REG_WRITE32(WRAP_CK_RST_CLK_MUX_0_SET_ADDR32(), (0x2UL << SAFE_DWMAC_RGMII_TX_SEL_SHIFT));

	/* Turn off dll_rx_clk_eb, Turn off rgmii2pad_tx_clk_eb */
	val = REG_READ32(SAFE_GLB_EMAC);
	val	&= (uint32)(~(BIT(DLL_RX_CLK_EB) | BIT(RGMII2PAD_TX_CLK_EB)));
	REG_WRITE32(SAFE_GLB_EMAC, val);

	/* Select rgmii2pad_txclk_sel, pad2rgmii_rxclk_sel */
	val = REG_READ32(SAFE_GLB_DLL_PHASE_DLY);
	val	|= (uint32)(BIT(PAD2RGMII_RXCLK_SEL) | BIT(RGMII2PAD_TXCLK_SEL));
	REG_WRITE32(SAFE_GLB_DLL_PHASE_DLY, val);

	/* Reset dll_rst */
	val = REG_READ32(SAFE_GLB_DLL_MASTER_CTRL);
	val	|= (uint32)(BIT(DLL_RST));
	REG_WRITE32(SAFE_GLB_DLL_MASTER_CTRL, val);

	Mcal_DelayUs(20U);

	/* Release reset */
	val = REG_READ32(SAFE_GLB_DLL_MASTER_CTRL);
	val	&= (uint32)(~BIT(DLL_RST));
	REG_WRITE32(SAFE_GLB_DLL_MASTER_CTRL, val);

	/* Wait for dll lock done, return error if timeout */
	TimeoutTicks = DWMAC_TIMEOUT_VALUE_US;
	while(1) {
		val = REG_READ32(SAFE_GLB_DLL_OBS);
		if ((val & (uint32)(BIT(DLL_OBS_LOCK_DONE))) != 0x2U)
		{
			Status = DWMAC_STATUS_SUCCESS;
			break;
		}
		if (TimeoutTicks-- == 0U) {
			break;
		}
		Mcal_DelayUs(100);
	}

	if (Status == DWMAC_STATUS_SUCCESS) {
		/* Get dll lock value */
		val = REG_READ32(SAFE_GLB_DLL_OBS);

		/* Determine whether the lock is for a full cycle or a half cycle.
		If it is a full cycle, divide by 4; if it is a half cycle, divide by 2.*/
		if((val & (uint32)(BIT(DLL_OBS_HALF_LOCK_MODE))) == 0x4U) {
			dll_lock_value = ((val & DLL_OBS_LOCK_VALUE_MASK) >> DLL_OBS_LOCK_VALUE) / 2U;
		} else {
			dll_lock_value = ((val & DLL_OBS_LOCK_VALUE_MASK) >> DLL_OBS_LOCK_VALUE) / 4U;
		}

		/* Turn off rgmii_tx_clk_eb */
		REG_WRITE32(WRAP_CK_RST_CLK_M_EB_0_CLR_ADDR32(), CLK_M_EB_0_SAFE_RGMII_TX_EB_MASK_U32);

		/* Turn off pad2rgmii_rx_clk_eb */
		val = REG_READ32(SAFE_GLB_EMAC);
		val	&= (uint32)(~BIT(PAD2RGMII_RX_CLK_EB));
		REG_WRITE32(SAFE_GLB_EMAC, val);

		/*Into bypass mode after get dll_lock value*/
		val = REG_READ32(SAFE_GLB_DLL_MASTER_CTRL);
		val	|= (uint32)(BIT(DLL_BYPASS_MODE));
		REG_WRITE32(SAFE_GLB_DLL_MASTER_CTRL, val);

		/* Write dll lock value */
		val = REG_READ32(SAFE_GLB_DLL_SLAVE_CTRL);
		val	= (dll_lock_value | (dll_lock_value << RXCLK_DLL_PHASE_DLY_SEL));
		REG_WRITE32(SAFE_GLB_DLL_SLAVE_CTRL, val);

		/* Wait for dll lock done, return error if timeout */
		TimeoutTicks = DWMAC_TIMEOUT_VALUE_US;
		Status = DWMAC_STATUS_TIMEOUT;
		while(1) {
			val = REG_READ32(SAFE_GLB_DLL_OBS);
			if ((val & (uint32)(BIT(DLL_OBS_LOCK_DONE))) != 0x2U)
			{
				Status = DWMAC_STATUS_SUCCESS;
				break;
			}
			if (TimeoutTicks-- == 0U) {
				break;
			}
			Mcal_DelayUs(100);
		}

		if (Status == DWMAC_STATUS_SUCCESS) {
			/* Resync DLL rgmii txclk */
			val = REG_READ32(SAFE_GLB_DLL_MASTER_CTRL);
			val	|= (uint32)(BIT(RESYNC_DLL_RGMII_TXCLK) | BIT(RESYNC_DLL_RGMII_RXCLK));
			REG_WRITE32(SAFE_GLB_DLL_MASTER_CTRL, val);

			/* Turn on pad2rgmii_rx_clk_eb again */
			val = REG_READ32(SAFE_GLB_EMAC);
			val	|= (uint32) BIT(PAD2RGMII_RX_CLK_EB);
			REG_WRITE32(SAFE_GLB_EMAC, val);

			/* Re-enable rgmii_tx_clk_eb */
			REG_WRITE32(WRAP_CK_RST_CLK_M_EB_0_SET_ADDR32(), CLK_M_EB_0_SAFE_RGMII_TX_EB_MASK_U32);

			/* Re-enable dll_rx_clk_eb, rgmii2pad_tx_clk_eb */
			val = REG_READ32(SAFE_GLB_EMAC);
			val	|= (uint32)(BIT(DLL_RX_CLK_EB) | BIT(RGMII2PAD_TX_CLK_EB));
			REG_WRITE32(SAFE_GLB_EMAC, val);
		}
	}

	return Status;
}
#endif

/*================================================================================================*/
/**
* @brief         Reads a frame from the given FIFO of the given controller
*
* @param[in]     CtrlIdx       Index of the controller
* @param[in]     FifoIdx       Index of the FIFO from which the frame should be read
* @param[out]    FrameData   Pointer to the frame data
* @param[out]    FrameLength Pointer to the length of the frame
* @param[out]    FrameHasError Pointer to flag signaling if the frame is erroneous
*
* @return        Eth_RxStatusType
* @retval        ETH_NOT_RECEIVED No frame received
* @retval        ETH_RECEIVED     Frame received, no more frames available
* @retval        ETH_RECEIVED_MORE_DATA_AVAILABLE Frame received, more frames are available
*/
Eth_RxStatusType Eth_Ipw_ReceiveFrame ( \
										   const uint8 CtrlIdx, \
										   const uint8 FifoIdx, \
										   uint8 **FrameData, \
										   uint16 *FrameLength, \
										   boolean *FrameHasError
									  )
{
	Eth_RxStatusType RxStatus = ETH_NOT_RECEIVED;

	if (DWMAC_STATUS_RX_QUEUE_EMPTY != Dwmac_Ip_ReadFrame(CtrlIdx, FifoIdx, &Eth_Ipw_axRxFrameBuffer[CtrlIdx][FifoIdx], &Eth_Ipw_axRxFrameInfo[CtrlIdx][FifoIdx]))
	{
		*FrameData   = Eth_Ipw_axRxFrameBuffer[CtrlIdx][FifoIdx].Data;
		*FrameLength = Eth_Ipw_axRxFrameInfo[CtrlIdx][FifoIdx].PktLen;
		*FrameHasError = ((0U != Eth_Ipw_axRxFrameInfo[CtrlIdx][FifoIdx].ErrMask)? ((boolean)TRUE) : ((boolean)FALSE));

		RxStatus = ETH_RECEIVED;

		if ((boolean)TRUE == Dwmac_Ip_IsFrameAvailable(CtrlIdx, FifoIdx))
		{
			RxStatus = ETH_RECEIVED_MORE_DATA_AVAILABLE;
		}
	}

	return RxStatus;
}

/*================================================================================================*/
/**
* @brief         Releases the resources locked by the previous call to function Eth_Ipw_ReceiveFrame
*
* @param[in]     CtrlIdx      Index of the controller
* @param[in]     FifoIdx      Index of the FIFO from which the frame was read
*
* @return        void
*/
void Eth_Ipw_ReleaseResources ( \
								const uint8 CtrlIdx, \
								const uint8 FifoIdx  \
							  )
{
	Dwmac_Ip_ProvideRxBuff(CtrlIdx, FifoIdx, &Eth_Ipw_axRxFrameBuffer[CtrlIdx][FifoIdx]);

	/* Mark the buffer as released */
	Eth_Ipw_axRxFrameBuffer[CtrlIdx][FifoIdx].Data = NULL_PTR;
}

#if STD_ON == ETH_GET_RXSTATS_API
/*================================================================================================*/
/**
* @brief         Return the list of Receive Statistics.
* @param[in]     CtrlIdx Index of controller within the context of the Ethernet Driver.
* @param[out]    RxStats List of values according to IETF RFC 2819.
* @details       RxStats List of values according to IETF RFC 2819, where the maximal possible value shall
*                denote an invalid value.
*                e.g. if this counter is not available.
*/
Std_ReturnType Eth_Ipw_GetRxStats ( \
					   uint8 CtrlIdx, \
					   Eth_RxStatsType *RxStatsPtr \
								  )
{
	/* Maximal possible value shall denote an invalid value (e.g. counter not available) */
	/* Warning: All this fumbling on the call stack might have a negative impact on performance.
	 *          Execution times shall be measured and compared. */

	RxStatsPtr->RxStatsDropEvents           = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_FIFO_OVERFLOW_PACKETS);
	RxStatsPtr->RxStatsOctets               = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_OCTET_COUNT_GOOD_BAD);
	RxStatsPtr->RxStatsPkts                 = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_PACKETS_COUNT_GOOD_BAD);
	RxStatsPtr->RxStatsBroadcastPkts        = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_BROADCAST_PACKETS_GOOD);
	RxStatsPtr->RxStatsMulticastPkts        = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_MULTICAST_PACKETS_GOOD);
	RxStatsPtr->RxStatsCrcAlignErrors       = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_CRC_ERROR_PACKETS);
	RxStatsPtr->RxStatsCrcAlignErrors      += Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_ALIGNMENT_ERROR_PACKETS);
	RxStatsPtr->RxStatsUndersizePkts        = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_UNDERSIZE_PACKETS_GOOD);
	RxStatsPtr->RxStatsOversizePkts         = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_OVERSIZE_PACKETS_GOOD);
	RxStatsPtr->RxStatsFragments            = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_RUNT_ERROR_PACKETS);
	RxStatsPtr->RxStatsJabbers              = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_JABBER_ERROR_PACKETS);
	RxStatsPtr->RxStatsCollisions           = 0xFFFFFFFFU;
	RxStatsPtr->RxStatsPkts64Octets         = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_64OCTETS_PACKETS_GOOD_BAD);
	RxStatsPtr->RxStatsPkts65to127Octets    = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_65TO127OCTETS_PACKETS_GOOD_BAD);
	RxStatsPtr->RxStatsPkts128to255Octets   = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_128TO255OCTETS_PACKETS_GOOD_BAD);
	RxStatsPtr->RxStatsPkts256to511Octets   = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_256TO511OCTETS_PACKETS_GOOD_BAD);
	RxStatsPtr->RxStatsPkts512to1023Octets  = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_512TO1023OCTETS_PACKETS_GOOD_BAD);
	RxStatsPtr->RxStatsPkts1024to1518Octets = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_1024TOMAXOCTETS_PACKETS_GOOD_BAD);
	RxStatsPtr->RxUnicastFrames             = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_UNICAST_PACKETS_GOOD);

	return (Std_ReturnType)E_OK;
}
#endif

#if STD_ON == ETH_GET_TXSTATS_API
/*================================================================================================*/
/**
* @brief         Return the list of Transmission Statistics.
* @param[in]     CtrlIdx Index of controller within the context of the Ethernet Driver.
* @param[out]     TxStats List of the controller within the context of the Ethernet Driver.
* @details       Return the list of Transmission Sratistics out of IETF RFC1213
*                defined with Eth_TxStatsType, where the maximal possible value shall
*                denote an invalid value.
*                e.g. this counter is not available..
*/
Std_ReturnType Eth_Ipw_GetTxStats ( \
					   uint8 CtrlIdx, \
					   Eth_TxStatsType * TxStatsPtr \
								  )
{
	/* Maximal possible value shall denote an invalid value (e.g. counter not available) */
	/* Warning: All this fumbling on the call stack might have a negative impact on performance.
	 *          Execution times shall be measured and compared. */

	TxStatsPtr->TxNumberOfOctets  = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_OCTET_COUNT_GOOD_BAD);
	TxStatsPtr->TxNUcastPkts      = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_MULTICAST_PACKETS_GOOD_BAD);
	TxStatsPtr->TxNUcastPkts     += Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_BROADCAST_PACKETS_GOOD_BAD);
	TxStatsPtr->TxUniCastPkts     = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_UNICAST_PACKETS_GOOD_BAD);

	return (Std_ReturnType)E_OK;
}
#endif

#if STD_ON == ETH_GET_TXERROR_COUNTER_API
/*================================================================================================*/
/**
* @brief         Return the list of Transmission Statistics.
* @param[in]     CtrlIdx Index of controller within the context of the Ethernet Driver.
* @param[out]    Eth_TxErrorCounterValuesType List of values to read statistic error values for transmiision.
* @details       Return the list of Transmission Error Counters out of IETF RFC1213 and RFC1643
*                defined with Eth_TxErrorCounterValuesType, where the maximal possible value shall
*                denote an invalid value.
*                e.g. this counter is not available..
*/
Std_ReturnType Eth_Ipw_GetTxErrorCounterValues ( \
					   uint8 CtrlIdx, \
					   Eth_TxErrorCounterValuesType *TxErrorCounterValuesPtr \
											   )
{
	/* Maximal possible value shall denote an invalid value (e.g. counter not available) */
	/* Warning: All this fumbling on the call stack might have a negative impact on performance.
	 *          Execution times shall be measured and compared. */

	TxErrorCounterValuesPtr->TxDroppedNoErrorPkts = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_UNDERFLOW_ERROR_PACKETS);
	TxErrorCounterValuesPtr->TxDroppedErrorPkts   = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_PACKET_COUNT_GOOD_BAD);
	TxErrorCounterValuesPtr->TxDroppedErrorPkts  -= Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_PACKET_COUNT_GOOD);
	TxErrorCounterValuesPtr->TxDeferredTrans      = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_DEFERRED_PACKETS);
	TxErrorCounterValuesPtr->TxSingleCollision    = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_SINGLE_COLLISION_GOOD_PACKETS);
	TxErrorCounterValuesPtr->TxMultipleCollision  = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_MULTIPLE_COLLISION_GOOD_PACKETS);
	TxErrorCounterValuesPtr->TxLateCollision      = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_LATE_COLLISION_PACKETS);
	TxErrorCounterValuesPtr->TxExcessiveCollison  = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_EXCESSIVE_COLLISION_PACKETS);

	return (Std_ReturnType)E_OK;
}
#endif

#if STD_ON == ETH_GLOBAL_TIME_API
/*================================================================================================*/
/**
* @brief        Allows the Time Master to adjust the global ETH Reference clock in HW.
* @details      We can use this method to set a global time base on ETH in general or to
*               synchronize the global ETH time base with another time base, e.g. FlexRay.
* @param[in]    CtrlIdx Index of the TM controller which time shall be adjusted.
* @param[in]    ClkCfg Clock for timestamp
* @param[in]    timeStampPtr Pointer to new time stamp.
*/
void Eth_Ipw_SetGlobalTime ( \
					  uint8 CtrlIdx, \
					  const Eth_ClockCfgType *ClkCfg, \
					  const Eth_TimeStampType * TimeStampPtr \
						)
{
	Dwmac_Ip_SysTimeConfigType SysTimeConfig = {0U, 0U, NULL_PTR};
	Dwmac_Ip_TimestampType SysTime;
	uint32 Tic_Cntr;

	Tic_Cntr = (ClkCfg->ModuleClock / 1000000U) - 1U;
	SysTimeConfig.SubSecondInc      = (uint8)(ClkCfg->TimeStampClockPeriodPs / 1000U);
	SysTimeConfig.SubNanoSecondsInc = (uint8)(((ClkCfg->TimeStampClockPeriodPs - ((uint32)SysTimeConfig.SubSecondInc * 1000U)) * 256U) / 1000U);

	SysTime.nanoseconds = TimeStampPtr->nanoseconds;
	SysTime.seconds = TimeStampPtr->seconds;
	SysTime.secondsHi = TimeStampPtr->secondsHi;

	SysTimeConfig.InitialTimestamp  = &SysTime;
	Dwmac_Ip_InitSysTime(Tic_Cntr, CtrlIdx, &SysTimeConfig);
}

Std_ReturnType Eth_Ipw_SetCorrectionTime ( \
						uint8 CtrlIdx, \
						const Eth_ClockCfgType *ClkCfg, \
						const Eth_TimeIntDiffType *TimeOffsetPtr, \
						const Eth_RateRatioType* RateRatioPtr \
						)
{
	/* Function could be used only for rate ratio correction.
	* To ensure that system time correction is not required beforehand,
	* this status must be initialzied to GMAC_STATUS_SUCCESS */
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_SUCCESS;
	uint64 RemoteTime;
	uint64 LocalTime;
	float64 AddendTime;
	float64 AddendTimeUpdate;

	if ((TimeOffsetPtr->diff.seconds != 0U) || (TimeOffsetPtr->diff.nanoseconds != 0U))
	{
		Status = Dwmac_Ip_SetSysTimeCorr(CtrlIdx, ((TimeOffsetPtr->sign == (boolean)TRUE) ? (Dwmac_Ip_SysTimeCorrOffsetType)DWMAC_SYS_TIME_CORR_POSITIVE : (Dwmac_Ip_SysTimeCorrOffsetType)DWMAC_SYS_TIME_CORR_NEGATIVE), TimeOffsetPtr->diff.seconds, TimeOffsetPtr->diff.nanoseconds);
	}

	if (DWMAC_STATUS_SUCCESS == Status)
	{
		RemoteTime = ETH_IPW_STONS_U64(
							(((uint64)RateRatioPtr->OriginTimeStampDelta.diff.secondsHi) << 32U) +
							((uint64)RateRatioPtr->OriginTimeStampDelta.diff.seconds)
						) + (uint64)RateRatioPtr->OriginTimeStampDelta.diff.nanoseconds;

		LocalTime  = ETH_IPW_STONS_U64(
							(((uint64)RateRatioPtr->IngressTimeStampDelta.diff.secondsHi) << 32U) +
							((uint64)RateRatioPtr->IngressTimeStampDelta.diff.seconds)
						) + (uint64)RateRatioPtr->IngressTimeStampDelta.diff.nanoseconds;

		if (RemoteTime != 0U)
		{
			AddendTime = ((float64)ClkCfg->TimeStampReqClockPeriodNs) / ((float64)(((float64)ClkCfg->TimeStampClockPeriodPs) / ((float64)1000U)));
			AddendTimeUpdate = (((float64)LocalTime) / ((float64)RemoteTime)) * AddendTime;
			Status = Dwmac_Ip_SetRateRatioCorr(CtrlIdx, AddendTimeUpdate);
		}
	}

	return ((DWMAC_STATUS_SUCCESS == Status)? ((Std_ReturnType)E_OK) : ((Std_ReturnType)E_NOT_OK));
}

/*================================================================================================*/
/**
* @brief        Get values of timer at this time.
* @details      Returns a time value out of the HW registers according to the capability of the HW.
*               Is the HW resolution is lower than the Eth_TimeStampType resolution resp.
*               Range, than an the remaining bits will be filled with 0.
* @param[in]    CtrlIdx Index of controller to be update the filter
* @param[out]   TimeQualPtr Quality of HW time stamp, e.g. based on current drift.
* @param[out]   TimeStampPtr current time stamp.
*/
Std_ReturnType Eth_Ipw_GetCurrentTime    ( \
					  uint8 CtrlIdx, \
					  Eth_TimeStampQualType *TimeQualPtr, \
					  Eth_TimeStampType *TimeStampPtr \
							   )
{
	Dwmac_Ip_TimestampType TimeStamp;

	Dwmac_Ip_GetSysTime(CtrlIdx, &TimeStamp);

	TimeStampPtr->nanoseconds = TimeStamp.nanoseconds;
	TimeStampPtr->seconds = TimeStamp.seconds;
	TimeStampPtr->secondsHi = TimeStamp.secondsHi;

	*TimeQualPtr = ETH_VALID;

	return (Std_ReturnType)E_OK;
}

/*================================================================================================*/
/**
* @brief        Enable egress time stamping on a trsnsmission message.
* @details      Activates egress time stamping on a dedicated message object.
*               Some HW does store once the egress time stamp merker and some HW needs it always before transmission.
*               There will be no "disable" functionality, due to the fact, that the message type is always "time stamped" by network design.
* @param[in]    CtrlIdx Index of controller to be update the filter
* @param[in]    BufIdx Index of the message buffer, where Application expects egress time stamping.
*/
void Eth_Ipw_EnableEgressTimeStamp   ( \
								uint8 CtrlIdx, \
								Eth_BufIdxType BufIdx \
									 )
{
	/* Prevent misra, compiler warnings */
	(void)CtrlIdx;
	(void)BufIdx;
}

/*================================================================================================*/
/**
* @brief        Get values of timer at the time transmit a message.
* @details      Reads back the egress time stamp on a dedicated message object.
*               It must be called within the TxConfirmation() function.
* @param[in]    CtrlIdx Index of controller to be update the filter
* @param[out]   TimeQual Quality of HW time stamp, e.g. based on current drift.
* @param[out]   TimeStamp current time stamp.
*/
void Eth_Ipw_GetEgressTimeStamp  ( \
									const uint8 CtrlIdx, \
									const uint8 FifoIdx, \
									Eth_TimeStampQualType *TimeQual, \
									Eth_TimeStampType *TimeStamp \
								 )
{
	if ((0U == Eth_Ipw_axTxFrameInfo[CtrlIdx][FifoIdx].Timestamp.seconds) &&
		(0U == Eth_Ipw_axTxFrameInfo[CtrlIdx][FifoIdx].Timestamp.nanoseconds))
	{
		*TimeQual= ETH_INVALID;
	}
	else
	{
		TimeStamp->nanoseconds = Eth_Ipw_axTxFrameInfo[CtrlIdx][FifoIdx].Timestamp.nanoseconds;
		TimeStamp->seconds     = Eth_Ipw_axTxFrameInfo[CtrlIdx][FifoIdx].Timestamp.seconds;
		TimeStamp->secondsHi   = Eth_Ipw_axTxFrameInfo[CtrlIdx][FifoIdx].Timestamp.secondsHi;

		*TimeQual = ETH_VALID;
	}
}

/*================================================================================================*/
/**
* @brief        Get values of timer at the time receive a message.
* @details      Reads back the ingress time stamp on a dedicated message object.
*               It must be called within the RxIndication() function.
* @param[in]    CtrlIdx Index of controller to be update the filter
* @param[out]   TimeQualPtr Quality of HW time stamp, e.g. based on current drift.
* @param[out]   TimeStampPtr current time stamp.
*/
void Eth_Ipw_GetIngressTimeStamp ( \
									const uint8 CtrlIdx, \
									const uint8 FifoIdx, \
									const uint8 *FrameData, \
									Eth_TimeStampQualType *TimeQual, \
									Eth_TimeStampType *TimeStamp \
								 )
{
	if (FrameData == Eth_Ipw_axRxFrameBuffer[CtrlIdx][FifoIdx].Data)
	{
		if ((0U == Eth_Ipw_axRxFrameInfo[CtrlIdx][FifoIdx].Timestamp.seconds) &&
			(0U == Eth_Ipw_axRxFrameInfo[CtrlIdx][FifoIdx].Timestamp.nanoseconds))
		{
			*TimeQual = ETH_INVALID;
		}
		else
		{
			TimeStamp->nanoseconds = Eth_Ipw_axRxFrameInfo[CtrlIdx][FifoIdx].Timestamp.nanoseconds;
			TimeStamp->seconds     = Eth_Ipw_axRxFrameInfo[CtrlIdx][FifoIdx].Timestamp.seconds;
			TimeStamp->secondsHi   = Eth_Ipw_axRxFrameInfo[CtrlIdx][FifoIdx].Timestamp.secondsHi;

			*TimeQual = ETH_VALID;
		}
	}
}
#endif

#if (STD_ON == ETH_DEM_EVENT_DETECT)
/*================================================================================================*/
/**
* @brief        Get errors and lost frames.
* @details      This function is only called by "Eth_MainFunction"
*/
boolean Eth_Ipw_ErrorDetected( \
							const uint8 CtrlIdx, \
							const Eth_DemErrorIdType DemErrorId \
							 )
{
	uint32 OldValue;
	Dwmac_Ip_CounterType MmcCounter;

	OldValue = Eth_Ipw_au32DemErrorCounters[CtrlIdx][(uint32)DemErrorId];
	MmcCounter  = Eth_Ipw_axDemErrIdToMmcCnt[(uint32)DemErrorId];
	Eth_Ipw_au32DemErrorCounters[CtrlIdx][(uint32)DemErrorId] = Dwmac_Ip_GetCounter(CtrlIdx, MmcCounter);

	return ((Eth_Ipw_au32DemErrorCounters[CtrlIdx][(uint32)DemErrorId] > OldValue)? ((boolean)TRUE) : ((boolean)FALSE));
}
#endif

/*================================================================================================*/
/**
* @brief         Checks the access to the controller
* @details       Function is intended to be used only after the Ethernet
*                controller reset. It checks the reset value of one register
*                and checks whether it agrees with the datasheet value.
*                Controller is claimed as accessible if the value agrees.
* @param[in]     CtrlIdx Index of controller which will be checked the access
* @return        Controller accessibility
* @retval        TRUE Controller is accessible, value in register agrees.
* @retval        FALSE Controller access failed, different value read.
*/
boolean Eth_Ipw_CheckAccessToController(const uint8 CtrlIdx)
{
	/* This check only makes sense for Ethernet controllers that are not accessed directly
	 * through a bus interface (e.g. AXI/AHB/APB), but through a communication interface
	 * (e.g. SPI) */

	/* Check whether dwmac0 is enabled */
	if(DWMAC0_AVAILABLE != 0U) {
		return (boolean)FALSE;
	}

	(void)CtrlIdx;

	return (boolean)TRUE;
}
/*================================================================================================*/
/**
* @brief         Control frame transmitted in a duration time.
* @details       Function will initialize duration time with open or close to enable
*                frame can be transmitted or not in that duration time.
* @param[in]     CtrlIdx Index of controller which will be checked the access
* @param[in]     IpwCtrlCfg parameters of controller will be used.
* @return        Std_ReturnType
*/
Std_ReturnType Eth_Ipw_TxTimeAwareShaperInit ( \
									uint8 CtrlIdx, \
									const Eth_Ipw_CtrlConfigType *IpwCtrlCfg \
									)
{
	return ((DWMAC_STATUS_SUCCESS == Dwmac_Ip_TxTimeAwareShaperInit(CtrlIdx, IpwCtrlCfg->Eth_Ipw_pDwmacCtrlConfig))? ((Std_ReturnType)E_OK) : ((Std_ReturnType)E_NOT_OK));
}

/*================================================================================================*/
/**
* @brief         Configures the controller
* @details       Function
*                -# enables/disables Received frame interrupts
*                -# enables/disables Transmitted frame interrupts
*                -# clears MAC addresses hash tables
*                -# configures the controller MAC address
*                -# configures the MII
*                -# configures RCR and TCR registers
*                -# configures the maximal received frame length
*                -# configures all other registers including unused ones
*                   to prevent corrupted values staying there forever
* @param[in]     CtrlIdx Index of controller which will be configured
*/
Std_ReturnType Eth_Ipw_ConfigureController  ( \
									const uint8 CtrlIdx, \
									const Eth_Ipw_CtrlConfigType *IpwCtrlCfg, \
									const Eth_ClockCfgType *ClkCfg \
										 )
{
	uint32 Counter;
#if (STD_ON == ETH_GLOBAL_TIME_API)
	uint32 Tic_Cntr;
#endif
	Std_ReturnType FunctionSuccess;
#if (STD_ON == ETH_GLOBAL_TIME_API)
	Dwmac_Ip_TimestampType InitialTimestamp  = {0U, 0U, 0U};
	Dwmac_Ip_SysTimeConfigType SysTimeConfig = {0U, 0U, NULL_PTR};
#endif

#if (STD_ON == ETH_DEM_EVENT_DETECT)
	for (Counter = 0U; Counter < ETH_IPW_MAX_DEM_ERRORS_U32; ++Counter)
	{
		Eth_Ipw_au32DemErrorCounters[CtrlIdx][Counter] = 0U;
	}
#endif

	for (Counter = 0U; Counter < ETH_MAX_RXFIFO_SUPPORTED; ++Counter)
	{
		Eth_Ipw_axRxFrameBuffer[CtrlIdx][Counter].Data = NULL_PTR;
	}

	Eth_Ipw_axFirstTxBufferIdxInFifo[CtrlIdx][0U] = 0U;
#if (ETH_MAX_TXFIFO_SUPPORTED > 1U)
	for (Counter = 1U; Counter < IpwCtrlCfg->Eth_Ipw_pDwmacCtrlConfig->Dwmac_pCtrlConfig->TxRingCount; ++Counter)
	{
		Eth_Ipw_axFirstTxBufferIdxInFifo[CtrlIdx][Counter] = Eth_Ipw_axFirstTxBufferIdxInFifo[CtrlIdx][Counter - 1U] +
																   IpwCtrlCfg->Eth_Ipw_pDwmacCtrlConfig->Dwmac_paCtrlTxRingConfig[Counter - 1U].RingSize;
	}
#endif

	/* Select Dwmac related clk & rst*/
	FunctionSuccess = (Std_ReturnType)Eth_Ipw_ClkrstConfig(ClkCfg, IpwCtrlCfg->Eth_Ipw_pDwmacCtrlConfig->Dwmac_pCtrlConfig);
	if ((Std_ReturnType)E_OK == FunctionSuccess)
	{
		/* Select PHY interface (MII mode) */
		/* This PHY interface selection should be somehow generalized to N controllers */
		/* Should be done before the controller is reset, because the interface type is latched at (controller's) reset */
		Eth_Ipw_SelectPhyInterface(IpwCtrlCfg->Eth_Ipw_pDwmacCtrlConfig->Dwmac_pCtrlConfig->MiiMode);

#if (STD_ON == FEATURE_DWMAC_RGMII_DELAY_AUTO)
		if(DWMAC_RGMII_MODE == IpwCtrlCfg->Eth_Ipw_pDwmacCtrlConfig->Dwmac_pCtrlConfig->MiiMode) {
			FunctionSuccess = Eth_Rgmii_Rx_Tx_Dly_Training();
			if (FunctionSuccess != DWMAC_STATUS_SUCCESS)
			{
				return (Std_ReturnType)E_NOT_OK;
			}
		}
#endif

		FunctionSuccess = ((DWMAC_STATUS_SUCCESS == Dwmac_Ip_Init(CtrlIdx, IpwCtrlCfg->Eth_Ipw_pDwmacCtrlConfig))? ((Std_ReturnType)E_OK) : ((Std_ReturnType)E_NOT_OK));

		if ((Std_ReturnType)E_OK == FunctionSuccess)
		{
#if (STD_ON == ETH_GLOBAL_TIME_API)
			Tic_Cntr = (ClkCfg->ModuleClock / 1000000U) - 1U;
			SysTimeConfig.SubSecondInc      = (uint8)(ClkCfg->TimeStampClockPeriodPs / 1000U);
			SysTimeConfig.SubNanoSecondsInc = (uint8)(((ClkCfg->TimeStampClockPeriodPs - ((uint32)SysTimeConfig.SubSecondInc * 1000U)) * 256U) / 1000U);
			SysTimeConfig.InitialTimestamp  = &InitialTimestamp;
			Dwmac_Ip_InitSysTime(Tic_Cntr, CtrlIdx, &SysTimeConfig);
#endif
			Dwmac_Ip_EnableMDIO(CtrlIdx, FALSE, ClkCfg->ModuleClock);
		}
	}

	return FunctionSuccess;
}

/*================================================================================================*/
/**
* @brief         Starts the controller
* @param[in]     CtrlIdx Index of controller which will be enabled
* @details       Function enables the controller after that it activates receive
*                and transmit buffer descriptors rings.
*/
Std_ReturnType Eth_Ipw_EnableController(const uint8 CtrlIdx)
{
	Dwmac_Ip_EnableController(CtrlIdx);

	return (Std_ReturnType)E_OK;
}

/*================================================================================================*/
/**
*//*!
* @brief         Safely disables the controller
* @param[in]     u8Ctrl Index of the controller to disable
* @details       Function disables the Ethernet controller and clears all
*                buffers to ensure safe start in the future i.e. no buffer is
*                retransmitted and all received frames are discarded - nothing
*                is received after the controller is disabled.
* @warning       Transmission which is in progress is terminated and frame
*                being transmitted is appended by bad CRC when the
*                Eth_Ipw_DisableController function is called.
*/
Std_ReturnType Eth_Ipw_DisableController(const uint8 CtrlIdx)
{
	return ((DWMAC_STATUS_SUCCESS == Dwmac_Ip_DisableController(CtrlIdx))? ((Std_ReturnType)E_OK) : ((Std_ReturnType)E_NOT_OK));
}

/*================================================================================================*/
/**
* @brief         Check whether the controller is running
* @details       Function checks the ECR[ETHER_EN] bit to determine whether
*                the controller has been stopped or whether it is running.
* @param[in]     CtrlIdx Index of controller which will be checked active status
* @return        The current controller mode.
* @retval        ETH_MODE_ACTIVE The controller is running.
* @retval        ETH_MODE_DOWN The controller is stopped.
*/
Eth_ModeType Eth_Ipw_GetControllerMode(const uint8 CtrlIdx)
{
	return ((DWMAC_PSTATE_ACTIVE == Dwmac_Ip_GetPowerState(CtrlIdx))? (ETH_MODE_ACTIVE) : (ETH_MODE_DOWN));
}

/*================================================================================================*/
/**
* @brief         Returns the indexed controller's MAC address in network byte order.
* @param[in]     CtrlIdx Index of controller to get the PhysAddr
* @return        First four bytes of the MAC address.
*/
void Eth_Ipw_GetPhysicalAddress  ( \
				const uint8 CtrlIdx, \
				uint8 *PhysAddrPtr \
								 )
{
	Dwmac_Ip_GetMacAddr(CtrlIdx, PhysAddrPtr);
}

/*================================================================================================*/
/**
* @brief         Update physical address of the controller.
* @param[in]     PhysAddrPtr Pointer to MAC address which should set to
*                controller. The address in network byte order stored into 6
*                bytes of memory.
* @param[in]     CtrlIdx Index of controller to set the PhysAddr
*/
void Eth_Ipw_SetPhysicalAddress ( \
					const uint8 CtrlIdx, \
					const uint8 *PhysAddrPtr \
								)
{
	Dwmac_Ip_SetMacAddr(CtrlIdx, PhysAddrPtr);
}

/*================================================================================================*/
/**
* @brief         Finds empty Tx buffer and prepares it for loading with data
* @param[in]     CtrlIdx Index of controller to be borrowed buffer
* @param[out]    pBufIdx Granted buffer DA index
* @param[out]    Data Pointer to data area beginning is stored here (not data
*                area beginning but the pointer)
* @param[out]    pLength Granted buffer length
* @return        The search status
* @retval        TRUE An empty buffer was found and granted.
* @retval        FALSE There is not empty buffer available at the moment.
*/
BufReq_ReturnType Eth_Ipw_ProvideTxBuffer (  \
									const uint8 CtrlIdx, \
									const uint8 FifoIdx, \
									Eth_BufIdxType * const BufferIdx, \
									uint8 **FrameBuffer, \
									uint16 * const FrameLength \
										  )
{
	Dwmac_Ip_BufferType TxFrameBuffer;
	uint16 BufferIdxWithinFifo;
	Dwmac_Ip_StatusType Status;
	BufReq_ReturnType BufReqStatus;

	/* Populate buffer information */
	TxFrameBuffer.Data   = NULL_PTR;
	TxFrameBuffer.Length = *FrameLength;

	/* Warning: Function "Dwmac_Ip_GetTxBuff" is not reentrant */
	Status = Dwmac_Ip_GetTxBuff(CtrlIdx, FifoIdx, &TxFrameBuffer, &BufferIdxWithinFifo);
	if (DWMAC_STATUS_SUCCESS == Status)
	{
		/* Generate a unique buffer id */
		*BufferIdx = Eth_Ipw_axFirstTxBufferIdxInFifo[CtrlIdx][FifoIdx] + BufferIdxWithinFifo;
		*FrameBuffer = TxFrameBuffer.Data;
	}

	/* Return available buffer length even in case of BUSY or OVERFLOW */
	*FrameLength = TxFrameBuffer.Length;

	switch (Status)
	{
		case DWMAC_STATUS_SUCCESS:
		{
			BufReqStatus = BUFREQ_OK;
			break;
		}

		case DWMAC_STATUS_TX_BUFF_BUSY:
		{
			BufReqStatus = BUFREQ_E_BUSY;
			break;
		}

		case DWMAC_STATUS_TX_BUFF_OVERFLOW:
		{
			BufReqStatus = BUFREQ_E_OVFL;
			break;
		}

		default:
		{
			BufReqStatus = BUFREQ_E_NOT_OK;
			break;
		}
	}

	return BufReqStatus;
}

/*================================================================================================*/
/**
* @brief         Triggers the transmission of the given buffer
* @param[in]     CtrlIdx Index of controller which will be triggered the transmission
* @param[in]     FifoIdx Fifo Index of the fifo to be transmitted
* @param[in]     Length Payload length
*                be confirmed or not
*/
Std_ReturnType Eth_Ipw_Transmit ( \
								const uint8 CtrlIdx, \
								const uint8 FifoIdx,  \
								uint8 *Buffer, \
								const uint16 Length \
								)
{
	/* This is only reentrant for different FIFOs, not for different buffer indexes */
	Dwmac_Ip_BufferType TxFrameBuffer;
	Dwmac_Ip_StatusType Status;
	Dwmac_Ip_TxOptionsType TxOptions = {FALSE, DWMAC_CRC_AND_PAD_INSERTION, DWMAC_CHECKSUM_INSERTION_DISABLE};

	TxFrameBuffer.Data   = Buffer;
	TxFrameBuffer.Length = Length;

#if (STD_ON == ETH_ENABLE_OFFLOAD_CRC)
	TxOptions.ChecksumIns = DWMAC_CHECKSUM_INSERTION_PROTO_PSEUDOH;
	Status = Dwmac_Ip_SendFrame(CtrlIdx, FifoIdx, &TxFrameBuffer, &TxOptions);
#else
	Status = Dwmac_Ip_SendFrame(CtrlIdx, FifoIdx, &TxFrameBuffer, &TxOptions);
#endif

	return ((DWMAC_STATUS_SUCCESS == Status)? ((Std_ReturnType)E_OK) : ((Std_ReturnType)E_NOT_OK));
}

/*================================================================================================*/
/**
* @brief         Triggers the transmission of the given buffer
* @param[in]     CtrlIdx Index of controller which will be triggered the transmission
* @param[in]     Buffer Buffer address to be transmitted
* @param[in]     Length Payload length
* @param[in]     FrameHasError Frame status
*/
Std_ReturnType Eth_Ipw_GetTransmissionStatus(
								const uint8 CtrlIdx, \
								const uint8 FifoIdx, \
								uint8 *Buffer, \
								boolean *FrameHasError
							)
{
	Dwmac_Ip_StatusType Status;
	Dwmac_Ip_BufferType TxFrameBuffer;

	/* Populate buffer information */
	TxFrameBuffer.Data   = Buffer;

	Status = Dwmac_Ip_GetTransmitStatus(CtrlIdx, FifoIdx, &TxFrameBuffer, &Eth_Ipw_axTxFrameInfo[CtrlIdx][FifoIdx]);
	if (DWMAC_STATUS_SUCCESS == Status)
	{
		*FrameHasError = ((0U == Eth_Ipw_axTxFrameInfo[CtrlIdx][FifoIdx].ErrMask)? ((boolean)FALSE) : ((boolean)TRUE));
	}

	return ((DWMAC_STATUS_SUCCESS == Status)? ((Std_ReturnType)E_OK) : ((Std_ReturnType)E_NOT_OK));
}

#if STD_ON == ETH_GET_COUNTER_API
/*================================================================================================*/
/**
* @brief         Reads a list with drop counter values of the corresponding controller.
* @param[in]     CtrlIdx Index of controller within the context of the Ethernet Driver.
* @param[out]    CounterPtr Counter values according to IETF RFC 1757, RFC 1643 and RFC 2233.
* @details       Reads a list with drop counter values of the corresponding controller.
*                The meaning of these values is described at Eth_CounterType.
*/
Std_ReturnType Eth_Ipw_GetCounterValues  ( \
							   uint8 CtrlIdx, \
							   Eth_CounterType *CounterPtr \
										 )
{
	/* Maximal possible value shall denote an invalid value (e.g. counter not available) */
	/* Warning: All this fumbling on the call stack might have a negative impact on performance.
	 *          Execution times shall be measured and compared. */

	CounterPtr->DropPktBufOverrun = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_FIFO_OVERFLOW_PACKETS);
	CounterPtr->DropPktCrc        = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_CRC_ERROR_PACKETS);
	CounterPtr->UndersizePkt      = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_UNDERSIZE_PACKETS_GOOD);
	CounterPtr->OversizePkt       = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_OVERSIZE_PACKETS_GOOD);
	CounterPtr->AlgnmtErr         = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_ALIGNMENT_ERROR_PACKETS);
	CounterPtr->SqeTestErr        = (uint32)-1;
	CounterPtr->DiscInbdPkt       = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_RX_FIFO_OVERFLOW_PACKETS);
	CounterPtr->ErrInbdPkt        = (uint32)-1;
	CounterPtr->DiscOtbdPkt       = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_UNDERFLOW_ERROR_PACKETS);
	CounterPtr->ErrOtbdPkt        = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_PACKET_COUNT_GOOD_BAD);
	CounterPtr->ErrOtbdPkt       -= Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_PACKET_COUNT_GOOD);
	CounterPtr->SnglCollPkt       = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_SINGLE_COLLISION_GOOD_PACKETS);
	CounterPtr->MultCollPkt       = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_MULTIPLE_COLLISION_GOOD_PACKETS);
	CounterPtr->DfrdPkt           = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_DEFERRED_PACKETS);
	CounterPtr->LatCollPkt        = Dwmac_Ip_GetCounter(CtrlIdx, DWMAC_CTR_TX_LATE_COLLISION_PACKETS);
	CounterPtr->HwDepCtr0         = (uint32)-1;
	CounterPtr->HwDepCtr1         = (uint32)-1;
	CounterPtr->HwDepCtr2         = (uint32)-1;
	CounterPtr->HwDepCtr3         = (uint32)-1;

	return (Std_ReturnType)E_OK;
}
#endif

#if STD_ON == ETH_MDIO_CLAUSE22_API
/*================================================================================================*/
/**
* @brief         Transfers management data over the MII
* @param[in]     CtrlIdx Index of controller to be transferred
* @param[in]     Trcv Transceiver to communicate with
* @param[in]     Reg Register which shall be accessed
* @param[in,out] Data Written data
* @return        Failure status
* @retval        TRUE Success, no error has occurred.
* @retval        FALSE Failure, no response from the hardware within a timeout.
*/
boolean Eth_Ipw_WriteMii    ( \
					const uint8 CtrlIdx, \
					const uint8 Trcv, \
					const uint8 Reg, \
					const uint16 Data
							)
{
	/* 1 millisecond is enough to transfer about 16 MDIO frames at an MDC frequency of 1MHz. */
	return (boolean)((DWMAC_STATUS_SUCCESS == Dwmac_Ip_MDIOWrite(CtrlIdx, Trcv, Reg, Data, ETH_IPW_TIMEOUT_1MS_U32))? (TRUE) : (FALSE));
}

/*================================================================================================*/
/**
* @brief         Transfers management data over the MII
* @param[in]     CtrlIdx Index of controller to be transferred
* @param[in]     Trcv Transceiver to communicate with
* @param[in]     Reg Register which shall be accessed
* @param[in,out] Data Read data
* @return        Failure status
* @retval        TRUE Success, no error has occurred.
* @retval        FALSE Failure, no response from the hardware within a timeout.
*/
boolean Eth_Ipw_ReadMii ( \
						const uint8 CtrlIdx, \
						const uint8 Trcv, \
						const uint8 Reg, \
						uint16 * const Data
						)
{
	/* 1 millisecond is enough to transfer about 16 MDIO frames at an MDC frequency of 1MHz. */
	return (boolean)((DWMAC_STATUS_SUCCESS == Dwmac_Ip_MDIORead(CtrlIdx, Trcv, Reg, Data, ETH_IPW_TIMEOUT_1MS_U32))? (TRUE) : (FALSE));
}
#endif

#if STD_ON == ETH_MDIO_CLAUSE45_API
/*================================================================================================*/
/**
* @brief         Transfers management data over the MII
* @param[in]     CtrlIdx Index of controller to be transferred
* @param[in]     TrcvIdx Transceiver/Port to communicate with
* @param[in]     Mmd Device which shall be accessed
* @param[in]     RegAddress Register address which shall be accessed
* @param[in,out] RegValPtr Readed data from register
* @return        Failure status
* @retval        TRUE Success, no error has occurred.
* @retval        FALSE Failure, no response from the hardware within a timeout.
*/
boolean Eth_Ipw_ReadMmd ( \
							 const uint8 CtrlIdx,\
							 const uint8 TrcvIdx, \
							 const uint8 Mmd, \
							 const uint16 RegAddress,\
							 uint16 * RegValPtr
						)
{
	/* 1 millisecond is enough to transfer about 8 MMD frames at an MDC frequency of 1MHz. */
	return ((DWMAC_STATUS_SUCCESS == Dwmac_Ip_MDIOReadMMD(CtrlIdx, TrcvIdx, Mmd, RegAddress, RegValPtr, ETH_IPW_TIMEOUT_1MS_U32))? (TRUE) : (FALSE));
}

/*================================================================================================*/
/**
* @brief         Transfers management data over the MII
* @param[in]     CtrlIdx Index of controller to be transferred
* @param[in]     TrcvIdx Transceiver/Port to communicate with
* @param[in]     Mmd Device which shall be accessed
* @param[in]     RegAddress Register address which shall be accessed
* @param[in,out] RegVal Data to be written to register
* @return        Failure status
* @retval        TRUE Success, no error has occurred.
* @retval        FALSE Failure, no response from the hardware within a timeout.
*/
boolean Eth_Ipw_WriteMmd ( \
							  const uint8 CtrlIdx,\
							  const uint8 TrcvIdx, \
							  const uint8 Mmd, \
							  const uint16 RegAddress,\
							  const uint16 RegVal
						 )
{
	/* 1 millisecond is enough to transfer about 8 MMD frames at an MDC frequency of 1MHz. */
	return ((DWMAC_STATUS_SUCCESS == Dwmac_Ip_MDIOWriteMMD(CtrlIdx, TrcvIdx, Mmd, RegAddress, RegVal, ETH_IPW_TIMEOUT_1MS_U32))? (TRUE) : (FALSE));
}
#endif

/*================================================================================================*/
/**
* @brief         Adds or removes the specified PhysAddr address to or from
*                a multicast address pool in the controller specified by CtrlIdx.
* @param[in]     CtrlIdx Index of controller to be transferred
* @param[in]     PhysAddr Pointer to PHY address which shall be added
*                or removed to or from multicast pool.
*                The address in network byte order stored into 6 bytes of
*                memory.
*/
#if STD_ON == ETH_UPDATE_PHYS_ADDR_FILTER_API

Std_ReturnType Eth_Ipw_UpdatePhysAddrFilter ( \
									uint8 CtrlIdx, \
									const uint8 *PhysAddr, \
									Eth_FilterActionType Action \
									)
{
	Std_ReturnType ReturnStatus = (Std_ReturnType)E_NOT_OK;

	if (Eth_Ipw_Local_IsOpenFilterPattern(PhysAddr))
	{
		/* Completely opens the physical address filter. */
		if (ETH_ADD_TO_FILTER == Action)
		{
			Dwmac_Ip_SetMulticastForwardAll(CtrlIdx, TRUE);
		}
		else    /* Don't allow pass all multicast addresses. Recover the filtering. */
		{
			Dwmac_Ip_SetMulticastForwardAll(CtrlIdx, FALSE);
			Dwmac_Ip_SetMulticastHashFilter(CtrlIdx, TRUE);
		}
		ReturnStatus = (Std_ReturnType)E_OK;
	}
	else if (Eth_Ipw_Local_IsCloseFilterPattern(PhysAddr))
	{
		/* Completely closes the physical address filter. */
		if (ETH_ADD_TO_FILTER == Action)
		{
			Dwmac_Ip_SetMulticastForwardAll(CtrlIdx, FALSE);
			/* This won't be sufficient if the perfect filters are populated with
			 * additional physical addresses besides the controller's address */
			Dwmac_Ip_SetMulticastHashFilter(CtrlIdx, FALSE);
		}
		else /* Allow the multicast filtering by hash table. */
		{
			Dwmac_Ip_SetMulticastHashFilter(CtrlIdx, TRUE);
		}
		ReturnStatus = (Std_ReturnType)E_OK;
	}
	else
	{
		if (Eth_Ipw_Local_IsMulticastAddress(PhysAddr))
		{
			/* Adds a destination address to the physical address filter. */
			if (ETH_ADD_TO_FILTER == Action)
			{
				Dwmac_Ip_SetMulticastForwardAll(CtrlIdx, FALSE);
				Dwmac_Ip_SetMulticastHashFilter(CtrlIdx, TRUE);
				Dwmac_Ip_AddDstAddrToHashFilter(CtrlIdx, PhysAddr);
				ReturnStatus = (Std_ReturnType)E_OK;
			}
			else  /* Removes a destination address from the physical address filter. */
			{
				Dwmac_Ip_SetMulticastForwardAll(CtrlIdx, FALSE);
				Dwmac_Ip_SetMulticastHashFilter(CtrlIdx, TRUE);
				Dwmac_Ip_RemoveDstAddrFromHashFilter(CtrlIdx, PhysAddr);
				ReturnStatus = (Std_ReturnType)E_OK;
			}
		}
	}

	return ReturnStatus;
}
#endif

#if STD_ON == ETH_PHC_PPS_API
/*================================================================================================*/
/**
* @brief         Configue PPS output waveform
*
* @param[in]     CtrlIdx       Index of the controller
* @param[in]     ChIdx select chhanel to output pps waveform
* @param[in]     on: true-enable pps waveform output, false-disable pps waveform output
* @param[in]     StartTime, the first ppsout waveform appear time
* @param[in]     PeriodTime, the ppsout waveform's period
*
* @return        Std_ReturnType
* @retval        E_OK no error after configure ppsout
* @retval        E_NOT_OK error raise
*/
Std_ReturnType Eth_Ipw_PPSOutputConfig(uint8 CtrlIdx,
										uint32 ChIdx,
										boolean on,
										Eth_TimeStampType StartTime,
										Eth_TimeStampType PeriodTime){
	Dwmac_Ip_TimestampType Start_Time, PPSPeriod;
	Start_Time.seconds = StartTime.seconds;
	Start_Time.secondsHi = StartTime.secondsHi;
	Start_Time.nanoseconds = StartTime.nanoseconds;
	PPSPeriod.seconds = PeriodTime.seconds;
	PPSPeriod.secondsHi = PeriodTime.secondsHi;
	PPSPeriod.nanoseconds = PeriodTime.nanoseconds;
	return ((DWMAC_STATUS_SUCCESS == DWMAC_IP_PPSOutputConfig(CtrlIdx, ChIdx, on, Start_Time, PPSPeriod))? (E_OK) : (E_NOT_OK));
}
/*================================================================================================*/
/**
* @brief         Configue PPS input catch function
*
* @param[in]     CtrlIdx,      Index of the controller
* @param[in]     Index, select catch extern pps signal type
* @param[in]     on, true-enable pps catch, false-disable pps catch
*
* @return        Std_ReturnType
* @retval        E_OK no error after configure pps catch
* @retval        E_NOT_OK has error
*/
Std_ReturnType Eth_Ipw_CatchInputPPSConfig(uint8 CtrlIdx,
										Eth_ExternPPSCatchType Index,
										boolean on){
	uint32 RegVal;
	DWMAC_Ip_ExternPPSCatchType PPSIndex = DWMAC_SAFETY_STIMER;

	if(on == FALSE){
		return ((DWMAC_STATUS_SUCCESS == DWMAC_IP_CatchInputPPSConfig(CtrlIdx, PPSIndex, FALSE))? (E_OK) : (E_NOT_OK));
	}

	switch(Index){
		case ETH_SAFETY_STIMER:
			PPSIndex = DWMAC_SAFETY_STIMER;
			break;
		case ETH_MCU_PPS_PAD:
			PPSIndex = DWMAC_MCU_PPS_PAD;
			break;
		case ETH_IMU_PAD:
			PPSIndex = DWMAC_IMU_PAD;
			break;
		case ETH_MAIN_STIMER:
			PPSIndex = DWMAC_MAIN_STIMER;
			RegVal = REG_READ32(SAFE_GLB_PPS);
			RegVal |= 0x1 << 4;
			REG_WRITE32(SAFE_GLB_PPS, RegVal);
			break;
		case ETH_MAIN_EMAC:
			PPSIndex = DWMAC_MAIN_EMAC;
			RegVal = REG_READ32(SAFE_GLB_PPS);
			RegVal &= ~(0x1 << 4);
			REG_WRITE32(SAFE_GLB_PPS, RegVal);
			break;
		default:
			return E_NOT_OK;
	}

	return ((DWMAC_STATUS_SUCCESS == DWMAC_IP_CatchInputPPSConfig(CtrlIdx, PPSIndex, TRUE))? (E_OK) : (E_NOT_OK));
}
#endif

#define ETH_STOP_SEC_CODE
#include "Eth_MemMap.h"


#ifdef __cplusplus
}
#endif

/** @} */
