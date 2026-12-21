/**
*   @file    Uart_Demo.c
*   @implements    Uart_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup UART_MODULE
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

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Uart_Demo.h"
#include "Irq.h"

#define UART_BUF_LENGTH (100U)

/* Tests are not executed by default because of conflicts with printing.
If the user wants to execute the test program, please set sUartDemoSta to the UART_DEMO_IDLE_STATE state */
static UART_DEMO_RUNNING_STATE sUartDemoSta = UART_DEMO_END_STATE;

/* uart data buffer */
char u8RxBuf[UART_BUF_LENGTH] = { };
char u8TxBuf[UART_BUF_LENGTH] = {'U', 'a', 'r', 't', ' ', 'i', 'n', 'i', 't', ' ', 's', 'u', 'c', 'c', 'e',
                    's', 's', 'f', 'u', 'l', ',', ' ', 's', 't', 'a', 'r', 't', ' ', 't', 'e', 's', 't', '!', ' ',
                    'p', 'l', 'e', 'a', 's', 'e', ' ', 'i', 'n', 'p', 'u', 't', ' ', '1', '0', '0', ' ', 'c', 'h', 'a', 'r', 'a', 'c',
                    't', 'e', 'r', 's', '\n', '\r', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '
                    , ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '};


void Uart_TrasmitCompleteCbk(Uart_ErrorIdType ErrorId)
{
    sUartDemoSta = UART_DEMO_TRANS_COMPLETE_STATE;
}

void Uart_ReceiveNotif(Uart_ErrorIdType ErrorId)
{
    sUartDemoSta = UART_DEMO_RCV_COMPLETE_STATE;
}

/* The program will output the 100 characters received */
void Uart_Demo(void)
{
    uint8 i;

#if((UART_TX_MODE != UART_POLLING_MODE)||(UART_RX_MODE != UART_POLLING_MODE))
    (void)Irq_Request(IRQ_NUM_SAFETY_UART_0, Uart_0_IrqHandle);
    Irq_Enable(IRQ_NUM_SAFETY_UART_0);
#endif

    //Uart_Init(&Uart_Config);

    while(UART_DEMO_END_STATE != sUartDemoSta)
    {
        switch (sUartDemoSta)
        {
            case UART_DEMO_IDLE_STATE:

                Uart_Write(UART_0,(uint8*)&u8TxBuf[0],UART_BUF_LENGTH);

                #if(UART_TX_MODE == UART_POLLING_MODE)
                do
                {
                    Uart_MainFunction_Write();
                }while(Uart_GetStatus(UART_0) == UART_BUSY_TRANSMIT);
                #else
                sUartDemoSta = UART_DEMO_TRANS_WAIT_STATE;
                #endif
            break;

            case UART_DEMO_START_STATE:
                Uart_Read(UART_0,(uint8*)&u8RxBuf[0],(UART_BUF_LENGTH));

                #if(UART_RX_MODE == UART_POLLING_MODE)
                do
                {
                    Uart_MainFunction_Read();
                } while(Uart_GetStatus(UART_0) == UART_BUSY_RECEIVE);
                #else
                sUartDemoSta = UART_DEMO_RCV_WAIT_STATE;
                #endif

            break;

            case UART_DEMO_RCV_WAIT_STATE:
            break;

            case UART_DEMO_RCV_COMPLETE_STATE:
                for(i = 0; i < (UART_BUF_LENGTH); i++ )
                {
                    u8TxBuf[i] = u8RxBuf[i];
                }
                Uart_Write(UART_0,(uint8*)&u8TxBuf[0],UART_BUF_LENGTH);

                #if (UART_TX_MODE == UART_POLLING_MODE)
                do
                {
                    Uart_MainFunction_Write();
                }while(Uart_GetStatus(UART_0) == UART_BUSY_TRANSMIT);
                #else
                sUartDemoSta = UART_DEMO_TRANS_WAIT_STATE;
                #endif
            break;

            case UART_DEMO_TRANS_WAIT_STATE:
            break;

            case UART_DEMO_TRANS_COMPLETE_STATE:
                for(i = 0; i < UART_BUF_LENGTH; i++ )
                {
                   u8TxBuf[i] = '0';
                   u8RxBuf[i] = '0';
                }
                sUartDemoSta = UART_DEMO_START_STATE;
            break;

            case UART_DEMO_DEINIT_STATE:
                Uart_DeInit();
            break;

            case UART_DEMO_END_STATE:

            break;

            default:
                sUartDemoSta = UART_DEMO_IDLE_STATE;
            break;
        }
    };

    return;
}

