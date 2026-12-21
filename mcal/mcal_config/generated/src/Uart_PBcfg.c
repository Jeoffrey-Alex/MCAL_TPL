/**
* @file    Uart_PBCfg.c
* @version 1.0.0
* @brief   AUTOSAR Uart - contains the data exported by the watchodg module
* @details Contains the information that will be exported by the module, as requested by Autosar.
*
* @addtogroup  Uart
* @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : uart
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/**
* @file           Uart_PBCfg.c
*/

#include "Uart.h"

/*==================================================================================================
*                                     GLOBAL FUNCTIONS
==================================================================================================*/
extern void Uart_TrasmitCompleteCbk(Uart_ErrorIdType ErrorId);
extern void Uart_ReceiveNotif(Uart_ErrorIdType ErrorId);
/*==================================================================================================
*                                       GLOBAL CONSTANTS
==================================================================================================*/
#define UART_START_SEC_CONFIG_DATA_UNSPECIFIED
 /**
 * @brief Include Memory mapping specification
 * @violates @ref Uart_PBcfg_c_REF_1 MISRA 2004 Required Rule 19.15, precautions to prevent the contents
 *                of a header file being included twice
 * @violates @ref Uart_PBcfg_c_REF_4 MISRA 2004 Required Rule 19.1, only preprocessor statements
 *                and comments before '#include'
 */
#include "Uart_MemMap.h"

/**
* @brief  This constant contains the configuration for uart channel
*/
const Uart_ChannelConfigType  Uart_ChannelConfig[1] =
{
  /* UART Channel ID: 0 Configuration */
  {
    /* Hardware channel id */
    UART_0,
    /* Notification function */
    {
      /* Call-back notification function for write operation */
      Uart_TrasmitCompleteCbk,
      /* Call-back notification function for read operation */
      Uart_ReceiveNotif,
    },
    /* UART clock frequence */
    200000000U,
    /* BaudRate */
    921600U,
    /* Number of stop Bits */
    1U,
    /* Frame length */
    8U,
    /* Identifies the parity is enabled */
    0U,
    /* Identifies the parity is even or odd */
    0U,
    /* Receive operation mode polling/interrupt */
    UART_RX_MODE,
    /* Transmit operation mode polling/interrupt  */
    UART_TX_MODE
  }
};

/* Uart configuration set */
const Uart_ConfigType Uart_Config =
{
  &Uart_ChannelConfig[0],
  1U
};

#define UART_STOP_SEC_CONFIG_DATA_UNSPECIFIED
 /**
 * @brief Include Memory mapping specification
 * @violates @ref Uart_PBcfg_c_REF_1 MISRA 2004 Required Rule 19.15, precautions to prevent the contents
 *                of a header file being included twice
 * @violates @ref Uart_PBcfg_c_REF_4 MISRA 2004 Required Rule 19.1, only preprocessor statements
 *                and comments before '#include'
 */
#include "Uart_MemMap.h"

