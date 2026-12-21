//PRQA S 2855, 4604 EOF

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

#ifndef DWMAC_IP_TYPES_H
#define DWMAC_IP_TYPES_H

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
#include "Dwmac_Ip_Device_Registers.h"
#include "Dwmac_Ip_Features.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define DWMAC_IP_TYPES_VENDOR_ID                      212
#define DWMAC_IP_TYPES_AR_RELEASE_MAJOR_VERSION       4
#define DWMAC_IP_TYPES_AR_RELEASE_MINOR_VERSION       4
#define DWMAC_IP_TYPES_AR_RELEASE_REVISION_VERSION    0
#define DWMAC_IP_TYPES_SW_MAJOR_VERSION               1
#define DWMAC_IP_TYPES_SW_MINOR_VERSION               0
#define DWMAC_IP_TYPES_SW_PATCH_VERSION               5

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Checks against Dwmac_Ip_Device_Registers.h */
#if (DWMAC_IP_TYPES_VENDOR_ID != DWMAC_IP_DEVICE_REGISTERS_VENDOR_ID)
	#error "Dwmac_Ip_Types.h and Dwmac_Ip_Device_Registers.h have different vendor ids"
#endif
#if (( DWMAC_IP_TYPES_AR_RELEASE_MAJOR_VERSION    != DWMAC_IP_DEVICE_REGISTERS_AR_RELEASE_MAJOR_VERSION) || \
	( DWMAC_IP_TYPES_AR_RELEASE_MINOR_VERSION    != DWMAC_IP_DEVICE_REGISTERS_AR_RELEASE_MINOR_VERSION) || \
	( DWMAC_IP_TYPES_AR_RELEASE_REVISION_VERSION != DWMAC_IP_DEVICE_REGISTERS_AR_RELEASE_REVISION_VERSION))
	#error "AUTOSAR Version Numbers of Dwmac_Ip_Types.h and Dwmac_Ip_Device_Registers.h are different"
#endif
#if (( DWMAC_IP_TYPES_SW_MAJOR_VERSION != DWMAC_IP_DEVICE_REGISTERS_SW_MAJOR_VERSION) || \
	( DWMAC_IP_TYPES_SW_MINOR_VERSION != DWMAC_IP_DEVICE_REGISTERS_SW_MINOR_VERSION) || \
	( DWMAC_IP_TYPES_SW_PATCH_VERSION != DWMAC_IP_DEVICE_REGISTERS_SW_PATCH_VERSION))
	#error "Software Version Numbers of Dwmac_Ip_Types.h and Dwmac_Ip_Device_Registers.h are different"
#endif

/* Checks against Dwmac_Ip_Features.h */
#if (DWMAC_IP_TYPES_VENDOR_ID != DWMAC_IP_FEATURES_VENDOR_ID)
	#error "Dwmac_Ip_Types.h and Dwmac_Ip_Features.h have different vendor ids"
#endif
#if (( DWMAC_IP_TYPES_AR_RELEASE_MAJOR_VERSION    != DWMAC_IP_FEATURES_AR_RELEASE_MAJOR_VERSION) || \
	( DWMAC_IP_TYPES_AR_RELEASE_MINOR_VERSION    != DWMAC_IP_FEATURES_AR_RELEASE_MINOR_VERSION) || \
	( DWMAC_IP_TYPES_AR_RELEASE_REVISION_VERSION != DWMAC_IP_FEATURES_AR_RELEASE_REVISION_VERSION))
	#error "AUTOSAR Version Numbers of Dwmac_Ip_Types.h and Dwmac_Ip_Features.h are different"
#endif
#if (( DWMAC_IP_TYPES_SW_MAJOR_VERSION != DWMAC_IP_FEATURES_SW_MAJOR_VERSION) || \
	( DWMAC_IP_TYPES_SW_MINOR_VERSION != DWMAC_IP_FEATURES_SW_MINOR_VERSION) || \
	( DWMAC_IP_TYPES_SW_PATCH_VERSION != DWMAC_IP_FEATURES_SW_PATCH_VERSION))
	#error "Software Version Numbers of Dwmac_Ip_Types.h and Dwmac_Ip_Features.h are different"
#endif

/*******************************************************************************
 * Definitions
 ******************************************************************************/

#ifdef CCOV_ENABLE
    #define DevAssert(x)
#else

/* Implement default assert macro */
static inline void DevAssert(volatile boolean x)
{
    if((boolean)TRUE == x) { } else { for(;;) {ASM_KEYWORD("BKPT #0");} }
}
#endif

/*!
 * @brief Return values
 * @implements Dwmac_Ip_StatusType_structure
 */
typedef enum
{
	/* Generic error codes */
	DWMAC_STATUS_SUCCESS                    = 0x000U,   /*!< Generic operation success status */
	DWMAC_STATUS_ERROR                      = 0x001U,   /*!< Generic operation failure status */
	DWMAC_STATUS_BUSY                       = 0x002U,   /*!< Generic operation busy status */
	DWMAC_STATUS_TIMEOUT                    = 0x003U,   /*!< Generic operation timeout status */
	DWMAC_STATUS_UNSUPPORTED                = 0x004U,   /*!< Generic operation unsupported status */

	/* ENET specific error codes */
	DWMAC_STATUS_RX_QUEUE_EMPTY             = 0xA01U,   /*!< There is no available frame in the receive queue */
	DWMAC_STATUS_TX_QUEUE_FULL              = 0xA02U,   /*!< There is no available space for the frame in the transmit queue */
	DWMAC_STATUS_BUFF_NOT_FOUND             = 0xA03U,   /*!< The specified buffer was not found in the queue */
	DWMAC_STATUS_TX_BUFF_BUSY               = 0xA04U,   /*!< All internal TX buffers are currently in use */
	DWMAC_STATUS_TX_BUFF_OVERFLOW           = 0xA05U    /*!< The requested TX buffer length cannot*/

} Dwmac_Ip_StatusType;

/** @cond DRIVER_INTERNAL_USE_ONLY */
/*!
 * @brief Common interrupt sources
 * @implements Dwmac_Ip_InterruptType_structure
 */
typedef enum
{
#if FEATURE_DWMAC_RGMII_EN || FEATURE_DWMAC_SMII_EN
	DWMAC_MAC_INTERRUPT_RGSMIIIS = DWMAC_MAC_INTERRUPT_STATUS_RGSMIIIS_MASK,
#endif
	DWMAC_MAC_INTERRUPT_PHYIS   = DWMAC_MAC_INTERRUPT_STATUS_PHYIS_MASK,
#if FEATURE_DWMAC_PMT_EN
	DWMAC_MAC_INTERRUPT_PMTIS   = DWMAC_MAC_INTERRUPT_STATUS_PMTIS_MASK,
#endif
	DWMAC_MAC_INTERRUPT_MMCIS   = DWMAC_MAC_INTERRUPT_STATUS_MMCIS_MASK,
	DWMAC_MAC_INTERRUPT_MMCRXIS = DWMAC_MAC_INTERRUPT_STATUS_MMCRXIS_MASK,
	DWMAC_MAC_INTERRUPT_MMCTXIS = DWMAC_MAC_INTERRUPT_STATUS_MMCTXIS_MASK,
	DWMAC_MAC_INTERRUPT_TSIS    = DWMAC_MAC_INTERRUPT_STATUS_TSIS_MASK,
	DWMAC_MAC_INTERRUPT_TXSTSIS = DWMAC_MAC_INTERRUPT_STATUS_TXSTSIS_MASK,
	DWMAC_MAC_INTERRUPT_RXSTSIS = DWMAC_MAC_INTERRUPT_STATUS_RXSTSIS_MASK,
	DWMAC_MAC_INTERRUPT_FPEIS   = DWMAC_MAC_INTERRUPT_STATUS_FPEIS_MASK,
	DWMAC_MAC_INTERRUPT_MDIOIS  = DWMAC_MAC_INTERRUPT_STATUS_MDIOIS_MASK,
	DWMAC_MAC_INTERRUPT_MFTIS   = DWMAC_MAC_INTERRUPT_STATUS_MFTIS_MASK,
	DWMAC_MAC_INTERRUPT_MFRIS   = DWMAC_MAC_INTERRUPT_STATUS_MFRIS_MASK
} Dwmac_Ip_InterruptType;
/** @endcond */

/** @cond DRIVER_INTERNAL_USE_ONLY */
/*!
 * @brief Channel interrupt sources
 * @implements Dwmac_Ip_ChInterruptType_structure
 */
typedef enum
{
	DWMAC_CH_INTERRUPT_TI  = DWMAC_DMA_CH0_STATUS_TI_MASK,
	DWMAC_CH_INTERRUPT_TPS = DWMAC_DMA_CH0_STATUS_TPS_MASK,
	DWMAC_CH_INTERRUPT_TBU = DWMAC_DMA_CH0_STATUS_TBU_MASK,
	DWMAC_CH_INTERRUPT_RI  = DWMAC_DMA_CH0_STATUS_RI_MASK,
	DWMAC_CH_INTERRUPT_RBU = DWMAC_DMA_CH0_STATUS_RBU_MASK,
	DWMAC_CH_INTERRUPT_RPS = DWMAC_DMA_CH0_STATUS_RPS_MASK,
	DWMAC_CH_INTERRUPT_RWT = DWMAC_DMA_CH0_STATUS_RWT_MASK,
	DWMAC_CH_INTERRUPT_ETI = DWMAC_DMA_CH0_STATUS_ETI_MASK,
	DWMAC_CH_INTERRUPT_ERI = DWMAC_DMA_CH0_STATUS_ERI_MASK,
	DWMAC_CH_INTERRUPT_FBE = DWMAC_DMA_CH0_STATUS_FBE_MASK,
	DWMAC_CH_INTERRUPT_CDE = DWMAC_DMA_CH0_STATUS_CDE_MASK,
	DWMAC_CH_INTERRUPT_TEB = DWMAC_DMA_CH0_STATUS_TEB_MASK,
	DWMAC_CH_INTERRUPT_REB = DWMAC_DMA_CH0_STATUS_REB_MASK
} Dwmac_Ip_ChInterruptType;
/** @endcond */

/** @cond DRIVER_INTERNAL_USE_ONLY */
/*!
 * @brief Configurations related to the operating mode of the MAC.
 * @implements Dwmac_Ip_MacConfigType_structure
 */
typedef enum
{
	DWMAC_MAC_CONFIG_SA_INSERTION = DWMAC_MAC_CONFIGURATION_SARC(2U),         /*!< Configures MAC address inserted in SA field. */
	DWMAC_MAC_CONFIG_SA_REPLACEMENT = DWMAC_MAC_CONFIGURATION_SARC(3U),       /*!< Configures MAC address replaced in SA field. */
	DWMAC_MAC_CONFIG_CHECKSUM_OFFLOAD = DWMAC_MAC_CONFIGURATION_IPC_MASK,     /*!< Enables the IPv4 header checksum checking and IPv4 or IPv6 TCP, UDP, or ICMP payload
																				 checksum checking. */
	DWMAC_MAC_CONFIG_CRC_STRIPPING = DWMAC_MAC_CONFIGURATION_CST_MASK,        /*!< The last four bytes (FCS) of all packets of Ether type (type field greater than 1,536)
																				 are stripped and dropped before forwarding the packet to the application. */
	DWMAC_MAC_CONFIG_AUTO_PAD = DWMAC_MAC_CONFIGURATION_ACS_MASK,             /*!< The MAC strips the Pad or FCS field on the incoming packets only if the value of the
																				 length field is less than 1,536 bytes. */
	DWMAC_MAC_CONFIG_JUMBO_PKT_EN = DWMAC_MAC_CONFIGURATION_JE_MASK,          /*!< The MAC allows jumbo packets of 9,018 bytes (9,022 bytes for VLAN tagged packets). */
	DWMAC_MAC_CONFIG_LOOPBACK = DWMAC_MAC_CONFIGURATION_LM_MASK,              /*!< MAC operates in the loopback mode at GMII or MII. */
	DWMAC_MAC_CONFIG_ENABLE_CRS_FD = DWMAC_MAC_CONFIGURATION_ECRSFD_MASK,     /*!< The MAC transmitter checks the CRS signal before packet transmission in the full-duplex
																				 mode. The MAC starts the transmission only when the CRS signal is low. */
	DWMAC_MAC_CONFIG_DISABLE_RECEIVE_OWN_HD = DWMAC_MAC_CONFIGURATION_DO_MASK, /*!< The MAC disables the reception of packets when the gmii_txen_o is asserted in the
																				 half-duplex mode. */
	DWMAC_MAC_CONFIG_DISABLE_CRS_HD = DWMAC_MAC_CONFIGURATION_DCRS_MASK,      /*!< The MAC transmitter ignores the (G)MII CRS signal during packet transmission in the
																				 half-duplex mode. As a result, no errors are generated because of Loss of Carrier or
																				 No Carrier during transmission. */
	DWMAC_MAC_CONFIG_DISABLE_RETRY = DWMAC_MAC_CONFIGURATION_DR_MASK,         /*!< The MAC attempts only one transmission. When a collision occurs on the (G)MII interface,
																				 the MAC ignores the current packet transmission and reports a Packet Abort with excessive
																				 collision error in the Tx packet status. */
	DWMAC_MAC_CONFIG_DEFERRAL_CHECK_HD = DWMAC_MAC_CONFIGURATION_DC_MASK      /*!< The deferral check function is enabled in the MAC. The MAC issues a Packet Abort status,
																				 along with the excessive deferral error bit set in the Tx packet status, when the Tx
																				 state machine is deferred for more than 24,288 bit times in 10/100 Mbps mode (155,680 bits
																				 times in 1000/2500 Mbps operation). Deferral begins when the transmitter is ready to transmit,
																				 but it is prevented because of an active carrier sense signal (CRS) on (G)MII. */
} Dwmac_Ip_MacConfigType;
/** @endcond */


/** @cond DRIVER_INTERNAL_USE_ONLY */
/*!
 * @brief Configurations related to the MAC filters for incoming frames.
 */
typedef enum
{
	DWMAC_PKT_FILTER_RECV_ALL = (sint32)DWMAC_MAC_PACKET_FILTER_RA_MASK,              /*!< Passes all received packets to the application, irrespective of whether
																						 they pass the address filter or not. */
	DWMAC_PKT_FILTER_HASH_OR_PERFECT_FILTER = DWMAC_MAC_PACKET_FILTER_HPF_MASK,       /*!< The address filter passes a packet if it matches either the perfect filtering or
																						 hash filtering. */
	DWMAC_PKT_FILTER_BLOCK_CONTROL_PKTS = DWMAC_MAC_PACKET_FILTER_PCF(0U),            /*!< Blocks all control packets from reaching the application. */
	DWMAC_PKT_FILTER_BLOCK_PAUSE_PKTS = DWMAC_MAC_PACKET_FILTER_PCF(1U),              /*!< Forwards all control packets except Pause packets to the application even
																						 if they fail the Address filter. */
	DWMAC_PKT_FILTER_PASS_ALL_CONTROL_PKTS = DWMAC_MAC_PACKET_FILTER_PCF(2U),         /*!< Forwards all control packets to the application even if they fail the
																						 Address filter. */
	DWMAC_PKT_FILTER_PASS_CONTROL_PKTS_ADDR_MATCH = DWMAC_MAC_PACKET_FILTER_PCF(3U),  /*!< Forwards the control packets that pass the Address filter. */
	DWMAC_PKT_FILTER_DISABLE_BROADCAST = DWMAC_MAC_PACKET_FILTER_DBF_MASK,            /*!< Blocks all incoming broadcast packets. */
	DWMAC_PKT_FILTER_PASS_ALL_MULTICAST = DWMAC_MAC_PACKET_FILTER_PM_MASK,            /*!< All received packets with a multicast destination address are passed. */
	DWMAC_PKT_FILTER_DST_ADDR_INV_FILTER_EN = DWMAC_MAC_PACKET_FILTER_DAIF_MASK,      /*!< The Address checking operates in inverse filtering mode for the destination
																						 address comparison for both unicast and multicast packets. */
	DWMAC_PKT_FILTER_HASH_MULTICAST = DWMAC_MAC_PACKET_FILTER_HMC_MASK,               /*!< The destination address filtering of received multicast packets is done
																						 according to the hash table. */
	DWMAC_PKT_FILTER_HASH_UNICAST = DWMAC_MAC_PACKET_FILTER_HUC_MASK,                 /*!< The destination address filtering of received unicast packets is done
																						 according to the hash table. */
	DWMAC_PKT_FILTER_PROMISCUOUS_MODE = DWMAC_MAC_PACKET_FILTER_PR_MASK,               /*!< Passes all incoming packets irrespective of the destination or source address. */
} Dwmac_Ip_PacketFilterConfigType;
/** @endcond */

/*!
 * @brief Statistics counters enumeration
 * @implements Dwmac_Ip_CounterType_structure
 */
typedef enum
{
	DWMAC_CTR_TX_OCTET_COUNT_GOOD_BAD,
	DWMAC_CTR_TX_PACKET_COUNT_GOOD_BAD,
	DWMAC_CTR_TX_BROADCAST_PACKETS_GOOD,
	DWMAC_CTR_TX_MULTICAST_PACKETS_GOOD,
	DWMAC_CTR_TX_64OCTETS_PACKETS_GOOD_BAD,
	DWMAC_CTR_TX_65TO127OCTETS_PACKETS_GOOD_BAD,
	DWMAC_CTR_TX_128TO255OCTETS_PACKETS_GOOD_BAD,
	DWMAC_CTR_TX_256TO511OCTETS_PACKETS_GOOD_BAD,
	DWMAC_CTR_TX_512TO1023OCTETS_PACKETS_GOOD_BAD,
	DWMAC_CTR_TX_1024TOMAXOCTETS_PACKETS_GOOD_BAD,
	DWMAC_CTR_TX_UNICAST_PACKETS_GOOD_BAD,
	DWMAC_CTR_TX_MULTICAST_PACKETS_GOOD_BAD,
	DWMAC_CTR_TX_BROADCAST_PACKETS_GOOD_BAD,
	DWMAC_CTR_TX_UNDERFLOW_ERROR_PACKETS,
	DWMAC_CTR_TX_SINGLE_COLLISION_GOOD_PACKETS,
	DWMAC_CTR_TX_MULTIPLE_COLLISION_GOOD_PACKETS,
	DWMAC_CTR_TX_DEFERRED_PACKETS,
	DWMAC_CTR_TX_LATE_COLLISION_PACKETS,
	DWMAC_CTR_TX_EXCESSIVE_COLLISION_PACKETS,
	DWMAC_CTR_TX_CARRIER_ERROR_PACKETS,
	DWMAC_CTR_TX_OCTET_COUNT_GOOD,
	DWMAC_CTR_TX_PACKET_COUNT_GOOD,
	DWMAC_CTR_TX_EXCESSIVE_DEFERRAL_ERROR,
	DWMAC_CTR_TX_PAUSE_PACKETS,
	DWMAC_CTR_TX_VLAN_PACKETS_GOOD,
	DWMAC_CTR_TX_OSIZE_PACKETS_GOOD,
	DWMAC_CTR_RESERVED,
	DWMAC_CTR_RX_PACKETS_COUNT_GOOD_BAD,
	DWMAC_CTR_RX_OCTET_COUNT_GOOD_BAD,
	DWMAC_CTR_RX_OCTET_COUNT_GOOD,
	DWMAC_CTR_RX_BROADCAST_PACKETS_GOOD,
	DWMAC_CTR_RX_MULTICAST_PACKETS_GOOD,
	DWMAC_CTR_RX_CRC_ERROR_PACKETS,
	DWMAC_CTR_RX_ALIGNMENT_ERROR_PACKETS,
	DWMAC_CTR_RX_RUNT_ERROR_PACKETS,
	DWMAC_CTR_RX_JABBER_ERROR_PACKETS,
	DWMAC_CTR_RX_UNDERSIZE_PACKETS_GOOD,
	DWMAC_CTR_RX_OVERSIZE_PACKETS_GOOD,
	DWMAC_CTR_RX_64OCTETS_PACKETS_GOOD_BAD,
	DWMAC_CTR_RX_65TO127OCTETS_PACKETS_GOOD_BAD,
	DWMAC_CTR_RX_128TO255OCTETS_PACKETS_GOOD_BAD,
	DWMAC_CTR_RX_256TO511OCTETS_PACKETS_GOOD_BAD,
	DWMAC_CTR_RX_512TO1023OCTETS_PACKETS_GOOD_BAD,
	DWMAC_CTR_RX_1024TOMAXOCTETS_PACKETS_GOOD_BAD,
	DWMAC_CTR_RX_UNICAST_PACKETS_GOOD,
	DWMAC_CTR_RX_LENGTH_ERROR_PACKETS,
	DWMAC_CTR_RX_OUT_OF_RANGE_TYPE_PACKETS,
	DWMAC_CTR_RX_PAUSE_PACKETS,
	DWMAC_CTR_RX_FIFO_OVERFLOW_PACKETS,
	DWMAC_CTR_RX_VLAN_PACKETS_GOOD_BAD,
	DWMAC_CTR_RX_WATCHDOG_ERROR_PACKETS,
	DWMAC_CTR_RX_RECEIVE_ERROR_PACKETS,
	DWMAC_CTR_RX_CONTROL_PACKETS_GOOD,
	DWMAC_CTR_NUMBER_OF_COUNTERS
} Dwmac_Ip_CounterType;

/*!
 * @brief Controller power state indication
 */
typedef enum
{
	DWMAC_PSTATE_INACTIVE = 0U,  /* Controller is powered on and Transmitter/Receiver are disabled */
	DWMAC_PSTATE_ACTIVE   = 1U,  /* Controller is powered on and Transmitter/Receiver are enabled */
	DWMAC_PSTATE_SLEEP    = 2U,  /* Controller is sleeping (WoL or LPI) and waiting for wake-up packet */
	DWMAC_PSTATE_RESET    = 3U   /* Controller is resetting its internal logic and registers */
} Dwmac_Ip_PowerStateType;

/*!
 * @brief Media Independent Interface speed selection
 * @implements Dwmac_Ip_SpeedType_structure
 */
typedef enum
{
	DWMAC_SPEED_1G    = 0U, /*!< Speed 1 Gbps. */
	DWMAC_SPEED_10M   = 2U, /*!< Speed 10 Mbps. */
	DWMAC_SPEED_100M  = 3U, /*!< Speed 100 Mbps. */
#if FEATURE_DWMAC_SGMII_EN
	DWMAC_SPEED_2500M = 4U  /*!< Speed 2500 Mbps. */
#endif
} Dwmac_Ip_SpeedType;

/** @cond DRIVER_INTERNAL_USE_ONLY */
/*!
 * @brief Media Independent Interface full-/half-duplex selection
 * @implements Dwmac_Ip_DuplexType_structure
 */
typedef enum
{
	DWMAC_HALF_DUPLEX = 0U, /*!< Half-duplex mode. */
	DWMAC_FULL_DUPLEX       /*!< Full-duplex mode. */
} Dwmac_Ip_DuplexType;
/** @endcond */

/** @cond DRIVER_INTERNAL_USE_ONLY */
/*!
 * @brief Media Independent Interface mode selection
 * @implements Dwmac_Ip_MiiModeType_structure
 */
typedef enum
{
	DWMAC_MII_MODE = 0U,      /*!< MII mode for data interface. */
#if FEATURE_DWMAC_RGMII_EN
	DWMAC_RGMII_MODE = 1U,    /*!< RGMII mode for data interface. */
#endif
	DWMAC_RMII_MODE = 4U,     /*!< RMII mode for data interface. */
#if FEATURE_DWMAC_SGMII_EN
	DWMAC_SGMII_MODE          /*!< SGMII mode for data interface. */
#endif
} Dwmac_Ip_MiiModeType;
/** @endcond */

/*!
 * @brief Source/Destination address filter selection
 * @implements Dwmac_Ip_MacAddrFilterType_structure
 */
typedef enum
{
	DWMAC_DST_ADRR_FILTER     = 0U,   /*!< Destination address filter. */
	DWMAC_SRC_ADDR_FILTER     = 1U,   /*!< Source address filter. */
	DWMAC_SRC_ADDR_INV_FILTER = 2U    /*!< Source address inverse filter. */
} Dwmac_Ip_MacAddrFilterType;

/*!
 * @brief CRC and Pad insertion control
 * @implements Dwmac_Ip_CrcPadControlType_structure
 */
typedef enum
{
	DWMAC_CRC_AND_PAD_INSERTION = 0U,  /*!< Appends the CRC at the end of the transmitted packet of length greater than or equal
										   to 60 bytes. Appends padding and CRC to a packet with length less than 60 bytes.*/
	DWMAC_CRC_INSERTION         = 1U,  /*!< Appends the CRC at the end of the transmitted packet but it does not append padding.
										   The application should ensure that the padding bytes are present in the packet being transferred. */
	DWMAC_CRC_INSERTION_DISABLE = 2U,  /*!< Does not append the CRC at the end of the transmitted packet. The application should
										   ensure that the padding and CRC bytes are present in the packet being transferred. */
	DWMAC_CRC_REPLACEMENT       = 3U   /*!< Replaces the last four bytes of the transmitted packet with recalculated CRC bytes.
										   The application should ensure that the padding and CRC bytes are present in the packet being transferred. */
} Dwmac_Ip_CrcPadControlType;

/*!
 * @brief Checksum insertion control
 * @implements Dwmac_Ip_ChecksumInsControlType_structure
 */
typedef enum
{
	DWMAC_CHECKSUM_INSERTION_DISABLE          = 0U,  /*!< Checksum insertion is disabled. */
	DWMAC_CHECKSUM_INSERTION_IP               = 1U,  /*!< IP header checksum calculation and insertion are enabled. */
	DWMAC_CHECKSUM_INSERTION_PROTO_NO_PSEUDOH = 2U,  /*!< Protocol checksum calculation and insertion are enabled,
														 but pseudo-header checksum is not calculated in hardware. */
	DWMAC_CHECKSUM_INSERTION_PROTO_PSEUDOH    = 3U   /*!< Protocol checksum calculation and insertion are enabled,
														 and pseudo-header checksum is calculated in hardware. */
} Dwmac_Ip_ChecksumInsControlType;

/*!
 * @brief Type of payload encapsulated in the IP datagram
 * @implements Dwmac_Ip_PayloadType_structure
 */
typedef enum
{
	DWMAC_IP_PAYLOAD_TYPE_UNKNOWN = 0U,   /*!< Unknown type or IP payload not processed. */
	DWMAC_IP_PAYLOAD_TYPE_UDP     = 1U,   /*!< UDP packet. */
	DWMAC_IP_PAYLOAD_TYPE_TCP     = 2U,   /*!< TCP packet. */
	DWMAC_IP_PAYLOAD_TYPE_ICMP    = 3U    /*!< ICMP packet. */
} Dwmac_Ip_PayloadType;

/*!
 * @brief VLAN type
 * @implements Dwmac_Ip_VlanType_structure
 */
typedef enum
{
	DWMAC_VLAN_TYPE_C_VLAN = 0U,   /*!< C-VLAN type (0x8100). */
	DWMAC_VLAN_TYPE_S_VLAN = 1U,   /*!< S-VLAN type (0x88A8). */
} Dwmac_Ip_VlanType;

/*!
 * @brief VLAN tag and type deletion, insertion, or replacement control for transmitted packets
 * @implements Dwmac_Ip_VlanInsControlType_structure
 */
typedef enum
{
	DWMAC_VLAN_TAG_NO_CONTROL  = 0U,   /*!< The VLAN tag is not altered in the packet to be transmitted. */
	DWMAC_VLAN_TAG_DELETION    = 1U,   /*!< The VLAN tag is deleted from the packet to be transmitted. */
	DWMAC_VLAN_TAG_INSERTION   = 2U,   /*!< The VLAN tag is inserted in the packet to be transmitted. */
	DWMAC_VLAN_TAG_REPLACEMENT = 3U    /*!< The VLAN tag is replaced in the packet to be transmitted. */
} Dwmac_Ip_VlanInsControlType;

/*!
 * @brief VLAN tag stripping control for received packets.
 * @implements Dwmac_Ip_VlanStripControlType_structure
 */
typedef enum
{
	DWMAC_VLAN_TAG_DO_NOT_STRIP         = 0U,  /*!< Does not strip the inner VLAN tag in the received packet. */
	DWMAC_VLAN_TAG_STRIP_IF_FILTER_PASS = 1U,  /*!< Strips the inner VLAN tag in the received packet if the VLAN filter passes. */
	DWMAC_VLAN_TAG_STRIP_IF_FILTER_FAIL = 2U,  /*!< Strips the inner VLAN tag in the received packet if the VLAN filter fails. */
	DWMAC_VLAN_TAG_ALWAYS_STRIP         = 3U,  /*!< Always strips the inner VLAN tag in the received packet. */
} Dwmac_Ip_VlanStripControlType;

/** @cond DRIVER_INTERNAL_USE_ONLY */
/*!
 * @brief VLAN PCP Enumeration
 */
typedef enum
{
	DWMAC_VLAN_PRIORITY_0 = 0x01U,
	DWMAC_VLAN_PRIORITY_1 = 0x02U,
	DWMAC_VLAN_PRIORITY_2 = 0x04U,
	DWMAC_VLAN_PRIORITY_3 = 0x08U,
	DWMAC_VLAN_PRIORITY_4 = 0x10U,
	DWMAC_VLAN_PRIORITY_5 = 0x20U,
	DWMAC_VLAN_PRIORITY_6 = 0x40U,
	DWMAC_VLAN_PRIORITY_7 = 0x80U
} Dwmac_Ip_VlanPriorityType;
/** @endcond */

/*!
 * @brief System time correction offset.
 * @implements Dwmac_Ip_SysTimeCorrOffsetType_structure
 */
typedef enum
{
	DWMAC_SYS_TIME_CORR_POSITIVE = 0U,  /*!< Correction value is added to the system time. */
	DWMAC_SYS_TIME_CORR_NEGATIVE = 1U,  /*!< Correction value is subtracted from the system time. */
} Dwmac_Ip_SysTimeCorrOffsetType;

/*!
 * @brief Transmitter scheduling algorithm.
 * @implements Dwmac_Ip_TxSchedAlgoType_structure
 */
typedef enum {
	DWMAC_SCHED_ALGO_WRR  = 0U,  /*!< Weighted round robin algorithm. */
	DWMAC_SCHED_ALGO_WFQ  = 1U,  /*!< Weighted fair queueing algorithm. */
	DWMAC_SCHED_ALGO_DWRR = 2U,  /*!< Deficit weighted round robin algorithm. */
	DWMAC_SCHED_ALGO_SP   = 3U   /*!< Strict priority algorithm. */
} Dwmac_Ip_TxSchedAlgoType;

/*!
 * @brief Available Tx threshold values.
 * @implements Dwmac_Ip_TxThresholdType_structure
 */
typedef enum {
	DWMAC_TRESHOLD_32_BYTES  = 0U,
	DWMAC_TRESHOLD_64_BYTES  = 1U,
	DWMAC_TRESHOLD_96_BYTES  = 2U,
	DWMAC_TRESHOLD_128_BYTES = 3U,
	DWMAC_TRESHOLD_192_BYTES = 4U,
	DWMAC_TRESHOLD_256_BYTES = 5U,
	DWMAC_TRESHOLD_384_BYTES = 6U,
	DWMAC_TRESHOLD_512_BYTES = 7U
} Dwmac_Ip_TxThresholdType;

/*!
 * @brief Callback function invoked when a general event is encountered
 */
typedef void (*Dwmac_Ip_CallbackType)(const uint8 Instance);

/*!
 * @brief Callback function invoked when a channel event is encountered
 */
typedef void (*Dwmac_Ip_ChCallbackType)(const uint8 Instance, const uint8 Channel);

/** @cond DRIVER_INTERNAL_USE_ONLY */
/*!
 * @brief Available queue operation mode values
 */
typedef enum
{
	DWMAC_OP_MODE_DISABLE = 0U,  /*!< Queue not enabled */
	DWMAC_OP_MODE_AVB     = 1U,  /*!< Queue enabled for Audio-Video Bridging */
	DWMAC_OP_MODE_DCB_GEN = 2U   /*!< Queue enabled for Data Center Bridging or Generic Traffic */
} Dwmac_Ip_OperationModeType;

typedef enum
{
    DWMAC_SAFETY_STIMER = 0,
    DWMAC_MCU_PPS_PAD,
    DWMAC_IMU_PAD,
    DWMAC_MAIN_STIMER,
    DWMAC_MAIN_EMAC,
} DWMAC_Ip_ExternPPSCatchType;

/** @endcond */

/** @cond DRIVER_INTERNAL_USE_ONLY */
/*!
 * @brief Send/Receive internal buffer descriptor
 * @implements Dwmac_Ip_BufferDescriptorType_structure
 */
typedef struct
{
	uint32 Des0;
	uint32 Des1;
	uint32 Des2;
	uint32 Des3;
	uint32 Info0;
	uint32 Info1;
} Dwmac_Ip_BufferDescriptorType;
/** @endcond */

typedef struct
{
	uint32 TimeInterval;
	uint8 GateControl;
}Dwmac_Ip_TxGateControl;

typedef struct sDwmac_Ip_TxTimeAwareShaper
{
	uint32 BaseTimeSecond;
	uint32 BaseTimeNanoSecond;
	uint32 CycleTimeSecond;
	uint32 CycleTimeNanoSecond;
	uint32 ExtendedTime;
	uint16 GateControlDepth;
	uint16 ReleaseAdvanceTime;
	uint16 HoldAdvanceTime;
	uint8 PreemptionClassic;
	const Dwmac_Ip_TxGateControl *GateControlList;
}Dwmac_Ip_TxTimeAwareShaper;

/*!
 * @brief Specialization of ring configuration for Tx Rings
 */
typedef struct sDwmac_Ip_TxRingConfigType
{
	uint32 Weight;                          /*!< Scheduling weight/quantum for DCB queues */
	uint32 IdleSlopeCredit;                 /*!< Idle slope credit for AVB queues */
	uint32 SendSlopeCredit;                 /*!< Send slope credit for AVB queues */
	uint32 HiCredit;                        /*!< High credit limit for AVB queues */
	sint32 LoCredit;                        /*!< Low credit limit for AVB queues */
	Dwmac_Ip_BufferDescriptorType *RingDesc; /*!< Buffer descriptor ring start address. */
	Dwmac_Ip_ChCallbackType Callback;        /*!< Callback function for current channel. */
	uint8 *Buffer;                          /*!< Buffer data pool start address */
	uint32 Interrupts;                      /*!< Channel interrupt sources. A logical OR of "Dwmac_Ip_ChInterruptType". */
	uint16 BufferLen;                       /*!< Length of each individual buffer in a pool */
	uint16 RingSize;                        /*!< Buffer descriptors number. */
	uint8 PriorityMask;                     /*!< A logical OR of "Dwmac_Ip_VlanPriorityType". */
	uint8 DmaBurstLength;                   /*!< Maximum number of beats in one DMA block data transfer. */
	Dwmac_Ip_OperationModeType QueueOpMode;  /*!< Queue operation mode */
} Dwmac_Ip_TxRingConfigType;


/*!
 * @brief Specialization of ring configuration for Rx Rings
 * @implements Dwmac_Ip_BufferConfigType_structure
 */
typedef struct sDwmac_Ip_RxRingConfigType
{
	Dwmac_Ip_BufferDescriptorType *RingDesc; /*!< Buffer descriptor ring start address. */
	Dwmac_Ip_ChCallbackType Callback;        /*!< Callback function for current channel. */
	uint8 *Buffer;                          /*!< Buffer data pool start address */
	uint32 Interrupts;                      /*!< Channel interrupt sources. A logical OR of "Dwmac_Ip_ChInterruptType". */
	uint16 BufferLen;                       /*!< Length of each individual buffer in a pool */
	uint16 RingSize;                        /*!< Buffer descriptors number. */
	uint8 PriorityMask;                     /*!< A logical OR of "Dwmac_Ip_VlanPriorityType". */
	uint8 DmaBurstLength;                   /*!< Maximum number of beats in one DMA block data transfer. */
} Dwmac_Ip_RxRingConfigType;


/*!
 * @brief Send/Receive buffer information for the user
 * @implements Dwmac_Ip_BufferType_structure
 */
typedef struct
{
	uint8 *Data;    /*!< Pointer to the data buffer */
	uint16 Length;  /*!< Length of the data buffer */
} Dwmac_Ip_BufferType;

/*!
 * @brief Defines the timestamp
 * @implements Dwmac_Ip_TimestampType_structure
 */
typedef struct
{
	uint32 nanoseconds;  /*!< Nanoseconds part of the time. */
	uint32 seconds;      /*!< The 32 least significant bits of the 48 bits seconds part of the time. */
	uint16 secondsHi;    /*!< The 16 most significant bits of the 48 bit seconds part of the time. */
} Dwmac_Ip_TimestampType;

/*!
 * @brief Defines a structure to configure the system time
 * @implements Dwmac_Ip_SysTimeConfigType_structure
 */
typedef struct
{
	uint8 SubSecondInc;                        /*!< The value in nanoseconds to be accumulated every clock cycle. */
	uint8 SubNanoSecondsInc;                   /*!< The value in sub-nanoseconds to be accumulated every clock cycle, represented in nanoseconds multiplied by 2^8.
													For example, if the required increment is 5.3ns, then subSecondInc should be 0x05 and subNanosecondsInc should
													be 0x4C (0.3 * 2^8). */
	Dwmac_Ip_TimestampType * InitialTimestamp;  /*!< Nanoseconds part of the time. */
} Dwmac_Ip_SysTimeConfigType;

/*!
 * @brief Transmit options for a particular frame.
 * @implements Dwmac_Ip_TxOptionsType_structure
 */
typedef struct
{
	boolean NoInt;                               /*!< Does not generate interrupt on transmit completion. */
	Dwmac_Ip_CrcPadControlType CrcPadIns;         /*!< Controls the CRC and pad insertion for Tx packet. */
	Dwmac_Ip_ChecksumInsControlType ChecksumIns;  /*!< Controls the IP checksum insertion for Tx packet. */
} Dwmac_Ip_TxOptionsType;

/*!
 * @brief Detailed status of a transmit buffer descriptor
 * @implements Dwmac_Ip_TxInfoType_structure
 */
typedef struct
{
	uint32 ErrMask;            /*!< Mask of DWMAC_TX_ERR_*, representing the errors that occurred. */
	Dwmac_Ip_TimestampType Timestamp;  /*!< The timestamp of the transmitted packet. */
} Dwmac_Ip_TxInfoType;

typedef void (*Dwmac_Ip_PPSinCallbackType)(const uint8 Instance, const Dwmac_Ip_TimestampType time);

typedef void (*Dwmac_Ip_PPSoutCallbackType)(const uint8 Instance, const uint8 Channel);

/*! @brief When set, it indicates that the Checksum Offload engine detected an IP header error. */
#define DWMAC_TX_ERR_IP_HEADER_ERROR         (0x00001U)

/*! @brief When set, it indicates that the MAC transmitter has experienced a jabber time-out. */
#define DWMAC_TX_ERR_JABBER_TIMEOUT          (0x04000U)

/*! @brief When set, it indicates that the DWMAC module flushed the packet because of a
 *         software flush command given by the CPU. */
#define DWMAC_TX_ERR_PACKET_FLUSHED          (0x02000U)

/*! @brief When set, it indicates that the Checksum Offload engine had a failure and did not
 *         insert any checksum into the encapsulated TCP, UDP, or ICMP payload. */
#define DWMAC_TX_ERR_PAYLOAD_CHECKSUM_ERROR  (0x01000U)

/*! @brief When set, it indicates that Loss of Carrier occurred during packet transmission.
 *         This is valid only for the packets transmitted without collision and when the MAC
 *         operates in the half-duplex mode. */
#define DWMAC_TX_ERR_LOSS_OF_CARRIER         (0x00800U)

/*! @brief When set, it indicates that the carrier sense signal form the PHY was not asserted
 *        during transmission. */
#define DWMAC_TX_ERR_NO_CARRIER              (0x00400U)

/*! @brief When set, it indicates that packet transmission was aborted because a collision
 *         occurred after the collision window (64 byte times including Preamble in MII mode
 *         and 512 byte times including Preamble and Carrier Extension in GMII mode).
 *         This bit is not valid if Underflow Error is set. */
#define DWMAC_TX_ERR_LATE_COLLISION          (0x00200U)

/*! @brief When set, it indicates that the transmission was aborted after 16 successive
 *         collisions while attempting to transmit the current packet. */
#define DWMAC_TX_ERR_EXCESSIVE_COLLISION     (0x00100U)

/*! @brief When set, it indicates that the transmission ended because of excessive deferral of
 *         over 24,288 bit times (155,680 bits times in 1000 Mbps mode or Jumbo Packet enabled mode)
 *         if deferral check was set at init. */
#define DWMAC_TX_ERR_EXCESSIVE_DEFERRAL      (0x00008U)

/*! @brief When set, it indicates that the MAC aborted the packet because the data arrived late
 *         from the system memory. */
#define DWMAC_TX_ERR_UNDERFLOW_ERROR         (0x00004U)

/*!
 * @brief Detailed status of a receive buffer descriptor
 * @implements Dwmac_Ip_RxInfoType_structure
 */
typedef struct
{
	uint32 ErrMask;                    /*!< Mask of DWMAC_RX_ERR_* , representing the errors that occurred. */
	uint16 PktLen;                     /*!< Byte length of the received packet that was transferred to system memory (including CRC). */
	Dwmac_Ip_PayloadType PayloadType;   /*!< The type of payload encapsulated in the IP datagram (this field is valid only if the
											Checksum Offloading feature is enabled when initializing the DWMAC module). */
	boolean Ipv6;                      /*!< Indicates that the frame is an IPv6 frame (this field is valid only if the
											Checksum Offloading feature is enabled when initializing the DWMAC module). */
	boolean Ipv4;                      /*!< Indicates that the frame is an IPv4 frame (this field is valid only if the
											Checksum Offloading feature is enabled when initializing the DWMAC module). */
	boolean IpPayloadErr;              /*!< Indicates that an IP payload error has occurred (this field is valid only if the
											Checksum Offloading feature is enabled when initializing the DWMAC module). */
	boolean IpHeaderErr;               /*!< Indicates that an IP header error has occurred (this field is valid only if the
											Checksum Offloading feature is enabled when initializing the DWMAC module). */
	uint16 OuterVlanTag;               /*!< Contains the outer VLAN tag of the received packet. */
	uint16 InnerVlanTag;               /*!< Contains the inner VLAN tag of the received packet. This is valid only when
											Double VLAN tag processing is enabled. */
	Dwmac_Ip_TimestampType Timestamp;   /*!< The timestamp of the received packet. */
} Dwmac_Ip_RxInfoType;

/*! @brief When this bit is set, it indicates that a CRC Error occurred on the received packet. */
#define DWMAC_RX_ERR_CRC_ERROR           (0x01000000U)

/*! @brief When this bit is set, it indicates that the received packet has a non-integer multiple
 *         of bytes (odd nibbles). This bit is valid only in the MII Mode. */
#define DWMAC_RX_ERR_DRIBBLE_ERROR       (0x00080000U)

/*! @brief When this bit is set, it indicates that the Receive error signal and Receive data valid signal
 *         are asserted during packet reception. This error also includes carrier extension error
 *         in the GMII and half-duplex mode. */
#define DWMAC_RX_ERR_RECEIVE_ERROR       (0x00100000U)

/*! @brief When this bit is set, it indicates that the Receive Watchdog Timer has expired while
 *         receiving the current packet. The current packet is truncated after watchdog timeout. */
#define DWMAC_RX_ERR_WATCHDOG_TIMEOUT    (0x00400000U)

/*! @brief When this bit is set, it indicates that the received packet is damaged because of
 *         buffer overflow in Rx FIFO. */
#define DWMAC_RX_ERR_OVERFLOW_ERROR      (0x00200000U)

/*! @brief When this bit is set, it indicates that the packet length exceeds the specified maximum
 *         Ethernet size of 1518, 1522, or 2000 bytes (9018 or 9022 bytes if jumbo packet enable is set). */
#define DWMAC_RX_ERR_GIANT_PACKET        (0x00800000U)

/*!
 * @brief Defines the VLAN configuration structure
 * @implements Dwmac_Ip_VlanConfigType_structure
 */
typedef struct
{
	boolean EnDoubleVlan;                        /*!< Enables processing of up to two VLAN tags on Tx and Rx (if present). */
	boolean EnSvlan;                             /*!< Enables MAC transmitter and receiver to consider the S-VLAN packets (Type = 0x88A8) as valid VLAN tagged packets. */
	Dwmac_Ip_VlanInsControlType OuterVlanIns;     /*!< Selects if outer VLAN tag and type are deleted, inserted or replaced in transmitted packets. */
	Dwmac_Ip_VlanInsControlType InnerVlanIns;     /*!< Selects if inner VLAN tag and type are deleted, inserted or replaced in transmitted packets. Effective only if double
													  VLAN processing is enabled. */
	Dwmac_Ip_VlanStripControlType OuterVlanStrip; /*!< Selects if outer VLAN tag is stripped in received packets. */
	Dwmac_Ip_VlanStripControlType InnerVlanStrip; /*!< Selects if inner VLAN tag is stripped in received packets. */
} Dwmac_Ip_VlanConfigType;

/*!
 * @brief Defines the VLAN filtering and matching options for received packets
 * @implements Dwmac_Ip_VlanRxFilterType_structure
 */
typedef struct
{
	boolean EnInnerVlanMatch;  /*!< When true, the MAC receiver enables operation on the inner VLAN tag (if present). When false, the MAC receiver enables
									operation on the outer VLAN tag (if present). */
	boolean EnSvlanMatch;      /*!< When true, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When false, the MAC
									receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets. */
	boolean DisVlanTypeMatch;  /*!< When true, the MAC does not check whether the inner VLAN tag (if inner VLAN match is enabled) is of type S-VLAN or C-VLAN.
									When false, the MAC filters or matches the inner VLAN tag (if inner VLAN match is enabled) only when VLAN tag type is
									similar to the one specified by the Enable S-VLAN Match for received Frames.*/
	boolean EnInverseMatch;    /*!< When true, enables VLAN tag inverse filter match. */
	boolean En12bitMatch;      /*!< When true, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag.
									When false, the complete 16-bit VLAN tag is compared. */
} Dwmac_Ip_VlanRxFilterType;

/** @cond DRIVER_INTERNAL_USE_ONLY */
/*!
 * @brief Defines the DWMAC module configuration structure
 * @implements Dwmac_Ip_ConfigType_structure
 */
typedef struct sDwmac_Ip_ConfigType
{
	uint8 RxRingCount;                         /*!< The number of Receive rings to be used by the driver. */
	uint8 TxRingCount;                         /*!< The number of Transmit rings to be used by the driver. */
	uint32 Interrupts;                         /*!< General interrupt sources. A logical OR of "Dwmac_Ip_InterruptType". */
	Dwmac_Ip_CallbackType Callback;             /*!< Callback function */
	Dwmac_Ip_MiiModeType MiiMode;               /*!< MII mode. */
	Dwmac_Ip_TxSchedAlgoType TxSchedAlgo;       /*!< Configures the global Tx scheduling algorithm affecting all Tx Queues */
	/* MAC configuration */
	Dwmac_Ip_SpeedType Speed;                   /*!< Speed. */
	Dwmac_Ip_DuplexType Duplex;                 /*!< Duplex. */
	uint32 MacConfig;                          /*!< Configures the operating mode of the MAC. A logical OR of "Dwmac_Ip_MacConfigType". */
	uint32 MacPktFilterConfig;                 /*!< Configures the MAC packet filter. A logical OR of "Dwmac_Ip_PacketFilterConfigType". */
	boolean EnableCtrl;                        /*!< Configures whether the controller is enabled at initialization. */
	Dwmac_Ip_PPSinCallbackType PPSinCallbackFunc;
	Dwmac_Ip_PPSoutCallbackType PPSoutCallbackFunc;
} Dwmac_Ip_ConfigType;
/** @endcond */

/** @cond DRIVER_INTERNAL_USE_ONLY */
/*!
 * @brief Internal driver state structure
 * @implements Dwmac_Ip_StateType_structure
 */
typedef struct sDwmac_Ip_StateType
{
	Dwmac_Ip_CallbackType Callback;                                          /*!< Callback function for general interrupts. */
	Dwmac_Ip_ChCallbackType RxChCallback[FEATURE_DWMAC_NUM_CHANNELS];         /*!< Callback function for receive channels. */
	Dwmac_Ip_ChCallbackType TxChCallback[FEATURE_DWMAC_NUM_CHANNELS];         /*!< Callback function for transmit channels. */
	Dwmac_Ip_BufferDescriptorType *TxCurrentDesc[FEATURE_DWMAC_NUM_CHANNELS]; /*!< The current available transmit buffer descriptor pointer array. */
	Dwmac_Ip_BufferDescriptorType *RxCurrentDesc[FEATURE_DWMAC_NUM_CHANNELS]; /*!< The current available receive buffer descriptor pointer array. */
	Dwmac_Ip_BufferDescriptorType *RxAllocDesc[FEATURE_DWMAC_NUM_CHANNELS];   /*!< Pointer array used for enqueuing Rx buffers provided using Dwmac_Ip_ProvideRxBuff. */
	uint16 RxRingCount;
	uint16 TxRingCount;
	boolean EnableMDIO;                                                     /*!< Variable which indicates if Gmap_Ip_EnableMDIO API was called. */
	Dwmac_Ip_PPSinCallbackType PPSinCallback;
	Dwmac_Ip_PPSoutCallbackType PPSoutCallback;
} Dwmac_Ip_StateType;
/** @endcond */


#ifdef __cplusplus
}
#endif

/** @} */

#endif /* DWMAC_IP_TYPES_H */
