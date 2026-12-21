/**
*	@file	 timesync_internal.h
*	@implements timesync_internal.h_Artifact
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

#ifndef TIMESYNC_INTERNAL_H
#define TIMESYNC_INTERNAL_H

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
#include "tsync.h"
#include "hw_sync_timer.h"
#include "Tsync_Cfg.h"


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
#define IOCTL_MAGICNUM                      (0x1000U)
/* the following is fsm ioctl command list */
#define SLAVE_FSM_STATUS_GET                (IOCTL_MAGICNUM + 0U)
#define SLAVE_FSM_INITIAL                   (IOCTL_MAGICNUM + 1U)
#define SLAVE_FSM_CATCH_PPSIN               (IOCTL_MAGICNUM + 2U)
#define SLAVE_FSM_WAIT_REMOTE_TIME          (IOCTL_MAGICNUM + 3U)
#define SLAVE_FSM_UPDATE_LOCAL_TIME         (IOCTL_MAGICNUM + 4U)
#define SLAVE_FSM_CLEAR_HANDLE              (IOCTL_MAGICNUM + 5U)

#define MASTER_FSM_STATUS_GET               (IOCTL_MAGICNUM + 30U)
#define MASTER_FSM_WORK_HANDLE              (IOCTL_MAGICNUM + 31U)
#define MASTER_FSM_LOCK_HANDLE              (IOCTL_MAGICNUM + 32U)
#define MASTER_FSM_CLEAR_HANDLE             (IOCTL_MAGICNUM + 33U)

/* the following is ipc ioctl command list */
#define IOCTL_IPC_MAGICNUM                  (0x2000U)
#define IPC_CFG_MSG_HANDLE                  (IOCTL_IPC_MAGICNUM + 0U)
#define IPC_CFG_REPLY_ETH_TIME              (IOCTL_IPC_MAGICNUM + 1U)
#define IPC_CFG_REPLY_STIMER_TIME           (IOCTL_IPC_MAGICNUM + 2U)
#define IPC_CFG_HALT_HANDLE                 (IOCTL_IPC_MAGICNUM + 3U)
/*==================================================================================================
*									   DEFINES AND MACROS
==================================================================================================*/
#define MAX_CLOCK_NUM               (2)
#define MAX_UPDATE_CHECK_NUM        (3U)

#define TSYNC_LOG_LEVEL_ERROR   (0)
#define TSYNC_LOG_LEVEL_INFO    (1)
#define TSYNC_LOG_LEVEL_DEBUG   (2)

#if SYNC_LOG_CONFIG == STD_ON
#define tsync_error_printf(fmt, ...) do { if(sPrintfCtrl >= TSYNC_LOG_LEVEL_ERROR) { (void)printf("[TSYNC][ERROR] " fmt, ##__VA_ARGS__); } } while(0)
#define tsync_info_printf(fmt, ...) do { if(sPrintfCtrl >= TSYNC_LOG_LEVEL_INFO) { (void)printf("[TSYNC][INFO] " fmt, ##__VA_ARGS__); } } while(0)
#define tsync_debug_printf(fmt, ...) do { if(sPrintfCtrl >= TSYNC_LOG_LEVEL_DEBUG) { (void)printf("[TSYNC][DEBUG] " fmt, ##__VA_ARGS__); } } while(0)
#else
#define tsync_error_printf(fmt, ...) (void)0
#define tsync_info_printf(fmt, ...) (void)0
#define tsync_debug_printf(fmt, ...) (void)0
#endif

/*==================================================================================================
*								 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
struct SyncCtrlInfo{
    uint64 LastPPSinCount;
    sint64 TargetPPSinTimeoutUs;
    uint64 LastPPSoutCount;
    sint64 TargetPPSoutTimeoutUs;
    uint32 UpdateIllegalCount;
    uint32 FirstSyncFlag;
    struct SyncStatus status;
};

typedef sint32(*ioctl_cb)(uint32 cmd, void* arg);

struct SyncClock {
    const char name[30];
    const SyncDevice DeviceType;
    const ioctl_cb fsm_ioctl;
    const ioctl_cb ipc_ioctl;
};

struct IoctlCfgType{
    SyncMode DeviceSyncType;
    SyncDevice SrcDevice;
};
struct IoctlReplyTime{
    struct TimeSpec ClockTime;
};
/*==================================================================================================
*								 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
sint32 stimer_fsm_ctrl(uint32 cmd, void* arg);
sint32 stimer_ipc_ctrl(uint32 cmd, void* arg);

#if STD_ON == SYNC_ETH_PHC_FUNC_WORK
sint32 Phc_fsm_ctrl(uint32 cmd, void* arg);
sint32 Phc_ipc_ctrl(uint32 cmd, void* arg);
#endif

extern int sPrintfCtrl;

/*==================================================================================================
*									 FUNCTION PROTOTYPES
==================================================================================================*/
#define TSYNC_START_SEC_CODE
#include "Tsync_MemMap.h"

/* the following is stimer func */
uint64 GetStimerPPSinCount(void);
uint64 GetStimerPPSoutCount(void);
void StimerStatusInitial(uint32 EptIndex, SyncDevice tSyncSource);
sint32 StimerSyncSlaveUnitial(void);


SyncFsmSlaveStat GetStimerSlaveFSMState(void);
SyncFsmMasterStat GetStimerMasterFSMState(void);
void ClearStimerSlaveData(void);

SyncDevice GetStimerSlaveSource(void);
sint64 GetStimerSlaveTimediff(void);
struct TimeUTC GetStimerLastSlavePPSSnap(void);
struct TimeUTC GetStimerLastSlaveRsvTime(void);
sint32 GetStimerLastTimeIsActive(void);
sint64 GetStimerLastPPB(void);

void SetStimerSlaveSource(SyncDevice type);
void SetStimerLastSlavePPSSnap(struct TimeUTC utime);

sint32 SyncRemoteTimeReqSend(SyncDevice StimerSource);
void SyncRemoteTimeReqClear(SyncDevice StimerSource);

/* the following is phc func */
void SyncPhcInitial(uint8 CtrlIdx, uint32 ChanIdx);

#if STD_ON == SYNC_ETH_PHC_FUNC_WORK
sint32 GetPhcCurrentTime(struct TimeUTC* PhcTime);
#else

#endif


#define TSYNC_STOP_SEC_CODE
#include "Tsync_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* TIMESYNC_INTERNAL_H */
