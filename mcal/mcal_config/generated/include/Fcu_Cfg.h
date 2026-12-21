/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Fcu
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/

#ifndef FCU_CFG_H
#define FCU_CFG_H

/**
*   @file
*   @implements Fcu_Cfg.h_Artifact
*   @addtogroup FCU_DRIVER_CONFIGURATION Fcu Driver Configuration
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

#ifdef PRODUCT_AUTOSAR
#include "Platform_Types.h"
#include "Mcal.h"
#else
#include "cmn.h"
#endif
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

#define FCU_DEBUG                (STD_ON)
#ifdef FCU_ALL_FAULT_ENABLE
#define ALL_FAULT_ENABLE         (STD_ON)
#else
#define ALL_FAULT_ENABLE         (STD_OFF)
#endif
#define FCU_CONFIG_TIMEOUT_VALUE (0xFFFFFFFFFFFFFFFFULL)
#define FCU_ALARM_TIMEOUT_VALUE  (0xFFFFFFFFU)
#define FCU_EOUT_ENABLE          (STD_ON)
#define FCU_EOUT_PROTOCOL        (DUAL_RAIL)
#define FCU_EOUT_REVERSAL        (STD_OFF)
#define FCU_EOUT_TIE_LOW         (STD_OFF)
#define FCU_EOUT_FAST_MODE       (STD_OFF)
#define FCU_EOUT_RATE_VALUE      (100U)
#ifdef BOARD_HAPS
#define FCU_FAULT_TIMEOUT_MS     (100U)
#else
#define FCU_FAULT_TIMEOUT_MS     (50U)
#endif

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

typedef struct {
	const char *pName;
	uint16 u16ChannelId;
	uint8 u8AlarmEnable;
	uint8 u8EoutEnable;
	uint8 u8ResetEnable;
	uint8 u8NmiEnable;
} Fcu_ChannelConfigType;


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

#define FCU_START_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref FCU_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"
extern Fcu_ChannelConfigType Fcu_MainConfigType[];
extern Fcu_ChannelConfigType Fcu_SafetyConfigType[];

#define FCU_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref FCU_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"

#define FCU_START_SEC_VAR_INIT_32
/**
* @violates @ref FCU_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"

extern uint32 Fcu_MainConfigCount;
extern uint32 Fcu_SafetyConfigCount;

#define FCU_STOP_SEC_VAR_INIT_32
/**
* @violates @ref FCU_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"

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

#endif /* FCU_CFG_H */
