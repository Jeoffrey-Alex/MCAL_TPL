/**
*   @file    CDD_Ecm_Stl.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Ecm - High level part of Ecm driver.
*   @details This file contains the functions defined by AutoSAR.
*
*   @addtogroup ECM
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 CDD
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
// PRQA S 3430,3432,3200,1842,4115,4558,3415,3408 EOF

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
#include "Ecm.h"
#else
#include "printf.h"
#endif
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
            { .offset = (_offset), .valid_mask = (_mask), .need_rback_check = (_rback), .need_cycle_check = (_cycle) }

#define CHAN0_CTRL                        0x408
#ifndef PRODUCT_AUTOSAR
#define REG_READ32(addr) readl(addr)
#define REG_WRITE32(addr, val) writel(val, addr)
#endif

/*==================================================================================================
                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/

#define ECM_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref ECM_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref ECM_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Ecm_MemMap.h"

static struct stl_register_info ecm_check_regs[] = {
    STL_REG_DECLARE(CHAN0_CTRL + 0x00, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x04, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x08, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x0C, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x10, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x14, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x18, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x1C, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x20, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x24, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x28, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x2C, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x30, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x34, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x38, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x3C, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x40, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x44, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x48, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x4C, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x50, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x54, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x58, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x5C, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x60, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x64, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x68, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x6C, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x70, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x74, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x78, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x7C, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x80, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x84, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x88, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x8C, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x90, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x94, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x98, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0x9C, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xA0, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xA4, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xA8, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xAC, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xB0, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xB4, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xB8, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xBC, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xC0, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xC4, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xC8, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xCC, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xD0, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xD4, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xD8, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xDC, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xE0, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xE4, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xE8, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xEC, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xF0, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xF4, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xF8, 0xFF, STD_ON, STD_ON),
    STL_REG_DECLARE(CHAN0_CTRL + 0xFC, 0xFF, STD_ON, STD_ON),
};

#define ECM_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref ECM_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref ECM_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Ecm_MemMap.h"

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

/**
 * @brief Callback function for ECM cycle readback.
 *
 * This function performs a self-test by reading back ECM register values and comparing them
 * with expected values. If a mismatch is detected or if an error injection is requested,
 * an error is reported.
 *
 * @param pData Pointer to data (unused in this function).
 * @return E_OK on success.
 *
 */
static sint32 Ecm_Stl_CycleCallback(void *pData)
{
    uint32 i = 0, reg_err_time = 0;
    uint32 readback_val;
    DIAG_ERROR(rback_cycle_err, DIAG_MID_ECM_SAFETY, DIAG_EID_ECM_SAFETY_REG_CYCLECHECK, 0);

    for (i = 0; i < ARRAY_SIZE(ecm_check_regs); i++) {
        if (ecm_check_regs[i].need_cycle_check != (boolean)STD_ON)//PRQA S 1863
            continue;

        readback_val = REG_READ32(ecm_check_regs[i].offset) & ecm_check_regs[i].valid_mask;
        if ((ecm_check_regs[i].val & ecm_check_regs[i].valid_mask) != readback_val) {
            printf("reg 0x%x, val 0x%x, rb_val 0x%x\n",
                    ecm_check_regs[i].offset, ecm_check_regs[i].val, readback_val);
            reg_err_time++;
        }
    }
    if ((reg_err_time > 0U) || Diag_ShouldInjection(&rback_cycle_err)  == TRUE) {
        (void)Diag_SendError(&rback_cycle_err);
    }

    return (sint32)E_OK;//PRQA S 1291
}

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

/**
 * @brief This function ECM module Write-Rback check implementation.
 *
 * @param Set_Addr The address to which the value should be written.
 * @param set_val The value to be written to the specified address.
 *
 */
void Ecm_Stl_Wrback_Check(uint32 Set_Addr, uint32 Set_Val)
{
    uint32 rback_val = 0, i = 0, j = 0;
    struct stl_register_info *info = NULL;
    DIAG_ERROR(write_rback_err, DIAG_MID_ECM_SAFETY, DIAG_EID_ECM_SAFETY_REG_READBACK_ERROR, 0);
    DIAG_ERROR(write_rback_odds_err, DIAG_MID_ECM_SAFETY, DIAG_EID_ECM_SAFETY_REG_READBACK_ODDS, 0);

    REG_WRITE32(Set_Addr, Set_Val);

    for (i = 0; i < ARRAY_SIZE(ecm_check_regs); i++) {
        if (ecm_check_regs[i].offset == Set_Addr) {
            info = &ecm_check_regs[i];
            for (j = 0U; j < 3U; j++) {
                rback_val = REG_READ32(Set_Addr);
                if ((rback_val & info->valid_mask) == (Set_Val & info->valid_mask)) {
                    info->val = rback_val;
                    break;
                }
                REG_WRITE32(Set_Addr, Set_Val);
            }
        }
    }


    if (j > 2U || Diag_ShouldInjection(&write_rback_err)  == TRUE) {
        (void)Diag_SendError(&write_rback_err);
    } else if (j > 0U || Diag_ShouldInjection(&write_rback_odds_err) == TRUE) {
        (void)Diag_SendError(&write_rback_odds_err);
    }
}

Std_ReturnType Ecm_StlInit(uint32 Base_Addr)
{
    uint32 i = 0;
    Std_ReturnType ret;

    /* Read and init the value of register thad need periodic readback check*/
    for (i = 0; i < ARRAY_SIZE(ecm_check_regs); i++) {
        ecm_check_regs[i].offset = Base_Addr + ecm_check_regs[i].offset;
        ecm_check_regs[i].val = REG_READ32(ecm_check_regs[i].offset);
    }
    /* Register the periodic readback STL cycle callback function */
    ret = Diag_AddModuleCycleCallback(DIAG_MID_ECM_SAFETY, Ecm_Stl_CycleCallback, NULL);
    if (E_OK != ret) {
        printf("Failed to register cycle readback callback, ret %d\n", ret);
        return E_NOT_OK;
    }

    return E_OK;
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

