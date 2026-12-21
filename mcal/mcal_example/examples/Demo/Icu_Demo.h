/**
*   @file    Icu_Demo.h
*   @implements     Icu_Demo.h_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup ICU_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : ECAP WKUP EXTIRQ
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifndef ICU_DEMO_H
#define ICU_DEMO_H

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
    ICU_DEMO_IDLE_STATE = 0,
    ICU_DEMO_ECAP_RUNING = 0x01,
    ICU_DEMO_EXTIRQ_RUNING = 0X02,
    ICU_DEMO_ECAP_END = 0x04,
    ICU_DEMO_EXTIRQ_END = 0x08,
    ICU_DEMO_ALL_END = 0xff,
}ICU_DEMO_RUNNING_STATE;


void Icu_Demo(void);


#ifdef __cplusplus
}
#endif

#endif
