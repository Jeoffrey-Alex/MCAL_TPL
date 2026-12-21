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

#ifndef DWMAC_IP_HW_ACCESS_H
#define DWMAC_IP_HW_ACCESS_H

/**
*   @file
*
*   @internal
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
#include "Dwmac_Ip.h"
#include "Dwmac_Ip_Device_Registers.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define DWMAC_IP_HW_ACCESS_VENDOR_ID                    212
#define DWMAC_IP_HW_ACCESS_AR_RELEASE_MAJOR_VERSION     4
#define DWMAC_IP_HW_ACCESS_AR_RELEASE_MINOR_VERSION     4
#define DWMAC_IP_HW_ACCESS_AR_RELEASE_REVISION_VERSION  0
#define DWMAC_IP_HW_ACCESS_SW_MAJOR_VERSION             1
#define DWMAC_IP_HW_ACCESS_SW_MINOR_VERSION             0
#define DWMAC_IP_HW_ACCESS_SW_PATCH_VERSION             5

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Checks against Dwmac_Ip.h */
#if (DWMAC_IP_HW_ACCESS_VENDOR_ID != DWMAC_IP_VENDOR_ID)
	#error "Dwmac_Ip_Hw_Access.h and Dwmac_Ip.h have different vendor ids"
#endif
#if (( DWMAC_IP_HW_ACCESS_AR_RELEASE_MAJOR_VERSION    != DWMAC_IP_AR_RELEASE_MAJOR_VERSION) || \
	( DWMAC_IP_HW_ACCESS_AR_RELEASE_MINOR_VERSION    != DWMAC_IP_AR_RELEASE_MINOR_VERSION) || \
	( DWMAC_IP_HW_ACCESS_AR_RELEASE_REVISION_VERSION != DWMAC_IP_AR_RELEASE_REVISION_VERSION))
	#error "AUTOSAR Version Numbers of Dwmac_Ip_Hw_Access.h and Dwmac_Ip.h are different"
#endif
#if (( DWMAC_IP_HW_ACCESS_SW_MAJOR_VERSION != DWMAC_IP_SW_MAJOR_VERSION) || \
	( DWMAC_IP_HW_ACCESS_SW_MINOR_VERSION != DWMAC_IP_SW_MINOR_VERSION) || \
	( DWMAC_IP_HW_ACCESS_SW_PATCH_VERSION != DWMAC_IP_SW_PATCH_VERSION))
	#error "Software Version Numbers of Dwmac_Ip_Hw_Access.h and Dwmac_Ip.h are different"
#endif

/* Checks against Dwmac_Ip_Device_Registers.h */
#if (DWMAC_IP_HW_ACCESS_VENDOR_ID != DWMAC_IP_DEVICE_REGISTERS_VENDOR_ID)
	#error "Dwmac_Ip_Hw_Access.h and Dwmac_Ip_Device_Registers.h have different vendor ids"
#endif
#if (( DWMAC_IP_HW_ACCESS_AR_RELEASE_MAJOR_VERSION    != DWMAC_IP_DEVICE_REGISTERS_AR_RELEASE_MAJOR_VERSION) || \
	( DWMAC_IP_HW_ACCESS_AR_RELEASE_MINOR_VERSION    != DWMAC_IP_DEVICE_REGISTERS_AR_RELEASE_MINOR_VERSION) || \
	( DWMAC_IP_HW_ACCESS_AR_RELEASE_REVISION_VERSION != DWMAC_IP_DEVICE_REGISTERS_AR_RELEASE_REVISION_VERSION))
	#error "AUTOSAR Version Numbers of Dwmac_Ip_Hw_Access.h and Dwmac_Ip_Device_Registers.h are different"
#endif
#if (( DWMAC_IP_HW_ACCESS_SW_MAJOR_VERSION != DWMAC_IP_DEVICE_REGISTERS_SW_MAJOR_VERSION) || \
	( DWMAC_IP_HW_ACCESS_SW_MINOR_VERSION != DWMAC_IP_DEVICE_REGISTERS_SW_MINOR_VERSION) || \
	( DWMAC_IP_HW_ACCESS_SW_PATCH_VERSION != DWMAC_IP_DEVICE_REGISTERS_SW_PATCH_VERSION))
	#error "Software Version Numbers of Dwmac_Ip_Hw_Access.h and Dwmac_Ip_Device_Registers.h are different"
#endif

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*!
 * @brief Management Frame operation type
 */
typedef enum
{
	DWMAC_MMFR_OP_WRITE = 0U,
	DWMAC_MMFR_OP_READ
} Dwmac_Ip_MmfrOpType;

/*!
 * @brief Management Frame information
 */
typedef struct
{
	uint8 PhysAddr;
	uint16 PhysReg;
	uint16 MmdAddr;
	Dwmac_Ip_MmfrOpType OpFrameType;
	uint16 FrameData;
	boolean SupportedClause45;
} Dwmac_Ip_ManagementInfo;

/*******************************************************************************
 * Variables
 ******************************************************************************/
#define ETH_START_SEC_CONST_UNSPECIFIED
#include "Eth_MemMap.h"

extern DWMAC_Type * const Dwmac_apxBases[FEATURE_DWMAC_NUM_INSTANCES];

extern Dwmac_Ip_ChannelType * const Dwmac_apxChBases[FEATURE_DWMAC_NUM_INSTANCES][FEATURE_DWMAC_NUM_CHANNELS];

extern Dwmac_Ip_QueueType * const Dwmac_apxQueueBases[FEATURE_DWMAC_NUM_INSTANCES][FEATURE_DWMAC_NUM_QUEUES];

#define ETH_STOP_SEC_CONST_UNSPECIFIED
#include "Eth_MemMap.h"

#define ETH_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Eth_MemMap.h"

extern Dwmac_Ip_StateType *Dwmac_apxState[FEATURE_DWMAC_NUM_INSTANCES];

#define ETH_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Eth_MemMap.h"

/*******************************************************************************
 * API
 ******************************************************************************/
#define ETH_START_SEC_CODE
#include "Eth_MemMap.h"

/*!
 * @brief Adds an entry to the hash table filter.
 *
 * @param[in] Base The base address of the module
 * @param[in] Crc The CRC of a hardware address
 */
void DWMAC_AddToHashTable(const DWMAC_Type * Base,
						 uint32 Crc);

/*!
 * @brief Removes an entry from the hash table filter.
 *
 * @param[in] Base The base address of the module
 * @param[in] Crc The CRC of a hardware address
 */
void DWMAC_RemoveFromHashTable(const DWMAC_Type * Base,
							  uint32 Crc);

/*!
 * @brief Adds a VLAN tag to the VLAN hash table filter.
 *
 * @param[in] Base The base address of the module
 * @param[in] Crc  The CRC of a VLAN tag
 */
void DWMAC_AddVlanToHashTable(DWMAC_Type * Base,
							 uint32 Crc);

/*!
 * @brief Removes VLAN tag from the VLAN hash table filter.
 *
 * @param[in] Base The base address of the module
 * @param[in] Crc  The CRC of a VLAN tag
 */
void DWMAC_RemoveVlanFromHashTable(DWMAC_Type * Base,
								  uint32 Crc);

/*!
 * @brief Writes an MII management frame.
 *
 * @param[in] Base The base address of the module
 * @param[in] ManageInfo contains some information:
 *  physAddr The address of the PHY
 *  physReg The address of the register to be accessed
 *  MmdAddr For clause 45, selects the device (MMD)
 *  OpFrameType The operation type (read/write)
 *  FrameData Data to be written, ignored if the operation is a read one
 *  SupportedClause45 True if the management frame is a clause 45 one, false for clause 22
 * @param[in] TimeoutUs Timeout for the management operation (in microseconds)
 * @retval DWMAC_STATUS_SUCCESS The operation completed successfully.
 * @retval DWMAC_STATUS_TIMEOUT The specified timeout expired before completing the operation.
 */
Dwmac_Ip_StatusType DWMAC_WriteManagementFrame(DWMAC_Type * Base,
											 const Dwmac_Ip_ManagementInfo *ManageInfo,
											 uint32 TimeoutUs);

/*!
 * @brief Reads the data field of a MII management frame.
 *
 * @param[in] base The base address of the module
 * @return The read data
 */
static inline uint16 DWMAC_ReadManagementFrameData(const DWMAC_Type * Base)
{
	return (uint16)(Base->MAC_MDIO_DATA & DWMAC_MAC_MDIO_DATA_GD_MASK);
}

/*!
 * @brief Handler for DWMAC common interrupts.
 *
 * This handler invokes the installed callback, if available, and clears the
 * interrupt flags.
 *
 * @param[in] Instance Instance number
 */
void DWMAC_CommonIRQHandler(uint32 Instance);

/*!
 * @brief Handler for DWMAC receive interrupts.
 *
 * This handler invokes the installed callback, if available, and clears the
 * interrupt flags.
 *
 * @param[in] Instance Instance number
 * @param[in] Channel  Channel number
 */
void DWMAC_RxIRQHandler(uint32 Instance,
					   uint32 Channel);

/*!
 * @brief Handler for DWMAC transmit interrupts.
 *
 * This handler invokes the installed callback, if available, and clears the
 * interrupt flags.
 *
 * @param[in] Instance Instance number
 * @param[in] Channel Channel number
 */
void DWMAC_TxIRQHandler(uint32 Instance,
					   uint32 Channel);

/*!
 * @brief Gets the power state
 *
 * @param[in] Base   The base address of the module
 * @return  The power state of the controller
 */
Dwmac_Ip_PowerStateType DWMAC_GetPowerState(const DWMAC_Type * Base);

/*!
 * @brief Sets the power state
 *
 * @param[in] base       The base address of the module
 * @param[in] powerState The power state to transition into
 */
void DWMAC_SetPowerState(DWMAC_Type * Base, Dwmac_Ip_PowerStateType PowerState);

/*!
 * @brief Sets the speed of the MII interface.
 *
 * @param[in] base  The base address of the module
 * @param[in] speed The MII speed
 */
void DWMAC_SetSpeed(DWMAC_Type * Base, Dwmac_Ip_SpeedType Speed);

/*!
 * @brief Sets the Tx scheduling algorithm.
 *
 * @param[in] base    The base address of the module
 * @param[in] channel Channel number
 */
void DWMAC_SetSchedAlg(DWMAC_Type * Base, Dwmac_Ip_TxSchedAlgoType SchedAlgo);

/*!
 * @brief Sets the weight or idle slope credit for a specific Tx Queue.
 *
 * @param[in] queueBase  The base address of the Tx Queue
 * @param[in] weight     Queue weight or idle slope credit
 */
void DWMAC_SetTxQueueQuantumWeight(Dwmac_Ip_QueueType * QueueBase,
								  uint32 Weight);

/*!
 * @brief Sets the send slope, high credit and low credit for a specific Tx Queue
 *
 * @param[in] queueBase         The base address of the Tx Queue
 * @param[in] sendSlopeCredit   Queue send slope credit
 * @param[in] highCredit        Queue high credit limit
 * @param[in] lowCredit         Queue low credit limit
 */
void DWMAC_SetTxQueueCreditBasedShaper(Dwmac_Ip_QueueType * QueueBase,
									  uint32 SendSlopeCredit,
									  uint32 HighCredit,
									  sint32 LowCredit);

/*!
 * @brief Sets the operation mode for a Tx Queue.
 *
 * @param[in] queueBase  The base address of the Tx Queue
 * @param[in] queueMode  The operation mode of the Tx Queue
 * @param[in] queueSize  Queue size in blocks of 256 bytes
 */
void DWMAC_SetTxQueueOperationMode(Dwmac_Ip_QueueType * QueueBase,
								  Dwmac_Ip_OperationModeType QueueMode,
								  uint32 QueueSize);

/*!
 * @brief Enable store and forward for a specific Tx Queue.
 * @param[in] queueBase  The base address of the Tx Queue
 */
void DWMAC_SetTxStoreAndForward(Dwmac_Ip_QueueType * QueueBase);

/*!
 * @brief Sets the Tx threshold value.
 *
 * @param[in] queueBase       The base address of the Tx Queue
 * @param[in] thresholdValue  Threshold value
 */
void DWMAC_SetTxThreshold(Dwmac_Ip_QueueType * QueueBase,
						 Dwmac_Ip_TxThresholdType ThresholdValue);

/*!
 * @brief Enables the given Rx Queue for generic traffic with the given VLAN priorities.
 *
 * @param[in] base         The base address of the module
 * @param[in] priorityMask VLAN priorities
 * @param[in] queueNum     Number of the queue
 */
void DWMAC_EnableRxQueue(DWMAC_Type * Base,
						uint8 PriorityMask,
						uint8 QueueNum);

/*!
 * @brief Sets the operation mode for an Rx Queue
 *
 * @param[in] queueBase  The base address of the Rx Queue
 * @param[in] queueSize  Queue size in blocks of 256 bytes
 */
void DWMAC_SetRxQueueOperationMode(Dwmac_Ip_QueueType * QueueBase,
								  uint32 QueueSize);

/*!
 * @brief Sets the DMA channel mapping for Rx queues.
 *
 * @param[in] base       The base address of the module
 * @param[in] queuesNum  Number of queues
 */
void DWMAC_SetRxQueuesDmaChMap(DWMAC_Type * Base,
							  uint8 QueuesNum);

/*!
 * @brief Sets VLAN Tag inverse match.
 *
 * @param[in] base The base address of the module
 * @param[in] enable   Enables/Disables VLAN Tag inverse filtering
 */
void DWMAC_SetVlanTagInvMatch(DWMAC_Type * Base, boolean Enable);

/*!
 * @brief Sets MAC_VLAN_Tag_Data register with Rx matching relevant data.
 *
 * @param[in] base     The base address of the module
 * @param[in] enable   Enables/Disables VLAN Tag inverse filtering
 */
void DWMAC_SetVlanTagDataRxMatch(DWMAC_Type * Base,
								boolean EnInnerVlanMatch,
								boolean EnSvlanMatch,
								boolean DisVlanTypeMatch,
								boolean En12bitMatch);

/*!
 * @brief Read a VLAN Tag Rx filter.
 *
 * @param[in]  base               The base address of the module
 * @param[in]  filterIdx          Index of the VLAN filter
 * @param[in]  timeoutUs          Timeout value (in microseconds)
 * @param[out] vlanTag            Vlan Tag configured for the selcted Rx filter
 * @retval DWMAC_STATUS_SUCCESS    The filter was successfully read.
 * @retval DWMAC_STATUS_TIMEOUT    The filter could not be read before expiration
 *                                of timeout.
 */
Dwmac_Ip_StatusType DWMAC_ReadVlanTagRxFilter(DWMAC_Type * Base,
										   uint8 FilterIdx,
										   uint16 * VlanTag);

void DWMAC_TimestampIRQHandler(uint32 instance);

boolean DWMAC_PPSOutIsBusy(DWMAC_Type * Base, uint32 ChIndex);
Dwmac_Ip_StatusType DWMAC_PPSOutputTimeSet(DWMAC_Type * Base,
										uint32 ChIdx,
										Dwmac_Ip_TimestampType StartTime,
										Dwmac_Ip_TimestampType PeriodTime);
Dwmac_Ip_StatusType DWMAC_PPSOutputSet(DWMAC_Type * Base,
										boolean on,
										uint32 PPS_Chan);
Dwmac_Ip_StatusType DWMAC_CatchInputPPSConfig(DWMAC_Type * Base,
											DWMAC_Ip_ExternPPSCatchType index,
											boolean on);


#define ETH_STOP_SEC_CODE
#include "Eth_MemMap.h"


#ifdef __cplusplus
}
#endif

/** @} */

#endif /* DWMAC_IP_HW_ACCESS_H */
