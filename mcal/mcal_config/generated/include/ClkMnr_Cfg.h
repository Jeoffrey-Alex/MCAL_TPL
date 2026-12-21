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
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

#define CLK_MNR_DEBUG         (STD_ON)
/*
 * 0 : clk_safe_24m
 * 1: ringosc_clk
 * 2: safe_fab_pll_24m
 * 3: safe_rpll_24p9m
 * 4: safe_epll_25m
 * */
#define CLK_MNR_SEL           (4U)
#define CLK_MNR_SAMPLE_RATE   (24U * 1000000U)
#define CLK_MNR_MONITOR_CLK0_RATE  (24U * 1000000U)
#define CLK_MNR_MONITOR_CLK1_RATE  (24U * 1000000U)
#define CLK_MNR_MONITOR_CLK2_RATE  (24U * 1000000U)
#define CLK_MNR_MONITOR_CLK3_RATE  (249U * 100U * 1000U)
#define CLK_MNR_MONITOR_CLK4_RATE  (25U * 1000000U)
#define CLK_MNR_DEBOUNCE_MODE (1U)
#define CLK_MNR_DEBOUNCE_TIME (2U)
#define CLK_MNR_LOW_MARGIN    (0U)
#define CLK_MNR_HIGH_MARGIN   (0U)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

#define ECM_START_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref ECM_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Ecm_MemMap.h"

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
