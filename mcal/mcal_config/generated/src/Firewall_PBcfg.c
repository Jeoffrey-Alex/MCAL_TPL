/**
* @file    Firewall_PBCfg.c
* @version 1.0.0
* @brief   AUTOSAR Firewall - contains the data exported by the watchodg module
* @details Contains the information that will be exported by the module, as requested by Autosar.
*
* @addtogroup  Firewall
* @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : firewall
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

// PRQA S 0499, 3408, 4424, 4543 EOF

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/**
* @file           Firewall_PBCfg.c
*/

#include "Firewall.h"

/*==================================================================================================
*                                     GLOBAL FUNCTIONS
==================================================================================================*/
extern void Firewall_Callback(Firewall_AlarmInfoType *pAlarmInfo);

/*==================================================================================================
*                                       GLOBAL CONSTANTS
==================================================================================================*/
#define FIREWALL_START_SEC_CONFIG_DATA_UNSPECIFIED
 /**
 * @brief Include Memory mapping specification
 * @violates @ref Firewall_PBcfg_c_REF_1 MISRA 2004 Required Rule 19.15, precautions to prevent the contents
 *                of a header file being included twice
 * @violates @ref Firewall_PBcfg_c_REF_4 MISRA 2004 Required Rule 19.1, only preprocessor statements
 *                and comments before '#include'
 */
#include "Firewall_MemMap.h"

/**
* @brief  This constant contains the configuration for firewall channel
*/
const Firewall_Region_ConfigType  Firewall_RegionConfig[] =
{
    /* iram addr region */
    {
        FIREWALL_0,
        0,
        0x400000 >> 12,
        0x40FFFF >> 12,
        (1u << FIREWALL_MASTER_ID_CPU_CA55),
        (1u << FIREWALL_MASTER_ID_CPU_CA55),
        (1u << FIREWALL_MASTER_ID_CPU_CA55),
    },
    /* ce, mailbox, spinlock, efuse addr region */
    {
        FIREWALL_0,
        1,
        0x680000 >> 12,
        0x6C1FFF >> 12,
        (1u << FIREWALL_MASTER_ID_CPU_CA55),
        (1u << FIREWALL_MASTER_ID_CPU_CA55),
        (1u << FIREWALL_MASTER_ID_CPU_CA55),
    },
    /* fcu addr region */
    {
        FIREWALL_0,
        2,
        0x6c4000 >> 12,
        0x6C4FFF >> 12,
        (1u << FIREWALL_MASTER_ID_CPU_CA55),
        (1u << FIREWALL_MASTER_ID_CPU_CA55),
        (1u << FIREWALL_MASTER_ID_CPU_CA55),
    },
    /* sec glb addr region */
    {
        FIREWALL_0,
        3,
        0x558000 >> 12,
        0x558FFF >> 12,
        (1u << FIREWALL_MASTER_ID_CPU_CA55),
        (1u << FIREWALL_MASTER_ID_CPU_CA55),
        0,
    },
    /* axera_sync_timestamp_0, gzip region */
    {
        FIREWALL_0,
        4,
        0x53A000 >> 12,
        0x5400FF >> 12,
        (1u << FIREWALL_MASTER_ID_CPU_CA55),
        (1u << FIREWALL_MASTER_ID_CPU_CA55),
        (1u << FIREWALL_MASTER_ID_CPU_CA55),
    },
    /* glb aon & top chipmode glb region */
    {
        FIREWALL_0,
        5,
        0x6CF000 >> 12,
        0x6D93FF >> 12,
        (1u << FIREWALL_MASTER_ID_CPU_CA55),
        0,
        (1u << FIREWALL_MASTER_ID_CPU_CA55),
    },
    /* emmc for safety ocm + iram + tcm region */
    {
        FIREWALL_0,
        6,
        0x200000 >> 12,
        0x4BFFFF >> 12,
        (1u << FIREWALL_MASTER_ID_FLASH_EMMC),
        (1u << FIREWALL_MASTER_ID_FLASH_EMMC),
        (1u << FIREWALL_MASTER_ID_FLASH_EMMC),
    },
    /* safety addr region */
    {
        FIREWALL_0,
        7,
        0x0 >> 12,
        0x3FFFFFF >> 12,
        0,
        0,
        0,
    },
    /* ddr addr region */
    {
        FIREWALL_2,
        0,
        0x100000000 >> 12,
        (0x106000000 - 1) >> 12,
        (1u << FIREWALL_MASTER_ID_SAFETY_CE) | (1u << FIREWALL_MASTER_ID_SAFETY_GZIP),
        (1u << FIREWALL_MASTER_ID_SAFETY_CE) | (1u << FIREWALL_MASTER_ID_SAFETY_GZIP),
        (1u << FIREWALL_MASTER_ID_SAFETY_CE) | (1u << FIREWALL_MASTER_ID_SAFETY_GZIP),
    },
    /* ddr addr region */
    {
        FIREWALL_2,
        1,
        0x106600000 >> 12,
        0x2FFFFFFFF >> 12,
        (1u << FIREWALL_MASTER_ID_SAFETY_CE) | (1u << FIREWALL_MASTER_ID_SAFETY_GZIP),
        (1u << FIREWALL_MASTER_ID_SAFETY_CE) | (1u << FIREWALL_MASTER_ID_SAFETY_GZIP),
        (1u << FIREWALL_MASTER_ID_SAFETY_CE) | (1u << FIREWALL_MASTER_ID_SAFETY_GZIP),
    },
    /* ddr firewall addr region */
    {
        FIREWALL_2,
        2,
        0xA014000 >> 12,
        0xA01BFFF >> 12,
        (1u << FIREWALL_MASTER_ID_SAFETY_R5F0) | (1u << FIREWALL_MASTER_ID_SAFETY_R5F1),
        (1u << FIREWALL_MASTER_ID_SAFETY_R5F0) | (1u << FIREWALL_MASTER_ID_SAFETY_R5F1),
        0,
    },
    /* common pmu, common glb, cpu sys glb addr region */
    {
        FIREWALL_2,
        3,
        0x6080000 >> 12,
        0x8010FFF >> 12, /*@ai-skip*/
        (1u << FIREWALL_MASTER_ID_SAFETY_R5F0) | (1u << FIREWALL_MASTER_ID_SAFETY_R5F1),
        (1u << FIREWALL_MASTER_ID_SAFETY_R5F0) | (1u << FIREWALL_MASTER_ID_SAFETY_R5F1),
        (1u << FIREWALL_MASTER_ID_SAFETY_R5F0) | (1u << FIREWALL_MASTER_ID_SAFETY_R5F1),
    },
    /* flash sys addr region */
    {
        FIREWALL_2,
        4,
        0xC000000 >> 12,
        0xC0403FF >> 12,
        (1u << FIREWALL_MASTER_ID_SAFETY_R5F0) | (1u << FIREWALL_MASTER_ID_SAFETY_R5F1),
        (1u << FIREWALL_MASTER_ID_SAFETY_R5F0) | (1u << FIREWALL_MASTER_ID_SAFETY_R5F1),
        (1u << FIREWALL_MASTER_ID_SAFETY_R5F0) | (1u << FIREWALL_MASTER_ID_SAFETY_R5F1),
    },
    /* main addr region */
    {
        FIREWALL_2,
        5,
        0x4000000 >> 12,
        0xFFFFFFF >> 12,
        0,
        0,
        0,
    },
};

/* Firewall configuration set */
const Firewall_ConfigType FW_Config =
{
    &Firewall_RegionConfig[0],
    (uint8)(sizeof(Firewall_RegionConfig) / sizeof(Firewall_RegionConfig[0])),
    Firewall_Callback
};

#define FIREWALL_STOP_SEC_CONFIG_DATA_UNSPECIFIED
 /**
 * @brief Include Memory mapping specification
 * @violates @ref Firewall_PBcfg_c_REF_1 MISRA 2004 Required Rule 19.15, precautions to prevent the contents
 *                of a header file being included twice
 * @violates @ref Firewall_PBcfg_c_REF_4 MISRA 2004 Required Rule 19.1, only preprocessor statements
 *                and comments before '#include'
 */
#include "Firewall_MemMap.h"

