/**
*   @file    CDD_CANTRCV_TJA1145_Cfg.h
*   @version 1.0.0
*
*   @brief   AUTOSAR CanTrcv - High level header of I2c driver.
*   @details This file contains declarations of the functions defined by AutoSAR.
*
*   @addtogroup CanTrcv
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : CanTrcv
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/
#ifndef CDD_CANTRCV_TJA1145_CFG_H_
#define CDD_CANTRCV_TJA1145_CFG_H_
/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */

#include "Spi_Cfg.h"

#define CANTrcv_TJA1145_SPI_MASTER_MODE                 STD_ON

#define CANTRCV_TJA1145_SPI_INSTANCE                    SPI_0_HWUNIT

#define CANTRCV_TJA1145_SPI_ASYNC

#if (CANTrcv_TJA1145_SPI_MASTER_MODE == STD_ON)
#define CANTRCV_TJA1145_PN_SUPPORT                      STD_ON
#endif

#define     TJA1145_MEM_TEST                            STD_OFF

#if         (TJA1145_MEM_TEST == STD_ON)
#define     TJA1145_MEM_MULTIPLE_CHANNEL                STD_ON
#endif

// #define CANTRCV_TJA1145_DEBUG

#endif