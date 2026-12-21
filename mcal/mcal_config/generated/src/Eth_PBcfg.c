//PRQA S 0292, 3408 EOF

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
*   @implements Eth_PBcfg.c_Artifact
*   @addtogroup ETH_DRIVER_CONFIGURATION Ethernet Driver Configuration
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
#include "Eth_Cfg.h"
#include "Eth_Ipw_Cfg.h"

#if STD_ON == ETH_DEM_EVENT_DETECT
    #include "Dem.h"
#endif

#if (STD_ON == ETH_MDIO_CLAUSE22_API) || (STD_ON == ETH_MDIO_CLAUSE45_API)
	#include "EthTrcv.h"
#endif

#if STD_ON == ETH_SWT_MANAGEMENT_SUPPORT_API
	#include "EthSwt.h"
#endif

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ETH_PBCFG_VENDOR_ID_C                     212
#define ETH_PBCFG_AR_RELEASE_MAJOR_VERSION_C      4
#define ETH_PBCFG_AR_RELEASE_MINOR_VERSION_C      4
#define ETH_PBCFG_AR_RELEASE_REVISION_VERSION_C   0
#define ETH_PBCFG_SW_MAJOR_VERSION_C              1
#define ETH_PBCFG_SW_MINOR_VERSION_C              0
#define ETH_PBCFG_SW_PATCH_VERSION_C              5

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Checks against Eth_Cfg.h */
#if (ETH_PBCFG_VENDOR_ID_C != ETH_CFG_VENDOR_ID)
    #error "Eth_PBcfg.c and Eth_Cfg.h have different vendor ids"
#endif
#if ((ETH_PBCFG_AR_RELEASE_MAJOR_VERSION_C    != ETH_CFG_AR_RELEASE_MAJOR_VERSION) || \
     (ETH_PBCFG_AR_RELEASE_MINOR_VERSION_C    != ETH_CFG_AR_RELEASE_MINOR_VERSION) || \
     (ETH_PBCFG_AR_RELEASE_REVISION_VERSION_C != ETH_CFG_AR_RELEASE_REVISION_VERSION))
    #error "AUTOSAR Version Numbers of Eth_PBcfg.c and Eth_Cfg.h are different"
#endif
#if ((ETH_PBCFG_SW_MAJOR_VERSION_C != ETH_CFG_SW_MAJOR_VERSION) || \
     (ETH_PBCFG_SW_MINOR_VERSION_C != ETH_CFG_SW_MINOR_VERSION) || \
     (ETH_PBCFG_SW_PATCH_VERSION_C != ETH_CFG_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Eth_PBcfg.c and Eth_Cfg.h are different"
#endif

/* Checks against Eth_Ipw_Cfg.h */
#if (ETH_PBCFG_VENDOR_ID_C != ETH_IPW_CFG_VENDOR_ID)
    #error "Eth_PBcfg.c and Eth_Ipw_Cfg.h have different vendor ids"
#endif
#if ((ETH_PBCFG_AR_RELEASE_MAJOR_VERSION_C    != ETH_IPW_CFG_AR_RELEASE_MAJOR_VERSION) || \
     (ETH_PBCFG_AR_RELEASE_MINOR_VERSION_C    != ETH_IPW_CFG_AR_RELEASE_MINOR_VERSION) || \
     (ETH_PBCFG_AR_RELEASE_REVISION_VERSION_C != ETH_IPW_CFG_AR_RELEASE_REVISION_VERSION))
    #error "AUTOSAR Version Numbers of Eth_PBcfg.c and Eth_Ipw_Cfg.h are different"
#endif
#if ((ETH_PBCFG_SW_MAJOR_VERSION_C != ETH_IPW_CFG_SW_MAJOR_VERSION) || \
     (ETH_PBCFG_SW_MINOR_VERSION_C != ETH_IPW_CFG_SW_MINOR_VERSION) || \
     (ETH_PBCFG_SW_PATCH_VERSION_C != ETH_IPW_CFG_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Eth_PBcfg.c and Eth_Ipw_Cfg.h are different"
#endif

#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
  #if STD_ON == ETH_DEM_EVENT_DETECT
    /* Checks against Dem_.h */
    #if ((ETH_PBCFG_AR_RELEASE_MAJOR_VERSION_C != DEM_AR_RELEASE_MAJOR_VERSION) || \
         (ETH_PBCFG_AR_RELEASE_MINOR_VERSION_C != DEM_AR_RELEASE_MINOR_VERSION))
        #error "AUTOSAR Version Numbers of Eth_PBcfg.c and Dem.h are different"
    #endif
  #endif
#endif

/*==================================================================================================
                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#define ETH_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eth_MemMap.h"

/**
* @brief   Export IPW configurations.
*/
ETH_IPW_CONFIG_EXT

#define ETH_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eth_MemMap.h"

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/



/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
#define ETH_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eth_MemMap.h"


static const Eth_EgressCfgType Eth_aEgressConfigPB[1U] =
{
    
    /* The configuration structure for Eth_aEgressConfigPB[0U] - IP_0 */
    {
        4U, /* Total number of buffers across all Tx FIFOs */
        1U, /* Total number of configured Tx FIFOs */
        { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U } /* Map between VLAN PCPs and Tx FIFOs */
    }

};



static const Eth_IngressCfgType Eth_aIngressConfigPB[1U] =
{
    
    /* The configuration structure for Eth_aIngressConfigPB[0U] - IP_0 */
    {
        4U, /* Total number of buffers across all Rx FIFOs */
        1U /* Total number of configured Rx FIFOs */
    }

};



static const Eth_ClockCfgType Eth_aClockConfigPB[1U] =
{
    
    /* The configuration structure for Eth_aClockConfigPB[0U] - IP_0 */
    {
        498000000U, /* Frequency of the application interface (in Hz) */
        40000U, /* Number of picoseconds in a PTP clock period */
        80U  /* Number of nanoseconds in a PTP clock period for the required accuracy */
    }

};



static const Eth_CtrlCfgType Eth_aCtrlConfigPB[1U] =
{
    
    /* The configuration structure for Eth_aCtrlConfigPB[0U] - IP_0 */
    {
        &Eth_Ipw_aCtrlConfigPB[0U],
        &Eth_aEgressConfigPB[0U],
        &Eth_aIngressConfigPB[0U],
        &Eth_aClockConfigPB[0U]
#if (STD_ON == ETH_DEM_EVENT_DETECT)
       ,{
            { (uint32)STD_OFF, 0 },
            { (uint32)STD_OFF, 0 },
            { (uint32)STD_OFF, 0 },
            { (uint32)STD_OFF, 0 },
            { (uint32)STD_OFF, 0 },
            { (uint32)STD_OFF, 0 },
            { (uint32)STD_OFF, 0 },
            { (uint32)STD_OFF, 0 },
            { (uint32)STD_OFF, 0 }
        }
#endif
#if (STD_ON == ETH_MDIO_CLAUSE22_API) || (STD_ON == ETH_MDIO_CLAUSE45_API)
       ,{
            &EthTrcv_ReadMiiIndication,
            &EthTrcv_WriteMiiIndication
        }
#endif
#if STD_ON == ETH_SWT_MANAGEMENT_SUPPORT_API
       ,{
            &EthSwt_EthTxAdaptBufferLength,
            &EthSwt_EthTxPrepareFrame,
            &EthSwt_EthTxProcessFrame,
            &EthSwt_EthTxFinishedIndication,
            &EthSwt_EthRxProcessFrame,
            &EthSwt_EthRxFinishedIndication
        }
#endif
    }

};


#define ETH_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eth_MemMap.h"

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
#define ETH_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eth_MemMap.h"


const Eth_ConfigType Eth_Config =
{
    {

        &Eth_aCtrlConfigPB[0U] /* IP_0 */
    }
};


#define ETH_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eth_MemMap.h"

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
