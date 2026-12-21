/**
*   @file    Uart_Demo.h
*   @implements     Uart_Demo.h_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup Uart_MODULE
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

#ifndef UART_DEMO_H
#define UART_DEMO_H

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
#include "Uart.h"

typedef enum
{
    UART_DEMO_IDLE_STATE = 0,
    UART_DEMO_START_STATE,
    UART_DEMO_RCV_WAIT_STATE,
    UART_DEMO_RCV_COMPLETE_STATE,
    UART_DEMO_TRANS_WAIT_STATE,
    UART_DEMO_TRANS_COMPLETE_STATE,
    UART_DEMO_DEINIT_STATE,
    UART_DEMO_END_STATE
}UART_DEMO_RUNNING_STATE;

extern char u8RxBuf[];
extern char u8TxBuf[];

void Uart_Demo(void);
void Uart_TrasmitCompleteCbk(Uart_ErrorIdType ErrorId);
void Uart_ReceiveNotif(Uart_ErrorIdType ErrorId);

#ifdef __cplusplus
}
#endif

#endif
