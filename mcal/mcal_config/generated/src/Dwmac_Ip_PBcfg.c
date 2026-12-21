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
*   @implements Dwmac_Ip_PBcfg.c_Artifact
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

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define DWMAC_IP_PBCFG_VENDOR_ID_C                     212
#define DWMAC_IP_PBCFG_AR_RELEASE_MAJOR_VERSION_C      4
#define DWMAC_IP_PBCFG_AR_RELEASE_MINOR_VERSION_C      4
#define DWMAC_IP_PBCFG_AR_RELEASE_REVISION_VERSION_C   0
#define DWMAC_IP_PBCFG_SW_MAJOR_VERSION_C              1
#define DWMAC_IP_PBCFG_SW_MINOR_VERSION_C              0
#define DWMAC_IP_PBCFG_SW_PATCH_VERSION_C              5

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Checks against Dwmac_Ip_Types.h */
#if (DWMAC_IP_PBCFG_VENDOR_ID_C != DWMAC_IP_TYPES_VENDOR_ID)
    #error "Dwmac_Ip_PBcfg.c and Dwmac_Ip_Types.h have different vendor ids"
#endif
#if ((DWMAC_IP_PBCFG_AR_RELEASE_MAJOR_VERSION_C    != DWMAC_IP_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (DWMAC_IP_PBCFG_AR_RELEASE_MINOR_VERSION_C    != DWMAC_IP_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (DWMAC_IP_PBCFG_AR_RELEASE_REVISION_VERSION_C != DWMAC_IP_TYPES_AR_RELEASE_REVISION_VERSION))
     #error "AUTOSAR Version Numbers of Dwmac_Ip_PBcfg.c and Dwmac_Ip_Types.h are different"
#endif
#if ((DWMAC_IP_PBCFG_SW_MAJOR_VERSION_C != DWMAC_IP_TYPES_SW_MAJOR_VERSION) || \
     (DWMAC_IP_PBCFG_SW_MINOR_VERSION_C != DWMAC_IP_TYPES_SW_MINOR_VERSION) || \
     (DWMAC_IP_PBCFG_SW_PATCH_VERSION_C != DWMAC_IP_TYPES_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Dwmac_Ip_PBcfg.c and Dwmac_Ip_Types.h are different"
#endif

/* Checks against Dwmac_Ip_Cfg.h */
#if (DWMAC_IP_PBCFG_VENDOR_ID_C != DWMAC_IP_CFG_VENDOR_ID)
    #error "Dwmac_Ip_PBcfg.c and Dwmac_Ip_Cfg.h have different vendor ids"
#endif
#if ((DWMAC_IP_PBCFG_AR_RELEASE_MAJOR_VERSION_C    != DWMAC_IP_CFG_AR_RELEASE_MAJOR_VERSION) || \
     (DWMAC_IP_PBCFG_AR_RELEASE_MINOR_VERSION_C    != DWMAC_IP_CFG_AR_RELEASE_MINOR_VERSION) || \
     (DWMAC_IP_PBCFG_AR_RELEASE_REVISION_VERSION_C != DWMAC_IP_CFG_AR_RELEASE_REVISION_VERSION))
     #error "AUTOSAR Version Numbers of Dwmac_Ip_PBcfg.c and Dwmac_Ip_Cfg.h are different"
#endif
#if ((DWMAC_IP_PBCFG_SW_MAJOR_VERSION_C != DWMAC_IP_CFG_SW_MAJOR_VERSION) || \
     (DWMAC_IP_PBCFG_SW_MINOR_VERSION_C != DWMAC_IP_CFG_SW_MINOR_VERSION) || \
     (DWMAC_IP_PBCFG_SW_PATCH_VERSION_C != DWMAC_IP_CFG_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Dwmac_Ip_PBcfg.c and Dwmac_Ip_Cfg.h are different"
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/









/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
#define DWMAC_MAC_ADDR_LENGTH        (6U)

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define ETH_START_SEC_CODE
#include "Eth_MemMap.h"

/*! @brief Channel callbacks external declarations */









#define ETH_STOP_SEC_CODE
#include "Eth_MemMap.h"

/*==================================================================================================
*                                      BUFFER DECLARATIONS
==================================================================================================*/
#define ETH_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
#include "Eth_MemMap.h"


extern Dwmac_Ip_BufferDescriptorType DWMAC_0_RxRing_0_DescBuffer[];
extern uint8 DWMAC_0_RxRing_0_DataBuffer[];

extern Dwmac_Ip_BufferDescriptorType DWMAC_0_TxRing_0_DescBuffer[];
extern uint8 DWMAC_0_TxRing_0_DataBuffer[];


#define ETH_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
#include "Eth_MemMap.h"

/*==================================================================================================
*                                   STATE STRUCTURE DECLARATIONS
==================================================================================================*/
#define ETH_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Eth_MemMap.h"


extern Dwmac_Ip_StateType DWMAC_0_StateStructure;


#define ETH_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Eth_MemMap.h"

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/
#define ETH_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eth_MemMap.h"


/*! @brief The MAC address(es) of the configured controller(s) */
static const uint8 DWMAC_0_au8MacAddrPB[DWMAC_MAC_ADDR_LENGTH] = { 0x00U, 0x11U, 0x22U, 0x33U, 0x44U, 0x55U };



/*! @brief Reception ring configuration structures */
static const Dwmac_Ip_RxRingConfigType DWMAC_0_aRxRingConfigPB[1U] =
{
    
    /* The configuration structure for Rx Ring 0 */
    {
        /*.ringDesc = */DWMAC_0_RxRing_0_DescBuffer,
        /*.callback = */NULL_PTR,
        /*.buffer = */DWMAC_0_RxRing_0_DataBuffer,
        /*.interrupts = */(uint32)0U,
        /*.bufferLen = */1536U,
        /*.ringSize = */4U,
        /*.priorityMask = */0U,
        /*.dmaBurstLength = */64U
    }

};




/*! @brief Transmission ring configuration structures */
static const Dwmac_Ip_TxRingConfigType DWMAC_0_aTxRingConfigPB[1U] =
{
    
    /* The configuration structure for Tx Ring 0 */
    {
        /*.weight = */0U,
        /*.idleSlopeCredit = */0U,
        /*.sendSlopeCredit = */0U,
        /*.hiCredit = */0U,
        /*.loCredit = */0,
        /*.ringDesc = */DWMAC_0_TxRing_0_DescBuffer,
        /*.callback = */NULL_PTR,
        /*.buffer = */DWMAC_0_TxRing_0_DataBuffer,
        /*.interrupts = */(uint32)0U,
        /*.bufferLen = */1536U,
        /*.ringSize = */4U,
        /*.priorityMask = */0U,
        /*.dmaBurstLength = */64U,
        /*.queueOpMode = */DWMAC_OP_MODE_DCB_GEN
    }

};


/*! @brief Module configuration structure */

static const Dwmac_Ip_ConfigType DWMAC_0_InitConfigPB =
{
    /*.rxRingCount = */1U,
    /*.txRingCount = */1U,
#if (FEATURE_DWMAC_ASP_ALL || FEATURE_DWMAC_ASP_ECC)
    /*.safetyInterrupts = */0,
    /*.safetyCallback = */NULL_PTR,
#endif
    /*.interrupts = */(0U),
    /*.callback = */NULL_PTR,
    /*.miiMode = */DWMAC_RGMII_MODE,
    /*.txSchedAlgo = */DWMAC_SCHED_ALGO_SP,
    /*.speed = */DWMAC_SPEED_1G,
    /*.duplex = */DWMAC_FULL_DUPLEX,
    /*.macConfig = */0U | (uint32)DWMAC_MAC_CONFIG_CRC_STRIPPING | (uint32)DWMAC_MAC_CONFIG_AUTO_PAD | (uint32)DWMAC_MAC_CONFIG_LOOPBACK,
    /*.macPktFilterConfig = */0U | (uint32)DWMAC_PKT_FILTER_HASH_OR_PERFECT_FILTER,
    /*.enableCtrl = */(boolean)FALSE,
	/* PPSinCallbackFunc = */	NULL_PTR	,
    /* PPSoutCallbackFunc = */	NULL_PTR	,
};



static const Dwmac_Ip_TxGateControl Dwmac_Ip_GateControlListPB0[1U] =
{
    {
        /*.timeInterval = */0U,
        /*.gateControlFifo = */0U
    }

};

static const Dwmac_Ip_TxTimeAwareShaper DWMAC_0_pTxTimeShaperPB =
{
    /*.baseTimeSecond = */0U,
    /*.baseTimenanoSecond = */0U,
    /*.cycleTimeSecond = */0U,
    /*.cycleTimeNanoSecond = */0U,
    /*.extendedTime = */0U,
    /*.gateControlListDepth = */0U,
    /*.releaseAdvanceTime = */0U,
    /*.holdAdvanceTime = */0U,
    /*.preemptionClassification = */0U,
    /*.GateControlList = */Dwmac_Ip_GateControlListPB0
};


#define ETH_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eth_MemMap.h"

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
#define ETH_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eth_MemMap.h"


const Dwmac_CtrlConfigType Dwmac_aCtrlConfigPB[1U] =
{
    
    /* The configuration structure for Dwmac_aCtrlConfig[0U] */
    {
        &DWMAC_0_StateStructure,
        &DWMAC_0_InitConfigPB,
        &DWMAC_0_aRxRingConfigPB[0U],
        &DWMAC_0_aTxRingConfigPB[0U],
        &DWMAC_0_au8MacAddrPB[0U],
        &DWMAC_0_pTxTimeShaperPB
    }
};


#define ETH_STOP_SEC_CONFIG_DATA_UNSPECIFIED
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
