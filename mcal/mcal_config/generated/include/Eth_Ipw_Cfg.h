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

#ifndef ETH_IPW_CFG_H
#define ETH_IPW_CFG_H

/**
*   @file
*   @implements Eth_Ipw_Cfg.h_Artifact
*   @addtogroup ETH_DRIVER_CONFIGURATION Ethernet Driver Configurations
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
#include "Eth_Ipw_PBcfg.h"

#include "Eth_Cfg.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ETH_IPW_CFG_VENDOR_ID                    212
#define ETH_IPW_CFG_AR_RELEASE_MAJOR_VERSION     4
#define ETH_IPW_CFG_AR_RELEASE_MINOR_VERSION     4
#define ETH_IPW_CFG_AR_RELEASE_REVISION_VERSION  0
#define ETH_IPW_CFG_SW_MAJOR_VERSION             1
#define ETH_IPW_CFG_SW_MINOR_VERSION             0
#define ETH_IPW_CFG_SW_PATCH_VERSION             5

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Checks against Eth_Ipw_PBcfg.h */
#if (ETH_IPW_CFG_VENDOR_ID != ETH_IPW_PBCFG_VENDOR_ID)
    #error "Eth_Ipw_Cfg.h and Eth_Ipw_PBcfg.h have different vendor ids"
#endif
#if ((ETH_IPW_CFG_AR_RELEASE_MAJOR_VERSION    != ETH_IPW_PBCFG_AR_RELEASE_MAJOR_VERSION) || \
     (ETH_IPW_CFG_AR_RELEASE_MINOR_VERSION    != ETH_IPW_PBCFG_AR_RELEASE_MINOR_VERSION) || \
     (ETH_IPW_CFG_AR_RELEASE_REVISION_VERSION != ETH_IPW_PBCFG_AR_RELEASE_REVISION_VERSION))
     #error "AUTOSAR Version Numbers of Eth_Ipw_Cfg.h and Eth_Ipw_PBcfg.h are different"
#endif
#if ((ETH_IPW_CFG_SW_MAJOR_VERSION != ETH_IPW_PBCFG_SW_MAJOR_VERSION) || \
     (ETH_IPW_CFG_SW_MINOR_VERSION != ETH_IPW_PBCFG_SW_MINOR_VERSION) || \
     (ETH_IPW_CFG_SW_PATCH_VERSION != ETH_IPW_PBCFG_SW_PATCH_VERSION))
    #error "Software Version Numbers of Eth_Ipw_Cfg.h and Eth_Ipw_PBcfg.h are different"
#endif


/* Checks against Eth_Cfg.h */
#if (ETH_IPW_CFG_VENDOR_ID != ETH_CFG_VENDOR_ID)
    #error "Eth_Ipw_Cfg.h and Eth_Cfg.h have different vendor ids"
#endif
#if ((ETH_IPW_CFG_AR_RELEASE_MAJOR_VERSION    != ETH_CFG_AR_RELEASE_MAJOR_VERSION) || \
     (ETH_IPW_CFG_AR_RELEASE_MINOR_VERSION    != ETH_CFG_AR_RELEASE_MINOR_VERSION) || \
     (ETH_IPW_CFG_AR_RELEASE_REVISION_VERSION != ETH_CFG_AR_RELEASE_REVISION_VERSION))
    #error "AUTOSAR Version Numbers of Eth_Ipw_Cfg.h and Eth_Cfg.h are different"
#endif
#if ((ETH_IPW_CFG_SW_MAJOR_VERSION != ETH_CFG_SW_MAJOR_VERSION) || \
     (ETH_IPW_CFG_SW_MINOR_VERSION != ETH_CFG_SW_MINOR_VERSION) || \
     (ETH_IPW_CFG_SW_PATCH_VERSION != ETH_CFG_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Eth_Ipw_Cfg.h and Eth_Cfg.h are different"
#endif
/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define ETH_IPW_CONFIG_EXT \
    ETH_IPW_CONFIG_PB

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/* Forward IPW structure declarations */
struct sDwmac_CtrlConfigType;

/**
* @brief   The structure contains the hardware controller configuration type.
*/
typedef struct sEth_Ipw_CtrlConfigType
{
    const struct sDwmac_CtrlConfigType *Eth_Ipw_pDwmacCtrlConfig;

} Eth_Ipw_CtrlConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* ETH_IPW_CFG_H */
