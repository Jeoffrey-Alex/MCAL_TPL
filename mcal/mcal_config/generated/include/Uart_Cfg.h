/**
*   @file    Uart_Cfg.h
*   @implements     Uart_Cfg.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Uart  - Uart driver configuration header file.
*   @details Uart driver header file, containing C and XPath constructs for generating Uart
*            configuration header file.
*
*   @addtogroup UART_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Uart
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef UART_CFG_H
#define UART_CFG_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/** @violates @ref Uart_CFG_H_REF_1 MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/


/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/**
* @brief UART  Interrupt mode definations
*
*/
#define UART_INTERRUPT_MODE  (0U)
#define UART_POLLING_MODE    (1U)


/**
* @brief Derived Configuration for UartDevErrorDetect.
*        If the switch UART_DEV_ERROR_DETECT is enabled API parameter checking is also enabled.
*/
#define UART_DEV_ERROR_DETECT  (STD_ON)

/**
* @brief Derived Configuration for UartVersionInfoApi
*        if STD_ON, Function Uart_GetVersionInfo is available.
*        if STD_OFF,Function Uart_GetVersionInfo is not available.
*/
#define UART_VERSION_INFO_API  (STD_OFF)

/**
* @brief Derived Configuration for UartDeinitApi
*/
#define UART_DEINIT_API  (STD_ON)

/**
* @brief Derived Configuration for UartRxChannelMode
*        if UART_INTERRUPT_MODE, Function Uart_IsrReceive,Uart_IsrError is available
*        if UART_POLLING_MODE,Function Uart_MainFunction_Read is available
*
*/
#define UART_RX_MODE  (UART_POLLING_MODE)

/**
* @brief Derived Configuration for UartTxPollingEnable
*        if UART_INTERRUPT_MODE, Function Uart_IsrTransmit,Uart_IsrError is available
*        if UART_POLLING_MODE,Function Uart_MainFunction_Write is available
*
*/
#define UART_TX_MODE  (UART_POLLING_MODE)

/**
* @brief Specifies the maximum time count to wait for hardware timeout errors
*
*/
#define UART_MAXTIMEOUT_COUNT  (65535U)

/**
* @brief Total number of uart hardware module available
*
*/
#define UART_MAX_HW_UNIT (1U)

/* Identifies the the HW UART channel */
#define UART_0 (0U)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif  /* UART_CFG_H */

/** @} */

