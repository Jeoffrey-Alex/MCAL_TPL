/**
*   @file    Ipc_zc.h
*   @version 1.0.0
*
*   @brief   AUTOSAR IPC module implementation.
*   @details Low Level Driver implementation.
*
*   @addtogroup IPC_DRIVER
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : IPC
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================*/
// PRQA S 1291 EOF
/*==================================================================================================*/
#ifndef IPC_ZC_H
#define IPC_ZC_H

#ifdef __cplusplus
extern "C" {
#endif

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Std_Types.h"
#include "StdRegMacros.h"
#include "Ipc.h"
#include "McalLib.h"
#include "Ipc_zc_cfg.h"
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

#define RPZC_SERVICE_MESSAGE_LENGTH_MAX     (96)
#define RPZC_MESSAGE_PREAMBLE	            (0xA)
#define RPZC_MESSAGE_POSTAMBLE	            (0x5)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
enum rpzc_service_command {
	RPZC_SERVICE_CMD_UNKNOWN = 0,
	RPZC_SERVICE_CMD_BUFFER_CREATED,
	RPZC_SERVICE_CMD_BUFFER_DESTROYED,
	RPZC_SERVICE_CMD_BUFFER_TRANSMITTED,
	RPZC_SERVICE_CMD_BUFFER_ACK,
	RPZC_SERVICE_CMD_MAX,
};

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
struct rpzc_content_buffer_created {
	uint32 id;
	uint32 len;
	uint64 pa;
	uint64 da;
	/*
	 * Indicates that whether the local buffer is available before sending
	 * BUFFER_CREATED message to remote.
	 */
	uint8 name[RPZC_NAME_SIZE];
	uint8 is_available;
} __attribute__((packed));

struct rpzc_content_buffer_destryed {
	uint32 id;
} __attribute__((packed));

struct rpzc_content_buffer_transmitted {
	uint32 id;
	uint32 offset;
	uint32 data_len;
	uint32 flags;
} __attribute__((packed));

struct rpzc_content_buffer_ack {
	uint32 id;
	uint32 timediff;
} __attribute__((packed));

struct rpzc_message_header {
	uint8 preamble;
	uint8 command;
	uint16 content_len;
} __attribute__((packed));

struct rpzc_message_trailer {
	uint8 postamble;
} __attribute__((packed));
#define  IPCZC_START_SEC_CONST_UNSPECIFIED
#include "Ipczc_MemMap.h"

static const int rpzc_service_message_content_len[RPZC_SERVICE_CMD_MAX] = {
	0, /* RPBUF_SERVICE_CMD_UNKNOWN */
	sizeof(struct rpzc_content_buffer_created),
	sizeof(struct rpzc_content_buffer_destryed),
	sizeof(struct rpzc_content_buffer_transmitted),
    sizeof(struct rpzc_content_buffer_ack),
};

#define  IPCZC_STOP_SEC_CONST_UNSPECIFIED
#include "Ipczc_MemMap.h"
/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
sint32 IpcZcCallbackFuncRegister(sint32 BufferId, BufferCBFunc cbfunc);
boolean IpcZcBufferIsAvailablebyId(sint32 BufferId);
sint32 IpcZcBufferHasData(sint32 BufferId, sint32* offset, uint32* ack_flag);
sint32 IpcZcWholeInitial(void);
sint32 IpcZcWholeUninitial(void);
sint32 IpcZcGetBufferInfor(sint32 BufferId, uint32* StartAddr, uint32* BufferSize);
sint32 IpcZcTransferData(sint32 BufferId, sint32 Offset, uint32 WriteSize, sint32 Timeoutus);
sint32 IpcZcBufferCreate(sint32 BufferId);
sint32 IpcZcBufferDestroy(sint32 BufferId);
sint32 IpcZcLinkStatusCheck(sint32 BufferId);
#if defined(IPC_ZC_POLLING_ACK_EN) && (IPC_ZC_POLLING_ACK_EN == 1)
sint32 IpcZcAckStatusCheck(sint32 BufferId);
#endif
void IpcZcMainFunctionHandleAckErr(void);

#ifdef __cplusplus
}
#endif

#endif



