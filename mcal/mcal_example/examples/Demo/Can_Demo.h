/**
*   @file    Can_Demo.h
*   @implements     CAN_Demo.h_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup CAN_MODULE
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

#ifndef CAN_DEMO_H
#define CAN_DEMO_H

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
#include "Platform_Types.h"

#define CAN_EVB_CAN5FD_TEST                 STD_ON
#define CAN3_CAN4_CAN_LOOP_TEST             STD_OFF
#define CAN5_CAN6_CANFD_LOOP_TEST           STD_OFF
/*CANFD PHY test on contidtion that Spi_Init(Spi0 in demo board) finish*/
#define CAN2_CANFD_SPI_PHY_TEST             STD_OFF
// #define CAN_DEBUG

#if (CAN_EVB_CAN5FD_TEST == STD_ON) && (CAN5_CAN6_CANFD_LOOP_TEST == STD_ON)
    #error "CAN_EVB_CAN5FD_TEST and CAN5_CAN6_CANFD_LOOP_TEST cannot both be STD_ON at the same time."
#endif


void CAN_Demo(void);

#if (CAN_EVB_CAN5FD_TEST == STD_ON)
void CAN5_Demo_RX_MSG(void);
void CAN5_RX_ERR_Get(uint8* pRx_Err_cnt);
void CAN5_TX_ERR_Get(uint8* pTx_Err_cnt);
#endif

#ifdef __cplusplus
}
#endif

#endif