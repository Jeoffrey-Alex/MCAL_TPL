/**
*   @file    Hwspinlock_Demo.c
*   @implements     Hwspinlock_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup IPC_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Hwspinlock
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
#include "Mcal.h"
#include "Hwspinlock_Demo.h"
#include "McalLib.h"

/*==================================================================================================
*                                      GLOBAL FUNCTIONS PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANT PROTOTYPES
==================================================================================================*/
#define START_TEST_ID   25
#define END_TEST_ID     30
/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/


void Hwspinlock_Demo(void){
    int LockId = -1;
    HWLOCK_TYPE ret;
    int testPassed = 0;
    HwSpinlockInit();
    //printf("Hwspinlock test begin\n");
    for (int i = START_TEST_ID; i < END_TEST_ID; i++) {
        //printf("Key[%d] test begin\n", i);
        ret = HwspinlockLockTimeout(i, 1000, &LockId);
        if(HWLOCK_FAIL == ret){
            //printf("first, Key-%d get fail, Test fail\n", i);
            testPassed++;
            break;
        }
        ret = HwspinlockLockTimeout(i, 1000, &LockId);
        if(HWLOCK_SUCCESS == ret){
            //printf("Key-%d get success? Test fail\n", i);
            testPassed++;
            break;
        }
        if(LockId != R_CORE1_ID){
            //printf("LockKeyId-%d not %d, Test fail\n", LockId, R_CORE1_ID);
            testPassed++;
            break;
        }
        HwspinlockUnlock(i);
        ret = HwspinlockLockTimeout(i, 1000, &LockId);
        if(HWLOCK_FAIL == ret){
            //printf("Second Key-%d get fail, Unlock spinlock fail\n", i);
            testPassed++;
            break;
        }
        HwspinlockUnlock(i);
    }

    printf("M57TEST-SAFETY-Hwspinlock-0001 Test %s\n", 0 == testPassed ? "Success" : "Fail");

}


