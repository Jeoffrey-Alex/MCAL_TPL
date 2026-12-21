/**
*   @file    ClkMnr_Demo.c
*   @implements     ClkMnr_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup CLKMNR_MODULE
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
#include "Std_Types.h"
#include "ClkMnr.h"
#include "ClkMnr_Cfg.h"
#include "ClkMnr_Demo.h"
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
/* @brief For clock monitor functional testing. */
static uint32 interrupt_flag = 0;

/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
#define CLKMNR_START_SEC_CODE
/** @violates @ref Only preprocessor statements and comments before '#include' */
/** @violates @ref MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
#include "ClkMnr_MemMap.h"

void ClkMnr_Notification(void)
{
    interrupt_flag = 1;
    ClkMnr_ConfigSource(CLK_MNR_SEL);
}


/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/

/**
 * @brief       This is ClkMnr demo function.
 * @details     This function is called user application.
 *
 * @param[in]   None.
 * @return      None.
 *
 * */
void ClkMnr_Demo(void)
{

    ClkMnr_Init();
#if 0
    printf("===== ClkMnr Rate error Test =====\n");
    ClkMnr_ConfigRate(14555555);
    Mcal_DelayMs(5);
    if (interrupt_flag == 1) {
        printf("CLKMNR test ok\n");
    } else {
        printf("CLKMNR test fail\n");
    }
    printf("M57TEST-SAFETY-ClkMnr-00001 Test %s\n", interrupt_flag == 1 ? "Success" : "Fail");
#endif

    printf("===== ClkMnr Rate ok Test =====\n");
    interrupt_flag = 0;
    ClkMnr_Init();
    Mcal_DelayMs(5);
    printf("M57TEST-SAFETY-ClkMnr-00002 Test %s\n", interrupt_flag == 0 ? "Success" : "Fail");
}

#define CLKMNR_STOP_SEC_CODE
/** @violates @ref Only preprocessor statements and comments before '#include' */
/** @violates @ref MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
#include "ClkMnr_MemMap.h"
