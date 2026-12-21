/**
*   @file    Ipc_Axlookat.c
*   @implements     Ipc_Axlookat.c_Artifact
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
#include "Ipc_Axlookat.h"
#include "McalLib.h"
#include "Mcu.h"
#if IPC_AXLOOKAT_EN
/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*									   LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
#define IPC_START_SEC_CODE
#include "Ipc_MemMap.h"

/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/
int Cdd_Ipc_Axlookat_cb(struct IpcEptType* pept, char* pmsg, sint32 data_size, uint32 src_addr)
{
	int i;
	printf("Cdd_Ipc_Axlookat_cb: rpmsg read call back, src:0x%x \n", src_addr);
	for (i = 0; i < data_size; i++) {
		printf("0x%x ",*(pmsg++));
		if (i % 4 == 3) {
			printf("\n");
		}
	}

	return 0;
}

int Cdd_Ipc_Axlookat(void)
{
	uint32 i;
    int ret = CDD_IPC_OK;
    int RxGetLen = 0;
    int s32EptId = (int)SampleEpt_Axlookat_ID;
    char s8Buffer[RL_BUFFER_PAYLOAD_SIZE];
	unsigned int *u32BufferPtr;
	unsigned int u32ReadBuffer[20];

	if (LINK_UP != IpcEptLinkStatusCheck(s32EptId)) {
		return CDD_IPC_NOT_READY;
	}

    (void)memset(s8Buffer, 0, RL_BUFFER_PAYLOAD_SIZE);
    (void)memset(u32ReadBuffer, 0, sizeof(u32ReadBuffer));

	//printf("Cdd_Ipc_Axlookat test\n");
    RxGetLen = IpcReadData(s32EptId, s8Buffer, (int)RL_BUFFER_PAYLOAD_SIZE);
    if (RxGetLen > 0) {
		u32BufferPtr = (unsigned int *)s8Buffer;
        //printf("Endpoint[%d] get one msg, msg size is %d byte\n", s32EptId, RxGetLen);
		//printf("d0:0x%x\n",u32BufferPtr[0]);
		//printf("d1:0x%x\n",u32BufferPtr[1]);
		//printf("d2:0x%x\n",u32BufferPtr[2]);
		if (0xa0U == u32BufferPtr[0]) {	// ax_lookat read
			printf("ax_lookat read reg: 0x%x num: %d\n", u32BufferPtr[1], u32BufferPtr[2]);
			for(i = 0U; i < u32BufferPtr[2]; i++) {
				u32ReadBuffer[i] = REG_READ32(u32BufferPtr[1] + 0x4U * i);
				//printf("ax_lookat read reg: 0x%x val: 0x%x\n", u32BufferPtr[1] + 0x4 * i, u32ReadBuffer[i]);
			}
			(void)memcpy(s8Buffer, u32ReadBuffer, i * 4U);
			ret = IpcSendData(s32EptId, s8Buffer, i * 4U);
			if(ret == CDD_IPC_NOT_OK){
				printf("endpoint[%d] senddata failure\n", s32EptId);
				return CDD_IPC_NOT_OK;
			}
		} else if (0xa1U == u32BufferPtr[0]) {	// ax_lookat write
			printf("ax_lookat write reg: 0x%x val: 0x%x\n", u32BufferPtr[1], u32BufferPtr[2]);
			REG_WRITE32(u32BufferPtr[1], u32BufferPtr[2]);
		} else {
            printf("ax_lookat cmd:0x%x is error\n", u32BufferPtr[0]);
            return CDD_IPC_NOT_OK;
		}
    }else if(RxGetLen < 0){
        printf("endpoint[%d] receive data error\n", RxGetLen);
        ret = CDD_IPC_NOT_OK;
    }

    return ret;
}

#define IPC_STOP_SEC_CODE
#include "Ipc_MemMap.h"
#endif //IPC_AXLOOKAT_EN

#ifdef __cplusplus
}
#endif
