/**
*   @file    PWM_Demo.c
*   @implements     PWM_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup pwm_MODULE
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

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Mcal.h"
#include "Pwm.h"
#include "Pwm_Cfg.h"
#include "Pwm_Demo.h"
#include "Std_Types.h"
#include "McalLib.h"
#include "Irq.h"
#include "Diag_Cfg.h"
#if (CDD_PWM_STL == STD_ON)
#include "Pwm_Stl.h"
#endif
#include "Port.h"
#include "Port_Cfg.h"
/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
extern const Pwm_ConfigType Pwm_Config;
/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
#if (PWM_INTERRUPT_SUPPORTED ==STD_ON)
#if (PWM_1_USED == STD_ON)
extern void PWM_Isr_1(void);
#endif

#if (PWM_2_USED == STD_ON)
extern void PWM_Isr_2(void);
#endif
#endif
/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

void PWM_Demo(void)
{
#if (PWM_INTERRUPT_SUPPORTED ==STD_ON)
#ifdef  AUTOSAR_OS_NOT_USED
        #if (PWM_1_USED == STD_ON)
        Irq_Request(IRQ_NUM_SAFETY_PWM_1, PWM_Isr_1);
        Irq_Enable(IRQ_NUM_SAFETY_PWM_1);
        #endif

        #if (PWM_2_USED == STD_ON)
        Irq_Request(IRQ_NUM_SAFETY_PWM_2, PWM_Isr_2);
        Irq_Enable(IRQ_NUM_SAFETY_PWM_2);
        #endif
#endif
#endif
#if (CDD_PWM_STL == STD_ON)
#if ((PWM_ENABLE_LOOPBACK_CHECK == STD_ON))
    #if (PWM_1_USED == STD_ON)
    int pwm1_lpback_err_flag = 0;
    #endif
    #if (PWM_2_USED == STD_ON)
    int pwm2_lpback_err_flag = 0;
    #endif
#endif
#endif
    #if (PWM_VERSION_INFO_API == STD_ON)
    Std_VersionInfoType Pwm_Version;
    Pwm_GetVersionInfo(&Pwm_Version);
    printf("PWM vendor Id is:%d, PWM id is:%d, major version is:%d, minor version is:%d, patch version is:%d.\r\n",
           Pwm_Version.vendorID, Pwm_Version.moduleID, Pwm_Version.sw_major_version, Pwm_Version.sw_minor_version, Pwm_Version.sw_patch_version);
    #endif
    /* PWM2_4 pin multiplexed as SPI0_CS (GPIO mode) in demo Board*/
    Port_SetPinMode(PortConf_PortContainer_0_PORT_1_PIN_24,PORT_ALT2_FUNC_MODE);
    Pwm_Init(&Pwm_Config);
    #if (PWM_1_USED == STD_ON)
    Pwm_SetDutyCycle(PWM_1_CH_0_INDEX,0x6000);
    #endif
    #if (PWM_2_USED == STD_ON)
    Pwm_SetDutyCycle(PWM_2_CH_4_INDEX,0x7000);
    #endif

#if (CDD_PWM_STL == STD_ON)
    #if ((PWM_ENABLE_LOOPBACK_CHECK == STD_ON))
    #if (PWM_1_USED == STD_ON)
    if(Pwm_Config.pFtmIpConfig->pChannelsConfig[0].LoopbackCheckEnable == TRUE)
    {
        pwm1_lpback_err_flag = Pwm_STL_Loopback_Check_Test(PWM_1_CH_0_INDEX);
        if (pwm1_lpback_err_flag == 1) {
        printf("M57TEST-SAFETY-PWM1-STL-0001 Test %s\n","Success");
        }
        else
        {
            printf("M57TEST-SAFETY-PWM1-STL-0001 Test %s\n", "Fail");
        }
    }
    else{
        (void)pwm1_lpback_err_flag;
    }

    #endif
    #if (PWM_2_USED == STD_ON)
    if(Pwm_Config.pFtmIpConfig->pChannelsConfig[1].LoopbackCheckEnable == TRUE)
    {
        pwm2_lpback_err_flag = Pwm_STL_Loopback_Check_Test(PWM_2_CH_4_INDEX);
        if (pwm2_lpback_err_flag == 1)
        {
            printf("M57TEST-SAFETY-PWM2-STL-0002 Test %s\n", "Success");
        }
        else
        {
            printf("M57TEST-SAFETY-PWM2-STL-0002 Test %s\n", "Fail");
        }
    }
    else{
        (void)pwm2_lpback_err_flag;
    }
    #endif
    #if (PWM_1_USED == STD_ON)
    Pwm_STL_poll_read_Init(PWM_1_CH_0_INDEX);
    #endif

    #if (PWM_2_USED == STD_ON)
    Pwm_STL_poll_read_Init(PWM_2_CH_1_INDEX);
    Pwm_STL_poll_read_Init(PWM_2_CH_4_INDEX);
    #endif
    #endif
#endif
}