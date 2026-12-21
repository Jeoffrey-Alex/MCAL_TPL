/**
*   @file    Wdg_Demo.h
*   @implements     Wdg_Demo.h_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup WDG_MODULE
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
/*=================================================================================================
=================================================================================================*/

#ifndef WDG_DEMO_H
#define WDG_DEMO_H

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

typedef enum
{
    WDG_DEMO_IDLE_STATE = 0,
    WDG_DEMO_SET_SLOW_STATE,
    WDG_DEMO_SLOW_STATE,
    WDG_DEMO_SET_FAST_STATE,
    WDG_DEMO_FAST_STATE,
    WDG_DEMO_WAIT_STATE,
    WDG_DEMO_SET_OFF_STATE,
    WDG_DEMO_OFF_STATE,
    WDG_DEMO_END_STATE
}WDG_DEMO_RUNNING_STATE;

void WdgExpire_Callback0(void);

void WdgExpire_Callback1(void);

void Wdg_Demo(void);

void Wdg_Demo_Core1(void);
#ifdef __cplusplus
}
#endif

#endif

