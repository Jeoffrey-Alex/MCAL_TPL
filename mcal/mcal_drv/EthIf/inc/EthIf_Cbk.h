/*==================================================================================================
*   Project              : AUTOSAR 4.4
*   Platform             : M57
*   Peripheral           : none
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/

#ifndef ETHIF_CBK_H
#define ETHIF_CBK_H

/**
*   @file
*
*   @addtogroup ETHIF Ethernet Interface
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
#include "Eth_GeneralTypes.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ETHIF_VENDOR_ID                    212
#define ETHIF_MODULE_ID                    65
#define ETHIF_AR_RELEASE_MAJOR_VERSION     4
#define ETHIF_AR_RELEASE_MINOR_VERSION     4
#define ETHIF_AR_RELEASE_REVISION_VERSION  0
#define ETHIF_SW_MAJOR_VERSION             1
#define ETHIF_SW_MINOR_VERSION             0
#define ETHIF_SW_PATCH_VERSION             0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
	/* Check if source file and Eth_GeneralTypes.h header file are of the same Autosar version */
	#if ((ETHIF_AR_RELEASE_MAJOR_VERSION != ETH_GENERALTYPES_AR_RELEASE_MAJOR_VERSION) || \
		(ETHIF_AR_RELEASE_MINOR_VERSION != ETH_GENERALTYPES_AR_RELEASE_MINOR_VERSION))
		#error "AutoSar Version Numbers of EthIf.h and Eth_GeneralTypes.h are different"
	#endif
#endif
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                            ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
extern volatile uint32 EthIf_RxIndications[10];
extern volatile uint32 EthIf_TxConfirmations[10];
extern volatile boolean EthIf_ModeIndications[10];
extern volatile uint16 EthIf_ChecksumValue[10];

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

void EthIf_RxIndication(\
						uint8 CtrlIdx,\
						Eth_FrameType FrameType, \
						boolean IsBroadcast, \
						const uint8* PhysAddrPtr, \
						const Eth_DataType* DataPtr,\
						uint16 LenByte);

void EthIf_TxConfirmation(uint8 CtrlIdx, \
						  Eth_BufIdxType BufIdx, \
						  Std_ReturnType Result);

void EthIf_CtrlModeIndication( \
								uint8 CtrlIdx, \
								Eth_ModeType CtrlMode \
							 );

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* ETHIF_CBK_H */
