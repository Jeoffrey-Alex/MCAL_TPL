/**
*   @file Gic_stl.c
*   @version 1.0.0
*
*   @brief    This file contains CpuExtend CDD driver CPU GIC STL functions
*   @details  Contains the CPU GIC STL function
*
*   @addtogroup Gic_stl
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Gic_stl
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
extern "C"
{
#endif
/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */
#include "Gic_stl.h"
#include "Irq_Reg_Gic.h"
#include "McalLib.h"
#include "Reg_eSys_Common.h"
#include "StdRegMacros.h"


/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */
/* Control debug print information output */
//#define CPU_GIC_STL_DEBUG_PRINT

#ifdef CPU_GIC_STL_DEBUG_PRINT
#define Gic_Stl_Debug(fmt, ...) (void)Mcal_Printf("[CPU GIC STL DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
#define Gic_Stl_Debug(fmt, ...) (void)0
#endif
#define Gic_Stl_Print(fmt, ...) (void)Mcal_Printf("[CPU GIC STL] " fmt "\n", ##__VA_ARGS__)


#define GIC_DIST_CTRL_MASK_ENGRP0    0x1u
#define GIC_DIST_PRI_MASK            0xffffffffu

#define GIC_CPU_CTRL_MASK_ENGRP0     0x1u
#define GIC_CPU_PRIMASK_MASK_PRI     0xffu

#define REG_INFO_INVALID_OFFSET      0xffffffffu
#define REG_INFO_GUARD               {REG_INFO_INVALID_OFFSET, FALSE, 0x0u, 0x0u}
#define GROUP_REG_INFO_INVALID_BASE  0x0u
#define GROUP_REG_INFO_GUARD         {GROUP_REG_INFO_INVALID_BASE, NULL_PTR}

/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */
struct Register_Info {
	uint32 offset;
	uint32 need_rback_check;
	uint32 valid_bit_mask;
	uint32 rd_val;
};

struct Group_Reg_Info {
	uint32               grp_phy_base;
	struct Register_Info *regs;
};

/* ========================================================================== */
/*                 Internal Function Declarations                             */
/* ========================================================================== */

/* ========================================================================== */
/*                            Global Variables                                */
/* ========================================================================== */

/* ========================================================================== */
/*                            Local Variables                                */
/* ========================================================================== */
#define CPU_EXTEND_START_SEC_VAR_INIT_UNSPECIFIED
#include "CpuExtend_MemMap.h"

/* The GICD Readback Check Register Information */
static struct Register_Info Gicd_Regs[] = {
	//GIC_DIST_CTRL
	{GIC_DIST_CTRL,       TRUE, GIC_DIST_CTRL_MASK_ENGRP0, GICD_ENABLE},
#ifndef PRODUCT_AUTOSAR
	//GICD_IPRIORITYRn:  n:0~3  for GIC-400 SGI ID0 ~ ID15
	{GIC_DIST_PRI + 4*0,  TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*1,  TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*2,  TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*3,  TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	//GICD_IPRIORITYRn:  n:6~7  for GIC-400 PPI ID25 ~ ID31
	{GIC_DIST_PRI + 4*6,  TRUE, GIC_DIST_PRI_MASK, ((GICD_INT_DEF_PRI << 24) |(GICD_INT_DEF_PRI << 16) | (GICD_INT_DEF_PRI << 8))},
	{GIC_DIST_PRI + 4*7,  TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	//GICD_IPRIORITYRn:  n:8~63 for GIC-400 SPI ID32 ~ ID255
	{GIC_DIST_PRI + 4*8,  TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*9,  TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*10, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*11, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*12, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*13, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*14, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*15, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*16, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*17, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*18, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*19, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*20, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*21, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*22, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*23, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*24, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*25, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*26, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*27, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*28, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*29, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*30, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
	{GIC_DIST_PRI + 4*31, TRUE, GIC_DIST_PRI_MASK, GICD_INT_DEF_PRI_X4},
#endif
	REG_INFO_GUARD,
};

/* The GICC Readback Check Register Information */
static struct Register_Info Gicc_Regs[] = {
	{GIC_CPU_CTRL,        TRUE, GIC_CPU_CTRL_MASK_ENGRP0, GICC_ENABLE},
#ifndef PRODUCT_AUTOSAR
	{GIC_CPU_PRIMASK,     TRUE, GIC_CPU_PRIMASK_MASK_PRI, GICC_INT_PRI_THRESHOLD},
#endif
	REG_INFO_GUARD,
};
/* The GIC0 Group(GICD and GICC) Readback Check Register Information */
static struct Group_Reg_Info Gic0_Group_Reg[] = {
	{CONFIG_GIC0_DIST_ADDR, Gicd_Regs},
	{CONFIG_GIC0_CPU_ADDR,  Gicc_Regs},
	GROUP_REG_INFO_GUARD,
};
/* The GIC1 Group(GICD and GICC)  Readback Check Register Information */
static struct Group_Reg_Info Gic1_Group_Reg[] = {
	{CONFIG_GIC1_DIST_ADDR, Gicd_Regs},
	{CONFIG_GIC1_CPU_ADDR,  Gicc_Regs},
	GROUP_REG_INFO_GUARD,
};

/* The following flags are used to check the GIC interrupt functionality */
static volatile boolean Flag_Check_Start     = FALSE;
static volatile boolean Flag_Check_Timer_Int = FALSE;

#define CPU_EXTEND_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "CpuExtend_MemMap.h"

/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */
#define CPU_EXTEND_START_SEC_CODE
#include "CpuExtend_MemMap.h"

/**
 * @brief Performs a register read-back test for the GIC (Generic Interrupt Controller).
 *
 * This function verifies the integrity of specific registers by reading back their values
 * and comparing them against expected values. It iterates through a list of group registers
 * and their associated individual registers, performing the read-back check for each.
 *
 * @return Std_ReturnType
 *         - E_OK: If all register values match their expected values.
 *         - E_NOT_OK: If any register value does not match its expected value or if the core ID is invalid.
 *
 * @note The function assumes that the core ID is either Core_ID_0 or Core_ID_1. If the core ID
 *       is neither, the function returns E_NOT_OK.
 */
Std_ReturnType Gic_Stl_Reg_Rback_Test(void)
{
	struct Group_Reg_Info *grp_info = NULL_PTR;
	struct Register_Info  *reg_info = NULL_PTR;
	uint32 rback_val = 0;
	sint32 i = 0, j = 0;

	if(Core_ID_0 == Mcal_GetCoreID()) {
		grp_info = Gic0_Group_Reg;
	} else if(Core_ID_1 == Mcal_GetCoreID()) {
		grp_info = Gic1_Group_Reg;
	} else {
		return (Std_ReturnType)E_NOT_OK;
	}

	for(i = 0; GROUP_REG_INFO_INVALID_BASE != grp_info[i].grp_phy_base; i++)
	{
		reg_info = grp_info[i].regs;
		for(j = 0; REG_INFO_INVALID_OFFSET != reg_info[j].offset; j++)
		{
			if (FALSE == reg_info[j].need_rback_check) {
				continue;
			}

			rback_val = REG_READ32(grp_info[i].grp_phy_base + reg_info[j].offset);
			if ((rback_val & reg_info[j].valid_bit_mask) != (reg_info[j].rd_val & reg_info[j].valid_bit_mask)) {
				Gic_Stl_Print("rback offset:0x%x mask:0x%x  expect val:0x%x but rback_val:0x%x\n",
								reg_info[j].offset,  reg_info[j].valid_bit_mask, reg_info[j].rd_val, rback_val);
				return (Std_ReturnType)E_NOT_OK;
			}
		}
	}

	return (Std_ReturnType)E_OK;
}

/**
 * @brief Checks and updates the GIC STL process flags.
 *
 * This function verifies if the `Flag_Check_Start` is set to TRUE. If so, it updates
 * the `Flag_Check_Timer_Int` to TRUE, resets `Flag_Check_Start` to FALSE, and logs
 * the update using the `Gic_Stl_Debug` function.
 *
 * @note This function is used in combination with function Gic_Stl_Int_Func_Check
 */
void Gic_Stl_CheckProcess(void)
{
	if(TRUE == Flag_Check_Start) {
		Flag_Check_Timer_Int = TRUE;
		Flag_Check_Start     = FALSE;
		Gic_Stl_Debug("gic stl check process update %d\n", Flag_Check_Timer_Int);
	}
	return;
}

/**
 * @brief Checks the functionality of the GIC interrupt.
 *
 * This function verifies whether the GIC interrupt functionality is working
 * as expected. It sets the `Flag_Check_Start` flag to TRUE, introduces a 
 * delay of 2 milliseconds, and then checks the `Flag_Check_Timer_Int` flag.
 * If the `Flag_Check_Timer_Int` flag is FALSE, it logs an error message and 
 * returns `E_NOT_OK`. Otherwise, it returns `E_OK`.
 *
 * @return Std_ReturnType 
 *         - E_OK: If the GIC interrupt functionality is working correctly.
 *         - E_NOT_OK: If the GIC interrupt functionality check fails.
 */
Std_ReturnType Gic_Stl_Int_Func_Check(void)
{
	Flag_Check_Start = TRUE;

	Mcal_DelayMs(2);

	if((boolean)FALSE == Flag_Check_Timer_Int) {
		Gic_Stl_Print("fail to check gic interrupt func\n");
		return (Std_ReturnType)E_NOT_OK;
	}

	return E_OK;
}

#define CPU_EXTEND_STOP_SEC_CODE
#include "CpuExtend_MemMap.h"

#ifdef __cplusplus
}
#endif
