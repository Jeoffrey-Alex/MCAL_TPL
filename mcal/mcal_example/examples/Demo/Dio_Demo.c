/**
*   @file    Dio_Demo.c
*   @implements     Dio_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup DIO_MODULE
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
#include "Port.h"
#include "Dio.h"
#include "Dio_Demo.h"
#include "McalLib.h"

/*==================================================================================================
*                                      GLOBAL FUNCTIONS PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANT PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/
#define DIO_START_SEC_CODE
/** @violates @ref Only preprocessor statements and comments before '#include' */
/** @violates @ref MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
#include "Dio_MemMap.h"

/**
 * @brief       This is Dio demo function.
 * @details     This function is called user application.
 *
 * @param[in]   None.
 * @return      None.
 *
 * */
void Dio_Demo(void)
{
    Dio_LevelType ChnlReadLvl;
    static DIO_DEMO_RUNNING_STATE sDio_Demo_Status = DIO_DEMO_END_STATE;

    /* Connect pins GPIO3_A17 and GPIO3_A18 for testing   */
    while ((DIO_DEMO_END_STATE != sDio_Demo_Status))
    {
        switch (sDio_Demo_Status)
        {
            case DIO_DEMO_IDLE_STATE:
                sDio_Demo_Status = DIO_DEMO_CHNL_TEST_STATE;
                /* Set GPIO3_A17 direction output, GPIO3_A18 direction input */
                Port_SetPinMode(PortConf_PortContainer_2_PORT_3_PIN_17,  PORT_GPIO_MODE);
                Port_SetPinDirection(PortConf_PortContainer_2_PORT_3_PIN_17, PORT_PIN_OUT);
                Port_SetPinMode(PortConf_PortContainer_2_PORT_3_PIN_18,  PORT_GPIO_MODE);
                Port_SetPinDirection(PortConf_PortContainer_2_PORT_3_PIN_18, PORT_PIN_IN);
            break;

            case DIO_DEMO_CHNL_TEST_STATE:
                Dio_WriteChannel(DioConf_DioChannel_DioChannel_GPIO3_A17, STD_HIGH);
                if(STD_HIGH == Dio_ReadChannel(DioConf_DioChannel_DioChannel_EPHY0_RSTN))
                {
                    printf("M57TEST-SAFETY-DIO-0001 Test %s\n", "Success");
                }
                else
                {
                    printf("M57TEST-SAFETY-DIO-0001 Test %s\n", "Fail");
                }
                Dio_WriteChannel(DioConf_DioChannel_DioChannel_GPIO3_A17, STD_LOW);
                if(STD_LOW == Dio_ReadChannel(DioConf_DioChannel_DioChannel_EPHY0_RSTN))
                {
                    printf("M57TEST-SAFETY-DIO-0002 Test %s\n", "Success");
                }
                else
                {
                    printf("M57TEST-SAFETY-DIO-0002 Test %s\n", "Fail");
                }
                sDio_Demo_Status = DIO_DEMO_PORT_TEST_STATE;
            break;

            case DIO_DEMO_PORT_TEST_STATE:
                Dio_WritePort(DioConf_DioPort_DioPort_2, 0x20000);
                if(0x40000U == (Dio_ReadPort(DioConf_DioPort_DioPort_2) & 0x40000U))
                {
                    printf("M57TEST-SAFETY-DIO-0003 Test %s\n", "Success");
                }
                else
                {
                    printf("M57TEST-SAFETY-DIO-0003 Test %s\n", "Fail");
                }
                sDio_Demo_Status = DIO_DEMO_GROUP_TEST_STATE;
            break;

            case DIO_DEMO_GROUP_TEST_STATE:
                 Dio_WriteChannelGroup(DioConf_DioChannelGroup_DioChannelGroup_Test , 0x0);
                 if(0x0U == Dio_ReadChannelGroup(DioConf_DioChannelGroup_DioChannelGroup_Test))
                 {
                    printf("M57TEST-SAFETY-DIO-0004 Test %s\n", "Success");
                 }
                 else
                 {
                    printf("M57TEST-SAFETY-DIO-0004 Test %s\n", "Fail");
                 }
                 sDio_Demo_Status = DIO_DEMO_FLIP_TEST_STATE;
            break;

            case DIO_DEMO_FLIP_TEST_STATE:
                ChnlReadLvl = Dio_ReadChannel(DioConf_DioChannel_DioChannel_GPIO3_A17);
                Dio_FlipChannel(DioConf_DioChannel_DioChannel_GPIO3_A17);
                if(ChnlReadLvl != Dio_ReadChannel(DioConf_DioChannel_DioChannel_EPHY0_RSTN))
                {
                    printf("M57TEST-SAFETY-DIO-0005 Test %s\n", "Success");
                }
                else
                {
                    printf("M57TEST-SAFETY-DIO-0005 Test %s\n", "Fail");
                }

                Dio_FlipChannel(DioConf_DioChannel_DioChannel_GPIO3_A17);
                if(ChnlReadLvl == Dio_ReadChannel(DioConf_DioChannel_DioChannel_EPHY0_RSTN))
                {
                    printf("M57TEST-SAFETY-DIO-0006 Test %s\n", "Success");
                }
                else
                {
                    printf("M57TEST-SAFETY-DIO-0006 Test %s\n", "Fail");
                }

                sDio_Demo_Status = DIO_DEMO_END_STATE;
            break;

            case DIO_DEMO_END_STATE:
                /* recover the GPIO default state */
                Port_SetPinMode(PortConf_PortContainer_2_PORT_3_PIN_17,  PORT_GPIO_MODE);
                Port_SetPinDirection(PortConf_PortContainer_2_PORT_3_PIN_17, PORT_PIN_IN);

                Port_SetPinMode(PortConf_PortContainer_2_PORT_3_PIN_18,  PORT_GPIO_MODE);
                Port_SetPinDirection(PortConf_PortContainer_2_PORT_3_PIN_18, PORT_PIN_OUT);
                Dio_WriteChannel(DioConf_DioChannel_DioChannel_EPHY0_RSTN, STD_LOW);
            break;

            default:
            break;
        }
    }
}

#define DIO_STOP_SEC_CODE
/** @violates @ref Only preprocessor statements and comments before '#include' */
/** @violates @ref MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
#include "Dio_MemMap.h"
