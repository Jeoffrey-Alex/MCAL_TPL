/**
*   @file    Ipc_zc_cfg.h
*   @implements Ipc_zc_cfg.h_Artifact
*
*   @version 1.0.0
*
*   @brief   AUTOSAR IPC configuration header.
*   @details This file is the Autosar IPC driver configuration header. This
*            file is automatically generated, do not modify manually.
*
*   @addtogroup IPC_ZC_CFG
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
#ifndef IPC_ZC_CFG_H
#define IPC_ZC_CFG_H

#ifdef __cplusplus
extern "C"{
#endif

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Std_Types.h"
#include "Ipc_cfg.h"

/*=================================================================================================
*                              SOURCE FILE VERSION INFORMATION
=================================================================================================*/

/*=================================================================================================
*                                     FILE VERSION CHECKS
=================================================================================================*/

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define SAMPLE_AWRITE_BUFFER_NAME    "AxTestMoRi"
#define SAMPLE_AREAD_BUFFER_NAME     "AxTestMiRo"
#define VSPIFLASH_AWRITE_BUFFER_NAME    "VspiFlashWrite"
#define VSPIFLASH_AREAD_BUFFER_NAME     "VspiFlashRead"

/* If DDR used for ipczc, 1: yes; 0: no
 * If DDR is used for ipczc:
 * 1. make sure SUPPORT_REMAP_DRIVER is seted TRUE in SBL
 * 2. make sure SUPPORT_CDD_DRV_REMAP is seted TRUE in MCAL&CDD */
#define IPC_ZC_BUFFER_BY_DDR        (0)
#define IPC_ZC_WAIT_TIMEOUT_ERROR   (0x10)

#define IPC_ZC_POLLING_ACK_EN       (0)
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
typedef enum {
    ZC_LAST_DATA_NOT_READ = 0x11,
} IpcZCErrorType;

typedef enum {
    SampleZC_Read_ID0 = 0,
    SampleZC_Write_ID1,
    VspiFlash_Read_ID0,
    VspiFlash_Write_ID1,
    MaxZCIDNumber,
} IpcZCType;

typedef enum {
    ZC_FSM_TX_IDLE,
    ZC_FSM_WAIT_TRANSFER_ACK,
} IpcZCFsmTXType;

typedef enum {
    ZC_FSM_RX_IDLE,
    ZC_FSM_NEED_REPLY_ACK,
} IpcZCFsmRXType;
#if 0
enum rpzc_msg_flag_type{
	RPZC_NO_REPLAY,
	RPZC_ACK_NEED,
};
#endif
#define BUFFER_SYNC_TRANSMIT			    0x01
#define RPZC_NAME_SIZE                      (32)
/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
typedef int (*avail_cb)(sint32 buffer_id);

/* return 0--no need ack, > 0--need ack, < 0--error */
typedef int (*receive_cb)(sint32 buffer_id);

typedef int (*destryed_cb)(sint32 buffer_id);

typedef int (*error_raise_cb)(sint32 buffer_id, IpcZCErrorType etype);

typedef struct
{
	/* user's callback used for get information of the available buffer */
    avail_cb available_inform_cb;
	/* user's callback used for handle data received */
    receive_cb rsv_inform_cb;
    /* user's callback used for set destroy_flag = 1,
	 * user's app need detect this flag and then perform the destruction process */
    destryed_cb destryed_inform_cb;
	/* user's callback used for handle errors */
    error_raise_cb error_cb;
} BufferCBFunc;

typedef struct
{
    IpcZCFsmTXType tx_state;
    //IpcZCFsmRXType rx_state;
    //uint64 endtime_us;
} IpcZcBufferFsm;

typedef struct
{
    const sint32 BufferID;
    const char BufferName[RPZC_NAME_SIZE];
    sint32 BufferSize;
    uint64 PhyAddr;  //Start mem phyaddr in this buffer
    uint32 VirtAddr;  //according to virtual
    sint32 RsvReadOffset;
    sint32 RsvReadLength;
    sint32 RxAckFlag;
    boolean IsAvail;
    IpcZcBufferFsm zcfsm;
    BufferCBFunc cb_func;
} IpcZCBuffer;

typedef struct
{
    const IpcEptIdx EndpointIdx;
    IpcZCBuffer Buffer[MaxZCIDNumber];
} IpcZCElement;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
extern IpcZCElement IpcZC;
/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* _IPC_ZC_CFG_H_ */