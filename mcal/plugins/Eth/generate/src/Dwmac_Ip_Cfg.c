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

[!NOCODE!]
    [!VAR "MaxCtrlIdx" = "num:i(EthGeneral/EthIndex)"!]
    [!FOR "CtrlIdx" = "0" TO "$MaxCtrlIdx"!]

        [!VAR "MaxCtrlRxRingIdx" = "4"!]
        [!FOR "RingIdx" = "0" TO "$MaxCtrlRxRingIdx"!]
[!CODE!]
#ifdef DWMAC_[!"num:i($CtrlIdx)"!]_RXRING_[!"num:i($RingIdx)"!]_DESCR
    /*! @brief Reception buffer descriptors for Rx Ring [!"num:i($RingIdx)"!] */
    VAR_ALIGN(Dwmac_Ip_BufferDescriptorType DWMAC_[!"num:i($CtrlIdx)"!]_RxRing_[!"num:i($RingIdx)"!]_DescBuffer[DWMAC_[!"num:i($CtrlIdx)"!]_MAX_RXBUFF_SUPPORTED], FEATURE_DWMAC_BUFFDESCR_ALIGNMENT_BYTES)
#endif
#ifdef DWMAC_[!"num:i($CtrlIdx)"!]_RXRING_[!"num:i($RingIdx)"!]_DATA
    /*! @brief Reception data buffers for Rx Ring [!"num:i($RingIdx)"!] */
    VAR_ALIGN(uint8 DWMAC_[!"num:i($CtrlIdx)"!]_RxRing_[!"num:i($RingIdx)"!]_DataBuffer[(DWMAC_[!"num:i($CtrlIdx)"!]_MAX_RXBUFF_SUPPORTED * DWMAC_[!"num:i($CtrlIdx)"!]_MAX_RXBUFFLEN_SUPPORTED)], FEATURE_DWMAC_BUFF_ALIGNMENT_BYTES)
#endif
[!ENDCODE!]
        [!ENDFOR!][!// RingIdx

        [!VAR "MaxCtrlTxRingIdx" = "4"!]
        [!FOR "RingIdx" = "0" TO "$MaxCtrlTxRingIdx"!]
[!CODE!]
#ifdef DWMAC_[!"num:i($CtrlIdx)"!]_TXRING_[!"num:i($RingIdx)"!]_DESCR
    /*! @brief Transmission buffer descriptors for Tx Ring [!"num:i($RingIdx)"!] */
    VAR_ALIGN(Dwmac_Ip_BufferDescriptorType DWMAC_[!"num:i($CtrlIdx)"!]_TxRing_[!"num:i($RingIdx)"!]_DescBuffer[DWMAC_[!"num:i($CtrlIdx)"!]_MAX_TXBUFF_SUPPORTED], FEATURE_DWMAC_BUFFDESCR_ALIGNMENT_BYTES)
#endif
#ifdef DWMAC_[!"num:i($CtrlIdx)"!]_TXRING_[!"num:i($RingIdx)"!]_DATA
    /*! @brief Transmission data buffers for Tx Ring [!"num:i($RingIdx)"!] */
    VAR_ALIGN(uint8 DWMAC_[!"num:i($CtrlIdx)"!]_TxRing_[!"num:i($RingIdx)"!]_DataBuffer[(DWMAC_[!"num:i($CtrlIdx)"!]_MAX_TXBUFF_SUPPORTED * DWMAC_[!"num:i($CtrlIdx)"!]_MAX_TXBUFFLEN_SUPPORTED)], FEATURE_DWMAC_BUFF_ALIGNMENT_BYTES)
#endif
[!ENDCODE!]
        [!ENDFOR!][!// RingIdx

    [!ENDFOR!][!// CtrlIdx
[!ENDNOCODE!]

#define ETH_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
#include "Eth_MemMap.h"


#define ETH_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Eth_MemMap.h"

/* Instance state structures used to hold driver runtime data */
[!NOCODE!]
    [!VAR "MaxCtrlIdx" = "1"!]
    [!FOR "CtrlIdx" = "0" TO "$MaxCtrlIdx"!]
[!CODE!]
#ifdef INST_DWMAC_[!"num:i($CtrlIdx)"!]
    Dwmac_Ip_StateType DWMAC_[!"num:i($CtrlIdx)"!]_StateStructure;
#endif
[!ENDCODE!]
    [!ENDFOR!][!// CtrlIdx
[!ENDNOCODE!][!//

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
