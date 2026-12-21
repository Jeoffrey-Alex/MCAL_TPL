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




/**
* @brief        Definition of RAM sections within the configuration structure.
* @details      Blocks of memory are initialized with a default data.
*               Configuration set by calling Mcu_InitClock() API.
*
*/
static const Mcu_RamConfigType Mcu_aRamConfigPB0[1] =
{

    {
        /* The ID for Ram Sector configuration. */
        (Mcu_RamSectionType)0U,

        /* RAM section base address: Start of Mcu_RamConfig[0]. */
        /** @violates @ref Mcu_PBcfg_c_REF_4 MISRA 2004 Required Rule 11.1, conversion from pointer to integer */
        /** @violates @ref Mcu_PBcfg_c_REF_5 MISRA 2004 Advisory Rule 11.4, cast between pointer and object */
        /** @violates @ref Mcu_PBcfg_c_REF_10 MISRA 2004 Required Rule 11.3, the cast is used to access a linker symbol */
        (uint8*)0x002fb000U,

        /* RAM section size (must be aligned to 4 bytes). */
        /** @violates @ref Mcu_PBcfg_c_REF_4 MISRA 2004 Required Rule 11.1, conversion from pointer to integer */
        /** @violates @ref Mcu_PBcfg_c_REF_10 MISRA 2004 Required Rule 11.3, the cast is used to access a linker symbol */
        (Mcu_RamSizeType)0x00000400U,

        /* RAM default value. */
        (uint64) ( ((uint64)0xbaU << 0U) | ((uint64)0xbaU << 8U) | ((uint64)0xbaU << 16U) | ((uint64)0xbaU << 24U) ),

        /* RAM section write size (maximum allowed: 8). */
        (Mcu_RamWriteSizeType)4U

    } /* End of Mcu_Ram_ConfigPB[0]. */

};



/**
* @brief        Definition of MCU mode sections in the configuration structure.
* @details      Specifies the system behaviour during the selected target mode.
*               Configuration set by calling Mcu_SetMode() API.
*/
static const Mcu_ModeConfigType Mcu_aModeConfigPB0[1] =
{

    /* Start of Mcu_ModeConfig[0]  */
    {
        /* The ID for Power Mode configuration. */
        (uint8)0U,

        /* Reversed */
        (uint8)0U
    }
    /* end of Mcu_aModeConfigPB0[0]. */

};



#if (MCU_INIT_CLOCK == STD_ON)
/**
* @brief          Initialization clock data.
* @details        Static configuration realized by calling Mcu_InitClock() API.
*
*/
static const Mcu_ClockConfigType Mcu_aClockConfigPB0[1] =
{

    /* Start of Mcu_ClockConfig[0]. */
    {
        /* ID Clock Configuration. */
        (uint32)0U,

        /* safe_24m clock configuration. */
        {
            TRUE,
            (uint8)0U,
            (uint16)1U
        },

        /* safe_8m clock configuration. */
        {
            TRUE,
            (uint8)0U,
            (uint16)1U
        },

        /* safe_r5f clock configuration. */
        {
            TRUE,
            (uint8)3U,
            (uint16)2U
        },

        /* safe_qspi clock configuration. */
        {
            TRUE,
            (uint8)3U,
            (uint16)1U
        },

        /* safe_gpio clock configuration. */
        {
            TRUE,
            (uint8)1U,
            (uint16)1U
        },

        /* safe_tmr0 clock configuration. */
        {
            TRUE,
            (uint8)1U,
            (uint16)1U
        },

        /* safe_tmr1 clock configuration. */
        {
            TRUE,
            (uint8)1U,
            (uint16)1U
        },

        /* safe_wdt clock configuration. */
        {
            TRUE,
            (uint8)1U,
            (uint16)1U
        },

        /* safe_ser clock configuration. */
        {
            TRUE,
            (uint8)2U,
            (uint16)1U
        },

        /* safe_can_pe clock configuration. */
        {
            TRUE,
            (uint8)2U,
            (uint16)1U
        },

        /* safe_ephy_ref clock configuration. */
        {
            FALSE,
            (uint8)3U,
            (uint16)1U
        },

        /* safe_emac_ptp clock configuration. */
        {
            TRUE,
            (uint8)0U,
            (uint16)2U
        },

        /* safe_fosu clock configuration. */
        {
            TRUE,
            (uint8)1U,
            (uint16)1U
        }
    }         /* end of Mcu_ClockConfig[0] */

};
#endif /* (MCU_INIT_CLOCK == STD_ON) */


/**
* @brief          Initialization data for different hw IPs.
* @details        Static configuration realized at statup by calling Mcu_Init() API.
*
*/
static const Mcu_HwIPsConfigType Mcu_HwIPsConfigPB0 =
{
    (uint32)0
};


/**
* @brief          Initialization data for the MCU driver.
* @details        A pointer to such a structure is provided to the MCU initialization routines for configuration.
*
*/
/** @violates @ref Mcu_PBcfg_c_REF_7 MISRA 2004 Required Rule 8.10, external linkage ... */
const Mcu_ConfigType McuModuleConfiguration =
{
#if (MCU_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
    /* Pointer to DEM error reporting configurations. */
    &Mcu_Dem_Config,
#endif

    /* Number of RAM Sections configurations. */
    (Mcu_RamSectionType)1U,

    /* Number of Power Modes configurations. */
    (Mcu_ModeType)1U,

#if (MCU_INIT_CLOCK == STD_ON)
    /* Number of Clock Setting configurations. */
    (Mcu_ClockType)1U,
#endif /* (MCU_INIT_CLOCK == STD_ON) */

#ifndef MCU_MAX_NORAMCONFIGS
    /* Pointer to RAM Section configurations. */
    &Mcu_aRamConfigPB0,
#endif

    /* Pointer to Power Mode configurations. */
    &Mcu_aModeConfigPB0,

#if (MCU_INIT_CLOCK == STD_ON)
    /* Pointer to Clock configurations. */
    &Mcu_aClockConfigPB0,
#endif /* (MCU_INIT_CLOCK == STD_ON) */

    /* Pointer to Low Level Mcu driver configuration. */
    &Mcu_HwIPsConfigPB0
};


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

