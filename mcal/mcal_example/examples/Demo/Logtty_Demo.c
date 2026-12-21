/**
*   @file    Logtty_Demo.c
*   @implements     Logtty_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup LOGTTY_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : IPC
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
#include "Logtty_Demo.h"
#include "McalLib.h"
#include "Ipc.h"
#include "Ipc_cfg.h"
#include "Logtty.h"
#include "Logtty_Cfg.h"

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL MACROS
==================================================================================================*/
#define SENDBUFF_SIZE           (64)

static int sSblHasPrintFlag = 0;
static int sSblLogIndex = 0;
/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
static int IpcSblLogGet(uint8* msg) {
    uint32 ret;
    int Current_sbl_size = 0;

    if (!sSblHasPrintFlag) {
        Current_sbl_size = IpcSblLogSizeGet();
        if(sSblLogIndex < Current_sbl_size){
            ret = IpcSblLogMsgByteGet(sSblLogIndex, msg);
            if (ret) {
                sSblHasPrintFlag = 1;
                return -1;
            }
            sSblLogIndex++;
            return 0;
        }
        sSblHasPrintFlag = 1;
    }

    return -1;
}

 int IpcAppLogGet(uint8* msg) {
    int ret;
    ret = IpcLogByteOutput(msg);
    if(ret == RING_BUFFER_ERROR){
        return -1;
    }
    return 0;
}

static int IpcLogGet(uint8* ReadData) {
    int ret;
    if(!ReadData){
        return -1;
    }

    ret = IpcSblLogGet(ReadData);
    if(ret < 0){
        ret = IpcAppLogGet(ReadData);
        if(ret < 0){
            return -1;
        }
    }
    return 0;
}

/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/
void IpcLogProcess(void) {
    uint8 ret;
    int err;
    uint32 SendLen = 0;
    uint8 SendBuff[SENDBUFF_SIZE] = {0};
    uint8 ReadData = '\0';

    if (IpcLogAllowTrans(SampleEpt_LOG_ID)) {
        ret = IpcLogGet(&ReadData);
        while (!ret) {
            #if 1
            SendBuff[SendLen++] = ReadData;
            if (SendLen >= SENDBUFF_SIZE) {
                if (LINK_UP != IpcEptLinkStatusCheck(SampleEpt_LOG_ID)) {
                    return;	//CDD_IPC_NOT_READY;
                }
                err = IpcSendData(SampleEpt_LOG_ID, SendBuff, SendLen);
                if (err != CDD_IPC_OK) {
                    printf("Fail to Send log to kernel\n");
                    return;
                }
                SendLen = 0;
                memset(SendBuff, 0 , SENDBUFF_SIZE);
            }
            ret = IpcLogGet(&ReadData);
            #endif
        }
        if (SendLen) {
            if (LINK_UP != IpcEptLinkStatusCheck(SampleEpt_LOG_ID)) {
                return;	//CDD_IPC_NOT_READY;
            }
            err = IpcSendData(SampleEpt_LOG_ID, SendBuff, SendLen);
            if(err != CDD_IPC_OK){
                printf("Fail to Send residue log to kernel\n");
                return;
            }
            SendLen = 0;
        }
    }
}

#ifdef __cplusplus
}
#endif