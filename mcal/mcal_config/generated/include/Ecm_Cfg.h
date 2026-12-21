/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Ecm
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/

#ifndef ECM_CFG_H
#define ECM_CFG_H

/**
*   @file
*   @implements Ecm_Cfg.h_Artifact
*   @addtogroup ECM_DRIVER_CONFIGURATION Ecm Driver Configuration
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

#include "Platform_Types.h"
#include "Mcal.h"
#include "Ecm.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

#define ECM_DEBUG                (STD_ON)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

typedef struct {
	const char *pName;
	uint16 u16ChannelId;
	uint8 u8Enable;
	uint8 u8SelChannelB;
	uint8 u8DebounceEnable;
	Ecm_HandlerPtrType pHandler;
	void *pData;
} Ecm_ChannelConfigType;


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

#define ECM_START_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref ECM_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Ecm_MemMap.h"
extern Ecm_ChannelConfigType Ecm_SafetyConfigType[];

#define ECM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref ECM_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Ecm_MemMap.h"

#define ECM_START_SEC_VAR_INIT_32
/**
* @violates @ref ECM_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Ecm_MemMap.h"

extern uint32 Ecm_SafetyConfigCount;
extern uint32 Ecm_SafetyDebounceTimes;

#define ECM_STOP_SEC_VAR_INIT_32
/**
* @violates @ref ECM_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Ecm_MemMap.h"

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

#endif /* ECM_CFG_H */
