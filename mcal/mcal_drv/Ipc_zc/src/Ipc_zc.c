//PRQA S 0292, 0816,4542,4532,1055,3332,3408 EOF
/**
 *   @file    Ipc_zc.c
 *   @implements this file contains ipc zero copy api's implements
 *   @version 1.0.0
 *
 *   @brief   AUTOSAR Ipc high level code.
 *   @details This file contains the Autosar IPC driver high level code.
 *
 *   @addtogroup Ipc_MODULE
 *   @{
 */
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : GIC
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
extern "C"{
#endif

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Ipc_zc.h"
#include "StdRegMacros.h"
#include "McalLib.h"
#if IPC_ZC_BUFFER_BY_DDR
#include "McalLib.h"
#endif
/*=================================================================================================
*                                      LOCAL VARIABLES
=================================================================================================*/
#define  IPCZC_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Ipczc_MemMap.h"
IpcZCElement* gpZCElement;
#define  IPCZC_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Ipczc_MemMap.h"

#define  IPCZC_START_SEC_VAR_NO_INIT_32
#include "Ipczc_MemMap.h"

sint32 gZCNumber;
volatile sint32 gZCAckErr;

#if IPCZC_TEST_RATE
extern uint64 time_ack;
#endif

#define  IPCZC_STOP_SEC_VAR_NO_INIT_32
#include "Ipczc_MemMap.h"
/*=================================================================================================
*                                       LOCAL FUNCTIONS
=================================================================================================*/
#define  IPCZC_START_SEC_CODE
#include "Ipczc_MemMap.h"
static inline uint32 ipc_zc_addr_translate(uint64 phyaddr)
{
#if IPC_ZC_BUFFER_BY_DDR
	uint32 virt_address;
	virt_address = Mcal_Phy2VirtAddr(phyaddr);
    return virt_address;
#else
    return (uint32)phyaddr;
#endif
}

__attribute__((noinline)) static int rpbuf_compose_service_message(uint8 *msg, int cmd,
					 void *content)
{
	uint8 *p;
    struct rpzc_message_header header;
	struct rpzc_message_trailer trailer;

	if (cmd == (int)RPZC_SERVICE_CMD_UNKNOWN || cmd >= (int)RPZC_SERVICE_CMD_MAX) {
		return -1;
	}

	header.preamble = RPZC_MESSAGE_PREAMBLE;
	header.command = (uint8)cmd;

	header.content_len = (uint16)rpzc_service_message_content_len[cmd];
	if (header.content_len > (uint16) RPZC_SERVICE_MESSAGE_LENGTH_MAX
			- sizeof(struct rpzc_message_header)
			- sizeof(struct rpzc_message_trailer)) {
		return -1;
	}

	trailer.postamble = RPZC_MESSAGE_POSTAMBLE;

	p = msg;
	(void)memcpy(p, &header, sizeof(header));
	p += sizeof(header);
	(void)memcpy(p, content, header.content_len);
	p += header.content_len;
	(void)memcpy(p, &trailer, sizeof(trailer));

	return (int)(sizeof(header) + header.content_len + sizeof(trailer));
}

static sint32 ipc_zc_msg_send(sint32 EpdIdx, sint32 cmd, char* payload_buffer)
{
    sint32 ret = 0;
    uint8 msg[RPZC_SERVICE_MESSAGE_LENGTH_MAX] = {0};
	sint32 msg_len;

	/* add rpmsg header */
    ret = rpbuf_compose_service_message(msg, cmd, payload_buffer);
    if (ret < 0) {
        return -1;
    }

    msg_len = ret;
    ret = IpcSendData(EpdIdx, msg, (uint32)msg_len);
    if (ret != CDD_IPC_OK) {
        return -2;
    }

    return 0;
}

static sint32 ipc_zc_send_ack(sint32 BufferId)
{
    sint32 ret = 0;
    IpcZCElement* temp = gpZCElement;
    struct rpzc_content_buffer_ack msg = {0};

    msg.id = (uint32)BufferId;
    ret = ipc_zc_msg_send((sint32)temp->EndpointIdx, (sint32)RPZC_SERVICE_CMD_BUFFER_ACK, (char*)&msg);
    if (ret < 0) {
        return -1;
    }
    return 0;
}

static sint32 ipc_zc_buffer_create_msg_send(sint32 BufferId)
{
    sint32 ret = 0;
    IpcZCElement* temp = gpZCElement;
    struct rpzc_content_buffer_created msg = {0};
    ax_memcpy(msg.name, temp->Buffer[BufferId].BufferName, RPZC_NAME_SIZE);
    msg.id = (uint32)temp->Buffer[BufferId].BufferID;
    msg.pa = temp->Buffer[BufferId].PhyAddr;
    msg.len = (uint32)temp->Buffer[BufferId].BufferSize;

    /* kernel use available label to detect whether reply a buffer create msg */
    msg.is_available = temp->Buffer[BufferId].IsAvail;
    ret = ipc_zc_msg_send((sint32)temp->EndpointIdx, (int)RPZC_SERVICE_CMD_BUFFER_CREATED, (char*)&msg);
    if (ret < 0) {
        return -1;
    }
    return 0;
}

/*Timeoutus: > 0 wait us, = 0 no wait, < 0 loop wait*/
static sint32 ipc_zc_transfer_msg_send(sint32 BufferId, sint32 Offset, sint32 WriteSize, sint32 Timeoutus)
{
    sint32 ret = 0;
    IpcZCElement* temp = gpZCElement;
    struct rpzc_content_buffer_transmitted msg = {0};

    msg.id = (uint32)BufferId;
    msg.offset = (uint32)Offset;
    msg.data_len = (uint32)WriteSize;
    if (Timeoutus != 0) {
        msg.flags = BUFFER_SYNC_TRANSMIT;
        temp->Buffer[BufferId].zcfsm.tx_state = ZC_FSM_WAIT_TRANSFER_ACK;
        /*if (Timeoutus > 0) {
            temp->Buffer[BufferId].zcfsm.endtime_us = Mcal_GetCurrTime(TIME_USEC) + Timeoutus;
        }*/
    }

    ret = ipc_zc_msg_send((sint32)temp->EndpointIdx, (sint32)RPZC_SERVICE_CMD_BUFFER_TRANSMITTED, (char*)&msg);
    if (ret < 0) {
		printf("%s[%d] msg send failed\n",__func__,__LINE__);
        return -1;
    }

#if defined(IPC_ZC_POLLING_ACK_EN) && (IPC_ZC_POLLING_ACK_EN == 0)
    /* this buffer need wait ack from remote core */
    if (temp->Buffer[BufferId].zcfsm.tx_state == ZC_FSM_WAIT_TRANSFER_ACK) {
#if IPCZC_TEST_RATE
		time_ack = Mcal_GetCurrTime(TIME_USEC);
#endif
        do {
            if ((boolean)FALSE == IpcZcBufferIsAvailablebyId((sint32)temp->Buffer[BufferId].BufferID)) {
				printf("%s[%d] msg send wait ack buffer is available\n",__func__,__LINE__);
                return -2;
            }

            if (Timeoutus >= 0) {
                Mcal_DelayUs(1);
                if (Timeoutus-- <= 0) {
                // if (Mcal_GetCurrTime(TIME_USEC) > temp->Buffer[BufferId].zcfsm.endtime_us) {
					printf("%s msg send wait ack failed\n",__func__);
                    return -3;
                }
            }

        } while(temp->Buffer[BufferId].zcfsm.tx_state == ZC_FSM_WAIT_TRANSFER_ACK);
#if IPCZC_TEST_RATE
		time_ack = Mcal_GetCurrTime(TIME_USEC) - time_ack;
#endif
    }
#endif
    return 0;
}

static sint32 ipc_zc_buffer_destryed_msg_send(sint32 BufferId)
{
    sint32 ret = 0;
    IpcZCElement* temp = gpZCElement;
    struct rpzc_content_buffer_destryed msg = {0};

    temp->Buffer[BufferId].IsAvail = 0;
    msg.id = (uint8)BufferId;
    ret = ipc_zc_msg_send((sint32)temp->EndpointIdx, (sint32)RPZC_SERVICE_CMD_BUFFER_DESTROYED, (char*)&msg);
    if (ret < 0) {
        return -1;
    }
    return 0;
}

static sint32 ipc_zc_need_available_inform_check(IpcZCBuffer* Buffer, struct rpzc_content_buffer_created* reg)
{

    if((Buffer->IsAvail == (boolean)FALSE) || (Buffer->BufferID != (sint32)reg->id) ||
	    (Buffer->BufferSize != (sint32)reg->len) || (Buffer->PhyAddr != reg->pa)) {
        return 1;
    }

    return 0;
}

static sint32 ipc_zc_buffer_register_msg_sanity_check(struct rpzc_content_buffer_created* reg)
{
    if((reg->pa == 0x0UL) || (reg->len == 0U)){
        return 1;
    }

    return 0;
}

/* Synchronize the buffer information of the remote end
 * Set the flag of buffer to 1 ro indicate availability */
static sint32 ipc_zc_buffer_register_msg_handle(void* buffer)
{
    int i;
    sint32 ret;
    sint32 need_update = 0;
    struct rpzc_content_buffer_created* reg = (struct rpzc_content_buffer_created*) buffer;
    for (i = 0; i < (int)gZCNumber; i++) {
        ret = strncmp(gpZCElement->Buffer[i].BufferName, (char*)reg->name, RPZC_NAME_SIZE);
        if (0 == ret) {
            if (NULL == gpZCElement->Buffer[i].cb_func.rsv_inform_cb) {
                printf("ipczc buffer create failed: none match any app\n");
				return -1;
            }
            if (0 !=ipc_zc_buffer_register_msg_sanity_check(reg)) {
                return -3;
            }

            need_update = ipc_zc_need_available_inform_check(&gpZCElement->Buffer[i], reg);

            if (0 != need_update) {
                gpZCElement->Buffer[i].BufferSize = (sint32)reg->len;
                gpZCElement->Buffer[i].PhyAddr = reg->pa;
                /* when we use ddr address, we need map phyaddr to virtaddr */
                gpZCElement->Buffer[i].VirtAddr = ipc_zc_addr_translate(gpZCElement->Buffer[i].PhyAddr);
            }

            gpZCElement->Buffer[i].IsAvail = TRUE;

            /* when this buffer is not avail, we need send buffer id to kernel */
            if (0U == reg->is_available) {
                ret = ipc_zc_buffer_create_msg_send(gpZCElement->Buffer[i].BufferID);
                if (ret < 0) {
                    return -2;
                }
            }
            if (0 != need_update) {
                if (NULL != gpZCElement->Buffer[i].cb_func.available_inform_cb) {
                    gpZCElement->Buffer[i].cb_func.available_inform_cb(gpZCElement->Buffer[i].BufferID);
                }
            }

            return 0;
        }
    }
    return -1;
}

static void ipc_zc_buffer_clear(IpcZCBuffer* Buffer)
{
    Buffer->RsvReadLength = -1;
    Buffer->RsvReadOffset = -1;
    Buffer->IsAvail = FALSE;
    Buffer->zcfsm.tx_state = ZC_FSM_TX_IDLE;
    //Buffer->zcfsm.rx_state = ZC_FSM_RX_IDLE;
}

static sint32 ipc_zc_buffer_unregister_msg_handle(void* buffer)
{
    struct rpzc_content_buffer_destryed* reg = (struct rpzc_content_buffer_destryed*) buffer;

    if (gpZCElement->Buffer[reg->id].IsAvail != (boolean) TRUE) {
        return -1;
	}
    ipc_zc_buffer_clear(&gpZCElement->Buffer[reg->id]);

    if (NULL != gpZCElement->Buffer[reg->id].cb_func.destryed_inform_cb) {
        gpZCElement->Buffer[reg->id].cb_func.destryed_inform_cb(gpZCElement->Buffer[reg->id].BufferID);
    }

    return 0;
}

static sint32 ipc_zc_buffer_ack_handle(void* buffer)
{
    struct rpzc_content_buffer_ack* ack = (struct rpzc_content_buffer_ack*) buffer;
    if (ZC_FSM_WAIT_TRANSFER_ACK == gpZCElement->Buffer[ack->id].zcfsm.tx_state) {
        gpZCElement->Buffer[ack->id].zcfsm.tx_state = ZC_FSM_TX_IDLE;
    } else {
        //todo list: error callback
    }
    return 0;
}

static sint32 ipc_zc_buffer_transmitted_msg_handle(void* buffer)
{
    int ret;
    IpcZCBuffer* tempbuffer;
    struct rpzc_content_buffer_transmitted* reg = (struct rpzc_content_buffer_transmitted*) buffer;

	/* get user's buffer which define in cfg file */
    tempbuffer = &gpZCElement->Buffer[reg->id];
    if ((tempbuffer->RsvReadLength >= 0) || (tempbuffer->RsvReadOffset >= 0)) {
        //todo list: call a error callback func to inform user that last data don't read
        tempbuffer->cb_func.error_cb(tempbuffer->BufferID, ZC_LAST_DATA_NOT_READ);
    }
    tempbuffer->RsvReadLength = (sint32)reg->data_len;
    tempbuffer->RsvReadOffset = (sint32)reg->offset;
    tempbuffer->RxAckFlag = (sint32)reg->flags;

    if (NULL != tempbuffer->cb_func.rsv_inform_cb) {
		/* trigger user's callback to handel data */
        ret = tempbuffer->cb_func.rsv_inform_cb(tempbuffer->BufferID);
        if (ret > 0) {
            /* Send an ACK within the interrupt.
             * If the send failed, record it and send it again within the mainfunc */
            ret = ipc_zc_send_ack(tempbuffer->BufferID);
            if (ret < 0) {
                gZCAckErr = 1;
                return -2;
            } else {
                gZCAckErr = 0;
            }
        }
    }
    return 0;
}

/* callback by rpmsg when ipc-zc-ept recv data.
 * mainly used for automatically handing CMD of DESTROYED and ACK */
static int ipc_zc_msg_quick_handle_cb(struct IpcEptType* ept, char* pmsg, sint32 data_size, uint32 src_addr)
{
    int ret = IPC_PKG_HANDLE;
    char* payload_buffer;
    struct rpzc_message_header* phead;
    struct rpzc_message_trailer* ptail;

    if(ept->UniqueId != (int)gpZCElement->EndpointIdx){
        return IPC_PKG_HANDLE;
    }

    /* sainty check */
    phead = (struct rpzc_message_header*)pmsg;
    if ((phead->preamble != (uint8)RPZC_MESSAGE_PREAMBLE) || (phead->command >= (uint8)RPZC_SERVICE_CMD_MAX)) {
        return IPC_PKG_HANDLE;
    }

    ptail = (struct rpzc_message_trailer*)(pmsg + sizeof(struct rpzc_message_header) + rpzc_service_message_content_len[phead->command]);
    if ((uint8)RPZC_MESSAGE_POSTAMBLE != ptail->postamble) {
        return IPC_PKG_HANDLE;
    }

    payload_buffer = pmsg + sizeof(struct rpzc_message_header);
    switch (phead->command) {
    case (uint8)RPZC_SERVICE_CMD_BUFFER_DESTROYED:
        (void)ipc_zc_buffer_unregister_msg_handle(payload_buffer);
        break;
    case (uint8)RPZC_SERVICE_CMD_BUFFER_ACK:
        (void)ipc_zc_buffer_ack_handle(payload_buffer);
        break;
    case (uint8)RPZC_SERVICE_CMD_BUFFER_CREATED:
        (void)ipc_zc_buffer_register_msg_handle(payload_buffer);
        break;
    case (uint8)RPZC_SERVICE_CMD_BUFFER_TRANSMITTED:
        (void)ipc_zc_buffer_transmitted_msg_handle(payload_buffer);
        break;
    default:
        ret = IPC_PKG_NOT_HANDLE;
	break;
    }

    return ret;
}

/* get configuration, config in cfg file  */
static sint32 ipc_zc_buffer_initial(IpcZCElement* zcelement, sint32 elenumber)
{
	int32_t i;
    if ((NULL == zcelement) || (0 == elenumber)) {
        return -1;
    }
    for (i = 0; i < elenumber; i++) {
        if (zcelement->Buffer[i].BufferID != i) {
		    printf("%s buffer[%d] config error, BufferID must match with index of Buffer[]\n",__func__,i);
            return -1;
        }
    }
    gpZCElement = zcelement;
    gZCNumber = elenumber;
    return 0;
}

static void ipc_zc_buffer_uninitial(void)
{
    int i;
    for (i = 0; i < gZCNumber; i++) {
        ipc_zc_buffer_clear(&gpZCElement->Buffer[i]);
    }

    gpZCElement = NULL;
    gZCNumber = 0;
}
#define  IPCZC_STOP_SEC_CODE
#include "Ipczc_MemMap.h"
/*=================================================================================================
*                                       GLOBAL FUNCTIONS
=================================================================================================*/
#define  IPCZC_START_SEC_CODE
#include "Ipczc_MemMap.h"

/*================================================================================================*/
/**
* @brief          Ipc zero copy driver callback register
* @details        Use this api to register callback function
*
* @param[in]      BufferId: the buffer id
* @param[in]      cbfunc: use to register's callback function
*
* @retval         0-register success, -1-register failure
*
* @implements
* @api
*
*/
sint32 IpcZcCallbackFuncRegister(sint32 BufferId, BufferCBFunc cbfunc)
{
    ax_memcpy(&gpZCElement->Buffer[BufferId].cb_func, &cbfunc, sizeof(BufferCBFunc));
    return 0;
}

/**
* @brief          check buffer is available
* @details        Use this api to check buffer is available by buffer id
*
* @param[in]      BufferId: the buffer id
*
* @retval         true:this buffer is available; false:this buffer is not available
*
* @implements
* @api
*
*/
boolean IpcZcBufferIsAvailablebyId(sint32 BufferId)
{
    if(gpZCElement->Buffer[BufferId].IsAvail == (boolean)TRUE){
        return TRUE;
    }
    return FALSE;
}

/**
* @brief          request remote process to create this buffer
* @details        Use this api to send buffer create msg to remote processor
*
* @param[in]      BufferId: the buffer id
*
* @retval         non zero: create msg send fail; 0-send buffer create msg success
*
* @implements
* @api
*
*/
sint32 IpcZcBufferCreate(sint32 BufferId)
{
    sint32 ret = 0;

    if ((boolean)true == IpcZcBufferIsAvailablebyId(BufferId)) {
        return 0;
    }

    ret = ipc_zc_buffer_create_msg_send(BufferId);
    return ret;
}

/**
* @brief          request remote process to destory this buffer
* @details        Use this api to send buffer destory msg to remote processor
*
* @param[in]      BufferId: the buffer id
*
* @retval         non zero: destory msg send fail; 0-send buffer destory msg success
*
* @implements
* @api
*
*/
sint32 IpcZcBufferDestroy(sint32 BufferId)
{
    sint32 ret = 0;

    ret = ipc_zc_buffer_destryed_msg_send(BufferId);
    return ret;
}

/**
* @brief          check this buffer has data from remote processor
* @details        Use this api to read message from remote processor
*
* @param[in]      BufferId: the buffer id
*                 offset: read data offset in the buffer
*                 ack_flag: remote processor whether need aend ack in the buffer
*
* @retval         < 0: error; 0-no data: > 0: read data length
*
* @implements
* @api
*
*/
sint32 IpcZcBufferHasData(sint32 BufferId, sint32* offset, uint32* ack_flag)
{
    sint32 len = 0;

    if ((boolean)FALSE == IpcZcBufferIsAvailablebyId(BufferId)) {
        return -1;
    }

    if (gpZCElement->Buffer[BufferId].RsvReadLength > 0) {
        if (NULL != offset) {
            *offset = gpZCElement->Buffer[BufferId].RsvReadOffset;
        }
        len = gpZCElement->Buffer[BufferId].RsvReadLength;
        if (0 != (gpZCElement->Buffer[BufferId].RxAckFlag & BUFFER_SYNC_TRANSMIT)) {
            *ack_flag = 1;
        } else {
            *ack_flag = 0;
        }

        gpZCElement->Buffer[BufferId].RsvReadOffset = -1;
        gpZCElement->Buffer[BufferId].RsvReadLength = -1;
        return len;
    }
    return 0;
}

/**
* @brief          ipz zero copy initial function
* @details        use this function to initial ipc zero copy process
*
* @param[in]      void
*
* @retval         0: success;non zero: error happened
*
* @implements
* @api
*
*/
sint32 IpcZcWholeInitial(void)
{
    sint32 ret;
	/* get configuration, config in cfg file  */
    ret = ipc_zc_buffer_initial(&IpcZC, (sint32)MaxZCIDNumber);
    if(0 != ret){
        return -1;
    }

	/* register user's callback */
    ret = IpcEndpointCbRegister((sint32)IpcZC.EndpointIdx, ipc_zc_msg_quick_handle_cb);
    if (0 != ret) {
        return -2;
    }
	gZCAckErr = 0;

    return 0;
}

/**
* @brief          ipz zero copy uninitial function
* @details        use this function to uninitial ipc zero copy process
*
* @param[in]      void
*
* @retval         0: success;non zero: error happened
*
* @implements
* @api
*
*/
sint32 IpcZcWholeUninitial(void)
{
    sint32 ret;
    ret = IpcEndpointCbUnRegister((sint32)IpcZC.EndpointIdx);
    if (0 != ret) {
        return -2;
    }
    ipc_zc_buffer_uninitial();
    return 0;
}


/**
* @brief          get infomation about the buffer
* @details        use this function to get buffer information
*
* @param[in]      BufferId:buffer id
*                 StartAddr:this buffer's sater RW address
*                 BufferSize:this buffer's whole size
*
* @retval         0: success;non zero: error happened
*
* @implements
* @api
*
*/
sint32 IpcZcGetBufferInfor(sint32 BufferId, uint32* StartAddr, uint32* BufferSize)
{
    (*StartAddr) = gpZCElement->Buffer[BufferId].VirtAddr;
    (*BufferSize) = (uint32)gpZCElement->Buffer[BufferId].BufferSize;
    return 0;
}

/**
* @brief          send transfer msg to remote processor
* @details        use this function to send a data transfer request
*
* @param[in]      BufferId:buffer id
*                 Offset:send data's offset in the buffer
*                 WriteSize:transfer data size
*                 Timeoutus: 0: no wait and no ack; > 0: wait us for ack message; < 0: loop wait until receive ack msg
*
* @retval         0: success;non zero: error happened
*
* @implements
* @api
*
*/
sint32 IpcZcTransferData(sint32 BufferId, sint32 Offset, uint32 WriteSize, sint32 Timeoutus)
{
    sint32 ret;

    if((boolean)FALSE == IpcZcBufferIsAvailablebyId(BufferId)){
		printf("%s[%d] buffer is not available\n",__func__,__LINE__);
        return -2;
    }

    ret = ipc_zc_transfer_msg_send(BufferId, Offset, (sint32)WriteSize, Timeoutus);
    if (0 != ret) {
        return -1;
    }

    return 0;
}

/*================================================================================================*/
/**
* @brief          Check IPCZC status
* @details        before we use ipczc to transfer data, we should use this function to
*                   check status of our ipczc
*
* @param[in]      BufferId:buffer id
*
* @retval         LINK_DOWM or LINK_UP or LINK_BUSY or LINK_IDLE.
*
* @pre
* @post
*
* @implements
* @api
*
*/
sint32 IpcZcLinkStatusCheck(sint32 BufferId)
{
	if (LINK_UP != IpcEptLinkStatusCheck((sint32)IpcZC.EndpointIdx)) {
		return LINK_DOWN;
	}
	if (gpZCElement->Buffer[BufferId].IsAvail != (boolean) TRUE) {
		return LINK_DOWN;
	}
	return LINK_UP;
}

#if defined(IPC_ZC_POLLING_ACK_EN) && (IPC_ZC_POLLING_ACK_EN == 1)
/*================================================================================================*/
/**
* @brief          Polling check IPCZC ACK status after send msg
* @details        After we used ipczc send MSG and enable ACK,
*                 If we do not wait for ACK in function 'ipc_zc_transfer_msg_send',
*                 we should use this function to polling check status of ACK in a period task
*
* @param[in]      BufferId:buffer id
*
* @retval         0: ACK SUCCESS.
*                 other: NONE ACK.
*
* @pre
* @post
*
* @implements
* @api
*
*/
sint32 IpcZcAckStatusCheck(sint32 BufferId)
{
	if (TRUE != IpcZcBufferIsAvailablebyId(BufferId)) {
		return -1;
	}
    if (gpZCElement->Buffer[BufferId].zcfsm.tx_state == ZC_FSM_WAIT_TRANSFER_ACK) {
		return -1;
	}
	return 0;
}
#endif

/*================================================================================================*/
/**
* @brief          Check ACK status, handel it if ack is error
* @details        Run this function in a periodic task after IpcInitial.
*                 The last time the ACK was sent failed.
*                 The ACK message is already in the ring-buffer.
*                 Just trigger malibox to notify the remote end again.
*
* @param[in]      void
*
* @retval         void
*
* @pre            use api function (IpcZcWholeInitial) to initial IPCZC
* @post
*
* @implements
* @api
*
*/
void IpcZcMainFunctionHandleAckErr(void)
{
	if (gZCAckErr == 1) {
		gZCAckErr = 0;
		(void)IpcRpmsgMboxInformByEpt((uint32)IpcZC.EndpointIdx);
	}
}

#define  IPCZC_STOP_SEC_CODE
#include "Ipczc_MemMap.h"
#ifdef __cplusplus
}
#endif
