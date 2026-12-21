/*==================================================================================================
*   Project              : AUTOSAR 4.4
*   Platform             : M57
*   Peripheral           : STUB
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/

#ifndef ETHTRCV_H
#define ETHTRCV_H

/**
*   @file
*
*   @addtogroup ETHTRCV Ethernet Transceiver
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section [global]
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure that 31 character significance
* and case  sensitivity are supported for external identifiers.
* All compilers used support more than 31 chars for identifiers.
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters.
* All compilers used support more than 31 chars for identifiers.
*
* @section [global]
* Violates MISRA 2004 Required Rule 20.2, The names of standard library macros,
* objects and functions shall not be reused. All defines starting with upper
* letter E are reserved for future use inside <error.h> header file.
* All module define options and enumerations are restricted by coding rules
* and must follow format <MSN>_<NAME> where MSN is equal to ETHTRCV.
*/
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
#define ETHTRCV_VENDOR_ID                    212
#define ETHTRCV_MODULE_ID                    73
#define ETHTRCV_AR_RELEASE_MAJOR_VERSION     4
#define ETHTRCV_AR_RELEASE_MINOR_VERSION     4
#define ETHTRCV_AR_RELEASE_REVISION_VERSION  0
#define ETHTRCV_SW_MAJOR_VERSION             1
#define ETHTRCV_SW_MINOR_VERSION             0
#define ETHTRCV_SW_PATCH_VERSION             0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
	/* Check if source file and Eth.h header file are of the same Autosar version */
	#if ((ETHTRCV_AR_RELEASE_MAJOR_VERSION != ETH_GENERALTYPES_AR_RELEASE_MAJOR_VERSION) || \
		(ETHTRCV_AR_RELEASE_MINOR_VERSION != ETH_GENERALTYPES_AR_RELEASE_MINOR_VERSION))
		#error "AutoSar Version Numbers of EthTrcv.h and Eth_GeneralTypes.h are different"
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

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

extern void EthTrcv_ReadMiiIndication  (
										uint8 CtrlIdx, \
										uint8 TrcvIdx, \
										uint8 RegIdx, \
										uint16 RegVal \
									);

extern void EthTrcv_WriteMiiIndication (
										uint8 CtrlIdx, \
										uint8 TrcvIdx, \
										uint8 RegIdx \
									);
#ifdef __cplusplus
}
#endif

/** @} */

#endif /* ETHTRCV_H */
