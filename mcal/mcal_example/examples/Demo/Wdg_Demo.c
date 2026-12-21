/**
*   @file    Wdg_Demo.c
*   @implements     Wdg_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup WDG_MODULE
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

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Wdg.h"
#include "Wdg_Demo.h"
#include "Irq.h"
#include "McalLib.h"

extern ISR(TMR32_7_ISR);
extern ISR(TMR32_8_ISR);

#define WDG_DEMO_TEST_CNT   (10U)

static WDG_DEMO_RUNNING_STATE sWdgDemoSta0 = WDG_DEMO_END_STATE;
static uint8 testPassed0 = E_OK;

/* WWDT4 timoout callback*/
void WdgExpire_Callback0(void)
{
    testPassed0 = E_NOT_OK;
}

/*
 * R5F0 WWDT4 demo
*/
void Wdg_Demo(void)
{
    static uint32 StaCnt0 = 0;

    (void)Irq_Request(IRQ_NUM_SAFETY_TMR32_7, TMR32_7_ISR);
	Irq_Enable(IRQ_NUM_SAFETY_TMR32_7);
#ifdef WDG_WWDT4_ISR_USED
    (void)Irq_Request(IRQ_NUM_SAFETY_WWDT_4, Wdg_WWDT_4_Isr);
    Irq_Enable(IRQ_NUM_SAFETY_WWDT_4);
#endif
    Wdg_Init(&WdgSettingsConfig_0);

    while(WDG_DEMO_END_STATE != sWdgDemoSta0)
    {
        switch (sWdgDemoSta0)
        {
            case WDG_DEMO_IDLE_STATE:
                StaCnt0 = 0;
                testPassed0 = E_OK;
                sWdgDemoSta0 = WDG_DEMO_SET_SLOW_STATE;
            break;

            case WDG_DEMO_SET_SLOW_STATE:
                (void)Wdg_SetMode(WDGIF_SLOW_MODE);
                StaCnt0 = 0;
                testPassed0 = E_OK;
                sWdgDemoSta0 = WDG_DEMO_SLOW_STATE;
            break;

            case WDG_DEMO_SLOW_STATE:
                if(StaCnt0++ < WDG_DEMO_TEST_CNT)
                {
                    Wdg_SetTriggerCondition(110);
                    Mcal_DelayMs(100);
                }
                else
                {
                    printf("M57TEST-SAFETY-WDG-0001 Test %s\n", E_OK == testPassed0 ? "Success" : "Fail");
                    StaCnt0 = 0;
                    sWdgDemoSta0 = WDG_DEMO_SET_FAST_STATE;
                }
            break;

            case WDG_DEMO_SET_FAST_STATE:
                (void)Wdg_SetMode(WDGIF_FAST_MODE);
                StaCnt0 = 0;
                testPassed0 = E_OK;
                sWdgDemoSta0 = WDG_DEMO_FAST_STATE;
            break;

            case WDG_DEMO_FAST_STATE:
                if(StaCnt0++ < (WDG_DEMO_TEST_CNT*4))
                {
                    Wdg_SetTriggerCondition(30);
                    Mcal_DelayMs(20);
                }
                else
                {
                    printf("M57TEST-SAFETY-WDG-0002 Test %s\n", E_OK == testPassed0 ? "Success" : "Fail");
                    StaCnt0 = 0;
                    sWdgDemoSta0 = WDG_DEMO_WAIT_STATE;
                }
            break;

            case WDG_DEMO_WAIT_STATE:
                testPassed0 = E_OK;
                Mcal_DelayMs(35); //don't feed watchdog, wait interrupt
                printf("M57TEST-SAFETY-WDG-0003 Test %s\n", E_NOT_OK == testPassed0 ? "Success" : "Fail");
                sWdgDemoSta0 = WDG_DEMO_SET_OFF_STATE;
                break;

            case WDG_DEMO_SET_OFF_STATE:
                (void)Wdg_SetMode(WDGIF_OFF_MODE);
                testPassed0 = E_OK;
                StaCnt0 = 0;
                sWdgDemoSta0 = WDG_DEMO_OFF_STATE;
            break;

            case WDG_DEMO_OFF_STATE:
                 StaCnt0 = 0;
                 Mcal_DelayMs(35); //don't feed watchdog, no interrupt
                 printf("M57TEST-SAFETY-WDG-0004 Test %s\n", E_OK == testPassed0 ? "Success" : "Fail");
                 sWdgDemoSta0 = WDG_DEMO_END_STATE;
            break;

            case WDG_DEMO_END_STATE:
                 StaCnt0 = 0;
            break;

            default:
                StaCnt0 = 0;
                sWdgDemoSta0 = WDG_DEMO_END_STATE;
            break;
        }
    };

    return;
}


#ifdef _ARM_DS6_C_M57_
#pragma clang section bss=".ddr_bss"
#endif
#ifdef _LINARO_C_M57_
__attribute__((section(".ddr_bss")))
#endif
static WDG_DEMO_RUNNING_STATE sWdgDemoSta1 = WDG_DEMO_IDLE_STATE;
#ifdef _LINARO_C_M57_
__attribute__((section(".ddr_bss")))
#endif
static uint8 testPassed1 = E_OK;


#ifdef _ARM_DS6_C_M57_
#pragma clang section text=".ddr_text"
#endif

#ifdef _LINARO_C_M57_
__attribute__((section(".ddr_text")))
#endif
/* WWDT5 timoout callback*/
void WdgExpire_Callback1(void)
{
    testPassed1  = E_NOT_OK;
}

/*
 *R5F1 WWDT5 demo
*/
#ifdef _LINARO_C_M57_
__attribute__((section(".ddr_text")))
#endif
void Wdg_Demo_Core1(void)
{
    static uint32 StaCnt1 = 0;

    (void)Irq_Request(IRQ_NUM_SAFETY_TMR32_8, TMR32_8_ISR);
	Irq_Enable(IRQ_NUM_SAFETY_TMR32_8);
#ifdef WDG_WWDT5_ISR_USED
    (void)Irq_Request(IRQ_NUM_SAFETY_WWDT_5, Wdg_WWDT_5_Isr);
    Irq_Enable(IRQ_NUM_SAFETY_WWDT_5);
#endif
    Wdg_Init(&WdgSettingsConfig_1);

    while(WDG_DEMO_END_STATE != sWdgDemoSta1)
    {
        switch (sWdgDemoSta1)
        {
            case WDG_DEMO_IDLE_STATE:
                StaCnt1 = 0;
                testPassed1 = E_OK;
                sWdgDemoSta1 = WDG_DEMO_SET_SLOW_STATE;
            break;

            case WDG_DEMO_SET_SLOW_STATE:
                (void)Wdg_SetMode(WDGIF_SLOW_MODE);
                StaCnt1 = 0;
                testPassed1 = E_OK;
                sWdgDemoSta1 = WDG_DEMO_SLOW_STATE;
            break;

            case WDG_DEMO_SLOW_STATE:
                if(StaCnt1++ < WDG_DEMO_TEST_CNT)
                {
                    Wdg_SetTriggerCondition(110);
                    Mcal_DelayMs(100);
                }
                else
                {
                    printf("M57TEST-SAFETY-WDG-0011 Test %s\n", E_OK == testPassed1 ? "Success" : "Fail");
                    StaCnt1 = 0;
                    sWdgDemoSta1 = WDG_DEMO_SET_FAST_STATE;
                }
            break;

            case WDG_DEMO_SET_FAST_STATE:
                (void)Wdg_SetMode(WDGIF_FAST_MODE);
                StaCnt1 = 0;
                testPassed1 = E_OK;
                sWdgDemoSta1 = WDG_DEMO_FAST_STATE;
            break;

            case WDG_DEMO_FAST_STATE:
                if(StaCnt1++ < (WDG_DEMO_TEST_CNT*4))
                {
                    Wdg_SetTriggerCondition(30);
                    Mcal_DelayMs(20);
                }
                else
                {
                    printf("M57TEST-SAFETY-WDG-0012 Test %s\n", E_OK == testPassed1 ? "Success" : "Fail");
                    StaCnt1 = 0;
                    sWdgDemoSta1 = WDG_DEMO_WAIT_STATE;
                }
            break;

            case WDG_DEMO_WAIT_STATE:
                testPassed1 = E_OK;
                Mcal_DelayMs(35); //don't feed watchdog, wait interrupt
                printf("M57TEST-SAFETY-WDG-0013 Test %s\n", E_NOT_OK == testPassed1 ? "Success" : "Fail");
                sWdgDemoSta1 = WDG_DEMO_SET_OFF_STATE;
                break;

            case WDG_DEMO_SET_OFF_STATE:
                (void)Wdg_SetMode(WDGIF_OFF_MODE);
                testPassed1 = E_OK;
                StaCnt1 = 0;
                sWdgDemoSta1 = WDG_DEMO_OFF_STATE;
            break;

            case WDG_DEMO_OFF_STATE:
                 StaCnt1 = 0;
                 Mcal_DelayMs(35); //don't feed watchdog, no interrupt
                 printf("M57TEST-SAFETY-WDG-0014 Test %s\n", E_OK == testPassed1 ? "Success" : "Fail");
                 sWdgDemoSta1 = WDG_DEMO_END_STATE;
            break;

            case WDG_DEMO_END_STATE:
                 StaCnt1 = 0;
            break;

            default:
                StaCnt1 = 0;
                sWdgDemoSta1 = WDG_DEMO_END_STATE;
            break;
        }
    };

    return;
}
