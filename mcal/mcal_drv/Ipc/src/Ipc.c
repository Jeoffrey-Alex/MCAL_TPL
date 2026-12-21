//PRQA S 0292, 0816,1055,0776,3408,1055,2983,2742,2880,3332,1880 EOF
/**
*   @file    Ipc.c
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
/*==================================================================================================
==================================================================================================*/
#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "hwmailbox.h"
#include "Ipc.h"
#include "SchM_Ipc.h"
#include "Ipc_rb.h"
#include "Spi_Cfg.h"
#ifdef SUPPORT_CDD_DRV_IPCZC
#include "Ipc_zc.h"
#endif
#ifdef SUPPORT_CDD_DRV_PMU
#include "pmu.h"
#endif

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
struct axera_msg_head {
	uint8 ver;
	uint8 size; /* byte */
	uint8 reserved[2];
};
/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
#define COMMON_SYS_GLB_BASE             (0x6100000UL)
#define COMMON_SYS_DUMMY_SW1_REG        (0xd0UL) //DUMMY_SW1

#define IPC_EPT_MSG_DBG                 (0)
/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
#define IPC_START_SEC_VAR_INIT_32
#include "Ipc_MemMap.h"

static struct IpcRpmsgDevType* gRpmsgDev = NULL_PTR;
static struct IpcEptType* gEptDev = NULL_PTR;
static sint32 gIpcAllLinkStatus = LINK_DOWN;
static uint32 gIpcLinkCheckTimeoutS = 0;
static uint32 gIpcMainDomainHeartbeatCount = 0U;
static uint32 gIpcMainDomainHeartbeatPeriodMs = 0U;
static uint32 gIpcMainDomainHeartbeatTimeouts = 0U;
static boolean gIpcMainDomainHeartbeatReady = FALSE;

#if IPC_EPT_MSG_DBG
volatile static uint32 gIpcEptMsgNum[MaxEptNumber] = {0};
#endif
volatile static uint32 gIpcEptMsgFailNum[MaxEptNumber] = {0};
volatile static uint32 gIpcRstFLag = 0U;

#define IPC_STOP_SEC_VAR_INIT_32
#include "Ipc_MemMap.h"

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
#define IPC_START_SEC_CODE
#include "Ipc_MemMap.h"
static struct IpcEptType* IpcGetEndpointByName(const char *ept_name)
{
    int i;
    struct IpcEptType* pEpt = NULL_PTR;
    if (NULL == gEptDev) {
        return pEpt;
    }
    for(i = 0; i < (int)MaxEptNumber; i++){
        if((gEptDev + i)->EptName != NULL_PTR){
            if(0 == strcmp((gEptDev + i)->EptName, ept_name)){
                pEpt = gEptDev + i;
                break;
            }
        }
    }

    return pEpt;
}

static inline struct IpcEptType* IpcGetEndpointByIdx(int idx)
{
    int i;
    struct IpcEptType* pEpt = NULL_PTR;
    if (NULL == gEptDev) {
        return pEpt;
    }
    for(i = 0; i < (int)MaxEptNumber; i++){
        if((gEptDev + i)->UniqueId == idx){
            pEpt = gEptDev + i;
            break;
        }
    }

    return pEpt;
}

#if defined(SPIPhy5_IPC_MODE) && (SPIPhy5_IPC_MODE == STD_ON)
/* ipc spi irq callback */
void IpcRpmsgSpiIrq(void)
{
    uint32 vector_id = 1;
    if (gIpcRstFLag == 1U) {
        return;
    }
    platfrom_generate_sw_mbox_handler(vector_id);
}
#else
/* mailbox irq callback */
static int IpcRpmsgMboxIrq(int slot, uint32* data, uint32 len)
{
    uint32 vector_id = 0;
    if (gIpcRstFLag == 1U) {
        return 0;
    }
#if defined(IPC_MULTI_PHY_CHANNEL_EN) && (IPC_MULTI_PHY_CHANNEL_EN == 1)
    vector_id = data[1];
#else
    vector_id = 1;
#endif
    platfrom_generate_sw_mbox_handler(vector_id);
    return 0;
}

/* register mailbox irq callback */
static inline void IpcHwinit(struct IpcRpmsgDevType* p_rp)
{
    int i;
    //IpcMboxInit();
    for (i = 0; i < ChanMaxIndex; i++) {
        IpcMboxIrqRegister((p_rp + i)->MboxTx, IpcRpmsgMboxIrq);
        IpcMboxIrqRegister((p_rp + i)->MboxRx, IpcRpmsgMboxIrq);
    }
}
#endif

static inline int IpcGetSlotByLinkid(uint32 linkid)
{
    int i;
    int slot = -1;
    if(NULL == gRpmsgDev){
        return -1;
    }
    for(i = 0; i < (int)ChanMaxIndex; i++){
        if(gRpmsgDev[i].LinkId == (int)linkid){
            slot = gRpmsgDev[i].MboxTx;
            break;
        }
    }

    return slot;
}

static inline int IpcGetRemoteAddrByLinkid(uint32 u32LinkId)
{
    int i;
    int s32RemoteAddr = -1;
    if(NULL == gRpmsgDev){
        return -1;
    }

    for (i =0; i < (int)ChanMaxIndex; i++) {
        if(gRpmsgDev[i].LinkId == (int)u32LinkId){
            s32RemoteAddr = gRpmsgDev[i].RemoteCore;
            break;
        }
    }

    return s32RemoteAddr;
}

static inline int IpcSlotIdxXlate(uint32 U32VectorId)
{
    int s32LinkId;
    int s32Slot = -1;

    s32LinkId = (int)RL_GET_LINK_ID(U32VectorId);
    s32Slot = IpcGetSlotByLinkid((uint32)s32LinkId);

    return s32Slot;
}

static inline int IpcGetDstIdxByCore(int core_id)
{
    int dst_id = -1;
    switch (core_id) {
        case KERNEL_ACORE:
            dst_id = ACORE_KERNEL_ADDR;
            break;
        case R_CORE0:
            dst_id = RCORE0_ADDR;
            break;
        case R_CORE1:
            dst_id = RCORE1_ADDR;
            break;
        default:
            dst_id = -1;
            break;
    }

    return dst_id;
}

static inline int IpcDstIdxXlate(uint32 vector_id)
{
    int link_id;
    int remote_core;
    int dst = -1;

    link_id = (int)RL_GET_LINK_ID(vector_id);

    remote_core = (int)IpcGetRemoteAddrByLinkid((uint32)link_id);
    dst = IpcGetDstIdxByCore(remote_core);

    return dst;
}

/* rpmsg lite init */
static inline int IpcChannelInit(struct IpcRpmsgDevType* p_rp)
{
    int s32LinkId = -1;
    uint64 u64PhyAddr = 0;

    u64PhyAddr = p_rp->PhyAddr;
    s32LinkId = p_rp->LinkId;

    if (p_rp->ChannelType == MASTER_CHAN) {
        p_rp->pInst = (void*)rpmsg_lite_master_init(env_map_patova(u64PhyAddr), SHMEM_SIZE, (uint32)s32LinkId,
                            RL_NO_FLAGS, &p_rp->InstContext);
    } else {
        p_rp->pInst = (void*)rpmsg_lite_remote_init(env_map_patova(u64PhyAddr), (uint32)s32LinkId,
                            RL_NO_FLAGS, &p_rp->InstContext);
    }

    if (NULL == p_rp->pInst) {
        return CDD_IPC_NOT_OK;
    }

    return CDD_IPC_OK;
}

static inline struct IpcRpmsgDevType* IpcFindRpmsgInstance(struct IpcRpmsgDevType* p_rp, uint32 u32LinkId)
{
    int i;

    for (i = 0; i < (int)ChanMaxIndex; i++) {
        if ((p_rp + i)->LinkId == (int)u32LinkId) {
            return (p_rp + i);
        }
    }

    return NULL_PTR;
}

static void IpcRpmsgNsCallback(uint32_t new_ept, const char *new_ept_name, uint32_t flags, void *user_data)
{
	struct IpcEptType* p_dev;
	p_dev = IpcGetEndpointByName(new_ept_name);
	if(NULL == p_dev){
		printf("%s get ept failed\n",__func__);
		return;
	}
	/* printf("%s new_ept=0x%x\n",__func__,new_ept);*/

	if ((uint32_t)RL_NS_CREATE == flags) {
		p_dev->RemoteAddr = new_ept;
		p_dev->EptLinkStatus = LINK_UP;
	} else {
		p_dev->RemoteAddr = RL_ADDR_ANY;
		p_dev->EptLinkStatus = LINK_DOWN;
	}
}

static int32_t IpcRpmsgCallback(void *payload, uint32_t payload_len, uint32_t src, void *priv)
{
    int ret;
    struct IpcEptType* pept = ((struct IpcEptType*)priv);

    if(payload_len > RL_BUFFER_PAYLOAD_SIZE){
        //todo list: call a error callback func
        goto end;
    }

    /*
        the following process is very important,
        need ns inform's endpoint can't get destination addr by static method, thus
        remote endpoint should send own addr to these endpoints
    */
    if (pept->RemoteAddr == RL_ADDR_ANY) {
        pept->RemoteAddr = src;
    } else {
        if (pept->RemoteAddr != src) {
            goto end;
        }
    }

    //user has registered user rx buffer
    if (pept->RsvProcess.RxEnable == RX_ENABLE) {
        if (NULL != pept->ipc_cb) {
			/* trigger user's callback */
            ret = pept->ipc_cb(pept, (char*)payload, (int)payload_len, src);
            if (IPC_PKG_HANDLE == ret) {
                goto end;
            }
        }
#if IPC_EPT_MSG_DBG
		gIpcEptMsgNum[pept->UniqueId]++;
#endif
		/* copy data to static buffer */
        ret = ipc_circular_buf_put(&pept->RsvProcess.IpcRb,  payload, (int)payload_len);
        if (ret < 0) {
            //todo list: call a error callback func
			gIpcEptMsgFailNum[pept->UniqueId]++;
        }
    }

end:
    return RL_RELEASE;
}

static int32_t IpcRpmsgCheckEptCfg(void)
{
	int i, j;
	for (i = 0; i < (int)MaxEptNumber; i++) {
		/* check self */
		if ((gEptDev + i)->RemoteAddr == RL_ADDR_ANY) {		/* NEED NS */
			if ((gEptDev + i)->LocalAddr == RL_ADDR_ANY) {
				if ((gEptDev + i)->NeedInform != NEED_NS) {
					printf("%s[%d] ept-%d check failed: must need NEED_NS when RL_ADDR_ANY used\n", __func__, __LINE__, i);
					return -1;
				} else {
					if (NULL == (gEptDev + i)->EptName) {
						printf("%s[%d] ept-%d check failed: must need EPTNAME when NEED_NS used\n", __func__, __LINE__, i);
						return -1;
					}
				}
				continue;
			} else {
				printf("%s[%d] ept-%d check failed: all TX and RX must be set as RL_ADDR_ANY\n", __func__, __LINE__, i);
				return -1;
			}
		}

		/* static config */
		if (((gEptDev + i)->RemoteAddr >= 1024U) || ((gEptDev + i)->LocalAddr >= 1024U)) {
			printf("%s[%d] ept-%d check failed: static addr must less than 1024\n", __func__, __LINE__, i);
			return -1;
		}
		if ((gEptDev + i)->NeedInform == NEED_NS) {
			printf("%s[%d] ept-%d check failed: can not used NEED_NS when static configure\n", __func__, __LINE__, i);
			return -1;
		}
		if ((gEptDev + i)->RemoteAddr == (gEptDev + i)->LocalAddr) {
			printf("%s[%d] ept-%d check failed: TX/RX's addr can't be the same\n", __func__, __LINE__, i);
			return -1;
		}

		/* check with other, which bind the same PHY channel */
		for (j = i + 1; j < (int)MaxEptNumber; j++) {
			if ((gEptDev + i)->LinkId != (gEptDev + j)->LinkId) {
				continue;
			}
			if ((gEptDev + j)->RemoteAddr != RL_ADDR_ANY) {
				if (((gEptDev + i)->RemoteAddr == (gEptDev + j)->LocalAddr) ||
						((gEptDev + i)->RemoteAddr == (gEptDev + j)->RemoteAddr)) {
					printf("%s[%d] ept-%d check with ept-%d failed: addr of any two EPT can't be the same\n", __func__, __LINE__, i, j);
					return -1;
				}
				if (((gEptDev + i)->LocalAddr == (gEptDev + j)->LocalAddr) ||
						((gEptDev + i)->LocalAddr == (gEptDev + j)->RemoteAddr)) {
					printf("%s[%d] ept-%d check with ept-%d failed: addr of any two EPT can't be the same\n", __func__, __LINE__, i, j);
					return -1;
				}
			}
		}
	}
	return 0;
}

/* check link status of rpmsg phy channel */
static inline int IpcRpmsgLinkUpCheck(int s32EptIdx)
{
    int ret;
    struct IpcEptType* p_dev;
    p_dev = IpcGetEndpointByIdx(s32EptIdx);
    if(NULL == p_dev){
        return LINK_ERROR;
    }

	ret = (int)rpmsg_lite_is_link_up(p_dev->pInst);
	if(ret == (int)RL_TRUE){
		return LINK_UP;
	}else{
		return LINK_DOWN;
	}
}

static inline int IpcNsProcess(int s32EptIdx)
{
    int ret;
    struct IpcEptType* p_dev;
    p_dev = IpcGetEndpointByIdx(s32EptIdx);
    if(NULL == p_dev){
        return CDD_IPC_NOT_OK;
    }

	if (p_dev->EptLinkStatus == LINK_DOWN) {
		if (LINK_UP != IpcRpmsgLinkUpCheck(s32EptIdx)) {
			return CDD_IPC_NOT_OK;
		}

		if (p_dev->NeedInform != NEED_NS) {
			p_dev->EptLinkStatus = LINK_UP;
			return CDD_IPC_OK;
		}

		ret = rpmsg_ns_announce(p_dev->pInst, p_dev->pEpt, p_dev->EptName, (int)RL_NS_CREATE);
		if (ret != RL_SUCCESS) {
			return CDD_IPC_NOT_OK;
		}

		p_dev->EptLinkStatus = LINK_NS_WAIT;
	}
	return CDD_IPC_OK;
}

static int IpcReinitialByDomainId(int domainIdx)
{
    int i;
    int ret;
    struct rpmsg_lite_instance* pInst = NULL_PTR;
    struct rpmsg_lite_endpoint* pEpt = NULL_PTR;
    struct IpcRpmsgDevType* pRpdev = NULL_PTR;

#if !defined(SPIPhy5_IPC_MODE) || (SPIPhy5_IPC_MODE == STD_OFF)
    /* register mailbox irq callback */
    IpcHwinit(gRpmsgDev);
#endif

    /* rpmsg lite init master or remote */
    for (i = 0; i < (int)ChanMaxIndex; i++) {
        if (domainIdx == (gRpmsgDev + i)->LinkId) {
            ret = IpcChannelInit(gRpmsgDev + i);
            if (ret != CDD_IPC_OK) {
                goto end;
            }
            break;
        }
    }

    for (i = 0; i < (int)MaxEptNumber; i++) {
        /* check on which rpmsg phy channel is used by ept device
         * and Init the ept needed only */
        pRpdev = IpcFindRpmsgInstance(gRpmsgDev, (uint32)(gEptDev + i)->LinkId);
        if (NULL == pRpdev) {
            goto end;
        }
        if (domainIdx != pRpdev->LinkId) {
            continue;
        }
        pInst = pRpdev->pInst;

        pEpt = rpmsg_lite_create_ept(pInst, (gEptDev + i)->LocalAddr, IpcRpmsgCallback, (void*)(gEptDev + i), &(gEptDev + i)->EptContext);
        if (NULL == pEpt) {
            goto end;
        }

        (gEptDev + i)->pInst = pInst;
        (gEptDev + i)->pEpt = pEpt;

        if ((gEptDev + i)->LocalAddr == RL_ADDR_ANY) {
            /* save the addr which is created auto by rpmsg */
            (gEptDev + i)->LocalAddr = pEpt->addr;
        }

        /* config static buffer which is define in ipc_cfg.c */
        ret = ipc_circular_buf_init(&(gEptDev + i)->RsvProcess.IpcRb, (gEptDev + i)->RbBuffer, (sint32)(gEptDev + i)->RbSize);
        if (ret < 0) {
            goto end;
        }
        (gEptDev + i)->EptLinkStatus = LINK_DOWN;
#if IPC_EPT_MSG_DBG
        gIpcEptMsgNum[i] = 0;
#endif
        gIpcEptMsgFailNum[i] = 0;
    }
    /* init NS server */
    for (i = 0; i < (int)ChanMaxIndex; i++) {
        if (domainIdx !=(gRpmsgDev + i)->LinkId) {
            continue;
        }
        if (NULL_PTR == rpmsg_ns_bind((gRpmsgDev + i)->pInst, IpcRpmsgNsCallback, NULL_PTR, &((gRpmsgDev + i)->ns_static_ctxt))) {
            printf("%s rpmsg ns bind failed\n",__func__);
            goto end;
        }
    }

    //printf("%s okay\n",__func__);
    return CDD_IPC_OK;

end:
    printf("%s failed, domainIdx=%d\n", __func__, domainIdx);
    return CDD_IPC_NOT_OK;
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

/*================================================================================================*/
/**
* @brief          trigger mailbox to inform remote core by vqueue id, used by rpmsg self
* @details        this function will ask mailbox to inform remote core by vqueue id
*
* @param[in]      vector_id: vqueue index
*
* @retval         CDD_IPC_NOT_OK
* @retval         CDD_IPC_OK
*
* @pre
* @post
*
* @implements
* @api
*
*/
int IpcRpmsgMboxInform(uint32 vector_id)
{
    int ret;
    sint32 slot_idx;
    sint32 dst;
#if defined(IPC_MULTI_PHY_CHANNEL_EN) && (IPC_MULTI_PHY_CHANNEL_EN == 1)
    uint32 data[2] = {0};
    uint8 len = 8;
    struct axera_msg_head head = {0};

    head.size = len;
    env_memcpy((void*)&data[0], (void*)&head, sizeof(struct axera_msg_head));
#endif

    slot_idx = IpcSlotIdxXlate(vector_id);
    dst = IpcDstIdxXlate(vector_id);
    if ((slot_idx < 0) || (dst < 0)) {
		printf("%s id or dst invalid\n", __func__);
        return CDD_IPC_NOT_OK;
    }

#if defined(IPC_MULTI_PHY_CHANNEL_EN) && (IPC_MULTI_PHY_CHANNEL_EN == 1)
    data[1] = vector_id;
    ret = IpcMboxSendDataToOut(slot_idx, len, dst, data);
#else
    ret = IpcMboxTriggerRemote((uint32)slot_idx, (uint32)dst);
#endif
    if (ret != MBOX_NO_ERROR) {
		printf("%s mailbox failed\n", __func__);
        return CDD_IPC_NOT_OK;
    }

    return CDD_IPC_OK;
}

/*================================================================================================*/
/**
* @brief          trigger mailbox to inform remote core by ept id
* @details        this function will ask mailbox to inform remote core by ept id
*
* @param[in]      ept_idx: ept index
*
* @retval         CDD_IPC_NOT_OK
* @retval         CDD_IPC_OK
*
* @pre
* @post
*
* @implements
* @api
*
*/
int IpcRpmsgMboxInformByEpt(uint32 ept_idx)
{
    int ret;
    sint32 slot_idx;
    sint32 dst;
#if defined(IPC_MULTI_PHY_CHANNEL_EN) && (IPC_MULTI_PHY_CHANNEL_EN == 1)
    uint32 data[2] = {0};
    uint8 len = 8;
    struct axera_msg_head head = {0};
#endif
    struct IpcEptType* p_dev = NULL_PTR;
    uint32 vector_id;

    p_dev = IpcGetEndpointByIdx((int)ept_idx);
    if(NULL == p_dev){
        return CDD_IPC_NOT_OK;
    }
#if defined(IPC_MULTI_PHY_CHANNEL_EN) && (IPC_MULTI_PHY_CHANNEL_EN == 1)
    head.size = len;
    env_memcpy((void*)&data[0], (void*)&head, sizeof(struct axera_msg_head));
#endif
	vector_id = p_dev->pInst->tvq->vq_queue_index;

    slot_idx = IpcSlotIdxXlate(vector_id);
    dst = IpcDstIdxXlate(vector_id);
    if ((slot_idx < 0) || (dst < 0)) {
		printf("%s id or dst invalid\n", __func__);
        return CDD_IPC_NOT_OK;
    }

#if defined(IPC_MULTI_PHY_CHANNEL_EN) && (IPC_MULTI_PHY_CHANNEL_EN == 1)
    data[1] = vector_id;
    ret = IpcMboxSendDataToOut(slot_idx, len, dst, data);
#else
	ret = IpcMboxTriggerRemote((uint32)slot_idx, (uint32)dst);
#endif
    if (ret != MBOX_NO_ERROR) {
		printf("%s mailbox failed\n", __func__);
        return CDD_IPC_NOT_OK;
    }

    return CDD_IPC_OK;
}

/*================================================================================================*/
/**
* @brief          IPC driver initial process
* @details        this function will initial IPC function
*
* @param[in]      p_rp: rpmsg phy channel device pointer
* @param[in]      p_dev: endpoint device pointer
*
* @retval         CDD_IPC_NOT_OK
* @retval         CDD_IPC_OK
*
* @pre
* @post
*
* @implements
* @api
*
*/
int IpcInitial(struct IpcRpmsgDevType* p_rp, struct IpcEptType* p_dev)
{
    int i;
    int ret;
    struct rpmsg_lite_instance* pInst = NULL_PTR;
    struct rpmsg_lite_endpoint* pEpt = NULL_PTR;
    struct IpcRpmsgDevType* pRpdev = NULL_PTR;

    if((NULL == p_rp) || (NULL == p_dev)){
        goto end;
    }

    if (MaxEptNumber > EPT_UPPER_LIMIT) {
        goto end;
    }

	/* Init static global one time only */
	if (gRpmsgDev == NULL_PTR) {
		gEptDev = p_dev;
		gRpmsgDev = p_rp;
	} else {
		return 0;
	}
	if (0 != IpcRpmsgCheckEptCfg()) {
		printf("IpcRpmsgCheckEptCfg ept cfg check failed!\n");
		return -1;
	}

#if !defined(SPIPhy5_IPC_MODE) || (SPIPhy5_IPC_MODE == STD_OFF)
	/* register mailbox irq callback */
    IpcHwinit(gRpmsgDev);
#endif

	/* rpmsg lite init master or remote */
    for (i = 0; i < (int)ChanMaxIndex; i++) {
        ret = IpcChannelInit(gRpmsgDev + i);
        if (ret != CDD_IPC_OK) {
            goto end;
        }
    }

    for (i = 0; i < (int)MaxEptNumber; i++) {
		/* check on which rpmsg phy channel is used by ept device
		 * and Init the ept needed only */
        pRpdev = IpcFindRpmsgInstance(gRpmsgDev, (uint32)(gEptDev + i)->LinkId);
        if (NULL == pRpdev) {
            goto end;
        }

        pInst = pRpdev->pInst;

        pEpt = rpmsg_lite_create_ept(pInst, (gEptDev + i)->LocalAddr, IpcRpmsgCallback, (void*)(gEptDev + i), &(gEptDev + i)->EptContext);
        if (NULL == pEpt) {
            goto end;
        }

        (gEptDev + i)->pInst = pInst;
        (gEptDev + i)->pEpt = pEpt;

        if ((gEptDev + i)->LocalAddr == RL_ADDR_ANY) {
			/* save the addr which is created auto by rpmsg */
            (gEptDev + i)->LocalAddr = pEpt->addr;
        }

		/* config static buffer which is define in ipc_cfg.c */
        ret = ipc_circular_buf_init(&(gEptDev + i)->RsvProcess.IpcRb, (gEptDev + i)->RbBuffer, (sint32)(gEptDev + i)->RbSize);
        if (ret < 0) {
            goto end;
        }
        (gEptDev + i)->EptLinkStatus = LINK_DOWN;
#if IPC_EPT_MSG_DBG
		gIpcEptMsgNum[i] = 0;
#endif
		gIpcEptMsgFailNum[i] = 0;
    }
	/* init NS server */
	for (i = 0; i < (int)ChanMaxIndex; i++) {
		if (NULL_PTR == rpmsg_ns_bind((gRpmsgDev + i)->pInst, IpcRpmsgNsCallback,
				NULL_PTR, &((gRpmsgDev + i)->ns_static_ctxt))) {
			printf("%s rpmsg ns bind failed\n",__func__);
			goto end;
		}
	}

    return CDD_IPC_OK;

end:
    gEptDev = NULL_PTR;
    gRpmsgDev = NULL_PTR;
    return CDD_IPC_NOT_OK;
}

/*================================================================================================*/
/**
* @brief          register receive data handle callback function
* @details        this function register a callback function to handle mreceive msg
*
* @param[in]      ept_idx: rpmsg channel device pointer
* @param[in]      cb_func: register callback function struction
*
*
* @retval         CDD_IPC_NOT_OK
* @retval         CDD_IPC_OK
*
* @implements
* @api
*
*/
int IpcEndpointCbRegister(int ept_idx, ipc_receive_cb cb_func)
{
    struct IpcEptType* p_dev = NULL;

    p_dev = IpcGetEndpointByIdx(ept_idx);
    if(NULL == p_dev){
        return CDD_IPC_NOT_OK;
    }

    p_dev->ipc_cb = cb_func;

    return CDD_IPC_OK;
}

/*================================================================================================*/
/**
* @brief          unregister receive data handle callback function
* @details        this function unregister callback function to handle mreceive msg
*
* @param[in]      ept_idx: rpmsg channel device pointer
*
*
* @retval         CDD_IPC_NOT_OK
* @retval         CDD_IPC_OK
*
* @implements
* @api
*
*/
int IpcEndpointCbUnRegister(int ept_idx)
{
    struct IpcEptType* p_dev = NULL;

    p_dev = IpcGetEndpointByIdx(ept_idx);
    if(NULL == p_dev){
        return CDD_IPC_NOT_OK;
    }

    p_dev->ipc_cb = NULL;

    return CDD_IPC_OK;
}

/*================================================================================================*/
/**
* @brief          IPC driver send data api
* @details        this function will send data to destination core
*
* @param[in]      ept_idx: the endpoint device unique ID
* @param[in]      data: the pointer of send data buffer
* @param[in]      len: send data size
*
* @retval         CDD_IPC_NOT_OK : Error state request has been accepted.
* @retval         CDD_IPC_OK : Error state request has not been accepted.
*
* @pre            use api function (IpcEptLinkStatusCheck) to check endpoint link status
* @post
*
* @implements
* @api
*
*/
int IpcSendData(int ept_idx, void* data, uint32 len)
{
    int ret;
    struct IpcEptType* p_dev = NULL_PTR;

    p_dev = IpcGetEndpointByIdx(ept_idx);
    if(NULL == p_dev){
        return CDD_IPC_NOT_OK;
    }

	if (p_dev->EptLinkStatus == LINK_DOWN) {
		return CDD_IPC_NOT_READY;
	}
    //ept should get remote addr by static cfg or name service inform method
    if (p_dev->RemoteAddr == RL_ADDR_ANY) {
        return CDD_IPC_NOT_OK;
    }

    ret = rpmsg_lite_send(p_dev->pInst, p_dev->pEpt, p_dev->RemoteAddr,
                                    data, len, 10000U);
    if (ret != RL_SUCCESS) {
        return CDD_IPC_NOT_OK;
    }

    return CDD_IPC_OK;
}

/*================================================================================================*/
/**
* @brief          Check endpoint's rpmsg channel's status
* @details        before we use endpoint to transfer data, we should use this function to
*                   check status of our endpoint
*
* @param[in]      s32EptIdx: the endpoint's unique id
*
* @retval         LINK_DOWN or LINK_UP or LINK_BUSY or LINK_IDLE.
*
* @pre
* @post
*
* @implements
* @api
*
*/
int IpcEptLinkStatusCheck(int s32EptIdx)
{
    struct IpcEptType* p_dev;
    p_dev = IpcGetEndpointByIdx(s32EptIdx);
    if(NULL == p_dev){
        return LINK_ERROR;
    }

    return p_dev->EptLinkStatus;
}

/*================================================================================================*/
/**
* @brief          Enable Endpoint's receive function
* @details        Before we receive data, we should use this api to enable receive function
*
*
* @param[in]      s32EptIdx: the Endpoint's unique id
*
* @retval         CDD_IPC_NOT_OK : Error state request has been accepted.
* @retval         CDD_IPC_OK : Error state request has not been accepted.
*
* @pre            use api function (IpcEptLinkStatusCheck) to check Endpoint link status
* @post           use api IpcReadData to receive data
*
* @implements
* @api
*
*/
int IpcOpenRxProcess(int s32EptIdx)
{
    struct IpcEptType* p_dev;
    p_dev = IpcGetEndpointByIdx(s32EptIdx);
    if (NULL == p_dev) {
        return CDD_IPC_NOT_OK;
    }
    SchM_Enter_IPC_EXCLUSIVE_AREA_0();
    p_dev->RsvProcess.RxEnable = RX_ENABLE;
    SchM_Exit_IPC_EXCLUSIVE_AREA_0();
    return CDD_IPC_OK;
}
/*================================================================================================*/
/**
* @brief          Disable Endpoint's receive function
* @details        When the Endpoint don't need to receive data, please use this api to close receive process,
*                 otherwise, cpu loading will be wasted
*
* @param[in]      s32EptIdx: the Endpoint's unique id
*
* @retval         CDD_IPC_NOT_OK : Error state request has been accepted.
* @retval         CDD_IPC_OK : Error state request has not been accepted.
*
* @pre            use api function (IpcOpenRxProcess) to enable endpoint receive data process
* @post
*
* @implements
* @api
*
*/
void IpcCloseRxProcess(int s32EptIdx)
{
    struct IpcEptType* p_dev;

    p_dev = IpcGetEndpointByIdx(s32EptIdx);
    if (NULL == p_dev) {
        return;
    }
    SchM_Enter_IPC_EXCLUSIVE_AREA_0();
    p_dev->RsvProcess.RxEnable = RX_DISABLE;
    circular_buf_clear(&p_dev->RsvProcess.IpcRb);
    SchM_Exit_IPC_EXCLUSIVE_AREA_0();
}

/*================================================================================================*/
/**
* @brief          Ipc driver read data api
* @details        Use this api to get
*
* @param[in]      s32EptIndex: the endpoint's unique id
* @param[in]      ReadBuffer: recevie data buffer pointer, buffer length should be (128 - 16 = 112) bytes
*
* @retval         Read data size, the value is 0 mean don't get data.
*                 -1: the ReadBuffer's size is less than receive's data size
*                 -2: this endpoint's receive process close;
* @pre            use api (IpcOpenRxProcess) to enable endpoint receive data process
* @post           use api (IpcCloseRxProcess) to close receive process
*
* @implements
* @api
*
*/
int IpcReadData(int s32EptIdx, char* ReadBuffer, int buffer_len)
{
    int ret = 0;
    int GetDataSize = 0;
    struct IpcEptType* p_dev = NULL_PTR;

    p_dev = IpcGetEndpointByIdx(s32EptIdx);
    if (NULL == p_dev) {
        return 0;
    }

    if (p_dev->EptLinkStatus == LINK_DOWN) {
        return CDD_IPC_NOT_READY;
    }

    SchM_Enter_IPC_EXCLUSIVE_AREA_0();
    if (p_dev->RsvProcess.RxEnable == RX_ENABLE) {
        ret = ipc_circular_buf_get(&p_dev->RsvProcess.IpcRb, ReadBuffer, buffer_len);
        if(ret < 0){
            SchM_Exit_IPC_EXCLUSIVE_AREA_0();
            return -1;
        }
        GetDataSize = ret;
#if IPC_EPT_MSG_DBG
		if (gIpcEptMsgNum[s32EptIdx] > 0U) {
			gIpcEptMsgNum[s32EptIdx]--;
			if (gIpcEptMsgNum[s32EptIdx] > 1U) {
				printf("ipc ept%d remain %d msg\n", s32EptIdx, gIpcEptMsgNum[s32EptIdx]);
			}
		}
#endif
		if (gIpcEptMsgFailNum[s32EptIdx] > 0U) {
			printf("ipc ept%d %d msg overflow\n", s32EptIdx, gIpcEptMsgFailNum[s32EptIdx]);
			gIpcEptMsgFailNum[s32EptIdx] = 0;
		}
    }else{
        GetDataSize = -2;
    }
    SchM_Exit_IPC_EXCLUSIVE_AREA_0();

    return GetDataSize;
}

void IpcRpmsgReinit(int domainIdx)
{
	(void)IpcReinitialByDomainId(domainIdx);
#ifdef SUPPORT_CDD_DRV_IPCZC
	(void)IpcZcWholeInitial();
#endif
	gIpcRstFLag = 0U;
}

void IpcRpmsgReset(int domainIdx)
{
	int i;

#ifdef SUPPORT_CDD_DRV_IPCZC
	(void)IpcZcWholeUninitial();
#endif
	gIpcRstFLag = 1U;
	gIpcLinkCheckTimeoutS = 0;
	gIpcAllLinkStatus = LINK_DOWN; /* reset flag of check */
	gIpcMainDomainHeartbeatReady = FALSE;
	gIpcMainDomainHeartbeatCount = 0U;
	gIpcMainDomainHeartbeatPeriodMs = 0U;
	gIpcMainDomainHeartbeatTimeouts = 0U;
	for (i = 0; i < (int)ChanMaxIndex; i++) {
		if (domainIdx !=(gRpmsgDev + i)->LinkId) {
			continue;
		}

		if ((gRpmsgDev->pInst->rvq != RL_NULL) && (gRpmsgDev->pInst->tvq != RL_NULL)) {
			(void)rpmsg_lite_deinit(gRpmsgDev->pInst);
		}
		break;
	}
	for (i = 0; i < (int)MaxEptNumber; i++) {
#if IPC_EPT_MSG_DBG
		gIpcEptMsgNum[i] = 0;
#endif
		gIpcEptMsgFailNum[i] = 0;
		if ((gEptDev + i)->LinkId == domainIdx) {
			if ((gEptDev + i)->NeedInform == NEED_NS) {
				(gEptDev + i)->LocalAddr = RL_ADDR_ANY;
				(gEptDev + i)->RemoteAddr = RL_ADDR_ANY;
			}
			(gEptDev + i)->EptLinkStatus = LINK_DOWN;
		}
	}
}

/*================================================================================================*/
/**
* @brief          Check main domain status
* @details        Check main domain status
*
* @param[in]      void
*
* @retval         0x0 : normal
*                 0x1 : wdt timeout
*                 0x2 : sw reboot
*                 0x3 : panic
*                 0x6 : boot timeout
*                 0x7 : heartbeat stop
*                 0xA : chip reset
*
* @pre
* @post
*
* @implements
* @api
*
*/
uint32 IpcMainDomainStatusCheck(void)
{
	uint32 u32Ret = 0U;
	uint32 u32Val = 0U;
	if (gIpcRstFLag == 1U) {
		return 0;
	}
	u32Val = REG_READ32(COMMON_SYS_GLB_BASE + COMMON_SYS_DUMMY_SW1_REG);
	/* [12:15] save reboot reason */
	if (0U != ((u32Val >> 12) & 0xfU)) {
		u32Ret = (u32Val >> 12) & 0xfU;
		goto IPC_RESET;
	}
	/* if timeout greater than heartbeat period + 50ms */
	if (gIpcMainDomainHeartbeatTimeouts > (gIpcMainDomainHeartbeatPeriodMs / 10U + 5U)) {
		/* heartbeat stop */
		gIpcMainDomainHeartbeatReady = FALSE;
		u32Ret = 0x7U;
		goto IPC_RESET;
	}
	if (gIpcAllLinkStatus == LINK_ACORE_ERROR) {
		/* main domain boot timeout */
		u32Ret = 0x6U;
		goto IPC_RESET;
	}
	return 0U;

IPC_RESET:
	//IpcRpmsgReset((int)ChanRcore0ToKernel_0);
	return u32Ret;
}

/*================================================================================================*/
/**
* @brief          Check all channel's link status durring boot, and check status of main domain heartbeat
* @details        Run this function in a 10ms periodic task after IpcInitial,
*
* @param[in]      void
*
* @retval         void
*
* @pre            use api function (IpcInitial) to initial IPC
* @post
*
* @implements
* @api
*
*/
void IpcMainFunctionHandleAllLinkup(void)
{
	uint32 u32Val = 0;
	uint32 u32AcoreEptNum = 0;
	uint32 u32AcoreDownNum = 0;
	if (gIpcRstFLag == 1U) {
		return;
	}
	if (gIpcAllLinkStatus == LINK_DOWN) {
		int i;
		uint8 u8ErrNum = 0U;
		for (i = 0; i < (int)MaxEptNumber; i++) {
			if (CDD_IPC_OK != IpcNsProcess(i)) {
				u8ErrNum++;
			}
		}

		if (u8ErrNum == 0U) {
			gIpcAllLinkStatus = LINK_UP;
			printf("all channel of RPMSG is ready\n");
		}

		if((int)gIpcLinkCheckTimeoutS++ >= IPC_LINK_CHECK_TIMEOUTS) {
			for (i = 0; i < (int)MaxEptNumber; i++) {
				if((gEptDev + i)->UniqueId == (int)ChanRcore0ToKernel_0) {
					u32AcoreEptNum++;
					if((gEptDev + i)->EptLinkStatus == LINK_DOWN) {
						u32AcoreDownNum++;
						printf("RPMSG: ept[%d] is LINK_DOWN\n", i);
					}
				} else {
					if((gEptDev + i)->EptLinkStatus == LINK_DOWN) {
						printf("RPMSG: ept[%d] is LINK_DOWN\n", i);
					}
				}
			}
			if (u32AcoreDownNum >= u32AcoreEptNum) {
				printf("RPMSG: wait ACORE boot timeout\n");
				gIpcAllLinkStatus = LINK_ACORE_ERROR;
			} else {
				printf("RPMSG: some ept abnormal\n");
				gIpcAllLinkStatus = LINK_ERROR;
			}
		}
	}
#ifdef SUPPORT_CDD_DRV_PMU
	if(MAIN_SUSPEND_START != Main_Pmu_Sleep_State_Read()) {
#endif
		/* check status of main domain heartbeat */
		u32Val = REG_READ32(COMMON_SYS_GLB_BASE + COMMON_SYS_DUMMY_SW1_REG);
		/* glb reg has reset */
		if (u32Val == 0U) {
			gIpcMainDomainHeartbeatTimeouts = 0U;
			gIpcMainDomainHeartbeatCount = 0U;
			return;
		}

		/* [0:11]: heartbeat times
		* [12:15]:reboot reason */
		if (0U != (u32Val & 0xffffU) && 0U == ((u32Val >> 12) & 0xfU)) {
			/* check heartbeat times */
			u32Val = u32Val & 0xfffU;
			if (u32Val != gIpcMainDomainHeartbeatCount) {
				gIpcMainDomainHeartbeatReady = TRUE;
				gIpcMainDomainHeartbeatCount = u32Val;
				gIpcMainDomainHeartbeatTimeouts = 0U;
				/* heartbeat period time in ms */
				if (0U == gIpcMainDomainHeartbeatPeriodMs) {
					gIpcMainDomainHeartbeatPeriodMs = u32Val;
				}
			} else {
				gIpcMainDomainHeartbeatTimeouts += 1U;
			}
		}
#ifdef SUPPORT_CDD_DRV_PMU
	}
#endif
}

/*================================================================================================*/
/**
* @brief          Check main domain heartbeat ready status
* @details        Return main domain heartbeat ready status
*
* @param[in]      void
*
* @retval         TRUE : main domain heartbeat is ready
*
* @pre            use api function (IpcInitial) to initial IPC
* @post
*
* @implements
* @api
*
*/
boolean IpcMainDomainHeartbeatReadyCheck(void)
{
	return gIpcMainDomainHeartbeatReady;
}

#define IPC_STOP_SEC_CODE
#include "Ipc_MemMap.h"

#ifdef __cplusplus
}
#endif
