/**
*	@file	 hw_sync_timer.h
*	@implements hw_sync_timer.h_Artifact
*	@version 1.0.0
*
*	@brief	 AUTOSAR axera sync timer - axera sync timer driver header file.
*	@details AUTOSAR specific sync timer driver header file.

*	@addtogroup [SYNC_MODULE]
*	@{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : timesync
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef HW_SYNC_TIMER_H
#define HW_SYNC_TIMER_H

#ifdef __cplusplus
extern "C"
{
#endif

/*==================================================================================================
*										 INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Reg_eSys.h"
#include "Mcal.h"

/*==================================================================================================
*							   SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
*									  FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*										   CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
typedef enum {
    /**< @brief Safety Sync timer's PPS in type is Maindomain Sync timer */
    SAFETY_EXTERN_MAIN_TS_PPS = 1,
    /**< @brief Safety Sync timer's PPS in type is Safetydomain Emac phc */
    SAFETY_EXTERN_SAFETY_EMAC_PPS,
    /**< @brief Safety Sync timer's PPS in type is Maindomain Emac phc */
    SAFETY_EXTERN_MAIN_EMAC_PPS,
    /**< @brief Safety Sync timer's PPS in type is extern IMU pps */
    SAFETY_EXTERN_SAFETY_IMU_PPS,
    /**< @brief Safety Sync timer's PPS in type is extern MCU pps */
    SAFETY_EXTERN_SAFETY_MCU_PPS
}ExternPPSType;

typedef enum{
    /**< @brief MASK overflow interrupt */
    IRQ_MASK_OVERFLOW = 0,
    /**< @brief MASK timer interrupt(reserved) */
    IRQ_MASK_TIMER,
    /**< @brief MASK PPSIN interrupt */
    IRQ_MASK_PPSIN,
    /**< @brief MASK Abnormal PPSIN interrupt(reserved) */
    IRQ_MASK_ABPPSIN,
    /**< @brief MASK PPSOUT interrupt */
    IRQ_MASK_PPSOUT,
    /**< @brief MASK Abnormal PPSOUT interrupt(reserved) */
    IRQ_MASK_ABPPSOUT,
}eIrqMaskType;

/*==================================================================================================
*									   DEFINES AND MACROS
==================================================================================================*/
/**< @brief refer to stimer_irq_cbfunc brief */
#define STIMER_IRQ_OVERFLOW             BIT(0)
/**< @brief refer to stimer_irq_cbfunc brief */
#define STIMER_IRQ_PPSOUT               BIT(1)
/**< @brief refer to stimer_irq_cbfunc brief */
#define STIMER_IRQ_PPSIN                BIT(2)
/**< @brief refer to stimer_irq_cbfunc brief */
#define STIMER_ALL_IRQ_FLAG             (STIMER_IRQ_OVERFLOW | STIMER_IRQ_PPSOUT | STIMER_IRQ_PPSIN)

/*==================================================================================================
*								 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
struct TimeUTC{
    /**< @brief Time format in Second */
    sint64 Sec;
    /**< @brief Time format in SubSecond */
    uint32 SubSec;
};

struct TimeSpec{
    /**< @brief Time format in struct TimeUTC */
    struct TimeUTC UtcTime;
    /**< @brief Time format in struct TimeTick */
    uint64 Tick;
};

/**
*< @brief stimer irq callback func struct
*irq_type: the raised intrrupt name
*--#define STIMER_IRQ_OVERFLOW             BIT(0)
*--#define STIMER_IRQ_PPSOUT               BIT(1)
*--#define STIMER_IRQ_PPSIN                BIT(2)
*
*arg:reserved for future use
*
**********************************************/
typedef int (*stimer_irq_cbfunc)(uint32 irq_type, void* arg);
/*==================================================================================================
*								 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*									 FUNCTION PROTOTYPES
==================================================================================================*/
#define TSYNC_START_SEC_CODE
#include "Tsync_MemMap.h"

extern struct TimeSpec GetCurrentSyncTime(void);
extern struct TimeSpec GetPPSinHwSyncSnap(void);
extern sint32 StimerWaitPPSinIrqRaise(sint32 IsBlock);
extern sint32 StimerEnablePPSin(ExternPPSType s32Index);
extern void StimerDisablePPSin(void);
extern void StimerEnablePPSOut(uint64 start_second);
extern void StimerDisablePPSOut(void);
extern void SetTimeOffset(sint64 ConfigTime);
extern void HwTimerInit(void);
extern sint64 tmvtotime64(struct TimeUTC tmv);
extern struct TimeUTC time64totmv(sint64 time64);
extern int updateTstime(sint64 ConfigTime);
extern void stimer_irq_cb_register(stimer_irq_cbfunc cb);
extern int updateTsticktime(sint64 ConfigTick);
extern void SyncTimerIrqMask(eIrqMaskType IrqType);
extern void SyncTimerIrqUnMask(eIrqMaskType IrqType);
extern ISR(hwstimer_isr);

extern sint64 StimerWorkClockGet(void);
extern sint64 StimerFreqOffsetGet(void);
extern int StimerFreqOffsetConfig(sint64 ppb_val);
extern int updateTstickOffset(sint64 ConfigTick);

#define TSYNC_STOP_SEC_CODE
#include "Tsync_MemMap.h"


#ifdef __cplusplus
}
#endif

#endif /* HW_SYNC_TIMER_H */

/** @} */