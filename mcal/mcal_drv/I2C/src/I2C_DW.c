/**
*   @file    I2C_DW.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Cdd - LLD module implementation.
*   @details Low Level Driver implementation.
*
*   @addtogroup CDD_I2C_DRIVER
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : CDD_I2C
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
extern "C"{
#endif

#include "I2C_DW.h"
#include "I2C_Types.h"
#include "Std_Types.h"
#include "Reg_eSys_I2CDW.h"
#include "StdRegMacros.h"
#include "Reg_eSys_Mcu.h"
#include "Reg_eSys_Common.h"
#include "McalLib.h"

#define I2C_START_SEC_CONST_UNSPECIFIED
/* @violates @ref Can_Flexcan_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_Flexcan_c_REF_3 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h */
#include "I2c_MemMap.h"

volatile const uint32 I2C_au32BaseAddrs[] =
{
    #ifdef  AXERA_I2C_2_BASEADDR
        AXERA_I2C_2_BASEADDR,
    #endif
    #ifdef  AXERA_I2C_3_BASEADDR
        AXERA_I2C_3_BASEADDR,
    #endif
    #ifdef  AXERA_I2C_10_BASEADDR
        AXERA_I2C_10_BASEADDR,
    #endif
};

#define I2C_STOP_SEC_CONST_UNSPECIFIED
/* @violates @ref Can_Flexcan_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_Flexcan_c_REF_3 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h */
#include "I2c_MemMap.h"

#define I2C_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref I2c_h_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
* @violates @ref I2c_h_REF_3 MISRA 2004 Advisory Rule 19.1, only preprocessor
* statements and comments before '#include'
*/
#include "I2c_MemMap.h"

volatile static I2C_Master_RequestType I2C_RequestData[AXERA_I2C_CHANNEL_NUM] = {
    /*I2C_2*/
    {
        .u16Buffer_Len = 0,
        .pDataBuffer = NULL_PTR,
        .u16Recv_Pending = 0,
        .request_bytes = 0,
        .msg_Flag = 0,
        .MutexSta = MUTEX_I2C_Unlock,
        .Curret_State = I2C_DW_IDLE,
        .RemainMsgSeq = 0,
        .i2c_transfer_finish_func = NULL_PTR
    },
    /*I2C_3*/
    {
        .u16Buffer_Len = 0,
        .pDataBuffer = NULL_PTR,
        .u16Recv_Pending = 0,
        .request_bytes = 0,
        .msg_Flag = 0,
        .MutexSta = MUTEX_I2C_Unlock,
        .Curret_State = I2C_DW_IDLE,
        .RemainMsgSeq = 0,
        .i2c_transfer_finish_func = NULL_PTR
    },
    /*I2C_10*/
    {
        .u16Buffer_Len = 0,
        .pDataBuffer = NULL_PTR,
        .u16Recv_Pending = 0,
        .request_bytes = 0,
        .msg_Flag = 0,
        .MutexSta = MUTEX_I2C_Unlock,
        .Curret_State = I2C_DW_IDLE,
        .RemainMsgSeq = 0,
        .i2c_transfer_finish_func = NULL_PTR
    }
};

#ifdef I2C_DRV_DEBUG
uint8 ASK_Cnt = 0U;
uint8 Send_Cnt = 0U;
uint8 Read_Cnt = 0U;
#endif

#define I2C_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref I2c_h_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
* @violates @ref I2c_h_REF_3 MISRA 2004 Advisory Rule 19.1, only preprocessor
* statements and comments before '#include'
*/
#include "I2c_MemMap.h"


#define I2C_START_SEC_CODE
/**
* @violates @ref I2C_DW_h_REF_1 Precautions shall be taken in order to prevent the contents
* of a header file being included twice.
*/
#include "I2c_MemMap.h"
/* PRQA S 0404,2877,3415 ++ */

static inline boolean I2C_isEnable(uint8 u8ChanIndex)
{
    volatile uint32 I2CEnSta;
    I2CEnSta = REG_READ32(I2C_ENABLE_STATUS_ADDR32(u8ChanIndex));
    return (boolean)(((I2CEnSta & IC_ENABLE_STAT_R_IC_ENABLE_MASK) != 0U) ? TRUE : FALSE);
}

static inline boolean I2C_isActive(uint8 u8ChanIndex)
{
    volatile uint32 I2CSta;
    I2CSta = REG_READ32(I2C_STATUS_ADDR32(u8ChanIndex));
    return (boolean)(((I2CSta & I2C_STATUS_ACTIVITY_MASK_U32) != 0U) ? TRUE : FALSE);
}

static inline boolean I2C_isTransmitFIFONotFull(uint8 u8ChanIndex)
{
    volatile uint32 I2CSta;
    I2CSta = REG_READ32(I2C_STATUS_ADDR32(u8ChanIndex));
    return (boolean)(((I2CSta & I2C_STATUS_TFNF_MASK_U32) != 0U) ? TRUE : FALSE);
}

static inline boolean I2C_isTransmitFIFOEmpty(uint8 u8ChanIndex)
{
    volatile uint32 I2CSta;
    I2CSta = REG_READ32(I2C_STATUS_ADDR32(u8ChanIndex));
    return (boolean)(((I2CSta & I2C_STATUS_TFE_MASK_U32) != 0U) ? TRUE : FALSE);
}

static inline boolean I2C_isReceiveFIFONotEmpty(uint8 u8ChanIndex)
{
    volatile uint32 I2CSta;
    I2CSta = REG_READ32(I2C_STATUS_ADDR32(u8ChanIndex));
    return (boolean)(((I2CSta & I2C_STATUS_RFNE_MASK_U32) != 0U) ? TRUE : FALSE);
}

static inline void I2C_SpeedModeSet(uint8 u8ChanIndex,I2C_SpeedType SpeedModeSet)
{
    volatile I2C_SpeedType speedmode = SpeedModeSet;
    switch (speedmode)
    {
        case I2C_STAND_SPEED:
        REG_RMW32(I2C_CON_ADDR32(u8ChanIndex),I2C_CON_SPEED_MASK_U32,(uint32)((uint32)I2C_STAND_SPEED << I2C_CON_SPEED_SHIFT)); //PRQA S 2985
            break;
        case I2C_FAST_SPEED:
        REG_RMW32(I2C_CON_ADDR32(u8ChanIndex),I2C_CON_SPEED_MASK_U32,(uint32)((uint32)I2C_FAST_SPEED << I2C_CON_SPEED_SHIFT ));//PRQA S 2985
            break;
        case I2C_HIGH_SPEED:
        REG_RMW32(I2C_CON_ADDR32(u8ChanIndex),I2C_CON_SPEED_MASK_U32,(uint32)((uint32)I2C_HIGH_SPEED << I2C_CON_SPEED_SHIFT ));//PRQA S 2985
            break;
        default:
            /*nothing to do*/
            break;
    }
}

/*
    MIN_SCL_HIGHtime = 4000 ns for 100 kbps ;600 ns for 400 kbps ;260 ns for 1000 kbps
    MIN_SCL_LOWtime = 4700 ns for 100 kbps ; 1300 ns for 400 kbps ; 500 ns for 1000 kbps
    i2c_base_clk_peroid(s) = 1/i2c_base_clk(Hz);
    i2c_freq_peroid(s) = 1/i2c_freq(Hz);
    allcnt = i2c_freq_peroid / i2c_base_clk_peroid = i2c_base_clk / i2c_freq;

    i2c_base_clk_peroid_us = 1/osc_freq_mhz(MHz);
    hcnt = MIN_SCL_HIGHtime(ns) / (i2c_base_clk_peroid_us *1000) = MIN_SCL_HIGHtime(ns) * osc_freq_mhz / 1000
    lcnt = MIN_SCL_LOWtime(ns) / (i2c_base_clk_peroid_us  *1000)= MIN_SCL_LOWtime(ns) * osc_freq_mhz / 1000

*/
static inline void I2C_SpeedModeCalc(I2C_SpeedSetType speed_set,uint16 *phcnt,uint16 *plcnt)
{
    uint32 osc_freq_mhz = I2C_CLK_SEL_HZ / 1000000U; // Convert to MHz
    uint32 temp_hcnt, temp_lcnt;

    if(speed_set == I2C_SPEED_SET_100k)
    {
        // Standard Mode: 100kbps
        // MIN_SCL_HIGHtime = 4000 ns, MIN_SCL_LOWtime = 4700 ns
        temp_hcnt = (4000U * osc_freq_mhz + 999U) / 1000U;
        temp_lcnt = (4700U * osc_freq_mhz + 999U) / 1000U;
    }
    else if(speed_set == I2C_SPEED_SET_400k)
    {
        // Fast Mode: 400kbps
        // MIN_SCL_HIGHtime = 600 ns, MIN_SCL_LOWtime = 1300 ns
        temp_hcnt = (800U * osc_freq_mhz + 999U) / 1000U;
        temp_lcnt = (1500U * osc_freq_mhz + 999U) / 1000U;
    }
    else if(speed_set == I2C_SPEED_SET_1M)
    {
        // Fast Mode Plus: 1000kbps，not support in 24M i2c_clk
        // MIN_SCL_HIGHtime = 260 ns, MIN_SCL_LOWtime = 500 ns
        temp_hcnt = (300U * osc_freq_mhz + 999U) / 1000U;
        temp_lcnt = (500U * osc_freq_mhz + 999U) / 1000U;
    }
    else
    {
        /*nothing to do*/
        temp_hcnt = 0U;
        temp_lcnt = 0U;
    }
    /* PRQA S 2996,2998 ++ */
    *phcnt = (temp_hcnt > 0xFFFFU) ? 0xFFFFU : (uint16)temp_hcnt;
    *plcnt = (temp_lcnt > 0xFFFFU) ? 0xFFFFU : (uint16)temp_lcnt;
    /* PRQA L:2996,2998 */
}

static inline void I2C_AddrTypeSet(uint8 u8ChanIndex,I2C_ADDRBitType AddrModeSet)
{
    volatile I2C_ADDRBitType addrmode = AddrModeSet;
    switch (addrmode)
    {
        case I2C_ADDR_7BIT:
        REG_BIT_CLEAR32(I2C_CON_ADDR32(u8ChanIndex),I2C_CON_BIT_10BITADDR_MASTER_MASK_U32);//PRQA S 2985
        REG_BIT_CLEAR32(I2C_CON_ADDR32(u8ChanIndex),I2C_CON_BIT_10BITADDR_SLAVE_MASK_U32);//PRQA S 2985
            break;
        case I2C_ADDR_10BIT:
        REG_BIT_SET32(I2C_CON_ADDR32(u8ChanIndex),I2C_CON_BIT_10BITADDR_MASTER_MASK_U32);//PRQA S 2985
        REG_BIT_SET32(I2C_CON_ADDR32(u8ChanIndex),I2C_CON_BIT_10BITADDR_SLAVE_MASK_U32);//PRQA S 2985
            break;
        default:
        /*nothing to do*/
            break;
    }
}

static inline void I2C_ModeSet(uint8 u8ChanIndex,I2C_ModeType ModeSet)
{
    volatile I2C_ModeType mode = ModeSet;
    switch (mode)
    {
        case I2C_MASTER_MODE:
        REG_BIT_SET32(I2C_CON_ADDR32(u8ChanIndex),I2C_CON_MASTER_MODE_MASK_U32);//PRQA S 2985
        REG_BIT_SET32(I2C_CON_ADDR32(u8ChanIndex),I2C_CON_SLAVE_DISABLE_MASK_U32);//PRQA S 2985
            break;
        case I2C_SLAVE_MODE:
        REG_BIT_CLEAR32(I2C_CON_ADDR32(u8ChanIndex),I2C_CON_MASTER_MODE_MASK_U32);//PRQA S 2985
        REG_BIT_CLEAR32(I2C_CON_ADDR32(u8ChanIndex),I2C_CON_SLAVE_DISABLE_MASK_U32);//PRQA S 2985
            break;
        case I2C_MASTER_SLAVE:
        REG_BIT_SET32(I2C_CON_ADDR32(u8ChanIndex),I2C_CON_MASTER_MODE_MASK_U32);//PRQA S 2985
        REG_BIT_CLEAR32(I2C_CON_ADDR32(u8ChanIndex),I2C_CON_SLAVE_DISABLE_MASK_U32);//PRQA S 2985
            break;
        default:
        /*nothing to do*/
            break;
    }
}

static inline void I2C_clr_tx_abrt_det_intr(uint8 u8ChanIndex)
{
    (void)REG_READ32(I2C_CLR_TX_ABRT_ADDR32(u8ChanIndex));
}

static void I2C_CLK_Enable(uint8 u8ChanIndex)
{
    if(u8ChanIndex == AXERA_I2C_2)
    {
        REG_BIT_SET32(WRAP_CK_RST_SW_RST_1_ADDR32(),SW_RST_1_SAFE_I2C2_SW_PRST_MASK_U32);
        REG_BIT_SET32(WRAP_CK_RST_SW_RST_1_ADDR32(),SW_RST_1_SAFE_I2C2_SW_RST_MASK_U32);
        REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_1_ADDR32(),(SW_RST_1_SAFE_I2C2_SW_RST_MASK_U32 | SW_RST_1_SAFE_I2C2_SW_PRST_MASK_U32));
        REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_1_ADDR32(),(CLK_G_EB_1_CLK_SAFE_I2C2_EB_MASK_U32 | CLK_G_EB_1_PCLK_SAFE_I2C2_EB_MASK_U32));

    }
    else if(u8ChanIndex == AXERA_I2C_3)
    {
        REG_BIT_SET32(WRAP_CK_RST_SW_RST_1_ADDR32(),SW_RST_1_SAFE_I2C3_SW_PRST_MASK_U32);
        REG_BIT_SET32(WRAP_CK_RST_SW_RST_1_ADDR32(),SW_RST_1_SAFE_I2C3_SW_RST_MASK_U32);
        REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_1_ADDR32(),(SW_RST_1_SAFE_I2C3_SW_RST_MASK_U32 | SW_RST_1_SAFE_I2C3_SW_PRST_MASK_U32));
        REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_1_ADDR32(),(CLK_G_EB_1_CLK_SAFE_I2C3_EB_MASK_U32 | CLK_G_EB_1_PCLK_SAFE_I2C3_EB_MASK_U32));
    }
    else if(u8ChanIndex == AXERA_I2C_10)
    {
        REG_BIT_SET32(WRAP_CK_RST_SW_RST_4_ADDR32(),SW_RST_4_SAFE_I2C10_SW_PRST_MASK_U32);
        REG_BIT_SET32(WRAP_CK_RST_SW_RST_4_ADDR32(),SW_RST_4_SAFE_I2C10_SW_RST_MASK_U32);
        REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_4_ADDR32(),(SW_RST_4_SAFE_I2C10_SW_PRST_MASK_U32 | SW_RST_4_SAFE_I2C10_SW_RST_MASK_U32));
        REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_3_ADDR32(),(CLK_G_EB_3_PCLK_SAFE_I2C10_EB_MASK_U32 | CLK_G_EB_3_CLK_SAFE_I2C10_EB_MASK_U32));
    }
    else{}
}

static void I2C_Reset(uint8 u8ChanIndex)
{
    if(u8ChanIndex == AXERA_I2C_2)
    {
        REG_BIT_SET32(WRAP_CK_RST_SW_RST_1_ADDR32(),SW_RST_1_SAFE_I2C2_SW_PRST_MASK_U32);
        REG_BIT_SET32(WRAP_CK_RST_SW_RST_1_ADDR32(),SW_RST_1_SAFE_I2C2_SW_RST_MASK_U32);
    }
    else if(u8ChanIndex == AXERA_I2C_3)
    {
        REG_BIT_SET32(WRAP_CK_RST_SW_RST_1_ADDR32(),SW_RST_1_SAFE_I2C3_SW_PRST_MASK_U32);
        REG_BIT_SET32(WRAP_CK_RST_SW_RST_1_ADDR32(),SW_RST_1_SAFE_I2C3_SW_RST_MASK_U32);
    }
    else if(u8ChanIndex == AXERA_I2C_10)
    {
        REG_BIT_SET32(WRAP_CK_RST_SW_RST_4_ADDR32(),SW_RST_4_SAFE_I2C10_SW_PRST_MASK_U32);
        REG_BIT_SET32(WRAP_CK_RST_SW_RST_4_ADDR32(),SW_RST_4_SAFE_I2C10_SW_RST_MASK_U32);
    }
    else{}
}

static inline int I2C_Error_Check_ISR(uint8 u8ChanIndex)
{
    uint32 intr_stat;
    uint32 ic_txabrt_src;

    intr_stat = (uint32)REG_READ32(I2C_INTR_STAT_ADDR32(u8ChanIndex));

	ic_txabrt_src= (uint32)REG_READ32(I2C_TX_ABRT_SOURCE_ADDR32(u8ChanIndex));

	if ((intr_stat & IC_INTR_STAT_R_TX_ABRT_MASK)!= 0U) {
		/* check 7bit NACK Tx Abort */
		if ((ic_txabrt_src & ABRT_7B_ADDR_NOACK_MASK) != 0U) {
			I2C_RequestData[u8ChanIndex].Curret_State |= I2C_DW_NACK;
		}
		/* check SDA stuck low Tx abort interupt, not support in HW design,need to do bus recover */

		/* clear RT_INTR_STAT_TX_ABRT */
		I2C_clr_tx_abrt_det_intr(u8ChanIndex);
	}
	/* check SCL stuck low interrupt ,not support in HW */
    if((I2C_RequestData[u8ChanIndex].Curret_State & I2C_DW_ERR_MASK) != 0U)
    {
        return -1;
    }
    return 0;
}

static inline int I2C_Error_Check_Poll(uint8 u8ChanIndex)
{
    uint32 intr_raw_stat;
    uint32 ic_txabrt_src;

    intr_raw_stat = (uint32)REG_READ32(I2C_RAW_INTR_STAT_ADDR32(u8ChanIndex));

	ic_txabrt_src= (uint32)REG_READ32(I2C_TX_ABRT_SOURCE_ADDR32(u8ChanIndex));

	if ((intr_raw_stat & IC_INTR_STAT_R_TX_ABRT_MASK)!= 0U) {
		/* check 7bit NACK Tx Abort */
		if ((ic_txabrt_src & ABRT_7B_ADDR_NOACK_MASK) != 0U) {
			I2C_RequestData[u8ChanIndex].Curret_State |= I2C_DW_NACK;
		}
		/* check SDA stuck low Tx abort interupt, not support in HW design,need to do bus recover */

		/* clear RT_INTR_STAT_TX_ABRT */
		I2C_clr_tx_abrt_det_intr(u8ChanIndex);
	}
	/* check SCL stuck low interrupt ,not support in HW */
    if((I2C_RequestData[u8ChanIndex].Curret_State & I2C_DW_ERR_MASK) != 0U)
    {
        return -1;
    }
    return 0;
}

void I2C_MasterModeInit(uint8 u8ChanIndex)
{
    I2C_CLK_Enable(u8ChanIndex);
}


/**
 * @brief Configures the I2C master for communication with a specific slave device.
 *
 * This function sets up the I2C master channel with the specified slave address.
 * It prepares the I2C hardware for communication by configuring the necessary registers
 * and settings for the given channel index and slave address.
 *
 * @param u8ChanIndex I2C_2 , I2C_3 , I2C_10
 * @param SlaveAddr   The address of the slave device to communicate with.
 *                    This parameter specifies the target slave device's address.
 *
 * @return void
 */
static void I2C_Master_Setup(uint8 u8ChanIndex,I2C_AddressType SlaveAddr,const I2C_HwChannelConfigType* pHwChanConfigSet)
{
    if(pHwChanConfigSet == NULL_PTR)
    {
        for(uint8 i =0; i < AXERA_I2C_CHANNEL_CONFIG; i++)
        {
            if(u8ChanIndex == I2c_ChannelConfig[i].I2c_HwUnit)
            {
                pHwChanConfigSet = I2c_ChannelConfig[i].pHwChannelConfig; // use the first config if pHwChanConfigSet is NULL
                break;
            }
        }
    }
    /*Speed Mode Set*/
    if(pHwChanConfigSet == NULL_PTR)
    {
        return;
    }

    /* PRQA S 2812 ++*/  /* pHwChanConfigSet is guaranteed to be non-NULL after check above */
    I2C_SpeedSetType i2c_speed_set = pHwChanConfigSet-> i2c_speed_set;
    /* PRQA L:2812 */

    static uint16 cal_i2c_hcnt = 0U;
    static uint16 cal_i2c_lcnt = 0U;

    /*Disbale I2C*/
    REG_BIT_CLEAR32(I2C_ENABLE_ADDR32(u8ChanIndex),I2C_ENABLE_EN_MASK_U32);

    /*clear all interrupt */
    REG_READ32(I2C_CLR_INTR_ADDR32(u8ChanIndex));

    /*mask all interrupt */
    REG_WRITE32(I2C_INTR_MASK_ADDR32(u8ChanIndex),(uint32) 0U);

    /*Master mode set*/
    I2C_ModeSet(u8ChanIndex,I2C_MASTER_MODE);

    switch (i2c_speed_set)
    {
        case I2C_SPEED_SET_100k:
            I2C_SpeedModeSet(u8ChanIndex,I2C_STAND_SPEED);
            I2C_SpeedModeCalc(i2c_speed_set,&cal_i2c_hcnt,&cal_i2c_lcnt);
            REG_WRITE32(I2C_SS_SCL_HCNT_ADDR32(u8ChanIndex),cal_i2c_hcnt);
            REG_WRITE32(I2C_SS_SCL_LCNT_ADDR32(u8ChanIndex),cal_i2c_lcnt);
            REG_WRITE32(I2C_FS_SPKLEN_ADDR32(u8ChanIndex),(uint32)10U);
            break;
        case I2C_SPEED_SET_400k:
        case I2C_SPEED_SET_1M:
            I2C_SpeedModeSet(u8ChanIndex,I2C_FAST_SPEED);
            I2C_SpeedModeCalc(i2c_speed_set,&cal_i2c_hcnt,&cal_i2c_lcnt);
            REG_WRITE32(I2C_FS_SCL_HCNT_ADDR32(u8ChanIndex),cal_i2c_hcnt);
            REG_WRITE32(I2C_FS_SCL_LCNT_ADDR32(u8ChanIndex),cal_i2c_lcnt);
            REG_WRITE32(I2C_FS_SPKLEN_ADDR32(u8ChanIndex),(uint32)10U);
            break;
        case I2C_SPEED_SET_3M:
        case I2C_SPEED_SET_USER:
            I2C_SpeedModeSet(u8ChanIndex,I2C_HIGH_SPEED); // user define speed need to set by user
            REG_WRITE32(I2C_HS_SCL_HCNT_ADDR32(u8ChanIndex),pHwChanConfigSet->i2c_hcnt);
            REG_WRITE32(I2C_HS_SCL_LCNT_ADDR32(u8ChanIndex),pHwChanConfigSet->i2c_lcnt);
            REG_WRITE32(I2C_FS_SPKLEN_ADDR32(u8ChanIndex),(uint32)10U);
            break;
        default:
        /*nothing to do*/
            break;
    }
    /*target addr set*/
    if(I2C_ADDR_10BIT == pHwChanConfigSet-> i2c_addr_mode)
    {
        I2C_AddrTypeSet(u8ChanIndex,I2C_ADDR_10BIT);
        SlaveAddr &= (uint16)(I2C_TAR_MASK_BIT10_U32);
    }
    else
    {
        I2C_AddrTypeSet(u8ChanIndex,I2C_ADDR_7BIT);
        SlaveAddr &= (uint16)(I2C_TAR_MASK_BIT7_U32);
    }

    REG_WRITE32 (I2C_TAR_ADDR32(u8ChanIndex), SlaveAddr);

    //SDA hold time set 300ns SDA_RX_HOLD SDA_TX_HOLD
    REG_WRITE32(I2C_SDA_HOLD_ADDR32(u8ChanIndex),(uint32)0x3C003CU);

    /* stop det flag  set, NOT ENABEL IN HARDWARE IP DESIGN*/
    // REG_BIT_SET32(I2C_CON_ADDR32(u8ChanIndex),I2C_CON_STOP_DET_MASTER_MASK_U32);//PRQA S 2985

    /*restart flag set*/
    REG_BIT_SET32(I2C_CON_ADDR32(u8ChanIndex),I2C_CON_RESTART_MASK_U32 );//PRQA S 2985

    /*RX_FULL whenever there is a data received, theshold for entry 1*/
    REG_WRITE32(I2C_RX_TL_ADDR32(u8ChanIndex), (uint32)0U);

    /*TX_EMPTY interrupt is triggered only when the TX FIFO is truly empty,threshold for entry 0 */
    REG_WRITE32(I2C_TX_TL_ADDR32(u8ChanIndex), (uint32)0U);

    if(pHwChanConfigSet->i2c_transfer_finish_user_define != NULL_PTR)
    {
        I2C_RequestData[u8ChanIndex].i2c_transfer_finish_func = pHwChanConfigSet->i2c_transfer_finish_user_define;
    }
}

void I2C_MasterModeDeInit(uint8 u8ChanIndex)
{
    boolean I2c_Enable_sta = 0U;
    uint16 Timeout_cnt = 20000U;

    /*Disable I2C */
    REG_BIT_CLEAR32(I2C_ENABLE_ADDR32(u8ChanIndex),I2C_ENABLE_EN_MASK_U32);
    /*mask all interrupt */
    REG_WRITE32(I2C_INTR_MASK_ADDR32(u8ChanIndex),(uint32) 0U);
    /*clear all interrupt */
    REG_READ32(I2C_CLR_INTR_ADDR32(u8ChanIndex));

    do {
        I2c_Enable_sta = I2C_isEnable(u8ChanIndex);
        Timeout_cnt --;
        if (Timeout_cnt  == 0U) {
            #ifdef I2C_DRV_DEBUG
            printf("Timeout occurred while waiting for I2C_Deint.\n");
            #endif
            break;
        }
    } while (I2c_Enable_sta == 1U);

    I2C_Reset(u8ChanIndex);
    ax_memset((void*)(&I2C_RequestData[u8ChanIndex]),0,sizeof(I2C_Master_RequestType));
}

/*I2C_MASTER_TRANSFER Interupt*/
static Std_ReturnType I2C_MasterSend(uint8 u8ChanIndex,volatile I2C_Master_RequestType* pMasterReq)
{
    uint32 data_write_cmd = 0U;
    if((boolean)TRUE == I2C_isEnable(u8ChanIndex))
    {
        /* Nothing to send anymore, mask the interrupt */
        if(pMasterReq -> u16Buffer_Len ==0U)
        {
            REG_BIT_CLEAR32(I2C_INTR_MASK_ADDR32(u8ChanIndex),IC_INTR_UNMASK_TX_EMPTY);
            pMasterReq->Curret_State &= ~ I2C_DW_CMD_SEND;
            return E_OK;
        }

        while (((boolean)TRUE == I2C_isTransmitFIFONotFull(u8ChanIndex)) && (pMasterReq->u16Buffer_Len > 0U))
        {
            #ifdef I2C_DRV_DEBUG
            Send_Cnt ++;
            #endif
            data_write_cmd = (*pMasterReq->pDataBuffer);
            /* Send RESTART if needed */
            if(((pMasterReq -> msg_Flag) & I2C_MSG_RESTART) !=0U)
            {
                data_write_cmd |= I2C_DATA_CMD_RESTART_MASK_U32;
                pMasterReq->msg_Flag &= ~(I2C_MSG_RESTART);
            }
            /* Send STOP if needed */
            if((pMasterReq->u16Buffer_Len == 1U) && (((pMasterReq -> msg_Flag) & I2C_MSG_STOP) != 0U))
            {
                data_write_cmd |= I2C_DATA_CMD_STOP_MASK_U32;
            }

            REG_WRITE32(I2C_DATA_CMD_ADDR32(u8ChanIndex),data_write_cmd);

            pMasterReq ->u16Buffer_Len --;
            pMasterReq ->pDataBuffer++;
            //Error Check
            if(I2C_Error_Check_ISR(u8ChanIndex) != 0)
            {
                return E_NOT_OK;
            }
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}
/*I2C_MASTER_TRANSFER Interupt*/
static Std_ReturnType I2C_MasterRead(uint8 u8ChanIndex,volatile I2C_Master_RequestType* pMasterReq)

{
   if((boolean)TRUE == I2C_isEnable(u8ChanIndex))
    {
        while (((boolean)TRUE == I2C_isReceiveFIFONotEmpty(u8ChanIndex)) && (pMasterReq->u16Buffer_Len > 0U))
        {
            #ifdef I2C_DRV_DEBUG
            Read_Cnt ++;
            #endif
            *(pMasterReq->pDataBuffer) = (uint8)REG_READ32(I2C_DATA_CMD_ADDR32(u8ChanIndex));
            pMasterReq->pDataBuffer++;
            pMasterReq->u16Buffer_Len--;
            pMasterReq->u16Recv_Pending--;
            if(pMasterReq -> u16Buffer_Len == 0U)
            {
                break;
            }
            /*Err Check add*/
            if(I2C_Error_Check_ISR(u8ChanIndex) != 0)
            {
                return E_NOT_OK;
            }
        }
        /* Nothing to receive anymore */
        if(pMasterReq -> u16Buffer_Len ==0U)
        {
            pMasterReq->Curret_State &= ~ I2C_DW_CMD_RECV;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

/*I2C_MASTER_TRANSFER Interupt*/
static void I2C_MasterAsk(uint8 u8ChanIndex,volatile I2C_Master_RequestType* pMasterReq)

{
    uint32 data_ask_cmd =0U;
    int tx_empty;
    int rx_empty;
    uint8 cnt;
    uint8 rx_buffer_depth;
    uint8 tx_buffer_depth;
    uint32 RxFifo_Level;
    uint32 TxFifo_Level;
    /* No more bytes to request, so command queue is no longer needed */
    if(pMasterReq->request_bytes == 0U)
    {
        REG_BIT_CLEAR32(I2C_INTR_MASK_ADDR32(u8ChanIndex),IC_INTR_UNMASK_TX_EMPTY);
        return;
    }
    /*RX and TX depth is 16 in IP design*/

    rx_buffer_depth = 16;
    tx_buffer_depth = 16;

    RxFifo_Level = REG_READ32(I2C_RXFLR_ADDR32(u8ChanIndex));
    TxFifo_Level = REG_READ32(I2C_TXFLR_ADDR32(u8ChanIndex));

    /* How many bytes we can actually ask */
    rx_empty = (int)(rx_buffer_depth - RxFifo_Level - (pMasterReq->u16Recv_Pending));

    tx_empty = (int)(tx_buffer_depth - TxFifo_Level);
    // PRQA S 2880 ++
    if(rx_empty < 0)
    {
        /* RX FIFO expected to be full.So don't request any bytes, yet.*/
        return ;
    }
    // PRQA S 2880 --
    cnt = (uint8)MIN(rx_buffer_depth,pMasterReq->request_bytes);
    cnt = (uint8)MIN((uint8)MIN(tx_empty,rx_empty),cnt);
    while (cnt > 0U)
    {
        #ifdef I2C_DRV_DEBUG
        ASK_Cnt ++;
        #endif
        data_ask_cmd = I2C_DATA_CMD_CMD_MASK_U32; // CMD mask =1 ,master read command
        /* Send RESTART if needed */
        if(((pMasterReq -> msg_Flag) & I2C_MSG_RESTART) != 0U)
        {
            data_ask_cmd |= I2C_DATA_CMD_RESTART_MASK_U32;
            pMasterReq->msg_Flag &= ~(I2C_MSG_RESTART);
        }
        /* After receiving the last byte, send STOP if needed */
        if((pMasterReq->request_bytes == 1U) && ((pMasterReq -> msg_Flag) & I2C_MSG_STOP) != 0U)
        {
            data_ask_cmd |= I2C_DATA_CMD_STOP_MASK_U32;
        }

        REG_WRITE32(I2C_DATA_CMD_ADDR32(u8ChanIndex), data_ask_cmd);

        /*Err check add */
        if(I2C_Error_Check_ISR(u8ChanIndex) != 0)
        {
            return ;
        }

        pMasterReq ->request_bytes--;
        pMasterReq->u16Recv_Pending++;
        cnt --;
    }
}

static void I2C_MasterTransferComplete(uint8 u8ChanIndex,volatile I2C_Master_RequestType* pMasterReq)
{
    REG_WRITE32(I2C_INTR_MASK_ADDR32(u8ChanIndex),(uint32) 0U);
    (void)REG_READ32(I2C_CLR_INTR_ADDR32(u8ChanIndex));
    if(pMasterReq->i2c_transfer_finish_func != NULL_PTR)
    {
        /* PRQA S 0312 ++ */
        pMasterReq->i2c_transfer_finish_func((void*)&pMasterReq->Curret_State);
        /* PRQA S 0312 -- */
    }
    pMasterReq->u16Buffer_Len =0U;
    pMasterReq->pDataBuffer = NULL_PTR;
    pMasterReq->u16Recv_Pending = 0U;
    pMasterReq->request_bytes = 0U;
    pMasterReq->msg_Flag = 0U;
    pMasterReq->MutexSta = MUTEX_I2C_Unlock;
    pMasterReq->Curret_State = I2C_DW_IDLE;
    pMasterReq->i2c_transfer_finish_func = NULL_PTR;
}

/**
 * Causes of an interrupt:
 *   - Transfer is aborted
 *   - Transmit FIFO is empty
 *   - Transmit FIFO has overflowed
 *   - Receive FIFO is full
 *   - Receive FIFO has overflowed
 *   - Received FIFO has underrun
 *   - Transmit data is required (tx_req)
 *   - Receive data is available (rx_avail)
*/
static void I2C_MasterInterruptHandle(uint8 u8ChanIndex,volatile I2C_Master_RequestType* pMasterReq)
{
    volatile uint32 intr_stat;
    intr_stat = (uint32)REG_READ32(I2C_INTR_STAT_ADDR32(u8ChanIndex));
    intr_stat = (uint32)(intr_stat & 0xFFFFU);

    if(((IC_INTR_STAT_R_RX_UNDER_MASK | IC_INTR_STAT_R_RX_OVER_MASK | IC_INTR_STAT_R_TX_OVER_MASK | IC_INTR_STAT_R_TX_ABRT_MASK) & intr_stat) != 0U)
    {
        pMasterReq->Curret_State = I2C_DW_CMD_ERROR;
        /*Err Check add */
        (void)I2C_Error_Check_ISR(u8ChanIndex);
        I2C_MasterTransferComplete(u8ChanIndex,pMasterReq);
        return ;
    }

    /* Check if the RX FIFO reached threshold */
    if ((intr_stat & IC_INTR_STAT_R_RX_FULL_MASK) != 0U)
    {
        (void)I2C_MasterRead(u8ChanIndex,pMasterReq);
    }

    if ((intr_stat & IC_INTR_STAT_R_TX_EMPTY_MASK) != 0U)
    {
        if((pMasterReq->msg_Flag & I2C_MSG_RW_MASK) == (uint8)I2C_MSG_WRITE )
        {
           (void)I2C_MasterSend(u8ChanIndex,pMasterReq);
        }
        else
        {
            I2C_MasterAsk(u8ChanIndex,pMasterReq);
        }
    }
}

/* I2C_MASTER_TRANSFER Interupt*/
Std_ReturnType I2C_MasterTransfer_ISR(uint8 u8ChanIndex,I2C_AddressType SlaveAddr,volatile I2C_Msg_Type* pMsgs, uint8 num_msgs,const I2C_HwChannelConfigType* pHwChanConfigSet)

{
    volatile I2C_Msg_Type *pCurrent_msg = pMsgs;
    uint8 msg_left = num_msgs;
    uint8 pflags;
    uint32 TimeoutVal;
    uint16 I2C_R_Timeout_Cnt = (uint16)I2C_RW_TIMEOUT_CNT;
    uint16 I2C_W_Timeout_Cnt = (uint16)I2C_RW_TIMEOUT_CNT;
    uint16 I2C_busy_Cnt = (uint16)I2C_RW_TIMEOUT_CNT;
    if(NULL_PTR == pMsgs || num_msgs ==0U)
    {
        return I2C_E_INVALID_POINTER;
    }

    TimeoutVal = (uint32)I2C_TIMEOUT_MUTEX;

    while(I2C_RequestData[u8ChanIndex].MutexSta == MUTEX_I2C_Lock)
    {
        if(TimeoutVal == 0U)
        {
            return I2C_E_TIMEOUT;
        }
        TimeoutVal--;
    }

    /* check if the state is sda/scl stuck at low state, sda/scl stuck interupt is not support in IP design */

    /* First step, check if busy*/
    while ((boolean)TRUE == I2C_isActive(u8ChanIndex))
    {
        if (I2C_busy_Cnt == 0U)
        {
            return I2C_E_BUSY;
        }
        I2C_busy_Cnt --;
    }

    I2C_RequestData[u8ChanIndex].Curret_State |= I2C_DW_BUSY;

    I2C_Master_Setup(u8ChanIndex,SlaveAddr,pHwChanConfigSet);

    /*enable I2C */
    REG_BIT_SET32(I2C_ENABLE_ADDR32(u8ChanIndex),I2C_ENABLE_EN_MASK_U32);

    while (msg_left > 0U)
    {
        I2C_RequestData[u8ChanIndex].MutexSta = MUTEX_I2C_Lock;

		/* Workaround for I2C scanner as DW HW does not support 0 byte transfers.*/
		if ((pCurrent_msg->len == 0U) && (pCurrent_msg->buf != NULL_PTR)) {
			pCurrent_msg->len = 1U;
		}

        pflags = I2C_RequestData[u8ChanIndex].msg_Flag;

        I2C_RequestData[u8ChanIndex].pDataBuffer = pCurrent_msg->buf;
		I2C_RequestData[u8ChanIndex].u16Buffer_Len = (uint16)pCurrent_msg->len;
		I2C_RequestData[u8ChanIndex].msg_Flag = pCurrent_msg->msg_flags;
		I2C_RequestData[u8ChanIndex].u16Recv_Pending = 0U;
        I2C_RequestData[u8ChanIndex].RemainMsgSeq = msg_left;
        /* Need to RESTART if changing transfer direction */
        if((pflags & I2C_MSG_RW_MASK) != (I2C_RequestData[u8ChanIndex].msg_Flag & I2C_MSG_RW_MASK))
        {
            I2C_RequestData[u8ChanIndex].msg_Flag |= I2C_MSG_RESTART;
        }

        I2C_RequestData[u8ChanIndex].Curret_State &= ~(I2C_DW_CMD_SEND | I2C_DW_CMD_RECV);

        if ((I2C_RequestData[u8ChanIndex].msg_Flag & I2C_MSG_RW_MASK ) == I2C_MSG_WRITE)
        {
            I2C_RequestData[u8ChanIndex].Curret_State |= I2C_DW_CMD_SEND;
            I2C_RequestData[u8ChanIndex].request_bytes =0U;
        }
        else
        {
            I2C_RequestData[u8ChanIndex].Curret_State |= I2C_DW_CMD_RECV;
            I2C_RequestData[u8ChanIndex].request_bytes =I2C_RequestData[u8ChanIndex].u16Buffer_Len;
        }
        /* Enable necessary interrupts */
        uint16 intr_unmask = (uint16)(ENABLE_TX_INT_I2C_MASTER | ENABLE_RX_INT_I2C_MASTER);
        REG_BIT_SET32(I2C_INTR_MASK_ADDR32(u8ChanIndex),intr_unmask);
        /* Wait for transfer to be done */
        if ((I2C_RequestData[u8ChanIndex].msg_Flag & I2C_MSG_RW_MASK ) == I2C_MSG_WRITE)
        {
            while ((( I2C_RequestData[u8ChanIndex].Curret_State & I2C_DW_CMD_SEND) != 0U) )
            {
                I2C_W_Timeout_Cnt --;
                if (I2C_W_Timeout_Cnt == 0U)
                {
                    return I2C_E_TIMEOUT;
                }
            }
        }
        else
        {
            while ((( I2C_RequestData[u8ChanIndex].Curret_State & I2C_DW_CMD_RECV) != 0U) )
            {
                I2C_R_Timeout_Cnt --;
                if (I2C_R_Timeout_Cnt == 0U)
                {
                    return I2C_E_TIMEOUT;
                }
            }
        }
        pCurrent_msg ++;
		msg_left --;
        I2C_RequestData[u8ChanIndex].RemainMsgSeq = msg_left;
        if(((I2C_RequestData[u8ChanIndex].Curret_State) & I2C_DW_ERR_MASK ) != 0U)
        {
            return I2C_E_ABRT;
        }
        if(I2C_RequestData[u8ChanIndex].RemainMsgSeq == 0U)
        {
            I2C_MasterTransferComplete(u8ChanIndex,&I2C_RequestData[u8ChanIndex]);
        }
    }
    return E_OK;
}


uint8 I2C_Master_Write_Poll(uint8 u8ChanIndex,I2C_AddressType SlaveAddr,volatile I2C_Msg_Type* pMsgs,const I2C_HwChannelConfigType* pHwChanConfigSet)
{
    uint32 data_write_cmd = 0U;
    volatile I2C_Msg_Type *pCurrent_msg = pMsgs;
    uint32 TimeoutVal;

    if(NULL_PTR == pMsgs)
    {
        return I2C_E_INVALID_POINTER;
    }

    TimeoutVal = (uint8)I2C_TIMEOUT_MUTEX;

    while(I2C_RequestData[u8ChanIndex].MutexSta == MUTEX_I2C_Lock)
    {
        if(TimeoutVal == 0U)
        {
            return I2C_E_TIMEOUT;
        }
        TimeoutVal--;
    }

    /* check if the state is sda/scl stuck at low state, sda/scl stuck interupt is not support in IP design */
    /* First step, check if busy*/
    if ((boolean)TRUE == I2C_isActive(u8ChanIndex))
    {
        #ifdef I2C_DRV_DEBUG
        printf("I2C %d is BUSY \r\n",u8ChanIndex);
        #endif
        return I2C_E_BUSY;
    }

    I2C_RequestData[u8ChanIndex].Curret_State |= I2C_DW_BUSY;
    I2C_Master_Setup(u8ChanIndex,SlaveAddr,pHwChanConfigSet);

    /*enable I2C */
    REG_BIT_SET32(I2C_ENABLE_ADDR32(u8ChanIndex),I2C_ENABLE_EN_MASK_U32);

    I2C_RequestData[u8ChanIndex].MutexSta = MUTEX_I2C_Lock;
    /* Workaround for I2C scanner as DW HW does not support 0 byte transfers.*/
    if ((pCurrent_msg->len == 0U) && (pCurrent_msg->buf != NULL_PTR)) {
        pCurrent_msg->len = 1U;
    }

    I2C_RequestData[u8ChanIndex].pDataBuffer = pCurrent_msg->buf;
    I2C_RequestData[u8ChanIndex].u16Buffer_Len = (uint16)pCurrent_msg->len;
    I2C_RequestData[u8ChanIndex].msg_Flag = pCurrent_msg->msg_flags;
    I2C_RequestData[u8ChanIndex].u16Recv_Pending = 0U;
    I2C_RequestData[u8ChanIndex].RemainMsgSeq = 0U;

    I2C_RequestData[u8ChanIndex].Curret_State &= ~(I2C_DW_CMD_SEND | I2C_DW_CMD_RECV);
    volatile I2C_Master_RequestType* pMasterReq = &I2C_RequestData[u8ChanIndex];
    if ((I2C_RequestData[u8ChanIndex].msg_Flag & I2C_MSG_RW_MASK ) == I2C_MSG_WRITE)
    {
        I2C_RequestData[u8ChanIndex].Curret_State |= I2C_DW_CMD_SEND;
        I2C_RequestData[u8ChanIndex].request_bytes =0U;
        while (((boolean)TRUE == I2C_isTransmitFIFONotFull(u8ChanIndex)) && (pMasterReq->u16Buffer_Len > 0U))
        {
            data_write_cmd = (*pMasterReq->pDataBuffer);
            /* Send RESTART if needed */

            /* Send STOP if needed */
            if((pMasterReq->u16Buffer_Len == 1U) && (((pMasterReq -> msg_Flag) & I2C_MSG_STOP) != 0U))
            {
                data_write_cmd |= I2C_DATA_CMD_STOP_MASK_U32;
            }
            REG_WRITE32(I2C_DATA_CMD_ADDR32(u8ChanIndex),data_write_cmd);
            pMasterReq ->u16Buffer_Len --;
            pMasterReq ->pDataBuffer++;
            // Error Check
            if(I2C_Error_Check_Poll(u8ChanIndex) != 0)
            {
                I2C_MasterTransferComplete(u8ChanIndex,pMasterReq);
                return I2C_E_ABRT;
            }
        }
    }

    if((pMasterReq -> u16Buffer_Len ==0U) && (pCurrent_msg->msg_flags & I2C_MSG_STOP) != 0U)
    {
        pMasterReq->Curret_State &= ~ I2C_DW_CMD_SEND;
        TimeoutVal = (uint32)I2C_RW_TIMEOUT_CNT;
        while (((boolean)TRUE == I2C_isActive(u8ChanIndex)) ||
               ((boolean)FALSE == I2C_isTransmitFIFOEmpty(u8ChanIndex)))
        {
            TimeoutVal --;
            if (TimeoutVal == 0U)
            {
                return I2C_E_TIMEOUT;
            }
        }
        I2C_MasterTransferComplete(u8ChanIndex,pMasterReq);
    }
    else if ((pMasterReq -> u16Buffer_Len == 0U) && (pCurrent_msg->msg_flags & I2C_MSG_STOP) == 0U)
    {
        // no stop condition, mutex is lock, I2C is not idle
        pMasterReq->Curret_State &= ~ I2C_DW_CMD_SEND;
    }
    else
    {
        // Do nothing
    }
    return 0;
}

uint8 I2C_Master_Read_Poll(uint8 u8ChanIndex,volatile I2C_Msg_Type* pMsgs)
{
    uint32 data_ask_cmd =0U;
    int tx_empty;
    int rx_empty;
    uint8 cnt;
    uint8 rx_buffer_depth;
    uint8 tx_buffer_depth;
    uint32 RxFifo_Level;
    uint32 TxFifo_Level;
    uint16 I2C_WR_Timeout_Cnt = (uint16)I2C_RW_TIMEOUT_CNT;
    uint8  tmp_flag = 0U;
    volatile I2C_Msg_Type *pCurrent_msg = pMsgs;
    if(NULL_PTR == pMsgs)
    {
        return I2C_E_INVALID_POINTER;
    }
    tmp_flag = I2C_RequestData[u8ChanIndex].msg_Flag;
    I2C_RequestData[u8ChanIndex].pDataBuffer = pCurrent_msg->buf;
    I2C_RequestData[u8ChanIndex].u16Buffer_Len = (uint16)pCurrent_msg->len;
    I2C_RequestData[u8ChanIndex].msg_Flag = pCurrent_msg->msg_flags;
    I2C_RequestData[u8ChanIndex].u16Recv_Pending = 0U;
    I2C_RequestData[u8ChanIndex].RemainMsgSeq = 0;
    /* Need to RESTART if no stop flag in last write */
    if((tmp_flag & I2C_MSG_STOP) == 0U)
    {
        I2C_RequestData[u8ChanIndex].msg_Flag |= I2C_MSG_RESTART;
    }
    I2C_RequestData[u8ChanIndex].Curret_State &= ~(I2C_DW_CMD_SEND | I2C_DW_CMD_RECV);
    if ((I2C_RequestData[u8ChanIndex].msg_Flag & I2C_MSG_RW_MASK ) == I2C_MSG_READ)
    {
        I2C_RequestData[u8ChanIndex].Curret_State |= I2C_DW_CMD_RECV;
        I2C_RequestData[u8ChanIndex].request_bytes =I2C_RequestData[u8ChanIndex].u16Buffer_Len;
    }
    volatile I2C_Master_RequestType* pMasterReq = &I2C_RequestData[u8ChanIndex];
    /* No more bytes to request, so command queue is no longer needed */
    if(pMasterReq->request_bytes == 0U)
    {
        return I2C_E_INVALID_POINTER;
    }
    /*RX and TX depth is 16 in IP design*/
    rx_buffer_depth = 16;
    tx_buffer_depth = 16;

    RxFifo_Level = REG_READ32(I2C_RXFLR_ADDR32(u8ChanIndex));
    TxFifo_Level = REG_READ32(I2C_TXFLR_ADDR32(u8ChanIndex));

    /* How many bytes we can actually ask */
    rx_empty = (int)(rx_buffer_depth - RxFifo_Level - (pMasterReq->u16Recv_Pending));

    tx_empty = (int)(tx_buffer_depth - TxFifo_Level);
    // PRQA S 2880 ++
    if(rx_empty < 0)
    {
        /* RX FIFO expected to be full.So don't request any bytes, yet.*/
        return I2C_E_INVALID_BUFFER_SIZE;
    }
    // PRQA S 2880 --
    cnt = (uint8)MIN(rx_buffer_depth,pMasterReq->request_bytes);
    cnt = (uint8)MIN((uint8)MIN(tx_empty,rx_empty),cnt);
    while (cnt > 0U)
    {
        data_ask_cmd = I2C_DATA_CMD_CMD_MASK_U32; // CMD mask =1 ,master read command
        /* Send RESTART if needed */
        if(((pMasterReq -> msg_Flag) & I2C_MSG_RESTART) != 0U)
        {
            data_ask_cmd |= I2C_DATA_CMD_RESTART_MASK_U32;
            pMasterReq->msg_Flag &= ~(I2C_MSG_RESTART);
        }
        /* After receiving the last byte, send STOP if needed */
        if((pMasterReq->request_bytes == 1U) && ((pMasterReq -> msg_Flag) & I2C_MSG_STOP) != 0U)
        {
            data_ask_cmd |= I2C_DATA_CMD_STOP_MASK_U32;
        }

        REG_WRITE32(I2C_DATA_CMD_ADDR32(u8ChanIndex), data_ask_cmd);

        pMasterReq ->request_bytes--;
        pMasterReq->u16Recv_Pending++;
        cnt --;

        while ((boolean)FALSE == I2C_isReceiveFIFONotEmpty(u8ChanIndex))
        {
            I2C_WR_Timeout_Cnt --;
            if (I2C_WR_Timeout_Cnt == 0U)
            {
                return I2C_E_TIMEOUT;
            }
        }

        if(((boolean)TRUE == I2C_isReceiveFIFONotEmpty(u8ChanIndex)) && (pMasterReq->u16Recv_Pending > 0U))
        {
            *(pMasterReq->pDataBuffer) = (uint8)REG_READ32(I2C_DATA_CMD_ADDR32(u8ChanIndex));
            pMasterReq->pDataBuffer++;
            pMasterReq->u16Buffer_Len--;
            pMasterReq->u16Recv_Pending--;
            if(pMasterReq -> u16Buffer_Len == 0U)
            {
                break;
            }
        }
    }
    if(pMasterReq -> u16Buffer_Len ==0U)
    {
        pMasterReq->Curret_State &= ~ I2C_DW_CMD_RECV;
        I2C_WR_Timeout_Cnt = (uint16)I2C_RW_TIMEOUT_CNT;
        while ((boolean)TRUE == I2C_isActive(u8ChanIndex))
        {
            I2C_WR_Timeout_Cnt --;
            if (I2C_WR_Timeout_Cnt == 0U)
            {
                return I2C_E_TIMEOUT;
            }
        }
        I2C_MasterTransferComplete(u8ChanIndex,pMasterReq);
    }
    return 0;
}


#ifdef AXERA_I2C_2
ISR (I2C_Isr_2)
{
    I2C_MasterInterruptHandle(AXERA_I2C_2,&I2C_RequestData[AXERA_I2C_2]);
}
#endif

#ifdef AXERA_I2C_3
ISR (I2C_Isr_3)
{
    I2C_MasterInterruptHandle(AXERA_I2C_3,&I2C_RequestData[AXERA_I2C_3]);
}
#endif

#ifdef AXERA_I2C_10
ISR (I2C_Isr_10)
{
    I2C_MasterInterruptHandle(AXERA_I2C_10,&I2C_RequestData[AXERA_I2C_10]);
}
#endif

/* PRQA S 0404,2877,3415 -- */
#define I2C_STOP_SEC_CODE
/**
* @violates @ref I2C_DW_h_REF_1 #include statements in a file should only be preceded
* by other preprocessor directives or comments.
*
* @violates @ref I2C_DW_h_REF_3 Precautions shall be taken in order to prevent the contents
* of a header file being included twice.
*/
#include "I2c_MemMap.h"


#ifdef __cplusplus
}
#endif
