// PRQA S 3415 EOF
/**
*   @file    CDD_Crc_Stl.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Crc - High level part of CRC driver.
*   @details This file contains the functions defined by AutoSAR.
*
*   @addtogroup CRC
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 CDD
*   Platform             : M57
*   Peripheral           : CRC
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
#include "Crc.h"
#include "Crc_Cfg.h"
#include "McalLib.h"
#else
#include "crc.h"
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

#define CRC_ENGINE_CTRL        0x8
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
#define CRC_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref CRC_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref CRC_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Crc_MemMap.h"

static struct stl_register_info crc_check_regs[] = {
    STL_REG_DECLARE(CRC_ENGINE_CTRL, 0xF0000, STD_ON, STD_ON),
};

#define CRC_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref CRC_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref CRC_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Crc_MemMap.h"

#define CRC_START_SEC_VAR_INIT_8
/**
* @violates @ref CRC_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref CRC_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Crc_MemMap.h"

static uint8 buf[] = {0x33, 0x22, 0x55, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};

#define CRC_STOP_SEC_VAR_INIT_8
/**
* @violates @ref CRC_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref CRC_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Crc_MemMap.h"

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

#define CRC_START_SEC_CODE
/**
* @violates @ref CRC_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref CRC_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Crc_MemMap.h"

/**
 * @brief Callback function for CRC cycle readback.
 *
 * This function performs a self-test by reading back CRC register values and comparing them
 * with expected values. If a mismatch is detected or if an error injection is requested,
 * an error is reported.
 *
 * @param pData Pointer to data (unused in this function).
 * @return E_OK on success.
 *
 */
static sint32 Crc_Stl_CycleCallback(void *pData)
{
    uint64 ret = 0;
    uint32 i = 0, reg_err_time = 0;
    uint32 readback_val;
    uint8 len = sizeof(buf) / sizeof(buf[0]);
    DIAG_ERROR(rback_cycle_err, DIAG_MID_CRC1, DIAG_EID_CRC_REG_CYCLECHECK, 0);
    DIAG_ERROR(func_cycle_err, DIAG_MID_CRC1, DIAG_EID_CRC_FUNC_CHECK, 0);

    for (i = 0; i < ARRAY_SIZE(crc_check_regs); i++) { /*PRQA S 2877*/
        if (crc_check_regs[i].need_cycle_check != (uint8)STD_ON)
            continue;

        readback_val = REG_READ32(crc_check_regs[i].offset) & crc_check_regs[i].valid_mask;
        if ((crc_check_regs[i].val & crc_check_regs[i].valid_mask) != readback_val) {
            printf("reg 0x%x, val 0x%x, rb_val 0x%x\n",
                    crc_check_regs[i].offset, crc_check_regs[i].val, readback_val);
            reg_err_time++;
        }
    }
    if ((reg_err_time > 0U) || Diag_ShouldInjection(&rback_cycle_err) == 1U) {
        (void)Diag_SendError(&rback_cycle_err);
    }

#ifdef PRODUCT_AUTOSAR
    ret = Crc_CalculateCRC32(buf, len, 0, TRUE);
#else
    hard_crc_calc(CRC32, 0xFFFFFFFF, (uint64)(uintptr_t)buf, len, &ret);
#endif
    if (ret != 0xB0AE863DU || Diag_ShouldInjection(&func_cycle_err) == 1U) {
        (void)Diag_SendError(&func_cycle_err);
    }

    return (sint32)E_OK;
}

#define CRC_STOP_SEC_CODE
/**
* @violates @ref CRC_C_REF_1 Violates MISRA 2004 Advisory Rule 19.1, Only preprocessor statements
*                and comments before "#include"
* @violates @ref CRC_C_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
*                MemMap.h
*/
#include "Crc_MemMap.h"

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/

#define CRC_START_SEC_CODE
/**
* @violates @ref CRC_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref CRC_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Crc_MemMap.h"

/**
 * @brief This function CRC module Write-Rback check implementation.
 *
 * @param Set_Addr The address to which the value should be written.
 * @param set_val The value to be written to the specified address.
 *
 */
void Crc_Stl_Wrback_Check(uint32 Set_Addr, uint32 Set_Val)
{
    uint32 rback_val = 0, i = 0, j = 0;
    struct stl_register_info *info = NULL;
    DIAG_ERROR(write_rback_err, DIAG_MID_CRC1, DIAG_EID_CRC_REG_READBACK_ERROR, 0);
    DIAG_ERROR(write_rback_odds_err, DIAG_MID_CRC1, DIAG_EID_CRC_REG_READBACK_ODDS, 0);

    REG_WRITE32(Set_Addr, Set_Val);

    for (i = 0; i < ARRAY_SIZE(crc_check_regs); i++) { /*PRQA S 2877*/
        if (crc_check_regs[i].offset == Set_Addr) {
            info = &crc_check_regs[i];
            for (j = 0; j < 3U; j++) {
                rback_val = REG_READ32(Set_Addr);
                if ((rback_val & info->valid_mask) == (Set_Val & info->valid_mask)) {
                    info->val = rback_val;
                    break;
                }
                REG_WRITE32(Set_Addr, Set_Val);
            }
        }
    }


    if (j > 2U || Diag_ShouldInjection(&write_rback_err) == 1U) {
        (void)Diag_SendError(&write_rback_err);
    } else if (j > 0U || Diag_ShouldInjection(&write_rback_odds_err) == 1U) {
        (void)Diag_SendError(&write_rback_odds_err);
    }
}

Std_ReturnType Crc_StlInit(uint32 Base_Addr)
{
    uint32 i = 0;
    Std_ReturnType ret;

    /* Read and init the value of register thad need periodic readback check*/
    for (i = 0; i < ARRAY_SIZE(crc_check_regs); i++) {  /*PRQA S 2877*/
        crc_check_regs[i].offset = Base_Addr + crc_check_regs[i].offset;
        crc_check_regs[i].val = REG_READ32(crc_check_regs[i].offset);
    }
    /* Register the periodic readback STL cycle callback function */
    ret = Diag_AddModuleCycleCallback(DIAG_MID_CRC1, Crc_Stl_CycleCallback, NULL);
    if (E_OK != ret) {
        printf("Failed to register cycle readback callback, ret %d\n", ret);
        return E_NOT_OK;
    }

    return E_OK;
}

#define CRC_STOP_SEC_CODE
/**
* @violates @ref CRC_C_REF_1 Violates MISRA 2004 Advisory Rule 19.1, Only preprocessor statements
*                and comments before "#include"
* @violates @ref CRC_C_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
*                MemMap.h
*/
#include "Crc_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
