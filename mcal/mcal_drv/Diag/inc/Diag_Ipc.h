/**************************************************************************************************
 *
 * Copyright (c) 2019-2025 Axera Semiconductor Co., Ltd. All Rights Reserved.
 *
 * This source file is the property of Axera Semiconductor Co., Ltd. and
 * may not be copied or distributed in any isomorphic form without the prior
 * written consent of Axera Semiconductor Co., Ltd.
 *
 * Diagnosis netlink definition
 *
 **************************************************************************************************/

#ifndef _DIAG_IPC_H_
#define _DIAG_IPC_H_

#include "Diag.h"

#define MAX_ERR_PAYLAOD		256
#define DIAG_MSG_VER		0x0110	// 1.1.0
#define MAX_NAME			32
#define DIAG_E2E_HEADER_LEN		12

#undef err
typedef enum  {
	DIAG_SEND_ERROR = 0,
	DIAG_HEARTBEAT_TYPE,
	DIAG_ERROR_ACK,
	DIAG_FWD_ERROR,
	DIAG_FWD_ERROR_ACK,
	DIAG_HANDSHAKE = 100,
	DIAG_INIT_DEBUG_INFO = 200,
	DIAG_INIT_DOMAIN_DEBUG,
	DIAG_INIT_MODULE_DEBUG,
	DIAG_INIT_ERROR_DEBUG,
	DIAG_INIT_ERROR_DEBUG_DONE,

	DIAG_GET_DOMAIN_DEBUG_CYCLE_ENABLE,
	DIAG_GET_DOMAIN_DEBUG_BOOT_ERROR_COUNT,
	DIAG_SET_DOMAIN_DEBUG_CYCLE_ENABLE,
	DIAG_SET_DOMAIN_DEBUG_SHUTDOWN_START,

	DIAG_GET_MODULE_DEBUG_CYCLE_ENABLE,
	DIAG_GET_MODULE_DEBUG_CYCLE_MS,
	DIAG_GET_MODULE_DEBUG_BOOT_ERROR_COUNT,

	DIAG_SET_MODULE_DEBUG_CYCLE_ENABLE,
	DIAG_SET_MODULE_DEBUG_CYCLE_MS,

	DIAG_GET_ERROR_DEBUG_CONTINU_CNT,
	DIAG_GET_ERROR_DEBUG_DEBOUNCE_CNT,
	DIAG_GET_ERROR_DEBUG_HAPPEN_DEBOUNCE_TIMES,
	DIAG_GET_ERROR_DEBUG_RESUME_DEBOUNCE_TIMES,
	DIAG_GET_ERROR_DEBUG_ENABLE,
	DIAG_GET_ERROR_DEBUG_HANDLE_CONFIG,
	DIAG_GET_ERROR_DEBUG_INJECTABLE,
	DIAG_GET_ERROR_DEBUG_LAST_TIME,
	DIAG_GET_ERROR_DEBUG_HAPPEN_MAX_SND_MS,
	DIAG_GET_ERROR_DEBUG_HAPPEN_MIN_SND_MS,
	DIAG_GET_ERROR_DEBUG_RESUME_MAX_SND_MS,
	DIAG_GET_ERROR_DEBUG_RESUME_MIN_SND_MS,
	DIAG_GET_ERROR_DEBUG_NUMBER,
	DIAG_GET_ERROR_DEBUG_PRIO,
	DIAG_GET_ERROR_DEBUG_STATUS,
	DIAG_GET_ERROR_DEBUG_INJECT_TIMES,
	DIAG_GET_ERROR_DEBUG_THRESHOLD,

	DIAG_SET_ERROR_DEBUG_HAPPEN_DEBOUNCE_TIMES,
	DIAG_SET_ERROR_DEBUG_RESUME_DEBOUNCE_TIMES,
	DIAG_SET_ERROR_DEBUG_ENABLE,
	DIAG_SET_ERROR_DEBUG_HANDLE_CONFIG,
	DIAG_SET_ERROR_DEBUG_INJECTABLE,
	DIAG_SET_ERROR_DEBUG_HAPPEN_MAX_SND_MS,
	DIAG_SET_ERROR_DEBUG_HAPPEN_MIN_SND_MS,
	DIAG_SET_ERROR_DEBUG_RESUME_MAX_SND_MS,
	DIAG_SET_ERROR_DEBUG_RESUME_MIN_SND_MS,
	DIAG_SET_ERROR_DEBUG_PRIO,
	DIAG_SET_ERROR_DEBUG_INJECT_TIMES,
	DIAG_SET_ERROR_DEBUG_THRESHOLD,
	MSG_MAX_TYPE,
} DIAG_MSG_TYPE;

struct diag_msg_header {
	uint32 version;
	uint32 checksum;	/* checksum of diag msg data */
	uint8 type;
	uint8 reseved[7];
}__attribute__((packed));

struct diag_error_data {
	char name[MAX_NAME];
	//enum diag_error_prio prio;
	Diag_ErrorInfoType err;
}__attribute__((packed));

struct diag_debug_info {
	uint8 domain_id;
	uint8 mid;
	uint16 eid;
	uint64 data;
	char name[MAX_NAME];
}__attribute__((packed));

struct diag_heartbeat_data {
	uint64 val;
	uint64 respone;
}__attribute__((packed));

union diag_msg_data {
	struct diag_error_data error;
	struct diag_heartbeat_data heartbeat;
	struct diag_debug_info debug;
}__attribute__((packed));

struct diag_msg {
	char e2e_data[DIAG_E2E_HEADER_LEN];
	struct diag_msg_header head;
	union diag_msg_data data;
}__attribute__((packed));

int Diag_E2EInitial(void);
int Diag_SendRpmsg(DIAG_MSG_TYPE cmd, void *buf, uint32 len);

#endif
