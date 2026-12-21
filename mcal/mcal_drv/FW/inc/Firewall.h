/**
*   @file   Firewall.h
*   @implements Firewall.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Firewall - Firewall driver header file.
*   @details Contains the information that will be exported by the module, as requested by Autosar.
*
*   @addtogroup  Firewall
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Firewall
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef Firewall_H
#define Firewall_H


#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Efuse.h
*/
#include "Mcal.h"
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define FIREWALL_MASTER_ID_CPU_CA55             0
#define FIREWALL_MASTER_ID_SAFETY_R5F0          1
#define FIREWALL_MASTER_ID_SAFETY_R5F1          2
#define FIREWALL_MASTER_ID_SAFETY_CE            3
#define FIREWALL_MASTER_ID_SAFETY_DMA_PER       5
#define FIREWALL_MASTER_ID_SAFETY_AXDMA         6
#define FIREWALL_MASTER_ID_SAFETY_CRC_ENGINE    7
#define FIREWALL_MASTER_ID_SAFETY_GZIP          8
#define FIREWALL_MASTER_ID_SAFETY_RGMII         9
#define FIREWALL_MASTER_ID_SAFETY_SPI2AXI       10
#define FIREWALL_MASTER_ID_SAFETY_DAP           11
#define FIREWALL_MASTER_ID_NPU                  16
#define FIREWALL_MASTER_ID_ISP                  17
#define FIREWALL_MASTER_ID_MM                   18
#define FIREWALL_MASTER_ID_VENC                 19
#define FIREWALL_MASTER_ID_FLASH_EMMC           21
#define FIREWALL_MASTER_ID_FLASH_SDIO           22
#define FIREWALL_MASTER_ID_FLASH_DMA_PER        23
#define FIREWALL_MASTER_ID_PER_USB              24
#define FIREWALL_MASTER_ID_PER_CRC_ENGINE       25
#define FIREWALL_MASTER_ID_PER_DMA_PER          26
#define FIREWALL_MASTER_ID_PER_AXDMA            27
#define FIREWALL_MASTER_ID_PER_RGMI             28
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
typedef enum
{
    FIREWALL_0  = 0x00U,
    FIREWALL_1  = 0x01U,
    FIREWALL_2  = 0x02U,
    FIREWALL_P01  = 0x03U,
    FIREWALL_P234  = 0x04U,
} Firewall_IndexType;

typedef enum
{
    FIREWALL_ILLEGAL_READ_ALARM  = 0x01U,
    FIREWALL_ILLEGAL_WRITE_ALARM = 0x02U,
} Firewall_AlarmType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
* @brief This type definition holds the Firewall region configuration data.
*
* @implements   Firewall_Region_ConfigType
*/
typedef struct
{
    /**< @brief  Firewall index */
    uint32 u32FirewallIndex;
    /**< @brief  Region index */
    uint32 u32RegionIndex;
    /**< @brief  start address in 4KB granularity for region */
    uint32 u32RegionStart4KB;
    /**< @brief  end address in 4KB granularity for region */
    uint32 u32RegionEnd4KB;
    /**< @brief  bitmap to control region access permission for master0~31  */
    uint32 u32RegionPermittedMaster;
    /**< @brief  bitmap to control region access write permission for master0~31 */
    uint32 u32RegionMasterWriteControl;
    /**< @brief  bitmap to control whether current region ignore master transfer's security attribute for master0~31 */
    uint32 u32RegionIgnoreMasterProt;
} Firewall_Region_ConfigType;

/*
* @brief This type definition holds the Firewall alarm information data.
*
* @implements   Firewall_AlarmInfoType
*/
typedef struct
{
    /**< @brief  Firewall index */
    uint32 u32FirewallIndex;
    /**< @brief  Master ID that caused the alarm */
    uint32 u32MasterId;
    /**< @brief  Type of alarm (read or write) */
    Firewall_AlarmType eAlarmType;
    /**< @brief  Illegal address that caused the alarm */
    uint64 u64IllegalAddress;
} Firewall_AlarmInfoType;

/* callback type for firewall init */
typedef void (*Firewall_CallbackType)(Firewall_AlarmInfoType *pAlarmInfo);

/**
* @brief This type definition holds the Firewall configuration data.
*
* @implements   Firewall_ConfigType
*/
typedef struct
{
    /**< @brief  Pointer to region config */
    const Firewall_Region_ConfigType *pRegionConfig;
    /**< @brief  Number of channels configured */
    uint8 u8NoOfRegion;
    /**< @brief Firewall Alarm callback function */
    Firewall_CallbackType pCallback;
} Firewall_ConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

Std_ReturnType Firewall_Init(const Firewall_ConfigType *const pConfigPtr);
Std_ReturnType Firewall_Enable(const Firewall_ConfigType *const pConfigPtr);
Std_ReturnType Firewall_Disable(const Firewall_ConfigType *const pConfigPtr);
void Sema_Enable(boolean enable);
void Sema_RegionConfig(uint32 u32RegionMask);

#ifdef __cplusplus
}
#endif

#endif /* Firewall_H */
