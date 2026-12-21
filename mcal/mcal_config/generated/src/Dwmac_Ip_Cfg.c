//PRQA S 0292, 0380, 3408 EOF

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
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Dwmac_Ip_Types.h"
#include "Dwmac_Ip_Cfg.h"
#include "Mcal.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define DWMAC_IP_CFG_VENDOR_ID_C                     212
#define DWMAC_IP_CFG_AR_RELEASE_MAJOR_VERSION_C      4
#define DWMAC_IP_CFG_AR_RELEASE_MINOR_VERSION_C      4
#define DWMAC_IP_CFG_AR_RELEASE_REVISION_VERSION_C   0
#define DWMAC_IP_CFG_SW_MAJOR_VERSION_C              1
#define DWMAC_IP_CFG_SW_MINOR_VERSION_C              0
#define DWMAC_IP_CFG_SW_PATCH_VERSION_C              5

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Checks against Dwmac_Ip_Types.h */
#if (DWMAC_IP_CFG_VENDOR_ID_C != DWMAC_IP_TYPES_VENDOR_ID)
    #error "Dwmac_Ip_Cfg.c and Dwmac_Ip_Types.h have different vendor ids"
#endif
#if ((DWMAC_IP_CFG_AR_RELEASE_MAJOR_VERSION_C    != DWMAC_IP_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (DWMAC_IP_CFG_AR_RELEASE_MINOR_VERSION_C    != DWMAC_IP_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (DWMAC_IP_CFG_AR_RELEASE_REVISION_VERSION_C != DWMAC_IP_TYPES_AR_RELEASE_REVISION_VERSION))
     #error "AUTOSAR Version Numbers of Dwmac_Ip_Cfg.h and Dwmac_Ip_Types.h are different"
#endif
#if ((DWMAC_IP_CFG_SW_MAJOR_VERSION_C != DWMAC_IP_TYPES_SW_MAJOR_VERSION) || \
     (DWMAC_IP_CFG_SW_MINOR_VERSION_C != DWMAC_IP_TYPES_SW_MINOR_VERSION) || \
     (DWMAC_IP_CFG_SW_PATCH_VERSION_C != DWMAC_IP_TYPES_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Dwmac_Ip_Cfg.c and Dwmac_Ip_Types.h are different"
#endif

/* Checks against Dwmac_Ip_Cfg.h */
#if (DWMAC_IP_CFG_VENDOR_ID_C != DWMAC_IP_CFG_VENDOR_ID)
    #error "Dwmac_Ip_Cfg.c and Dwmac_Ip_Cfg.h have different vendor ids"
#endif
#if ((DWMAC_IP_CFG_AR_RELEASE_MAJOR_VERSION_C    != DWMAC_IP_CFG_AR_RELEASE_MAJOR_VERSION) || \
     (DWMAC_IP_CFG_AR_RELEASE_MINOR_VERSION_C    != DWMAC_IP_CFG_AR_RELEASE_MINOR_VERSION) || \
     (DWMAC_IP_CFG_AR_RELEASE_REVISION_VERSION_C != DWMAC_IP_CFG_AR_RELEASE_REVISION_VERSION))
     #error "AUTOSAR Version Numbers of Dwmac_Ip_Cfg.h and Dwmac_Ip_Cfg.h are different"
#endif
#if ((DWMAC_IP_CFG_SW_MAJOR_VERSION_C != DWMAC_IP_CFG_SW_MAJOR_VERSION) || \
     (DWMAC_IP_CFG_SW_MINOR_VERSION_C != DWMAC_IP_CFG_SW_MINOR_VERSION) || \
     (DWMAC_IP_CFG_SW_PATCH_VERSION_C != DWMAC_IP_CFG_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Dwmac_Ip_Cfg.c and Dwmac_Ip_Cfg.h are different"
#endif

#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    /* Checks against Mcal.h */
    #if ((DWMAC_IP_CFG_AR_RELEASE_MAJOR_VERSION_C != MCAL_AR_RELEASE_MAJOR_VERSION) || \
         (DWMAC_IP_CFG_AR_RELEASE_MINOR_VERSION_C != MCAL_AR_RELEASE_MINOR_VERSION))
        #error "AUTOSAR Version Numbers of Dwmac_Ip_Cfg.h and Mcal.h are different"
    #endif
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/


/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
#define ETH_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
#include "Eth_MemMap.h"


#ifdef DWMAC_0_RXRING_0_DESCR
    /*! @brief Reception buffer descriptors for Rx Ring 0 */
    VAR_ALIGN(Dwmac_Ip_BufferDescriptorType DWMAC_0_RxRing_0_DescBuffer[DWMAC_0_MAX_RXBUFF_SUPPORTED], FEATURE_DWMAC_BUFFDESCR_ALIGNMENT_BYTES)
#endif
#ifdef DWMAC_0_RXRING_0_DATA
    /*! @brief Reception data buffers for Rx Ring 0 */
    VAR_ALIGN(uint8 DWMAC_0_RxRing_0_DataBuffer[(DWMAC_0_MAX_RXBUFF_SUPPORTED * DWMAC_0_MAX_RXBUFFLEN_SUPPORTED)], FEATURE_DWMAC_BUFF_ALIGNMENT_BYTES)
#endif

#ifdef DWMAC_0_RXRING_1_DESCR
    /*! @brief Reception buffer descriptors for Rx Ring 1 */
    VAR_ALIGN(Dwmac_Ip_BufferDescriptorType DWMAC_0_RxRing_1_DescBuffer[DWMAC_0_MAX_RXBUFF_SUPPORTED], FEATURE_DWMAC_BUFFDESCR_ALIGNMENT_BYTES)
#endif
#ifdef DWMAC_0_RXRING_1_DATA
    /*! @brief Reception data buffers for Rx Ring 1 */
    VAR_ALIGN(uint8 DWMAC_0_RxRing_1_DataBuffer[(DWMAC_0_MAX_RXBUFF_SUPPORTED * DWMAC_0_MAX_RXBUFFLEN_SUPPORTED)], FEATURE_DWMAC_BUFF_ALIGNMENT_BYTES)
#endif

#ifdef DWMAC_0_RXRING_2_DESCR
    /*! @brief Reception buffer descriptors for Rx Ring 2 */
    VAR_ALIGN(Dwmac_Ip_BufferDescriptorType DWMAC_0_RxRing_2_DescBuffer[DWMAC_0_MAX_RXBUFF_SUPPORTED], FEATURE_DWMAC_BUFFDESCR_ALIGNMENT_BYTES)
#endif
#ifdef DWMAC_0_RXRING_2_DATA
    /*! @brief Reception data buffers for Rx Ring 2 */
    VAR_ALIGN(uint8 DWMAC_0_RxRing_2_DataBuffer[(DWMAC_0_MAX_RXBUFF_SUPPORTED * DWMAC_0_MAX_RXBUFFLEN_SUPPORTED)], FEATURE_DWMAC_BUFF_ALIGNMENT_BYTES)
#endif

#ifdef DWMAC_0_RXRING_3_DESCR
    /*! @brief Reception buffer descriptors for Rx Ring 3 */
    VAR_ALIGN(Dwmac_Ip_BufferDescriptorType DWMAC_0_RxRing_3_DescBuffer[DWMAC_0_MAX_RXBUFF_SUPPORTED], FEATURE_DWMAC_BUFFDESCR_ALIGNMENT_BYTES)
#endif
#ifdef DWMAC_0_RXRING_3_DATA
    /*! @brief Reception data buffers for Rx Ring 3 */
    VAR_ALIGN(uint8 DWMAC_0_RxRing_3_DataBuffer[(DWMAC_0_MAX_RXBUFF_SUPPORTED * DWMAC_0_MAX_RXBUFFLEN_SUPPORTED)], FEATURE_DWMAC_BUFF_ALIGNMENT_BYTES)
#endif

#ifdef DWMAC_0_RXRING_4_DESCR
    /*! @brief Reception buffer descriptors for Rx Ring 4 */
    VAR_ALIGN(Dwmac_Ip_BufferDescriptorType DWMAC_0_RxRing_4_DescBuffer[DWMAC_0_MAX_RXBUFF_SUPPORTED], FEATURE_DWMAC_BUFFDESCR_ALIGNMENT_BYTES)
#endif
#ifdef DWMAC_0_RXRING_4_DATA
    /*! @brief Reception data buffers for Rx Ring 4 */
    VAR_ALIGN(uint8 DWMAC_0_RxRing_4_DataBuffer[(DWMAC_0_MAX_RXBUFF_SUPPORTED * DWMAC_0_MAX_RXBUFFLEN_SUPPORTED)], FEATURE_DWMAC_BUFF_ALIGNMENT_BYTES)
#endif

#ifdef DWMAC_0_TXRING_0_DESCR
    /*! @brief Transmission buffer descriptors for Tx Ring 0 */
    VAR_ALIGN(Dwmac_Ip_BufferDescriptorType DWMAC_0_TxRing_0_DescBuffer[DWMAC_0_MAX_TXBUFF_SUPPORTED], FEATURE_DWMAC_BUFFDESCR_ALIGNMENT_BYTES)
#endif
#ifdef DWMAC_0_TXRING_0_DATA
    /*! @brief Transmission data buffers for Tx Ring 0 */
    VAR_ALIGN(uint8 DWMAC_0_TxRing_0_DataBuffer[(DWMAC_0_MAX_TXBUFF_SUPPORTED * DWMAC_0_MAX_TXBUFFLEN_SUPPORTED)], FEATURE_DWMAC_BUFF_ALIGNMENT_BYTES)
#endif

#ifdef DWMAC_0_TXRING_1_DESCR
    /*! @brief Transmission buffer descriptors for Tx Ring 1 */
    VAR_ALIGN(Dwmac_Ip_BufferDescriptorType DWMAC_0_TxRing_1_DescBuffer[DWMAC_0_MAX_TXBUFF_SUPPORTED], FEATURE_DWMAC_BUFFDESCR_ALIGNMENT_BYTES)
#endif
#ifdef DWMAC_0_TXRING_1_DATA
    /*! @brief Transmission data buffers for Tx Ring 1 */
    VAR_ALIGN(uint8 DWMAC_0_TxRing_1_DataBuffer[(DWMAC_0_MAX_TXBUFF_SUPPORTED * DWMAC_0_MAX_TXBUFFLEN_SUPPORTED)], FEATURE_DWMAC_BUFF_ALIGNMENT_BYTES)
#endif

#ifdef DWMAC_0_TXRING_2_DESCR
    /*! @brief Transmission buffer descriptors for Tx Ring 2 */
    VAR_ALIGN(Dwmac_Ip_BufferDescriptorType DWMAC_0_TxRing_2_DescBuffer[DWMAC_0_MAX_TXBUFF_SUPPORTED], FEATURE_DWMAC_BUFFDESCR_ALIGNMENT_BYTES)
#endif
#ifdef DWMAC_0_TXRING_2_DATA
    /*! @brief Transmission data buffers for Tx Ring 2 */
    VAR_ALIGN(uint8 DWMAC_0_TxRing_2_DataBuffer[(DWMAC_0_MAX_TXBUFF_SUPPORTED * DWMAC_0_MAX_TXBUFFLEN_SUPPORTED)], FEATURE_DWMAC_BUFF_ALIGNMENT_BYTES)
#endif

#ifdef DWMAC_0_TXRING_3_DESCR
    /*! @brief Transmission buffer descriptors for Tx Ring 3 */
    VAR_ALIGN(Dwmac_Ip_BufferDescriptorType DWMAC_0_TxRing_3_DescBuffer[DWMAC_0_MAX_TXBUFF_SUPPORTED], FEATURE_DWMAC_BUFFDESCR_ALIGNMENT_BYTES)
#endif
#ifdef DWMAC_0_TXRING_3_DATA
    /*! @brief Transmission data buffers for Tx Ring 3 */
    VAR_ALIGN(uint8 DWMAC_0_TxRing_3_DataBuffer[(DWMAC_0_MAX_TXBUFF_SUPPORTED * DWMAC_0_MAX_TXBUFFLEN_SUPPORTED)], FEATURE_DWMAC_BUFF_ALIGNMENT_BYTES)
#endif

#ifdef DWMAC_0_TXRING_4_DESCR
    /*! @brief Transmission buffer descriptors for Tx Ring 4 */
    VAR_ALIGN(Dwmac_Ip_BufferDescriptorType DWMAC_0_TxRing_4_DescBuffer[DWMAC_0_MAX_TXBUFF_SUPPORTED], FEATURE_DWMAC_BUFFDESCR_ALIGNMENT_BYTES)
#endif
#ifdef DWMAC_0_TXRING_4_DATA
    /*! @brief Transmission data buffers for Tx Ring 4 */
    VAR_ALIGN(uint8 DWMAC_0_TxRing_4_DataBuffer[(DWMAC_0_MAX_TXBUFF_SUPPORTED * DWMAC_0_MAX_TXBUFFLEN_SUPPORTED)], FEATURE_DWMAC_BUFF_ALIGNMENT_BYTES)
#endif


#define ETH_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
#include "Eth_MemMap.h"


#define ETH_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Eth_MemMap.h"

/* Instance state structures used to hold driver runtime data */

#ifdef INST_DWMAC_0
    Dwmac_Ip_StateType DWMAC_0_StateStructure;
#endif

#ifdef INST_DWMAC_1
    Dwmac_Ip_StateType DWMAC_1_StateStructure;
#endif

#define ETH_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Eth_MemMap.h"

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/


/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */
