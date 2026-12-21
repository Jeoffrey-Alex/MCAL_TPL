//PRQA S 0292,0816,0857,1840,0499,1006,1841,1006,0288,4446,4542,4543 EOF
/**
*   @file    Hwspinlock.c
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
#include "Diag_Cfg.h"
#include "Reg_eSys.h"
#include "Mcal.h"
#include "McalLib.h"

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
#define HWSPINLOCK_BASE_ADDR AXERA_SPINLOCK_1_BASEADDR
#define HWSPINLOCK_COM_ADDR  AXERA_WRAP_CK_RST_BASEADDR
#define RST_OFFSET           (0x128U)
#define CLK_EB_OFFSET        (0x48U)

#define KEY_SET_OFFSET      (3)
#define LOCK_BIT            (1 << 2)
#define LOCK_REG(_x_)       (((_x_) << KEY_SET_OFFSET))
#define UNLOCK_REG(_x_)     (((_x_) << KEY_SET_OFFSET) | LOCK_BIT)

#define RST_BIT             (20)
#define CLK_BIT             (10)

#define MASTER_ID_BIT_MASK  (0x1FU)
#define LOCK_FLAG           (0xFFFFU)
#define MASTER_OFFSET       (16U)

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define HWSPINLOCK_START_SEC_CODE
#include "Hwspinlock_MemMap.h"
/**
* @brief   This function initial Hardware spinlock.
* @details
*
* @param[in] void
*
* @return void
*
* @pre	NULL.
* @post	NULL.
*
* @implements Hardware Spinlock Initial Activity
*/
void HwSpinlockInit(void) {
    uint32 val;
    val = REG_READ32(HWSPINLOCK_COM_ADDR + RST_OFFSET);
    val &= ~(1u << RST_BIT);
    REG_WRITE32(HWSPINLOCK_COM_ADDR + RST_OFFSET, val);

    val = REG_READ32(HWSPINLOCK_COM_ADDR + CLK_EB_OFFSET);
    val |= 1u << CLK_BIT;
    REG_WRITE32(HWSPINLOCK_COM_ADDR + CLK_EB_OFFSET, val);

#if (CDD_HWSPINLOCK_STL == STD_ON)
    (void)Hwspinlock_StlInit();
#endif
}

/**
* @brief    This function Get hwspinlock's Key by Index.
* @details  loop waiting until getting spinlock's key by index
*
* @param[in] idx requested key's index
*
* @return   HWLOCK_TYPE:
*           HWLOCK_SUCCESS-----Get this key(index) success
*           HWLOCK_FAIL-----Get this key(index) fail
* @pre	must call function HwSpinlockInit().
* @post	HwspinlockUnlock.
*
* @implements Hardware Spinlock get key Activity
*/
HWLOCK_TYPE HwSpinlockLock(int idx) {
    uint32 val;
    if (idx >= KEY_NUM) {
        return HWLOCK_FAIL;
    }
    do {
        val = REG_READ32(HWSPINLOCK_BASE_ADDR + LOCK_REG((uint32)idx));
    } while(0u != val);

    return HWLOCK_SUCCESS;
}

/**
* @brief    This function Get hwspinlock's Key by Index with suspend all interrupt.
* @details  suspend all interrupt and loop waiting until getting spinlock's key by index
*
* @param[in] idx requested key's index
*
* @return   HWLOCK_TYPE:
*           HWLOCK_SUCCESS-----Get this key(index) success
*           HWLOCK_FAIL-----Get this key(index) fail
* @pre	must call function HwSpinlockInit().
* @post	cal function HwspinlockUnlockIrq.
*
* @implements Hardware Spinlock get key Activity
*/
HWLOCK_TYPE HwspinlockLockIrq(int idx) {
    SuspendAllInterrupts();
    return HwSpinlockLock(idx) ;
}

/**
* @brief    This function Get hwspinlock's Key by Index with timeout function.
* @details  getting spinlock's key by index within the required time
*
* @param[in] idx requested key's index （0,1,2,……,31）
* @param[in] timeout timeout time, = 0 (no wait), > 0(wait count down)
* @param[out] master_id when lock fail, return lock master id
*
* @return   HWLOCK_TYPE:
*           HWLOCK_SUCCESS-----Get this key(index) success
*           HWLOCK_FAIL-----Get this key(index) fail
* @pre	    must call function HwSpinlockInit().
* @post	    if get key success, will call function HwspinlockUnlock() before exit protect area.
*
* @implements Hardware Spinlock get key Activity
*/
HWLOCK_TYPE HwspinlockLockTimeout(int idx, uint32 timeout, int* master_id) {
    uint32 val = 0;

    if (idx >= KEY_NUM) {
        return HWLOCK_FAIL;
    }

    do {
        val = REG_READ32(HWSPINLOCK_BASE_ADDR + LOCK_REG((uint32)idx));
        if(0u == val){
            if(NULL != master_id){
                *master_id = -1;
            }
            return HWLOCK_SUCCESS;
        }
    } while(0u != (timeout--));

    if (NULL != master_id) {
        *master_id = (MASTER_ID_BIT_MASK & (val >> MASTER_OFFSET));
    }

    return HWLOCK_FAIL;
}

/**
* @brief    This function Get hwspinlock's Key by Index with timeout function and suspend interrupt.
* @details  Getting spinlock's key by index within the required time and suspend all interrupt
*
* @param[in] idx requested key's index （0,1,2,……,31）
* @param[in] timeout timeout time, = 0 (no wait), > 0(wait count down)
* @param[out] master_id when lock fail, return lock master id
*
* @return   HWLOCK_TYPE:
*           HWLOCK_SUCCESS-----Get this key(index) success
*           HWLOCK_FAIL-----Get this key(index) fail
* @pre	must call function HwSpinlockInit().
* @post	if get key success, will call function HwspinlockUnlockIrq() before exit protect area..
*
* @implements Hardware Spinlock get key Activity
*/
HWLOCK_TYPE HwspinlockLockTimeoutIrq(int idx, uint32 timeout, int* master_id) {
    HWLOCK_TYPE ret;
    SuspendAllInterrupts();
    ret = HwspinlockLockTimeout(idx, timeout, master_id);
    if(0u == ret){
        ResumeAllInterrupts();
    }
    return ret;
}

/**
* @brief    This function release hwspinlock's Key by Index.
* @details  release spinlock's key by index
*
* @param[in] idx requested key's index
*
* @return   void
* @pre	must call function list HwSpinlockLock or HwspinlockLockTimeout.
*
* @implements Hardware Spinlock return key Activity
*/
void HwspinlockUnlock(int idx) {
    uint32 val = 0;
    int core_id = -1;

    if (idx >= KEY_NUM) {
        return;
    }
    if(Core_ID_0 == Mcal_GetCoreID()){
        core_id = R_CORE1_ID;
    }else{
        core_id = R_CORE2_ID;
    }

    val = ((uint32)core_id << MASTER_OFFSET) | LOCK_FLAG;
    REG_WRITE32(HWSPINLOCK_BASE_ADDR + UNLOCK_REG((uint32)idx), val);
}

/**
* @brief    This function release hwspinlock's Key by Index with resume interrupt.
* @details  release spinlock's key by index with resume interrupt.
*
* @param[in] idx requested key's index
*
* @return   void
* @pre	must call function list HwSpinlockLockIrq or HwspinlockLockTimeoutIrq.
*
* @implements Hardware Spinlock return key Activity
*/
void HwspinlockUnlockIrq(int idx) {
    HwspinlockUnlock(idx);
    ResumeAllInterrupts();
}
#define HWSPINLOCK_STOP_SEC_CODE
#include "Hwspinlock_MemMap.h"


#ifdef __cplusplus
}
#endif
