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

#ifndef DWMAC_IP_H
#define DWMAC_IP_H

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
#include "Dwmac_Ip_Types.h"
#include "Dwmac_Ip_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define DWMAC_IP_VENDOR_ID                      212
#define DWMAC_IP_AR_RELEASE_MAJOR_VERSION       4
#define DWMAC_IP_AR_RELEASE_MINOR_VERSION       4
#define DWMAC_IP_AR_RELEASE_REVISION_VERSION    0
#define DWMAC_IP_SW_MAJOR_VERSION               1
#define DWMAC_IP_SW_MINOR_VERSION               0
#define DWMAC_IP_SW_PATCH_VERSION               5

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Checks against Dwmac_Ip_Types.h */
#if (DWMAC_IP_VENDOR_ID != DWMAC_IP_TYPES_VENDOR_ID)
	#error "Dwmac_Ip.h and Dwmac_Ip_Types.h have different vendor ids"
#endif
#if (( DWMAC_IP_AR_RELEASE_MAJOR_VERSION    != DWMAC_IP_TYPES_AR_RELEASE_MAJOR_VERSION) || \
	( DWMAC_IP_AR_RELEASE_MINOR_VERSION    != DWMAC_IP_TYPES_AR_RELEASE_MINOR_VERSION) || \
	( DWMAC_IP_AR_RELEASE_REVISION_VERSION != DWMAC_IP_TYPES_AR_RELEASE_REVISION_VERSION))
	#error "AUTOSAR Version Numbers of Dwmac_Ip.h and Dwmac_Ip_Types.h are different"
#endif
#if (( DWMAC_IP_SW_MAJOR_VERSION != DWMAC_IP_TYPES_SW_MAJOR_VERSION) || \
	( DWMAC_IP_SW_MINOR_VERSION != DWMAC_IP_TYPES_SW_MINOR_VERSION) || \
	( DWMAC_IP_SW_PATCH_VERSION != DWMAC_IP_TYPES_SW_PATCH_VERSION))
	#error "Software Version Numbers of Dwmac_Ip.h and Dwmac_Ip_Types.h are different"
#endif

/* Checks against Dwmac_Ip_Cfg.h */
#if (DWMAC_IP_VENDOR_ID != DWMAC_IP_CFG_VENDOR_ID)
	#error "Dwmac_Ip.h and Dwmac_Ip_Cfg.h have different vendor ids"
#endif
#if (( DWMAC_IP_AR_RELEASE_MAJOR_VERSION    != DWMAC_IP_CFG_AR_RELEASE_MAJOR_VERSION) || \
	( DWMAC_IP_AR_RELEASE_MINOR_VERSION    != DWMAC_IP_CFG_AR_RELEASE_MINOR_VERSION) || \
	( DWMAC_IP_AR_RELEASE_REVISION_VERSION != DWMAC_IP_CFG_AR_RELEASE_REVISION_VERSION))
	#error "AUTOSAR Version Numbers of Dwmac_Ip.h and Dwmac_Ip_Cfg.h are different"
#endif
#if (( DWMAC_IP_SW_MAJOR_VERSION != DWMAC_IP_CFG_SW_MAJOR_VERSION) || \
	( DWMAC_IP_SW_MINOR_VERSION != DWMAC_IP_CFG_SW_MINOR_VERSION) || \
	( DWMAC_IP_SW_PATCH_VERSION != DWMAC_IP_CFG_SW_PATCH_VERSION))
	#error "Software Version Numbers of Dwmac_Ip.h and Dwmac_Ip_Cfg.h are different"
#endif


/*******************************************************************************
 * GLOBAL VARIABLE DECLARATIONS
 ******************************************************************************/
#define ETH_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eth_MemMap.h"

DWMAC_CONFIG_EXT

#define ETH_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eth_MemMap.h"

/*******************************************************************************
 * API
 ******************************************************************************/
#define ETH_START_SEC_CODE
#include "Eth_MemMap.h"

/*!
 * @name Initialization and De-initialization
 * @{
 */

/*!
 * @brief Initializes the DWMAC module
 *
 * This function initializes and enables the DWMAC module, configuring receive and transmit control
 * settings, the receive and transmit descriptors rings, and the MAC physical address.
 *
 * Note: All untagged packets will be received by ring 0 (zero). VLAN tagged
 * packets are routed depending on the VLAN Tag Priority field according to
 * the provided configuration.
 *
 * @param[in] instance Instance number
 * @param[in] config Pointer to the module configuration structure
 *
 * @retval DWMAC_STATUS_SUCCESS The initialization was successful.
 * @retval DWMAC_STATUS_TIMEOUT The DMA subsystem reset could not complete.
 */
Dwmac_Ip_StatusType Dwmac_Ip_Init(uint8 Instance,
								const Dwmac_CtrlConfigType *Config);

/*!
 * @brief Deinitializes the DWMAC module
 *
 * This function disables the interrupts and then disables the DWMAC module.
 *
 * @param[in] instance Instance number
 */
void Dwmac_Ip_Deinit(uint8 Instance);

/*!
 * @brief Gets the current power state of the DWMAC module
 *
 * @param[in] instance Instance number
 * @return Dwmac_Ip_PowerStateType The power state of the controller
 */
Dwmac_Ip_PowerStateType Dwmac_Ip_GetPowerState(uint8 Instance);

/*!
 * @brief Sets the power state of the DWMAC module
 *
 * @param[in] instance   Instance number
 * @param[in] powerState Power state to transition into
 */
void Dwmac_Ip_SetPowerState(uint8 Instance, Dwmac_Ip_PowerStateType PowerState);

/*!
 * @brief Enables all configured transmit and receive buffers and then enables the controller
 *
 * @param[in] instance   Instance number
 */
void Dwmac_Ip_EnableController(uint8 Instance);

/*!
 * @brief Disables the controller and resets all the configured transmit and receive buffers
 *
 * Warning: This function ignores all pending transmission and reception requests
 *
 * @param[in] instance   Instance number
 *
 * @retval DWMAC_STATUS_SUCCESS Tthe controller was successfully disabled.
 * @retval DWMAC_STATUS_TIMEOUT Tthe underlying MTL queues could not be flushed.
 */
Dwmac_Ip_StatusType Dwmac_Ip_DisableController(uint8 Instance);

/*!
 * @brief Sets the speed of the MII interface
 *
 * @param[in] instance Instance number
 * @param[in] speed MII speed
 */
void Dwmac_Ip_SetSpeed(uint8 Instance, Dwmac_Ip_SpeedType Speed);

/*!
 * @brief Provides a transmit buffer to be used by the application for transmission.
 *
 * This function provides an internal buffer which can further be used by the application
 * to store the transmit data.
 *
 * Note: The buffer will be marked as locked and won't be released until after a call to
 * Dwmac_Ip_GetTransmitStatus for the same buffer returns DWMAC_STATUS_SUCCESS.
 *
 * Important: The driver does not ensure synchronization between different threads trying
 * to get a buffer at the same time. This synchronization shall be implemented by the
 * application.
 *
 * @param[in]     instance Instance number
 * @param[in]     ring   Ring number
 * @param[in,out] buff   In:  Buffer containing the desired length
 *                       Out: Buffer containing the granted length or available length in case of overflow.
 * @param[out]    buffId Index of the buffer (descriptor) within the ring.
 *                       If this information is not needed, this parameter should be NULL_PTR.
 * @retval DWMAC_STATUS_SUCCESS The buffer has been succesfully locked.
 * @retval DWMAC_STATUS_TX_BUFF_BUSY All buffers are currently in use.
 * @retval DWMAC_STATUS_TX_BUFF_OVERFLOW The requested buffer length cannot be granted.
 */
Dwmac_Ip_StatusType Dwmac_Ip_GetTxBuff(uint8 Instance,
									 uint8 Ring,
									 Dwmac_Ip_BufferType * Buff,
									 uint16 * BuffId);

/*!
 * @brief Sends an Ethernet frame
 *
 * This function sends an Ethernet frame, contained in the buffer received as parameter.
 *
 * Note: Since the transmission of the frame is not complete when this function returns,
 * the application must not change/alter/re-use the provided buffer until after a call
 * to Dwmac_Ip_GetTransmitStatus for the same buffer returns DWMAC_STATUS_SUCCESS.
 *
 * Important: The driver does not ensure synchronization between different threads trying
 * to send a frame at the same time. This synchronization shall be implemented by the
 * application.
 *
 * @param[in] instance Instance number
 * @param[in] ring The ring number
 * @param[in] buff The buffer containing the frame
 * @param[in] options Configuration options applicable to this buffer's transmission only.
 * Can be NULL_PTR, if no special option is required.
 * @retval DWMAC_STATUS_SUCCESS       The frame was successfully enqueued for transmission.
 * @retval DWMAC_STATUS_TX_QUEUE_FULL There is no available space for the frame in the queue.
 */
Dwmac_Ip_StatusType Dwmac_Ip_SendFrame(uint8 Instance,
									 uint8 Ring,
									 const Dwmac_Ip_BufferType * Buff,
									 const Dwmac_Ip_TxOptionsType * Options);

/*!
 * @brief Reads a received Ethernet frame
 *
 * This function reads the first received Ethernet frame in the Rx queue. The buffer received
 * as parameter will be updated by the driver and the .data field will point to a memory area
 * containing the frame data.
 *
 * Note: Once the application finished processing the buffer, it could be reused by the
 * driver for further receptions by invoking Dwmac_Ip_ProvideRxBuff.
 *
 * Important: The driver does not ensure synchronization between different threads trying
 * to read a frame at the same time. This synchronization shall be implemented by the
 * application.
 *
 * @param[in]  instance Instance number
 * @param[in]  ring The ring number
 * @param[out] buff The buffer containing the frame
 * @param[out] info Enhanced information related to the data contained by this receive buffer.
 * If this information is not needed, this parameter should be NULL_PTR.
 * @retval DWMAC_STATUS_SUCCESS        A frame was successfully read.
 * @retval DWMAC_STATUS_RX_QUEUE_EMPTY There is no available frame in the queue.
 */
Dwmac_Ip_StatusType Dwmac_Ip_ReadFrame(uint8 Instance,
									 uint8 Ring,
									 Dwmac_Ip_BufferType * Buff,
									 Dwmac_Ip_RxInfoType * Info);

/*!
 * @brief Provides a receive buffer to be used by the driver for reception.
 *
 * This function provides a buffer which can further be used by the reception mechanism
 * in order to store the received data.
 *
 * Note: The application can either provide a buffer previously obtained in a Dwmac_Ip_ReadFrame
 * call (when it is no longer needed after being fully processed), or allocate a new buffer.
 * The former approach is recommended as it has a simpler usage model and re-uses the same initial
 * memory range for the entire driver lifetime operation. The later approach could provide more
 * flexibility, but since it involves constant memory free/alloc operations it is only recommended
 * with an efficient pool-based memory allocator.
 *
 * Important: The driver does not ensure synchronization between different threads trying
 * to provide a buffer at the same time. This synchronization shall be implemented by the
 * application.
 *
 * Important: The application is responsible for providing one Rx buffer for every frame it
 * receives, otherwise the reception ring can fill-up, affecting further reception.
 *
 * Usage example:
 *
 * stat = Dwmac_Ip_ReadFrame(INST_DWMAC1, 0U, &rxBuff);
 *
 * if (stat == DWMAC_STATUS_SUCCESS)
 * {
 *     process_buffer(&rxBuff);
 *     Dwmac_Ip_ProvideRxBuff(INST_DWMAC1, 0U, &rxBuff);
 * }
 *
 * @param[in] instance Instance number
 * @param[in] ring The ring number
 * @param[in] buff The buffer to be added to the reception ring
 */
void Dwmac_Ip_ProvideRxBuff(uint8 Instance,
						   uint8 Ring,
						   const Dwmac_Ip_BufferType * Buff);

/*!
 * @brief Checks if there are more frames available in the given queue
 *
 * This function takes a peek at the given Rx queue to check if there are more Ethernet
 * frames to be received. Its intended usage is to provide this information without
 * also extracting the frame as "Dwmac_Ip_ReadFrame".
 *
 * @param[in]  instance Instance number
 * @param[in]  ring The ring number
 * @retval TRUE  There is an available frame in the queue.
 * @retval FALSE There is no available frame in the queue.
 */
boolean Dwmac_Ip_IsFrameAvailable(uint8 Instance,
								 uint8 Ring);

/*!
 * @brief Checks if the transmission of a buffer is complete.
 *
 * This function checks if the transmission of the given buffer is complete.
 *
 * Note: If the buffer is not found in the Tx ring, the function will return DWMAC_STATUS_BUFF_NOT_FOUND.
 *
 * @param[in]  instance Instance number
 * @param[in]  ring The ring number
 * @param[in]  buff The transmit buffer for which the status shall be checked
 * @param[out] info Extended information related to the buffer. If this information is not needed,
 * this parameter should be NULL_PTR.
 * @retval DWMAC_STATUS_BUSY            The frame is still enqueued for transmission.
 * @retval DWMAC_STATUS_BUFF_NOT_FOUND  The buffer was not found in the Tx queue.
 * @retval DWMAC_STATUS_SUCCESS         Otherwise.
 */
Dwmac_Ip_StatusType Dwmac_Ip_GetTransmitStatus(uint8 Instance,
											 uint8 Ring,
											 const Dwmac_Ip_BufferType * Buff,
											 Dwmac_Ip_TxInfoType * Info);

/*!
 * @brief Gets statistics from the specified counter
 *
 * @param[in] instance Instance number
 * @param[in] counter The counter to be read
 * @return The value of the requested counter
 */
uint32 Dwmac_Ip_GetCounter(uint8 Instance,
						  Dwmac_Ip_CounterType Counter);

/*!
 * @brief Enables the MDIO interface
 *
 * @param[in] instance Instance number
 * @param[in] miiPreambleDisabled Enables/disables prepending a preamble to the MII management frame.
 * @param[in] clock provide module
 */
void Dwmac_Ip_EnableMDIO(uint8 Instance,
						boolean MiiPreambleDisabled,
						uint32 ModuleClk);

/*!
 * @brief Reads the selected register of the PHY
 *
 * @param[in]  instance Instance number
 * @param[in]  phyAddr PHY device address
 * @param[in]  phyReg PHY register address
 * @param[out] data Data read from the PHY
 * @param[in] timeoutMs Timeout for the read operation (in milliseconds)
 * @retval DWMAC_STATUS_SUCCESS The operation completed successfully.
 * @retval DWMAC_STATUS_TIMEOUT The specified timeout expired before completing the operation.
 */
Dwmac_Ip_StatusType Dwmac_Ip_MDIORead(uint8 Instance,
									uint8 PhyAddr,
									uint8 PhyReg,
									uint16 *Data,
									uint32 TimeoutMs);

/*!
 * @brief Writes the selected register of the PHY
 *
 * @param[in] instance Instance number
 * @param[in] phyAddr PHY device address
 * @param[in] phyReg PHY register address
 * @param[in] data Data to be written in the specified register of the PHY
 * @param[in] timeoutMs Timeout for the write operation (in milliseconds)
 * @retval DWMAC_STATUS_SUCCESS The operation completed successfully.
 * @retval DWMAC_STATUS_ERROR The DWMAC Mdio wasn't enabled beforehand.
 * @retval DWMAC_STATUS_TIMEOUT The specified timeout expired before completing the operation.
 */
Dwmac_Ip_StatusType Dwmac_Ip_MDIOWrite(uint8 Instance,
									 uint8 PhyAddr,
									 uint8 PhyReg,
									 uint16 Data,
									 uint32 TimeoutMs);

/*!
 * @brief Reads a register of the specified MMD in a PHY device
 *
 * @param[in]  instance Instance number
 * @param[in]  phyAddr PHY device address
 * @param[in]  mmd The MMD index of the target register
 * @param[in]  phyReg PHY register address
 * @param[out] data Data read from the PHY
 * @param[in] timeoutMs Timeout for the read operation (in milliseconds)
 * @retval DWMAC_STATUS_SUCCESS The operation completed successfully.
 * @retval DWMAC_STATUS_ERROR The DWMAC Mdio wasn't enabled beforehand.
 * @retval DWMAC_STATUS_TIMEOUT The specified timeout expired before completing the operation.
 */
Dwmac_Ip_StatusType Dwmac_Ip_MDIOReadMMD(uint8 Instance,
									   uint8 PhyAddr,
									   uint8 Mmd,
									   uint16 PhyReg,
									   uint16 *Data,
									   uint32 TimeoutMs);

/*!
 * @brief Writes a register of the specified MMD in a PHY device
 *
 * @param[in] instance Instance number
 * @param[in] phyAddr PHY device address
 * @param[in] mmd The MMD index of the target register
 * @param[in] phyReg PHY register address
 * @param[in] data Data to be written in the specified register of the PHY
 * @param[in] timeoutMs Timeout for the write operation (in milliseconds)
 * @retval DWMAC_STATUS_SUCCESS The operation completed successfully.
 * @retval DWMAC_STATUS_TIMEOUT The specified timeout expired before completing the operation.
 */
Dwmac_Ip_StatusType Dwmac_Ip_MDIOWriteMMD(uint8 Instance,
										uint8 PhyAddr,
										uint8 Mmd,
										uint16 PhyReg,
										uint16 Data,
										uint32 TimeoutMs);

/*!
 * @brief Configures the physical address of the MAC
 *
 * @param[in] instance Instance number
 * @param[in] macAddr The MAC address to be configured
 */
void Dwmac_Ip_SetMacAddr(uint8 Instance,
						const uint8 *MacAddr);

/*!
 * @brief Gets the physical address of the MAC
 *
 * @param[in]  instance Instance number
 * @param[out] macAddr The physical address of the MAC
 */
void Dwmac_Ip_GetMacAddr(uint8 Instance,
						uint8 *MacAddr);
/*!
 * @brief Initialize time aware shaper
 *
 * @param[in]  instance Instance number
 * @param[in]  Parameters of controller will be used.
 * return DWMAC_STATUS_SUCCESS write/read to Gate control registers successfully
 * return DWMAC_STATUS_TIMEOUT write/read to Gate control registers failed
 */
Dwmac_Ip_StatusType Dwmac_Ip_TxTimeAwareShaperInit(uint8 Instance,
												const Dwmac_CtrlConfigType *Config);

/*!
 * @brief Gets a mask of the common interrupt events which occurred.
 *
 * @param[in] instance Instance number
 * @return A logical OR of "Dwmac_Ip_InterruptType"
 */
uint32 Dwmac_Ip_GetInterruptFlags(uint8 Instance);


/*!
 * @brief Gets a mask of the interrupt events associated to a channel which occurred.
 *
 * @param[in] instance Instance number
 * @param[in] channel Channel number
 * @return A logical OR of "Dwmac_Ip_ChInterruptType"
 */
uint32 Dwmac_Ip_GetChInterruptFlags(uint8 Instance,
								   uint8 Channel);

/*!
 * @brief Enables/Disables forwarding of the broadcast traffic.
 *
 * @param[in]  instance Instance number
 * @param[in]  enable   If true, the application will receive all the broadcast
 * traffic; if false, it stops forwarding this kind of traffic.
 */
void Dwmac_Ip_SetBroadcastForwardAll(uint8 Instance,
									boolean Enable);

/*!
 * @brief Enables/Disables forwarding of the multicast traffic, irrespective of
 * the destination MAC address.
 *
 * @param[in]  instance Instance number
 * @param[in]  enable If true, the application will receive all the multicast
 * traffic; if false, stops forwarding this kind of traffic.
 */
void Dwmac_Ip_SetMulticastForwardAll(uint8 Instance,
									boolean Enable);

/*!
 * @brief Enables/Disables hash filtering for unicast traffic.
 *
 * Note: When the hash filter is disabled, the addresses are passed through the
 * perfect filter. By default, the perfect filter contains the hardware address
 * configured when the MAC module is initialized. This address is always used
 * for destination address filtering. Optionally, a second filter can be enabled
 * by the means of Dwmac_Ip_SetAddrPerfectFilter() function.
 *
 * @param[in]  instance Instance number
 * @param[in]  enable   If true, the hash filtering for unicast destination
 * addresses is enabled; if false, the hash filtering for such traffic is
 * disabled.
 */
void Dwmac_Ip_SetUnicastHashFilter(uint8 Instance,
								  boolean Enable);

/*!
 * @brief Enables/Disables hash filtering for multicast traffic.
 *
 * Note: When the hash filter is disabled, the addresses are passed through the
 * perfect filter. By default, the perfect filter contains the hardware address
 * configured when the MAC module is initialized. This address is always used
 * for destination address filtering. Optionally, a second filter can be enabled
 * by the means of Dwmac_Ip_SetAddrPerfectFilter() function.
 *
 * @param[in]  instance Instance number
 * @param[in]  enable   If true, the hash filtering for multicast destination
 * addresses is enabled; if false, the hash filtering for such traffic is
 * disabled.
 */
void Dwmac_Ip_SetMulticastHashFilter(uint8 Instance,
									boolean Enable);

/*!
 * @brief Enables/Disables either hash or perfect filters. If the destination
 * address of an incoming packet passes either the perfect filter or the hash
 * filter, the packet is forwarded to the application.
 *
 * Note: When the hash filter is disabled, the addresses are passed through the
 * perfect filter. By default, the perfect filter contains the hardware address
 * configured when the MAC module is initialized. This address is always used
 * for destination address filtering. Optionally, a second filter can be enabled
 * by the means of Dwmac_Ip_SetAddrPerfectFilter() function.
 *
 * @param[in]  instance Instance number
 * @param[in]  enable   If true, the hash filtering and perfect filtering for
 * destination addresses are enabled; if false, only one filtering option is
 * enabled, depending on unicast/multicast hash filter settings.
 */
void Dwmac_Ip_SetHashOrPerfectFilter(uint8 Instance,
									boolean Enable);

/*!
 * @brief Adds a hardware address to the hash filter. The destination address of
 * an incoming packet is passed through CRC logic and then compared to the
 * entries in the hash table.
 *
 * @param[in]  instance Instance number
 * @param[in]  macAddr  The physical address
 */
void Dwmac_Ip_AddDstAddrToHashFilter(uint8 Instance,
									const uint8 *MacAddr);

/*!
 * @brief Removes a hardware address from the hash filter. The destination
 * address of an incoming packet is passed through CRC logic and then compared
 * to the entries in the hash table.
 *
 * @param[in]  instance Instance number
 * @param[in]  macAddr  The physical address
 */
void Dwmac_Ip_RemoveDstAddrFromHashFilter(uint8 Instance,
										 const uint8 *MacAddr);

/*!
 * @brief Sets the second destination/source address perfect filter.
 *
 * Note: By default, the perfect filter contains the hardware address
 * configured when the MAC module is initialized. This address is always used
 * for destination address filtering. Optionally, a second filter
 * can be enabled by the means of this function. This filter allows the
 * selection of destination or source address checking and group filtering.
 * Only one address can be configured and it's respective mask for group
 * filtering. The mask is 6 bits long and is used for comparing each of the MAC
 * Address bytes. When set high, the MAC does not compare the corresponding byte
 * of received destination address or source address with the configured MAC
 * address. You can filter a group of addresses by masking one or more bytes of
 * the address. When configuring the source address inverse filter, all the traffic
 * that matches the configured source address will be rejected and the traffic that
 * does not match the configured source address is accepted. The source address filter
 * (either normal or inverse) result and the destination address filter result are
 * AND'ed to decide whether the packet to be accepted. This means that the packet is
 * dropped if either filter fails. The packet is accepted only if the packet passes
 * both filters.
 *
 * @param[in]  instance  Instance number
 * @param[in]  macAddr   The physical address
 * @param[in]  mask      Group filter mask
 * @param[in]  addrType  Selects between destination address filter, source
 * address filter or source address inverse filter
 * @param[in]  enable    If true, the application will receive all the traffic
 * matching the selected filter; if false, it stops forwarding this kind of traffic.
 */
void Dwmac_Ip_SetAddrPerfectFilter(uint8 Instance,
								  const uint8 *MacAddr,
								  const uint8 Mask,
								  const Dwmac_Ip_MacAddrFilterType AddrType,
								  boolean Enable);

#if FEATURE_DWMAC_ARP_EN
/*!
 * @brief Enables/Disables ARP offloading.
 *
 * @param[in]  instance Instance number
 * @param[in]  dstAddr The IPv4 destination address used for ARP offloading
 * @param[in]  enable If true, the MAC can recognize an incoming ARP request and
 * schedules the ARP response for transmission. It also forwards the ARP packet
 * to the application; if false, the MAC receiver does not recognize any ARP
 * packet and indicates them as Type frame.
 */
void Dwmac_Ip_SetArpOffloading(uint8 Instance,
							  const uint8 *DstAddr,
							  boolean Enable);
#endif /* FEATURE_DWMAC_ARP_EN */

/*!
 * @brief Enable and set VLAN control for transmitted and received packets.
 *
 * @param[in]  instance      Instance number
 * @param[in]  vlanConfig    VLAN configuration structure
 */
void Dwmac_Ip_EnableVlan(uint8 Instance,
						const Dwmac_Ip_VlanConfigType * VlanConfig);

/*!
 * @brief Sets outer VLAN type and tag to be inserted by a particular
 * transmission ring.
 *
 * @param[in]  instance            Instance number
 * @param[in]  ring                Ring number
 * @param[in]  vlanType            VLAN type (S-VLAN or C-VLAN) to be used
 * @param[in]  vlanTag             Value for the VLAN tag to be used
 * @retval DWMAC_STATUS_SUCCESS     The ring was successfully configured.
 * @retval DWMAC_STATUS_BUSY        The resource is busy and the ring could not be
 *                                 configured.
 * @retval DWMAC_STATUS_TIMEOUT     The ring configuration could not complete before
 *                                 expiration of timeout.
 * @retval DWMAC_STATUS_UNSUPPORTED The function was called when VLAN replacement
 *                                 option was configured.
 */
Dwmac_Ip_StatusType Dwmac_Ip_SetTxOuterVlanTagForInsertion(uint8 Instance,
														 uint8 Ring,
														 Dwmac_Ip_VlanType VlanType,
														 uint16 VlanTag);

/*!
 * @brief Sets outer VLAN tag to be replaced for all transmission rings.
 *
 * @param[in]  instance            Instance number
 * @param[in]  vlanType            VLAN type (S-VLAN or C-VLAN) to be used
 * @param[in]  vlanTag             Value for the VLAN tag to be used
 * @retval DWMAC_STATUS_SUCCESS     The rings were successfully configured.
 * @retval DWMAC_STATUS_UNSUPPORTED The function was called when VLAN insertion
 *                                 option was configured.
 */
Dwmac_Ip_StatusType Dwmac_Ip_SetTxOuterVlanTagForReplacement(uint8 Instance,
														   Dwmac_Ip_VlanType VlanType,
														   uint16 VlanTag);

/*!
 * @brief Sets inner VLAN type and tag to be inserted/replaced on transmission.
 *
 * @param[in]  instance      Instance number
 * @param[in]  vlanType      VLAN type (S-VLAN or C-VLAN) to be used
 * @param[in]  vlanTag       Value for the VLAN tag to be used
 */
void Dwmac_Ip_SetTxInnerVlanTag(uint8 Instance,
							   Dwmac_Ip_VlanType VlanType,
							   uint16 VlanTag);

/*!
 * @brief Enables/disables and configures the Rx filters for VLAN tag.
 *
 * @param[in]  instance      Instance number
 * @param[in]  enable        Enables/Disables the Rx filter for VLAN tag
 * @param[in]  rxFilter      Rx filter options for VLAN tag comparison
 * @note For the DWMAC that have the ERR050109 the support for DisVlanTypeMatch, EnSvlanMatch and En12bitMatch will not be available
 */
void Dwmac_Ip_SetVlanTagRxFilter(uint8 Instance,
								boolean Enable,
								const Dwmac_Ip_VlanRxFilterType * RxFilter);

/*!
 * @brief Adds a VLAN Tag to the Rx filter.
 *
 * @param[in]  instance           Instance number
 * @param[in]  filterIdx          Index of the VLAN filter
 * @param[in]  vlanTag            Vlan Tag to be added to the Rx filter
 * @retval DWMAC_STATUS_SUCCESS    The filter was successfully configured.
 * @retval DWMAC_STATUS_TIMEOUT    The filter configuration could not complete
 *                                before expiration of timeout.
 */
Dwmac_Ip_StatusType Dwmac_Ip_AddVlanTagToRxFilter(uint8 Instance,
												uint8 FilterIdx,
												uint16 VlanTag);

/*!
 * @brief Read a VLAN Tag Rx filter.
 *
 * @param[in]  instance           Instance number
 * @param[in]  filterIdx          Index of the VLAN filter
 * @param[out] vlanTag            Vlan Tag configured for the selcted Rx filter
 * @retval DWMAC_STATUS_SUCCESS    The filter was successfully read.
 * @retval DWMAC_STATUS_TIMEOUT    The filter could not be read before expiration
 *                                of timeout.
 */
Dwmac_Ip_StatusType Dwmac_Ip_ReadVlanTagRxFilter(uint8 Instance,
											   uint8 FilterIdx,
											   uint16 * VlanTag);

/*!
 * @brief Clear a VLAN Tag Rx filter.
 *
 * @param[in]  instance           Instance number
 * @param[in]  filterIdx          Index of the VLAN filter
 * @retval DWMAC_STATUS_SUCCESS    The filter was successfully cleared.
 * @retval DWMAC_STATUS_TIMEOUT    The filter could not be cleared before
 *                                expiration of timeout.
 */
Dwmac_Ip_StatusType Dwmac_Ip_ClearVlanTagRxFilter(uint8 Instance,
												uint8 FilterIdx);

/*!
 * @brief Adds a VLAN Tag to the Hash Table filter.
 *
 * @param[in]  instance      Instance number
 * @param[in]  vlanTag       Vlan Tag to be added to the hash table
 */
void Dwmac_Ip_AddVlanTagToHashTable(uint8 Instance,
								   uint16 VlanTag);

/*!
 * @brief Removes a VLAN Tag from the hash table filter.
 *
 * @param[in]  instance      Instance number
 * @param[in]  vlanTag       Vlan Tag to be removed from the hash table
 */
void Dwmac_Ip_RemoveVlanTagFromHashTable(uint8 Instance,
										uint16 VlanTag);

/*!
 * @brief Initialize system time.
 *
 * @param[in]  Cntr           1US TIC Counter
 * @param[in]  instance       Instance number
 * @param[in]  sysTimeConfig  Pointer to a structure representing the configuration
 *                            of the system time
 */
void Dwmac_Ip_InitSysTime(uint32 Cntr, uint8 Instance,
						 const Dwmac_Ip_SysTimeConfigType * SysTimeConfig);

/*!
 * @brief Set system time correction.
 *
 * @param[in]  instance           Instance number
 * @param[in]  offset             Chooses between negative and positive correction
 * @param[in]  secondsUpdate      The seconds part of the update
 * @param[in]  nanosecondsUpdate  The nanoseconds part of the update
 * @retval DWMAC_STATUS_SUCCESS    The correction was set with no error.
 * @retval DWMAC_STATUS_TIMEOUT    The correction could not be set before
 *                                expiration of timeout.
 */
Dwmac_Ip_StatusType Dwmac_Ip_SetSysTimeCorr(uint8 Instance,
										  Dwmac_Ip_SysTimeCorrOffsetType Offset,
										  uint32 SecondsUpdate,
										  uint32 NanoSecondsUpdate);

/*!
 * @brief Set system time correction.
 *
 * @param[in]  instance           Instance number
 * @param[in]  rateRatio          Rate ratio is used to sync
 * @retval DWMAC_STATUS_SUCCESS    The correction was set with no error.
 * @retval DWMAC_STATUS_TIMEOUT    The correction could not be set before
 *                                expiration of timeout.
 */
Dwmac_Ip_StatusType Dwmac_Ip_SetRateRatioCorr(uint8 Instance,
											float64 RateRatio
										   );

/*!
 * @brief Gets the current system time.
 *
 * @param[in]  instance      Instance number
 * @param[out] timestamp     Pointer to a structure representing the current
 *                           system time
 */
void Dwmac_Ip_GetSysTime(uint8 Instance, Dwmac_Ip_TimestampType * Timestamp);

/*!
 * @brief Sets the transmitter scheduling algorithm.
 *
 * @param[in] instance Instance number
 * @param[in] scheme   Transmitter scheduling algorithm.
 */
void Dwmac_Ip_SetTxSchedAlgo(uint8 Instance, Dwmac_Ip_TxSchedAlgoType SchedAlgo);

/*!
 * @brief Sets the weight (in WRR scheduling algorithm) for a particular Tx ring.
 *
 * Note: If multiple rings are configured and the WWR scheduling algorithm is
 * selected, the weight must be programmed with a non-zero value. The maximum
 * value for the weight is 0x64.
 *
 * @param[in] instance Instance number
 * @param[in] ring     Tx ring
 * @param[in] weight   Tx ring weight
 */
void Dwmac_Ip_SetTxRingWeight(uint8 Instance, uint8 Ring, uint32 Weight);

/*!
 * @brief Enables the store and forward feature on the transmit path.
 *
 * When the store and forward feature is enabled, the MAC starts to transmit
 * data only when a complete packet is stored in the Transmit Queue.
 *
 * @param[in] instance Instance number
 * @param[in] ring     Tx ring
 */
void Dwmac_Ip_EnableTxStoreAndForward(uint8 Instance, uint8 Ring);

/*!
 * @brief Sets transmit threshold levels.
 *
 * @param[in] instance       Instance number
 * @param[in] ring           Tx ring
 * @param[in] thresholdValue The threshold value
 */
void Dwmac_Ip_SetTxThreshold(uint8 Instance,
							uint8 Ring,
							Dwmac_Ip_TxThresholdType ThresholdValue);

/*!
 * @brief Sets Eth Phc PPS output waveform
 *
 * @param[in] Instance       	Instance number
 * @param[in] ChIdx          	PPS output channel index
 * @param[in] on 		     	TRUE:enable PPS output; FALSE: disable PPS output
 * @param[in] StartTime			The Next PPSout waveform Pulse Start time
 * @param[in] PeriodTime		The PPSout waveform's Period time
 * @retval DWMAC_STATUS_SUCCESS    The Configure was no error.
 * @retval DWMAC_STATUS_BUSY       The Configure was busy, please try again wait a moment.
 * @retval DWMAC_STATUS_ERROR      The Configure wae error.
 *
 */
Dwmac_Ip_StatusType DWMAC_IP_PPSOutputConfig(uint8 Instance,
										uint32 ChIdx,
										boolean on,
										Dwmac_Ip_TimestampType StartTime,
										Dwmac_Ip_TimestampType PeriodTime);
/*!
 * @brief Enable Eth Phc extern PPS signal catch function
 *
 * @param[in] Instance       	Instance number
 * @param[in] index          	catch extern pps signal source index
 * @param[in] on 		     	TRUE:enable PPS catch function; FALSE: disable PPS catch function
 * @retval DWMAC_STATUS_SUCCESS    The Configure was no error.
 * @retval DWMAC_STATUS_ERROR      The Configure wae error.
 *
 */
Dwmac_Ip_StatusType DWMAC_IP_CatchInputPPSConfig(uint8 Instance,
											DWMAC_Ip_ExternPPSCatchType index,
											boolean on);

#define ETH_STOP_SEC_CODE
#include "Eth_MemMap.h"


#ifdef __cplusplus
}
#endif

/** @} */

#endif /* DWMAC_IP_H */

