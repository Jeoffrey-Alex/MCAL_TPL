/**
*   @file    EcuM_Cbk.h
*   @version 1.0.0
*
*   @brief   AUTOSAR EcuM - module interface
*   @details This file contains functions prototypes and data types of the AUTOSAR EcuM.
*            This file contains sample code only. It is not part of the production code deliverables
*
*   @addtogroup ECUM_MODULE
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
#ifndef ECUM_CBK_H
#define ECUM_CBK_H

#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                         INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"
#include "EcuM_Types.h"


/*************************************************************************************************
 CALLBACK FUNCTION PROTOTYPES
*************************************************************************************************/

void EcuM_SetWakeupEvent(EcuM_WakeupSourceType sources);

void EcuM_ValidateWakeupEvent(EcuM_WakeupSourceType sources);

void EcuM_CheckWakeup(EcuM_WakeupSourceType wakeupSource);



#ifdef __cplusplus
}
#endif

#endif /* ECUM_CBK_H */

