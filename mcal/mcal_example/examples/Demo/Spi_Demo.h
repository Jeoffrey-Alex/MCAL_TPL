/**
*   @file    Spi_Demo.h
*   @implements     Spi_Demo.h_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup SPI_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : SPI
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifndef SPI_DEMO_H
#define SPI_DEMO_H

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
#include "Spi_Cfg.h"

typedef enum
{
    SPI_DEMO_IDLE_STATE = 0,
    SPI_DEMO_START_STATE,
    SPI_DEMO_STOP_STATE,
    SPI_DEMO_WAIT_STATE,
    SPI_DEMO_DEINIT_STATE,
    SPI_DEMO_END_STATE,
    SPI_DEMO_FAILED_STATE
}SPI_DEMO_RUNNING_STATE;

#if SPI_SLAVE_SUPPORT == STD_ON
#define SPI_SLAVE_MODE_TEST     STD_OFF
#endif

#define SPI_DEBUG

void Spi_Demo(void);


#ifdef __cplusplus
}
#endif

#endif
