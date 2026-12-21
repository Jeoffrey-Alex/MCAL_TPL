/**
*   @file    Ipczc_Demo.c
*   @implements     Ipczc_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup Ipczc_MODULE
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
#include "Ipczc_Demo.h"
#include "McalLib.h"
#include "Ipc_zc.h"

#if SUPPORT_RPZC_E2E_EN
#include "Crc.h"
#include "e2e_api_p04.h"
#endif
#if SUPPORT_RPZC_DMA_EN
#include "Axdma.h"
#endif
/*==================================================================================================
*                                      LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
struct ipczc_buffer_demo{
    sint32 id;
    uint32 startAddr;
    uint32 size;
};

/*==================================================================================================
*                                      LOCAL MACROS
==================================================================================================*/
#define IPCZC_TEST_DATA_LEN		0x1000
#define IPCZC_TEST_RATE         1
/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
static int error_cb_demo(sint32 buffer_id, IpcZCErrorType etype);
static int avail_cb_demo(sint32 buffer_id);
static int receive_cb_demo(sint32 buffer_id);
static int destryed_cb_demo(sint32 buffer_id);

static BufferCBFunc cbfunc = {
    .available_inform_cb = avail_cb_demo,
    .destryed_inform_cb = destryed_cb_demo,
    .rsv_inform_cb = receive_cb_demo,
    .error_cb = error_cb_demo,
};
static struct ipczc_buffer_demo read_process;
static struct ipczc_buffer_demo write_process;
static int ipczc_demo_received_len = 0;
static int ipczc_demo_received_offset = 0;
#if IPCZC_TEST_RATE
static unsigned char test_buffer[IPCZC_TEST_DATA_LEN] = {0};
uint64 time_ack = 0;
uint64 time_read = 0;
uint64 test_times = 0;
#endif

#if SUPPORT_RPZC_E2E_EN
#define RPZC_E2E_HEADER_LEN		12
E2E_P04ProtectStateType gProtectStatePtr;
E2E_P04CheckStateType gCheckStatePtr;
E2E_P04ConfigType gConfigPtr;
#endif
/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
#if SUPPORT_RPZC_E2E_EN
static int Ipczc_demo_e2e_initial(void)
{
	if (0 != E2E_P04ProtectInit(&gProtectStatePtr)) {
		printf("E2E P04ProtectInit failed!!!. \n");
		return -1;
	}
	if (0 != E2E_P04CheckInit(&gCheckStatePtr)) {
		printf("E2E P04CheckInit failed!!!. \n");
		return -1;
	}
	gConfigPtr.DataID = 0x1234abcd;
	gConfigPtr.Offset = 0;
	gConfigPtr.MinDataLength = IPCZC_TEST_DATA_LEN * 8;	//fixed length of bits
	gConfigPtr.MaxDataLength = IPCZC_TEST_DATA_LEN * 8;
	/* Number of consecutive failures allowed, cStatePtr.Counter don't update when check error,MaxDeltaCounter must greater than numbers of consecutive failures */
	gConfigPtr.MaxDeltaCounter = 4;
	return 0;
}
#endif

static int error_cb_demo(sint32 buffer_id, IpcZCErrorType etype)
{

    switch(etype){
        case ZC_LAST_DATA_NOT_READ:
            printf("buffer[%d] get a last data don't read error\n", buffer_id);
            break;
        default:
            printf("unknown error command\n");
            break;
    }

    return 0;
}

/* for debug, unused for user */
static int avail_cb_demo(sint32 buffer_id)
{
    int ret;
    struct ipczc_buffer_demo* demo_buffer;
    switch(buffer_id){
        case SampleZC_Read_ID0:
            demo_buffer = &read_process;
            break;
        case SampleZC_Write_ID1:
            demo_buffer = &write_process;
            break;
        default:
            printf("Illegal buffer id-%d\n", buffer_id);
            return -2;
    }

    ret = IpcZcGetBufferInfor(demo_buffer->id, &demo_buffer->startAddr, &demo_buffer->size);
    if (ret) {
        return -1;
    }
    //printf("buffer[%d] get buffer addr[0x%x], buffer size[0x%x]\n", demo_buffer->id, demo_buffer->startAddr, demo_buffer->size);
    return 0;
}

static int receive_cb_demo(sint32 buffer_id)
{
    int ret;
    sint32 read_offset;
    //sint32 write_offset = 0;
    uint32 need_ack = 0;
#if IPCZC_TEST_RATE
    uint64 time_start = 0;
    uint64 time_cpy = 0;
#endif

    if(buffer_id != read_process.id){
        printf("Illegal buffer id-%d\n", buffer_id);
    }

    if((FALSE == IpcZcBufferIsAvailablebyId(read_process.id)) || (FALSE == IpcZcBufferIsAvailablebyId(write_process.id))){
        printf("Some buffer is not available\n");
        return -3;
    }

    /* get receive data information */
    ret = IpcZcBufferHasData(read_process.id, &read_offset, &need_ack);
    if(ret <= 0){
        printf("strange things happend, we can't get data\n");
        return -1;
    }

	ipczc_demo_received_len = ret;
	ipczc_demo_received_offset = read_offset;
    //printf("read process get data, offset is 0x%x, size is 0x%x\n", read_offset, read_len);
	//user should copy data to user's ringbuffer, and handle it in the period task
    //memcpy((char*)write_process.startAddr + write_offset, (char*)(read_process.startAddr + read_offset), read_len);
#if IPCZC_TEST_RATE
    time_start = Mcal_GetCurrTime(TIME_USEC);
#if SUPPORT_RPZC_DMA_EN
    /* If DDR is used, the read_process.startAddr also needs to be converted to a physical address first */
    uint64 test_buffer_phyaddr = Mcal_Virt2PhyAddr((uint32)test_buffer);
    Axdma_Memcpy(test_buffer_phyaddr, read_process.startAddr + read_offset, ipczc_demo_received_len);
#else
    memcpy(test_buffer, (char*)(read_process.startAddr + read_offset), ipczc_demo_received_len);
#endif
    time_cpy = Mcal_GetCurrTime(TIME_USEC);
#endif

#if IPCZC_TEST_RATE
    time_read = time_cpy - time_start;
#endif
    /* The IPCZC driver automatically processes ACK based on the return value */
    return need_ack;
}

static int destryed_cb_demo(sint32 buffer_id)
{
    switch(buffer_id){
        case SampleZC_Read_ID0:
            IpcZcBufferDestroy(read_process.id);
            break;
        case SampleZC_Write_ID1:
            IpcZcBufferDestroy(write_process.id);
            break;
        default:
            printf("Illegal buffer id-%d\n", buffer_id);
            return -2;
    }
    //printf("buffer[%d] receive destroy cmd\n", demo_buffer->id);
    return 0;
}
/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/
void Ipczc_demo_initial(void)
{
    read_process.id = SampleZC_Read_ID0;
    write_process.id = SampleZC_Write_ID1;

    IpcZcCallbackFuncRegister(read_process.id, cbfunc);
    IpcZcCallbackFuncRegister(write_process.id, cbfunc);
#if SUPPORT_RPZC_E2E_EN
#ifndef SUPPORT_TEST_CASE_CDD_CRC
    Crc_Init();
#endif
    Ipczc_demo_e2e_initial();
#endif
}

void Ipczc_Demo(void)
{
    int ret;
    sint32 write_offset = 0;
#if IPCZC_TEST_RATE
    uint64 time_start = 0;
    uint64 time_cpy = 0;
    uint64 time_end = 0;
    uint64 diff_time_us;
    uint64 rate_MBps;
    int received_len = 0;
#endif

    // handle user's data
    if (ipczc_demo_received_len > 0) {
        received_len = ipczc_demo_received_len;
        ipczc_demo_received_len = 0;
        //check whether the size of buffer is sufficient
        if ((write_offset + received_len) <= write_process.size) {
			/* copy data in receive buffer of ipczc sharememory
			 * user should copy data to user's ringbuffer durring receive_cb_demo, and handle ringbuffer not sharememory here
			 * because if it is not copied in time, it may have been overwritten */
#if IPCZC_TEST_RATE
#if SUPPORT_RPZC_E2E_EN
			int i;
			/* check e2e of received data */
			if (0 != E2E_P04Check(&gConfigPtr, &gCheckStatePtr, test_buffer, received_len)) {
				printf("%s E2E P04 Check data failed, Header:\n", __func__);
				for(i = 0; i < RPZC_E2E_HEADER_LEN; i++) {
					printf("0x%x ",test_buffer[i]);
				}
				printf("\n");
			} else {
				if (gCheckStatePtr.Status == E2E_P04STATUS_ERROR ||
							gCheckStatePtr.Status == E2E_P04STATUS_REPEATED ||
							gCheckStatePtr.Status == E2E_P04STATUS_WRONGSEQUENCE) {
					printf("%s E2E P04 Check resoult failed!!!\n", __func__);
					for(i = 0; i < RPZC_E2E_HEADER_LEN; i++) {
						printf("0x%x ",test_buffer[i]);
					}
					printf("\n");
				}
			}
			/* protect e2e of send data */
			if (0 != E2E_P04Protect(&gConfigPtr, &gProtectStatePtr, test_buffer, received_len))
			{
				printf("%s E2E P04 Protect data failed!!!\n", __func__);
			}
			else
			{
				printf("%s E2E P04 Protect header:\n", __func__);
				for(i = 0; i < RPZC_E2E_HEADER_LEN; i++) {
					printf("0x%x ",test_buffer[i]);
				}
				printf("\n");
			}
#endif
            time_start = Mcal_GetCurrTime(TIME_USEC);
#if SUPPORT_RPZC_DMA_EN
			/* If DDR is used, the read_process.startAddr also needs to be converted to a physical address first */
			uint64 test_buffer_phyaddr = Mcal_Virt2PhyAddr((uint32)test_buffer);
			Axdma_Memcpy(write_process.startAddr + write_offset, test_buffer_phyaddr, received_len);
#else
            memcpy((char*)write_process.startAddr + write_offset, test_buffer, received_len);
#endif
            time_cpy = Mcal_GetCurrTime(TIME_USEC);
#else	//IPCZC_TEST_RATE
#if SUPPORT_RPZC_DMA_EN
			/* If DDR is used, all startAddr also needs to be converted to a physical address first */
			Axdma_Memcpy(write_process.startAddr + write_offset, read_process.startAddr + read_offset, received_len);
#else
            memcpy((char*)write_process.startAddr + write_offset, (char*)(read_process.startAddr + ipczc_demo_received_offset), received_len);
#endif
#endif	//IPCZC_TEST_RATE
            //send data to remote
            ret = IpcZcTransferData(write_process.id, write_offset, received_len, 100000);
            if(ret < 0){
                printf("ipc send data fail\n");
            }
#if IPCZC_TEST_RATE
			else
			{
				time_end = Mcal_GetCurrTime(TIME_USEC);
				diff_time_us = time_end - time_start - 30;
				rate_MBps = (received_len / 1024 * 1000000) / (diff_time_us * 1024);
				/* Useless, to avoid compilation warning errors only */
				if (time_cpy == 0 || rate_MBps == 0) {
					//printf("%s test failed\n",__func__);
				}
#if 0
				/* If you run a speed test tool and conduct tests multiple times in a row, please do not enable the log printing below */
				printf("ipczc test[%llu] takes %llu us to send %dKB data, rate[%llu MByte/s]\n", test_times++, diff_time_us, received_len / 1024, rate_MBps);
				printf("ipczc mcal takes %llu us to read %dKB data \n", time_read, received_len / 1024);
				printf("ipczc mcal takes %llu us to write %dKB data \n", time_cpy - time_start, received_len / 1024);
                //printf("ipczc wait ack takes %llu us(inclued linux copy)\n", time_ack);
                printf("\n");
#endif
			}
#endif
        } else {
            printf("write process buffer size[0x%x] can't satisfy read size[0x%x]\n", write_process.size, (write_offset + received_len));
        }
    }

}

#ifdef __cplusplus
}
#endif
