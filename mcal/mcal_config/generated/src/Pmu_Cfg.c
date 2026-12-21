/**
*   @file    Pmu_Cfg.c
*   @implements Pmu_Cfg.c_Artifact
*
*   @version 1.0.0
*
*   @brief   AUTOSAR PMU configuration header.
*
*   @details This file is the Autosar PMU driver configuration header.
*
*   @addtogroup PMU_CFG
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : PMU
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/
#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Pmu_Cfg.h"
#include "Port_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
#define  PMU_START_SEC_VAR_INIT_UNSPECIFIED
#include "Pmu_MemMap.h"

/**
 * @brief Configuration structure for a wakeup source.
 *
 * This instance of Wakeup_Source_Cfg defines the parameters for a wakeup source,
 * including the type of source, its index, trigger type, and timeout value.
 *
 * Members:
 *   - Source_Type: Specifies the type of wakeup source (e.g., WAKEUP_DEB_GPIO, WAKEUP_TIMER, WAKEUP_CAN).
 *   - Source_Index: Identifies the specific source index (e.g., a particular GPIO pin idex, just DEB_GPIO need, demo & evb use GPIO2_A02).
 *   - Trigger_Type: Defines the trigger condition for wakeup (e.g., LOW level, just DEB_GPIO need, demo & evb use LOW).
 *   - Timeout_Value: Timeout value for the wakeup source (in appropriate units, e.g., Timer & WDG need, timeout 1s = 24000000, timer clk is 24M).
 */
Wakeup_Source_Cfg Wakeup_Source = {
	.Source_Type = (uint8)WAKEUP_TIMER,
	.Timeout_Value = 240000000UL,//default 10s, timer clk is 24M
};

#define  PMU_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Pmu_MemMap.h"
/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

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















