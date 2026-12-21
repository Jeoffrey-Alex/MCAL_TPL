/**
*   @file    Reg_eSys_Uart.h
*
*   @version 1.0.0
*   @brief   AUTOSAR Uart module Registers
*   @details Contains information about the Uart's registers
*
*   @addtogroup  Uart
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           :
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef REG_ESYS_UART_H
#define REG_ESYS_UART_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/**
* @brief Include Memory mapping specification
* @violates @ref Reg_eSys_Uart_h_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice*/
#include "Reg_eSys.h"

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/

/**
* @{
* @brief UART module registers address
*/
#define UART0_RBR_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0x00UL)

#define UART0_DLL_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0x00UL)

#define UART0_THR_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0x00UL)

#define UART0_DLH_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0x04UL)

#define UART0_IER_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0x04UL)

#define UART0_FCR_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0x08UL)

#define UART0_IIR_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0x08UL)

#define UART0_LCR_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0x0CUL)

#define UART0_MCR_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0x10UL)

#define UART0_LSR_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0x14UL)

#define UART0_MSR_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0x18UL)

#define UART0_SCR_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0x1CUL)

#define UART0_FAR_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0x70UL)

#define UART0_TFL_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0x80UL)

#define UART0_RFL_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0x84UL)

#define UART0_HTX_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0xA4UL)

#define UART0_TCR_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0xACUL)

#define UART0_DLF_ADDR32()                                (AXERA_UART_0_BASEADDR + (uint32)0xC0UL)

#define UART0_LCR_EXT_ADDR32()                            (AXERA_UART_0_BASEADDR + (uint32)0xCCUL)
/**
* @brief Uart IER registers bit mask.
*/
#define IER_ERBFI_MASK_U32                                ((uint32)0x00000001UL)
#define IER_ETBEI_MASK_U32                                ((uint32)0x00000002UL)
#define IER_ELSI_MASK_U32                                 ((uint32)0x00000004UL)
#define IER_EDSSI_MASK_U32                                ((uint32)0x00000008UL)
#define IER_ELCOLR_MASK_U32                               ((uint32)0x00000010UL)
#define IER_PTIME_MASK_U32                                ((uint32)0x00000080UL)

/**
* @brief Uart FCR registers bit mask.
*/
#define FCR_FIFOE_MASK_U32                                ((uint32)0x00000001UL)
#define FCR_RFIFOR_MASK_U32                               ((uint32)0x00000002UL)
#define FCR_XFIFOR_MASK_U32                               ((uint32)0x00000004UL)
#define FCR_DMAM_MASK_U32                                 ((uint32)0x00000008UL)
#define FCR_TET_MASK_U32                                  ((uint32)0x00000030UL)
#define FCR_RT_MASK_U32                                   ((uint32)0x000000C0UL)

/**
* @brief Uart IIR registers bit mask.
*/
/*
* IID  0x0:modem status
*      0x1:no interrupt pending
*      0x2:THR empty
*      0x4: receive data available
*      0x6:received line Status
*      0x7:busy detect
*      0xc:character timeout
*/
#define IIR_IID_THR_EMPTY_MASK_U32                        ((uint32)0x00000002UL)
#define IIR_IID_RECEIVED_DATA_VALIABLE_MASK_U32           ((uint32)0x00000004UL)
#define IIR_IID_RECEIVER_LINE_STATUS_MASK_U32             ((uint32)0x00000006UL)
#define IIR_IID_BUSY_DETECT_MASK_U32                      ((uint32)0x00000007UL)
#define IIR_IID_CHAR_TIMEOUT_MASK_U32                     ((uint32)0x0000000CUL)
#define IIR_IID_MASK_U32                                  ((uint32)0x0000000FUL)
#define IIR_FIFOSE_MASK_U32                               ((uint32)0x000000C0UL)


/**
* @brief Uart LCR registers bit mask.
*/
#define LCR_DLS_MASK_U32                                  ((uint32)0x00000003UL)
#define LCR_STOP_MASK_U32                                 ((uint32)0x00000004UL)
#define LCR_PEN_MASK_U32                                  ((uint32)0x00000008UL)
#define LCR_EPS_MASK_U32                                  ((uint32)0x00000010UL)
#define LCR_SP_MASK_U32                                   ((uint32)0x00000020UL)
#define LCR_BC_MASK_U32                                   ((uint32)0x00000040UL)
#define LCR_DLAB_MASK_U32                                 ((uint32)0x00000080UL)

/**
* @brief Uart MCR registers bit mask.
*/
#define MCR_DTR_MASK_U32                                  ((uint32)0x00000001UL)
#define MCR_RTS_MASK_U32                                  ((uint32)0x00000002UL)
#define MCR_OUT1_MASK_U32                                 ((uint32)0x00000004UL)
#define MCR_OUT2_MASK_U32                                 ((uint32)0x00000008UL)
#define MCR_LOOPPBCAK_MASK_U32                            ((uint32)0x00000010UL)
#define MCR_AFCE_MASK_U32                                 ((uint32)0x00000020UL)
#define MCR_SIRE_MASK_U32                                 ((uint32)0x00000040UL)

/**
* @brief Uart LSR registers bit mask.
*/
#define LSR_DR_MASK_U32                                  ((uint32)0x00000001UL)
#define LSR_OE_MASK_U32                                  ((uint32)0x00000002UL)
#define LSR_PE_MASK_U32                                  ((uint32)0x00000004UL)
#define LSR_FE_MASK_U32                                  ((uint32)0x00000008UL)
#define LSR_BI_MASK_U32                                  ((uint32)0x00000010UL)
#define LSR_THRE_MASK_U32                                ((uint32)0x00000020UL)
#define LSR_TEMT_MASK_U32                                ((uint32)0x00000040UL)
#define LSR_RFE_MASK_U32                                 ((uint32)0x00000080UL)
/**
* @brief Uart FAR registers bit mask.
*/
#define FAR_FAR_MASK_U32                                  ((uint32)0x00000001UL)

/**
* @brief Uart HTX registers bit mask.
*/
#define HTX_HTX_MASK_U32                                  ((uint32)0x00000001UL)

/**
* @brief Uart LCR_EXT registers bit mask.
*/
#define LCR_EXT_DLS_E_MASK_U32                            ((uint32)0x00000001UL)

#ifdef __cplusplus
}
#endif

#endif  /* REG_ESYS_UART_H */

/** @} */
