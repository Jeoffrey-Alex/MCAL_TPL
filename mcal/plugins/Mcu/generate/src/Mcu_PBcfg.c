/**
*   @file    Mcu_PBcfg.c
*   @implements Mcu_PBcfg.c_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Mcu - Data structures for the Mcu driver.
*   @details Postbuild structure configurations for the driver initalization.
*
*   @addtogroup MCU
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           :
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/


#ifdef __cplusplus
extern "C"
{
#endif
/*==================================================================================================
                                         INCLUDE FILES
 1) system and project includes
 2) needed interfaces from external units
 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Mcu.h"
#include "Reg_eSys_Mcu.h"
#if (MCU_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
#include "Dem.h"
#endif /* (MCU_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF) */

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define MCU_PBCFG_VENDOR_ID_C                     212
#define MCU_PBCFG_AR_RELEASE_MAJOR_VERSION_C      4
#define MCU_PBCFG_AR_RELEASE_MINOR_VERSION_C      4
#define MCU_PBCFG_AR_RELEASE_REVISION_VERSION_C   0
#define MCU_PBCFG_SW_MAJOR_VERSION_C              1
#define MCU_PBCFG_SW_MINOR_VERSION_C              0
#define MCU_PBCFG_SW_PATCH_VERSION_C              3

/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/
/**
* @brief            The MCU module's implementer shall avoid the integration of incompatible files.
*/
/* Check if current file and MCU header file are of the same vendor */
#if (MCU_PBCFG_VENDOR_ID_C != MCU_VENDOR_ID)
    #error "Mcu_PBcfg.c and Mcu.h have different vendor ids"
#endif
/* Check if current file and MCU header file are of the same Autosar version */
#if ((MCU_PBCFG_AR_RELEASE_MAJOR_VERSION_C != MCU_AR_RELEASE_MAJOR_VERSION) || \
     (MCU_PBCFG_AR_RELEASE_MINOR_VERSION_C != MCU_AR_RELEASE_MINOR_VERSION) || \
     (MCU_PBCFG_AR_RELEASE_REVISION_VERSION_C != MCU_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Mcu_PBcfg.c and Mcu.h are different"
#endif
/* Check if current file and MCU header file are of the same Software version */
#if ((MCU_PBCFG_SW_MAJOR_VERSION_C != MCU_SW_MAJOR_VERSION) || \
     (MCU_PBCFG_SW_MINOR_VERSION_C != MCU_SW_MINOR_VERSION) || \
     (MCU_PBCFG_SW_PATCH_VERSION_C != MCU_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Mcu_PBcfg.c and Mcu.h are different"
#endif

/* Check if current file and DEM header file are of the same version */
#if (MCU_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if ((MCU_PBCFG_AR_RELEASE_MAJOR_VERSION_C != DEM_AR_RELEASE_MAJOR_VERSION) || \
         (MCU_PBCFG_AR_RELEASE_MINOR_VERSION_C != DEM_AR_RELEASE_MINOR_VERSION) \
        )
        #error "AutoSar Version Numbers of Mcu_PBcfg.c and Dem.h are different"
    #endif
#endif
#endif

/*==================================================================================================
                                       GLOBAL CONSTANTS
==================================================================================================*/
#define MCU_START_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref Mcu_PBcfg_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
* @violates @ref Mcu_PBcfg_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor
*                            statements and comments before '#include'
*/
#include "Mcu_MemMap.h"

/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/
[!INCLUDE "Mcu.m"!]
[!CALL "CheckDuplicates"!]
[!CALL "Mcu_Ram_Config", "Type" = "'PB'"!]
[!CALL "Mcu_Mode_Config", "Type" = "'PB'"!]
[!CALL "Mcu_Clock_Config", "Type" = "'PB'"!]
[!CALL "Mcu_HwIPs_Config", "Type" = "'PB'"!]
[!CALL "Mcu_Config", "Type" = "'PB'"!]
/**
* @brief          Initialization data for reset status mapping table.
* @details        Map the hardware reset status to the config state.
*
*/
/** @violates @ref Mcu_PBcfg_c_REF_7 MISRA 2004 Required Rule 8.10, external linkage ... */
const Mcu_ResetStatusMapType Mcu_ResetStatusMapTbl[MCU_RESET_STATUS_NUMBER] =
{
    {
        .Mcu_RawResetValMask = SAFETY_RST_ALARM_ABORT_SWRST_ALARM_MASK_U32,
        .Mcu_ResetReason = MCU_SW_RESET
    },
    {
        .Mcu_RawResetValMask = SAFETY_RST_ALARM_ABORT_FOSU_ALARM_MASK_U32,
        .Mcu_ResetReason = MCU_FOSU_RESET
    },
    {
        .Mcu_RawResetValMask = SAFETY_RST_ALARM_ABORT_FCU_ALARM_MASK_U32,
        .Mcu_ResetReason = MCU_FCU_RESET
    },
    {
        .Mcu_RawResetValMask = SAFETY_RST_ALARM_ABORT_WDT4_ALARM_MASK_U32,
        .Mcu_ResetReason = MCU_WATCHDOG4_RESET
    },
    {
        .Mcu_RawResetValMask = SAFETY_RST_ALARM_ABORT_WDT5_ALARM_MASK_U32,
        .Mcu_ResetReason = MCU_WATCHDOG5_RESET
    },
    {
        .Mcu_RawResetValMask = SAFETY_RST_ALARM_ABORT_THM_ALARM_MASK_U32,
        .Mcu_ResetReason = MCU_THM_RESET
    },
    {
        .Mcu_RawResetValMask = SAFETY_RST_ALARM_ABORT_LBIST_ALARM_MASK_U32,
        .Mcu_ResetReason = MCU_LBIST_RESET
    }
};


#define MCU_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    /**
    * @violates @ref Mcu_PBcfg_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
    * @violates @ref Mcu_PBcfg_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor
    * statements and comments before '#include'
    */
#include "Mcu_MemMap.h"

/*==================================================================================================
                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
                                       LOCAL FUNCTIONS
==================================================================================================*/


/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/


#ifdef __cplusplus
}
#endif

