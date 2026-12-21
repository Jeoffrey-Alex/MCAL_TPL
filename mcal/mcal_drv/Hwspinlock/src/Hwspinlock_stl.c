//PRQA S 0292,0816,0857,1843, 1053, 4115,4558,0432,3415 EOF
/**
*   @file    Hwspinlock_stl.c
*   @version 1.0.0
*
*   @brief   AUTOSAR IPC module implementation.
*   @details Low Level Driver implementation.
*
*   @addtogroup IPC_DRIVER
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Hwspinlock
*   Dependencies         : IPC
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/
#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Hwspinlock.h"
#include "Reg_eSys.h"
#include "Mcal.h"
#include "McalLib.h"

#include "Diag.h"
#include "Diag_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
#define LOCK_ERROR_MASK    (0xac23U)
/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
static uint32 Hwspinlock_looptrylock_test(void) {
    uint32 val;
    int masterid = -1;

    val = HwspinlockLockTimeout(STL_HLOCK_ID, 1000, &masterid);
    if (HWLOCK_SUCCESS != val) {
        return LOCK_ERROR_MASK;
    }
    HwspinlockUnlock(STL_HLOCK_ID);

    return 0;
}

static sint32 Hwspinlock_Stl_CycleCallback(void *pData)
{
    uint32 ret = 0;

    DIAG_ERROR(duty_test_val, DIAG_MID_HWSPINLOCK, DIAG_EID_HWSPINLOCK_LOCK_ERROR, 0);

    ret = Hwspinlock_looptrylock_test();
    if ((ret == LOCK_ERROR_MASK) || Diag_ShouldInjection(&duty_test_val)) {
        (void)Diag_SendError(&duty_test_val);
    }

    return (sint32)E_OK;
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define HWSPINLOCK_START_SEC_CODE
#include "Hwspinlock_MemMap.h"

/**
 * @brief Callback function for hwspinlock cycle test
 *
 * This function performs a self-test by locking key and unlock key, if lock process fail,
 * an error is reported.
 *
 * @param pData Pointer to data (unused in this function).
 * @return E_OK on success.
 *
 */
Std_ReturnType Hwspinlock_StlInit(void)
{
    Std_ReturnType ret;

    /* Register the periodic readback STL cycle callback function */
    ret = Diag_AddModuleCycleCallback(DIAG_MID_HWSPINLOCK, Hwspinlock_Stl_CycleCallback, NULL);
    if (E_OK != ret) {
        printf("Failed to register hwspinlock cycle test callback, ret %d\n", ret);
        return E_NOT_OK;
    }

    return E_OK;
}

#define HWSPINLOCK_STOP_SEC_CODE
#include "Hwspinlock_MemMap.h"


#ifdef __cplusplus
}
#endif
