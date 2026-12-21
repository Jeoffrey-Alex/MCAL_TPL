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

#ifndef DWMAC_IP_CFG_H
#define DWMAC_IP_CFG_H

/**
*   @file
*   @implements Dwmac_Ip_Cfg.h_Artifact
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
#include "Dwmac_Ip_PBcfg.h"

#include "Eth_Cfg.h"
#include "Reg_eSys.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define DWMAC_IP_CFG_VENDOR_ID                     212
#define DWMAC_IP_CFG_AR_RELEASE_MAJOR_VERSION      4
#define DWMAC_IP_CFG_AR_RELEASE_MINOR_VERSION      4
#define DWMAC_IP_CFG_AR_RELEASE_REVISION_VERSION   0
#define DWMAC_IP_CFG_SW_MAJOR_VERSION              1
#define DWMAC_IP_CFG_SW_MINOR_VERSION              0
#define DWMAC_IP_CFG_SW_PATCH_VERSION              5

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Checks against Dwmac_Ip_PBcfg.h */
#if (DWMAC_IP_CFG_VENDOR_ID != DWMAC_IP_PBCFG_VENDOR_ID)
    #error "Dwmac_Ip_Cfg.h and Dwmac_Ip_PBcfg.h have different vendor ids"
#endif
#if ((DWMAC_IP_CFG_AR_RELEASE_MAJOR_VERSION    != DWMAC_IP_PBCFG_AR_RELEASE_MAJOR_VERSION) || \
     (DWMAC_IP_CFG_AR_RELEASE_MINOR_VERSION    != DWMAC_IP_PBCFG_AR_RELEASE_MINOR_VERSION) || \
     (DWMAC_IP_CFG_AR_RELEASE_REVISION_VERSION != DWMAC_IP_PBCFG_AR_RELEASE_REVISION_VERSION))
     #error "AUTOSAR Version Numbers of Dwmac_Ip.h and Dwmac_Ip_PBcfg.h are different"
#endif
#if ((DWMAC_IP_CFG_SW_MAJOR_VERSION != DWMAC_IP_PBCFG_SW_MAJOR_VERSION) || \
     (DWMAC_IP_CFG_SW_MINOR_VERSION != DWMAC_IP_PBCFG_SW_MINOR_VERSION) || \
     (DWMAC_IP_CFG_SW_PATCH_VERSION != DWMAC_IP_PBCFG_SW_PATCH_VERSION))
    #error "Software Version Numbers of Dwmac_Ip_Cfg.h and Dwmac_Ip_PBcfg.h are different"
#endif


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define DWMAC_CONFIG_EXT \
    DWMAC_CONFIG_PB

#define DWMAC_IP_DEV_ERROR_DETECT            (STD_OFF)

#define DWMAC_TIMEOUT_TYPE                (OS_COUNTER_SYSTEM)

#define DWMAC_TIMEOUT_VALUE_US            (1000U)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/* Forward DWMAC structure declarations */
struct sDwmac_Ip_StateType;
struct sDwmac_Ip_ConfigType;
struct sDwmac_Ip_RxRingConfigType;
struct sDwmac_Ip_TxRingConfigType;
struct sDwmac_Ip_TxTimeAwareShaper;

/**
* @brief   The structure contains the hardware controller configuration type.
*/
typedef struct sDwmac_CtrlConfigType
{
    struct sDwmac_Ip_StateType                 *Dwmac_pCtrlState;
    const struct sDwmac_Ip_ConfigType          *Dwmac_pCtrlConfig;
    const struct sDwmac_Ip_RxRingConfigType    *Dwmac_paCtrlRxRingConfig;
    const struct sDwmac_Ip_TxRingConfigType    *Dwmac_paCtrlTxRingConfig;
    const uint8                               *Dwmac_pau8CtrlPhysAddr;
    const struct sDwmac_Ip_TxTimeAwareShaper   *Dwmac_pCtrlTxTimeAwareShaper;
} Dwmac_CtrlConfigType;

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

#endif /* DWMAC_IP_CFG_H */
