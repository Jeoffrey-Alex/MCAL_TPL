//PRQA S 0292,0816,2986,3408,0776,1840 EOF
/**
*   @file    CDD_Fcu_Stl.c
*   @version 1.0.0
*
*   @brief   AUTOSAR FCU - High level part of Fcu driver.
*   @details This file contains the functions defined by AutoSAR.
*
*   @addtogroup FCU
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 CDD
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
#include <stdint.h>
#ifdef PRODUCT_AUTOSAR
#include <Mcal.h>
#include "Reg_eSys_Common.h"
#include "StdRegMacros.h"
#include "Reg_eSys.h"
#include "Spinlock.h"
#include "McalLib.h"
#else
#include "printf.h"
#include "cmn.h"
#include "fusa.h"
#endif
#include "Ecm.h"
#include "Reg_eSys_Fcu.h"
#include "Fcu_Cfg.h"
#include "Fcu_Ip.h"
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

struct stl_register_info {
    uint32 offset;
    uint32 valid_mask;
    uint32 val;
    uint8 need_rback_check;
    uint8 need_cycle_check;
};

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

#define STL_REG_DECLARE(_offset, _mask, _rback, _cycle)       \
            { .offset = (uint32)(_offset), .valid_mask = (uint32)(_mask), .need_rback_check = (uint8)(_rback), .need_cycle_check = (uint8)(_cycle) }

#ifndef PRODUCT_AUTOSAR
#define REG_READ32(addr) readl(addr)
#define REG_WRITE32(addr, val) writel(val, addr)
#endif
#define FCU_REG_ECC_CHANNEL 3U

#define CPU_SYS_CORE0_ERR      0U
#define CPU_SYS_CORE0_FAULT    1U
#define CPU_SYS_CORE1_ERR      2U
#define CPU_SYS_CORE1_FAULT    3U
#define CPU_SYS_CORE2_ERR      4U
#define CPU_SYS_CORE2_FAULT    5U
#define CPU_SYS_CORE3_ERR      6U
#define CPU_SYS_CORE3_FAULT    7U
#define CPU_SYS_CLUSTER_ERR    8U
#define CPU_SYS_CLUSTER_FAULT  9U
#define MAIN_TOP_PLL_LOSE_LOCK 62U
#define FCU_CFG_TIMEOUT        104U

/*==================================================================================================
                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/
#define FCU_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref FCU_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref FCU_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"

static struct stl_register_info fcu_check_regs[] = {
    //STL_REG_DECLARE(SW_DATA0__ADDR,          SW_DATA0__ALL1, STD_ON, STD_ON),
    //STL_REG_DECLARE(SW_DATA1__ADDR,          SW_DATA1__ALL1, STD_ON, STD_ON),
    //STL_REG_DECLARE(SW_DATA2__ADDR,          0xFFFFFFFFU, STD_ON, STD_ON),
    //STL_REG_DECLARE(SW_DATA3__ADDR,          0xFFFFFFFFU, STD_ON, STD_ON),
    //STL_REG_DECLARE(SW_DATA4__ADDR,          0xFFFFFFFFU, STD_ON, STD_ON),
    //STL_REG_DECLARE(SW_DATA5__ADDR,          0xFFFFFFFFU, STD_ON, STD_ON),
    //STL_REG_DECLARE(SW_DATA6__ADDR,          0xFFFFFFFFU, STD_ON, STD_ON),
    //STL_REG_DECLARE(SW_DATA7__ADDR,          0xFFFFFFFFU, STD_ON, STD_ON),
    STL_REG_DECLARE(FOSU__ADDR,              0x1U,            STD_ON, STD_ON),
    STL_REG_DECLARE(TRANS_LOCK__ADDR,        0xFU,            STD_ON, STD_ON),
    STL_REG_DECLARE(FAULT_SW_SAFETY__ADDR,   0xFFU,           STD_ON, STD_ON),
    STL_REG_DECLARE(INJ_ERR__ADDR,           0xFFFFFFU,       STD_OFF, STD_OFF),
    // STL_REG_DECLARE(FAULT_MASK0__ADDR,       0xFFFFFFFFU,     STD_ON, STD_ON),
    // STL_REG_DECLARE(FAULT_MASK1__ADDR,       0xFFFFFFFFU,     STD_ON, STD_ON),
    // STL_REG_DECLARE(FAULT_MASK2__ADDR,       0xFFFFFFFFU,     STD_ON, STD_ON),
    // STL_REG_DECLARE(FAULT_MASK3__ADDR,       0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(CONFIG_TO_F0_SET__ADDR,  0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(CONFIG_TO_F1__ADDR,      0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FAULT_ALARM0__ADDR,      0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FAULT_ALARM1__ADDR,      0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FAULT_ALARM2__ADDR,      0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FAULT_ALARM3__ADDR,      0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FAULT_DISABLE0__ADDR,    0xFFFFFFFFU,     STD_OFF, STD_OFF),
    STL_REG_DECLARE(FAULT_DISABLE1__ADDR,    0xFFFFFFFFU,     STD_OFF, STD_OFF),
    STL_REG_DECLARE(FAULT_DISABLE2__ADDR,    0xFFFFFFFFU,     STD_OFF, STD_OFF),
    STL_REG_DECLARE(FAULT_DISABLE3__ADDR,    0xFFFFFFFFU,     STD_OFF, STD_OFF),
    STL_REG_DECLARE(FAULT_EOUT0__ADDR,       0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FAULT_EOUT1__ADDR,       0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FAULT_EOUT2__ADDR,       0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FAULT_EOUT3__ADDR,       0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FAULT_NMI0__ADDR,        0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FAULT_NMI1__ADDR,        0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FAULT_NMI2__ADDR,        0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FAULT_NMI3__ADDR,        0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FAULT_RSTQ0__ADDR,       0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FAULT_RSTQ1__ADDR,       0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FAULT_RSTQ2__ADDR,       0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FAULT_RSTQ3__ADDR,       0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(ALARM_TO__ADDR,          0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(EOUT__ADDR,              0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FOSU_TIMER_MAX_F0__ADDR, 0xFFFFFFFFU,     STD_ON, STD_ON),
    STL_REG_DECLARE(FOSU_TIMER_MAX_F1__ADDR, 0xFFFFFFFFU,     STD_ON, STD_ON),
};

#define FCU_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref FCU_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref FCU_C_REF_2 Precautions shall be taken in order to prevent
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

static sint32 Fcu_Ecc_Error_Handle(uint32 hw_code, void *pdata)
{
    Std_ReturnType ret = 0;
    DIAG_ERROR(ecc_err, DIAG_MID_FCU_SAFETY, DIAG_EID_FCU_REG_CORRECT_ECC, 0);

    switch (hw_code) {
        case FCU_REG_ECC_CHANNEL * 2U:
            ecc_err.ErrorInfo.u16ErrorId = DIAG_EID_FCU_REG_CORRECT_ECC;
            ret = Diag_SendError(&ecc_err);
            break;
        case FCU_REG_ECC_CHANNEL * 2U + 1U:
            ecc_err.ErrorInfo.u16ErrorId = DIAG_EID_FCU_REG_UNCORRECT_ECC;
            ret = Diag_SendError(&ecc_err);
            break;
        default:
            printf("fcu ecc mid(%d) is inval, unknown hw_code=%d\n",
                    ecc_err.ErrorInfo.u8ModuleId, hw_code);
            break;
    }
    return (sint32)ret;
}

/**
 * @brief Callback function for FCU cycle readback.
 *
 * This function performs a self-test by reading back FCU register values and comparing them
 * with expected values. If a mismatch is detected or if an error injection is requested,
 * an error is reported.
 *
 * @param pData Pointer to data (unused in this function).
 * @return E_OK on success.
 *
 */
static sint32 Fcu_Stl_CycleCallback(void *pData)
{
    int *init_flag = pData;
    uint32 i = 0, reg_err_time = 0;
    uint32 readback_val;
    Std_ReturnType ret;
    DIAG_ERROR(rback_cycle_err, DIAG_MID_FCU_SAFETY, DIAG_EID_FCU_REG_CYCLECHECK, 0);
    DIAG_ERROR(Fcu_cfg_timeout, DIAG_MID_FCU_SAFETY, DIAG_EID_FCU_CONFIG_TIMEOUT, 0);
    DIAG_ERROR(main_pll_lost_lock, DIAG_MID_FCU_SAFETY, DIAG_EID_MAIN_PLL_ERROR, 0);
    DIAG_ERROR(main_cpu_fault, DIAG_MID_FCU_SAFETY, DIAG_EID_MAIN_CPU_FAULT, 0);
    DIAG_ERROR(main_cpu_error, DIAG_MID_FCU_SAFETY, DIAG_EID_MAIN_CPU_ERROR, 0);

    if (*init_flag == 0) {
        Ecm_RequestChannel(FCU_REG_ECC_CHANNEL, 0, Fcu_Ecc_Error_Handle, pData);
        Ecm_RequestChannel(FCU_REG_ECC_CHANNEL, 1, Fcu_Ecc_Error_Handle, pData);
        *init_flag = 1;
    } else {

    }

    if (Diag_ShouldInjection(&Fcu_cfg_timeout) == (boolean)TRUE) {  /*PRQA S 4558,3415*/
        Fcu_FaultInject(FCU_CFG_TIMEOUT);
    }
    if (Diag_ShouldInjection(&main_pll_lost_lock) == (boolean)TRUE) {  /*PRQA S 4558,3415*/
        Fcu_FaultInject(MAIN_TOP_PLL_LOSE_LOCK);
    }
    if (Diag_ShouldInjection(&main_cpu_fault) == (boolean)TRUE) {  /*PRQA S 4558,3415*/
        Fcu_FaultInject(CPU_SYS_CORE0_FAULT);
    }
    if (Diag_ShouldInjection(&main_cpu_error) == (boolean)TRUE) {  /*PRQA S 4558,3415*/
        Fcu_FaultInject(CPU_SYS_CORE0_ERR);
    }

    for (i = 0; i < ARRAY_SIZE(fcu_check_regs); i++) {
        if (fcu_check_regs[i].need_cycle_check != (uint8)STD_ON)
            continue;

        fcu_config_mode_enable(1);
        readback_val = REG_READ32(fcu_check_regs[i].offset) & fcu_check_regs[i].valid_mask;
        fcu_config_mode_enable(0);
        if ((fcu_check_regs[i].val & fcu_check_regs[i].valid_mask) != readback_val) {
            printf("reg 0x%x, val 0x%x, rb_val 0x%x\n",
                    fcu_check_regs[i].offset, fcu_check_regs[i].val, readback_val);
            reg_err_time++;
        }
    }
    if ((reg_err_time > 0U) || Diag_ShouldInjection(&rback_cycle_err) == (boolean)TRUE) {  /*PRQA S 4558,3415*/
        ret = Diag_SendError(&rback_cycle_err);
        if (ret != E_OK) {
#if (FCU_DEBUG == STD_ON)
            printf("fcu send error fail\n");
#endif
            return (sint32)E_NOT_OK;
        }
    }

    return (sint32)E_OK;
}

void Fcu_Stl_Timeout(int Is_timeout)
{
    DIAG_ERROR(handler_timeout_err, DIAG_MID_FCU_SAFETY, DIAG_EID_FCU_HANDLER_TIMEOUT, 0);

    if ((Is_timeout != 0) || (Diag_ShouldInjection(&handler_timeout_err) == (boolean)TRUE)) { /*PRQA S 4558,3415*/
        (void)Diag_SendError(&handler_timeout_err); /*PRQA S 3200 */
    }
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

/**
 * @brief This function FCU module Write-Rback check implementation.
 *
 * @param Set_Addr The address to which the value should be written.
 * @param set_val The value to be written to the specified address.
 *
 */
void Fcu_Stl_Wrback_Check(uint32 Set_Addr, uint32 Set_Val)
{
    uint32 rback_val = 0, i = 0, j = 0;
    Std_ReturnType ret;
    struct stl_register_info *info = NULL;
    DIAG_ERROR(write_rback_err, DIAG_MID_FCU_SAFETY, DIAG_EID_FCU_REG_READBACK_ERROR, 0);
    DIAG_ERROR(write_rback_odds_err, DIAG_MID_FCU_SAFETY, DIAG_EID_FCU_REG_READBACK_ODDS, 0);

    REG_WRITE32(Set_Addr, Set_Val);

    for (i = 0; i < ARRAY_SIZE(fcu_check_regs); i++) {
        if (fcu_check_regs[i].offset == Set_Addr) {
            if (fcu_check_regs[i].need_rback_check != (uint8)STD_ON) {
                break;
            }
            info = &fcu_check_regs[i];
            for (j = 0; j < 3U; j++) {
                rback_val = REG_READ32(Set_Addr);
                if ((rback_val & info->valid_mask) == (Set_Val & info->valid_mask)) {
                    info->val = rback_val;
                    break;
                }
                REG_WRITE32(Set_Addr, Set_Val);
                printf("fcu failed to wrback addr: 0x%x val:0x%x rval: 0x%x\n", Set_Addr, Set_Val, rback_val);
            }
        }
    }

    if (j > 2U || Diag_ShouldInjection(&write_rback_err) == (boolean)TRUE) { /* PRQA S 3415 */
        ret = Diag_SendError(&write_rback_err);
        if (ret != E_OK) {
#if (FCU_DEBUG == STD_ON)
            printf("fcu send error fail\n");
#endif
        }
    } else if (j > 0U || Diag_ShouldInjection(&write_rback_odds_err) == (boolean)TRUE) { /*PRQA S 4558,3415*/
        ret = Diag_SendError(&write_rback_odds_err);
#if (FCU_DEBUG == STD_ON)
        if (ret != E_OK) {
            printf("fcu send error fail\n");
        }
#endif
    }
}

static sint32 FCU_CfgTimeoutHandler(uint32 hw_code, void *pdata)
{
    DIAG_ERROR(Fcu_cfg_timeout, DIAG_MID_FCU_SAFETY, DIAG_EID_FCU_CONFIG_TIMEOUT, 0);
    (void)Diag_SendError(&Fcu_cfg_timeout);

    return 0;
}

static sint32 Main_PllLostLockHandler(uint32 hw_code, void *pdata)
{
    DIAG_ERROR(main_pll_lost_lock, DIAG_MID_FCU_SAFETY, DIAG_EID_MAIN_PLL_ERROR, 0);
    (void)Diag_SendError(&main_pll_lost_lock);

    return 0;
}

static sint32 Main_CpuFaultHandler(uint32 hw_code, void *pdata)
{
    DIAG_ERROR(main_cpu_fault, DIAG_MID_FCU_SAFETY, DIAG_EID_MAIN_CPU_FAULT, 0);
    (void)Diag_SendError(&main_cpu_fault);

    return 0;
}

static sint32 Main_CpuErrorHandler(uint32 hw_code, void *pdata)
{
    DIAG_ERROR(main_cpu_error, DIAG_MID_FCU_SAFETY, DIAG_EID_MAIN_CPU_ERROR, 0);
    (void)Diag_SendError(&main_cpu_error);

    return 0;
}

Std_ReturnType Fcu_StlInit(uint32 Base_Addr)
{
    uint32 i = 0;
    Std_ReturnType ret;
    static int init_flag = 0;

    fcu_config_mode_enable(1);
    /* Read and init the value of register thad need periodic readback check*/
    for (i = 0; i < ARRAY_SIZE(fcu_check_regs); i++) {
        fcu_check_regs[i].offset = Base_Addr + fcu_check_regs[i].offset;
        fcu_check_regs[i].val = REG_READ32(fcu_check_regs[i].offset);
    }
    fcu_config_mode_enable(0);
    /* Register the periodic readback STL cycle callback function */
    ret = Diag_AddModuleCycleCallback(DIAG_MID_FCU_SAFETY, Fcu_Stl_CycleCallback, &init_flag);
    if (E_OK != ret) {
        printf("Failed to register cycle readback callback, ret %d\n", ret);
        return E_NOT_OK;
    }
    Fcu_RequestChannel(FCU_CFG_TIMEOUT, FCU_CfgTimeoutHandler, NULL_PTR);
    Fcu_RequestChannel(MAIN_TOP_PLL_LOSE_LOCK, Main_PllLostLockHandler, NULL_PTR);
    for (i = 0; i < CPU_SYS_CLUSTER_FAULT; i += 2) {
        Fcu_RequestChannel(i + CPU_SYS_CORE0_ERR, Main_CpuErrorHandler, NULL_PTR); /*PRQA S 2985 */
        Fcu_RequestChannel(i + CPU_SYS_CORE0_FAULT, Main_CpuFaultHandler, NULL_PTR);
    }

    return E_OK;
}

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
/** @DIAG_MID_FCU_SAFETY*/

