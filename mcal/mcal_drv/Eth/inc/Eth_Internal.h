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


#ifndef ETH_INTERNAL_H
#define ETH_INTERNAL_H

#include "Dwmac_Ip_Types.h"

/**
*   @file
*
*   @addtogroup ETH_DRIVER Ethernet Driver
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

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ETH_INTERNAL_VENDOR_ID                    212
#define ETH_INTERNAL_MODULE_ID                    88
#define ETH_INTERNAL_AR_RELEASE_MAJOR_VERSION     4
#define ETH_INTERNAL_AR_RELEASE_MINOR_VERSION     4
#define ETH_INTERNAL_AR_RELEASE_REVISION_VERSION  0
#define ETH_INTERNAL_SW_MAJOR_VERSION             1
#define ETH_INTERNAL_SW_MINOR_VERSION             0
#define ETH_INTERNAL_SW_PATCH_VERSION             5

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define ETH_START_SEC_CODE
#include "Eth_MemMap.h"


void Eth_ReportTransmission(
								const uint8 CtrlIdx, \
								const uint8 FifoIdx \
						   );

extern void Eth_Ipw_SelectPhyInterface(const uint8 CtrlIdx, Dwmac_Ip_MiiModeType ModeSelect);

#define ETH_STOP_SEC_CODE
#include "Eth_MemMap.h"


#ifdef __cplusplus
}
#endif

/** @} */

#endif /* ETH_INTERNAL_H */
