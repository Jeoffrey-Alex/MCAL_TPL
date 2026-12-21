/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : ETH
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/

#ifndef DWMAC_IP_FEATURES_H
#define DWMAC_IP_FEATURES_H

/**
*   @file
*   @implements Dwmac_Ip_Features.h_Artifact
*   @addtogroup DWMAC_DRIVER_CONFIGURATION DWMAC Driver Configuration
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*
* @page misra_violations MISRA-C:2012 violations
*
*
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define DWMAC_IP_FEATURES_VENDOR_ID                    212
#define DWMAC_IP_FEATURES_AR_RELEASE_MAJOR_VERSION     4
#define DWMAC_IP_FEATURES_AR_RELEASE_MINOR_VERSION     4
#define DWMAC_IP_FEATURES_AR_RELEASE_REVISION_VERSION  0
#define DWMAC_IP_FEATURES_SW_MAJOR_VERSION             1
#define DWMAC_IP_FEATURES_SW_MINOR_VERSION             0
#define DWMAC_IP_FEATURES_SW_PATCH_VERSION             5

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       DEFINES AND MACROS
==================================================================================================*/

[!NOCODE!][!// Include specific header file
    [!CODE!][!//
    /*! @brief Number of instances */
    #define FEATURE_DWMAC_NUM_INSTANCES              (1U)
    /*! @brief Number of DMA channels (Assumption: DmaChannels = TxQueues = Rx Queues) */
    #define FEATURE_DWMAC_NUM_CHANNELS               (4U)
    /*! @brief Number of MTL queues (Assumption: TxQueues = Rx Queues) */
    #define FEATURE_DWMAC_NUM_QUEUES                 (4U)

    /*! @brief The common interrupts */
    #define FEATURE_DWMAC_COMMON_IRQS                { DWMAC0_Common_IRQn }
    /*! @brief The transmission interrupts */
    #define FEATURE_DWMAC_TX_IRQS                    { DWMAC0_Common_IRQn }
    /*! @brief The reception interrupts */
    #define FEATURE_DWMAC_RX_IRQS                    { DWMAC0_Common_IRQn }

    /*! @brief The common interrupt handlers */
    #define FEATURE_DWMAC_COMMON_IRQ_HDLRS           { DWMAC0_Common_IRQHandler }
    /*! @brief The transmission interrupt handlers */
    #define FEATURE_DWMAC_TX_IRQ_HDLRS               { {DWMAC0_CH0_TX_IRQHandler, DWMAC0_CH1_TX_IRQHandler, DWMAC0_CH2_TX_IRQHandler, DWMAC0_CH3_TX_IRQHandler }
    /*! @brief The reception interrupts handlers */
    #define FEATURE_DWMAC_RX_IRQ_HDLRS               { {DWMAC0_CH0_RX_IRQHandler, DWMAC0_CH1_RX_IRQHandler, DWMAC0_CH2_RX_IRQHandler, DWMAC0_CH3_RX_IRQHandler }

    /*! @brief Definitions used for the different IRQ configurations */
    #define FEATURE_DWMAC_UNIFIED_CH_IRQS            (1U)
    #define FEATURE_DWMAC_INDIVIDUAL_CH_IRQS         (0U)

    /*! @brief Definition used for aligning the buffer pools and buffer descriptors */
    #define FEATURE_DWMAC_DATA_BUS_WIDTH_BITS        (64UL)
    #define FEATURE_DWMAC_DATA_BUS_WIDTH_BYTES       (FEATURE_DWMAC_DATA_BUS_WIDTH_BITS / 8UL)
    #define FEATURE_DWMAC_LOG2_DATA_BUS_WIDTH_BYTES  (3UL)
    /*! @brief Maximum number of beats in a a data-bus (AXI/AHB) burst */
    #define FEATURE_DWMAC_MAX_DATA_BUS_BURST_LENGTH  (32UL)
    /*! @brief Definition used for aligning the buffer descriptors */
    #define FEATURE_DWMAC_BUFFDESCR_ALIGNMENT_BITS   (FEATURE_DWMAC_DATA_BUS_WIDTH_BITS)
    #define FEATURE_DWMAC_BUFFDESCR_ALIGNMENT_BYTES  (FEATURE_DWMAC_DATA_BUS_WIDTH_BYTES)
    /*! @brief Definition used for aligning the buffer pools */
    #define FEATURE_DWMAC_BUFF_ALIGNMENT_BITS        (FEATURE_DWMAC_MAX_DATA_BUS_BURST_LENGTH * FEATURE_DWMAC_DATA_BUS_WIDTH_BITS)
    #define FEATURE_DWMAC_BUFF_ALIGNMENT_BYTES       (FEATURE_DWMAC_MAX_DATA_BUS_BURST_LENGTH * FEATURE_DWMAC_DATA_BUS_WIDTH_BYTES)
    /*! @brief Definition used for aligning the buffer length */
    #define FEATURE_DWMAC_BUFFLEN_ALIGNMENT_BYTES    (FEATURE_DWMAC_DATA_BUS_WIDTH_BYTES)

    /*! @brief Minimum allocatable unit in a Tx FIFO */
    #define FEATURE_DWMAC_MTL_TX_FIFO_BLOCK_SIZE     (256U)
    /*! @brief Minimum allocatable unit in an Rx FIFO */
    #define FEATURE_DWMAC_MTL_RX_FIFO_BLOCK_SIZE     (256U)

    /*! @brief MTL Transmit FIFO Pool Size */
    #define FEATURE_DWMAC_MTL_RX_POOL_SIZE           (16384U)
    /*! @brief MTL Receive FIFO Pool Size */
    #define FEATURE_DWMAC_MTL_TX_POOL_SIZE           (16384U)

    /*! @brief Definition used for aligning the total ring length (ringSize * buffLen) */
    #define FEATURE_DWMAC_TXRINGLEN_ALIGNMENT_BYTES  (FEATURE_DWMAC_MTL_TX_FIFO_BLOCK_SIZE)
    /*! @brief Definition used for aligning the total ring length (ringSize * buffLen) */
    #define FEATURE_DWMAC_RXRINGLEN_ALIGNMENT_BYTES  (FEATURE_DWMAC_MTL_RX_FIFO_BLOCK_SIZE)

    /*! @brief Definitions used for the Application Interface Parameters */
    #define FEATURE_DWMAC_DATA_BUS_AXI               (0U)
    #define FEATURE_DWMAC_DATA_BUS_AHB               (0U)

    /*! @brief Definitions used for the PHY Interface Parameters */
    #define FEATURE_DWMAC_RGMII_EN                   (1U)
    #define FEATURE_DWMAC_SGMII_EN                   (0U)
    #define FEATURE_DWMAC_SMII_EN                    (0U)

    /*! @brief Definitions used for the Low Power Management Parameters */
    #define FEATURE_DWMAC_PMT_EN                     (1U)

    /*! @brief Definitions used for the TCPIP Offloading Parameters */
    #define FEATURE_DWMAC_ARP_EN                     (1U)

    /*! @brief Definitions used for the Automotive Safety Parameters */
    #define FEATURE_DWMAC_ASP_ALL                    (0U)
    #define FEATURE_DWMAC_ASP_ECC                    (0U)

    /*! @brief Definitions used for the Filtering Parameters */
    #define FEATURE_DWMAC_HASH_EN                    (1U)
    #define FEATURE_DWMAC_HASH_TABLE_SZ              (64U)
    #define FEATURE_DWMAC_HASH_TABLE_MSB_SHIFT       (26U)

    /*! @brief Number of VLAN Rx filters */
    #define FEATURE_DWMAC_VLAN_RX_FILTERS_NUM        (32U)

	/*! @brief Number of PPS Output Channel */
	#define FEATURE_DWMAC_PPSOUT_NUM                 (1U)
	/*! @brief Number of PPSin Catch source */
	#define FEATURE_DWMAC_PPSIN_NUM                  (5U)

    [!ENDCODE!]
[!ENDNOCODE!][!//
/*==================================================================================================
                                             ENUMS
==================================================================================================*/

/*==================================================================================================
                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
                                     FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* DWMAC_IP_FEATURES_H */
