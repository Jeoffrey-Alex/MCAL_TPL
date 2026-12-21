/**
*   @file    Timesync_Demo.h
*   @implements     Timesync_Demo.h_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup Timesync_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Timesync
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifndef TSYN_DEMO_H
#define TSYN_DEMO_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"
#include "hw_sync_timer.h"
#include "Reg_eSys_sync_timer.h"
#include "Tsync_Cfg.h"
#include "tsync.h"

void Timesync_demo_Initial(void);
void Hwstimer_Demo(void);
void Timesync_demo_ipc_process(void);

#ifdef __cplusplus
}
#endif

#endif