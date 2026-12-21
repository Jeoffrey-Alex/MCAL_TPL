/**
*   @file    Dem_IntErrId.h
*   @version 1.0.0
*
*   @brief   AUTOSAR Dem -  module error codes
*   @details This file contains error IDs of the AUTOSAR Dem
*            This file contains sample code only. It is not part of the production code deliverables
*
*   @addtogroup DEM_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : none
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/
#ifndef DEM_INTERRID_H
#define DEM_INTERRID_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                         INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

#include "Dem_Types.h"

/*==================================================================================================
                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/

/** @brief Identifier for DEM error WDG_E_MODE_FAILED*/
#define DemConf_DemEventParameter_WDG_E_MODE_FAILED   ((Dem_EventIdType) 0x1)

/** @brief Identifier for DEM error WDG_E_DISABLE_REJECTED*/
#define DemConf_DemEventParameter_WDG_E_DISABLE_REJECTED   ((Dem_EventIdType) 0x2)

/** @brief Identifier for DEM error ETH_E_ACCESS*/
#define DemConf_DemEventParameter_ETH_E_ACCESS   ((Dem_EventIdType) 0x3)

/** @brief Identifier for DEM error ETH_E_RX_FRAMES_LOST*/
#define DemConf_DemEventParameter_ETH_E_RX_FRAMES_LOST   ((Dem_EventIdType) 0x4)

/** @brief Identifier for DEM error ETH_E_CRC*/
#define DemConf_DemEventParameter_ETH_E_CRC   ((Dem_EventIdType) 0x5)

/** @brief Identifier for DEM error ETH_E_UNDERSIZEFRAME*/
#define DemConf_DemEventParameter_ETH_E_UNDERSIZEFRAME   ((Dem_EventIdType) 0x6)

/** @brief Identifier for DEM error ETH_E_OVERSIZEFRAME*/
#define DemConf_DemEventParameter_ETH_E_OVERSIZEFRAME   ((Dem_EventIdType) 0x7)

/** @brief Identifier for DEM error ETH_E_ALIGNMENT*/
#define DemConf_DemEventParameter_ETH_E_ALIGNMENT   ((Dem_EventIdType) 0x8)

/** @brief Identifier for DEM error ETH_E_SINGLECOLLISION*/
#define DemConf_DemEventParameter_ETH_E_SINGLECOLLISION   ((Dem_EventIdType) 0x9)

/** @brief Identifier for DEM error ETH_E_MULTIPLECOLLISION*/
#define DemConf_DemEventParameter_ETH_E_MULTIPLECOLLISION   ((Dem_EventIdType) 0xA)

/** @brief Identifier for DEM error ETH_E_LATECOLLISION*/
#define DemConf_DemEventParameter_ETH_E_LATECOLLISION   ((Dem_EventIdType) 0xB)

/** @brief Identifier for DEM error SPI_E_HARDWARE_ERROR*/
#define DemConf_DemEventParameter_SPI_E_HARDWARE_ERROR   ((Dem_EventIdType) 0xC)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
#ifdef __cplusplus
}
#endif

#endif /* DEM_INTERRID_H */
