/**
*   @file           PMIC_CFG.h
*   @implements     PMIC_CFG.h_Artifact
*   @version        1.0.0
*
*   @brief          PMIC - PMIC module API header.
*   @details        PMIC module API header.
*
*   @addtogroup     PMIC_MODULE
*   @{
*/
/*==================================================================================================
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

#ifndef PMIC_CFG_H
#define PMIC_CFG_H

#ifdef __cplusplus
extern "C"{
#endif

#include "Std_Types.h"
#include "PMIC_Drv.h"

#define PMIC_MPQ4232_USED

#define PMIC_MPQ4232_SERDES_12V_EN                          (STD_OFF)

#define PMIC_MPQ4232_I2C_SLAVE_ADDR                         ((uint8)0x07)

#define PMIC_CURRENT_LIMIT                                  (STD_OFF)

#ifdef PMIC_MPQ4232_USED
extern const PMIC_ConfigType PMIC_MPQ4232_Config;
#endif

#ifdef __cplusplus
}
#endif

#endif