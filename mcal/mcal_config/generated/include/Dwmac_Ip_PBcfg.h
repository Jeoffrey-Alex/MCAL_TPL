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

#ifndef DWMAC_IP_PBCFG_H
#define DWMAC_IP_PBCFG_H

/**
*   @file
*
*   @addtogroup DWMAC_DRIVER_CONFIGURATION DWMAC Driver Configuration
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
#define DWMAC_IP_PBCFG_VENDOR_ID                     212
#define DWMAC_IP_PBCFG_AR_RELEASE_MAJOR_VERSION      4
#define DWMAC_IP_PBCFG_AR_RELEASE_MINOR_VERSION      4
#define DWMAC_IP_PBCFG_AR_RELEASE_REVISION_VERSION   0
#define DWMAC_IP_PBCFG_SW_MAJOR_VERSION              1
#define DWMAC_IP_PBCFG_SW_MINOR_VERSION              0
#define DWMAC_IP_PBCFG_SW_PATCH_VERSION              5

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
                                       GLOBAL VARIABLES
==================================================================================================*/
#define DWMAC_CONFIG_PB \
    extern const Dwmac_CtrlConfigType Dwmac_aCtrlConfigPB[];

/*! @brief Device instance number */
#ifndef INST_DWMAC_0
    #define INST_DWMAC_0    (0U)
#elif (INST_DWMAC_0 != 0)
    #error "[TPS_ECUC_06074] Invalid configuration due to symbolic name values"
#endif



/* Used for allocation of TX buffers */
#ifndef DWMAC_0_TXRING_0_DESCR
    #define DWMAC_0_TXRING_0_DESCR
#endif
#ifndef DWMAC_0_TXRING_0_DATA
    #define DWMAC_0_TXRING_0_DATA
#endif


/* Used for allocation of RX buffers */
#ifndef DWMAC_0_RXRING_0_DESCR
    #define DWMAC_0_RXRING_0_DESCR
#endif
#ifndef DWMAC_0_RXRING_0_DATA
    #define DWMAC_0_RXRING_0_DATA
#endif


/* Maximum number of configured buffers for a Tx Ring */
#ifndef DWMAC_0_MAX_TXBUFF_SUPPORTED
    #define DWMAC_0_MAX_TXBUFF_SUPPORTED    (4U)
#elif (DWMAC_0_MAX_TXBUFF_SUPPORTED < 4)
    #undef DWMAC_0_MAX_TXBUFF_SUPPORTED
    #define DWMAC_0_MAX_TXBUFF_SUPPORTED    (4U)
#endif


/* Maximum number of configured buffers for an Rx Ring */
#ifndef DWMAC_0_MAX_RXBUFF_SUPPORTED
    #define DWMAC_0_MAX_RXBUFF_SUPPORTED    (4U)
#elif (DWMAC_0_MAX_RXBUFF_SUPPORTED < 4)
    #undef DWMAC_0_MAX_RXBUFF_SUPPORTED
    #define DWMAC_0_MAX_RXBUFF_SUPPORTED    (4U)
#endif


/* Maximum length of a single buffer across all Tx Rings */
#ifndef DWMAC_0_MAX_TXBUFFLEN_SUPPORTED
    #define DWMAC_0_MAX_TXBUFFLEN_SUPPORTED    (1536U)
#elif (DWMAC_0_MAX_TXBUFFLEN_SUPPORTED < 1536)
    #undef DWMAC_0_MAX_TXBUFFLEN_SUPPORTED
    #define DWMAC_0_MAX_TXBUFFLEN_SUPPORTED    (1536U)
#endif


/* Maximum length of a single buffer across all Rx Rings */
#ifndef DWMAC_0_MAX_RXBUFFLEN_SUPPORTED
    #define DWMAC_0_MAX_RXBUFFLEN_SUPPORTED    (1536U)
#elif (DWMAC_0_MAX_RXBUFFLEN_SUPPORTED < 1536)
    #undef DWMAC_0_MAX_RXBUFFLEN_SUPPORTED
    #define DWMAC_0_MAX_RXBUFFLEN_SUPPORTED    (1536U)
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

#endif /* DWMAC_IP_PBCFG_H */

