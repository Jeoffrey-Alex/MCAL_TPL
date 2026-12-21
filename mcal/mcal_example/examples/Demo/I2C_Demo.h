/**
*   @file    Cdd_I2C_Demo.h
*   @implements     Cdd_I2C_Demo.h_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup I2C_MODULE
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
#ifndef CDD_I2C_DEMO_H
#define CDD_I2C_DEMO_H

#ifdef __cplusplus
extern "C"{
#endif

#include "Std_Types.h"
#include "Platform_Types.h"

#define MPQ4232_VOUT_COMMAND                ((uint8)0x21)
#define MPQ4232_CLR_FAULT_REG               ((uint8)0x03)
#define MPQ4232_CURRENT_LIMIT_REG           ((uint8)0xD1)
#define MPQ4232_OTP_VER_REG                 ((uint8)0xD9)


#define MPQ4232_ADDR                        ((uint8)0x07)


#define     I2C_POLL_MODE_TEST              (STD_ON)
// #define     I2C_DEBUG

void I2C_Demo(void);


#ifdef __cplusplus
}
#endif
#endif
