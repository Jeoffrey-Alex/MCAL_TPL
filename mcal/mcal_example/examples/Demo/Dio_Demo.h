/**
*   @file    Dio_Demo.h
*   @implements     Dio_Demo.h_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup DIO_MODULE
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

#ifndef DIO_DEMO_H
#define DIO_DEMO_H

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
    DIO_DEMO_IDLE_STATE = 0,
    DIO_DEMO_CHNL_TEST_STATE,
    DIO_DEMO_PORT_TEST_STATE,
    DIO_DEMO_GROUP_TEST_STATE,
    DIO_DEMO_FLIP_TEST_STATE,
    DIO_DEMO_END_STATE
}DIO_DEMO_RUNNING_STATE;


void Dio_Demo(void);


#ifdef __cplusplus
}
#endif

#endif
