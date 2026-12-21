/**
*	@file	 tsync.h
*	@implements tsync.h_Artifact
*	@version 1.0.0
*
*	@brief	 AUTOSAR time sync - axera timesync driver header file.
*	@details AUTOSAR specific timesync driver header file.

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

#ifndef TSYNC_H
#define TSYNC_H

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
#include "Tsync_Cfg.h"
#include "hw_sync_timer.h"
#if STD_ON == SYNC_ETH_PHC_FUNC_WORK
#include "Dwmac_Ip_Types.h"
#endif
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
typedef enum
{
    /**< @brief Sync device as master in IDLE state */
    SYNC_FSM_MASTER_IDLE = 0,
    /**< @brief Sync device as master in Master work state */
    SYNC_FSM_MASTER_WORK,
    /**< @brief Sync device as master in Lock state */
    SYNC_FSM_MASTER_LOCK,
    /**< @brief Sync device as master in Clear state */
    SYNC_FSM_MASTER_CLEAR,
}SyncFsmMasterStat;

typedef enum
{
    /**< @brief Sync device as slave in IDLE state */
    SYNC_FSM_SLAVE_IDLE = 0,
    /**< @brief Sync device as slave in Initial state */
    SYNC_FSM_SLAVE_INIT,
    /**< @brief Sync device as slave in PPSin wait state */
    SYNC_FSM_SLAVE_PPSIN_WAIT,
    /**< @brief Sync device as slave in Wait remote timestamp state */
    SYNC_FSM_SLAVE_TS_WAIT,
    /**< @brief Sync device as slave in Update timestamp state */
    SYNC_FSM_SLAVE_UPDATE_TIME,
    /**< @brief Sync device as slave in Clear state */
    SYNC_FSM_SLAVE_CLEAR,
}SyncFsmSlaveStat;

typedef enum
{
    /**< @brief Sync device(sync timer or emac phc) in unknown mode */
    SYNC_UNKNOWN_MODE = 0,
    /**< @brief Sync device(sync timer or emac phc) in Master mode(give time to slave) */
    SYNC_MASTER_MODE,
    /**< @brief Sync device(sync timer or emac phc) in Slave mode(receive time from master) */
    SYNC_SLAVE_MODE,
    /**< @brief Sync device(sync timer or emac phc) in master and slave mode */
    SYNC_DOUBLE_MODE,/* reserved-master plus slave */
}SyncMode;

typedef enum
{
    /**< @brief Sync device type is unknow type，wait for main domain's request */
    UNKNOW_DEVICE = 0,
    /**< @brief Sync device type is maindomain emac phc */
    MAIN_EMAC,
    /**< @brief Sync device type is maindomain sync timer */
    MAIN_TS,
    /**< @brief Sync device type is safetyomain emac phc */
    SAFETY_EMAC,
    /**< @brief Sync device type is safetyomain sync timer */
    SAFETY_TS,
    /**< @brief Sync device type is extern PPS from extern MCU */
    EXTERN_MCU_PPS,
    /**< @brief Sync device type is extern PPS from extern IMU */
    EXTERN_IMU_PPS,
    /**< @brief Sync device type's number */
    MAXMUIM_PPS_SOURCE_TYPE,
}SyncDevice;

typedef enum
{
    /**< @brief Stimer time sync uses step adjustment */
    STIMER_SYNC_NOTIFY_JUMP = 0,
    /**< @brief Stimer time sync servo is unlocked */
    STIMER_SYNC_NOTIFY_UNLOCK,
}StimerSyncNotifyEvent;

/*==================================================================================================
*									   DEFINES AND MACROS
==================================================================================================*/
#define SYNC_OK             (0x00)
#define SYNC_NOT_OK         (0x01)
#define PER_SECOND_NS       (1000000000U)
#define MAX_PAYLOAD_LEN     (84U)
#define MAGICNUM            (0x1BF52U)

/*==================================================================================================
*								 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**< @brief when timer(sync timer or emac phc) as slave, some process data */
struct SyncSlaveData{
    /**< @brief Current sync source device type */
    SyncDevice s32SlaveSrcDev;
    /**< @brief Newest time offset with sync source */
    sint64 s64SLaveTimeDiff;
    /**< @brief Last snapshot by source's pps signal */
    struct TimeUTC tLastSlavePPSSnap;
    /**< @brief Last time from source timer */
    struct TimeUTC tLastSlaveRsvTime;
    /**< @brief Current last receive time from source timer is active */
    sint32 LastTimeIsActive;
    /**< @brief last time sync ppb, now is reserved */
    sint64 LastSyncppb;
};

/**< @brief timer(sync timer or emac phc)'s state */
struct SyncStatus{
    /**< @brief IPC endpoint index */
    sint32 s32EptIndex;
    /**< @brief If timer is master mode  */
    boolean s32IsMaster;
    /**< @brief If timer is slave mode  */
    boolean s32IsSlave;
    /**< @brief this timer's fsm as master mode */
    SyncFsmMasterStat u32Masterfsm;
    /**< @brief this timer's fsm as slave mode */
    SyncFsmSlaveStat u32Slavefsm;
    /**< @brief this timer's sync process important data ad slave mode */
    struct SyncSlaveData tSlavedata;
};

struct TsyncConfig{
    SyncDevice tSyncSource;
    sint32 EptId;
    uint8 EthCtrlIdx;
    uint32 EthChanIdx;
};

struct StimerSyncNotifyInfo{
    /**< @brief Stimer sync notification event */
    StimerSyncNotifyEvent Event;
    /**< @brief Current stimer offset with sync source */
    sint64 OffsetNs;
    /**< @brief Current stimer frequency adjustment value */
    sint64 ppb;
    /**< @brief Current stimer sync status snapshot */
    struct SyncStatus Status;
};

typedef void (*StimerSyncNotifyCallback)(const struct StimerSyncNotifyInfo* NotifyInfo);

/*==================================================================================================
*								 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*									 FUNCTION PROTOTYPES
==================================================================================================*/
#define TSYNC_START_SEC_CODE
#include "Tsync_MemMap.h"

extern void TimeSyncInitial(struct TsyncConfig scfg);
extern void TimeSyncWholeProcess(void);
extern sint32 GetSTimerRunningStatus(struct SyncStatus* TsState);
extern void StimerSyncNotifyRegister(StimerSyncNotifyCallback cb);
extern void RecodeStimerPPSinStatusCallback(void* arg);
extern void RecodeStimerPPSoutStatusCallback(void* arg);

#if STD_ON == SYNC_ETH_PHC_FUNC_WORK
extern void RecodePhcPPSinStatusCallback(void* arg, Dwmac_Ip_TimestampType HwSnapshot);
extern void RecodePhcPPSoutStatusCallback(void* arg);
#endif

#define TSYNC_STOP_SEC_CODE
#include "Tsync_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* HW_SYNC_TIMER_H */