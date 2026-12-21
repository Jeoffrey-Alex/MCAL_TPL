//PRQA S 3408 EOF
/**
*   @file   timesync_phc.c
*
*   @version 1.0.0
*
*   @brief   AUTOSAR timesync - contains the data exported by the timesync module
*   @details Contains the information that will be exported by the module, as requested by Autosar.
*
*   @addtogroup  timesync
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : timesync
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "McalLib.h"
#include "tsync.h"
#include "hw_sync_timer.h"
#include "timesync_internal.h"

#if STD_ON == SYNC_ETH_PHC_FUNC_WORK
#include "Eth.h"
#include "Eth_GeneralTypes.h"
#include "Dwmac_Ip_Types.h"
#endif

#ifdef __cplusplus
extern "C"
{
#endif

/*==================================================================================================
                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
#define PHC_UPDATE_LIMIT_NS         (10000000U)
#define PHC_TIMEOUT_US              (2000000U)
#define PER_NANOSECOND              (1000000000U)
#define PPSOUTPUT_START_LIMIT_NS    (950000000U)

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/
#if STD_ON == SYNC_ETH_PHC_FUNC_WORK
static uint64 sPhcPPSinCounts = 0;
static uint64 sPhcPPSoutCounts = 0;
static struct TimeUTC sPhcPPSCatchTime = {0};
#endif
static uint8 EthCtrlIndex = 0;
static uint32 EthPPSoutChanIndex = 0;

/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/
#define TSYNC_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Tsync_MemMap.h"

struct SyncCtrlInfo sPhcCtrl = {0};

#define TSYNC_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Tsync_MemMap.h"
/*==================================================================================================
                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
                                       LOCAL FUNCTIONS
==================================================================================================*/
#define TSYNC_START_SEC_CODE
#include "Tsync_MemMap.h"

#if STD_ON == SYNC_ETH_PHC_FUNC_WORK

static sint32 PhcPPSinXlate(Eth_ExternPPSCatchType* index){
    //sint32 index;
    if(NULL_PTR == index){
        return SYNC_NOT_OK;
    }
    if (sPhcCtrl.status.tSlavedata.s32SlaveSrcDev == MAIN_EMAC) {
        (*index) = ETH_MAIN_EMAC;
    } else if(sPhcCtrl.status.tSlavedata.s32SlaveSrcDev == MAIN_TS) {
        (*index) = ETH_MAIN_STIMER;
    } else if(sPhcCtrl.status.tSlavedata.s32SlaveSrcDev == EXTERN_MCU_PPS) {
        (*index) = ETH_MCU_PPS_PAD;
    } else if(sPhcCtrl.status.tSlavedata.s32SlaveSrcDev == EXTERN_IMU_PPS) {
        (*index) = ETH_IMU_PAD;
    }else if(sPhcCtrl.status.tSlavedata.s32SlaveSrcDev == SAFETY_TS){
        (*index) = ETH_SAFETY_STIMER;
    } else {
        return SYNC_NOT_OK;
    }
    return SYNC_OK;
}
#endif

#define TSYNC_STOP_SEC_CODE
#include "Tsync_MemMap.h"

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define TSYNC_START_SEC_CODE
#include "Tsync_MemMap.h"

#if STD_ON == SYNC_ETH_PHC_FUNC_WORK
void RecodePhcPPSinStatusCallback(void* arg, Dwmac_Ip_TimestampType HwSnapshot) {
    /* store phc ppsin snapshot */
    sPhcPPSCatchTime.Sec = HwSnapshot.secondsHi;
    sPhcPPSCatchTime.Sec <<= 32;
    sPhcPPSCatchTime.Sec = sPhcPPSCatchTime.Sec | HwSnapshot.seconds;
    sPhcPPSCatchTime.SubSec = HwSnapshot.nanoseconds;
    sPhcPPSinCounts++;
}

void RecodePhcPPSoutStatusCallback(void* arg) {
    sPhcPPSoutCounts++;
}
#endif

#if STD_ON == SYNC_ETH_PHC_FUNC_WORK
static sint32 PhcCatchPPSSignalEnable(uint8 CtrlIdx){
    Std_ReturnType ret;
    Eth_ExternPPSCatchType index;
    if (E_OK != PhcPPSinXlate(&index)) {
        return SYNC_NOT_OK;
    }

    ret = Eth_CatchInputPPSConfig(CtrlIdx, index, TRUE);

    if(ret != E_OK){
        return SYNC_NOT_OK;
    }

    return SYNC_OK;
}

static sint32 PhcCatchPPSSignalDisable(uint8 CtrlIdx){
    Std_ReturnType ret;
    ret = Eth_CatchInputPPSConfig(CtrlIdx, 0, FALSE);
    if(ret != E_NOT_OK){
        return SYNC_NOT_OK;
    }
    return SYNC_OK;
}

static sint32 PhcPPSoutEnable(uint8 CtrlIdx, uint32 ChId){
    Std_ReturnType ret;
    Eth_TimeStampType StartTime = {0};
    Eth_TimeStampType PeriodTime = {0};
    Eth_TimeStampQualType TimeQualPtr = {0};

    PeriodTime.seconds = 1;
    PeriodTime.nanoseconds = 0;
    PeriodTime.secondsHi = 0;
    ret = Eth_GetCurrentTime(CtrlIdx, &TimeQualPtr, &StartTime);
    if(ret != E_OK){
        return SYNC_NOT_OK;
    }

    StartTime.secondsHi = 0;
    if (StartTime.nanoseconds > PPSOUTPUT_START_LIMIT_NS) {
        StartTime.seconds += 2;
    } else {
        StartTime.seconds += 1;
    }

    StartTime.nanoseconds = 0;
    ret = Eth_PPSOutputConfig(CtrlIdx, ChId, TRUE, StartTime, PeriodTime);
    if(ret != E_OK){
        return SYNC_NOT_OK;
    }
    return SYNC_OK;
}

static sint32 PhcPPSoutDisable(uint8 CtrlIdx, uint32 ChId){
    Std_ReturnType ret;
    Eth_TimeStampType StartTime = {0};
    Eth_TimeStampType PeriodTime = {0};
    ret = Eth_PPSOutputConfig(CtrlIdx, ChId, FALSE, StartTime, PeriodTime);
    if(ret != E_OK){
        tsync_error_printf("Close PHC PPSout fail\n");
        return SYNC_NOT_OK;
    }else{
        tsync_error_printf("Close PHC PPSout Success\n");
    }
    return SYNC_OK;
}

static sint32 PhcSetOffset(sint64 Offset){
    sint64 second;
    uint32 nanosecond;
    Std_ReturnType ret;

    Eth_TimeIntDiffType TimeOffsetPtr;
    Eth_RateRatioType RateRatioPtr = {0};
    TimeOffsetPtr.sign = TRUE;
    if(Offset < 0){
        TimeOffsetPtr.sign = FALSE;
        Offset = -Offset;
    }
    second = Offset / PER_SECOND_NS;
    nanosecond = Offset % PER_SECOND_NS;

	TimeOffsetPtr.diff.secondsHi = 0xFFFF & (second >> 32);
	TimeOffsetPtr.diff.seconds = second & 0xFFFFFFFF;
	TimeOffsetPtr.diff.nanoseconds = nanosecond;

    ret = Eth_SetCorrectionTime(EthCtrlIndex, &TimeOffsetPtr, &RateRatioPtr);
    if (ret != E_OK) {
        return SYNC_NOT_OK;
    }

    return SYNC_OK;
}

sint32 GetPhcCurrentTime(struct TimeUTC* PhcTime){
    Std_ReturnType ret;
    Eth_TimeStampQualType TimeQualPtr = {0};
    Eth_TimeStampType TimeStampPtr = {0};
    ret = Eth_GetCurrentTime(EthCtrlIndex, &TimeQualPtr, &TimeStampPtr);
    if(ret != E_OK){
        return SYNC_NOT_OK;
    }
    PhcTime->Sec = TimeStampPtr.secondsHi;
    PhcTime->Sec <<= 32;
    PhcTime->Sec = PhcTime->Sec | TimeStampPtr.seconds;
    PhcTime->SubSec = TimeStampPtr.nanoseconds;
    return SYNC_OK;
}

uint64 GetPhcPPSinCount(void) {
    return sPhcPPSinCounts;
}

uint64 GetPhcPPSoutCount(void) {
    return sPhcPPSoutCounts;
}

static struct TimeUTC GetPhcPPSinTime(void){
    return sPhcPPSCatchTime;
}

void PhcStatusInitial(uint32 EptIndex, SyncDevice tSyncSource){
    sPhcCtrl.FirstSyncFlag = 1;
    sPhcCtrl.LastPPSinCount = 0;
    sPhcCtrl.LastPPSoutCount = 0;
    sPhcCtrl.TargetPPSoutTimeoutUs = 0;
    sPhcCtrl.TargetPPSinTimeoutUs = 0;
    sPhcCtrl.UpdateIllegalCount = 0;
    sPhcCtrl.status.s32EptIndex = EptIndex;
    sPhcCtrl.status.s32IsMaster = FALSE;
    sPhcCtrl.status.s32IsSlave = FALSE;
    sPhcCtrl.status.u32Masterfsm = SYNC_FSM_MASTER_IDLE;
    sPhcCtrl.status.u32Slavefsm = SYNC_FSM_SLAVE_IDLE;
    sPhcCtrl.status.tSlavedata.s32SlaveSrcDev = tSyncSource;
}

SyncFsmMasterStat GetPhcSyncMasterFsm(void){
    return sPhcCtrl.status.u32Masterfsm;
}

SyncFsmSlaveStat GetPhcSyncSlaveFsm(void){
    return sPhcCtrl.status.u32Slavefsm;
}

void PhcMasterFsmSwitch(SyncFsmMasterStat state) {
    sPhcCtrl.status.u32Masterfsm = state;
    if(state == SYNC_FSM_MASTER_LOCK){
        sPhcCtrl.TargetPPSoutTimeoutUs = PHC_TIMEOUT_US + Mcal_GetCurrTime(TIME_USEC);
    }
}

void PhcSlaveFsmSwitch(SyncFsmSlaveStat state) {
    sPhcCtrl.status.u32Slavefsm = state;
    if((state == SYNC_FSM_SLAVE_PPSIN_WAIT) ||
        (state == SYNC_FSM_SLAVE_TS_WAIT)){
        sPhcCtrl.TargetPPSinTimeoutUs = PHC_TIMEOUT_US + Mcal_GetCurrTime(TIME_USEC);
    }
}

sint32 PhcSyncSlaveInitial(void) {
    int ret = SYNC_OK;
    /* enable Phc pps in */
    ret = PhcCatchPPSSignalEnable(EthCtrlIndex);
    if (ret == SYNC_OK) {
        sPhcCtrl.FirstSyncFlag = 1;
        sPhcCtrl.UpdateIllegalCount = 0;
        sPhcCtrl.LastPPSinCount = GetPhcPPSinCount();
        PhcSlaveFsmSwitch(SYNC_FSM_SLAVE_PPSIN_WAIT);
        return SYNC_OK;
    } else {
        PhcSlaveFsmSwitch(SYNC_FSM_SLAVE_IDLE);
        return SYNC_NOT_OK;
    }
}

sint32 PhcSyncSlaveUnitial(void) {
    int ret = 0;
    PhcCatchPPSSignalDisable(EthCtrlIndex);
    memset((void*)&sPhcCtrl.status.tSlavedata, 0, sizeof(struct SyncSlaveData));
    return ret;
}

SyncDevice GetPhcSlaveSource(void){
    return sPhcCtrl.status.tSlavedata.s32SlaveSrcDev;
}

void SetPhcSlaveSource(SyncDevice type){
    sPhcCtrl.status.tSlavedata.s32SlaveSrcDev = type;
}

SyncFsmSlaveStat GetPhcSlaveFSMState(void){
    return sPhcCtrl.status.u32Slavefsm;
}

SyncFsmMasterStat GetPhcMasterFSMState(void){
    return sPhcCtrl.status.u32Masterfsm;
}

void ClearPhcSlaveData(void){
    memset((char*)&sPhcCtrl.status.tSlavedata , 0 ,sizeof(struct SyncSlaveData));
}

sint64 GetPhcSlaveTimediff(void){
    return sPhcCtrl.status.tSlavedata.s64SLaveTimeDiff;
}
struct TimeUTC GetPhcLastSlavePPSSnap(void){
    return sPhcCtrl.status.tSlavedata.tLastSlavePPSSnap;
}
void SetPhcLastSlavePPSSnap(struct TimeUTC time){
    sPhcCtrl.status.tSlavedata.tLastSlavePPSSnap.Sec = time.Sec;
    sPhcCtrl.status.tSlavedata.tLastSlavePPSSnap.SubSec = time.SubSec;
}
struct TimeUTC GetPhcLastSlaveRsvTime(void){
    return sPhcCtrl.status.tSlavedata.tLastSlaveRsvTime;
}
sint64 GetPhcLastPPB(void){
    return sPhcCtrl.status.tSlavedata.LastSyncppb;
}
static sint32 PhcMasterModeEnable(void) {
    sPhcCtrl.LastPPSoutCount = GetPhcPPSoutCount();
    return (PhcPPSoutEnable(EthCtrlIndex, EthPPSoutChanIndex));
}

static boolean CatchPhcPPSinSuccess(void){
    uint64 CurrentCount;
    CurrentCount = GetPhcPPSinCount();
    if(sPhcCtrl.LastPPSinCount != CurrentCount){
        sPhcCtrl.LastPPSinCount = CurrentCount;
        return TRUE;
    }
    return FALSE;
}

static sint32 WaitPhcPPSinProcess(void){
    sint32 ret;
    struct TimeUTC time = {0};
    if(FALSE == CatchPhcPPSinSuccess()){
        /* check timeout */
        if((sPhcCtrl.TargetPPSinTimeoutUs != 0) &&
            (sPhcCtrl.TargetPPSinTimeoutUs <= Mcal_GetCurrTime(TIME_USEC))){
                tsync_error_printf("Waring, PHC Catch PPSIN timeout?\n");
                PhcSlaveFsmSwitch(SYNC_FSM_SLAVE_PPSIN_WAIT);
            return SYNC_NOT_OK;
        }
        return SYNC_OK;
    }
    time = GetPhcPPSinTime();
    /* catch success, then recode snapshot */
    sPhcCtrl.status.tSlavedata.tLastSlavePPSSnap.Sec = time.Sec;
    sPhcCtrl.status.tSlavedata.tLastSlavePPSSnap.SubSec = time.SubSec;
    tsync_info_printf("PHC Catch PPSin Local time is %lld s-%lu ns\n", time.Sec, time.SubSec);
    if (sPhcCtrl.status.tSlavedata.s32SlaveSrcDev != SAFETY_TS) {
        sPhcCtrl.status.tSlavedata.LastTimeIsActive = 0;
        ret = SyncRemoteTimeReqSend(sPhcCtrl.status.tSlavedata.s32SlaveSrcDev);
        if (ret != SYNC_OK) {
            PhcSlaveFsmSwitch(SYNC_FSM_SLAVE_PPSIN_WAIT);
            return SYNC_NOT_OK;
        }
    }
    PhcSlaveFsmSwitch(SYNC_FSM_SLAVE_TS_WAIT);
    return SYNC_OK;
}

static sint32 WaitPhcRemoteSrcTime(void){
    struct TimeSpec StimerTime;
    /* check src timeout */
    if(sPhcCtrl.status.tSlavedata.s32SlaveSrcDev == SAFETY_TS){
        /* read safety stimer current time api to update source time */
        StimerTime = GetCurrentSyncTime();
        sPhcCtrl.status.tSlavedata.tLastSlaveRsvTime.Sec = StimerTime.UtcTime.Sec;
        sPhcCtrl.status.tSlavedata.tLastSlaveRsvTime.SubSec = StimerTime.UtcTime.SubSec;
        sPhcCtrl.status.tSlavedata.LastTimeIsActive = 1;
    }
    if(0 == sPhcCtrl.status.tSlavedata.LastTimeIsActive){
        if((sPhcCtrl.TargetPPSinTimeoutUs != 0) &&
            (sPhcCtrl.TargetPPSinTimeoutUs <= Mcal_GetCurrTime(TIME_USEC))){
            SyncRemoteTimeReqClear(sPhcCtrl.status.tSlavedata.s32SlaveSrcDev);
            tsync_error_printf("PHC Waring, Wait Source time timeout?\n");
            PhcSlaveFsmSwitch(SYNC_FSM_SLAVE_PPSIN_WAIT);
            return SYNC_NOT_OK;
        }
        return SYNC_OK;
    }

    PhcSlaveFsmSwitch(SYNC_FSM_SLAVE_UPDATE_TIME);
    return SYNC_OK;
}

static sint32 UpdatePhcTime(void){
    sint64 DiffNs, SnapNs, RemoteNs;
    sint64 TempDiffNs;
    struct TimeUTC RemoteUTCTime;
    tsync_info_printf("Phc Rsv Source time is %llds-%uns\n",
                sPhcCtrl.status.tSlavedata.tLastSlaveRsvTime.Sec,
                sPhcCtrl.status.tSlavedata.tLastSlaveRsvTime.SubSec);
    SnapNs = tmvtotime64(sPhcCtrl.status.tSlavedata.tLastSlavePPSSnap);
    RemoteUTCTime.Sec = sPhcCtrl.status.tSlavedata.tLastSlaveRsvTime.Sec;
    RemoteUTCTime.SubSec = 0;
    RemoteNs = tmvtotime64(RemoteUTCTime);

    TempDiffNs = RemoteNs - SnapNs;
    DiffNs = TempDiffNs;
    sPhcCtrl.status.tSlavedata.s64SLaveTimeDiff = DiffNs;

    if (TempDiffNs < 0) {
        TempDiffNs = -TempDiffNs;
    }
    tsync_info_printf("PHC Time offset is %lld ns\n", DiffNs);
    if ((0 == sPhcCtrl.FirstSyncFlag) && (TempDiffNs >= PHC_UPDATE_LIMIT_NS)) {
        tsync_error_printf("PHC Time diff[%lld] outrange[%u], Update Error Count[%d]\n",
                        DiffNs, PHC_UPDATE_LIMIT_NS, sPhcCtrl.UpdateIllegalCount);
        if(++sPhcCtrl.UpdateIllegalCount >= MAX_UPDATE_CHECK_NUM){
            tsync_error_printf("PHC Reach Outrange Limit, will update time\n", sPhcCtrl.UpdateIllegalCount);
            PhcSetOffset(DiffNs);
            sPhcCtrl.UpdateIllegalCount = 0;
        }
    } else {
        PhcSetOffset(DiffNs);
        sPhcCtrl.UpdateIllegalCount = 0;
        if(0 != sPhcCtrl.FirstSyncFlag){
            sPhcCtrl.FirstSyncFlag = 0;
        }
    }

    sPhcCtrl.status.tSlavedata.LastTimeIsActive = 0;
    sPhcCtrl.TargetPPSinTimeoutUs = 0;
    PhcSlaveFsmSwitch(SYNC_FSM_SLAVE_PPSIN_WAIT);

    return SYNC_OK;
}

static sint32 ClearPhcSyncFsm(void){
    PhcSyncSlaveUnitial();
    sPhcCtrl.UpdateIllegalCount = 0;
    sPhcCtrl.FirstSyncFlag = 0;
    sPhcCtrl.TargetPPSinTimeoutUs = 0;
    PhcSlaveFsmSwitch(SYNC_FSM_SLAVE_IDLE);
    return SYNC_OK;
}

static void PhcMasterPPSoutCheck(void) {
    uint64 count = GetPhcPPSoutCount();
    if(sPhcCtrl.LastPPSoutCount != count){
        sPhcCtrl.LastPPSoutCount = count;
        PhcMasterFsmSwitch(SYNC_FSM_MASTER_LOCK);
    }else{
        /* check ppsout timeout */
        if((sPhcCtrl.TargetPPSoutTimeoutUs != 0)
            && (sPhcCtrl.TargetPPSoutTimeoutUs <= Mcal_GetCurrTime(TIME_USEC)))
        {
            tsync_error_printf("PHC Catch PPSout irq Timeout? reset ppsout again\n");
            PhcMasterFsmSwitch(SYNC_FSM_MASTER_WORK);
        }
    }
}

sint32 Phc_fsm_ctrl(uint32 cmd, void* arg) {
    uint32* FsmStatus;
    switch(cmd){
        /* the following is master fsm */
        case MASTER_FSM_STATUS_GET:
            if(NULL_PTR == arg){
                return SYNC_NOT_OK;
            }
            FsmStatus = (uint32*)arg;
            (*FsmStatus) = GetPhcSyncMasterFsm();
            break;
        case MASTER_FSM_WORK_HANDLE:
            PhcMasterModeEnable();
            PhcMasterFsmSwitch(SYNC_FSM_MASTER_LOCK);
	        break;
        case MASTER_FSM_LOCK_HANDLE:
            /* todo list: check pps out raise timeout */
            PhcMasterPPSoutCheck();
            break;
        case MASTER_FSM_CLEAR_HANDLE:
            sPhcCtrl.status.s32IsMaster = FALSE;
            sPhcCtrl.TargetPPSoutTimeoutUs = 0;
            PhcPPSoutDisable(EthCtrlIndex, EthPPSoutChanIndex);
            PhcMasterFsmSwitch(SYNC_FSM_MASTER_IDLE);
            break;
        /* the following is slave fsm */
        case SLAVE_FSM_STATUS_GET:
            if(NULL_PTR == arg){
                return SYNC_NOT_OK;
            }
            FsmStatus = (uint32*)arg;
            (*FsmStatus) = GetPhcSyncSlaveFsm();
            break;
        case SLAVE_FSM_INITIAL:
            PhcSyncSlaveInitial();
            break;
        case SLAVE_FSM_CATCH_PPSIN:
            WaitPhcPPSinProcess();
            break;
        case SLAVE_FSM_WAIT_REMOTE_TIME:
            WaitPhcRemoteSrcTime();
            break;
        case SLAVE_FSM_UPDATE_LOCAL_TIME:
            UpdatePhcTime();
            break;
        case SLAVE_FSM_CLEAR_HANDLE:
            ClearPhcSyncFsm();
            break;
        default:
            break;
    }

    return SYNC_OK;
}

static sint32 PhcCfgMsgHandle(SyncMode mode, SyncDevice SrcDevice){
    switch(mode){
        case SYNC_MASTER_MODE:
            sPhcCtrl.status.s32IsMaster = TRUE;
            sPhcCtrl.status.s32IsSlave = FALSE;
            PhcMasterFsmSwitch(SYNC_FSM_MASTER_WORK);
            PhcSlaveFsmSwitch(SYNC_FSM_SLAVE_IDLE);
            break;
        case SYNC_SLAVE_MODE:
            if((SrcDevice == UNKNOW_DEVICE)
                || (SrcDevice >= MAXMUIM_PPS_SOURCE_TYPE)
                || (SrcDevice == SAFETY_EMAC)){
                tsync_error_printf("PHC Source device[%d] is illegal\n", SrcDevice);
                return SYNC_NOT_OK;
            }
            tsync_error_printf("we will set Phc slave mode, src device is %d\n", SrcDevice);
            ClearPhcSlaveData();
            SetPhcSlaveSource(SrcDevice);
            sPhcCtrl.status.s32IsSlave = TRUE;
            sPhcCtrl.status.s32IsMaster = FALSE;
            PhcMasterFsmSwitch(SYNC_FSM_MASTER_IDLE);
            PhcSlaveFsmSwitch(SYNC_FSM_SLAVE_INIT);
            break;
        case SYNC_DOUBLE_MODE:
        case SYNC_UNKNOWN_MODE:
            sPhcCtrl.status.s32IsSlave = FALSE;
            sPhcCtrl.status.s32IsMaster = FALSE;
            ClearPhcSlaveData();
            PhcMasterFsmSwitch(SYNC_FSM_MASTER_IDLE);
            PhcSlaveFsmSwitch(SYNC_FSM_SLAVE_IDLE);
            break;
        default:
            return SYNC_NOT_OK;
    }

    return SYNC_OK;
}

static sint32 PhcHandleReplyTime(SyncDevice device, struct TimeSpec* ReplyTime){
    if((sPhcCtrl.status.tSlavedata.s32SlaveSrcDev == device)
        && (sPhcCtrl.status.s32IsSlave == TRUE)
        && (sPhcCtrl.status.u32Slavefsm == SYNC_FSM_SLAVE_TS_WAIT))
    {
        sPhcCtrl.status.tSlavedata.tLastSlaveRsvTime.Sec = ReplyTime->UtcTime.Sec;
        sPhcCtrl.status.tSlavedata.tLastSlaveRsvTime.SubSec = ReplyTime->UtcTime.SubSec;
        sPhcCtrl.status.tSlavedata.LastTimeIsActive = 1;
    }

    return SYNC_OK;
}

sint32 Phc_ipc_ctrl(uint32 cmd, void* arg){
    sint32 ret;
    struct IoctlCfgType* cfg;
    struct IoctlReplyTime* ReplyTime;
    switch(cmd){
        case IPC_CFG_MSG_HANDLE:
            cfg = (struct IoctlCfgType*)arg;
            ret = PhcCfgMsgHandle(cfg->DeviceSyncType, cfg->SrcDevice);
            if(ret != SYNC_OK){
                return SYNC_NOT_OK;
            }
            break;
        case IPC_CFG_REPLY_STIMER_TIME:
            ReplyTime = (struct IoctlReplyTime*)arg;
            PhcHandleReplyTime(MAIN_TS, &ReplyTime->ClockTime);
            break;
        case IPC_CFG_REPLY_ETH_TIME:
            ReplyTime = (struct IoctlReplyTime*)arg;
            PhcHandleReplyTime(MAIN_EMAC, &ReplyTime->ClockTime);
            break;
        case IPC_CFG_HALT_HANDLE:
            sPhcCtrl.status.s32IsSlave = FALSE;
            sPhcCtrl.status.s32IsMaster = FALSE;
            PhcMasterFsmSwitch(SYNC_FSM_MASTER_CLEAR);
            PhcSlaveFsmSwitch(SYNC_FSM_SLAVE_CLEAR);
            ClearPhcSlaveData();
            break;
        default:
            return SYNC_NOT_OK;
    }

    return SYNC_OK;
}
#endif

void SyncPhcInitial(uint8 CtrlIdx, uint32 ChanIdx){
    EthCtrlIndex = CtrlIdx;
    EthPPSoutChanIndex = ChanIdx;
}

#define TSYNC_STOP_SEC_CODE
#include "Tsync_MemMap.h"

#ifdef __cplusplus
}
#endif