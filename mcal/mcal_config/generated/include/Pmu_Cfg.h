/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Pmu
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/

#ifndef PMU_CFG_H
#define PMU_CFG_H

/**
*   @file
*   @implements Pmu_Cfg.h_Artifact
*   @addtogroup PMU_DRIVER_CONFIGURATION Pmu Driver Configuration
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
#include "McalLib.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define PMU_CFG_VENDOR_ID                    212
#define PMU_CFG_AR_RELEASE_MAJOR_VERSION     4
#define PMU_CFG_AR_RELEASE_MINOR_VERSION     4
#define PMU_CFG_AR_RELEASE_REVISION_VERSION  0
#define PMU_CFG_SW_MAJOR_VERSION             1
#define PMU_CFG_SW_MINOR_VERSION             0
#define PMU_CFG_SW_PATCH_VERSION             0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* Sleep wake-up time statistics feature switch */
#define SLP_WAKEUP_TIME_CONSUMED_EN         (STD_ON)
/*Power down Main domain while Sleep Main domain*/
#define SLP_POWER_DOWN_MAIN_EN              (STD_OFF)
/*Use main CPU force sleep feature*/
#define SUPPORT_MAIN_CPU_FORCE_SLEEP       (STD_OFF)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

typedef enum {
	SOURCE_NONE,
	WAKEUP_TIMER,
	WAKEUP_DEB_GPIO,
	WAKEUP_CAN,
	PMU_WAKEUP_SOURCE_MAX,
} Wakup_Source_Type;

typedef enum {
	RISING,
	FALLING,
	HIGH,
	LOW,
	FALL_RISE,
	PMU_SOURCE_TRIG_MAX,
} Source_Trigger_Type;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
typedef struct {
	uint8 Source_Type;
	uint8 Source_Index;
	uint8 Trigger_Type;
	uint32 Timeout_Value;
} Wakeup_Source_Cfg;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
extern Wakeup_Source_Cfg Wakeup_Source;

#define PMU_START_SEC_CONST_UNSPECIFIED
/**
* @violates @ref PMU_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Pmu_MemMap.h"

#define PMU_STOP_SEC_CONST_UNSPECIFIED
/**
* @violates @ref PMU_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Pmu_MemMap.h"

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

#endif /* PMU_CFG_H */
