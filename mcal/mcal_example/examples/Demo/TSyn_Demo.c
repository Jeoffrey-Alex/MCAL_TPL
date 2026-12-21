/**
*   @file    TSyn_Demo.c
*   @implements     TSyn_Demo.c_Artifact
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
*   Peripheral           : Timesync
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/
#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "TSyn_Demo.h"
#include "McalLib.h"
#include "Mcu.h"
#include "Ipc.h"
#include "Irq.h"
#include "Tsync_Cfg.h"

#ifdef SUPPORT_TSYNC_PHC_FUNC
#include "Eth.h"
#include "Dwmac_Ip_Irq.h"
#include "Dwmac_Ip_Hw_Access.h"
#include "Phy_Device.h"
#include "Eth_Cfg.h"
#endif
/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
typedef enum{
	OpenSafetyPPSOutRequest = 0x12,
	OpenSafetyPPSOutReply,
	SafetyPPSOutTimeRequest,
	SafetyPPSOutTimeReply,
	CloseSafetyPPSOut,
}eTsynIPCCommand;

#define MAX_PAYLOAD_SIZE	(64)

typedef struct{
	uint32_t sec[2];
	uint32_t sub_sec;
}tTsyncUTCTime;

typedef struct{
	tTsyncUTCTime utctime;
	uint32_t tick_time[2];
}tTsyncPPSOUTime;

typedef struct{
	uint32_t msgcmd;
	uint32_t len;
	uint8_t payload[MAX_PAYLOAD_SIZE];
}tTsyncMsg;
/*==================================================================================================
*                                      LOCAL MACROS
==================================================================================================*/
#ifdef SUPPORT_TSYNC_PHC_FUNC
#if (STD_OFF == ETH_PRECOMPILE_SUPPORT)
extern const Eth_ConfigType Eth_Config;
#endif
#endif

#define E_PHY_ADDR    0xFF

#define PER_NANOSECOND	(1000000000UL)

/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/
#ifdef SUPPORT_TSYNC_PHC_FUNC
#if STD_ON == ETH_GLOBAL_TIME_API
extern Std_ReturnType Match_Phy_Driver(uint8 CtrlIdx);
static Std_ReturnType Eth_Phy_Init(uint8 CtrlIdx)
{
	return Match_Phy_Driver(CtrlIdx);
}
#if STD_ON == SYNC_ETH_PHC_FUNC_WORK
void ppsout_irq_handler(const uint8 CtrlIdx, const uint8 Channel)
{
	Eth_TimeStampQualType TimeQualPtr;
	Eth_TimeStampType TimeStampPtr;
	Eth_TimeStampType StartTime, PeriodTime;
	Eth_GetCurrentTime(EthConf_EthCtrlConfig_EthCtrlConfig_0, &TimeQualPtr, &TimeStampPtr);
	PeriodTime.secondsHi = 0;
	PeriodTime.seconds = 1;
	PeriodTime.nanoseconds = 0;
	StartTime.secondsHi = 0;
	StartTime.seconds = TimeStampPtr.seconds + 1;
	StartTime.nanoseconds = 0;

	/* disable pps output & config next pps output to align the Second edges */
	Eth_PPSOutputConfig(EthConf_EthCtrlConfig_EthCtrlConfig_0, 0, FALSE, StartTime, PeriodTime);
	Eth_PPSOutputConfig(EthConf_EthCtrlConfig_EthCtrlConfig_0, 0, TRUE, StartTime, PeriodTime);

	RecodePhcPPSoutStatusCallback(NULL_PTR);

}

void ppsin_irq_handler(const uint8 CtrlIdx, const Dwmac_Ip_TimestampType time)
{
	/* record get ip timestamp */
	RecodePhcPPSinStatusCallback(NULL_PTR, time);
}
#endif

/* this is a sample function to modify PHC freq by ppb */
Std_ReturnType Eth_Phc_PPB_Config(uint8 CtrlIdx, sint32 ppb)
{
	uint32 temp = 0;
	//uint32 val;
	float64 float_temp;
	//Std_ReturnType ret = E_NOT_OK;
	Eth_TimeIntDiffType TimeOffsetPtr = {0};
	Eth_RateRatioType RateRatioPtr;
	temp = PER_NANOSECOND + ppb;
	float_temp = ((float64)PER_NANOSECOND / (float64)temp);

	RateRatioPtr.OriginTimeStampDelta.diff.secondsHi = 0;
	RateRatioPtr.OriginTimeStampDelta.diff.seconds = 1;
	RateRatioPtr.OriginTimeStampDelta.diff.nanoseconds = 0;

	RateRatioPtr.IngressTimeStampDelta.diff.secondsHi = 0;
	RateRatioPtr.IngressTimeStampDelta.diff.seconds = (uint32)(float_temp);
	RateRatioPtr.IngressTimeStampDelta.diff.nanoseconds = (uint32)((float_temp -  (uint32)(float_temp)) * PER_NANOSECOND);

	return (Eth_SetCorrectionTime(CtrlIdx, &TimeOffsetPtr, &RateRatioPtr));
}

void Phc_initial(void) {
	Irq_Request(IRQ_NUM_SAFETY_RGMII_0, DWMAC0_Timestamp_IRQHandler);
	Irq_Enable(IRQ_NUM_SAFETY_RGMII_0);
}
#endif
#endif

static sint32 HwSyncTimerGetTimeTest(void) {
    sint64 DiffNs = 0;
    sint32 DelayMs = 100;
    sint32 CompareMs = 3;
    struct TimeSpec StartTime = {0}, EndTime = {0};
    sint64 StartTick = 0, EndTick = 0;

    /* read time test */
    StartTime = GetCurrentSyncTime();
    Mcal_DelayMs(DelayMs);
    EndTime = GetCurrentSyncTime();

    StartTick = tmvtotime64(StartTime.UtcTime);
    EndTick = tmvtotime64(EndTime.UtcTime);

    //printf("start, %llds:%uns\n", StartTime.UtcTime.Sec, StartTime.UtcTime.SubSec);
    //printf("end, %llds:%uns\n", EndTime.UtcTime.Sec, EndTime.UtcTime.SubSec);

    DiffNs = EndTick - StartTick;
    DiffNs = DiffNs/1000000 - DelayMs;

    if (DiffNs < 0) {
        DiffNs = -DiffNs;
    }

    if(DiffNs > CompareMs){
        return -1;
    }

    return 0;
}

static sint32 HwAxeraSyncTimerUpdateTime(void) {
    sint64 DiffNs = 0;
    sint32 err = 0;
    sint32 CompareMs = 1;
    struct TimeSpec StartTime = {0}, EndTime = {0};
    sint64 StartTick = 0, EndTick = 0;
    sint64 AddTime = 100300000000;//100s+300ms
    sint64 SubTime = -20600000000;//-(20s+600ms)

    StartTime = GetCurrentSyncTime();
    SetTimeOffset(AddTime);
    EndTime = GetCurrentSyncTime();

    StartTick = tmvtotime64(StartTime.UtcTime);
    EndTick = tmvtotime64(EndTime.UtcTime);

    DiffNs = EndTick - StartTick;
    DiffNs = DiffNs - AddTime;
    //printf("1. Differ ns is %lld ns\n", DiffNs);

    if (DiffNs < 0) {
        DiffNs = -DiffNs;
    }

    if ((DiffNs/1000000UL) > CompareMs) {
        err++;
    }

    StartTime = GetCurrentSyncTime();
    SetTimeOffset(SubTime);
    EndTime = GetCurrentSyncTime();

    StartTick = tmvtotime64(StartTime.UtcTime);
    EndTick = tmvtotime64(EndTime.UtcTime);

    DiffNs = EndTick - StartTick;
    DiffNs = DiffNs - SubTime;
    //printf("2. Differ val is %lld ns\n", DiffNs);

    if (DiffNs < 0) {
        DiffNs = -DiffNs;
    }

    if ((DiffNs/1000000UL) > CompareMs) {
        err++;
    }

    if(err){
        return -1;
    }

    return 0;
}

static struct TimeSpec sLastppsouttime;
static int update_lastppsouttime(void) {
    sLastppsouttime = GetCurrentSyncTime();
    return 0;
}

static struct TimeSpec get_last_time(void){
    return sLastppsouttime;
}

/* arg is reserved */
static int stimer_irq_user_cb(uint32 irq_type, void* arg){
    struct TimeSpec cur_time = {0};

    if(irq_type & STIMER_IRQ_PPSOUT){
#ifdef SUPPORT_TEST_CASE_CDD_TSYN_DEMO2
        update_lastppsouttime();
        printf("Stimer ppsout irq is raised\n");
        cur_time = get_last_time();
        printf("IrqGet:utc:%llds-%uns, tick:%lluns\n", cur_time.UtcTime.Sec, cur_time.UtcTime.SubSec, cur_time.Tick);
#endif
#ifdef SUPPORT_TEST_CASE_CDD_TSYN
        RecodeStimerPPSoutStatusCallback(NULL);
#endif
    }

    if(irq_type & STIMER_IRQ_PPSIN){
#ifdef SUPPORT_TEST_CASE_CDD_TSYN
        RecodeStimerPPSinStatusCallback(NULL);
#endif
    }

    if(irq_type & STIMER_IRQ_OVERFLOW){
        printf("Waring: Stimer UTC time overflow irq is raised\n");
    }

    return 0;
}

static void stimer_sync_notify_user_cb(const struct StimerSyncNotifyInfo* NotifyInfo)
{
    const char* event = "unknown";

    if(NULL_PTR == NotifyInfo){
        return;
    }

    switch(NotifyInfo->Event){
        case STIMER_SYNC_NOTIFY_JUMP:
            event = "jump";
            break;
        case STIMER_SYNC_NOTIFY_UNLOCK:
            event = "unlock";
            break;
        default:
            break;
    }

    printf("Stimer sync notify: event=%s, offset=%lld ns, ppb=%lld, src=%d, slave_fsm=%u\n",
        event,
        NotifyInfo->OffsetNs,
        NotifyInfo->ppb,
        NotifyInfo->Status.tSlavedata.s32SlaveSrcDev,
        (uint32)NotifyInfo->Status.u32Slavefsm);
}
#ifdef SUPPORT_TSYNC_PHC_FUNC
#if STD_ON == ETH_GLOBAL_TIME_API
static sint32 SyncEthPhcInitial(void){
    Std_ReturnType ret;
    Phc_initial();
#if (STD_OFF == ETH_PRECOMPILE_SUPPORT)
	Eth_Init(&Eth_Config);
#else
	Eth_Init(NULL_PTR);
#endif
    ret = Eth_Phy_Init(EthConf_EthCtrlConfig_EthCtrlConfig_0);
	if ((Std_ReturnType)E_PHY_ADDR == ret) {
		printf("Eth_Demo_Main: Eth Phy Init Failure\n");
		return -1;
	}

	ret = Eth_SetControllerMode(EthConf_EthCtrlConfig_EthCtrlConfig_0, ETH_MODE_ACTIVE);
	if (ret != (Std_ReturnType)E_OK) {
		printf("Eth_Demo_Main: Eth_SetControllerMode Failure\n");
		return -1;
	}

	/* enable fine method to correct frequence for PHC driver */
	Eth_Phc_PPB_Config(EthConf_EthCtrlConfig_EthCtrlConfig_0, 0);

    return 0;
}
#endif
#endif
void Timesync_demo_Initial(void){
    /* the following is hw stimer initial process */
    HwTimerInit();
    SyncTimerIrqUnMask(IRQ_MASK_PPSOUT);
    SyncTimerIrqUnMask(IRQ_MASK_OVERFLOW);
    SyncTimerIrqUnMask(IRQ_MASK_PPSIN);
    stimer_irq_cb_register(stimer_irq_user_cb);
    StimerSyncNotifyRegister(stimer_sync_notify_user_cb);
#ifdef SUPPORT_TSYNC_PHC_FUNC
#if STD_ON == ETH_GLOBAL_TIME_API
    /* the following is phc initial process */
    SyncEthPhcInitial();
#endif
#endif
    /* the following is axera sync process initial */
    TimeSyncInitial(tsynccfg);
}

static int tsync_demo_common_send(uint32 cmd, char* payload, int payload_len){
    int ret;
    tTsyncMsg buffer = {0};
    buffer.msgcmd = cmd;
    if(payload_len > MAX_PAYLOAD_SIZE){
        return -2;
    }

    if ((payload_len != 0) && (NULL == payload)) {
        return -3;
    }

    if((0 != payload)){
        memcpy((char*)&buffer.payload[0], payload, payload_len);
    }

    buffer.len = payload_len;
    ret = IpcSendData(SampleEpt_Tsync_DEMO2_ID, (char*)&buffer,sizeof(tTsyncMsg));
    if(ret != CDD_IPC_OK){
        return -1;
    }

    return 0;
}

static int tsync_demo_send_open_ppsout_reply(void) {
    uint32 cmd = OpenSafetyPPSOutReply;
    return(tsync_demo_common_send(cmd, NULL, 0));
}

static int tsync_demo_send_ppsout_time_reply(void) {
    uint32 cmd = SafetyPPSOutTimeReply;
    tTsyncPPSOUTime ppsouttime;
    struct TimeSpec replyTime = {0};
    uint64 sec = 0ull, tick=0ull;
    replyTime = get_last_time();
    ppsouttime.utctime.sec[0] = 0xFFFFFFFF & replyTime.UtcTime.Sec;
    ppsouttime.utctime.sec[1] = replyTime.UtcTime.Sec >> 32U;
    ppsouttime.utctime.sub_sec = replyTime.UtcTime.SubSec;
    ppsouttime.tick_time[0] = 0xFFFFFFFF & replyTime.Tick;
    ppsouttime.tick_time[1] = replyTime.Tick >> 32U;
    sec = ppsouttime.utctime.sec[1];
    sec = (sec << 32) |(ppsouttime.utctime.sec[0]);
    tick = ppsouttime.tick_time[1];
    tick = (tick << 32)|(ppsouttime.tick_time[0]);
    return(tsync_demo_common_send(cmd, (char*)&ppsouttime, sizeof(tTsyncPPSOUTime)));
}

static void config_stimer_ppsout(void){
    struct TimeSpec StartTime;
    StartTime = GetCurrentSyncTime();
    StimerDisablePPSOut();
    StimerEnablePPSOut(StartTime.UtcTime.Sec + 1);
}

static void handle_msg(char* buffer, sint32 len) {
    int ret;
    tTsyncMsg* pmsg;
    pmsg = (tTsyncMsg*)buffer;
    switch(pmsg->msgcmd){
        case OpenSafetyPPSOutRequest:
            config_stimer_ppsout();
            ret = tsync_demo_send_open_ppsout_reply();
            if(ret != 0){
                printf("Reply ppsout time msg failure\n");
            }
            break;
        case SafetyPPSOutTimeRequest:
            ret = tsync_demo_send_ppsout_time_reply();
            if(ret != 0){
                printf("Reply ppsout time msg failure\n");
            }
            break;
        case CloseSafetyPPSOut:
            StimerDisablePPSOut();
            break;
        default:
            printf("don't handle msg type 0x%x\n", pmsg->msgcmd);
            break;
    }
}

void Timesync_demo_ipc_process(void){
    sint32 ret = 0;
    uint32 RxGetLen;
    sint32 len = RL_BUFFER_PAYLOAD_SIZE;
    char pBuffer[RL_BUFFER_PAYLOAD_SIZE] = {0};
    sint32 s32EptId = SampleEpt_Tsync_DEMO2_ID;
    ret = IpcEptLinkStatusCheck(s32EptId);
	if (LINK_UP != ret) {
		return;
	}

    do{
        RxGetLen = IpcReadData((int)s32EptId, pBuffer, len);
        if (RxGetLen > 0) {
            handle_msg(pBuffer, RxGetLen);
        } else if(RxGetLen < 0) {
            printf("Polling:endpoint[%d] receive data error\n", s32EptId);
        } else {
            /* no data, nothing to do */
        }
    }while(RxGetLen);
}

void Hwstimer_Demo(void) {
    sint32 testPassed = 0;

    //printf("Axesa Sync Timer Read Time test begin\n");
    testPassed = HwSyncTimerGetTimeTest();

    printf("M57TEST-SAFETY-axera_sync_timer-0001 Test %s\n", 0 == testPassed ? "Success" : "Fail");

    /* update time test */
    //printf("Axesa Sync Timer Update Time test begin\n");
    testPassed = HwAxeraSyncTimerUpdateTime();

    printf("M57TEST-SAFETY-axera_sync_timer-0002 Test %s\n", 0 == testPassed ? "Success" : "Fail");

}


#ifdef __cplusplus
}
#endif