//PRQA S 2016,2024 EOF
/**
*   @file   ipc_timesync.c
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
#include "Std_Types.h"
#include "StdRegMacros.h"
#include "Reg_eSys_Mcu.h"
#include "Reg_eSys_Common.h"
#include "Reg_eSys_sync_timer.h"
#include "Platform_Types.h"
#include "Ipc.h"
#include "McalLib.h"
#include "timesync_internal.h"
#include "tsync.h"

#ifdef __cplusplus
extern "C"
{
#endif

/*==================================================================================================
                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
typedef enum {
    SYNC_UNKNOW_CMD = 0,
    SYNC_REQ_TSTIME,
    SYNC_REPLY_TSTIME,
    SYNC_REQ_ETHTIME,/* reserved cmd */
    SYNC_REPLY_ETHTIME,/* reserved cmd */
    SYNC_CFG_SET_REQ,
    SYNC_CFG_SET_REPLY,
    SYNC_HALT,
    SYNC_ERROR,/* reserved cmd */
    SYNC_STATUS_GET_REQ,
    SYNC_STATUS_GET_REPLY,
    SYNC_REQ_EXTERN_TIME,/* reserved cmd */
    SYNC_REPLY_EXTERN_TIME,/* reserved cmd */
    SYNC_DEBUG,
    SYNC_MAX_CMD_NUM,
}SyncIPCCommand;

typedef enum {
    SYNC_DEBUG_LOG_CTRL = 0,
    SYNC_STIMER_STATUS_GET,
}SyncDebugSubCmd;

typedef enum{
    MSG_SUCCESS = 0x1122,
    MSG_FAILURE = 0x3388,
}SyncMsgStatus;

typedef enum {
    NO_ERROR,
    WAIT_PPS_TIMEOUT,
    WAIT_TS_SNAP_TIMEOUT,
    WAIT_ETH_SNAP_TIMEOUT,
    UNKNOWN_ERROR,
}SyncErrorStatus;

struct SyncCFGSet{
    SyncMode SyncTsType;
    SyncMode SyncEthType;
    SyncDevice SrcDevice;
};

struct SyncErrorMsg {
    SyncErrorStatus error;
};

struct IpcClockStatus{
    SyncDevice RequestDevice;
    SyncDevice CurrentSrc;
    struct TimeUTC tCurrentTime;
    struct TimeUTC tLastSlavePPSSnap;
    struct TimeUTC tLastSlaveRsvSrcTime;
    sint64 lastppb; /* reserved */
    sint64 lastoffset;
};

struct TimeSyncDebugLogSubBody{
    int log_level;
}__attribute__((packed));

#define DEBUG_CMD_SIZE  (64)
struct TimeSyncDebugMsgBody{
    SyncDebugSubCmd SubCommand;
    char Payload[DEBUG_CMD_SIZE];
}__attribute__((packed));

struct TimeSyncErrorMsgBody {
    SyncErrorStatus error;
}__attribute__((packed));

struct TimeSyncCFGReqBody {
    struct SyncCFGSet CfgInfo;
}__attribute__((packed));

struct TimeSyncCFGReplyBody {
    SyncMsgStatus CfgSetResult;
}__attribute__((packed));

struct TimeSyncInfoBody {
    struct TimeSpec ClockTime;
}__attribute__((packed));

struct TimeSyncClockStatusBody {
    struct IpcClockStatus ClockTime;
}__attribute__((packed));

struct TimeSyncIPCMsgHead {
    uint32 u32MagicNum;
    SyncIPCCommand eCommand;
    uint32 u32SeqNum;
    uint32 u32PayloadLen;
    char Payload[MAX_PAYLOAD_LEN];
}__attribute__((packed));

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

static const int tsync_ipc_msg_content_len[SYNC_MAX_CMD_NUM] = {
	0, /* CMD_UNKNOWN */
	0, /* SYNC_REQ_TSTIME */
	(sint32)sizeof(struct TimeSyncInfoBody),
	0, /* SYNC_REQ_TSTIME */
	(sint32)sizeof(struct TimeSyncInfoBody),
    (sint32)sizeof(struct TimeSyncCFGReqBody),
    (sint32)sizeof(struct TimeSyncCFGReplyBody),
    0, /* SYNC_HALT */
    (sint32)sizeof(struct TimeSyncErrorMsgBody),
    (sint32)sizeof(struct TimeSyncClockStatusBody),
    (sint32)sizeof(struct TimeSyncClockStatusBody),
    0, /* SYNC_REQ_EXTERN_TIME */
    (sint32)sizeof(struct TimeSyncInfoBody),
    (sint32)sizeof(struct TimeSyncDebugMsgBody),
};

static uint32 sSendSeq;
static uint32 sExpectedReplySeq[SYNC_MAX_CMD_NUM];

#define MAX_LIMIT_TIME      (1000000000ULL)

#define OFFSET_LIMIT        (500000000ULL)
#define LOWER_TIME_LIMIT    (1000000000ULL - OFFSET_LIMIT)
#define UPPER_TIME_LIMIT    (1000000000ULL + OFFSET_LIMIT)

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/
static sint32 sEndpointIndex = -1;

static struct SyncClock ClockList[MAX_CLOCK_NUM] = {
    {
        "SafetyStimer",
        SAFETY_TS,
        stimer_fsm_ctrl,
        stimer_ipc_ctrl,
    },
    {
        "SafetyPHC",
        SAFETY_EMAC,
#if STD_ON == SYNC_ETH_PHC_FUNC_WORK
        Phc_fsm_ctrl,
        Phc_ipc_ctrl,
#else
        NULL_PTR,
        NULL_PTR,
#endif
    },
};

/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/
#define TSYNC_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Tsync_MemMap.h"

extern struct SyncCtrlInfo sStimerCtrl;
int sPrintfCtrl = TSYNC_LOG_LEVEL_ERROR;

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

static SyncIPCCommand SyncExpectedReplyCmd(uint32 cmd)
{
    switch (cmd) {
        case SYNC_REQ_TSTIME:
            return SYNC_REPLY_TSTIME;
        case SYNC_REQ_ETHTIME:
            return SYNC_REPLY_ETHTIME;
        case SYNC_CFG_SET_REQ:
            return SYNC_CFG_SET_REPLY;
        case SYNC_STATUS_GET_REQ:
            return SYNC_STATUS_GET_REPLY;
        default:
            return SYNC_UNKNOW_CMD;
    }
}

static uint32 SyncNextSeq(void)
{
    sSendSeq++;
    if (sSendSeq == 0U) {
        sSendSeq++;
    }

    return sSendSeq;
}

static sint32 SyncReplySeqPending(uint32 cmd)
{
    SyncIPCCommand replyCmd = SyncExpectedReplyCmd(cmd);

    if (replyCmd == SYNC_UNKNOW_CMD) {
        return FALSE;
    }

    return (sExpectedReplySeq[replyCmd] != 0U) ? TRUE : FALSE;
}

static uint32 SyncPrepareSeq(uint32 cmd)
{
    uint32 seq = 0U;
    SyncIPCCommand replyCmd = SyncExpectedReplyCmd(cmd);

    if (replyCmd != SYNC_UNKNOW_CMD) {
        seq = SyncNextSeq();
        sExpectedReplySeq[replyCmd] = seq;
    }

    return seq;
}

static void SyncClearExpectedSeq(uint32 cmd, uint32 seq)
{
    SyncIPCCommand replyCmd = SyncExpectedReplyCmd(cmd);

    if (replyCmd == SYNC_UNKNOW_CMD) {
        return;
    }

    if ((seq == 0U) || (sExpectedReplySeq[replyCmd] == seq)) {
        sExpectedReplySeq[replyCmd] = 0U;
    }
}

static sint32 SyncCheckReplySeq(SyncIPCCommand cmd, uint32 seq)
{
    uint32 expected;

    if (cmd >= SYNC_MAX_CMD_NUM) {
        return SYNC_NOT_OK;
    }

    expected = sExpectedReplySeq[cmd];
    if (expected == seq) {
        sExpectedReplySeq[cmd] = 0U;
    }

    if (expected == 0U) {
        tsync_error_printf("Unexpected reply cmd[0x%x] seq[%u]\n", cmd, seq);
        return SYNC_NOT_OK;
    }

    if (expected != seq) {
        tsync_error_printf("Reply cmd[0x%x] seq mismatch, expect[%u], receive[%u]\n", cmd, expected, seq);
        return SYNC_NOT_OK;
    }

    return SYNC_OK;
}

static int SyncIpcSendData(SyncIPCCommand cmd, uint32 seq, char* buffer, sint32 buffer_len){
    int ret;
    int eptidx = sEndpointIndex;
    struct TimeSyncIPCMsgHead SendData = {0};
    if (cmd >= SYNC_MAX_CMD_NUM) {
        tsync_error_printf("Transfer command[0x%x] illegal\n", cmd);
        return SYNC_NOT_OK;
    }

    if (buffer_len > (sint32)MAX_PAYLOAD_LEN) {
        tsync_error_printf("Transfer command[0x%x]'s buffer length[0x%x] large than limit\n", cmd, buffer_len);
        return SYNC_NOT_OK;
    }

    if(tsync_ipc_msg_content_len[cmd] != buffer_len){
        tsync_error_printf("Transfer command[0x%x]'s buffer length[0x%x] illegal\n", cmd, buffer_len);
        return SYNC_NOT_OK;
    }

	if (LINK_UP != IpcEptLinkStatusCheck(eptidx)) {
		return SYNC_NOT_OK;
	}

    SendData.eCommand = cmd;
    SendData.u32MagicNum = MAGICNUM;
    SendData.u32SeqNum = seq;
    SendData.u32PayloadLen = (uint32)buffer_len;
    if (buffer_len > 0) {
        if (buffer == NULL_PTR) {
            tsync_error_printf("Transfer command[0x%x]'s buffer is NULL\n", cmd);
            return SYNC_NOT_OK;
        }
        (void)memcpy(SendData.Payload, buffer, (uint32)buffer_len);
    }
    ret = IpcSendData(eptidx, (void*)&SendData, sizeof(struct TimeSyncIPCMsgHead));
    if (ret == CDD_IPC_NOT_OK) {
        return SYNC_NOT_OK;
    }

    return 0;
}

static sint32 SyncReplyStimerTimeSend(uint32 seq) {
    sint32 ret;
    struct TimeSyncInfoBody SendData = {0};
    struct TimeSpec tstime = GetCurrentSyncTime();
    SendData.ClockTime.UtcTime.Sec = tstime.UtcTime.Sec;
    SendData.ClockTime.UtcTime.SubSec = tstime.UtcTime.SubSec;
    SendData.ClockTime.Tick = tstime.Tick;
    tsync_info_printf("Get time is %llu s-%u ns, %llu tick\n",
            SendData.ClockTime.UtcTime.Sec, SendData.ClockTime.UtcTime.SubSec, SendData.ClockTime.Tick);

    ret = SyncIpcSendData(SYNC_REPLY_TSTIME, seq, (char*)&SendData, tsync_ipc_msg_content_len[SYNC_REPLY_TSTIME]);
    if (ret == SYNC_NOT_OK) {
        tsync_error_printf("Sync Replay Time Send fail\n");
        return ret;
    }

    return SYNC_OK;
}

static sint32 SyncReplyPhcTimeSend(uint32 seq)
{
 #if STD_ON == SYNC_ETH_PHC_FUNC_WORK
    sint32 ret;
    struct TimeSyncInfoBody SendData = {0};
    struct TimeUTC PhcTime = {0};

    ret = GetPhcCurrentTime(&PhcTime);
    if(ret != SYNC_OK){
        return SYNC_NOT_OK;
    }
    SendData.ClockTime.UtcTime.Sec = PhcTime.Sec;
    SendData.ClockTime.UtcTime.SubSec = PhcTime.SubSec;
    SendData.ClockTime.Tick = 0;
    tsync_info_printf("Get time is %llu s-%u ns, %llu tick\n",
            SendData.ClockTime.UtcTime.Sec, SendData.ClockTime.UtcTime.SubSec, SendData.ClockTime.Tick);

    ret = SyncIpcSendData(SYNC_REPLY_ETHTIME, seq, (char*)&SendData, tsync_ipc_msg_content_len[SYNC_REPLY_ETHTIME]);
    if (ret != SYNC_OK) {
        tsync_error_printf("Sync Replay Time Send fail\n");
        return SYNC_NOT_OK;
    }
    return SYNC_OK;
#else
    return SYNC_NOT_OK;
#endif
}

static sint32 SyncCFGReplySend(uint32 seq, SyncMsgStatus u32Result) {
    sint32 ret;
    struct TimeSyncCFGReplyBody SendData = {0};
    SendData.CfgSetResult = u32Result;
    ret = SyncIpcSendData(SYNC_CFG_SET_REPLY, seq, (void*)&SendData, tsync_ipc_msg_content_len[SYNC_CFG_SET_REPLY]);
    if (ret == CDD_IPC_NOT_OK) {
        tsync_error_printf("Sync Replay CFG Result Fail\n");
        return SYNC_NOT_OK;
    }

    return SYNC_OK;
}

static SyncIPCCommand SyncRemoteTimeReqCmd(SyncDevice StimerSource)
{
    SyncIPCCommand cmd;

    if(StimerSource == MAIN_EMAC){
        cmd = SYNC_REQ_ETHTIME;
    }else if(StimerSource == EXTERN_MCU_PPS){
        cmd = SYNC_REQ_EXTERN_TIME;
    }else if(StimerSource == MAIN_TS){
        cmd = SYNC_REQ_TSTIME;
    }else{
        cmd = SYNC_UNKNOW_CMD;
    }

    return cmd;
}

sint32 SyncRemoteTimeReqSend(SyncDevice StimerSource) {
    sint32 ret;
    SyncIPCCommand MsgType;
    uint32 seq;
    //SyncDevice StimerSource = GetStimerSlaveSource();
    MsgType = SyncRemoteTimeReqCmd(StimerSource);
    if(MsgType == SYNC_UNKNOW_CMD){
        tsync_error_printf("Illegal Stimer Source %d to get remote source time\n", StimerSource);
        return SYNC_NOT_OK;
    }

    if (SyncReplySeqPending((uint32)MsgType) == TRUE) {
        return SYNC_OK;
    }

    seq = SyncPrepareSeq((uint32)MsgType);
    ret = SyncIpcSendData(MsgType, seq, NULL_PTR, tsync_ipc_msg_content_len[MsgType]);
    if (ret != SYNC_OK) {
        SyncClearExpectedSeq((uint32)MsgType, seq);
        tsync_error_printf("Sync remote time request fail\n");
        return SYNC_NOT_OK;
    }

    return SYNC_OK;
}

void SyncRemoteTimeReqClear(SyncDevice StimerSource)
{
    SyncIPCCommand MsgType = SyncRemoteTimeReqCmd(StimerSource);

    if(MsgType != SYNC_UNKNOW_CMD){
        SyncClearExpectedSeq((uint32)MsgType, 0U);
    }
}

static void SyncRemoteTimeReqClearAll(void)
{
    sExpectedReplySeq[SYNC_REPLY_TSTIME] = 0U;
    sExpectedReplySeq[SYNC_REPLY_ETHTIME] = 0U;
    sExpectedReplySeq[SYNC_REPLY_EXTERN_TIME] = 0U;
}

static sint32 SyncStatusReply(uint32 seq, sint32 device){
    int ret;
    struct TimeSpec utime;
    struct TimeSyncClockStatusBody pStatus = {0};
    if ((device != (sint32)SAFETY_EMAC) && (device != (sint32)SAFETY_TS)) {
        tsync_error_printf("We can't reply this clock[%d]'s status\n", device);
        return SYNC_NOT_OK;
    }

    pStatus.ClockTime.RequestDevice = (SyncDevice)device;
    if(device == (sint32)SAFETY_TS){
        utime = GetCurrentSyncTime();
        pStatus.ClockTime.tCurrentTime.Sec = utime.UtcTime.Sec;
        pStatus.ClockTime.tCurrentTime.SubSec = utime.UtcTime.SubSec;
        if(sStimerCtrl.status.s32IsMaster == TRUE){
            pStatus.ClockTime.CurrentSrc = SAFETY_TS;
        }else{
            pStatus.ClockTime.CurrentSrc = GetStimerSlaveSource();
        }
        pStatus.ClockTime.tLastSlaveRsvSrcTime = GetStimerLastSlaveRsvTime();
        pStatus.ClockTime.tLastSlavePPSSnap = GetStimerLastSlavePPSSnap();
        pStatus.ClockTime.lastoffset = GetStimerSlaveTimediff();
        pStatus.ClockTime.lastppb = GetStimerLastPPB();
    }else{
        /* todo list for cdd phc driver */
    }

    ret = SyncIpcSendData(SYNC_STATUS_GET_REPLY, seq, (void*)&pStatus, tsync_ipc_msg_content_len[SYNC_STATUS_GET_REPLY]);
    if (ret == SYNC_NOT_OK) {
        tsync_error_printf("Sync Replay CFG Result Fail\n");
        return ret;
    }
    return SYNC_OK;
}

static sint32 HandleStatusReq(uint8* pBUffer, uint32 seq) {
    struct TimeSyncClockStatusBody* pMsg = (struct TimeSyncClockStatusBody*)pBUffer;

    switch(pMsg->ClockTime.RequestDevice) {
        case SAFETY_TS:
            (void)SyncStatusReply(seq, (sint32)SAFETY_TS);
            break;
        case SAFETY_EMAC:
            /* todo list */
            break;
        default:
            tsync_error_printf("Can't recognize this device[%d] for status request\n", pMsg->ClockTime.RequestDevice);
            return SYNC_NOT_OK;
    }

    return SYNC_OK;
}

static void SyncInitial(struct TsyncConfig scfg) {
    sEndpointIndex = scfg.EptId;
    StimerStatusInitial((uint32)scfg.EptId, scfg.tSyncSource);
    SyncPhcInitial(scfg.EthCtrlIdx, scfg.EthChanIdx);
}

static sint32 DebugLogCmdHandle(int log_level) {
    if ((log_level < TSYNC_LOG_LEVEL_ERROR) || (log_level > TSYNC_LOG_LEVEL_DEBUG)) {
        tsync_error_printf("Invalid log level %d, valid range is [%d, %d]\n",
            log_level, TSYNC_LOG_LEVEL_ERROR, TSYNC_LOG_LEVEL_DEBUG);
        return SYNC_NOT_OK;
    }

    sPrintfCtrl = log_level;
    tsync_info_printf("Set log level to %d\n", sPrintfCtrl);
    return SYNC_OK;
}

static sint32 DebugCmdHandle(uint8* pBUffer) {
    struct TimeSyncDebugMsgBody* pMsg = (struct TimeSyncDebugMsgBody*)pBUffer;
    struct TimeSyncDebugLogSubBody* plog = (struct TimeSyncDebugLogSubBody*)pMsg->Payload;
    switch (pMsg->SubCommand) {
        case SYNC_DEBUG_LOG_CTRL:
            return DebugLogCmdHandle(plog->log_level);
        /* other debug cmd todo list */
        default:
            tsync_error_printf("Can't recognize this Debug comand[0x%x]\n", pMsg->SubCommand);
            return SYNC_NOT_OK;
    }

    return SYNC_OK;
}

static sint32 SyncCfgMsgHandle(struct TimeSyncCFGReqBody* pcfg){
    sint32 ret, err = 0;
    sint32 cmd;
    struct IoctlCfgType cfg;

    cfg.SrcDevice = pcfg->CfgInfo.SrcDevice;
    for (int i = 0; i < MAX_CLOCK_NUM; i++) {
        if (NULL_PTR == ClockList[i].ipc_ioctl) {
            continue;
        }
        cmd = (sint32)ClockList[i].DeviceType;
        switch(cmd){
            case (sint32)SAFETY_TS:
                cfg.DeviceSyncType = pcfg->CfgInfo.SyncTsType;
                break;
            case (sint32)SAFETY_EMAC:
                cfg.DeviceSyncType = pcfg->CfgInfo.SyncEthType;
                break;
            default:
                continue;
        }

        ret = ClockList[i].ipc_ioctl(IPC_CFG_MSG_HANDLE, (void*)&cfg);
        if(ret != SYNC_OK){
            tsync_error_printf("Config sync fail\n");
            err++;
        }
    }
    if(0 != err){
        return SYNC_NOT_OK;
    }
    return SYNC_OK;
}

static sint32 SyncIpcCfgMsgHandle(struct TimeSyncIPCMsgHead* pbuffer){
    sint32 ret = SYNC_OK;
    struct TimeSyncCFGReqBody* pcfg = (struct TimeSyncCFGReqBody*)(&pbuffer->Payload[0]);

    SyncRemoteTimeReqClearAll();
    ret = SyncCfgMsgHandle(pcfg);
    if (ret == SYNC_OK) {
        (void)SyncCFGReplySend(pbuffer->u32SeqNum, MSG_SUCCESS);
    } else {
        (void)SyncCFGReplySend(pbuffer->u32SeqNum, MSG_FAILURE);
    }

    return SYNC_OK;
}

static sint32 SyncHaltMsgHandle(void){
    sint32 ret;

    SyncRemoteTimeReqClearAll();
    for(int i = 0; i < MAX_CLOCK_NUM; i++){
        if(NULL_PTR != ClockList[i].ipc_ioctl){
            ret = ClockList[i].ipc_ioctl(IPC_CFG_HALT_HANDLE, NULL);
            if(ret != SYNC_OK){
                tsync_error_printf("Halt %s sync process fail\n", ClockList[i].name);
            }
        }
    }
    return SYNC_OK;
}

static sint32 SyncReplyTimeHandle(SyncIPCCommand cmd, uint32 seq, void* pbuffer){
    sint32 ret;
    sint32 ioctlcmd = 0;
    struct IoctlReplyTime utime;
    struct TimeSyncInfoBody* pMsg = (struct TimeSyncInfoBody*)pbuffer;

    ret = SyncCheckReplySeq(cmd, seq);
    if (ret != SYNC_OK) {
        return ret;
    }

    (void)memcpy((char*)&utime.ClockTime, (char*)&pMsg->ClockTime, sizeof(struct TimeSpec));
    if(cmd == SYNC_REPLY_TSTIME){
        ioctlcmd = (sint32)IPC_CFG_REPLY_STIMER_TIME;
    }else if(cmd == SYNC_REPLY_ETHTIME){
        ioctlcmd = (sint32)IPC_CFG_REPLY_ETH_TIME;
    }else{
        tsync_error_printf("Can't handle ipc reply time msg cmd[0x%x]\n", cmd);
        return SYNC_NOT_OK;
    }

    for (int i = 0; i < MAX_CLOCK_NUM; i++) {
        if(NULL_PTR == ClockList[i].ipc_ioctl){
            continue;
        }
        ret = ClockList[i].ipc_ioctl((uint32)ioctlcmd, &utime);
        if(ret != SYNC_OK){
            tsync_error_printf("handle %s sync reply time fail\n", ClockList[i].name);
        }
    }

    return SYNC_OK;
}

static void SyncCmdProcess(void) {
    int s32EptId = sEndpointIndex;
    int RxGetLen = 0;
    struct TimeSyncIPCMsgHead buffer = {0};

	if (LINK_UP != IpcEptLinkStatusCheck(s32EptId)) {
		return;	//CDD_IPC_NOT_READY;
	}

    while(1) {
        RxGetLen = IpcReadData((int)s32EptId, (void*)&buffer, (sint32)sizeof(struct TimeSyncIPCMsgHead));
        if (RxGetLen > 0) {
            if (RxGetLen != (sint32)sizeof(struct TimeSyncIPCMsgHead)) {
                tsync_error_printf("Receive msg size %d is not equal to %u\n", RxGetLen, (uint32)sizeof(struct TimeSyncIPCMsgHead));
                break;
            }
            if (buffer.u32MagicNum != (uint32)MAGICNUM) {
                tsync_error_printf("Magic Number 0x%x is not equal to 0x%x\n", buffer.u32MagicNum, MAGICNUM);
                break;
            }
            if (buffer.eCommand >= SYNC_MAX_CMD_NUM) {
                tsync_error_printf("Receive ipc command 0x%x illegal\n", buffer.eCommand);
                break;
            }
            if (buffer.u32PayloadLen != (uint32)tsync_ipc_msg_content_len[buffer.eCommand]) {
                tsync_error_printf("Receive ipc command 0x%x payload length %u illegal\n", buffer.eCommand, buffer.u32PayloadLen);
                break;
            }
            tsync_debug_printf("Tsync Get Ipc command 0x%x\n", buffer.eCommand);
            switch (buffer.eCommand) {
                case SYNC_UNKNOW_CMD:
                    tsync_error_printf("Waring: Unknow command Receive\n");
                    //nothing to do
                    break;
                case SYNC_REQ_TSTIME:
                   (void) SyncReplyStimerTimeSend(buffer.u32SeqNum);
                    break;
                case SYNC_REQ_ETHTIME:
                    //wait eth cdd phc pps driver
                    (void)SyncReplyPhcTimeSend(buffer.u32SeqNum);//PRQA S 2987
                    break;
                case SYNC_CFG_SET_REQ:
                    (void)SyncIpcCfgMsgHandle(&buffer);
                    break;
                case SYNC_REPLY_TSTIME:
                    (void)SyncReplyTimeHandle(SYNC_REPLY_TSTIME, buffer.u32SeqNum, (uint8*)&buffer.Payload[0]);
                    break;
                case SYNC_REPLY_ETHTIME:
                   (void) SyncReplyTimeHandle(SYNC_REPLY_ETHTIME, buffer.u32SeqNum, (uint8*)&buffer.Payload[0]);
                    break;
                case SYNC_HALT:
                    tsync_error_printf("we will halt all sync time process\n");
                    (void)SyncHaltMsgHandle();
                    break;
                case SYNC_STATUS_GET_REQ:
                    (void)HandleStatusReq((uint8*)&buffer.Payload[0], buffer.u32SeqNum);
                    break;
                case SYNC_DEBUG:
                    (void)DebugCmdHandle((uint8*)&buffer.Payload[0]);
                    break;
                default:
                    break;
            }
        } else {
            break;
        }
    }
}

static void SyncFsmMasterProcess(void) {
    uint32 FsmStatus = 0xFF;

    for (int i = 0; i < MAX_CLOCK_NUM; i++) {
        if (ClockList[i].fsm_ioctl == NULL_PTR) {
            continue;
        }

        ClockList[i].fsm_ioctl(MASTER_FSM_STATUS_GET, &FsmStatus);
        switch (FsmStatus) {
            case (uint32)SYNC_FSM_MASTER_IDLE:
                //nothing to do
                break;
            case (uint32)SYNC_FSM_MASTER_WORK:
                ClockList[i].fsm_ioctl(MASTER_FSM_WORK_HANDLE, NULL_PTR);
                break;
            case (uint32)SYNC_FSM_MASTER_LOCK:
                //Enter Lock state, need periodic check ppsout signal
                ClockList[i].fsm_ioctl(MASTER_FSM_LOCK_HANDLE, NULL_PTR);
                break;
            case (uint32)SYNC_FSM_MASTER_CLEAR:
                ClockList[i].fsm_ioctl(MASTER_FSM_CLEAR_HANDLE, NULL_PTR);
                break;
            default:
                break;
        }
    }
}

static void SyncFsmSlaveProcess(void) {
    uint32 FsmStatus = 0xFF;
    for(int i = 0; i < MAX_CLOCK_NUM; i++){
        if(ClockList[i].fsm_ioctl == NULL_PTR){
            continue;
        }
        ClockList[i].fsm_ioctl(SLAVE_FSM_STATUS_GET, &FsmStatus);
        switch (FsmStatus) {
            case (uint32)SYNC_FSM_SLAVE_IDLE:
                //nothing todo
                break;
            case (uint32)SYNC_FSM_SLAVE_INIT:
                ClockList[i].fsm_ioctl(SLAVE_FSM_INITIAL, NULL_PTR);
                break;
            case (uint32)SYNC_FSM_SLAVE_PPSIN_WAIT:
                ClockList[i].fsm_ioctl(SLAVE_FSM_CATCH_PPSIN, NULL_PTR);
                break;
            case (uint32)SYNC_FSM_SLAVE_TS_WAIT:
                ClockList[i].fsm_ioctl(SLAVE_FSM_WAIT_REMOTE_TIME, NULL_PTR);
                break;
            case (uint32)SYNC_FSM_SLAVE_UPDATE_TIME:
                ClockList[i].fsm_ioctl(SLAVE_FSM_UPDATE_LOCAL_TIME, NULL_PTR);
                break;
            case (uint32)SYNC_FSM_SLAVE_CLEAR:
                ClockList[i].fsm_ioctl(SLAVE_FSM_CLEAR_HANDLE, NULL_PTR);
                break;
            default:
                break;
        }
    }
}

#define TSYNC_STOP_SEC_CODE
#include "Tsync_MemMap.h"

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define TSYNC_START_SEC_CODE
#include "Tsync_MemMap.h"

/**
* @brief            Time sync process initialization
* @details          Function to initialize time sync process
*
* @param[in]        void
*
* @return           void
*/
void TimeSyncInitial(struct TsyncConfig scfg) {
    SyncInitial(scfg);
}

/**
* @brief            Time sync process
* @details          Function to execute whole time sync process
*
* @param[in]        void
*
* @return           void
*/
void TimeSyncWholeProcess(void) {
    SyncCmdProcess();
    SyncFsmMasterProcess();
    SyncFsmSlaveProcess();
}

/**
* @brief            GetSTimerRunningStatus
* @details          Get Current stimer's sync status
*
* @param[in]        TsState: store newest Sync timer's time synchronization status
*
* @return           SYNC_OK: get status success
*                   SYNC_NOT_OK: get status failure
*/
sint32 GetSTimerRunningStatus(struct SyncStatus* TsState) {
    if ( NULL == TsState) {
        return SYNC_NOT_OK;
    }
    if(sStimerCtrl.status.s32IsMaster == TRUE){
        sStimerCtrl.status.tSlavedata.s32SlaveSrcDev = SAFETY_TS;
    }
    (void)memcpy((void*)TsState, (void*)&sStimerCtrl.status, sizeof(struct SyncStatus));
    return SYNC_OK;
}

#define TSYNC_STOP_SEC_CODE
#include "Tsync_MemMap.h"

#ifdef __cplusplus
}
#endif
