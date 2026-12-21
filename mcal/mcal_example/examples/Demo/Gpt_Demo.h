/**
*   @file    Gpt_Demo.h
*   @implements     Gpt_Demo.h_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup GPT_MODULE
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

#ifndef GPT_DEMO_H
#define GPT_DEMO_H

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
    GPT_DEMO_IDLE_STATE = 0,
    GPT_DEMO_START_STATE,
    GPT_DEMO_STOP_STATE,
    GPT_DEMO_WAKEUP_STATE,
    GPT_DEMO_END_STATE
}GPT_DEMO_RUNNING_STATE;


void Gpt_Demo(void);
void Gpt_Cbk1_GptNotification(void);

#ifdef __cplusplus
}
#endif

#endif
