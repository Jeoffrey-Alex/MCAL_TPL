/**
*   @file    Dem.h
*   @version 1.0.0
*
*   @brief   AUTOSAR Dem - module interface
*   @details This file contains the functions prototypes and data types of the AUTOSAR Dem.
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
#ifndef DEM_H
#define DEM_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                         INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Dem_IntErrId.h"
#include "Dem_Types.h"

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define DEM_VENDOR_ID        212
#define DEM_MODULE_ID        54
#define DEM_AR_RELEASE_MAJOR_VERSION        4
#define DEM_AR_RELEASE_MINOR_VERSION        4
#define DEM_AR_RELEASE_REVISION_VERSION     0
#define DEM_SW_MAJOR_VERSION 1
#define DEM_SW_MINOR_VERSION 0
#define DEM_SW_PATCH_VERSION 0

/*==================================================================================================
*                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

extern Dem_EventIdType Dem_EventId;      /**< @brief DEM event ID*/
extern Dem_EventStatusType Dem_EventStatus;  /**< @brief DEM event status*/
extern Dem_EventIdType Dem_EventId2;     /**< @brief DEM event ID2*/
extern Dem_EventStatusType Dem_EventStatus2; /**< @brief DEM event status2*/

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
void Dem_ReportErrorStatus       (Dem_EventIdType EventId, Dem_EventStatusType EventStatus);
Std_ReturnType Dem_SetEventStatus(Dem_EventIdType EventId, Dem_EventStatusType EventStatus);

#ifdef __cplusplus
}
#endif

#endif /* #ifndef DEM_H */
