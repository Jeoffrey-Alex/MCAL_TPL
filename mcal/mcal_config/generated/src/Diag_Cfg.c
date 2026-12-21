/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Diag
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/**
*   @file
*   @implements Diag_Cfg.c_Artifact
*   @addtogroup DIAG_DRIVER_CONFIGURATION Diag Driver Configuration
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Diag_Cfg.h"
#if DIAG_DEBUG == STD_ON
#ifndef PRODUCT_AUTOSAR
#include "printf.h"
#endif
#endif

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define DIAG_PBCFG_VENDOR_ID_C                     212
#define DIAG_PBCFG_AR_RELEASE_MAJOR_VERSION_C      4
#define DIAG_PBCFG_AR_RELEASE_MINOR_VERSION_C      4
#define DIAG_PBCFG_AR_RELEASE_REVISION_VERSION_C   0
#define DIAG_PBCFG_SW_MAJOR_VERSION_C              1
#define DIAG_PBCFG_SW_MINOR_VERSION_C              0
#define DIAG_PBCFG_SW_PATCH_VERSION_C              0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

#define DIAG_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref DIAG_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref DIAG_CFG_REF_2 Repeated include file MemMap.h
*/
#include "Diag_MemMap.h"

// BEGIN MODULE ARRAY
/* Domain: 16, Module: 0 (diag_framework) */
static Diag_ErrorMgtType Diag_diag_frameworkDomain16Module0ErrorArray[] = {
        /* Error: diag_core_bit_flip
         * 概述: 位翻转故障
         * 描述: error flag 出现 bit 翻转
         */
        {
            .Handle = {
                .pName = "diag_core_bit_flip",
                .u16ErrorId = DIAG_EID_DIAG_CORE_BIT_FLIP,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 20,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 20,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 5,
                .u16ResumeDebounceTimes = 5,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: diag_server_heartbeat
         * 概述: 心跳故障
         * 描述: 与 main diag core 心跳监控失败
         */
        {
            .Handle = {
                .pName = "diag_server_heartbeat",
                .u16ErrorId = DIAG_EID_DIAG_SERVER_HEARTBEAT,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 20,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 20,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: cycle_schedule
         * 概述: 周期调度故障
         * 描述: 模块的 STL 回调没有按时调用
         */
        {
            .Handle = {
                .pName = "cycle_schedule",
                .u16ErrorId = DIAG_EID_CYCLE_SCHEDULE,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 2,
                .u16ResumeDebounceTimes = 2,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: error_timeout
         * 概述: 故障处理超时故障
         * 描述: 模块发送的故障没有在规定时间内被内核层和应用层框架处理完成
         */
        {
            .Handle = {
                .pName = "error_timeout",
                .u16ErrorId = DIAG_EID_ERROR_TIMEOUT,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 20,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 20,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 2,
                .u16ResumeDebounceTimes = 2,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: error_e2e
         * 概述: E2E故障
         * 描述: 接收到的消息序列号或CRC错误
         */
        {
            .Handle = {
                .pName = "error_e2e",
                .u16ErrorId = DIAG_EID_ERROR_E2E,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 20,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 20,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 2,
                .u16ResumeDebounceTimes = 2,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 1 (GPIO1) */
static Diag_ErrorMgtType Diag_GPIO1Domain16Module1ErrorArray[] = {
        /* Error: DIO_PORT1_REG_READBACK_ERROR
         * 概述: 寄存器写入回读错误
         * 描述: Dio模块Port 1相关寄存器读取值与写入连续3次值不一致
         */
        {
            .Handle = {
                .pName = "DIO_PORT1_REG_READBACK_ERROR",
                .u16ErrorId = DIAG_EID_DIO_PORT1_REG_READBACK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: DIO_PORT1_REG_READBACK_ODDS
         * 概述: 寄存器写入回读错误
         * 描述: Dio模块Port 1相关寄存器读取值与写入不一致
         */
        {
            .Handle = {
                .pName = "DIO_PORT1_REG_READBACK_ODDS",
                .u16ErrorId = DIAG_EID_DIO_PORT1_REG_READBACK_ODDS,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 0,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 2 (PWM1) */
static Diag_ErrorMgtType Diag_PWM1Domain16Module2ErrorArray[] = {
        /* Error: PWM_1_LOOPBACKCHECK_ERROR
         * 概述: PWM_1回环检查错误
         * 描述: PWM_1硬件回环检查错误
         */
        {
            .Handle = {
                .pName = "PWM_1_LOOPBACKCHECK_ERROR",
                .u16ErrorId = DIAG_EID_PWM_1_LOOPBACKCHECK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: PWM1_WRITE_RBACK_CHECK_ODDS_ERROR
         * 概述: PWM1寄存器写入回读偶发错误
         * 描述: PWM1寄存器写入回读偶发错误，读取值与写入值不一致,尝试重写后读写一致，并且重试次数小于3次
         */
        {
            .Handle = {
                .pName = "PWM1_WRITE_RBACK_CHECK_ODDS_ERROR",
                .u16ErrorId = DIAG_EID_PWM1_WRITE_RBACK_CHECK_ODDS_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 0,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: PWM1_WRITE_RBACK_CHECK_ERROR
         * 概述: PWM1寄存器写入回读持续错误
         * 描述: PWM1寄存器写入回读连续错误3次
         */
        {
            .Handle = {
                .pName = "PWM1_WRITE_RBACK_CHECK_ERROR",
                .u16ErrorId = DIAG_EID_PWM1_WRITE_RBACK_CHECK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: PWM1_REG_CYCLECHECK_ERROR
         * 概述: PWM1寄存器周期回读检测错误
         * 描述: PWM1寄存器周期回读检测错误
         */
        {
            .Handle = {
                .pName = "PWM1_REG_CYCLECHECK_ERROR",
                .u16ErrorId = DIAG_EID_PWM1_REG_CYCLECHECK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 3 (PWM2) */
static Diag_ErrorMgtType Diag_PWM2Domain16Module3ErrorArray[] = {
        /* Error: PWM_2_LOOPBACKCHECK_ERROR
         * 概述: PWM_2回环检查错误
         * 描述: PWM_2硬件回环检查错误
         */
        {
            .Handle = {
                .pName = "PWM_2_LOOPBACKCHECK_ERROR",
                .u16ErrorId = DIAG_EID_PWM_2_LOOPBACKCHECK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: PWM2_WRITE_RBACK_CHECK_ODDS_ERROR
         * 概述: PWM2寄存器写入回读偶发错误
         * 描述: PWM2寄存器写入回读偶发错误，读取值与写入值不一致,尝试重写后读写一致，并且重试次数小于3次
         */
        {
            .Handle = {
                .pName = "PWM2_WRITE_RBACK_CHECK_ODDS_ERROR",
                .u16ErrorId = DIAG_EID_PWM2_WRITE_RBACK_CHECK_ODDS_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 0,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: PWM2_WRITE_RBACK_CHECK_ERROR
         * 概述: PWM2寄存器写入回读持续错误
         * 描述: PWM2寄存器写入回读连续错误3次
         */
        {
            .Handle = {
                .pName = "PWM2_WRITE_RBACK_CHECK_ERROR",
                .u16ErrorId = DIAG_EID_PWM2_WRITE_RBACK_CHECK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: PWM2_REG_CYCLECHECK_ERROR
         * 概述: PWM2寄存器周期回读检测错误
         * 描述: PWM2寄存器周期回读检测错误
         */
        {
            .Handle = {
                .pName = "PWM2_REG_CYCLECHECK_ERROR",
                .u16ErrorId = DIAG_EID_PWM2_REG_CYCLECHECK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 4 (PMU) */
static Diag_ErrorMgtType Diag_PMUDomain16Module4ErrorArray[] = {
        /* Error: PMU_WRITE_RBACK_CHECK_ERROR
         * 概述: PMU周期回读错误
         * 描述: PMU周期回读错误
         */
        {
            .Handle = {
                .pName = "PMU_WRITE_RBACK_CHECK_ERROR",
                .u16ErrorId = DIAG_EID_PMU_WRITE_RBACK_CHECK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: PMU_MAIN_POWER_OFF
         * 概述: 主域电源异常
         * 描述: 主域的电源状态掉电
         */
        {
            .Handle = {
                .pName = "PMU_MAIN_POWER_OFF",
                .u16ErrorId = DIAG_EID_PMU_MAIN_POWER_OFF,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 5 (ADC) */
static Diag_ErrorMgtType Diag_ADCDomain16Module5ErrorArray[] = {
        /* Error: ADC_WRITE_RBACK_CHECK_ERROR
         * 概述: ADC寄存器写回读错误
         * 描述: ADC模块相关寄存器写入值与读取值不一致
         */
        {
            .Handle = {
                .pName = "ADC_WRITE_RBACK_CHECK_ERROR",
                .u16ErrorId = DIAG_EID_ADC_WRITE_RBACK_CHECK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: ADC_WRITE_RBACK_CHECK_ODDS_ERROR
         * 概述: ADC寄存器写回读偶发性错误
         * 描述: ADC模块相关寄存器写入值与读取值不一致，重新写入后一致
         */
        {
            .Handle = {
                .pName = "ADC_WRITE_RBACK_CHECK_ODDS_ERROR",
                .u16ErrorId = DIAG_EID_ADC_WRITE_RBACK_CHECK_ODDS_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 0,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: ADC_PERIOD_RBACK_CHECK_ERROR
         * 概述: ADC寄存器周期性回读错误
         * 描述: ADC模块相关关键寄存器周期读取与预期不符
         */
        {
            .Handle = {
                .pName = "ADC_PERIOD_RBACK_CHECK_ERROR",
                .u16ErrorId = DIAG_EID_ADC_PERIOD_RBACK_CHECK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: ADC_VOLTAGE_MONITOR_ERROR
         * 概述: ADC电压监控错误
         * 描述: ADC模块四路内部电压值与预期不符
         */
        {
            .Handle = {
                .pName = "ADC_VOLTAGE_MONITOR_ERROR",
                .u16ErrorId = DIAG_EID_ADC_VOLTAGE_MONITOR_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: ADC_OVER_TEMP_MONITOR_ERROR
         * 概述: ADC超温监控错误
         * 描述: ADC模块两路内部温度值超过配置的超温阈值
         */
        {
            .Handle = {
                .pName = "ADC_OVER_TEMP_MONITOR_ERROR",
                .u16ErrorId = DIAG_EID_ADC_OVER_TEMP_MONITOR_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: ADC_THM_RANGE_CHECK_ERROR
         * 概述: ADC温度值合理范围错误
         * 描述: ADC模块两路内部温度值不在温度量程范围内
         */
        {
            .Handle = {
                .pName = "ADC_THM_RANGE_CHECK_ERROR",
                .u16ErrorId = DIAG_EID_ADC_THM_RANGE_CHECK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: ADC_THM_REDUNDANCE_ERROR
         * 概述: ADC温度值冗余值错误
         * 描述: ADC模块两路内部温度值的差值绝对值在冗余值范围内
         */
        {
            .Handle = {
                .pName = "ADC_THM_REDUNDANCE_ERROR",
                .u16ErrorId = DIAG_EID_ADC_THM_REDUNDANCE_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 6 (QSPI) */
static Diag_ErrorMgtType Diag_QSPIDomain16Module6ErrorArray[] = {
        /* Error: QSPI_TXFIFO_ECC_CORRECTABLE
         * 概述: 可恢复ECC校验出错
         * 描述: safety域qspi模块tx fifo可恢复ecc错误
         */
        {
            .Handle = {
                .pName = "QSPI_TXFIFO_ECC_CORRECTABLE",
                .u16ErrorId = DIAG_EID_QSPI_TXFIFO_ECC_CORRECTABLE,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: QSPI_TXFIFO_ECC_CHECK
         * 概述: 不可恢复ECC校验出错
         * 描述: safety域qspi模块tx fifo不可恢复ecc错误
         */
        {
            .Handle = {
                .pName = "QSPI_TXFIFO_ECC_CHECK",
                .u16ErrorId = DIAG_EID_QSPI_TXFIFO_ECC_CHECK,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: QSPI_RXFIFO_ECC_CORRECTABLE
         * 概述: 可恢复ECC校验出错
         * 描述: safety域qspi模块rx fifo可恢复ecc错误
         */
        {
            .Handle = {
                .pName = "QSPI_RXFIFO_ECC_CORRECTABLE",
                .u16ErrorId = DIAG_EID_QSPI_RXFIFO_ECC_CORRECTABLE,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: QSPI_RXFIFO_ECC_CHECK
         * 概述: 不可恢复ECC校验出错
         * 描述: safety域qspi模块rx fifo不可恢复ecc错误
         */
        {
            .Handle = {
                .pName = "QSPI_RXFIFO_ECC_CHECK",
                .u16ErrorId = DIAG_EID_QSPI_RXFIFO_ECC_CHECK,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 7 (DMAPER) */
static Diag_ErrorMgtType Diag_DMAPERDomain16Module7ErrorArray[] = {
        /* Error: DMAPER_REG_CYCLECHECK_ERROR
         * 概述: 寄存器周期回读检测错误
         * 描述: safety sys DMAPER模块相关关键寄存器周期读取与预期不符
         */
        {
            .Handle = {
                .pName = "DMAPER_REG_CYCLECHECK_ERROR",
                .u16ErrorId = DIAG_EID_DMAPER_REG_CYCLECHECK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: DMAPER_REG_READBACK_ERROR
         * 概述: 寄存器写入回读错误
         * 描述: safety sys DMAPER模块相关寄存器读取值与写入值不一致
         */
        {
            .Handle = {
                .pName = "DMAPER_REG_READBACK_ERROR",
                .u16ErrorId = DIAG_EID_DMAPER_REG_READBACK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: DMAPER_REG_READBACK_ODDS
         * 概述: 寄存器写入回读偶发性错误
         * 描述: safety sys DMAPER模块相关寄存器读取值与写入值不一致，重新写入后一致
         */
        {
            .Handle = {
                .pName = "DMAPER_REG_READBACK_ODDS",
                .u16ErrorId = DIAG_EID_DMAPER_REG_READBACK_ODDS,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 0,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: DMAPER_HSK_TIMEOUT_ERROR
         * 概述: 外设硬件握手超时错误
         * 描述: 外设硬件握手超时错误
         */
        {
            .Handle = {
                .pName = "DMAPER_HSK_TIMEOUT_ERROR",
                .u16ErrorId = DIAG_EID_DMAPER_HSK_TIMEOUT_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: DMAPER_RD_TIMEOUT_ERROR
         * 概述: 读数据超时错误
         * 描述: 读数据超时错误
         */
        {
            .Handle = {
                .pName = "DMAPER_RD_TIMEOUT_ERROR",
                .u16ErrorId = DIAG_EID_DMAPER_RD_TIMEOUT_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: DMAPER_LLI_RD_RESP_ERROR
         * 概述: LLI读取错误
         * 描述: LLI读取错误
         */
        {
            .Handle = {
                .pName = "DMAPER_LLI_RD_RESP_ERROR",
                .u16ErrorId = DIAG_EID_DMAPER_LLI_RD_RESP_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: DMAPER_SRC_RD_RESP_ERROR
         * 概述: SRC数据读取错误
         * 描述: SRC数据读取错误
         */
        {
            .Handle = {
                .pName = "DMAPER_SRC_RD_RESP_ERROR",
                .u16ErrorId = DIAG_EID_DMAPER_SRC_RD_RESP_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: DMAPER_DST_WR_RESP_ERROR
         * 概述: DST数据写入错误
         * 描述: DST数据写入错误
         */
        {
            .Handle = {
                .pName = "DMAPER_DST_WR_RESP_ERROR",
                .u16ErrorId = DIAG_EID_DMAPER_DST_WR_RESP_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: DMAPER_LLI_ILLEGAL_CHANGE_ERROR
         * 概述: LLI非法修改
         * 描述: DMA内部硬件出问题，LLI在DMA搬运过程中被非法修改
         */
        {
            .Handle = {
                .pName = "DMAPER_LLI_ILLEGAL_CHANGE_ERROR",
                .u16ErrorId = DIAG_EID_DMAPER_LLI_ILLEGAL_CHANGE_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: DMAPER_WR_TO_RO_REG_ERROR
         * 概述: 只读寄存器非法写入
         * 描述: 只读寄存器非法写入
         */
        {
            .Handle = {
                .pName = "DMAPER_WR_TO_RO_REG_ERROR",
                .u16ErrorId = DIAG_EID_DMAPER_WR_TO_RO_REG_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: DMAPER_REG_ILLEGAL_RW_ERROR
         * 概述: 寄存器非法访问
         * 描述: 非法读写不存在的寄存器
         */
        {
            .Handle = {
                .pName = "DMAPER_REG_ILLEGAL_RW_ERROR",
                .u16ErrorId = DIAG_EID_DMAPER_REG_ILLEGAL_RW_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: DMAPER_LOCKSTEP_ERROR
         * 概述: lockstep比较出错
         * 描述: DMA lockstep比较出错（仅 saftety_sys DMA有效）
         */
        {
            .Handle = {
                .pName = "DMAPER_LOCKSTEP_ERROR",
                .u16ErrorId = DIAG_EID_DMAPER_LOCKSTEP_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: DMAPER_CORRECTABLE_ECC_ERROR
         * 概述: 发生可纠错ECC错误
         * 描述: 发生可纠错ECC错误
         */
        {
            .Handle = {
                .pName = "DMAPER_CORRECTABLE_ECC_ERROR",
                .u16ErrorId = DIAG_EID_DMAPER_CORRECTABLE_ECC_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: DMAPER_UNCORRECTABLE_ECC_ERROR
         * 概述: 发生不可纠错ECC错误
         * 描述: 发生不可纠错ECC错误
         */
        {
            .Handle = {
                .pName = "DMAPER_UNCORRECTABLE_ECC_ERROR",
                .u16ErrorId = DIAG_EID_DMAPER_UNCORRECTABLE_ECC_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: DMAPER_STARTUP_CHECK_ERROR
         * 概述: 启动自检出错
         * 描述: DMA 启动自检出错
         */
        {
            .Handle = {
                .pName = "DMAPER_STARTUP_CHECK_ERROR",
                .u16ErrorId = DIAG_EID_DMAPER_STARTUP_CHECK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 8 (CRC1) */
static Diag_ErrorMgtType Diag_CRC1Domain16Module8ErrorArray[] = {
        /* Error: CRC_REG_CYCLECHECK
         * 概述: 寄存器周期回读检测错误
         * 描述: CRC模块相关关键寄存器周期读取与预期不符
         */
        {
            .Handle = {
                .pName = "CRC_REG_CYCLECHECK",
                .u16ErrorId = DIAG_EID_CRC_REG_CYCLECHECK,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: CRC_REG_READBACK_ERROR
         * 概述: 寄存器写入回读错误
         * 描述: CRC模块相关寄存器读取值与写入值不一致
         */
        {
            .Handle = {
                .pName = "CRC_REG_READBACK_ERROR",
                .u16ErrorId = DIAG_EID_CRC_REG_READBACK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: CRC_REG_READBACK_ODDS
         * 概述: 寄存器写入回读偶发性错误
         * 描述: CRC模块相关寄存器读取值与写入值不一致，重新写入后一致
         */
        {
            .Handle = {
                .pName = "CRC_REG_READBACK_ODDS",
                .u16ErrorId = DIAG_EID_CRC_REG_READBACK_ODDS,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 0,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: CRC_FUNC_CHECK
         * 概述: 功能检查错误
         * 描述: CRC模块功能检查错误
         */
        {
            .Handle = {
                .pName = "CRC_FUNC_CHECK",
                .u16ErrorId = DIAG_EID_CRC_FUNC_CHECK,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 9 (ECM_SAFETY) */
static Diag_ErrorMgtType Diag_ECM_SAFETYDomain16Module9ErrorArray[] = {
        /* Error: ECM_SAFETY_REG_CYCLECHECK
         * 概述: 寄存器周期回读检测错误
         * 描述: ECM相关关键寄存器周期读取与预期不符
         */
        {
            .Handle = {
                .pName = "ECM_SAFETY_REG_CYCLECHECK",
                .u16ErrorId = DIAG_EID_ECM_SAFETY_REG_CYCLECHECK,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: ECM_SAFETY_REG_READBACK_ERROR
         * 概述: 寄存器写入回读错误
         * 描述: ECM相关寄存器读取值与写入值不一致
         */
        {
            .Handle = {
                .pName = "ECM_SAFETY_REG_READBACK_ERROR",
                .u16ErrorId = DIAG_EID_ECM_SAFETY_REG_READBACK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: ECM_SAFETY_REG_READBACK_ODDS
         * 概述: 寄存器写入回读偶发性错误
         * 描述: ECM相关寄存器读取值与写入值不一致，重新写入后一致
         */
        {
            .Handle = {
                .pName = "ECM_SAFETY_REG_READBACK_ODDS",
                .u16ErrorId = DIAG_EID_ECM_SAFETY_REG_READBACK_ODDS,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 0,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 10 (FCU_SAFETY) */
static Diag_ErrorMgtType Diag_FCU_SAFETYDomain16Module10ErrorArray[] = {
        /* Error: FCU_REG_CYCLECHECK
         * 概述: 寄存器周期回读检测错误
         * 描述: FCU相关关键寄存器周期读取与预期不符
         */
        {
            .Handle = {
                .pName = "FCU_REG_CYCLECHECK",
                .u16ErrorId = DIAG_EID_FCU_REG_CYCLECHECK,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: FCU_REG_READBACK_ERROR
         * 概述: 寄存器写入回读错误
         * 描述: FCU相关寄存器读取值与写入值不一致
         */
        {
            .Handle = {
                .pName = "FCU_REG_READBACK_ERROR",
                .u16ErrorId = DIAG_EID_FCU_REG_READBACK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: FCU_REG_READBACK_ODDS
         * 概述: 寄存器写入回读偶发性错误
         * 描述: FCU相关寄存器读取值与写入值不一致，重新写入后一致
         */
        {
            .Handle = {
                .pName = "FCU_REG_READBACK_ODDS",
                .u16ErrorId = DIAG_EID_FCU_REG_READBACK_ODDS,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 0,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: FCU_HANDLER_TIMEOUT
         * 概述: FCU处理超时
         * 描述: FCU回调函数未在规定时间内处理完成
         */
        {
            .Handle = {
                .pName = "FCU_HANDLER_TIMEOUT",
                .u16ErrorId = DIAG_EID_FCU_HANDLER_TIMEOUT,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: FCU_REG_CORRECT_ECC
         * 概述: FCU 寄存器可纠错ECC
         * 描述: FCU 发生寄存器可纠错ECC
         */
        {
            .Handle = {
                .pName = "FCU_REG_CORRECT_ECC",
                .u16ErrorId = DIAG_EID_FCU_REG_CORRECT_ECC,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: FCU_REG_UNCORRECT_ECC
         * 概述: FCU 寄存器不可纠错ECC
         * 描述: FCU 发生寄存器不可纠错ECC
         */
        {
            .Handle = {
                .pName = "FCU_REG_UNCORRECT_ECC",
                .u16ErrorId = DIAG_EID_FCU_REG_UNCORRECT_ECC,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: FCU_CONFIG_TIMEOUT
         * 概述: FCU配置超时
         * 描述: FCU配置超时
         */
        {
            .Handle = {
                .pName = "FCU_CONFIG_TIMEOUT",
                .u16ErrorId = DIAG_EID_FCU_CONFIG_TIMEOUT,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: Main_CPU_FAULT
         * 概述: 主域 CPU fault
         * 描述: 主域 CPU fault
         */
        {
            .Handle = {
                .pName = "Main_CPU_FAULT",
                .u16ErrorId = DIAG_EID_MAIN_CPU_FAULT,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: Main_CPU_ERROR
         * 概述: 主域 CPU error
         * 描述: 主域 CPU error
         */
        {
            .Handle = {
                .pName = "Main_CPU_ERROR",
                .u16ErrorId = DIAG_EID_MAIN_CPU_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: Main_PLL_ERROR
         * 概述: 主域PLL错误
         * 描述: 主域PLL出现失锁
         */
        {
            .Handle = {
                .pName = "Main_PLL_ERROR",
                .u16ErrorId = DIAG_EID_MAIN_PLL_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 11 (SAFETY_CPU) */
static Diag_ErrorMgtType Diag_SAFETY_CPUDomain16Module11ErrorArray[] = {
        /* Error: SAFETY_GIC_RBACK_ERROR
         * 概述: 寄存器周期回读检测错误
         * 描述: Safety GIC模块关键寄存器周期读取与预期不符
         */
        {
            .Handle = {
                .pName = "SAFETY_GIC_RBACK_ERROR",
                .u16ErrorId = DIAG_EID_SAFETY_GIC_RBACK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: SAFETY_GIC_INT_MISSING_ERROR
         * 概述: 中断功能错误
         * 描述: Safety GIC中断功能测试错误
         */
        {
            .Handle = {
                .pName = "SAFETY_GIC_INT_MISSING_ERROR",
                .u16ErrorId = DIAG_EID_SAFETY_GIC_INT_MISSING_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: SAFETY_CORE_INSTRAUCT_ERROR
         * 概述: Core指令集错误
         * 描述: Safety Core执行指令集测试发生错误
         */
        {
            .Handle = {
                .pName = "SAFETY_CORE_INSTRAUCT_ERROR",
                .u16ErrorId = DIAG_EID_SAFETY_CORE_INSTRAUCT_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: SAFETY_LOCKSTEP_ERROR
         * 概述: lockstep comapre错误
         * 描述: Lockstep下core comapre检测到发生错误
         */
        {
            .Handle = {
                .pName = "SAFETY_LOCKSTEP_ERROR",
                .u16ErrorId = DIAG_EID_SAFETY_LOCKSTEP_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: SAFETY_GIC_COMPARE_ERROR
         * 概述: GIC redundancy错误
         * 描述: Lockstep下gic redundancy检测到发生错误
         */
        {
            .Handle = {
                .pName = "SAFETY_GIC_COMPARE_ERROR",
                .u16ErrorId = DIAG_EID_SAFETY_GIC_COMPARE_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: SAFETY_OCM_CORRECT_ECC
         * 概述: OCM发生可纠错ECC错误
         * 描述: SafetySys内部OCM发生可纠错ECC错误
         */
        {
            .Handle = {
                .pName = "SAFETY_OCM_CORRECT_ECC",
                .u16ErrorId = DIAG_EID_SAFETY_OCM_CORRECT_ECC,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: SAFETY_OCM_UNCORRECT_ECC
         * 概述: OCM发生不可纠错ECC错误
         * 描述: SafetySys内部OCM发生不可纠错ECC错误
         */
        {
            .Handle = {
                .pName = "SAFETY_OCM_UNCORRECT_ECC",
                .u16ErrorId = DIAG_EID_SAFETY_OCM_UNCORRECT_ECC,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: SAFETY_IRAM_CORRECT_ECC
         * 概述: IRAM发生可纠错ECC错误
         * 描述: SafetySys内部IRAM发生可纠错ECC错误
         */
        {
            .Handle = {
                .pName = "SAFETY_IRAM_CORRECT_ECC",
                .u16ErrorId = DIAG_EID_SAFETY_IRAM_CORRECT_ECC,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: SAFETY_IRAM_UNCORRECT_ECC
         * 概述: IRAM发生不可纠错ECC错误
         * 描述: SafetySys内部IRAM发生不可纠错ECC错误
         */
        {
            .Handle = {
                .pName = "SAFETY_IRAM_UNCORRECT_ECC",
                .u16ErrorId = DIAG_EID_SAFETY_IRAM_UNCORRECT_ECC,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: SAFETY_CORE_FAULT_ERROR
         * 概述: SafetyCore内部发生TCM/Cache ECC错误
         * 描述: SafetyCore内部发生TCM ECC错误或Cache ECC错误
         */
        {
            .Handle = {
                .pName = "SAFETY_CORE_FAULT_ERROR",
                .u16ErrorId = DIAG_EID_SAFETY_CORE_FAULT_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 12 (SAFETY_BUS) */
static Diag_ErrorMgtType Diag_SAFETY_BUSDomain16Module12ErrorArray[] = {
        /* Error: SAFETY_BUS_SCIC_OUT_M10_ERROR
         * 概述: SCIC出口ISO_M检测到BUS错误
         * 描述: SCIC出口总线上通过ISO_M10检测到可恢复的BUS错误
         */
        {
            .Handle = {
                .pName = "SAFETY_BUS_SCIC_OUT_M10_ERROR",
                .u16ErrorId = DIAG_EID_SAFETY_BUS_SCIC_OUT_M10_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: SAFETY_BUS_SCIC_OUT_S1_ERROR
         * 概述: SCIC出口ISO_S检测到BUS错误
         * 描述: SCIC出口总线上通过ISO_S1检测到可恢复的BUS错误
         */
        {
            .Handle = {
                .pName = "SAFETY_BUS_SCIC_OUT_S1_ERROR",
                .u16ErrorId = DIAG_EID_SAFETY_BUS_SCIC_OUT_S1_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: SAFETY_BUS_SCIC_IN_M9_ERROR
         * 概述: SCIC入口ISO_M检测到BUS错误
         * 描述: SCIC入口总线上通过ISO_M9检测到可恢复的BUS错误
         */
        {
            .Handle = {
                .pName = "SAFETY_BUS_SCIC_IN_M9_ERROR",
                .u16ErrorId = DIAG_EID_SAFETY_BUS_SCIC_IN_M9_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: SAFETY_BUS_SCIC_IN_S0_ERROR
         * 概述: SCIC入口ISO_S检测到BUS错误
         * 描述: SCIC入口总线上通过ISO_S0检测到可恢复的BUS错误
         */
        {
            .Handle = {
                .pName = "SAFETY_BUS_SCIC_IN_S0_ERROR",
                .u16ErrorId = DIAG_EID_SAFETY_BUS_SCIC_IN_S0_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: SAFETY_BUS_CE_M7_ERROR
         * 概述: CE下ISO_M检测到BUS错误
         * 描述: SafetySys内部CE下总线通过ISO_M7检测到可恢复的BUS错误
         */
        {
            .Handle = {
                .pName = "SAFETY_BUS_CE_M7_ERROR",
                .u16ErrorId = DIAG_EID_SAFETY_BUS_CE_M7_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: SAFETY_BUS_CORRECT_ECC_ERROR
         * 概述: 检测到SafetyBus可纠错ECC错误
         * 描述: SafetySys内部BUS上检测到可纠错ECC错误
         */
        {
            .Handle = {
                .pName = "SAFETY_BUS_CORRECT_ECC_ERROR",
                .u16ErrorId = DIAG_EID_SAFETY_BUS_CORRECT_ECC_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: SAFETY_BUS_UNCORRECT_ECC_ERROR
         * 概述: 检测到SafetyBus不可纠错ECC错误
         * 描述: SafetySys内部BUS上检测到不可纠错ECC错误
         */
        {
            .Handle = {
                .pName = "SAFETY_BUS_UNCORRECT_ECC_ERROR",
                .u16ErrorId = DIAG_EID_SAFETY_BUS_UNCORRECT_ECC_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: SAFETY_BUS_RESERVE_ACCESS_ERROR
         * 概述: SafetyBus上检测到预留地址访问错误
         * 描述: SafetyBus上检测到非法预留地址读写访问错误
         */
        {
            .Handle = {
                .pName = "SAFETY_BUS_RESERVE_ACCESS_ERROR",
                .u16ErrorId = DIAG_EID_SAFETY_BUS_RESERVE_ACCESS_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 13 (AXDMA) */
static Diag_ErrorMgtType Diag_AXDMADomain16Module13ErrorArray[] = {
        /* Error: AXDMA_REG_CYCLECHECK_ERROR
         * 概述: 寄存器周期回读检测错误
         * 描述: safety_sys AXDMA模块相关关键寄存器周期读取与预期不符
         */
        {
            .Handle = {
                .pName = "AXDMA_REG_CYCLECHECK_ERROR",
                .u16ErrorId = DIAG_EID_AXDMA_REG_CYCLECHECK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: AXDMA_REG_READBACK_ERROR
         * 概述: 寄存器写入回读错误
         * 描述: safety_sys AXDMA模块相关寄存器读取值与写入值不一致
         */
        {
            .Handle = {
                .pName = "AXDMA_REG_READBACK_ERROR",
                .u16ErrorId = DIAG_EID_AXDMA_REG_READBACK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: AXDMA_REG_READBACK_ODDS
         * 概述: 寄存器写入回读偶发性错误
         * 描述: safety_sys AXDMA模块相关寄存器读取值与写入值不一致，重新写入后一致
         */
        {
            .Handle = {
                .pName = "AXDMA_REG_READBACK_ODDS",
                .u16ErrorId = DIAG_EID_AXDMA_REG_READBACK_ODDS,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 0,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: AXDMA_STARTUP_CHECK_ERROR
         * 概述: 启动自检出错
         * 描述: safety_sys AXDMA启动自检出错
         */
        {
            .Handle = {
                .pName = "AXDMA_STARTUP_CHECK_ERROR",
                .u16ErrorId = DIAG_EID_AXDMA_STARTUP_CHECK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: AXDMA_SRC_RD_ERROR
         * 概述: SRC数据读取错误
         * 描述: SRC数据读取错误
         */
        {
            .Handle = {
                .pName = "AXDMA_SRC_RD_ERROR",
                .u16ErrorId = DIAG_EID_AXDMA_SRC_RD_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: AXDMA_DST_WR_ERROR
         * 概述: DST数据写入错误
         * 描述: DST数据写入错误
         */
        {
            .Handle = {
                .pName = "AXDMA_DST_WR_ERROR",
                .u16ErrorId = DIAG_EID_AXDMA_DST_WR_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: AXDMA_LLI_ILLEGAL_CHANGE_ERROR
         * 概述: LLI非法修改
         * 描述: DMA内部硬件出问题，LLI在DMA搬运过程中被非法修改
         */
        {
            .Handle = {
                .pName = "AXDMA_LLI_ILLEGAL_CHANGE_ERROR",
                .u16ErrorId = DIAG_EID_AXDMA_LLI_ILLEGAL_CHANGE_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: AXDMA_WR_TO_RO_REG_ERROR
         * 概述: 只读寄存器非法写入
         * 描述: 只读寄存器非法写入
         */
        {
            .Handle = {
                .pName = "AXDMA_WR_TO_RO_REG_ERROR",
                .u16ErrorId = DIAG_EID_AXDMA_WR_TO_RO_REG_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: AXDMA_REG_ILLEGAL_RW_ERROR
         * 概述: 寄存器非法访问
         * 描述: 非法读写不存在的寄存器
         */
        {
            .Handle = {
                .pName = "AXDMA_REG_ILLEGAL_RW_ERROR",
                .u16ErrorId = DIAG_EID_AXDMA_REG_ILLEGAL_RW_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: AXDMA_LOCKSTEP_ERROR
         * 概述: lockstep比较出错
         * 描述: DMA lockstep比较出错（仅 saftety_sys DMA有效）
         */
        {
            .Handle = {
                .pName = "AXDMA_LOCKSTEP_ERROR",
                .u16ErrorId = DIAG_EID_AXDMA_LOCKSTEP_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: AXDMA_CORRECTABLE_ECC_ERROR
         * 概述: 发生可纠错ECC错误
         * 描述: 发生可纠错ECC错误
         */
        {
            .Handle = {
                .pName = "AXDMA_CORRECTABLE_ECC_ERROR",
                .u16ErrorId = DIAG_EID_AXDMA_CORRECTABLE_ECC_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: AXDMA_UNCORRECTABLE_ECC_ERROR
         * 概述: 发生不可纠错ECC错误
         * 描述: 发生不可纠错ECC错误
         */
        {
            .Handle = {
                .pName = "AXDMA_UNCORRECTABLE_ECC_ERROR",
                .u16ErrorId = DIAG_EID_AXDMA_UNCORRECTABLE_ECC_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 14 (HWSPINLOCK) */
static Diag_ErrorMgtType Diag_HWSPINLOCKDomain16Module14ErrorArray[] = {
        /* Error: HWSPINLOCK_LOCK_ERROR
         * 概述: hwspinlock加解锁失败
         * 描述: hwspinlock锁获取锁失败
         */
        {
            .Handle = {
                .pName = "HWSPINLOCK_LOCK_ERROR",
                .u16ErrorId = DIAG_EID_HWSPINLOCK_LOCK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 15 (EFUSE) */
static Diag_ErrorMgtType Diag_EFUSEDomain16Module15ErrorArray[] = {
        /* Error: EFUSE_DUALBIT_CHECK_ERROR
         * 概述: bondoption dualbit检查错误
         * 描述: eFuse的bondoption0和bondoption1高16bit会做比较判断，如果不同则产生错误
         */
        {
            .Handle = {
                .pName = "EFUSE_DUALBIT_CHECK_ERROR",
                .u16ErrorId = DIAG_EID_EFUSE_DUALBIT_CHECK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 16 (SAFETY_CLK_MONITOR) */
static Diag_ErrorMgtType Diag_SAFETY_CLK_MONITORDomain16Module16ErrorArray[] = {
        /* Error: CLKMNR_RATE_ERROR
         * 概述: 频率错误
         * 描述: clk monitor 发现被监控时钟超出上下门限
         */
        {
            .Handle = {
                .pName = "CLKMNR_RATE_ERROR",
                .u16ErrorId = DIAG_EID_CLKMNR_RATE_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 3,
                .u16ResumeDebounceTimes = 3,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 17 (GPIO2) */
static Diag_ErrorMgtType Diag_GPIO2Domain16Module17ErrorArray[] = {
        /* Error: DIO_PORT2_REG_READBACK_ERROR
         * 概述: 寄存器写入回读错误
         * 描述: Dio模块Port 2相关寄存器读取值与写入连续3次值不一致
         */
        {
            .Handle = {
                .pName = "DIO_PORT2_REG_READBACK_ERROR",
                .u16ErrorId = DIAG_EID_DIO_PORT2_REG_READBACK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: DIO_PORT2_REG_READBACK_ODDS
         * 概述: 寄存器写入回读错误
         * 描述: Dio模块Port 2相关寄存器读取值与写入不一致
         */
        {
            .Handle = {
                .pName = "DIO_PORT2_REG_READBACK_ODDS",
                .u16ErrorId = DIAG_EID_DIO_PORT2_REG_READBACK_ODDS,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 0,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};

/* Domain: 16, Module: 18 (GPIO3) */
static Diag_ErrorMgtType Diag_GPIO3Domain16Module18ErrorArray[] = {
        /* Error: DIO_PORT3_REG_READBACK_ERROR
         * 概述: 寄存器写入回读错误
         * 描述: Dio模块Port 3相关寄存器读取值与写入连续3次值不一致
         */
        {
            .Handle = {
                .pName = "DIO_PORT3_REG_READBACK_ERROR",
                .u16ErrorId = DIAG_EID_DIO_PORT3_REG_READBACK_ERROR,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 1,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
        /* Error: DIO_PORT3_REG_READBACK_ODDS
         * 概述: 寄存器写入回读错误
         * 描述: Dio模块Port 3相关寄存器读取值与写入不一致
         */
        {
            .Handle = {
                .pName = "DIO_PORT3_REG_READBACK_ODDS",
                .u16ErrorId = DIAG_EID_DIO_PORT3_REG_READBACK_ODDS,
                .HappenTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .ResumeTime = {
                    .u32MinSendMs = 0,
                    .u32MaxSendMs = 50,
                 },
                .u16Threshold = 3,
                .Prio = (Diag_ErrorPrioType)1,
                .u16HappenDebounceTimes = 0,
                .u16ResumeDebounceTimes = 0,
                .bEnable = 0,
                .u32HandleConfig = 15
            },
            .u32Number = 0,
            .u64LastTime = 0xe0000000U,
            .u32Pending = 0,
            .Status = (Diag_ErrorStatus)0,
            .pModuleMgt = NULL_PTR
        },
};
    Diag_ModuleMgtType Diag_ModuleMgtArray[] = {
        {
            .pName = "diag_framework",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_DIAG_FRAMEWORK,
            .u64LastTime = 0,
            .u32CycleJiffies = 20,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 5,
            .Error = Diag_diag_frameworkDomain16Module0ErrorArray
        },
        {
            .pName = "GPIO1",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_GPIO1,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 2,
            .Error = Diag_GPIO1Domain16Module1ErrorArray
        },
        {
            .pName = "PWM1",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_PWM1,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 4,
            .Error = Diag_PWM1Domain16Module2ErrorArray
        },
        {
            .pName = "PWM2",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_PWM2,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 4,
            .Error = Diag_PWM2Domain16Module3ErrorArray
        },
        {
            .pName = "PMU",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_PMU,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 2,
            .Error = Diag_PMUDomain16Module4ErrorArray
        },
        {
            .pName = "ADC",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_ADC,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 7,
            .Error = Diag_ADCDomain16Module5ErrorArray
        },
        {
            .pName = "QSPI",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_QSPI,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 4,
            .Error = Diag_QSPIDomain16Module6ErrorArray
        },
        {
            .pName = "DMAPER",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_DMAPER,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 15,
            .Error = Diag_DMAPERDomain16Module7ErrorArray
        },
        {
            .pName = "CRC1",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_CRC1,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 4,
            .Error = Diag_CRC1Domain16Module8ErrorArray
        },
        {
            .pName = "ECM_SAFETY",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_ECM_SAFETY,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 3,
            .Error = Diag_ECM_SAFETYDomain16Module9ErrorArray
        },
        {
            .pName = "FCU_SAFETY",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_FCU_SAFETY,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 10,
            .Error = Diag_FCU_SAFETYDomain16Module10ErrorArray
        },
        {
            .pName = "SAFETY_CPU",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_SAFETY_CPU,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 10,
            .Error = Diag_SAFETY_CPUDomain16Module11ErrorArray
        },
        {
            .pName = "SAFETY_BUS",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_SAFETY_BUS,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 8,
            .Error = Diag_SAFETY_BUSDomain16Module12ErrorArray
        },
        {
            .pName = "AXDMA",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_AXDMA,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 12,
            .Error = Diag_AXDMADomain16Module13ErrorArray
        },
        {
            .pName = "HWSPINLOCK",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_HWSPINLOCK,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 1,
            .Error = Diag_HWSPINLOCKDomain16Module14ErrorArray
        },
        {
            .pName = "EFUSE",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_EFUSE,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 1,
            .Error = Diag_EFUSEDomain16Module15ErrorArray
        },
        {
            .pName = "SAFETY_CLK_MONITOR",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_SAFETY_CLK_MONITOR,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 1,
            .Error = Diag_SAFETY_CLK_MONITORDomain16Module16ErrorArray
        },
        {
            .pName = "GPIO2",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_GPIO2,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 2,
            .Error = Diag_GPIO2Domain16Module17ErrorArray
        },
        {
            .pName = "GPIO3",
            .u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD,
            .u8ModuleId = DIAG_MID_GPIO3,
            .u64LastTime = 0,
            .u32CycleJiffies = 50,
            .u32CycleEnable = 1,
            .u32ErrorCnt = 2,
            .Error = Diag_GPIO3Domain16Module18ErrorArray
        },
    };
// END MODULE ARRAY

#define DIAG_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref DIAG_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref DIAG_CFG_REF_2 Repeated include file MemMap.h
*/
#include "Diag_MemMap.h"

#define DIAG_START_SEC_CONST_32
/*
* @violates @ref DIAG_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref DIAG_CFG_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Diag_MemMap.h"

// BEGIN MODULE COUNT
uint32 Diag_ModuleCount = sizeof(Diag_ModuleMgtArray) / sizeof(Diag_ModuleMgtType);
// END MODULE COUNT

#define DIAG_STOP_SEC_CONST_32
/*
* @violates @ref DIAG_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref DIAG_CFG_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Diag_MemMap.h"

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
extern Std_ReturnType Diag_Cbk_ReportNotification(Diag_ErrorType *error_info);

#define DIAG_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref DIAG_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref DIAG_CFG_REF_2 Repeated include file MemMap.h
*/
#include "Diag_MemMap.h"

Diag_CoreDataType Diag_core = {
	.Diag_pfNotification = Diag_Cbk_ReportNotification,
};

#define DIAG_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref DIAG_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref DIAG_CFG_REF_2 Repeated include file MemMap.h
*/
#include "Diag_MemMap.h"
/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define DIAG_START_SEC_CODE
/**
* @violates @ref DIAG_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref DIAG_CFG_REF_2 Repeated include file MemMap.h
*/
#include "Diag_MemMap.h"

__attribute__((__weak__)) Std_ReturnType Diag_Cbk_ReportNotification(Diag_ErrorType *error_info)
{
    printf("#### Please Custom Diag_Cbk_ReportNotification!\n");
    printf("Get error:\n");
    printf("\tModule: %u, Error: %u\n", error_info->ErrorInfo.u8ModuleId, error_info->ErrorInfo.u16ErrorId);
    printf("\tPayload:0x%x - 0x%x\n", error_info->ErrorInfo.u32FirstPayload, error_info->ErrorInfo.u32LastPayload);
    printf("\tStatus: %s\n", error_info->ErrorInfo.Status == (Diag_ErrorStatus)0 ? "unknow" : error_info->ErrorInfo.Status == (Diag_ErrorStatus)1 ? "happed" : "resume");
    printf("\tTime:%llu\n", error_info->ErrorInfo.u64Time);

    return E_OK;
}

#define DIAG_STOP_SEC_CODE
/**
* @violates @ref DIAG_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref DIAG_CFG_REF_2 Repeated include file MemMap.h
*/
#include "Diag_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
