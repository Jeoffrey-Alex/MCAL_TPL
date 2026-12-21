/**
*   @file    Hwspinlock.h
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
#ifndef Hwspinlock_H
#define Hwspinlock_H

#ifdef __cplusplus
extern "C" {
#endif

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Std_Types.h"
#include "StdRegMacros.h"
#include "Mcal.h"
#include "Diag_Cfg.h"
#include "Hwspinlock_Cfg.h"

/*=================================================================================================
*                              SOURCE FILE VERSION INFORMATION
=================================================================================================*/

/*=================================================================================================
*                                     FILE VERSION CHECKS
=================================================================================================*/

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
typedef uint32 HWLOCK_TYPE;

#define KEY_NUM             (32)
#define R_CORE1_ID          (1)
#define R_CORE2_ID          (2)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
enum {
    HWLOCK_FAIL = 0,
    HWLOCK_SUCCESS,
};

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define HWSPINLOCK_START_SEC_CODE
#include "Hwspinlock_MemMap.h"

extern void HwSpinlockInit(void);
extern HWLOCK_TYPE HwSpinlockLock(int idx);
extern HWLOCK_TYPE HwspinlockLockIrq(int idx);
extern HWLOCK_TYPE HwspinlockLockTimeout(int idx, uint32 timeout, int* master_id);
extern HWLOCK_TYPE HwspinlockLockTimeoutIrq(int idx, uint32 timeout, int* master_id);
extern void HwspinlockUnlock(int idx);
extern void HwspinlockUnlockIrq(int idx);

#if (CDD_HWSPINLOCK_STL == STD_ON)
Std_ReturnType Hwspinlock_StlInit(void);
#endif

#define HWSPINLOCK_STOP_SEC_CODE
#include "Hwspinlock_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* Hwspinlock_H */