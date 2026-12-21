/**
*   @file    Mcu_IPW_Types.h
*   @version 1.0.0
*
*   @brief   AUTOSAR Mcu - Exported data outside of the Mcu from IPW.
*   @details Public data types exported outside of the Mcu driver.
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

#ifndef MCU_IPW_TYPES_H
#define MCU_IPW_TYPES_H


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
#include "Mcu_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define MCU_IPW_TYPES_VENDOR_ID                     212
#define MCU_IPW_TYPES_AR_RELEASE_MAJOR_VERSION      4
#define MCU_IPW_TYPES_AR_RELEASE_MINOR_VERSION      4
#define MCU_IPW_TYPES_AR_RELEASE_REVISION_VERSION   0
#define MCU_IPW_TYPES_SW_MAJOR_VERSION              1
#define MCU_IPW_TYPES_SW_MINOR_VERSION              0
#define MCU_IPW_TYPES_SW_PATCH_VERSION              3


/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/
/**
* @brief            The MCU module's implementer shall avoid the integration of incompatible files.
*/
/* Check if current file and include file are of the same vendor */

#if (MCU_IPW_TYPES_VENDOR_ID != MCU_CFG_VENDOR_ID)
    #error "Mcu_Ipw_Types.h and Mcu_Cfg.h have different vendor ids"
#endif

/* Check if current file and include file are of the same Autosar version */
#if ((MCU_IPW_TYPES_AR_RELEASE_MAJOR_VERSION != MCU_CFG_AR_RELEASE_MAJOR_VERSION) || \
     (MCU_IPW_TYPES_AR_RELEASE_MINOR_VERSION != MCU_CFG_AR_RELEASE_MINOR_VERSION) || \
     (MCU_IPW_TYPES_AR_RELEASE_REVISION_VERSION != MCU_CFG_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Mcu_Cfg.h and Mcu_Ipw_Types.h are different"
#endif

/* Check if current file and include file are of the same Software version */
#if ((MCU_IPW_TYPES_SW_MAJOR_VERSION != MCU_CFG_SW_MAJOR_VERSION) || \
     (MCU_IPW_TYPES_SW_MINOR_VERSION != MCU_CFG_SW_MINOR_VERSION) || \
     (MCU_IPW_TYPES_SW_PATCH_VERSION != MCU_CFG_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Mcu_Cfg.h and Mcu_Ipw_Types.h are different"
#endif
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

#if (MCU_INIT_CLOCK == STD_ON)
/**
* @brief            Definition of a source clock configuration.
*/
typedef struct
{
    uint8 ClockEnable;
    uint8 ClockMux;
    uint16 ClockDiv;
}Mcu_SrcClockConfigType;

/**
* @brief            Definition of a Clock configuration.
* @details          This configuration is transmitted as parameter to Mcu_Ipw_InitClock() API.
*                   Used by "Mcu_ConfigType" structure.
*
* @note             The structure Mcu_ConfigType shall provide a configurable (enable/ disable)
*                   clock failure notification if the MCU provides an interrupt for such detection.
*
*/
typedef struct
{
    /**< @brief The ID for Clock configuration. */
    Mcu_ClockType Mcu_ClkConfigId;

    /**< @brief safe_24m clock configuration. */
    Mcu_SrcClockConfigType ClkSafe24m;

    /**< @brief safe_8m clock configuration. */
    Mcu_SrcClockConfigType ClkSafe8m;

    /**< @brief safe_r5f clock configuration. */
    Mcu_SrcClockConfigType ClkSafeR5f;

    /**< @brief safe_qspi clock configuration. */
    Mcu_SrcClockConfigType ClkSafeQspi;

    /**< @brief safe_gpio clock configuration. */
    Mcu_SrcClockConfigType ClkSafeGpio;

    /**< @brief safe_tmr0 clock configuration. */
    Mcu_SrcClockConfigType ClkSafeTmr0;

    /**< @brief safe_tmr1 clock configuration. */
    Mcu_SrcClockConfigType ClkSafeTmr1;

    /**< @brief safe_wdt clock configuration. */
    Mcu_SrcClockConfigType ClkSafeWdt;

    /**< @brief safe_ser clock configuration. */
    Mcu_SrcClockConfigType ClkSafeSer;

    /**< @brief safe_can_pe clock configuration. */
    Mcu_SrcClockConfigType ClkSafeCanPe;

    /**< @brief safe_ephy_ref clock configuration. */
    Mcu_SrcClockConfigType ClkSafeEphyRef;

    /**< @brief safe_emac_ptp clock configuration. */
    Mcu_SrcClockConfigType ClkSafeEmacPtp;

    /**< @brief safe_fosu clock configuration. */
    Mcu_SrcClockConfigType ClkSafeFosu;

}Mcu_ClockConfigType;
#endif /* (MCU_INIT_CLOCK == STD_ON) */

/**
* @brief            Definition of a MCU mode section in the configuration structure.
* @details          Specifies the system behaviour during the selected target mode.
*                   Data set and configured by Mcu_SetMode call.
*/
typedef struct
{
    /**< @brief The ID for Power Mode configuration. */
    Mcu_ModeType Mcu_ModeConfigId;

    uint32 reserved;

    /* Add other structure members according to the hardware */

}Mcu_ModeConfigType;

/**
* @brief            Mcu driver configuration structure.
* @details          Configuration for Mode Entry Module
*
*/
typedef struct
{
    uint32 reversed;
} Mcu_HwIPsConfigType;

#ifdef __cplusplus
}
#endif

#endif /* MCU_IPW_TYPES_H */

/** @} */
