/**
*   @file    Firewall_Demo.h
*   @implements     Firewall_Demo_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup Firewall_MODULE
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
/*=================================================================================================
=================================================================================================*/

#ifndef FIREWALL_DEMO_H
#define FIREWALL_DEMO_H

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

void Firewall_Demo(void);
void Firewall_Demo_Process(void);
void Firewall_Demo_Deinit(void);

#ifdef __cplusplus
}
#endif

#endif