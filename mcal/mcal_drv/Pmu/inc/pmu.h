/**
*   @file   pmu.h
*   @implements pmu.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Pmu - contains the data exported by the watchodg module
*   @details Contains the information that will be exported by the module, as requested by Autosar.
*
*   @addtogroup  pmu
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Pmu
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef PMU_H
#define PMU_H


#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Pmu.h
*/
#include "Mcal.h"
#include "pmu_type.h"
#include "Pmu_Cfg.h"

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
extern const Wakeup_Source_Cfg *Pmu_Wakeup_Cfg;

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

int Pmu_Rpmsg_Process(void);
int Wakeup_Main_Cpu_Core_Sw(void);
enum pmu_sleep_state Pmu_Sleep_State_Task(void);
void Pmu_Init(void);
enum pmu_sleep_state Main_Pmu_Sleep_State_Read(void);
void deb_gpio_wakeup_int_Handler(void);
void Wakeup_Source_Init(Wakeup_Source_Cfg *Source_Cfg);
enum pmu_sleep_state Pmu_Only_Sleep_Mcu_State_Task(void);
void Pmu_Power_Down_Main_Wakeup(void);
void Power_Down_Iso_Dis_Set(int enable);

#if (SUPPORT_MAIN_CPU_FORCE_SLEEP == STD_ON)
int Main_Cpu_Sleep_Ready_Read(void);
#endif

#ifdef __cplusplus
}
#endif

#endif /* PMU_H*/
