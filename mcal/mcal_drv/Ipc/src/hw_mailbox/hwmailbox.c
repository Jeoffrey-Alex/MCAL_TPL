//PRQA S 0292,0816,2986,3408,0776,1840 EOF
/**
*   @file    hwmailbox.c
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
#include "StdRegMacros.h"
#include "Ipc.h"
#include "McalLib.h"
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

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/


#define mbox_base_addr          (0x6a0000U)

#define sys_common_addr         (0x600000U)

#define MBOX_RST_BIT            (19)
#define MBOX_CLK_EB_BIT         (9)
#define MBOX_RST_OFFSET         (0x128)
#define MBOX_CLK_OFFSET         (0x48)

#define IRQ_STATUS              (0xF00U)
#define IRQ_RAW_STST            (0xF04U)
#define IRQ_CLR                 (0xF08U)
#define IRQ_MASK                (0xF0cU)
#define DATA_REG                (0x0U)
#define INFO_REG                (0x200U)
#define STAT_REG                (0x400U)

#define SLOT_OFFSET             (2)
#define SLOT_MASK               (0x3F)

#define DST_OFFSET              (28U)

#define NORMAL_BIT              (0U)
#define ERR_SLV_BIT             (1U)
#define RD_EMPTY_BIT            (2U)
#define WR_FULL_BIT             (3U)
#define DONE_BIT                (4U)

#define SLOT_NML_BIT            (8U)
#define SLOT_ERR_BIT            (16U)
#define SLOT_DONE_BIT           (24U)

#define SLOT_NUM_MASK           (0x3FU)
#define LOCK_BIT_CHECK_OFFSET   (3U)
#define LOCK_BIT_OFFSET         (4U)
#define MASTER_ID_MASK          (0x7U)
#define MBOX_R_CORE1_ID         (1U)
#define MBOX_R_CORE2_ID         (2U)
#define MBOX_MAX_LEN            (32U)

#define MBOX_CORE0_MASTER_ID    (3U)
#define MBOX_CORE1_MASTER_ID    (4U)

#define MBOX_MASTERID_MAX       	(4U)
#define NO_KERNEL_MBOX_TEST     (1)



/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#define IPC_START_SEC_CODE
#include "Ipc_MemMap.h"

static int (*irq_callback[MBOX_CHANNEL_NUM])(int mbox_slot, uint32* data, uint32 len);
static int (*err_irq_callback)(int error_slot, uint32 error_type);
static void mbox_resv_data(uint32* data, uint32 len, uint32 channel_idx);

#define IPC_STOP_SEC_CODE
#include "Ipc_MemMap.h"

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
#define IPC_START_SEC_CODE
#include "Ipc_MemMap.h"

static uint32 mbox_reg_readl(uint32 offset) {
    uint32 val;
    if (offset >= IRQ_STATUS) {
        if (Mcal_GetCoreID() == Core_ID_0) {
            offset |= (MBOX_CORE0_MASTER_ID << 4U);
        } else {
            offset |= (MBOX_CORE1_MASTER_ID << 4U);
        }
    }
    val = REG_READ32(mbox_base_addr + offset);
    return val;
}

static void mbox_reg_writel(uint32 offset, uint32 val) {
    if (offset >= IRQ_STATUS) {
        if (Mcal_GetCoreID() == Core_ID_0) {
            offset |= (MBOX_CORE0_MASTER_ID << 4);
        } else {
            offset |= (MBOX_CORE1_MASTER_ID << 4);
        }
    }
    REG_WRITE32(mbox_base_addr + offset, val);
}

/* todo: return code can change to bool type */
static int mbox_channel_has_lock(uint32 channel_idx, uint32 timeout_count, int* master_id) {
    uint32 val;
    uint32 lock_bit;

    do {
        val = mbox_reg_readl(STAT_REG + (channel_idx << SLOT_OFFSET));
        lock_bit = val & BIT(LOCK_BIT_CHECK_OFFSET);
        if (0u == lock_bit) {
            /* lock this slot by sw */
            if (Mcal_GetCoreID() == Core_ID_0) {
                mbox_reg_writel(STAT_REG + (channel_idx << SLOT_OFFSET), BIT(LOCK_BIT_OFFSET)|MBOX_CORE0_MASTER_ID);
            } else {
                mbox_reg_writel(STAT_REG + (channel_idx << SLOT_OFFSET), BIT(LOCK_BIT_OFFSET)|MBOX_CORE1_MASTER_ID);
            }

            return 1;
        }
        Mcal_DelayUs(1);
    } while(0u < (timeout_count--));

    if (NULL != master_id) {
        *master_id = (int)(val & MASTER_ID_MASK);
    }
    return 0;
}

static int mbox_send_data(uint32 channel_idx, uint32 len, uint32* data) {
    uint32 i;
    for (i = 0; i < len / 4u; i++) {
        mbox_reg_writel(DATA_REG + (channel_idx << SLOT_OFFSET), *(data + i));
    }

    return 0;
}

static void mbox_irq_trigger(uint32 channel_idx, uint32 len, uint32 dst) {
    mbox_reg_writel(INFO_REG + (channel_idx << SLOT_OFFSET), (dst << DST_OFFSET) | (len));
}

static void mbox_resv_data(uint32* data, uint32 len, uint32 channel_idx) {
    uint32 i;
    for (i = 0; i < len/4u; i++) {
        *(data + i) = mbox_reg_readl(DATA_REG + (channel_idx << SLOT_OFFSET));
    }
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
/*================================================================================================*/
/**
* @brief          Ipc mailbox error callback register api
* @details        Use this api to register, when mailbox's error irq is raised, callback funxtion will
*                   inform error state
* @param[in]      cb: error callback function
*
* @retval         void
*
* @pre
* @post
*
* @implements
* @api
*
*/
void mbox_error_irq_register(int (*cb)(int error_slot, uint32 error_type)) {
    err_irq_callback = cb;
}

/*================================================================================================*/
/**
* @brief          Ipc mailbox callback register api
* @details        Use this api to register mailbox function, when this mailbox slot get new data, this callback function
*                 will transfer message to user
* @param[in]      idx: mailbox slot index
* @param[in]      cb: mailbox irq callback function
*
* @retval         void
*
* @pre
* @post
*
* @implements
* @api
*
*/
int IpcMboxIrqRegister(int idx, int (*cb)(int mbox_slot, uint32* data, uint32 len)) {
    if ((uint32)idx >= MBOX_CHANNEL_NUM) {
        return MBOX_ERROR;
    }

    if(irq_callback[idx] != NULL){
        return MBOX_ERROR;
    }

    irq_callback[idx] = cb;
    return MBOX_NO_ERROR;
}
/*================================================================================================*/
/**
* @brief          Ipc mailbox callback unregister api
* @details        Use this api to unregister mailbox function
* @param[in]      idx: mailbox slot index
*
* @retval         void
*
* @pre
* @post
*
* @implements
* @api
*
*/
int IpcMboxIrqUnregister(int idx) {
    if ((uint32)idx >= MBOX_CHANNEL_NUM) {
        return MBOX_NO_ERROR;
    }
    irq_callback[idx] = NULL_PTR;
    return MBOX_NO_ERROR;
}
/*================================================================================================*/
/**
* @brief          Ipc mailbox hard interrupt handler function
* @details        this function use to handler mailbox's irq state.
* @param[in]      void;
*
* @retval         void;
*
* @pre
* @post
*
* @implements
* @api
*
*/
ISR(IpcMboxHandler)
{
    uint32 val;
    //uint32 val_raw;
    uint32 infor_data;
    uint32 idx;
    uint32 len;
    //int ret;
    uint8 data[MBOX_MAX_LEN];

    /* irq status read */
    val = mbox_reg_readl(IRQ_STATUS);
    if (0U == (val & 0x1fU)) {
        if (NULL != err_irq_callback) {
            (void)err_irq_callback(-1, ENTER_IRQ_NO_IRQ_STATUS);
        }
        return;
    }

    /* normal irq */
    do{
        if (0U != (val & 0x1U)) {
            idx = (val >> 8U) & 0x7fU;
            if (idx >= MBOX_CHANNEL_NUM) {
                mbox_reg_writel(IRQ_CLR, 0x1);
                if (NULL != err_irq_callback) {
                    (void)err_irq_callback((int)idx, NORMAL_IRQ_SLOT_IDX_OUTRANGE);
                }
                break;
            }
            infor_data = mbox_reg_readl(INFO_REG + (idx << SLOT_OFFSET));
            len = infor_data & 0xffU;

            // len = 0 is legal arg
            if (len > MBOX_MAX_LEN) {
                mbox_reg_writel(IRQ_CLR, 0x1);
                if (NULL != err_irq_callback) {
                    (void)err_irq_callback((int)idx, DATA_LEN_OUTRANGE);
                }
                break;
            }

            /* handle data */
            mbox_resv_data((uint32*)data, len, idx);
            if (NULL != irq_callback[idx]) {
               (void) (*irq_callback[idx])((int)idx, (uint32*)data, len);
            }
        }
    } while(0);

    do{
        /* done irq */
        if (0U != (val & 0x10U)) {
            mbox_reg_writel(IRQ_CLR, 0x10);// clear done irq
            idx = (val >> 24U) & 0x7fU;
            if (idx > MBOX_CHANNEL_NUM) {
                if (NULL != err_irq_callback) {
                    (void)err_irq_callback((int)idx, DONE_IRQ_SLOT_IDX_OUTRANGE);
                }
                break;
            }
            /* unlock mbox channel */
            mbox_reg_writel(STAT_REG + (idx << SLOT_OFFSET), 0);
        }
    }while(0);

    /* err irq */
    if (0U != (val & 0xeU)) {
        mbox_reg_writel(IRQ_CLR, 0xe);// clear err irq
        if (0U != (val & 0x2U)) {
            idx = (val >> 16U) & 0x7fU;
            if (idx > MBOX_CHANNEL_NUM) {
                if (NULL != err_irq_callback) {
                    (void)err_irq_callback((int)idx, ERROR_STATUS);
                }
            }
        }
        if (0U != (val & 0x8U)) {
            if (NULL != err_irq_callback) {
                (void)err_irq_callback(-1, ERROR_STATUS);
            }
        }

        if (0U != (val & 0x4U)) {
            if (NULL != err_irq_callback) {
                (void)err_irq_callback(-1, ERROR_STATUS);
            }
        }
    }
}
/*================================================================================================*/
/**
* @brief          Ipc mailbox hardware initial function
* @details        this function use to open clock and release clock of mailbox.
* @param[in]      void;
*
* @retval         void;
*
* @pre
* @post
*
* @implements
* @api
*
*/
void IpcMboxInit(void) {
    uint32 val = 0;
    val = REG_READ32(sys_common_addr + MBOX_RST_OFFSET);
    val &= ~BIT(MBOX_RST_BIT);
    REG_WRITE32(sys_common_addr + MBOX_RST_OFFSET, val);

    val = REG_READ32(sys_common_addr + MBOX_CLK_OFFSET);
    val |= BIT(MBOX_CLK_EB_BIT);
    REG_WRITE32(sys_common_addr + MBOX_CLK_OFFSET, val);

}
/*================================================================================================*/
/**
* @brief          mailbox data send function
* @details        this function will transfer data to remote processor
* @param[in]      channel_idx: mailbox slot index number.
* @param[in]      len: send data length, should be Multiple of 4, maximum number is 32.
* @param[in]      dst: remote destination addrress
* @param[in]      data : send data buffer pointer.
*
* @retval         void;
*
* @pre
* @post
*
* @implements
* @api
*
*/
int IpcMboxSendDataToOut(uint32 channel_idx, uint32 len, uint32 dst, uint32* data) {
    int ret;
    int master_id = -1;

    if(channel_idx > MBOX_CHANNEL_NUM){
        return MBOX_ERROR;
    }

    if((len % 4u != 0u) || (len > MBOX_MAX_LEN)){
        return MBOX_ERROR;
    }

    if(dst > MBOX_MASTERID_MAX){
        return MBOX_ERROR;
    }

    ret = mbox_channel_has_lock(channel_idx, 10000, &master_id);
    if (0 == ret) {
        return MBOX_ERROR;
    }

    (void)mbox_send_data(channel_idx, len, data);
    mbox_irq_trigger(channel_idx, len, dst);
    return MBOX_NO_ERROR;
}

/*================================================================================================*/
/**
* @brief          mailbox trigger remote irq
* @details        this function will trigger irq to remote processor with none data
* @param[in]      channel_idx: mailbox slot index number.
* @param[in]      dst: remote destination addrress
*
* @retval         void;
*
* @pre
* @post
*
* @implements
* @api
*
*/
int IpcMboxTriggerRemote(uint32 channel_idx, uint32 dst) {
    if(channel_idx > MBOX_CHANNEL_NUM){
        return MBOX_ERROR;
    }

    if(dst > MBOX_MASTERID_MAX){
        return MBOX_ERROR;
    }

    mbox_irq_trigger(channel_idx, 0, dst);
    return MBOX_NO_ERROR;
}

#define IPC_STOP_SEC_CODE
#include "Ipc_MemMap.h"

#ifdef __cplusplus
}
#endif
