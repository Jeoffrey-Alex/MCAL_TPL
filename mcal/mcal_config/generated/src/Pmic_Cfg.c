/**
*   @file    CDD_PMIC_Cfg.c
*   @version 1.0.0
*
*   @details Post build structure configurations for the driver initialization.
*
*   @addtogroup PMIC
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : PMIC
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/
#ifdef __cplusplus
extern "C"{
#endif

#include "Pmic_Cfg.h"
#include "I2C_Cfg.h"

#define PMIC_START_SEC_CONFIG_DATA_UNSPECIFIED
    /**
    * @violates @ref Mcu_PBcfg_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
    * @violates @ref Mcu_PBcfg_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor
    * statements and comments before '#include'
    */
#include "PMIC_MemMap.h"

#ifdef PMIC_MPQ4232_USED
const PMIC_ConfigType PMIC_MPQ4232_Config =
{
    .u8I2C_Channel = AXERA_I2C_2,
    .u8SlaveAddr = PMIC_MPQ4232_I2C_SLAVE_ADDR,
    .default_vout_mv = 12000, /*mV, resolution is 10mV*/
};
#endif

#define PMIC_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    /**
    * @violates @ref Mcu_PBcfg_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
    * @violates @ref Mcu_PBcfg_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor
    * statements and comments before '#include'
    */
#include "PMIC_MemMap.h"

#ifdef __cplusplus
}
#endif