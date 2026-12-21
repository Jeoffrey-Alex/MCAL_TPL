/**
*   @file    Dem.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Dem - module implementation
*   @details This module implements stubs for the AUTOSAR Dem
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

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                         INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"
#include "Dem.h"


/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                       GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                       GLOBAL VARIABLES
==================================================================================================*/

/* Variable Definition */
Dem_EventIdType Dem_EventId;                     /**< @brief DEM event ID*/
Dem_EventStatusType Dem_EventStatus;                 /**< @brief DEM event status*/
Dem_EventIdType Dem_EventId2;                    /**< @brief DEM event ID2*/
Dem_EventStatusType Dem_EventStatus2;                /**< @brief DEM event status2*/


uint32 Dem_numEventErrors = (uint32)0;  /**< @brief DEM event number of errors*/

/*==================================================================================================
                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
                                       LOCAL FUNCTIONS
==================================================================================================*/


/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
/**
* @brief   This function reports the error status.
* @details This is a function stub only. It loads Dem_EventId = EventId and
*          Dem_EventStatus = EventStatus and increments Dem_numEventErrors
*
* @param[in]     EventId      ID of the event
* @param[in]     EventStatus  status of the event
*
*/
void Dem_ReportErrorStatus(Dem_EventIdType EventId, Dem_EventStatusType EventStatus)
{
    Dem_EventId = EventId;
    Dem_EventStatus = EventStatus;
    Dem_numEventErrors++;
}

/*================================================================================================*/
/**
* @brief   This function sets the error status.
* @details This is a function stub only. It loads Dem_EventId2 = EventId and
*          Dem_EventStatus2 = EventStatus and returns success.
*
* @param[in]     EventId        ID of the event
* @param[in]     EventStatus    status of the event
* @return        Std_ReturnType This function is always successful
*
*/
Std_ReturnType Dem_SetEventStatus(Dem_EventIdType EventId, Dem_EventStatusType EventStatus)
{
    Dem_EventId2 = EventId;
    Dem_EventStatus2 = EventStatus;
    return(E_OK);
}
/** @} */

#ifdef __cplusplus
}
#endif
