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

#ifndef ETH_PBCFG_H
#define ETH_PBCFG_H

/**
*   @file
*
*   @addtogroup ETH_DRIVER_CONFIGURATION Ethernet Driver Configuration
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
                                         INCLUDE FILES
 1) system and project includes
 2) needed interfaces from external units
 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
                                SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ETH_PBCFG_VENDOR_ID                     212
#define ETH_PBCFG_AR_RELEASE_MAJOR_VERSION      4
#define ETH_PBCFG_AR_RELEASE_MINOR_VERSION      4
#define ETH_PBCFG_AR_RELEASE_REVISION_VERSION   0
#define ETH_PBCFG_SW_MAJOR_VERSION              1
#define ETH_PBCFG_SW_MINOR_VERSION              0
#define ETH_PBCFG_SW_PATCH_VERSION              5

/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
                                        LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define ETH_CONFIG_PB \
    extern const Eth_ConfigType Eth_Config;


#ifndef ETH_MDIO_CLAUSE22_API
    #define ETH_MDIO_CLAUSE22_API    (STD_ON)
#endif








#ifndef EthConf_EthCtrlConfig_EthCtrlConfig_0
    /*! @brief Controller symbolic name to be passed to API functions that require CtrlIdx */
    #define EthConf_EthCtrlConfig_EthCtrlConfig_0    (0U)
#elif (EthConf_EthCtrlConfig_EthCtrlConfig_0 != 0)
    #error "[TPS_ECUC_06074] Invalid configuration due to symbolic name values"
#endif


#ifndef EthConf_EthCtrlConfigIngressFifo_EthCtrlConfigIngressFifo_0
    /*! @brief Controller symbolic name to be passed to API functions that require FifoIdx */
    #define EthConf_EthCtrlConfigIngressFifo_EthCtrlConfigIngressFifo_0        (0U)
#elif (EthConf_EthCtrlConfigIngressFifo_EthCtrlConfigIngressFifo_0 != 0)
    #error "[TPS_ECUC_06074] Invalid configuration due to symbolic name values"
#endif


/* Maximum number of configured Tx FIFOs */
#ifndef ETH_MAX_TXFIFO_SUPPORTED
    /*! @brief Maximum number of configured Tx FIFOs */
    #define ETH_MAX_TXFIFO_SUPPORTED        (1U)
#elif (ETH_MAX_TXFIFO_SUPPORTED < 1)
    #undef ETH_MAX_TXFIFO_SUPPORTED
    #define ETH_MAX_TXFIFO_SUPPORTED        (1U)
#endif


/* Maximum number of configured Rx FIFOs */
#ifndef ETH_MAX_RXFIFO_SUPPORTED
    /*! @brief Maximum number of configured Rx FIFOs */
    #define ETH_MAX_RXFIFO_SUPPORTED        (1U)
#elif (ETH_MAX_RXFIFO_SUPPORTED < 1)
    #undef ETH_MAX_RXFIFO_SUPPORTED
    #define ETH_MAX_RXFIFO_SUPPORTED        (1U)
#endif


/* Maximum number of configured buffers per Tx FIFO */
#ifndef ETH_MAX_TXBUFF_SUPPORTED
    /*! @brief Maximum number of configured buffers per Tx FIFO */
    #define ETH_MAX_TXBUFF_SUPPORTED        (4U)
#elif (ETH_MAX_TXBUFF_SUPPORTED < 4)
    #undef ETH_MAX_TXBUFF_SUPPORTED
    #define ETH_MAX_TXBUFF_SUPPORTED        (4U)
#endif


/* Maximum number of configured buffers per Rx FIFO */
#ifndef ETH_MAX_RXBUFF_SUPPORTED
    /*! @brief Maximum number of configured buffers per Rx FIFO */
    #define ETH_MAX_RXBUFF_SUPPORTED        (4U)
#elif (ETH_MAX_RXBUFF_SUPPORTED < 4)
    #undef ETH_MAX_RXBUFF_SUPPORTED
    #define ETH_MAX_RXBUFF_SUPPORTED        (4U)
#endif






/*==================================================================================================
                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
                                       LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* ETH_PBCFG_H */
