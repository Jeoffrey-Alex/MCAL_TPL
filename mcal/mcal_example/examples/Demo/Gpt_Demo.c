/**
*   @file    Gpt_Demo.c
*   @implements     Gpt_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup GPT_MODULE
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
#include "Gpt.h"
#include "Gpt_Demo.h"
#include "Irq.h"
#include "McalLib.h"


/*==================================================================================================
*                                      GLOBAL FUNCTIONS PROTOTYPES
==================================================================================================*/
#define GPT_START_SEC_CODE
/** @violates @ref GPT_IPW_C_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"


#ifdef GPT_TMR32_9_CH_0_ISR_USED
    extern ISR(TMR32_9_ISR);
#endif

#define GPT_STOP_SEC_CODE
/** @violates @ref GPT_TMR32_C_REF_1 Only preprocessor statements and comments before "#include" */
/** @violates @ref GPT_TMR32_C_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"

/*==================================================================================================
*                                      GLOBAL CONSTANT PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/


static GPT_DEMO_RUNNING_STATE Gpt_Demo_Status = GPT_DEMO_IDLE_STATE;
static uint8 testPassed = E_OK;


/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/


/**
 * @brief       This is Gpt interrupt callback function.
 * @details     This callback function is called by Gpt interrupt ISR routine.
 *
 * @param[in]   None.
 * @return      None.
 *
 * */
void Gpt_Cbk1_GptNotification(void)
{
    //printf("Gpt timer interrupt have occurred!\r\n");

    testPassed = E_OK;
    return;
}

/**
 * @brief       This is Gpt demo function.
 * @details     This function is called user application.
 *
 * @param[in]   None.
 * @return      None.
 *
 * */
void Gpt_Demo(void)
{
    Gpt_ValueType value1;
    Gpt_ValueType value2;


#ifdef GPT_TMR32_9_CH_0_ISR_USED
    (void)Irq_Request(IRQ_NUM_SAFETY_TMR32_9, TMR32_9_ISR);
	Irq_Enable(IRQ_NUM_SAFETY_TMR32_9);
#endif

    while ((GPT_DEMO_END_STATE != Gpt_Demo_Status))
    {
        switch (Gpt_Demo_Status)
        {
            case GPT_DEMO_IDLE_STATE:
            {
                Gpt_EnableNotification(GptConf_GptChannelConfiguration_GPT_Test);
                Gpt_StartTimer(GptConf_GptChannelConfiguration_GPT_Test, 240000UL);//10ms
                Gpt_Demo_Status = GPT_DEMO_START_STATE;
            }break;

            case GPT_DEMO_START_STATE:
            {
                value1 = Gpt_GetTimeElapsed(GptConf_GptChannelConfiguration_GPT_Test);
                value2 = Gpt_GetTimeRemaining(GptConf_GptChannelConfiguration_GPT_Test);
                if((value1 != Gpt_GetTimeElapsed(GptConf_GptChannelConfiguration_GPT_Test))
                && (value2 != Gpt_GetTimeRemaining(GptConf_GptChannelConfiguration_GPT_Test)))
                {
                    testPassed = E_OK;
                }
                else
                {
                    testPassed = E_NOT_OK;
                }
                printf("M57TEST-SAFETY-GPT-0001 Test %s\n", E_OK == testPassed ? "Success" : "Fail");
                Gpt_Demo_Status = GPT_DEMO_STOP_STATE;
            }break;

            case GPT_DEMO_STOP_STATE:
            {
                testPassed = E_NOT_OK;
                Mcal_DelayMs(10); //wait gpt interrupt
                printf("M57TEST-SAFETY-GPT-0002 Test %s\n", E_OK == testPassed ? "Success" : "Fail");

                Gpt_StopTimer(GptConf_GptChannelConfiguration_GPT_Test);
                Gpt_DisableNotification(GptConf_GptChannelConfiguration_GPT_Test);

                value1 = Gpt_GetTimeElapsed(GptConf_GptChannelConfiguration_GPT_Test);
                value2 = Gpt_GetTimeRemaining(GptConf_GptChannelConfiguration_GPT_Test);
                if((value1 == Gpt_GetTimeElapsed(GptConf_GptChannelConfiguration_GPT_Test))
                && (value2 == Gpt_GetTimeRemaining(GptConf_GptChannelConfiguration_GPT_Test)))
                {
                    testPassed = E_OK;
                }
                else
                {
                    testPassed = E_NOT_OK;
                }
                printf("M57TEST-SAFETY-GPT-0003 Test %s\n", E_OK == testPassed ? "Success" : "Fail");

                Gpt_Demo_Status = GPT_DEMO_END_STATE;
            }break;

            case GPT_DEMO_WAKEUP_STATE: //The wake-up function needs to be tested with PMU modules
            {
                Gpt_EnableWakeup(GptConf_GptChannelConfiguration_GPT_WAKEUP);
                Gpt_StartTimer(GptConf_GptChannelConfiguration_GPT_WAKEUP, 24000000UL); //1s
                Gpt_SetMode(GPT_MODE_SLEEP);
                Gpt_CheckWakeup(1);
                Gpt_DisableWakeup(GptConf_GptChannelConfiguration_GPT_WAKEUP);

            }break;

            case GPT_DEMO_END_STATE:
            {

            }break;

            default:
            {
                Gpt_Demo_Status = GPT_DEMO_IDLE_STATE;
            }
            break;
        }
    }
}


