/**
*   @file    CDD_ClkMnr.c
*   @version 1.0.0
*
*   @brief   AUTOSAR ClkMnr - High level part of CLKMNR driver.
*   @details This file contains the functions defined by AutoSAR.
*
*   @addtogroup CLKMNR
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : CLKMNR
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
extern "C"
{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Reg_eSys_Common.h"
#include "Reg_eSys_Mcu.h"
#include "Reg_eSys.h"
#include "StdRegMacros.h"
#include "Fcu.h"
#include "ClkMnr.h"
#include "ClkMnr_Cfg.h"
#include "McalLib.h"


/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

#define USEC_PER_SEC                1000000L
#define SAFETY_CLK_MNR_IRQ          107U
#define SAMPLE_CNT_MIX              10U

#define MONITOR_CTRL                0x0
#define SAMPLE_THRESHOLD            0x4
#define MONITOR_THRESHOLD           0x8
#define DEBOUNCE_CTRL               0xC
#define MONITOR_STATUS              0x10
#define INT_MASK                    0x14
#define INT_CLR                     0x18
#define INT_RAW                     0x1C
#define INT_STA                     0x20
#define MONITOR_CLOCK_DOMAIN        0x24
#define MONITOR_ENABLE              0x28
#define MONITOR_SCLK_STATE          0x2C

#define MNR_EN                      0U
#define MONITOR_CNT_HIGH_OFFSET     16U
#define MONITOR_CNT_LOW_OFFSET      0U
#define DEBOUNCE_MODE_OFFSET        4U
#define DEBOUNCE_NUM_OFFSET         0U
#define MONITOR_CNT_OVERFLOW_OFFSET 0U

#define SAMPLE_CNT_TH_MASK          0XFFFFU

/*==================================================================================================
                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
                                       GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
                                       LOCAL FUNCTIONS
==================================================================================================*/

#define CLKMNR_START_SEC_CODE
/**
* @violates @ref CLKMNR_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref CLKMNR_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "ClkMnr_MemMap.h"

static inline void ClkMnr_Writel(uint32 Value, uint32 Offset)
{
    REG_WRITE32(AXERA_CLK_MONITOR_1_BASEADDR + Offset, Value);
}

static inline uint32 ClkMnr_Readl(uint32 Offset)
{
    return REG_READ32(AXERA_CLK_MONITOR_1_BASEADDR + Offset);
}

static sint32 ClkMnr_ConfigWithMargin(uint32 sample_cnt, uint32 rate, uint32 low_margin, uint32 high_margin,
                uint32 debounce_mode, uint32 debounce_num)
{
    uint32 monitor_cnt;
    uint32 margin;

    // TODO: do_div
    if ((sample_cnt > SAMPLE_CNT_TH_MASK) || (sample_cnt < SAMPLE_CNT_MIX) || rate == 0U) {
        #if (CLK_MNR_DEBUG == STD_ON)
        printf("period us config error!\n");
        #endif
        return -1;
    }
    if (CLK_MNR_SAMPLE_RATE < rate) {
        monitor_cnt = (uint32)((float)rate / (float)CLK_MNR_SAMPLE_RATE * (float)sample_cnt);
        margin = rate / CLK_MNR_SAMPLE_RATE;
    } else {
        monitor_cnt = sample_cnt / (CLK_MNR_SAMPLE_RATE / rate);
        margin = CLK_MNR_SAMPLE_RATE / rate;
    }
    if ((rate % CLK_MNR_SAMPLE_RATE) != 0U || (CLK_MNR_SAMPLE_RATE % rate) != 0U)
        margin += 5U;
    margin = 2U * margin;
    if ((monitor_cnt < (margin + low_margin))
        || ((monitor_cnt + (margin + high_margin)) > SAMPLE_CNT_TH_MASK)) {
    #if (CLK_MNR_DEBUG == STD_ON)
        printf("clk monitor Out of range, monitor_cnt: 0x%x margin: 0x%x\n", monitor_cnt, margin);
    #endif
        return -1;
    }

    ClkMnr_Writel(0, MONITOR_CTRL);
    ClkMnr_Writel(sample_cnt, SAMPLE_THRESHOLD);
    /*PRQA S 2985 ++*/
    ClkMnr_Writel(((monitor_cnt - margin + low_margin) << MONITOR_CNT_LOW_OFFSET) \
                   | ((monitor_cnt + margin + high_margin) << MONITOR_CNT_HIGH_OFFSET),
                   MONITOR_THRESHOLD);

    ClkMnr_Writel(debounce_num << DEBOUNCE_NUM_OFFSET
                   | debounce_mode << DEBOUNCE_MODE_OFFSET,
                   DEBOUNCE_CTRL);
    /*PRQA S 2985 --*/
    ClkMnr_Writel(0xFFFF, INT_MASK);
    return 0;
}

static void ClkMnr_WaitIdle(void)
{
    while(ClkMnr_Readl(MONITOR_SCLK_STATE) != 0U);
}

void ClkMnr_Enable(uint32 enable)
{
    if (enable != 0U) {
        ClkMnr_Writel(1, MONITOR_ENABLE);
        ClkMnr_Writel(BIT(MNR_EN), MONITOR_CTRL);
    } else {
        ClkMnr_Writel(0, MONITOR_ENABLE);
        ClkMnr_Writel(0, MONITOR_CLOCK_DOMAIN);   /*PRQA S 2987 */
        ClkMnr_WaitIdle();
        ClkMnr_Writel(1, MONITOR_CLOCK_DOMAIN);   /*PRQA S 2987 */
        ClkMnr_Writel(0, MONITOR_ENABLE);
    }
}
void ClkMnr_Suspend(void)
{
    ClkMnr_Enable(0U);
}

void ClkMnr_Resume(void)
{
    ClkMnr_Writel(0x1, INT_CLR);
    ClkMnr_Enable(1U);
}

__attribute__((__weak__)) void ClkMnr_Notification(void) /*PRQA S 3408 */
{
#if (CLK_MNR_DEBUG == STD_ON)
    printf("clk monitor Notification\n");
#endif
    return ;
}

static sint32 ClkMnr_FcuHandler(uint32 hw_code, void *pdata)
{
    uint32 int_status = ClkMnr_Readl(INT_STA);

    if (int_status == 0U) {
#if (CLK_MNR_DEBUG == STD_ON)
        printf("clk monitor interrupt error\n");
#endif
        return 0;
    }

    if ((ClkMnr_Readl(MONITOR_STATUS) & BIT(MONITOR_CNT_OVERFLOW_OFFSET)) !=  BIT(MONITOR_CNT_OVERFLOW_OFFSET)) {
#if (CLK_MNR_DEBUG == STD_ON)
        printf("clk monitor overflow error\n");
#endif
    }
    ClkMnr_Enable(0);
    ClkMnr_Writel(0x1, INT_CLR);
    ClkMnr_Enable(1);
#if (CDD_CLKMNR_STL == STD_ON)
    ClkMnrErrorReport();
#endif
    ClkMnr_Notification();

    return 0;
}


#define CLKMNR_STOP_SEC_CODE
/**
* @violates @ref CLKMNR_C_REF_1 Violates MISRA 2004 Advisory Rule 19.1, Only preprocessor statements
*                and comments before "#include"
* @violates @ref CLKMNR_C_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
*                MemMap.h
*/
#include "ClkMnr_MemMap.h"

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/

#define CLKMNR_START_SEC_CODE
/**
* @violates @ref CLKMNR_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref CLKMNR_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "ClkMnr_MemMap.h"

/**
* @brief   This function configures the monitored clock frequency.
*
* @param[in] HwCode Number of Monitor clock frequency.
*
* @return   void
*
*/
void ClkMnr_ConfigRate(uint32 Rate)
{
    uint32 sample_cnt;
    sint32 ret;

    if (CLK_MNR_SAMPLE_RATE > Rate)
        sample_cnt = CLK_MNR_SAMPLE_RATE / Rate;
    else
        sample_cnt = Rate / CLK_MNR_SAMPLE_RATE;
    sample_cnt = SAMPLE_CNT_TH_MASK / (sample_cnt * 2U);

    ret = ClkMnr_ConfigWithMargin(sample_cnt, Rate,
                            CLK_MNR_LOW_MARGIN, CLK_MNR_HIGH_MARGIN,
                            CLK_MNR_DEBOUNCE_MODE, CLK_MNR_DEBOUNCE_TIME);
#if (CLK_MNR_DEBUG == STD_ON)
    if (ret != 0) {
        printf("ClkMnr config error!\n");
    }
#endif
    ClkMnr_Enable(1);
}

/**
* @brief   This function configures the monitored clock source.
*
* @param[in] HwCode Number of Monitor clock source.
*
* @return   void
*
*/
void ClkMnr_ConfigSource(uint32 Sel)
{
    uint32 rate[] = {
        CLK_MNR_MONITOR_CLK0_RATE,
        CLK_MNR_MONITOR_CLK1_RATE,
        CLK_MNR_MONITOR_CLK2_RATE,
        CLK_MNR_MONITOR_CLK3_RATE,
        CLK_MNR_MONITOR_CLK4_RATE,
    };

    ClkMnr_Enable(0);
    REG_WRITE32(GLB_AON_CLK_AUX_ADDR32(), BIT(0) | (Sel << 1));
    ClkMnr_ConfigRate(rate[Sel]);
}

/**
* @brief   This function initializes the clock monitor.
*
* @return        void
*/
void ClkMnr_Init(void)
{
    // RST release must be done before clk is turned on
    REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_3_ADDR32(), SW_RST_3_SAFETY_CLK_MNR_SW_PRST_MASK_U32);

    REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_3_ADDR32(), CLK_G_EB_3_PCLK_SAFETY_CLK_MNR_EB_MASK_U32);

    ClkMnr_ConfigSource(CLK_MNR_SEL);

    Fcu_RequestChannel(SAFETY_CLK_MNR_IRQ, ClkMnr_FcuHandler, NULL_PTR);
}

#define CLKMNR_STOP_SEC_CODE
/**
* @violates @ref CLKMNR_C_REF_1 Violates MISRA 2004 Advisory Rule 19.1, Only preprocessor statements
*                and comments before "#include"
* @violates @ref CLKMNR_C_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
*                MemMap.h
*/
#include "ClkMnr_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */

