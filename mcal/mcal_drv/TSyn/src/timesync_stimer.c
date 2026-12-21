//PRQA S 3408,3415,2024 EOF
/**
*   @file   timesync_stimer.c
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

#ifdef __cplusplus
extern "C"
{
#endif

/*==================================================================================================
                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
typedef enum{
    SERVO_UNLOCKED = 0,
    SERVO_JUMP,
    SERVO_LOCKED,
}eStimerServoState;

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
#define STIMER_FREQ_EST_INTERVAL_NS     (53333333ULL)
#define STIMER_FREQ_EST_MARGIN_DIV      (1000ULL)
#define STIMER_SERVO_KP_NUM             (7LL)
#define STIMER_SERVO_KI_NUM             (3LL)
#define STIMER_SERVO_GAIN_DEN           (10LL)

#define STIMER_PPSOUT_TIMEOUT_US        (2000000U)
#define STIMER_PPSIN_TIMEOUT_US         (1200000U)
#define STIMER_WAITTIME_TIMEOUT_US      (900000U)
#define STIMER_START_LIMIT_NS           (950000000U)
/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/
static uint64 sStimerPPSinCounts = 0;
//static struct TimeSpec LastStimerPPSinSnapshot = {0};
static uint64 sStimerPPSoutCounts = 0;
static sint64 sStimerServoOffset[2] = {0};
static sint64 sStimerServoSnapNs[2] = {0};
static sint64 sStimerServoDriftPpb = 0;
static uint32 sStimerServoCount = 0;
static StimerSyncNotifyCallback sStimerSyncNotifyCb = NULL_PTR;

/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/
#define TSYNC_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Tsync_MemMap.h"

//struct SyncStatus sStimerCtrl.status = {0};
struct SyncCtrlInfo sStimerCtrl = {0};

#define TSYNC_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Tsync_MemMap.h"
/*==================================================================================================
                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
static void StimerFreqOffsetAdjustReset(void);

/*==================================================================================================
                                       LOCAL FUNCTIONS
==================================================================================================*/
#define TSYNC_START_SEC_CODE
#include "Tsync_MemMap.h"

static ExternPPSType StimerPPSinXlate(void){
    sint32 index;
    if (sStimerCtrl.status.tSlavedata.s32SlaveSrcDev == MAIN_EMAC) {
        index = (sint32)SAFETY_EXTERN_MAIN_EMAC_PPS;
    } else if(sStimerCtrl.status.tSlavedata.s32SlaveSrcDev == MAIN_TS) {
        index = (sint32)SAFETY_EXTERN_MAIN_TS_PPS;
    } else if(sStimerCtrl.status.tSlavedata.s32SlaveSrcDev == EXTERN_MCU_PPS) {
        index = (sint32)SAFETY_EXTERN_SAFETY_IMU_PPS;
    } else if(sStimerCtrl.status.tSlavedata.s32SlaveSrcDev == EXTERN_IMU_PPS) {
        index = (sint32)SAFETY_EXTERN_SAFETY_MCU_PPS;
    }else if(sStimerCtrl.status.tSlavedata.s32SlaveSrcDev == SAFETY_EMAC){
        index = (sint32)SAFETY_EXTERN_SAFETY_EMAC_PPS;
    } else {
        index = -1;
    }
    return (ExternPPSType)index;
}

#define TSYNC_STOP_SEC_CODE
#include "Tsync_MemMap.h"

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define TSYNC_START_SEC_CODE
#include "Tsync_MemMap.h"

uint64 GetStimerPPSinCount(void) {
    return sStimerPPSinCounts;
}

uint64 GetStimerPPSoutCount(void) {
    return sStimerPPSoutCounts;
}

static void StimerSyncNotify(StimerSyncNotifyEvent Event, sint64 OffsetNs, sint64 Ppb)
{
    struct StimerSyncNotifyInfo NotifyInfo;

    if(NULL_PTR == sStimerSyncNotifyCb){
        return;
    }

    NotifyInfo.Event = Event;
    NotifyInfo.OffsetNs = OffsetNs;
    NotifyInfo.ppb = Ppb;
    (void)memcpy((void*)&NotifyInfo.Status, (void*)&sStimerCtrl.status, sizeof(struct SyncStatus));
    sStimerSyncNotifyCb(&NotifyInfo);
}

void StimerSyncNotifyRegister(StimerSyncNotifyCallback cb)
{
    sStimerSyncNotifyCb = cb;
}

void RecodeStimerPPSinStatusCallback(void* arg) {
    sStimerPPSinCounts++;
}

void RecodeStimerPPSoutStatusCallback(void* arg) {
    sStimerPPSoutCounts++;
}

void StimerStatusInitial(uint32 EptIndex, SyncDevice tSyncSource){
    sStimerCtrl.FirstSyncFlag = 1;
    sStimerCtrl.LastPPSinCount = 0;
    sStimerCtrl.LastPPSoutCount = 0;
    sStimerCtrl.TargetPPSoutTimeoutUs = 0;
    sStimerCtrl.TargetPPSinTimeoutUs = 0;
    sStimerCtrl.status.s32EptIndex = (sint32)EptIndex;
    sStimerCtrl.status.s32IsMaster = FALSE;
    sStimerCtrl.status.s32IsSlave = FALSE;
    sStimerCtrl.status.u32Masterfsm = SYNC_FSM_MASTER_IDLE;
    sStimerCtrl.status.u32Slavefsm = SYNC_FSM_SLAVE_IDLE;
    sStimerCtrl.status.tSlavedata.s32SlaveSrcDev = tSyncSource;
}

static SyncFsmMasterStat GetStimerSyncMasterFsm(void){
    return sStimerCtrl.status.u32Masterfsm;
}

static SyncFsmSlaveStat GetStimerSyncSlaveFsm(void){
    return sStimerCtrl.status.u32Slavefsm;
}

static void StimerMasterFsmSwitch(SyncFsmMasterStat state) {
    sStimerCtrl.status.u32Masterfsm = state;
    if(state == SYNC_FSM_MASTER_LOCK){
        sStimerCtrl.TargetPPSoutTimeoutUs = (sint64)(STIMER_PPSOUT_TIMEOUT_US + Mcal_GetCurrTime(TIME_USEC));
    }
}

static void StimerSlaveFsmSwitch(SyncFsmSlaveStat state) {
    sStimerCtrl.status.u32Slavefsm = state;
    if(state == SYNC_FSM_SLAVE_PPSIN_WAIT){
        sStimerCtrl.TargetPPSinTimeoutUs = (sint64)(STIMER_PPSIN_TIMEOUT_US + Mcal_GetCurrTime(TIME_USEC));
    }else if (state == SYNC_FSM_SLAVE_TS_WAIT){
        sStimerCtrl.TargetPPSinTimeoutUs = (sint64)(STIMER_WAITTIME_TIMEOUT_US + Mcal_GetCurrTime(TIME_USEC));
    }else{
        /* nothing todo */
    }
}

static sint32 StimerSyncSlaveInitial(void) {
    int ret;
    /* enable stimer pps in */
    ret = StimerEnablePPSin(StimerPPSinXlate());
    if (ret == SYNC_OK) {
        sStimerCtrl.FirstSyncFlag = 1;
        sStimerCtrl.LastPPSinCount = GetStimerPPSinCount();
        StimerFreqOffsetAdjustReset();
        StimerSlaveFsmSwitch(SYNC_FSM_SLAVE_PPSIN_WAIT);
        return SYNC_OK;
    } else {
        StimerSlaveFsmSwitch(SYNC_FSM_SLAVE_IDLE);
        return SYNC_NOT_OK;
    }
}

sint32 StimerSyncSlaveUnitial(void) {
    int ret = 0;
    StimerDisablePPSin();
    (void)memset((void*)&sStimerCtrl.status.tSlavedata, 0, sizeof(struct SyncSlaveData));
    return ret;
}

SyncDevice GetStimerSlaveSource(void){
    return sStimerCtrl.status.tSlavedata.s32SlaveSrcDev;
}

void SetStimerSlaveSource(SyncDevice type){
    sStimerCtrl.status.tSlavedata.s32SlaveSrcDev = type;
}

SyncFsmSlaveStat GetStimerSlaveFSMState(void){
    return sStimerCtrl.status.u32Slavefsm;
}

SyncFsmMasterStat GetStimerMasterFSMState(void){
    return sStimerCtrl.status.u32Masterfsm;
}

void ClearStimerSlaveData(void){
    (void)memset((char*)&sStimerCtrl.status.tSlavedata , 0 ,sizeof(struct SyncSlaveData));
}

sint64 GetStimerSlaveTimediff(void){
    return sStimerCtrl.status.tSlavedata.s64SLaveTimeDiff;
}
struct TimeUTC GetStimerLastSlavePPSSnap(void){
    return sStimerCtrl.status.tSlavedata.tLastSlavePPSSnap;
}

void SetStimerLastSlavePPSSnap(struct TimeUTC utime){
    sStimerCtrl.status.tSlavedata.tLastSlavePPSSnap.Sec = utime.Sec;
    sStimerCtrl.status.tSlavedata.tLastSlavePPSSnap.SubSec = utime.SubSec;
}
struct TimeUTC GetStimerLastSlaveRsvTime(void){
    return sStimerCtrl.status.tSlavedata.tLastSlaveRsvTime;
}

sint64 GetStimerLastPPB(void){
    return sStimerCtrl.status.tSlavedata.LastSyncppb;
}

static sint32 StimerMasterModeEnable(void) {
    struct TimeSpec utime;
    uint64 start_second;
    utime = GetCurrentSyncTime();

    start_second = (uint64)utime.UtcTime.Sec;
    if (utime.UtcTime.SubSec > STIMER_START_LIMIT_NS) { //950ms
        start_second += 1U;
    } else {
        start_second += 2U;
    }
    StimerEnablePPSOut(start_second);
    sStimerCtrl.LastPPSoutCount = GetStimerPPSoutCount();
    return 0;
}

static boolean CatchStimerPPSinSuccess(void){
    uint64 CurrentCount;
    CurrentCount = GetStimerPPSinCount();
    if(sStimerCtrl.LastPPSinCount != CurrentCount){
        sStimerCtrl.LastPPSinCount = CurrentCount;
        return TRUE;
    }
    return FALSE;
}

static sint32 WaitStimerPPSinProcess(void){
    sint32 ret;
    struct TimeSpec utime;
    if(FALSE == CatchStimerPPSinSuccess()){
        /* check timeout */
        if((sStimerCtrl.TargetPPSinTimeoutUs != 0) &&
            (sStimerCtrl.TargetPPSinTimeoutUs <= (sint64)(Mcal_GetCurrTime(TIME_USEC)))){
                tsync_error_printf("Waring, Catch PPSIN timeout?\n");
                StimerSlaveFsmSwitch(SYNC_FSM_SLAVE_PPSIN_WAIT);
            return SYNC_NOT_OK;
        }
        return SYNC_OK;
    }
    utime = GetPPSinHwSyncSnap();
    /* catch success, then recode snapshot */
    sStimerCtrl.status.tSlavedata.tLastSlavePPSSnap.Sec = utime.UtcTime.Sec;
    sStimerCtrl.status.tSlavedata.tLastSlavePPSSnap.SubSec = utime.UtcTime.SubSec;
    tsync_info_printf("Stimer Catch PPSin Local time is %llds-%luns\n", utime.UtcTime.Sec, utime.UtcTime.SubSec);
    if(sStimerCtrl.status.tSlavedata.s32SlaveSrcDev != SAFETY_EMAC){
        sStimerCtrl.status.tSlavedata.LastTimeIsActive = 0;
        ret = SyncRemoteTimeReqSend(sStimerCtrl.status.tSlavedata.s32SlaveSrcDev);
        if(ret != SYNC_OK){
            StimerSlaveFsmSwitch(SYNC_FSM_SLAVE_PPSIN_WAIT);
            return SYNC_NOT_OK;
        }
    }
    StimerSlaveFsmSwitch(SYNC_FSM_SLAVE_TS_WAIT);
    return SYNC_OK;
}

static sint32 WaitStimerRemoteSrcTime(void){
    struct TimeUTC PhcTime = {0};
    /* check src timeout */
    if(sStimerCtrl.status.tSlavedata.s32SlaveSrcDev == SAFETY_EMAC){
        /* read safety phc current time api to update source time */
#if STD_ON == SYNC_ETH_PHC_FUNC_WORK
        GetPhcCurrentTime(&PhcTime);
#endif
        sStimerCtrl.status.tSlavedata.tLastSlaveRsvTime.Sec = PhcTime.Sec;
        sStimerCtrl.status.tSlavedata.tLastSlaveRsvTime.SubSec = PhcTime.SubSec;
        sStimerCtrl.status.tSlavedata.LastTimeIsActive = 1;
    }
    if(0 == sStimerCtrl.status.tSlavedata.LastTimeIsActive){
        if((sStimerCtrl.TargetPPSinTimeoutUs != 0)&&
            (sStimerCtrl.TargetPPSinTimeoutUs <= (sint64)Mcal_GetCurrTime(TIME_USEC))){
            SyncRemoteTimeReqClear(sStimerCtrl.status.tSlavedata.s32SlaveSrcDev);
            tsync_error_printf("Stimer Waring, Wait Source time timeout?\n");
            StimerSlaveFsmSwitch(SYNC_FSM_SLAVE_PPSIN_WAIT);
            return SYNC_NOT_OK;
        }
        return SYNC_OK;
    }
    StimerSlaveFsmSwitch(SYNC_FSM_SLAVE_UPDATE_TIME);
    return SYNC_OK;
}

static sint64 StimerAbs64(sint64 val){
    if(val < 0){
        val = -val;
    }
    return val;
}

static sint64 StimerClampPpb(sint64 ppb){
    sint64 maxPpb = StimerWorkClockGet();
    if(ppb > maxPpb){
        ppb = maxPpb;
    }else if(ppb < (-maxPpb)){
        ppb = -maxPpb;
    }else{
        /* nothing todo */
    }
    return ppb;
}

static void StimerFreqOffsetAdjustReset(void){
    sStimerServoOffset[0] = 0;
    sStimerServoOffset[1] = 0;
    sStimerServoSnapNs[0] = 0;
    sStimerServoSnapNs[1] = 0;
    sStimerServoDriftPpb = -StimerFreqOffsetGet();
    sStimerServoCount = 0;
}

static sint32 StimerServoSample(sint64 OffsetNs, sint64 SnapNs, eStimerServoState* State, sint64* Ppb){
    sint64 ppb;
    sint64 rawPpb;
    sint64 kiTerm;
    sint64 intervalNs;

    if((NULL_PTR == State) || (NULL_PTR == Ppb)){
        return SYNC_NOT_OK;
    }

    *State = SERVO_UNLOCKED;
    *Ppb = 0;

    if(0U == sStimerServoCount){
        sStimerServoOffset[0] = OffsetNs;
        sStimerServoSnapNs[0] = SnapNs;
        sStimerServoDriftPpb = -StimerFreqOffsetGet();
        sStimerServoCount = 1;
        return SYNC_OK;
    }

    if(1U == sStimerServoCount){
        if(SnapNs <= sStimerServoSnapNs[0]){
            StimerFreqOffsetAdjustReset();
            return SYNC_NOT_OK;
        }

        intervalNs = SnapNs - sStimerServoSnapNs[0];
        if(intervalNs < (sint64)(STIMER_FREQ_EST_INTERVAL_NS + (STIMER_FREQ_EST_INTERVAL_NS / STIMER_FREQ_EST_MARGIN_DIV))){
            return SYNC_OK;
        }

        sStimerServoOffset[1] = OffsetNs;
        sStimerServoSnapNs[1] = SnapNs;
        sStimerServoDriftPpb += ((sint64)PER_SECOND_NS - sStimerServoDriftPpb) *
                                (sStimerServoOffset[1] - sStimerServoOffset[0]) /
                                (sStimerServoSnapNs[1] - sStimerServoSnapNs[0]);
        sStimerServoDriftPpb = StimerClampPpb(sStimerServoDriftPpb);
        ppb = sStimerServoDriftPpb;
        sStimerServoCount = 2;
        if(((0U != sStimerCtrl.FirstSyncFlag) && (StimerServoFirstStepThresholdNs > 0) &&
            (StimerServoFirstStepThresholdNs < StimerAbs64(OffsetNs))) ||
           ((StimerServoStepThresholdNs > 0) && (StimerServoStepThresholdNs < StimerAbs64(OffsetNs)))){
            *State = SERVO_JUMP;
        }else{
            *State = SERVO_LOCKED;
        }
    }else{
        if((StimerServoStepThresholdNs > 0) && (StimerServoStepThresholdNs < StimerAbs64(OffsetNs))){
            StimerFreqOffsetAdjustReset();
            return SYNC_OK;
        }

        kiTerm = (STIMER_SERVO_KI_NUM * OffsetNs) / STIMER_SERVO_GAIN_DEN;
        rawPpb = ((STIMER_SERVO_KP_NUM * OffsetNs) / STIMER_SERVO_GAIN_DEN) + sStimerServoDriftPpb + kiTerm;
        ppb = StimerClampPpb(rawPpb);
        if(ppb == rawPpb){
            sStimerServoDriftPpb += kiTerm;
            sStimerServoDriftPpb = StimerClampPpb(sStimerServoDriftPpb);
        }
        *State = SERVO_LOCKED;
    }

    *Ppb = -ppb;
    return SYNC_OK;
}

static sint32 UpdateStimerTime(void){
    sint64 DiffNs, SnapNs, RemoteNs;
    sint64 ppb = 0;
    sint32 ret;
    eStimerServoState state = SERVO_UNLOCKED;
    struct TimeUTC RemoteUTCTime;
    tsync_info_printf("Stimer Rsv Source time is %llds-%uns\n",
                sStimerCtrl.status.tSlavedata.tLastSlaveRsvTime.Sec,
                sStimerCtrl.status.tSlavedata.tLastSlaveRsvTime.SubSec);
    SnapNs = tmvtotime64(sStimerCtrl.status.tSlavedata.tLastSlavePPSSnap);
    RemoteUTCTime.Sec = sStimerCtrl.status.tSlavedata.tLastSlaveRsvTime.Sec;
    RemoteUTCTime.SubSec = 0;
    RemoteNs = tmvtotime64(RemoteUTCTime);

    DiffNs = RemoteNs - SnapNs;
    sStimerCtrl.status.tSlavedata.s64SLaveTimeDiff = DiffNs;

    tsync_info_printf("Stimer Time offset is %lld ns\n", DiffNs);

    ret = StimerServoSample(-DiffNs, SnapNs, &state, &ppb);
    if(ret != SYNC_OK){
        tsync_error_printf("Stimer servo sample failed\n");
    }else{
        switch(state){
            case SERVO_JUMP:
                tsync_error_printf("Stimer servo jump: diff=%lld ns, ppb=%lld, first=%u, first_threshold=%lld ns, step_threshold=%lld ns, snap=%llds-%uns, remote=%llds-%uns\n",
                    DiffNs, ppb, sStimerCtrl.FirstSyncFlag, StimerServoFirstStepThresholdNs, StimerServoStepThresholdNs,
                    sStimerCtrl.status.tSlavedata.tLastSlavePPSSnap.Sec,
                    sStimerCtrl.status.tSlavedata.tLastSlavePPSSnap.SubSec,
                    sStimerCtrl.status.tSlavedata.tLastSlaveRsvTime.Sec,
                    sStimerCtrl.status.tSlavedata.tLastSlaveRsvTime.SubSec);
                if(0U == sStimerCtrl.FirstSyncFlag){
                    StimerSyncNotify(STIMER_SYNC_NOTIFY_JUMP, DiffNs, ppb);
                }
                SetTimeOffset(DiffNs);
                /* fallthrough */
            case SERVO_LOCKED:
                tsync_info_printf("Stimer servo locked: offset=%lld ns, ppb=%lld\n", DiffNs, ppb);
                if(StimerFreqOffsetConfig(ppb) != 0){
                    tsync_error_printf("Stimer frequency offset adjust failed\n");
                }else{
                    sStimerCtrl.status.tSlavedata.LastSyncppb = ppb;
                }
                if(0U != sStimerCtrl.FirstSyncFlag){
                    sStimerCtrl.FirstSyncFlag = 0;
                }
                break;
            case SERVO_UNLOCKED:
                tsync_error_printf("Stimer servo unlocked: offset=%lld ns, ppb=%lld, first=%u, count=%u, first_threshold=%lld ns, step_threshold=%lld ns, snap=%llds-%uns, remote=%llds-%uns\n",
                    DiffNs, ppb, sStimerCtrl.FirstSyncFlag, sStimerServoCount,
                    StimerServoFirstStepThresholdNs, StimerServoStepThresholdNs,
                    sStimerCtrl.status.tSlavedata.tLastSlavePPSSnap.Sec,
                    sStimerCtrl.status.tSlavedata.tLastSlavePPSSnap.SubSec,
                    sStimerCtrl.status.tSlavedata.tLastSlaveRsvTime.Sec,
                    sStimerCtrl.status.tSlavedata.tLastSlaveRsvTime.SubSec);
                if(0U == sStimerCtrl.FirstSyncFlag){
                    StimerSyncNotify(STIMER_SYNC_NOTIFY_UNLOCK, DiffNs, ppb);
                }
                break;
            default:
                break;
        }
    }
    sStimerCtrl.status.tSlavedata.LastTimeIsActive = 0;
    sStimerCtrl.TargetPPSinTimeoutUs = 0;
    StimerSlaveFsmSwitch(SYNC_FSM_SLAVE_PPSIN_WAIT);
    return SYNC_OK;
}

static sint32 ClearStimerSyncFsm(void){
    (void)StimerSyncSlaveUnitial();
    sStimerCtrl.FirstSyncFlag = 0;
    sStimerCtrl.TargetPPSinTimeoutUs = 0;
    StimerFreqOffsetAdjustReset();
    StimerSlaveFsmSwitch(SYNC_FSM_SLAVE_IDLE);
    return SYNC_OK;
}

static void StimerMasterPPSoutCheck(void){
    uint64 count = GetStimerPPSoutCount();
    if(sStimerCtrl.LastPPSoutCount != count){
        sStimerCtrl.LastPPSoutCount = count;
        StimerMasterFsmSwitch(SYNC_FSM_MASTER_LOCK);
    }else{
        /* check ppsout timeout */
        if((sStimerCtrl.TargetPPSoutTimeoutUs != 0)
            && (sStimerCtrl.TargetPPSoutTimeoutUs <= (sint64)Mcal_GetCurrTime(TIME_USEC)))
            {
                tsync_error_printf("Stimer Catch PPSout irq Timeout? reset ppsout again\n");
                StimerMasterFsmSwitch(SYNC_FSM_MASTER_WORK);
            }
    }
}

sint32 stimer_fsm_ctrl(uint32 cmd, void* arg){
    uint32* FsmStatus;
    switch(cmd){
        /* the following is master fsm */
        case MASTER_FSM_STATUS_GET:
            if(NULL_PTR == arg){
                return SYNC_NOT_OK;
            }
            FsmStatus = (uint32*)arg;
            (*FsmStatus) = (uint32)GetStimerSyncMasterFsm();
            break;
        case MASTER_FSM_WORK_HANDLE:
            (void)StimerMasterModeEnable();
            StimerMasterFsmSwitch(SYNC_FSM_MASTER_LOCK);
	        break;
        case MASTER_FSM_LOCK_HANDLE:
            /* todo list: check pps out raise timeout */
            StimerMasterPPSoutCheck();
            break;
        case MASTER_FSM_CLEAR_HANDLE:
            sStimerCtrl.status.s32IsMaster = FALSE;
            sStimerCtrl.TargetPPSoutTimeoutUs = 0;
            StimerDisablePPSOut();
            StimerMasterFsmSwitch(SYNC_FSM_MASTER_IDLE);
            break;
        /* the following is slave fsm */
        case SLAVE_FSM_STATUS_GET:
            if(NULL_PTR == arg){
                return SYNC_NOT_OK;
            }
            FsmStatus = (uint32*)arg;
            (*FsmStatus) = (uint32)GetStimerSyncSlaveFsm();
            break;
        case SLAVE_FSM_INITIAL:
            (void)StimerSyncSlaveInitial();
            break;
        case SLAVE_FSM_CATCH_PPSIN:
            (void)WaitStimerPPSinProcess();
            break;
        case SLAVE_FSM_WAIT_REMOTE_TIME:
            (void)WaitStimerRemoteSrcTime();
            break;
        case SLAVE_FSM_UPDATE_LOCAL_TIME:
           (void)UpdateStimerTime();
            break;
        case SLAVE_FSM_CLEAR_HANDLE:
           (void)ClearStimerSyncFsm();
            break;
        default:
           return SYNC_NOT_OK;
    }

    return SYNC_OK;
}

static sint32 StimerCfgMsgHandle(SyncMode mode, SyncDevice SrcDevice){
    switch(mode){
        case SYNC_MASTER_MODE:
            ClearStimerSlaveData();
            sStimerCtrl.status.s32IsMaster = TRUE;
            sStimerCtrl.status.s32IsSlave = FALSE;
            StimerMasterFsmSwitch(SYNC_FSM_MASTER_WORK);
            StimerSlaveFsmSwitch(SYNC_FSM_SLAVE_CLEAR);
            break;
        case SYNC_SLAVE_MODE:
            if((SrcDevice == UNKNOW_DEVICE)
                || (SrcDevice >= MAXMUIM_PPS_SOURCE_TYPE)
                || (SrcDevice == SAFETY_TS)){
                tsync_error_printf("Source device[%d] is illegal\n", SrcDevice);
                return SYNC_NOT_OK;
            }
            tsync_error_printf("we will set stimer slave mode, src device is %d\n", SrcDevice);
            ClearStimerSlaveData();
            SetStimerSlaveSource(SrcDevice);
            sStimerCtrl.status.s32IsSlave = TRUE;
            sStimerCtrl.status.s32IsMaster = FALSE;
            sStimerCtrl.FirstSyncFlag = 1;
            StimerMasterFsmSwitch(SYNC_FSM_MASTER_CLEAR);
            StimerSlaveFsmSwitch(SYNC_FSM_SLAVE_INIT);
            break;
        case SYNC_DOUBLE_MODE:
        case SYNC_UNKNOWN_MODE:
            sStimerCtrl.status.s32IsSlave = FALSE;
            sStimerCtrl.status.s32IsMaster = FALSE;
            ClearStimerSlaveData();
            StimerMasterFsmSwitch(SYNC_FSM_MASTER_CLEAR);
            StimerSlaveFsmSwitch(SYNC_FSM_SLAVE_CLEAR);
            break;
        default:
            return SYNC_NOT_OK;
    }

    return SYNC_OK;
}

static sint32 StimerHandleReplyTime(SyncDevice device, struct TimeSpec* ReplyTime){
    if((sStimerCtrl.status.tSlavedata.s32SlaveSrcDev == device)
        && (sStimerCtrl.status.s32IsSlave == TRUE)
        && (sStimerCtrl.status.u32Slavefsm == SYNC_FSM_SLAVE_TS_WAIT))
    {
        sStimerCtrl.status.tSlavedata.tLastSlaveRsvTime.Sec = ReplyTime->UtcTime.Sec;
        sStimerCtrl.status.tSlavedata.tLastSlaveRsvTime.SubSec = ReplyTime->UtcTime.SubSec;
        sStimerCtrl.status.tSlavedata.LastTimeIsActive = 1;
    }

    return SYNC_OK;
}

sint32 stimer_ipc_ctrl(uint32 cmd, void* arg){
    sint32 ret;
    struct IoctlCfgType* cfg;
    struct IoctlReplyTime* ReplyTime;
    switch(cmd){
        case IPC_CFG_MSG_HANDLE:
            cfg = (struct IoctlCfgType*)arg;
            ret = StimerCfgMsgHandle(cfg->DeviceSyncType, cfg->SrcDevice);
            if(ret != SYNC_OK){
                return SYNC_NOT_OK;
            }
            break;
        case IPC_CFG_REPLY_STIMER_TIME:
            ReplyTime = (struct IoctlReplyTime*)arg;
            (void)StimerHandleReplyTime(MAIN_TS, &ReplyTime->ClockTime);
            break;
        case IPC_CFG_REPLY_ETH_TIME:
            ReplyTime = (struct IoctlReplyTime*)arg;
            (void)StimerHandleReplyTime(MAIN_EMAC, &ReplyTime->ClockTime);
            break;
        case IPC_CFG_HALT_HANDLE:
            sStimerCtrl.status.s32IsSlave = FALSE;
            sStimerCtrl.status.s32IsMaster = FALSE;
            StimerMasterFsmSwitch(SYNC_FSM_MASTER_CLEAR);
            StimerSlaveFsmSwitch(SYNC_FSM_SLAVE_CLEAR);
            ClearStimerSlaveData();
            break;
        default:
            return SYNC_NOT_OK;
    }


    return SYNC_OK;
}


#define TSYNC_STOP_SEC_CODE
#include "Tsync_MemMap.h"

#ifdef __cplusplus
}
#endif