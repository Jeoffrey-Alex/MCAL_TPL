//PRQA S 1841,4542 EOF
/**
*   @file    CDD_Fcu_Hardware.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Fcu - High level part of FCU driver.
*   @details This file contains the functions defined by AutoSAR.
*
*   @addtogroup FCU
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : FCU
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
#ifdef PRODUCT_AUTOSAR
#include "Reg_eSys_Common.h"
#include "Reg_eSys_Mcu.h"
#include "StdRegMacros.h"
#include "Reg_eSys.h"
#include "core.h"
#else
#include "m57_chip_reg.h"
#include "irqchip.h"
#include "printf.h"
#endif
#include "Reg_eSys_Fcu.h"
#include "Fcu_Cfg.h"
#include "Fcu.h"
#include "Fcu_Ip.h"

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
#ifndef PRODUCT_AUTOSAR
#define AXERA_FCU_BASEADDR                   ((uint32)0x006C4000UL)
#define AXERA_TIMER32_11_BASEADDR            ((uint32)0x006CE000UL)
#define AXERA_GLB_AON_BASEADDR               ((uint32)0x006CF000UL)
#define GLB_AON_SAFETY_RST_CTRL_ADDR32()     (AXERA_GLB_AON_BASEADDR + (uint32)0x0CUL)
#define REG_READ32(addr) readl(addr)
#define REG_WRITE32(addr, val) writel(val, addr)
#endif

/*==================================================================================================
                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/

#define FCU_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref FCU_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"

static uint32 irq_mask[4] = {0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU};


#define FCU_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref FCU_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"

#define FCU_START_SEC_VAR_NO_INIT_UNSPECIFIED
/**
* @violates @ref FCU_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"
static struct {
    Fcu_HandlerPtrType handler;
    void *pdata;
} s_fcu_info[NR_FCUS];

#define FCU_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/**
* @violates @ref FCU_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"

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

#define FCU_START_SEC_CODE
/**
* @violates @ref FCU_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref FCU_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"

static inline void fcu_writel(uint32 value, uint32 offset)
{
#if (CDD_FCU_STL == STD_ON)
    Fcu_Stl_Wrback_Check(AXERA_FCU_BASEADDR + offset, value);
#else
    REG_WRITE32(AXERA_FCU_BASEADDR + offset, value);
#endif
}

static inline uint32 fcu_readl(uint32 offset)
{
    return REG_READ32(AXERA_FCU_BASEADDR + offset);
}

void fcu_trans_lock(uint32 lock)
{
    fcu_writel(lock != 0U ? 1U : (uint32)TRANS_LOCK__RSTVAL, TRANS_LOCK__ADDR);
}

void fcu_permnt_lock(void)
{
    fcu_writel(0xAAAAAAAAU, PERMNT_LOCK__ADDR);
}

void fcu_config_mode_enable(uint32 enable)
{
    if (enable != 0U)
        fcu_writel(OP__OP_NORMAL_TO_CONFIG__MASK, OP__ADDR);
    else
        fcu_writel(OP__OP_CONFIG_TO_NORMAL__MASK, OP__ADDR);
}

uint32 fcu_config_mode_is_enable(void)
{
    return (uint32)(fcu_readl(FAULT_FSM__ADDR) == 0x2U);
}

void fcu_config_mode_timeout_set(uint64 timeout)
{
    fcu_config_mode_enable(1);
    fcu_writel((uint32)(timeout & 0xFFFFFFFFU), CONFIG_TO_F0__ADDR);
    fcu_writel((uint32)((timeout >> 32)), CONFIG_TO_F1__ADDR);
    fcu_config_mode_enable(0);
}

uint64 fcu_config_mode_timeout_get(void)
{
    return fcu_readl(CONFIG_TO_F0__ADDR) | ((uint64)fcu_readl(CONFIG_TO_F1__ADDR) << 32);
}

void fcu_alarm_timeout_set(uint32 timeout)
{
    fcu_writel(timeout, ALARM_TO__ADDR);
}

uint32 fcu_alarm_timeout_get(void)
{
    return fcu_readl(ALARM_TO__ADDR);
}

#if 0
static inline uint64 fosu_timer_get(void)
{
    return fcu_readl(FOSU_TIMER_MAX_F0__ADDR) | ((uint64)fcu_readl(FOSU_TIMER_MAX_F1__ADDR) << 32);
}
#endif

void fcu_fosu_enable(uint32 enable)
{
    fcu_writel(enable != 0U ? 1U : 0U, FOSU__ADDR);
}

uint32 fcu_fosu_status_get(void)
{
    return fcu_readl(FOSU__ADDR);
}

void fcu_eout_config(uint32 enable, EOUT_PROTOCOL protocol,
                     uint32 reversal, uint32 tie_low, uint32 fast,
                     uint32 rate)
{
    uint32 data = 0;
    fcu_config_mode_enable(1);
    data  = enable << EOUT__EOUT_OPEN__POS; /* PRQA S 2985 */
    data |= ((uint32)protocol << EOUT__EOUT_PROT__POS);
    data |= reversal << EOUT__EOUT_REVERSAL__POS;
    data |= tie_low << EOUT__EOUT_ALL_LOW__POS;
    data |= fast << EOUT__EOUT_FAST_LOW__POS;
    data |= rate << EOUT__EOUT_TIMER_VAL__POS;
    fcu_writel(data , EOUT__ADDR);
    fcu_config_mode_enable(0);
}

void fcu_eout_get(uint32 *enable, EOUT_PROTOCOL *protocol,
                  uint32 *reversal, uint32 *tie_low, uint32 *fast,
                  uint32 *rate)
{
    uint32 data;
    data      = fcu_readl(EOUT__ADDR);
    *enable   = (uint32)EOUT__EOUT_OPEN__VAL(data); /*PRQA S 2985*/
    *protocol = (EOUT_PROTOCOL)EOUT__EOUT_PROT__VAL(data);
    *reversal = (uint32)EOUT__EOUT_REVERSAL__VAL(data);
    *tie_low  = (uint32)EOUT__EOUT_ALL_LOW__VAL(data);
    *fast     = (uint32)EOUT__EOUT_FAST_LOW__VAL(data);
    *rate     = (uint32)EOUT__EOUT_TIMER_VAL__VAL(data);
}

void fcu_sw_fault_set(uint32 falut_index, uint32 enable)
{
    uint32 data;
    data = fcu_readl(FAULT_SW_SAFETY__ADDR);
    data &= ~((uint32)1U << falut_index);
    fcu_writel(data | (enable << falut_index) , FAULT_SW_SAFETY__ADDR);
}

void fcu_fault_set_ncf(uint32 hw_code, uint32 value)
{
    uint32 reg_offset = (uint32)FAULT_ALARM0__ADDR + (hw_code / 32U) * 4U * 3U;
    uint32 shift = hw_code % 32U;
    fcu_config_mode_enable(1);
    uint32 data = fcu_readl(reg_offset);
    if (value != 0U)
        fcu_writel(data | BIT(shift), reg_offset);
    else
        fcu_writel(data & ~(BIT(shift)), reg_offset);
    fcu_config_mode_enable(0);
}

uint32 fcu_fault_get_ncf(uint32 hw_code)
{
    uint32 reg_offset = (uint32)FAULT_ALARM0__ADDR + (hw_code / 32U) * 4U * 3U;
    uint32 shift = hw_code % 32U;
    uint32 data = 0;
    fcu_config_mode_enable(1);
    data = fcu_readl(reg_offset);
    fcu_config_mode_enable(0);
    return (uint32)((data & BIT(shift)) != 0U);
}

void fcu_fault_set_disable(uint32 hw_code, uint32 value)
{
    uint32 reg_offset = (uint32)FAULT_MASK0__ADDR + (hw_code / 32U) * 4U * 3U;
    uint32 shift = hw_code % 32U;
    fcu_config_mode_enable(1);
    uint32 data = fcu_readl(reg_offset);
    if (value != 0U)
        fcu_writel(data | BIT(shift), reg_offset);
    else
        fcu_writel(data & ~(BIT(shift)), reg_offset);
    fcu_config_mode_enable(0);
}

uint32 fcu_fault_get_disable(uint32 hw_code)
{
    uint32 reg_offset = (uint32)FAULT_MASK0__ADDR + (hw_code / 32U) * 4U * 3U;
    uint32 shift = hw_code % 32U;
    uint32 data = 0;
    fcu_config_mode_enable(1);
    data = fcu_readl(reg_offset);
    fcu_config_mode_enable(0);
    return (uint32)((data & BIT(shift)) != 0U);
}

void fcu_fault_set_clear(uint32 hw_code, uint32 value)
{
    uint32 reg_offset = (uint32)FAULT_CLEAR0__ADDR + (hw_code / 32U) * 4U * 3U;
    uint32 shift = hw_code % 32U;
    fcu_config_mode_enable(1);
    uint32 data = fcu_readl(reg_offset);
    if (value != 0U)
        fcu_writel(data | BIT(shift), reg_offset);
    else
        fcu_writel(data & ~(BIT(shift)), reg_offset);
    fcu_config_mode_enable(0);
}

void fcu_fault_set_eout(uint32 hw_code, uint32 value)
{
    uint32 reg_offset = (uint32)FAULT_EOUT0__ADDR + (hw_code / 32U) * 4U * 3U;
    uint32 shift = hw_code % 32U;
    fcu_config_mode_enable(1);
    uint32 data = fcu_readl(reg_offset);
    if (value != 0U)
        fcu_writel(data | BIT(shift), reg_offset);
    else
        fcu_writel(data & ~(BIT(shift)), reg_offset);
    fcu_config_mode_enable(0);
}

uint32 fcu_fault_get_eout(uint32 hw_code)
{
    uint32 reg_offset = (uint32)FAULT_EOUT0__ADDR + (hw_code / 32U) * 4U * 3U;
    uint32 shift = hw_code % 32U;
    uint32 data = 0;
    fcu_config_mode_enable(1);
    data = fcu_readl(reg_offset);
    fcu_config_mode_enable(0);
    return (uint32)((data & BIT(shift)) != 0U);
}

void fcu_fault_set_nmi(uint32 hw_code, uint32 value)
{
    uint32 reg_offset =  (uint32)FAULT_NMI0__ADDR + (hw_code / 32U) * 4U * 3U;
    uint32 shift = hw_code % 32U;
    fcu_config_mode_enable(1);
    uint32 data = fcu_readl(reg_offset);
    if (value != 0U)
        fcu_writel(data | BIT(shift), reg_offset);
    else
        fcu_writel(data & ~(BIT(shift)), reg_offset);
    fcu_config_mode_enable(0);
}

uint32 fcu_fault_get_nmi(uint32 hw_code)
{
    uint32 reg_offset =  (uint32)FAULT_NMI0__ADDR + (hw_code / 32U) * 4U * 3U;
    uint32 shift = hw_code % 32U;
    uint32 data = 0;
    fcu_config_mode_enable(1);
    data = fcu_readl(reg_offset);
    fcu_config_mode_enable(0);
    return (uint32)((data & BIT(shift)) != 0U);
}

void fcu_fault_set_rst(uint32 hw_code, uint32 value)
{
    uint32 reg_offset = (uint32)FAULT_RSTQ0__ADDR + (hw_code / 32U) * 4U * 3U;
    uint32 shift = hw_code % 32U;
    fcu_config_mode_enable(1);
    uint32 data = fcu_readl(reg_offset);
    if (value != 0U)
        fcu_writel(data | BIT(shift), reg_offset);
    else
        fcu_writel(data & ~(BIT(shift)), reg_offset);
    fcu_config_mode_enable(0);
}

uint32 fcu_fault_get_rst(uint32 hw_code)
{
    uint32 reg_offset = (uint32)FAULT_RSTQ0__ADDR + (hw_code / 32U) * 4U * 3U;
    uint32 shift = hw_code % 32U;
    uint32 data = 0;
    fcu_config_mode_enable(1);
    data = fcu_readl(reg_offset);
    fcu_config_mode_enable(0);
    return (uint32)((data & BIT(shift)) != 0U);
}

void fcu_fault_set_mask(uint32 hw_code, uint32 value)
{
    uint32 reg_offset = (uint32)FAULT_DISABLE0__ADDR + (hw_code / 32U) * 4U * 3U;
    uint32 shift = hw_code % 32U;
    unsigned long irq_flags = 0;

    irq_flags = local_irq_save();
    fcu_config_mode_enable(1);
    uint32 data = fcu_readl(reg_offset);
    if (value != 0U) {
        irq_mask[hw_code / 32U] = irq_mask[hw_code / 32U] | BIT(shift);
        fcu_writel(data | BIT(shift), reg_offset);
    } else {
        irq_mask[hw_code / 32U] = irq_mask[hw_code / 32U] & ~BIT(shift);
        fcu_writel(data & ~(BIT(shift)), reg_offset);
    }
    fcu_config_mode_enable(0);
    local_irq_restore(irq_flags);
}

uint32 fcu_fault_get_mask(uint32 hw_code)
{
    return (irq_mask[hw_code / 32U] & BIT(hw_code % 32U)) == BIT(hw_code % 32U) ? 1U : 0U;
}

void fcu_fault_raw_info_get(uint64 *info_l, uint64 *info_h)
{
    *info_l = (uint64)fcu_readl(FAULT_INFO0__ADDR) | ((uint64)fcu_readl(FAULT_INFO1__ADDR) << 32);
    *info_h = (uint64)fcu_readl(FAULT_INFO2__ADDR) | ((uint64)fcu_readl(FAULT_INFO3__ADDR) << 32);
}

void fcu_fault_raw_info_show(void)
{
    uint64 info_l, info_h;
    fcu_fault_raw_info_get(&info_l, &info_h);
    printf("info_l: 0x%llx info_h: 0x%llx\n", info_l, info_h);
    printf("raw info 0: 0x%x 32: 0x%x 64: 0x%x 96: 0x%x\n",
           (uint32)(info_l), (uint32)(info_l >> 32),
           (uint32)(info_h), (uint32)(info_h >> 32));
}

void fcu_fault_info_get(uint64 *info_l, uint64 *info_h)
{
    *info_l = (uint64)((fcu_readl(FAULT_INFO0__ADDR)) & ~irq_mask[0]);
    *info_l |= (uint64)(fcu_readl(FAULT_INFO1__ADDR) & ~irq_mask[1]) << 32;
    *info_h = (uint64)((fcu_readl(FAULT_INFO2__ADDR)) & ~irq_mask[2]);
    *info_h |= (uint64)(fcu_readl(FAULT_INFO3__ADDR) & ~irq_mask[3]) << 32;
}

const char *fcu_fsm_get(void)
{
    uint32 fsm_index = 0;
    const char *fsm[] = {
        "unknow",
        "normal",
        "config",
        "unknow",
        "alarm",
        "unknow",
        "unknow",
        "unknow",
        "fault",
    };
    fsm_index = fcu_readl(FAULT_FSM__ADDR);
    if (fsm_index >= ARRAY_SIZE(fsm)) {
        fsm_index = ARRAY_SIZE(fsm) - 1U;
    }
    return fsm[fsm_index];
}

uint32 fcu_get_fsm_index(void)
{
    return fcu_readl(FAULT_FSM__ADDR);
}

uint32 fcu_status_get(void)
{
    return fcu_readl(DEBUG__ADDR);
}

void Fcu_FaultInject(uint32 HwCode)
{
    HwCode += 1U;
    // use triple-mode redundancy, must config {8'bX, 8'bX, 8'bX}
    fcu_writel(HwCode | HwCode << 8 | HwCode << 16, INJ_ERR__ADDR);
    fcu_writel(0, INJ_ERR__ADDR);
}

/**
* @brief   This function registers the FCU error handling function.
*
* @param[in] HwCode Number of FCU channel.
* @param[in] Handler of callback.
* @param[in] data of error private data, passed in when calling callback.
*
* @return   void
*
*/
void Fcu_RequestChannel(uint32 HwCode, Fcu_HandlerPtrType Handler, void *Data)
{
    fcu_config_mode_enable(1);
    fcu_fault_set_mask(HwCode, 1);
    fcu_fault_set_disable(HwCode, 1);
    s_fcu_info[HwCode].handler = Handler;
    s_fcu_info[HwCode].pdata = Data;
    Fcu_FaultForwardEnable(HwCode, 0);
    fcu_fault_set_disable(HwCode, 0);
    fcu_fault_set_mask(HwCode, 0);
    fcu_config_mode_enable(0);
}

void free_fcu(uint32 hw_code)
{
    fcu_fault_set_mask(hw_code, 1U);
    s_fcu_info[hw_code].handler = NULL_PTR;
    s_fcu_info[hw_code].pdata = NULL_PTR;
    fcu_config_mode_enable(1);
    fcu_fault_set_mask(hw_code, 1);
    fcu_fault_set_disable(hw_code, 0);
    fcu_config_mode_enable(0);
}

void fcu_alarm_timer_reset(void)
{
    fcu_writel(0x1, TIMER_RESET__ADDR);
}

static void fcu_common_handler(uint64 info, uint32 base)
{
    uint32 pos, hw_code;

    while (info != 0ULL) {
        fcu_writel(0, INJ_ERR__ADDR);
        pos = (uint32)ffs64(info);
        if (pos == 0U)
            break;
        hw_code = pos - 1U + base;
        fcu_fault_set_mask(hw_code, 1);
        if (s_fcu_info[hw_code].handler != NULL_PTR) {
            fcu_hal_handler((int)hw_code, s_fcu_info[hw_code].handler, s_fcu_info[hw_code].pdata);
            fcu_fault_set_clear(hw_code, 1);
            fcu_fault_set_mask(hw_code, 0);
        } else {
            printf("error: fcu %d is not handler!\n", hw_code);
            fcu_fault_set_mask(hw_code, 0);
        }
        info &= ~(1ULL << (pos - 1U));
    }
}

static void fcu_irq_nmi_handler(void)
{
    uint64 info_l, info_h;
    fcu_fault_info_get(&info_l, &info_h);
    fcu_common_handler(info_l, 0);
    fcu_common_handler(info_h, 64);
    fcu_alarm_timer_reset();
}

/**
 * @brief Handles the FCU (Flight Control Unit) interrupt request (IRQ).
 *
 * This function is the interrupt service routine (ISR) for the FCU IRQ. It delegates the handling
 * of the interrupt to the `fcu_irq_nmi_handler()` function, which is responsible for processing
 * non-maskable interrupt (NMI) events specific to the FCU.
 *
 * @note This function does not take any parameters and does not return any value.
 * @note This function is typically called by the hardware interrupt controller when an FCU IRQ occurs.
 *
 * @return void
 */
void Fcu_Irq_Handler(void)
{
    fcu_irq_nmi_handler();
}

/**
 * @brief Handles the Non-Maskable Interrupt (NMI) for the FCU (Flight Control Unit).
 *
 * This function is the interrupt service routine (ISR) for the NMI. It calls the
 * `fcu_irq_nmi_handler()` function to process the NMI event. This function is
 * typically invoked by the hardware when an NMI occurs.
 *
 * @note This function does not take any parameters and does not return any value.
 *
 * @return void
 *
 * @see fcu_irq_nmi_handler()
 */
void Fcu_Nmi_Handler(void)
{
    fcu_irq_nmi_handler();
}

void fcu_init(void)
{
    uint32 data;
#if (CDD_FCU_STL == STD_ON)
    Std_ReturnType ret;
#endif

    fcu_writel(0, INJ_ERR__ADDR);
    fcu_config_mode_timeout_set(FCU_CONFIG_TIMEOUT_VALUE);
    fcu_config_mode_enable(1);
    fcu_writel(0x00BB0000U, FOSU_TIMER_MAX_F0__ADDR);
    fcu_writel(0, FOSU_TIMER_MAX_F1__ADDR);
    fcu_config_mode_enable(0);
    fcu_config_mode_enable(1);
    // enable fosu
    fcu_fosu_enable(1);
    fcu_alarm_timeout_set(FCU_ALARM_TIMEOUT_VALUE);
    fcu_config_mode_enable(0);
    // eout config
    fcu_eout_config(FCU_EOUT_ENABLE, FCU_EOUT_PROTOCOL, FCU_EOUT_REVERSAL, FCU_EOUT_TIE_LOW, FCU_EOUT_FAST_MODE, FCU_EOUT_RATE_VALUE);
    fcu_config_mode_enable(1);
    // enable all fault interrput
    fcu_writel(0x0, FAULT_MASK0__ADDR);
    fcu_writel(0x0, FAULT_MASK1__ADDR);
    fcu_writel(0x0, FAULT_MASK2__ADDR);
    fcu_writel(0x0, FAULT_MASK3__ADDR);
    // mask all fault interrput
    fcu_writel(0xFFFFFFFFU, FAULT_DISABLE0__ADDR);
    fcu_writel(0xFFFFFFFFU, FAULT_DISABLE1__ADDR);
    fcu_writel(0xFFFFFFFFU, FAULT_DISABLE2__ADDR);
    fcu_writel(0xFFFFFFFFU, FAULT_DISABLE3__ADDR);
    fcu_config_mode_enable(0);
    // clear all fault
    fcu_writel(0xFFFFFFFFU, FAULT_CLEAR0__ADDR);
    fcu_writel(0xFFFFFFFFU, FAULT_CLEAR1__ADDR);
    fcu_writel(0xFFFFFFFFU, FAULT_CLEAR2__ADDR);
    fcu_writel(0xFFFFFFFFU, FAULT_CLEAR3__ADDR);

    // config aon_top reset_en
    data = REG_READ32(GLB_AON_SAFETY_RST_CTRL_ADDR32());
    data = data | BIT(ABORT_FOSU_EN_OFFSET) | BIT(ABORT_FCU_EN_OFFSET);
    REG_WRITE32(GLB_AON_SAFETY_RST_CTRL_ADDR32(), data);
#if (CDD_FCU_STL == STD_ON)
    ret = Fcu_StlInit(AXERA_FCU_BASEADDR);
    if (ret != 0U) {
        printf("fcu stl init fail\n");
    }
#endif
#ifndef PRODUCT_AUTOSAR
    request_irq(FCU_IRQ, Fcu_Irq_Handler);
    enable_irq(FCU_IRQ);
    request_irq(FCU_NMI_IRQ, Fcu_Nmi_Handler);
    enable_irq(FCU_NMI_IRQ);
#endif
}


#define FCU_STOP_SEC_CODE
/**
* @violates @ref FCU_C_REF_1 Violates MISRA 2004 Advisory Rule 19.1, Only preprocessor statements
*                and comments before "#include"
* @violates @ref FCU_C_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
*                MemMap.h
*/
#include "Fcu_MemMap.h"

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/

#define FCU_START_SEC_CODE
/**
* @violates @ref FCU_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref FCU_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"


#define FCU_STOP_SEC_CODE
/**
* @violates @ref FCU_C_REF_1 Violates MISRA 2004 Advisory Rule 19.1, Only preprocessor statements
*                and comments before "#include"
* @violates @ref FCU_C_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
*                MemMap.h
*/
#include "Fcu_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
