/**
*   @file    CDD_Ecm.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Ecm - High level part of ECM driver.
*   @details This file contains the functions defined by AutoSAR.
*
*   @addtogroup ECM
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : ECM
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/
// PRQA S 4434,4559,4434,3344,4461,4542,4543,3200 EOF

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
#include "Ecm.h"
#include "Ecm_Cfg.h"
#include "Det.h"
#include "McalLib.h"
#include "Diag.h"
#include "Diag_Cfg.h"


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

#define ECM_FAULT_A_IRQ                   83U
#define ECM_FAULT_B_IRQ                   84U

#define FAULT_A_INDEX                     0x0U
#define FAULT_B_INDEX                     0x204U
#define FAULT_A_INFO0                     0x4U
#define FAULT_B_INFO0                     0x208U
#define CHAN0_CTRL                        0x408U
#define CORRECTABLE_ERR_MASK_SHIFT        0U
#define CORRECTABLE_ERR_CLEAR_SHIFT       1U
#define CORRECTABLE_ERR_FAULT_SEL_SHIFT   2U
#define UNCORRECTABLE_ERR_MASK_SHIFT      3U
#define UNCORRECTABLE_ERR_CLEAR_SHIFT     4U
#define UNCORRECTABLE_ERR_FAULT_SEL_SHIFT 5U
#define INJECT_ERR_ENABLE_SHIFT           6U
#define INJECT_ERR_MASK_SHIFT             7U
#define INJECT_ERR_CLEAR_SHIFT            8U
#define INJECT_ERR_FAULT_SEL_SHIFT        9U
#define CORRECTABLE_COUNTER_SEL_SHIFT     10U

#define CORRECTABLE_COUNTER_OPEN_SHIFT    0U
#define OVER_CORRECT_ERR_MASK_SHIFT       1U
#define OVER_CORRECT_ERR_CLR_SHIFT        2U
#define OVER_CORRECT_ERR_FAULT_SEL_SHIFT  3U
#define CORRECT_THRESHOLD                 4U
#define CORRECT_THRESHOLD_MASK            0x2fU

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

#define ECM_START_SEC_CODE
/**
* @violates @ref ECM_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref ECM_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Ecm_MemMap.h"


#define ECM_STOP_SEC_CODE
/**
* @violates @ref ECM_C_REF_1 Violates MISRA 2004 Advisory Rule 19.1, Only preprocessor statements
*                and comments before "#include"
* @violates @ref ECM_C_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
*                MemMap.h
*/
#include "Ecm_MemMap.h"

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/

#define ECM_START_SEC_CODE
/**
* @violates @ref ECM_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref ECM_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Ecm_MemMap.h"

static inline void Ecm_Writel(uint32 Value, uint32 Offset)
{
#if (CDD_ECM_STL == STD_ON)
    Ecm_Stl_Wrback_Check(AXERA_ECM_8_BASEADDR + Offset, Value);
#else
    REG_WRITE32(AXERA_ECM_8_BASEADDR + Offset, Value);
#endif
}

static inline uint32 Ecm_Readl(uint32 Offset)
{
    return REG_READ32(AXERA_ECM_8_BASEADDR + Offset);
}

/**
* @brief   This function Inject hardware errors
*
* @param[in] HwCode Number of ECM channel.
*
* @return   void
*
*/
void Ecm_FaultInject(uint32 Hw_Code)// PRQA S 1330
{
    uint32 data;
    uint32 chan = Hw_Code;
    if (chan == 0U) {
        return;
    }
    data = Ecm_Readl(CHAN0_CTRL + chan * 4U);
    Ecm_Writel(data | BIT(INJECT_ERR_ENABLE_SHIFT), CHAN0_CTRL + chan * 4U);
    Ecm_Writel(data & ~BIT(INJECT_ERR_ENABLE_SHIFT), CHAN0_CTRL + chan * 4U);
}

static void Ecm_FaultMaskSet(uint32 Hw_Code, uint32 Mask)
{
    uint32 chan, data, index;

    chan = Hw_Code / 2U;

    data = Ecm_Readl(CHAN0_CTRL + chan * 4U);
    if (chan == 0U) {
        index = OVER_CORRECT_ERR_MASK_SHIFT;
    } else {
        index = Hw_Code % 2U ? UNCORRECTABLE_ERR_MASK_SHIFT : CORRECTABLE_ERR_MASK_SHIFT;
    }
    if (Mask != 0U)
        data &= ~BIT(index);
    else
        data |= BIT(index);
    Ecm_Writel(data, CHAN0_CTRL + chan * 4U);
}

static void Ecm_IrqMask(uint32 Hw_Irq)
{
    Ecm_FaultMaskSet(Hw_Irq, 1);
}

static void Ecm_IrqUnmask(uint32 Hw_Irq)
{
    Ecm_FaultMaskSet(Hw_Irq, 0);
}

static void Ecm_FaultClear(uint32 hw_irq)
{
    uint32 chan, data, index;

    chan = hw_irq / 2U;

    data = Ecm_Readl(CHAN0_CTRL + chan * 4U);
    if (chan == 0U) {
        index = OVER_CORRECT_ERR_CLR_SHIFT;
    } else {
        index = hw_irq % 2U ? UNCORRECTABLE_ERR_CLEAR_SHIFT : CORRECTABLE_ERR_CLEAR_SHIFT;
    }
    data |= BIT(index);
    data |= BIT(INJECT_ERR_CLEAR_SHIFT);
    data &= ~BIT(INJECT_ERR_ENABLE_SHIFT);
    Ecm_Writel(data, CHAN0_CTRL + chan * 4U);
    data &= ~BIT(INJECT_ERR_CLEAR_SHIFT);
    data &= ~BIT(index);
    Ecm_Writel(data, CHAN0_CTRL + chan * 4U);
}

static void Ecm_SetFaultAb(uint32 hw_irq, uint32 fault_ab)
{
    uint32 chan, data, index;

    chan = hw_irq / 2U;

    data = Ecm_Readl(CHAN0_CTRL + chan * 4U);
    if (chan == 0U) {
        index = OVER_CORRECT_ERR_FAULT_SEL_SHIFT;
        data |= BIT(CORRECTABLE_COUNTER_OPEN_SHIFT);
    } else {
        index = hw_irq % 2U ? UNCORRECTABLE_ERR_FAULT_SEL_SHIFT : CORRECTABLE_ERR_FAULT_SEL_SHIFT;
        data &= ~BIT(INJECT_ERR_FAULT_SEL_SHIFT);
        data |= BIT(INJECT_ERR_MASK_SHIFT);
    }
    data &= ~BIT(index);
    data |= fault_ab << index;
    Ecm_Writel(data, CHAN0_CTRL + chan * 4U);
}

/* ===================================  interrupt  ======================================================== */

static void Ecm_FaultHandler(uint32 fault_base, uint32 fault_index)
{
    uint32 reg_addr;
    uint32 data, pos, chan_base, chan, i;
#if (ECM_DEBUG == STD_ON)
    printf("fault_index: 0x%x\n", fault_index);
#endif
    while (fault_index != 0U) {
        pos = ffs32(fault_index);
        if (pos == 0U)
            break;
        /*
         * because bit0 -> chn0 - chn31 ==== 1bit -> 32chan
         * info0 -> chan0 - chn7 === 1info -> 8chan
         * so 1bit -> 4info
        */
        reg_addr = fault_base + (pos - 1U) * 4U * 4U;
        chan_base = (pos - 1U) * 32U;
        // read info
        for (i = 0; i < 4U; i++) {
            chan = chan_base + i * 8U;
            data = Ecm_Readl((reg_addr + i * 4U));
            while (data != 0U) {
                if (data & BIT(2)) {
                    data = data | BIT(0) | BIT(1);
                }
                if (data & BIT(0)) {
                    if (Ecm_SafetyConfigType[chan * 2U].pHandler) {
                        Ecm_IrqMask(chan * 2U);
                        Ecm_SafetyConfigType[chan * 2U].pHandler(chan * 2U, Ecm_SafetyConfigType[chan * 2U].pData);
                        Ecm_FaultClear(chan * 2U);
                        Ecm_IrqUnmask(chan * 2U);
                    } else {
#if (ECM_DEBUG == STD_ON)
                        printf("error: ecm %d is not handler!\n", chan * 2U);
#endif
                    }
                }
                if (data & BIT(1)) {
                    if (Ecm_SafetyConfigType[chan * 2U + 1U].pHandler) {
                        Ecm_IrqMask(chan * 2U + 1U);
                        Ecm_SafetyConfigType[chan * 2U + 1U].pHandler(chan * 2U + 1U, Ecm_SafetyConfigType[chan * 2U + 1U].pData);
                        Ecm_FaultClear(chan * 2U + 1U);
                        Ecm_IrqUnmask(chan * 2U + 1U);
                    } else {
#if (ECM_DEBUG == STD_ON)
                        printf("error: ecm %d is not handler!\n", chan * 2U + 1U);
#endif
                    }
                }
                data = data >> 4;
                chan++;
            }
        }

        fault_index &= ~(1ULL << (pos - 1U));
    }
}

static sint32 Ecm_FaultAIrqHandler(uint32 hw_code, void *pdata)
{
    Ecm_FaultHandler(FAULT_A_INFO0, Ecm_Readl(FAULT_A_INDEX));

    return 0;
}

static sint32 Ecm_FaultBIrqHandler(uint32 hw_code, void *pdata)
{
    Ecm_FaultHandler(FAULT_B_INFO0, Ecm_Readl(FAULT_B_INDEX));

    return 0;
}

static void Ecm_DebounceInit(uint32 enable, uint32 threshold)
{
    uint32 data;

    data = Ecm_Readl(CHAN0_CTRL);
    if (enable != 0U)
        data |= BIT(CORRECTABLE_COUNTER_OPEN_SHIFT);
    else
        data &= ~BIT(CORRECTABLE_COUNTER_OPEN_SHIFT);
    data &= (CORRECT_THRESHOLD_MASK << CORRECT_THRESHOLD);
    data |= (threshold << CORRECT_THRESHOLD);
    Ecm_Writel(data, CHAN0_CTRL);

}

static void Ecm_FaultDebounceSet(uint32 hw_irq, uint32 enable)
{
    uint32 chan, data;

    chan = hw_irq;

    data = Ecm_Readl(CHAN0_CTRL + chan * 4U);
    if (chan == 0U) {
        return ;
    }
    if (enable != 0U)
        data |= BIT(CORRECTABLE_COUNTER_SEL_SHIFT);
    else
        data &= ~BIT(CORRECTABLE_COUNTER_SEL_SHIFT);
    Ecm_Writel(data, CHAN0_CTRL + chan * 4U);
}


static void Ecm_Request(uint32 hw_code, uint32 uncorrectable, uint32 fault_ab, Ecm_HandlerPtrType handler, void *pdata)
{
    Ecm_IrqMask(hw_code * 2U + uncorrectable);
    Ecm_SetFaultAb(hw_code * 2U + uncorrectable, fault_ab);
    Ecm_SafetyConfigType[hw_code * 2U + uncorrectable].pHandler = handler;
    Ecm_SafetyConfigType[hw_code * 2U + uncorrectable].pData = pdata;
    Ecm_IrqUnmask(hw_code * 2U + uncorrectable);
}

/**
* @brief   This function registers the ECM error handling function.
*
* @param[in] HwCode Number of ECM channel.
* @param[in] Uncorrectable Number of ECM is Uncorrectable.
* @param[in] Handler of callback.
* @param[in] data of error private data, passed in when calling callback.
*
* @return   void
*
*/
void Ecm_RequestChannel(uint32 HwCode, uint32 Uncorrectable, Ecm_HandlerPtrType Handler, void *Data)
{
    Ecm_ChannelConfigType *config = &Ecm_SafetyConfigType[HwCode * 2U + Uncorrectable];
    Ecm_Request(HwCode, Uncorrectable, config->u8SelChannelB, Handler, Data);
    if (Uncorrectable == 0U) {
        Ecm_FaultDebounceSet(HwCode, config->u8DebounceEnable);
    }
}

static sint32 Ecm_DefaultHandler(uint32 hw_code, void *pdata)
{
#if (ECM_DEBUG == STD_ON)
	printf("ecm chan %d:%d(%s) not have handler\n", hw_code / 2U, hw_code % 2U, Ecm_SafetyConfigType[hw_code].pName);
#endif
    return 0;
}

/**
* @brief   This function initializes the ECM.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*/
uint32 Ecm_Init(void)
{
    Ecm_DebounceInit(1, Ecm_SafetyDebounceTimes);
    Fcu_RequestChannel(ECM_FAULT_A_IRQ, Ecm_FaultAIrqHandler, NULL_PTR);
    Fcu_RequestChannel(ECM_FAULT_B_IRQ, Ecm_FaultBIrqHandler, NULL_PTR);
    for (uint32 i = 0; i < Ecm_SafetyConfigCount; i++) {
        Ecm_Request(i, 0, 0, Ecm_DefaultHandler, NULL_PTR);
        Ecm_Request(i, 1, 0, Ecm_DefaultHandler, NULL_PTR);
    }
#if (CDD_ECM_STL == STD_ON)
    Ecm_StlInit(AXERA_ECM_8_BASEADDR);
#endif

    return 0;
}

#define ECM_STOP_SEC_CODE
/**
* @violates @ref ECM_C_REF_1 Violates MISRA 2004 Advisory Rule 19.1, Only preprocessor statements
*                and comments before "#include"
* @violates @ref ECM_C_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
*                MemMap.h
*/
#include "Ecm_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */

