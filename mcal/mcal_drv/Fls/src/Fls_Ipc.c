/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : none
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

/**
  *  \file      Fls_Ipc.c
  *
  *  \brief    This file contains Fls MCAL driver
  *
  */

 /* ========================================================================== */
 /*                             Include Files                                  */
 /* ========================================================================== */
#include "SchM_Fls.h"
#include "Fls.h"
#include "Fls_Lld.h"
#if (STD_ON == FLS_DEV_ERROR_DETECT)
#include "Det.h"
#endif
#include "Ipc.h"
#include "Ipc_cfg.h"
#include "Ipc_zc.h"

#if (STD_OFF == FLS_SINGLE_FLASH_MODE)
#ifndef FLS_EMMCFLASH_DRIVER
/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */
#define MAX_MSG_SIZE 100U
#define VSPIFLASH_READY     0U
#define VSPIFLASH_RECV_MSG  1U
#define VSPIFLASH_PROC_MSG  2U
#define VSPIFLASH_FINI_MSG  3U
#define VSPIFLASH_RESP_MSG  4U
#define MAX_LEN_PARTITION_NAME     (16U)
#define MAX_NUM_PARTITIONS         (11U)
#define VSPIFLASH_PARTINFO_MAGIC   (0x56465049U) /* VFPI -> vspiflash partinfo */
#define VSPIFLASH_IDLE_RETRY_MAX  (1000U) // 1000*16*1ms = 16s, which is long enough for flash to be idle
#define VSPIFLASH_IDLE_OK         (0U)
#define VSPIFLASH_IDLE_BUSY       (1U)
#define VSPIFLASH_IDLE_TIMEOUT    (2U)

#define PRINT_DEBUG 0
#if (1 == PRINT_DEBUG)
#define Vspiflash_Print(format, ...) printf(format, ##__VA_ARGS__)
#else
#define Vspiflash_Print(format, ...)
#endif


/*=========================================================================== */
/*                          FILE VERSION CHECKS                               */
/*=========================================================================== */

/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */
struct vspiflash_ipczc_buffer{
    sint32 id;
    uint32 startAddr;
    uint32 size;
    sint32 destroy_flag;
};

enum VSPIFLASH_CMD {
    VSPIFLASH_HANDSHAKE = 0,
    VSPIFLASH_READ = 1,
    VSPIFLASH_WRITE = 2,
    VSPIFLASH_ERASE = 3,
    VSPIFLASH_GET_PARTINFO = 4,
};

struct vspiflash_msg {
    enum VSPIFLASH_CMD cmd;
    uint32 offset;
    uint32 len;
    int status;
    uint8 data[0]; //PRQA S 1037
};

struct vspiflash_partition {
    char name[MAX_LEN_PARTITION_NAME];  /* partition string */
    uint64 size;                           /* partition size */
    uint64 offset;                         /* partition offset within the storage space */
    uint32 mask_flags;                     /* partition flags */
    uint32 flash_type;                     /* storage type */
};

struct vspiflash_partinfo {
    uint32 magic;
    struct vspiflash_partition parts[MAX_NUM_PARTITIONS];
    uint32 nr_parts;
    uint32 pagesize;
    uint32 erasesize;
};
/* ========================================================================== */
/*                 Internal Function Declarations                             */
/* ========================================================================== */
int vspiflash_error_cb(sint32 buffer_id, IpcZCErrorType etype);
int vspiflash_avail_cb(sint32 buffer_id);
int vspiflash_receive_cb(sint32 buffer_id);
int vspiflash_destryed_cb(sint32 buffer_id);

/* ========================================================================== */
/*                            Global Variables                                */
/* ========================================================================== */

#define FLS_START_SEC_VAR_INIT_8
#include "Fls_MemMap.h"
static uint8 Fls_IpcState = VSPIFLASH_READY;
#define FLS_STOP_SEC_VAR_INIT_8
#include "Fls_MemMap.h"

#define FLS_START_SEC_VAR_INIT_UNSPECIFIED
#include "Fls_MemMap.h"
static BufferCBFunc cbfunc = {
    .available_inform_cb = vspiflash_avail_cb,
    .destryed_inform_cb = vspiflash_destryed_cb,
    .rsv_inform_cb = vspiflash_receive_cb,
    .error_cb = vspiflash_error_cb,
};
static uint32 Fls_IdleRetryCnt = 0U;
#define FLS_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Fls_MemMap.h"

#define FLS_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Fls_MemMap.h"
static struct vspiflash_ipczc_buffer read_process;
static struct vspiflash_ipczc_buffer write_process;
static struct vspiflash_partinfo part_info;
#define FLS_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Fls_MemMap.h"
/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */

#define FLS_START_SEC_CODE
#include "Fls_MemMap.h"

int vspiflash_error_cb(sint32 buffer_id, IpcZCErrorType etype) {

    switch(etype){
        case ZC_LAST_DATA_NOT_READ:
            Vspiflash_Print("buffer[%d] get a last data don't read error\n", buffer_id);
            break;
        default:
            Vspiflash_Print("unknown error command\n");
            break;
    }

    return 0;
}

int vspiflash_avail_cb(sint32 buffer_id) {
    int ret = 0;
    struct vspiflash_ipczc_buffer* buffer;
    switch((IpcZCType)buffer_id){
        case VspiFlash_Read_ID0:
            buffer = &read_process;
            break;
        case VspiFlash_Write_ID1:
            buffer = &write_process;
            break;
        default:
            Vspiflash_Print("Illegal buffer id-%d\n", buffer_id);
            ret = -2;
            break;
    }
    if(ret != 0) {
        return ret;
    }

    ret = IpcZcGetBufferInfor(buffer->id, &buffer->startAddr, &buffer->size);
    if (ret != 0) {
        return -1;
    }
    Vspiflash_Print("buffer[%d] get buffer phyaddr[0x%x], buffer size[0x%x]\n", buffer->id, buffer->startAddr, buffer->size);
    return 0;
}

int vspiflash_receive_cb(sint32 buffer_id) {
    int ret;
    struct vspiflash_msg *msg;
    sint32 read_offset, read_len;
    uint32 need_ack = 0;
    uint32 total_len = 0U;

    if(buffer_id == read_process.id){
        Vspiflash_Print("Read process get read task request\n");
    }else{
        Vspiflash_Print("Illegal buffer id-%d\n", buffer_id);
    }

    if(((boolean)FALSE == IpcZcBufferIsAvailablebyId(read_process.id)) || ((boolean)FALSE == IpcZcBufferIsAvailablebyId(write_process.id))) {//PRQA S 3415
        Vspiflash_Print("Some buffer is not available\n");
        return -3;
    }

    /* get receive data information */
    ret = IpcZcBufferHasData(read_process.id, &read_offset, &need_ack);
    if(ret <= 0){
        Vspiflash_Print("strange things happend, we can't get data\n");
        return -1;
    }
    read_len = ret;
    Vspiflash_Print("read process get data, offset is 0x%x, size is 0x%x\n", read_offset, read_len);
    if (read_len <= (sint32)write_process.size) {
        msg = (struct vspiflash_msg *)read_process.startAddr;
        if (msg->cmd == VSPIFLASH_WRITE)
            total_len = sizeof(*msg) + msg->len;
        else
            total_len = sizeof(*msg);
        if (read_len != (int)total_len) {
            Vspiflash_Print("vspiflash get rpmsg len error,0x%x\n", read_len);
        }
        Fls_IpcState = VSPIFLASH_PROC_MSG;

    } else {
        Vspiflash_Print("write process buffer size[0x%x] can't satisfy read size[0x%x]\n", write_process.size, read_len);
    }

    return (int)need_ack;
}

int vspiflash_destryed_cb(sint32 buffer_id) {
    int ret = 0;
    struct vspiflash_ipczc_buffer* buffer;
    switch((IpcZCType)buffer_id){
        case VspiFlash_Read_ID0:
            buffer = &read_process;
            break;
        case VspiFlash_Write_ID1:
            buffer = &write_process;
            break;
        default:
            Vspiflash_Print("Illegal buffer id-%d\n", buffer_id);
            ret = -2;
            break;
    }
    if(ret != 0) {
        return ret;
    }
    buffer->destroy_flag = 1;
    Vspiflash_Print("buffer[%d] receive destroy cmd\n", buffer->id);
    return 0;
}
static uint8 Vspiflash_WaitFlsIdleTimeout(struct vspiflash_msg *recv_msg)
{
    (void)recv_msg;

    if (Fls_GetStatus() == MEMIF_IDLE) {
        Fls_IdleRetryCnt = 0U;
        return VSPIFLASH_IDLE_OK;
    }

    if (Fls_IdleRetryCnt >= VSPIFLASH_IDLE_RETRY_MAX) {
        Fls_IdleRetryCnt = 0U;
        return VSPIFLASH_IDLE_TIMEOUT;
    }

    Fls_IdleRetryCnt++;
    return VSPIFLASH_IDLE_BUSY;
}

static void Vspiflash_rpmsg_handler(struct vspiflash_msg *recv_msg, struct vspiflash_msg *resp_msg)
{
    Std_ReturnType ret = E_OK;
    switch (recv_msg->cmd) {
        case VSPIFLASH_HANDSHAKE:
            Vspiflash_Print("VSPIFLASH HANDSHAKE OK\n");
            Fls_IpcState = VSPIFLASH_RECV_MSG;
            break;
        case VSPIFLASH_READ:
            Vspiflash_Print("VSPIFLASH READ offset 0x%08x, len 0x%08x, buf 0x%08x\n", recv_msg->offset, recv_msg->len, resp_msg->data);
            ret = Fls_Read(recv_msg->offset, resp_msg->data, recv_msg->len);
            if (ret != E_OK) {
                Vspiflash_Print("VSPIFLASH READ command failed: %d\n", ret);
                Fls_IpcState = VSPIFLASH_RESP_MSG;
            }else{
                Vspiflash_Print("VSPIFLASH READ command finish: %d\n", ret);
                Fls_IpcState = VSPIFLASH_FINI_MSG;
            }
            break;
        case VSPIFLASH_WRITE:
            Vspiflash_Print("VSPIFLASH WRITE offset 0x%08x, len 0x%08x, buf 0x%08x\n", recv_msg->offset, recv_msg->len, recv_msg->data);
            ret = Fls_Write(recv_msg->offset, recv_msg->data, recv_msg->len);
            if (ret != E_OK) {
                Vspiflash_Print("VSPIFLASH WRITE command failed: %d\n", ret);
                Fls_IpcState = VSPIFLASH_RESP_MSG;
            }else{
                Vspiflash_Print("VSPIFLASH WRITE command finish: %d\n", ret);
                Fls_IpcState = VSPIFLASH_FINI_MSG;
            }
            break;
        case VSPIFLASH_ERASE:
            Vspiflash_Print("VSPIFLASH ERASE offset 0x%08x, len 0x%08x\n", recv_msg->offset, recv_msg->len);
            ret = Fls_Erase(recv_msg->offset, recv_msg->len);
            if (ret != E_OK) {
                Vspiflash_Print("VSPIFLASH ERASE command failed: %d\n", ret);
                Fls_IpcState = VSPIFLASH_RESP_MSG;
            }else{
                Vspiflash_Print("VSPIFLASH ERASE command finish: %d\n", ret);
                Fls_IpcState = VSPIFLASH_FINI_MSG;
            }
            break;
        case VSPIFLASH_GET_PARTINFO:
            Vspiflash_Print("VSPIFLASH GET PARTINFO len 0x%08x\n", recv_msg->len);
            if(recv_msg->len < sizeof(struct vspiflash_partinfo))
                ret = E_NOT_OK;
            else {
                ax_memcpy(resp_msg->data, &part_info, sizeof(struct vspiflash_partinfo));
                ret = E_OK;
            }
            Fls_IpcState = VSPIFLASH_RESP_MSG;
            break;
        default:
            Vspiflash_Print("Unknown VSPIFLASH command: %d\n", recv_msg->cmd);
            Fls_IpcState = VSPIFLASH_RECV_MSG;
            break;
    }
    resp_msg->cmd = recv_msg->cmd;
    resp_msg->offset = recv_msg->offset;
    if(resp_msg->cmd == VSPIFLASH_READ) {//only read & get partinfo need to return data
        resp_msg->len = recv_msg->len;
    } else if(resp_msg->cmd == VSPIFLASH_GET_PARTINFO) {
        resp_msg->len = sizeof(struct vspiflash_partinfo);
    } else {
        resp_msg->len = 0U;
    }
    resp_msg->status = (int)ret;
}

static void Vspiflash_CheckFinish(struct vspiflash_msg *resp_msg)
{
    if (Fls_GetStatus() == MEMIF_IDLE)
    {
        if(Fls_GetJobResult() == MEMIF_JOB_OK) {
            Vspiflash_Print("VSPIFLASH job done\n");
            resp_msg->status = (int)E_OK;
        } else {
            Vspiflash_Print("VSPIFLASH job failed\n");
            resp_msg->status = (int)E_NOT_OK;
        }
        Fls_IpcState = VSPIFLASH_RESP_MSG;
    }
}

static void Vspiflash_SendData(struct vspiflash_msg *resp_msg)
{
    int ret = 0;
    uint32 total_len;
    if (LINK_DOWN == IpcZcLinkStatusCheck((sint32)VspiFlash_Write_ID1)) {
        return; //Not ready
    }
    total_len = sizeof(*resp_msg) + resp_msg->len;
    Fls_IpcState = VSPIFLASH_RECV_MSG;
    ret = IpcZcTransferData(write_process.id, 0, total_len, 0);
    if (ret < 0) {
        Vspiflash_Print("bufferid[%d] senddata failure len 0x%08x\n", VspiFlash_Write_ID1, total_len);
    } else {
        Vspiflash_Print("bufferid[%d] loopback data success\n", VspiFlash_Write_ID1);
    }
}

static void PartitionInfo_Init(void)
{
    struct vspiflash_partition *parts = (struct vspiflash_partition *)pBootParams->safety_partitions; //PRQA S 0662
    uint32 i, j = 0U;

    ax_memset(&part_info, 0U, sizeof(part_info));
    for(i = 0U; i < MAX_NUM_PARTITIONS; i++) {
        if(parts[i].size == 0U) {
            break;
        }
        ax_memcpy(part_info.parts[j].name, parts[i].name, MAX_LEN_PARTITION_NAME);
        part_info.parts[j].offset = parts[i].offset;
        part_info.parts[j].size = parts[i].size;
        part_info.parts[j].mask_flags = parts[i].mask_flags;
        part_info.parts[j].flash_type = parts[i].flash_type;
        j++;
    }
    part_info.magic = VSPIFLASH_PARTINFO_MAGIC;
    part_info.nr_parts = j;
    part_info.pagesize = (*Fls_DrvObj.sectorListPtr)[0].sectorPageSize;
    part_info.erasesize = (*Fls_DrvObj.sectorListPtr)[0].sectorSize;
}

void Vspiflash_MainFunction(void)
{
    switch(Fls_IpcState) {
        case VSPIFLASH_READY:
            Vspiflash_Print("VSPIFLASH READY\n");
            Fls_IpcState = VSPIFLASH_RECV_MSG;
            break;
        case VSPIFLASH_RECV_MSG:
            //Vspiflash_Print("VSPIFLASH RECV_MSG\n");
            //(void)Vspiflash_ReadData((struct vspiflash_msg *)recv_buf); //cb receive data
            break;
        case VSPIFLASH_PROC_MSG:
        {
            uint8 idle_state;
            struct vspiflash_msg *recv_msg = (struct vspiflash_msg *)read_process.startAddr;
            struct vspiflash_msg *resp_msg = (struct vspiflash_msg *)write_process.startAddr;

            idle_state = Vspiflash_WaitFlsIdleTimeout(recv_msg);
            if (idle_state == VSPIFLASH_IDLE_BUSY) {
                break;
            }

            if (idle_state == VSPIFLASH_IDLE_TIMEOUT) {
                printf("VSPIFLASH cmd %d wait idle timeout over %u tries\n",
                    recv_msg->cmd, VSPIFLASH_IDLE_RETRY_MAX);
                resp_msg->cmd = recv_msg->cmd;
                resp_msg->offset = recv_msg->offset;
                resp_msg->len = 0U;
                resp_msg->status = (int)E_NOT_OK;
                Fls_IpcState = VSPIFLASH_RESP_MSG;
                break;
            }

            Vspiflash_rpmsg_handler(recv_msg, resp_msg);
            break;
        }
        case VSPIFLASH_FINI_MSG:
            Vspiflash_Print("VSPIFLASH FINI_MSG\n");
            Vspiflash_CheckFinish((struct vspiflash_msg *)write_process.startAddr);
            break;
        case VSPIFLASH_RESP_MSG:
            Vspiflash_Print("VSPIFLASH RESP_MSG\n");
            Vspiflash_SendData((struct vspiflash_msg *)write_process.startAddr);
            break;
        default:
            Vspiflash_Print("Unknown VSPIFLASH state\n");
            break;
    }
}

void Vspiflash_initial(void) {
    read_process.id = (sint32)VspiFlash_Read_ID0;
    write_process.id = (sint32)VspiFlash_Write_ID1;

    (void)IpcZcCallbackFuncRegister(read_process.id, cbfunc);
    (void)IpcZcCallbackFuncRegister(write_process.id, cbfunc);

    PartitionInfo_Init();
}
#if 0
static void buffer_destroy_check(void) {
    if(read_process.destroy_flag){
        IpcZcBufferDestroy(read_process.id);
        read_process.destroy_flag = 0;
    }

    if(write_process.destroy_flag){
        IpcZcBufferDestroy(write_process.id);
        write_process.destroy_flag = 0;
    }
}
#endif
#define FLS_STOP_SEC_CODE
#include "Fls_MemMap.h"
#endif /* #ifndef FLS_EMMCFLASH_DRIVER */
#endif /* #if (STD_OFF == FLS_SINGLE_FLASH_MODE) */
