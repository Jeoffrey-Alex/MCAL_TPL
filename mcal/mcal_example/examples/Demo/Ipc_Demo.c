/**
*   @file    Ipc_Demo.c
*   @implements     Ipc_Demo.c_Artifact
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
#include "Ipc_Demo.h"
#include "Irq.h"
#include "McalLib.h"
#include "Mcu.h"
#include "Spi_Cfg.h"
#include "Spi_Irq.h"
/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*									   LOCAL VARIABLES
==================================================================================================*/
#define USER_BUFFER_LEN     (112) //128 - 16 = 112
#define RINGBUFFER_SIZE     (5)
#define UNCB_TEST_EPT_NUM   (3)

#define IPC_MCU_IS_PRESIDER (1)

enum {
	LP_KERNEL_TEST = 0x5e,  /* loopback test for kernel */
	PERF_TEST  = 0x45,      /* test for performance */
	LP_MCAL_TEST = 0x3e,    /* loopback test for mcal */
};

struct time_spec{
    uint64 sec;
    uint32 nsec;
};

struct send_data{
    uint32 header;
    uint32 cmd;
    struct time_spec time;
    uint16 payload_len;
    uint16 msg_count;
    uint32 crc_code;
};

static IpcCircleBuffer rb_demo;
static sint8 demo_ringbuffer[SINGLE_RB_SIZE * RINGBUFFER_SIZE];
static uint32 msg_counter = 0;
static sint8 mcal_ipc_test = 1;
/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
#define IPC_START_SEC_CODE
#include "Ipc_MemMap.h"

static int Ipc_Demo_Receive_cb(struct IpcEptType* pept, char* pmsg, sint32 data_size, uint32 src_addr);

static void Cdd_Ipc_Demo_Rx_Register(int ept_idx)
{
    int ret;
    ret = IpcEndpointCbRegister(ept_idx, Ipc_Demo_Receive_cb);
    if(ret){
        printf("register endpoint fail\n");
    }
}
/*
static void Cdd_Ipc_Demo_Rx_Unregister(int ept_idx)
{
    int ret;
    ret = IpcEndpointCbUnRegister(ept_idx);
    if(ret){
        printf("unregister endpoint fail\n");
    }
}
*/
static int UserLoopbackProcess(int s32EptId)
{
    struct send_data* pdata;
    int len = RL_BUFFER_PAYLOAD_SIZE;
    char pBuffer[RL_BUFFER_PAYLOAD_SIZE] = {0};
    int ret = CDD_IPC_OK;
    int RxGetLen = 0;
    int print_flag = 1;
	ret = IpcEptLinkStatusCheck(s32EptId);
	if(LINK_UP != ret) {
		return CDD_IPC_NOT_READY;
	}

    RxGetLen = IpcReadData((int)s32EptId, pBuffer, len);
    if (RxGetLen > 0) {
        pdata = (struct send_data*) pBuffer;
        if (pdata->cmd == PERF_TEST) {
            print_flag = 0;
        }

        ret = IpcSendData(s32EptId, pBuffer, RxGetLen);
        if (ret == CDD_IPC_NOT_OK) {
            printf("Polling:endpoint[%d] senddata failure\n", s32EptId);
            return CDD_IPC_NOT_OK;
        } else {
            if(print_flag){
                printf("Polling:Endpoint[%d] loopback data success\n", s32EptId);
            }
        }
    }else if(RxGetLen < 0){
        printf("Polling:endpoint[%d] receive data error\n", s32EptId);
        ret = CDD_IPC_NOT_OK;
    }else{
        /* no data, nothing to do */
    }

    return ret;
}

static int Ipc_Demo_Receive_cb(struct IpcEptType* pept, char* pmsg, sint32 data_size, uint32 src_addr)
{
    int ret;
    struct send_data* rsv_data;
    int print_flag = 1;
    rsv_data = (struct send_data*)pmsg;

#ifdef IPC_MCU_IS_PRESIDER
	//Cdd_Ipc_Demo_Rx_Unregister(pept->UniqueId);
    if(LP_MCAL_TEST == rsv_data->cmd){
        return IPC_PKG_NOT_HANDLE;
	}
#endif
    if(PERF_TEST == rsv_data->cmd){
        print_flag = 0;
    }

    ret = IpcSendData(pept->UniqueId, pmsg, data_size);
    if (ret == CDD_IPC_NOT_OK) {
        printf("Callback:Ept[%d] senddata remote[0x%x]failure\n", pept->UniqueId, src_addr);
        return CDD_IPC_NOT_OK;
    } else {
        if (print_flag) {
            printf("Callback:Ept[%d] loopback data from remote[0x%X] success\n", pept->UniqueId, src_addr);
        }
    }

    return IPC_PKG_HANDLE;
}

/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/
void Cdd_Ipc_demo_initial(void)
{
    Cdd_Ipc_Demo_Rx_Register(SampleEpt_R0Kernel_Test_ID1);
#if defined(SPIPhy5_IPC_MODE) && (SPIPhy5_IPC_MODE == STD_ON)
#if defined(SPI_5_ENABLED) && (SPI_5_ENABLED == STD_ON)
	Irq_Request(IRQ_NUM_SAFETY_SPI_SLV_0, Spi_DWspi_IsrTCF_SPI_5);
	Irq_Enable(IRQ_NUM_SAFETY_SPI_SLV_0);
#endif
#endif
}


/* First: recv msg
 * Second: send the same msg*/
void Cdd_Ipc_Demo_RW_Test(IpcEptIdx ept_idx)
{
    int ret;

    //loopback test
    ret = UserLoopbackProcess(ept_idx);
    if(ret == CDD_IPC_NOT_OK){
        printf("Cdd_Ipc_Demo_RW_Test: ept[%d] test failure\n", ept_idx);
    }
}

/* First: send the fixed msg
 * Second: recv msg
 * Third: compare send and recv */
int Cdd_Ipc_Demo_WR_Test(IpcEptIdx ept_idx)
{
    int i;
    int ret = CDD_IPC_OK;
    char send_buffer[RL_BUFFER_PAYLOAD_SIZE];
    char recv_buffer[RL_BUFFER_PAYLOAD_SIZE];
	struct send_data * p_head = NULL;
	int min_len = sizeof(struct send_data);
    int RxGetLen = 0;
    uint32 time = 0;

#ifndef IPC_MCU_IS_PRESIDER
	if (SampleEpt_R0Kernel_Test_ID1 == ept_idx) {
		return 0
	}
#endif
	if (mcal_ipc_test == 0) {
		return 0;
	}

	ret = IpcEptLinkStatusCheck(ept_idx);
	if(LINK_UP != ret) {
		return CDD_IPC_NOT_READY;
	}

	if(msg_counter > 255) {
		msg_counter = 0;
	}
	p_head = (struct send_data *)send_buffer;
	p_head->header = 0x1234;
	p_head->cmd = LP_MCAL_TEST;
	p_head->crc_code = 0;
	p_head->msg_count = msg_counter++;
	p_head->payload_len = RL_BUFFER_PAYLOAD_SIZE - min_len;

	for (i = min_len; i < RL_BUFFER_PAYLOAD_SIZE; i++) {
		send_buffer[i] = i + 10;
	}

	ret = IpcSendData(ept_idx, send_buffer, RL_BUFFER_PAYLOAD_SIZE);
	if (ret == CDD_IPC_NOT_OK) {
		printf("Cdd_Ipc_Demo_WR_Test: ipc send failure\n");
		return CDD_IPC_NOT_OK;
	}

    memset(recv_buffer, 0, RL_BUFFER_PAYLOAD_SIZE);
    time = Mcal_GetCurrTime(TIME_MSEC);
    while(1) {
        RxGetLen = IpcReadData(ept_idx, recv_buffer, RL_BUFFER_PAYLOAD_SIZE);
        if (RxGetLen > 0) {
            printf("Cdd_Ipc_Demo_WR_Test: ept[%d] get one msg, msg size is %d byte\n", ept_idx, RxGetLen);
			ret = ax_memcmp(recv_buffer, send_buffer, RL_BUFFER_PAYLOAD_SIZE);
			if (ret != 0) {
				printf("Cdd_Ipc_Demo_WR_Test ept[%d] test failed\n", ept_idx);
				printf("debug send buffer, min_len=%d, payload_len=%d:\n", min_len,p_head->payload_len);
				for (i = 0; i < RL_BUFFER_PAYLOAD_SIZE; i++) {
					printf("0x%x ", send_buffer[i]);
					if (i % 8 == 7) {
						printf("\n");
					}
				}
				printf("\n");
				printf("debug recv buffer:\n");
				for (i = 0; i < RL_BUFFER_PAYLOAD_SIZE; i++) {
					printf("0x%x ", recv_buffer[i]);
					if (i % 8 == 7) {
						printf("\n");
					}
				}
				break;
			} else {
				printf("Cdd_Ipc_Demo_WR_Test ept[%d] test pass\n", ept_idx);
				break;
			}
		}else if (RxGetLen < 0){
			printf("Cdd_Ipc_Demo_WR_Test ept[%d] receive data error\n", ept_idx);
			ret = CDD_IPC_NOT_OK;
			break;
		}
		if((Mcal_GetCurrTime(TIME_MSEC) - time) >= 50) {
			printf("Cdd_Ipc_Demo_WR_Test ept[%d] receive data timeout, exit test\n", ept_idx);
			mcal_ipc_test = 0;
			break;
		}
	}

    return ret;
}

/* ring-buf test */
void Cdd_Ipc_RB_Test(void)
{
    int ret, err = 0;
    char read_data = 0x0;
    char test_data = 0x21;
    char temp_data[RINGBUFFER_SIZE] = {0x11,0x12,0x13,0x14,0x15};
    ret = ipc_circular_buf_init(&rb_demo, demo_ringbuffer, sizeof(demo_ringbuffer));
    if(ret < 0){
        err++;
        goto out;
    }

    for(int i = 0;i < RINGBUFFER_SIZE; i++){
        ret = ipc_circular_buf_put(&rb_demo, &temp_data[i], sizeof(char));
        if (ret != 1) {
            err++;
            printf("first write data failure\n");
            goto out;
        }
    }

    if (TRUE != circular_buf_full(&rb_demo)) {
        err++;
        printf("buffer full check failure\n");
        goto out;
    }

    ret = ipc_circular_buf_put(&rb_demo, &test_data, sizeof(char));
    if (ret != -1) {
        err++;
        printf("rinfbuffer overlap test failure\n");
        goto out;
    }

    for(int i = 0;i < RINGBUFFER_SIZE; i++){
        ret = ipc_circular_buf_get(&rb_demo, &read_data, sizeof(char));
        if(ret < 0){
            err++;
            printf("rinfbuffer get data test failure\n");
            goto out;
        }

        if (i < RINGBUFFER_SIZE - 1) {
            if (read_data != temp_data[i + 1]) {
                err++;
                printf("rinfbuffer compare data faiure1\n");
                goto out;
            }
        } else {
            if (read_data != test_data) {
                err++;
                printf("rinfbuffer compare data faiure2\n");
                goto out;
            }
        }
    }

    ret = circular_buf_empty(&rb_demo);
    if (ret != TRUE) {
        err++;
        printf("rinfbuffer empty test failure\n");
        goto out;
    }

out:
    printf("M57TEST-SAFETY-IPC_RB-0001 Test %s\n", (err)?"Failure":"success");
}

#define IPC_STOP_SEC_CODE
#include "Ipc_MemMap.h"

#ifdef __cplusplus
}
#endif
