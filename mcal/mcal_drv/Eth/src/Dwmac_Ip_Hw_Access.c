//PRQA S 0292, 0380, 2985, 3332 EOF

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
#include "McalLib.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define DWMAC_IP_HW_ACCESS_VENDOR_ID_C                      212
#define DWMAC_IP_HW_ACCESS_AR_RELEASE_MAJOR_VERSION_C       4
#define DWMAC_IP_HW_ACCESS_AR_RELEASE_MINOR_VERSION_C       4
#define DWMAC_IP_HW_ACCESS_AR_RELEASE_REVISION_VERSION_C    0
#define DWMAC_IP_HW_ACCESS_SW_MAJOR_VERSION_C               1
#define DWMAC_IP_HW_ACCESS_SW_MINOR_VERSION_C               0
#define DWMAC_IP_HW_ACCESS_SW_PATCH_VERSION_C               5

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Checks against Dwmac_Ip_Hw_Access.h */
#if (DWMAC_IP_HW_ACCESS_VENDOR_ID_C != DWMAC_IP_HW_ACCESS_VENDOR_ID)
	#error "Dwmac_Ip_Hw_Access.c and Dwmac_Ip_Hw_Access.h have different vendor ids"
#endif
#if ((DWMAC_IP_HW_ACCESS_AR_RELEASE_MAJOR_VERSION_C    != DWMAC_IP_HW_ACCESS_AR_RELEASE_MAJOR_VERSION) || \
	 (DWMAC_IP_HW_ACCESS_AR_RELEASE_MINOR_VERSION_C    != DWMAC_IP_HW_ACCESS_AR_RELEASE_MINOR_VERSION) || \
	 (DWMAC_IP_HW_ACCESS_AR_RELEASE_REVISION_VERSION_C != DWMAC_IP_HW_ACCESS_AR_RELEASE_REVISION_VERSION))
	 #error "AUTOSAR Version Numbers of Dwmac_Ip_Hw_Access.c and Dwmac_Ip_Hw_Access.h are different"
#endif
#if ((DWMAC_IP_HW_ACCESS_SW_MAJOR_VERSION_C != DWMAC_IP_HW_ACCESS_SW_MAJOR_VERSION) || \
	 (DWMAC_IP_HW_ACCESS_SW_MINOR_VERSION_C != DWMAC_IP_HW_ACCESS_SW_MINOR_VERSION) || \
	 (DWMAC_IP_HW_ACCESS_SW_PATCH_VERSION_C != DWMAC_IP_HW_ACCESS_SW_PATCH_VERSION))
	#error "Software Version Numbers of Dwmac_Ip_Hw_Access.c and Dwmac_Ip_Hw_Access.h are different"
#endif

/*******************************************************************************
 * Definitions
 ******************************************************************************/

#define DWMAC_CRC32_BITS_31_28_MASK     (0xF0000000U)
#define DWMAC_CRC32_BITS_31_28_SHIFT    28U

#define DWMAC_HASH_TABLE_REG_MASK       0xE0U
#define DWMAC_HASH_TABLE_BIT_MASK       0x1FU
#define DWMAC_HASH_TABLE_GET_REG_SHIFT  5U

#define DWMAC_HASH_TABLE_REG_IDX(revCrc32)   ((((uint32)(revCrc32) >> FEATURE_DWMAC_HASH_TABLE_MSB_SHIFT) & (((uint32)FEATURE_DWMAC_HASH_TABLE_SZ - 1U) & DWMAC_HASH_TABLE_REG_MASK)) >> DWMAC_HASH_TABLE_GET_REG_SHIFT)
#define DWMAC_HASH_TABLE_BIT_IDX(revCrc32)   (((uint32)(revCrc32) >> FEATURE_DWMAC_HASH_TABLE_MSB_SHIFT) & (((uint32)FEATURE_DWMAC_HASH_TABLE_SZ - 1U) & DWMAC_HASH_TABLE_BIT_MASK))

#define DWMAC_RX_INTERRUPTS    (DWMAC_DMA_CH0_STATUS_REB_MASK | DWMAC_DMA_CH0_STATUS_ERI_MASK | DWMAC_DMA_CH0_STATUS_RWT_MASK | DWMAC_DMA_CH0_STATUS_RPS_MASK \
		| DWMAC_DMA_CH0_STATUS_RBU_MASK | DWMAC_DMA_CH0_STATUS_RI_MASK)
#define DWMAC_TX_INTERRUPTS    (DWMAC_DMA_CH0_STATUS_TEB_MASK | DWMAC_DMA_CH0_STATUS_ETI_MASK | DWMAC_DMA_CH0_STATUS_TBU_MASK | DWMAC_DMA_CH0_STATUS_TPS_MASK \
		| DWMAC_DMA_CH0_STATUS_TI_MASK)

#define FEATURE_DWMAC_HASH_TABLE_DIM              (FEATURE_DWMAC_HASH_TABLE_SZ / 32U)

/*******************************************************************************
 * Variables
 ******************************************************************************/
#define ETH_START_SEC_CONST_UNSPECIFIED
#include "Eth_MemMap.h"


DWMAC_Type * const Dwmac_apxBases[FEATURE_DWMAC_NUM_INSTANCES] = IP_DWMAC_BASE_PTRS;

Dwmac_Ip_ChannelType * const Dwmac_apxChBases[FEATURE_DWMAC_NUM_INSTANCES][FEATURE_DWMAC_NUM_CHANNELS] = DEV_REG_DWMAC_CH_BASE;

Dwmac_Ip_QueueType * const Dwmac_apxQueueBases[FEATURE_DWMAC_NUM_INSTANCES][FEATURE_DWMAC_NUM_QUEUES] = DEV_REG_DWMAC_QUEUE_BASE;


#define ETH_STOP_SEC_CONST_UNSPECIFIED
#include "Eth_MemMap.h"

/*******************************************************************************
 * Private Functions
 ******************************************************************************/
#define ETH_START_SEC_CODE
#include "Eth_MemMap.h"

#include "m57_common.h"

/*FUNCTION**********************************************************************
 *
 * Function Name : REV_BITS_32
 * Description   : Performs bitwise reversal on a 32 bit value.
 *
 *END**************************************************************************/
static inline uint32 REV_BITS_32(uint32 value)
{
	uint32 v;

	v = value;
	v = (((v & (0xAAAAAAAAU)) >> 1U) | ((v & (0x55555555U)) << 1U));
	v = (((v & (0xCCCCCCCCU)) >> 2U) | ((v & (0x33333333U)) << 2U));
	v = (((v & (0xF0F0F0F0U)) >> 4U) | ((v & (0x0F0F0F0FU)) << 4U));
	v = (((v & (0xFF00FF00U)) >> 8U) | ((v & (0x00FF00FFU)) << 8U));
	return ((v >> 16U) | (v << 16U));
}

/*******************************************************************************
 * Code
 ******************************************************************************/

/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_WriteManagementFrame
 * Description   : Writes a MII management frame.
 *
 *END**************************************************************************/
Dwmac_Ip_StatusType DWMAC_WriteManagementFrame(DWMAC_Type * Base,
											 const Dwmac_Ip_ManagementInfo *ManageInfo,
											 uint32 TimeoutUs)
{
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_TIMEOUT;
	uint32 TimeoutTicks;

	Base->MAC_MDIO_ADDRESS &= ~(DWMAC_MAC_MDIO_ADDRESS_PA_MASK |
								DWMAC_MAC_MDIO_ADDRESS_RDA_MASK |
								DWMAC_MAC_MDIO_ADDRESS_GOC_0_MASK |
								DWMAC_MAC_MDIO_ADDRESS_GOC_1_MASK |
								DWMAC_MAC_MDIO_ADDRESS_C45E_MASK);
	Base->MAC_MDIO_DATA = DWMAC_MAC_MDIO_DATA_RA(((boolean)TRUE == ManageInfo->SupportedClause45) ? ManageInfo->PhysReg : 0UL) |
						  DWMAC_MAC_MDIO_DATA_GD(ManageInfo->FrameData);
	Base->MAC_MDIO_ADDRESS |= (((boolean)TRUE == ManageInfo->SupportedClause45) ? DWMAC_MAC_MDIO_ADDRESS_C45E_MASK : 0UL) |
							   DWMAC_MAC_MDIO_ADDRESS_GOC_1(ManageInfo->OpFrameType) |
							   DWMAC_MAC_MDIO_ADDRESS_GOC_0_MASK |
							   DWMAC_MAC_MDIO_ADDRESS_PA(ManageInfo->PhysAddr) |
							   DWMAC_MAC_MDIO_ADDRESS_RDA(((boolean)TRUE == ManageInfo->SupportedClause45) ? (uint32)ManageInfo->MmdAddr : (uint32)ManageInfo->PhysReg) |
							   DWMAC_MAC_MDIO_ADDRESS_GB_MASK;
	/* Add fault label for testing */
	#ifdef MCAL_ENABLE_FAULT_INJECTION
		MCAL_FAULT_INJECTION_POINT(ETH_MDIO_TIMEOUT);
	#endif

	/* Wait for completion */
	TimeoutTicks = DWMAC_TIMEOUT_VALUE_US;
	while(1) {
		if ((Base->MAC_MDIO_ADDRESS & DWMAC_MAC_MDIO_ADDRESS_GB_MASK) == 0U)
		{
			Status = DWMAC_STATUS_SUCCESS;
			break;
		}
		if (TimeoutTicks-- == 0U) {
			break;
		}
		Mcal_DelayUs(100);
	}

	return Status;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_RxIRQHandler
 * Description   : Handler for DWMAC receive interrupt.
 * This handler invokes the installed callback (if available) and clears the
 * interrupt flags.
 *
 *END**************************************************************************/
 /* implements DWMAC_RxIRQHandler_Activity */
void DWMAC_RxIRQHandler(uint32 Instance,
					   uint32 Channel)
{
	Dwmac_Ip_ChannelType *ChBase = Dwmac_apxChBases[Instance][Channel];
	uint32 StatusFlags   = ChBase->DMA_STATUS;
	uint32 IrqEnFlags    = ChBase->DMA_INTERRUPT_ENABLE;


	/* Check if driver is initialized */
	if (Dwmac_apxState[Instance] != NULL_PTR)
	{
		/* Check if IRQ is spurious */
		if (((IrqEnFlags  & DWMAC_DMA_CH0_INTERRUPT_ENABLE_RIE_MASK) != 0U) &&
			((StatusFlags & DWMAC_DMA_CH0_STATUS_RI_MASK) != 0U))
		{
			/* Clear the interrupt event. */
			ChBase->DMA_STATUS = DWMAC_DMA_CH0_STATUS_RI_MASK;

			/* Callback function. */
			if (Dwmac_apxState[Instance]->RxChCallback[Channel] != NULL_PTR)
			{
				Dwmac_apxState[Instance]->RxChCallback[Channel]((uint8)Instance, (uint8)Channel);
			}
		}
	}
	else
	{
		/* Clear the interrupt event. */
		ChBase->DMA_STATUS = DWMAC_DMA_CH0_STATUS_RI_MASK;
	}
}

/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_TxIRQHandler
 * Description   : Handler for DWMAC transmit interrupt.
 * This handler invokes the installed callback (if available) and clears the
 * interrupt flags.
 *
 *END**************************************************************************/
 /* implements DWMAC_TxIRQHandler_Activity  */
void DWMAC_TxIRQHandler(uint32 Instance,
					   uint32 Channel)
{
	Dwmac_Ip_ChannelType *ChBase = Dwmac_apxChBases[Instance][Channel];
	uint32 StatusFlags   = ChBase->DMA_STATUS;
	uint32 IrqEnFlags    = ChBase->DMA_INTERRUPT_ENABLE;

	/* Check if driver is initialized */
	if (Dwmac_apxState[Instance] != NULL_PTR)
	{
		/* Check if IRQ is spurious */
		if (((IrqEnFlags  & DWMAC_DMA_CH0_INTERRUPT_ENABLE_TIE_MASK) != 0U) &&
			((StatusFlags & DWMAC_DMA_CH0_STATUS_TI_MASK) != 0U))
		{
			/* Clear the interrupt event. */
			ChBase->DMA_STATUS = DWMAC_DMA_CH0_STATUS_TI_MASK;

			/* Callback function. */
			if (Dwmac_apxState[Instance]->TxChCallback[Channel] != NULL_PTR)
			{
				Dwmac_apxState[Instance]->TxChCallback[Channel]((uint8)Instance, (uint8)Channel);
			}
		}
	}
	else
	{
		/* Clear the interrupt event. */
		ChBase->DMA_STATUS = DWMAC_DMA_CH0_STATUS_TI_MASK;
	}
}

/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_AddToHashTable
 * Description   : Adds an entry to the hash table filter.
 * This functions adds an entry to the hash table filter based on the CRC of a
 * hardware address.
 *
 *END**************************************************************************/
void DWMAC_AddToHashTable(const DWMAC_Type * Base,
						 uint32 Crc)
{
	uint32 Index;
	uint32 Hash_bit;
	volatile uint32 HashBaseAddr = (uint32)&Base->MAC_HASH_TABLE_REG0;
	volatile uint32 (*Hash_table)[FEATURE_DWMAC_HASH_TABLE_DIM] = (volatile uint32 (*)[FEATURE_DWMAC_HASH_TABLE_DIM])HashBaseAddr;

	Index    = DWMAC_HASH_TABLE_REG_IDX(REV_BITS_32(Crc));
	Hash_bit = (uint32)1U << DWMAC_HASH_TABLE_BIT_IDX(REV_BITS_32(Crc));

	(*Hash_table)[Index % FEATURE_DWMAC_HASH_TABLE_DIM] |= Hash_bit;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_RemoveFromHashTable
 * Description   : Removes an entry from the hash table filter.
 * This functions removes an entry from the hash table filter based on the CRC
 * of a hardware address.
 *
 *END**************************************************************************/
void DWMAC_RemoveFromHashTable(const DWMAC_Type * Base,
							  uint32 Crc)
{
	uint32 Index;
	uint32 Hash_bit;
	volatile uint32 HashBaseAddr = (uint32)&Base->MAC_HASH_TABLE_REG0;
	volatile uint32 (*Hash_table)[FEATURE_DWMAC_HASH_TABLE_DIM] = (volatile uint32 (*)[FEATURE_DWMAC_HASH_TABLE_DIM])HashBaseAddr;

	Index    = DWMAC_HASH_TABLE_REG_IDX(REV_BITS_32(Crc));
	Hash_bit = (uint32)1U << DWMAC_HASH_TABLE_BIT_IDX(REV_BITS_32(Crc));

	(*Hash_table)[Index % FEATURE_DWMAC_HASH_TABLE_DIM] &= ~Hash_bit;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_AddVlanToHashTable
 * Description   : Adds a VLAN tag to the VLAN hash table filter.
 *
 *END**************************************************************************/
void DWMAC_AddVlanToHashTable(DWMAC_Type * Base,
							 uint32 Crc)
{
	uint32 Index;

	Index = (REV_BITS_32(Crc) & DWMAC_CRC32_BITS_31_28_MASK) >>
			DWMAC_CRC32_BITS_31_28_SHIFT;

	if (DWMAC_MAC_VLAN_TAG_DATA_ETV_MASK != (Base->MAC_VLAN_TAG_DATA & DWMAC_MAC_VLAN_TAG_DATA_ETV_MASK))
	{
		Index = Index - 1UL;
	}

	Base->MAC_VLAN_HASH_TABLE |= ((uint32)1U << Index);
}
/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_RemoveVlanFromHashTable
 * Description   : Removes a VLAN tag from the VLAN has0x00 0x64h table filter.
 *
 *END**************************************************************************/
void DWMAC_RemoveVlanFromHashTable(DWMAC_Type * Base,
								  uint32 Crc)
{
	uint32 Index;

	Index = (REV_BITS_32(Crc) & DWMAC_CRC32_BITS_31_28_MASK) >>
			DWMAC_CRC32_BITS_31_28_SHIFT;

	if (DWMAC_MAC_VLAN_TAG_DATA_ETV_MASK != (Base->MAC_VLAN_TAG_DATA & DWMAC_MAC_VLAN_TAG_DATA_ETV_MASK))
	{
		Index = Index - 1UL;
	}

	Base->MAC_VLAN_HASH_TABLE &= ~((uint32)1U << Index);
}
/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_GetPowerState
 * Description   : Gets the current power state
 *
 *END**************************************************************************/
Dwmac_Ip_PowerStateType DWMAC_GetPowerState(const DWMAC_Type * Base)
{
	Dwmac_Ip_PowerStateType PowerState = DWMAC_PSTATE_INACTIVE;

	/* The order is important to enforce RESET > SLEEP > ACTIVE > INACTIVE priority */
	if ((Base->DMA_MODE & DWMAC_DMA_MODE_SWR_MASK) != 0U)
	{
		PowerState = DWMAC_PSTATE_RESET;
	}
	else
	{
#if FEATURE_DWMAC_PMT_EN
		if ((Base->MAC_PMT_CONTROL_STATUS & DWMAC_MAC_PMT_CONTROL_STATUS_PWRDWN_MASK) != 0U)
		{
			PowerState = DWMAC_PSTATE_SLEEP;
		}
		else
#endif
		{
			if ((Base->MAC_CONFIGURATION & (DWMAC_MAC_CONFIGURATION_RE_MASK | DWMAC_MAC_CONFIGURATION_TE_MASK)) != 0U)
			{
				PowerState = DWMAC_PSTATE_ACTIVE;
			}
			else
			{
				PowerState = DWMAC_PSTATE_INACTIVE;
			}
		}
	}

	return PowerState;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_SetPowerState
 * Description   : Sets the power state
 *
 *END**************************************************************************/
void DWMAC_SetPowerState(DWMAC_Type * Base, Dwmac_Ip_PowerStateType PowerState)
{
	switch (PowerState)
	{
		case DWMAC_PSTATE_INACTIVE:
		{
		#if FEATURE_DWMAC_PMT_EN
			Base->MAC_PMT_CONTROL_STATUS &= ~DWMAC_MAC_PMT_CONTROL_STATUS_PWRDWN_MASK;
		#endif
			Base->MAC_CONFIGURATION &= ~(DWMAC_MAC_CONFIGURATION_RE_MASK | DWMAC_MAC_CONFIGURATION_TE_MASK);
			break;
		}

		case DWMAC_PSTATE_ACTIVE:
		{
		#if FEATURE_DWMAC_PMT_EN
			Base->MAC_PMT_CONTROL_STATUS &= ~DWMAC_MAC_PMT_CONTROL_STATUS_PWRDWN_MASK;
		#endif
			Base->MAC_CONFIGURATION |= (DWMAC_MAC_CONFIGURATION_RE_MASK | DWMAC_MAC_CONFIGURATION_TE_MASK);
			break;
		}

	#if FEATURE_DWMAC_PMT_EN
		case DWMAC_PSTATE_SLEEP:
		{
			Base->MAC_PMT_CONTROL_STATUS |= (DWMAC_MAC_PMT_CONTROL_STATUS_GLBLUCAST_MASK | DWMAC_MAC_PMT_CONTROL_STATUS_RWKPKTEN_MASK);
			Base->MAC_PMT_CONTROL_STATUS |= DWMAC_MAC_PMT_CONTROL_STATUS_PWRDWN_MASK;
			Base->MAC_PMT_CONTROL_STATUS |= DWMAC_MAC_PMT_CONTROL_STATUS_RWKPFE_MASK;
			break;
		}
	#endif

		case DWMAC_PSTATE_RESET:
		{
			Base->DMA_MODE |= DWMAC_DMA_MODE_SWR_MASK;
			break;
		}

		default:
		{
			/* Should not get here. */
			break;
		}
	}
}

/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_SetSpeed
 * Description   : Sets the MII speed
 *
 *END**************************************************************************/
void DWMAC_SetSpeed(DWMAC_Type * Base, Dwmac_Ip_SpeedType Speed)
{
	if (Speed == DWMAC_SPEED_1G)
	{
		Base->MAC_CONFIGURATION &= ~(DWMAC_MAC_CONFIGURATION_PS_MASK |
									 DWMAC_MAC_CONFIGURATION_FES_MASK);
	}
	else if (Speed == DWMAC_SPEED_100M)
	{
		Base->MAC_CONFIGURATION |= DWMAC_MAC_CONFIGURATION_PS_MASK |
								   DWMAC_MAC_CONFIGURATION_FES_MASK;
	}
	else if (Speed == DWMAC_SPEED_10M)
	{
		Base->MAC_CONFIGURATION |= DWMAC_MAC_CONFIGURATION_PS_MASK;
		Base->MAC_CONFIGURATION &= ~DWMAC_MAC_CONFIGURATION_FES_MASK;
	}
#if FEATURE_DWMAC_SGMII_EN
	else if (Speed == DWMAC_SPEED_2500M)
	{
		Base->MAC_CONFIGURATION &= ~DWMAC_MAC_CONFIGURATION_PS_MASK;
		Base->MAC_CONFIGURATION |= DWMAC_MAC_CONFIGURATION_FES_MASK;
	}
#endif
	else
	{
		/* Should not get here. */
	}
}

#if (STD_ON == ETH_SET_TX_API)
/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_SetSchedAlg
 * Description   : Sets the Tx scheduling algorithm
 *
 *END**************************************************************************/
void DWMAC_SetSchedAlg(DWMAC_Type * Base, Dwmac_Ip_TxSchedAlgoType SchedAlgo)
{
	if (SchedAlgo == DWMAC_SCHED_ALGO_WRR)
	{
		Base->MTL_OPERATION_MODE &= ~DWMAC_MTL_OPERATION_MODE_SCHALG_MASK;
	}
	else if (SchedAlgo == DWMAC_SCHED_ALGO_SP)
	{
		Base->MTL_OPERATION_MODE |= DWMAC_MTL_OPERATION_MODE_SCHALG_MASK;
	}
	else
	{
		/* Should not get here. */
	}
}
#endif /* (STD_ON == ETH_SET_TX_API) */

/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_SetTxQueueQuantumWeight
 * Description   : Sets the weight or idle slope credit for a specific Tx Queue
 *
 *END**************************************************************************/
void DWMAC_SetTxQueueQuantumWeight(Dwmac_Ip_QueueType * QueueBase,
								  uint32 Weight)
{
	QueueBase->MTL_TXQ_QUANTUM_WEIGHT = Weight;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_SetTxQueueCreditBasedShaper
 * Description   : Sets the send slope, high credit and low credit for a specific Tx Queue
 *
 *END**************************************************************************/
void DWMAC_SetTxQueueCreditBasedShaper(Dwmac_Ip_QueueType * QueueBase,
									  uint32 SendSlopeCredit,
									  uint32 HighCredit,
									  sint32 LowCredit)
{
	QueueBase->MTL_TXQ_SENDSLOPECREDIT = SendSlopeCredit;
	QueueBase->MTL_TXQ_HICREDIT        = HighCredit;
	QueueBase->MTL_TXQ_LOCREDIT        = (uint32)LowCredit;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_SetTxQueueOperationMode
 * Description   : Sets the operation mode for a Tx Queue
 *
 *END**************************************************************************/
void DWMAC_SetTxQueueOperationMode(Dwmac_Ip_QueueType * QueueBase,
								  Dwmac_Ip_OperationModeType QueueMode,
								  uint32 QueueSize)
{
	uint32 BlockNum;
	BlockNum = QueueSize / FEATURE_DWMAC_MTL_TX_FIFO_BLOCK_SIZE;
	BlockNum = (BlockNum == 0U)? 0U : (BlockNum - 1UL);

	QueueBase->MTL_TXQ_OPERATION_MODE = DWMAC_MTL_TXQ0_OPERATION_MODE_TXQEN((uint32)QueueMode) |
										DWMAC_MTL_TXQ0_OPERATION_MODE_TSF_MASK |
										(((uint32)(BlockNum <<
										DWMAC_MTL_TXQ0_OPERATION_MODE_TQS_SHIFT)) &
										DWMAC_MTL_TXQ0_OPERATION_MODE_TQS_MASK);
}

#if (STD_ON == ETH_SET_TX_API)
/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_SetTxStoreAndForward
 * Description   : Enable store and forward for a specific Tx Queue.
 *
 *END**************************************************************************/
void DWMAC_SetTxStoreAndForward(Dwmac_Ip_QueueType * QueueBase)
{
	QueueBase->MTL_TXQ_OPERATION_MODE |= DWMAC_MTL_TXQ0_OPERATION_MODE_TSF_MASK;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_SetTxThreshold
 * Description   : Sets the Tx threshold value.
 *
 *END**************************************************************************/
void DWMAC_SetTxThreshold(Dwmac_Ip_QueueType * QueueBase,
						 Dwmac_Ip_TxThresholdType ThresholdValue)
{
	QueueBase->MTL_TXQ_OPERATION_MODE &= ~(DWMAC_MTL_TXQ0_OPERATION_MODE_TSF_MASK |
										   DWMAC_MTL_TXQ0_OPERATION_MODE_TTC_MASK);
	QueueBase->MTL_TXQ_OPERATION_MODE |= DWMAC_MTL_TXQ0_OPERATION_MODE_TTC((uint32)ThresholdValue);
}
#endif /* (STD_ON == ETH_SET_TX_API) */

/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_EnableRxQueue
 * Description   : Enables the given Rx Queue for generic traffic with the given VLAN priorities.
 *
 *END**************************************************************************/
void DWMAC_EnableRxQueue(DWMAC_Type * Base,
						uint8 PriorityMask,
						uint8 QueueNum)
{
	/* Set Rx Queue's VLAN Priorities */
#if FEATURE_DWMAC_NUM_QUEUES > 4
	if (QueueNum < 4U)
	{
#endif
		Base->MAC_RXQ_CTRL2 |= (uint32)((uint32)PriorityMask << (uint32)((uint32)QueueNum * DWMAC_MAC_RXQ_CTRL2_PSRQ0_WIDTH));
#if FEATURE_DWMAC_NUM_QUEUES > 4
	}
	else
	{
		Base->MAC_RXQ_CTRL3 |= (uint32)((uint32)PriorityMask << (uint32)(((uint32)QueueNum - 4U) * DWMAC_MAC_RXQ_CTRL2_PSRQ0_WIDTH));
	}
#endif

	/* Enable the Rx Queue */
	Base->MAC_RXQ_CTRL0 |= (uint32)((uint32)DWMAC_OP_MODE_DCB_GEN << (uint32)((uint32)QueueNum * DWMAC_MAC_RXQ_CTRL0_RXQ0EN_WIDTH));
}

/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_SetRxQueueOperationMode
 * Description   : Sets the operation mode for an Rx queue
 *
 *END**************************************************************************/
void DWMAC_SetRxQueueOperationMode(Dwmac_Ip_QueueType * QueueBase,
								  uint32 QueueSize)
{
	uint32 BlockNum;
	BlockNum = QueueSize / FEATURE_DWMAC_MTL_RX_FIFO_BLOCK_SIZE;
	BlockNum = (BlockNum == 0U)? 0U : (BlockNum - 1UL);

	QueueBase->MTL_RXQ_OPERATION_MODE = (((uint32)(BlockNum <<
										DWMAC_MTL_RXQ0_OPERATION_MODE_RQS_SHIFT)) &
										DWMAC_MTL_RXQ0_OPERATION_MODE_RQS_MASK);
#if defined(ERR_IPV_DWMAC_E050176)
	QueueBase->MTL_RXQ_OPERATION_MODE |= DWMAC_MTL_RXQ0_OPERATION_MODE_RSF_MASK;
#endif
}

/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_SetRxQueuesDmaChMap
 * Description   : Sets the DMA channel mapping for Rx queues
 *
 *END**************************************************************************/
void DWMAC_SetRxQueuesDmaChMap(DWMAC_Type * Base,
							  uint8 QueuesNum)
{
	if (QueuesNum > 0U)
	{
		Base->MTL_RXQ_DMA_MAP0 |= DWMAC_MTL_RXQ_DMA_MAP0_Q0DDMACH(0U) |
								  DWMAC_MTL_RXQ_DMA_MAP0_Q0MDMACH(0U);
	}
#if FEATURE_DWMAC_NUM_CHANNELS > 1U
	if (QueuesNum > 1U)
	{
		Base->MTL_RXQ_DMA_MAP0 |= DWMAC_MTL_RXQ_DMA_MAP0_Q1DDMACH(0U) |
								  DWMAC_MTL_RXQ_DMA_MAP0_Q1MDMACH(1U);
	}
#endif
#if FEATURE_DWMAC_NUM_CHANNELS > 2U
	if (QueuesNum > 2U)
	{
		Base->MTL_RXQ_DMA_MAP0 |= DWMAC_MTL_RXQ_DMA_MAP0_Q2DDMACH(0U) |
								  DWMAC_MTL_RXQ_DMA_MAP0_Q2MDMACH(2U);
	}
#endif
#if FEATURE_DWMAC_NUM_CHANNELS > 3U
	if (QueuesNum > 3U)
	{
		Base->MTL_RXQ_DMA_MAP0 |= DWMAC_MTL_RXQ_DMA_MAP0_Q3DDMACH(0U) |
								  DWMAC_MTL_RXQ_DMA_MAP0_Q3MDMACH(3U);
	}
#endif
#if FEATURE_DWMAC_NUM_CHANNELS > 4U
	if (QueuesNum > 4U)
	{
		Base->MTL_RXQ_DMA_MAP1 |= DWMAC_MTL_RXQ_DMA_MAP1_Q4DDMACH(0U) |
								  DWMAC_MTL_RXQ_DMA_MAP1_Q4MDMACH(4U);
	}
#endif
}

/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_SetVlanTagInvMatch
 * Description   : Sets VLAN Tag inverse match.
 *
 *END**************************************************************************/
void DWMAC_SetVlanTagInvMatch(DWMAC_Type * Base, boolean Enable)
{
	if ((boolean) TRUE == Enable)
	{
		Base->MAC_VLAN_TAG_CTRL |= DWMAC_MAC_VLAN_TAG_CTRL_VTIM_MASK;
	}
	else
	{
		Base->MAC_VLAN_TAG_CTRL &= ~DWMAC_MAC_VLAN_TAG_CTRL_VTIM_MASK;
	}
}
/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_SetVlanTagDataRxMatch
 * Description   : Sets MAC_VLAN_Tag_Data register with Rx matching relevant
 * data.
 *
 *END**************************************************************************/
void DWMAC_SetVlanTagDataRxMatch(DWMAC_Type * Base,
								boolean EnInnerVlanMatch,
								boolean EnSvlanMatch,
								boolean DisVlanTypeMatch,
								boolean En12bitMatch)
{
	if ((boolean) TRUE == EnInnerVlanMatch)
	{
		Base->MAC_VLAN_TAG_DATA |= DWMAC_MAC_VLAN_TAG_DATA_ERIVLT_MASK;
	}
	else
	{
		Base->MAC_VLAN_TAG_DATA &= ~DWMAC_MAC_VLAN_TAG_DATA_ERIVLT_MASK;
	}

	if ((boolean) TRUE == EnSvlanMatch)
	{
#ifndef ERR_IPV_DWMAC_E050109
		Base->MAC_VLAN_TAG_DATA |= DWMAC_MAC_VLAN_TAG_DATA_ERSVLM_MASK;
#else
		/*This to be default for this errata*/
		Base->MAC_VLAN_TAG_DATA &= ~DWMAC_MAC_VLAN_TAG_DATA_ERSVLM_MASK;
#endif
	}
	else
	{
		Base->MAC_VLAN_TAG_DATA &= ~DWMAC_MAC_VLAN_TAG_DATA_ERSVLM_MASK;
	}

	if ((boolean) TRUE == DisVlanTypeMatch)
	{
#ifndef ERR_IPV_DWMAC_E050109
		Base->MAC_VLAN_TAG_DATA |= DWMAC_MAC_VLAN_TAG_DATA_DOVLTC_MASK;
#else
		/*This to be default for this errata*/
		Base->MAC_VLAN_TAG_DATA &= ~DWMAC_MAC_VLAN_TAG_DATA_DOVLTC_MASK;
#endif
	}
	else
	{
		Base->MAC_VLAN_TAG_DATA &= ~DWMAC_MAC_VLAN_TAG_DATA_DOVLTC_MASK;
	}

	if ((boolean) TRUE == En12bitMatch)
	{
#ifndef ERR_IPV_DWMAC_E050109
		Base->MAC_VLAN_TAG_DATA |= DWMAC_MAC_VLAN_TAG_DATA_ETV_MASK;
#else
		/*This to be default for this errata*/
		Base->MAC_VLAN_TAG_DATA &= ~DWMAC_MAC_VLAN_TAG_DATA_ETV_MASK;
#endif
	}
	else
	{
		Base->MAC_VLAN_TAG_DATA &= ~DWMAC_MAC_VLAN_TAG_DATA_ETV_MASK;
	}

	Base->MAC_VLAN_TAG_DATA |= DWMAC_MAC_VLAN_TAG_DATA_VEN_MASK;
}
/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_ReadVlanTagRxFilter
 * Description   : Read a VLAN Tag Rx filter.
 *
 *END**************************************************************************/
Dwmac_Ip_StatusType DWMAC_ReadVlanTagRxFilter(DWMAC_Type * Base,
											uint8 FilterIdx,
											uint16 * VlanTag)
{
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_TIMEOUT;
	uint32 TimeoutTicks;

	/* Clear filter offset. */
	Base->MAC_VLAN_TAG_CTRL &= ~DWMAC_MAC_VLAN_TAG_CTRL_OFS_MASK;
	/* Set filter offset and enable write operation. */
	Base->MAC_VLAN_TAG_CTRL |= ((uint32)(((uint32)FilterIdx) <<
							   DWMAC_MAC_VLAN_TAG_CTRL_OFS_SHIFT)) |
							   DWMAC_MAC_VLAN_TAG_CTRL_CT_MASK;
	/* Set busy bit. */
	Base->MAC_VLAN_TAG_CTRL |= DWMAC_MAC_VLAN_TAG_CTRL_OB_MASK;

	TimeoutTicks = DWMAC_TIMEOUT_VALUE_US;
	while(1) {
		if ((Base->MAC_VLAN_TAG_CTRL & DWMAC_MAC_VLAN_TAG_CTRL_OB_MASK) == 0U)
		{
			Status = DWMAC_STATUS_SUCCESS;
			break;
		}
		if (TimeoutTicks-- == 0U) {
			break;
		}
		Mcal_DelayUs(100);
	}

	if (Status == DWMAC_STATUS_SUCCESS)
	{
		/* Read the VLAN tag. */
		*VlanTag = (uint16)(Base->MAC_VLAN_TAG_DATA &
				   DWMAC_MAC_VLAN_TAG_DATA_VID_MASK);
	}

	return Status;
}
#if (ETH_PHC_PPS_API == STD_ON)
/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_PPSinSnapshotGet
 * Description   : Read one snapshot from hwware fifo when catch ppsin signal
 *
 *END**************************************************************************/
static Dwmac_Ip_TimestampType DWMAC_PPSinSnapshotGet(uint32 instance){
	DWMAC_Type * Base = Dwmac_apxBases[instance];
	Dwmac_Ip_TimestampType timestamp;

	timestamp.secondsHi = 0;
	timestamp.seconds= Base->MAC_AUXILIARY_TIMESTAMP_SECONDS;
	timestamp.nanoseconds = Base->MAC_AUXILIARY_TIMESTAMP_NANOSECONDS;

	return timestamp;
}
#endif

#if ((ETH_PHC_PPSOUT_IRQ_ENABLED == STD_ON) || (ETH_PHC_PPSIN_IRQ_ENABLED == STD_ON))
/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_TimestampIRQHandler
 * Description   : handle DWMAC timestamp interrupt.
 *
 *END**************************************************************************/
void DWMAC_TimestampIRQHandler(uint32 instance)
{
	uint32 Snapshot_Number = 0;
	Dwmac_Ip_TimestampType timestamp;
	DWMAC_Type * Base = Dwmac_apxBases[instance];
	uint32 IrqStatus = Base->MAC_INTERRUPT_STATUS;
	uint32 TimestampSubIrqStatus = Base->MAC_TIMESTAMP_STATUS;

	/* check whole timestamp irq status */
	if (IrqStatus & DWMAC_MAC_INTERRUPT_STATUS_TSIS_MASK) {
		/* check timestamp ppsout[0-3] target irq substatus */
		if (NULL_PTR != Dwmac_apxState[instance]->PPSoutCallback) {
			if(TimestampSubIrqStatus & DWMAC_MAC_TIMESTAMP_STATUS_TSTARGT0_MASK){
				Dwmac_apxState[instance]->PPSoutCallback(instance, 0);
			}
			if(TimestampSubIrqStatus & DWMAC_MAC_TIMESTAMP_STATUS_TSTARGT1_MASK){
				Dwmac_apxState[instance]->PPSoutCallback(instance, 1);
			}
			if(TimestampSubIrqStatus & DWMAC_MAC_TIMESTAMP_STATUS_TSTARGT2_MASK){
				Dwmac_apxState[instance]->PPSoutCallback(instance, 2);
			}
			if(TimestampSubIrqStatus & DWMAC_MAC_TIMESTAMP_STATUS_TSTARGT3_MASK){
				Dwmac_apxState[instance]->PPSoutCallback(instance, 3);
			}
		}

		Snapshot_Number = (Base->MAC_TIMESTAMP_STATUS
			& DWMAC_MAC_TIMESTAMP_STATUS_ATSNS_MASK) >> DWMAC_MAC_TIMESTAMP_STATUS_ATSNS_SHIFT;

		/* check catch ppsin snapshot num */
		while ((Snapshot_Number--) != 0) {
			timestamp = DWMAC_PPSinSnapshotGet(instance);
			//printf("Catch PPSin signal's snapshot is %us-%uns\n", timestamp.seconds, timestamp.nanoseconds);
			if(NULL_PTR != Dwmac_apxState[instance]->PPSinCallback){
				//sPPSinIrqCallback(timestamp);
				Dwmac_apxState[instance]->PPSinCallback(instance, timestamp);
			}
		}
	}
}
#endif

#if (ETH_PHC_PPS_API == STD_ON)
boolean DWMAC_PPSOutIsBusy(DWMAC_Type * Base, uint32 ChIndex){
	uint32 tnes = 0;
	//DWMAC_Type * Base = Dwmac_apxBases[instance];
	switch(ChIndex){
		case 0:
			tnes = Base->MAC_PPS0_TARGET_TIME_NANOSECONDS;
			if(tnes & DWMAC_MAC_PPS0_TARGET_TIME_NANOSECONDS_TRGTBUSY0_MASK){
				return TRUE;
			}
		case 1:
			tnes = Base->MAC_PPS1_TARGET_TIME_NANOSECONDS;
			if(tnes & DWMAC_MAC_PPS1_TARGET_TIME_NANOSECONDS_TRGTBUSY1_MASK){
				return TRUE;
			}
		case 2:
			tnes = Base->MAC_PPS2_TARGET_TIME_NANOSECONDS;
			if(tnes & DWMAC_MAC_PPS2_TARGET_TIME_NANOSECONDS_TRGTBUSY2_MASK){
				return TRUE;
			}
		case 3:
			tnes = Base->MAC_PPS3_TARGET_TIME_NANOSECONDS;
			if(tnes & DWMAC_MAC_PPS3_TARGET_TIME_NANOSECONDS_TRGTBUSY3_MASK){
				return TRUE;
			}
		default:
			break;
	}

	return FALSE;
}

Dwmac_Ip_StatusType DWMAC_PPSOutputTimeSet(DWMAC_Type * Base, uint32 ChIdx,
										Dwmac_Ip_TimestampType StartTime,
										Dwmac_Ip_TimestampType PeriodTime){
	//DWMAC_Type * Base = Dwmac_apxBases[instance];
	uint32 Sub_Sec_Inc = 0;
	uint32 Systime_Flags = 0;
	uint64 period;
	uint32 width;

	Sub_Sec_Inc = Base->MAC_SUB_SECOND_INCREMENT;
	Sub_Sec_Inc = (Sub_Sec_Inc & DWMAC_MAC_SUB_SECOND_INCREMENT_SSINC_MASK) >> DWMAC_MAC_SUB_SECOND_INCREMENT_SSINC_SHIFT;
	if (0 == Sub_Sec_Inc) {
		return DWMAC_STATUS_ERROR;
	}

	Systime_Flags = (Base->MAC_TIMESTAMP_CONTROL & DWMAC_MAC_TIMESTAMP_CONTROL_TSCTRLSSR_MASK) >> DWMAC_MAC_TIMESTAMP_CONTROL_TSCTRLSSR_SHIFT;

	/* config start time */
	if (!(Systime_Flags)) {
		StartTime.nanoseconds = (StartTime.nanoseconds * 1000) / 465;
	}

	period = PeriodTime.seconds * 1000000000UL + PeriodTime.nanoseconds;
	period /= Sub_Sec_Inc;
	width = period >> 1;

	if ((period <= 1) || (width <= 1)) {
		return DWMAC_STATUS_ERROR;
	}

	switch (ChIdx) {
		case 0:
			Base->MAC_PPS0_TARGET_TIME_SECONDS = StartTime.seconds;
			Base->MAC_PPS0_TARGET_TIME_NANOSECONDS = StartTime.nanoseconds;
			Base->MAC_PPS0_INTERVAL = period - 1;
			Base->MAC_PPS0_WIDTH = width - 1;
			break;
		case 1:
			Base->MAC_PPS1_TARGET_TIME_SECONDS = StartTime.seconds;
			Base->MAC_PPS1_TARGET_TIME_NANOSECONDS = StartTime.nanoseconds;
			Base->MAC_PPS1_INTERVAL = period - 1;
			Base->MAC_PPS1_WIDTH = width - 1;
			break;
		case 2:
			Base->MAC_PPS2_TARGET_TIME_SECONDS = StartTime.seconds;
			Base->MAC_PPS2_TARGET_TIME_NANOSECONDS = StartTime.nanoseconds;
			Base->MAC_PPS2_INTERVAL = period - 1;
			Base->MAC_PPS2_WIDTH = width - 1;
			break;
		case 3:
			Base->MAC_PPS3_TARGET_TIME_SECONDS = StartTime.seconds;
			Base->MAC_PPS3_TARGET_TIME_NANOSECONDS = StartTime.nanoseconds;
			Base->MAC_PPS3_INTERVAL = period - 1;
			Base->MAC_PPS3_WIDTH = width - 1;
			break;
		default:
			return DWMAC_STATUS_ERROR;
	}

	return DWMAC_STATUS_SUCCESS;
}

Dwmac_Ip_StatusType DWMAC_PPSOutputSet(DWMAC_Type * Base,
										boolean on,
										uint32 PPS_Chan) {
	//DWMAC_Type * Base = Dwmac_apxBases[0];
	uint32 PPS_Mask = 0;
	uint32 Trgt_Model_Shift = 0;
	uint32 PPS_Cmd_Shift = 0;
	uint32 PPS_Ctrl_Status = 0;

	switch (PPS_Chan) {
		case 0:
			PPS_Mask = DWMAC_MAC_PPS_CONTROL_PPSCTRL_PPSCMD_MASK |
					DWMAC_MAC_PPS_CONTROL_PPSEN0_MASK |
					DWMAC_MAC_PPS_CONTROL_TRGTMODSEL0_MASK |
					DWMAC_MAC_PPS_CONTROL_MCGREN0_MASK;
			PPS_Cmd_Shift = DWMAC_MAC_PPS_CONTROL_PPSCTRL_PPSCMD_SHIFT;
			Trgt_Model_Shift = DWMAC_MAC_PPS_CONTROL_TRGTMODSEL0_SHIFT;
			break;
		case 1:
			PPS_Mask = DWMAC_MAC_PPS_CONTROL_PPSCMD1_MASK |
					DWMAC_MAC_PPS_CONTROL_TRGTMODSEL1_MASK |
					DWMAC_MAC_PPS_CONTROL_MCGREN1_MASK;
			PPS_Cmd_Shift = DWMAC_MAC_PPS_CONTROL_PPSCMD1_SHIFT;
			Trgt_Model_Shift = DWMAC_MAC_PPS_CONTROL_TRGTMODSEL1_SHIFT;
			break;
		case 2:
			PPS_Mask = DWMAC_MAC_PPS_CONTROL_PPSCMD2_MASK |
					DWMAC_MAC_PPS_CONTROL_TRGTMODSEL2_MASK |
					DWMAC_MAC_PPS_CONTROL_MCGREN2_MASK;
			PPS_Cmd_Shift = DWMAC_MAC_PPS_CONTROL_PPSCMD2_SHIFT;
			Trgt_Model_Shift = DWMAC_MAC_PPS_CONTROL_TRGTMODSEL2_SHIFT;
			break;
		case 3:
			PPS_Mask = DWMAC_MAC_PPS_CONTROL_PPSCMD3_MASK |
					DWMAC_MAC_PPS_CONTROL_TRGTMODSEL3_MASK |
					DWMAC_MAC_PPS_CONTROL_MCGREN3_MASK;
			PPS_Cmd_Shift = DWMAC_MAC_PPS_CONTROL_PPSCMD3_SHIFT;
			Trgt_Model_Shift = DWMAC_MAC_PPS_CONTROL_TRGTMODSEL3_SHIFT;
			break;
		default:
			return DWMAC_STATUS_ERROR;
	}

	PPS_Ctrl_Status = Base->MAC_PPS_CONTROL;
	PPS_Ctrl_Status &= ~PPS_Mask;

	if (TRUE != on) {
		PPS_Ctrl_Status |= 0x3 << Trgt_Model_Shift;
		PPS_Ctrl_Status |= 0x5 << PPS_Cmd_Shift;
		PPS_Ctrl_Status |= DWMAC_MAC_PPS_CONTROL_PPSEN0_MASK;
		Base->MAC_PPS_CONTROL = PPS_Ctrl_Status;
		return DWMAC_STATUS_SUCCESS;
	}

	/* enable target time status */
	PPS_Ctrl_Status |= 0x2 << Trgt_Model_Shift;
	PPS_Ctrl_Status |= DWMAC_MAC_PPS_CONTROL_PPSEN0_MASK;
	Base->MAC_PPS_CONTROL = PPS_Ctrl_Status;

	/* enable ppsout */
	PPS_Ctrl_Status |= 0x2 << PPS_Cmd_Shift;
	Base->MAC_PPS_CONTROL = PPS_Ctrl_Status;

	return DWMAC_STATUS_SUCCESS;
}

Dwmac_Ip_StatusType DWMAC_CatchInputPPSConfig(DWMAC_Type* Base,
								DWMAC_Ip_ExternPPSCatchType index,
								boolean on){
	uint32 Acr_Value = 0;
	//uint32 Reg_Value = 0;
	//DWMAC_Type * Base = Dwmac_apxBases[instance];
	uint32 Snap_Mask = DWMAC_MAC_AUXILIARY_CONTROL_ATSEN0_MASK |
					DWMAC_MAC_AUXILIARY_CONTROL_ATSEN1_MASK |
					DWMAC_MAC_AUXILIARY_CONTROL_ATSEN2_MASK |
					DWMAC_MAC_AUXILIARY_CONTROL_ATSEN3_MASK;

	Acr_Value = Base->MAC_AUXILIARY_CONTROL;
	Acr_Value &= ~Snap_Mask;
	if (on != TRUE) {
		/* close all pps input catch process */
		Base->MAC_AUXILIARY_CONTROL = Acr_Value;
		return DWMAC_STATUS_SUCCESS;
	}

	//Reg_Value = REG_READ32(0x601000 + 0x1a0);
	switch(index){
		case 0:
			Acr_Value |= DWMAC_MAC_AUXILIARY_CONTROL_ATSEN0_MASK;
			break;
		case 1:
			Acr_Value |= DWMAC_MAC_AUXILIARY_CONTROL_ATSEN1_MASK;
			break;
		case 2:
			Acr_Value |= DWMAC_MAC_AUXILIARY_CONTROL_ATSEN2_MASK;
			break;
		case 3:
			Acr_Value |= DWMAC_MAC_AUXILIARY_CONTROL_ATSEN3_MASK;
			//Reg_Value |= 1 << 4;
			//REG_WRITE32(0x601000 + 0x1a0, Reg_Value);
			break;
		case 4:
			Acr_Value |= DWMAC_MAC_AUXILIARY_CONTROL_ATSEN3_MASK;
			//Reg_Value &= ~(1 << 4);
			//REG_WRITE32(0x601000 + 0x1a0, Reg_Value);
			break;
		default:
			return DWMAC_STATUS_ERROR;
	}

	Base->MAC_AUXILIARY_CONTROL = Acr_Value;

	return DWMAC_STATUS_SUCCESS;
}
#endif

#define ETH_STOP_SEC_CODE
#include "Eth_MemMap.h"


#ifdef __cplusplus
}
#endif
/** @} */
