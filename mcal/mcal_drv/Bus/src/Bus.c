//PRQA S 0404,2985 EOF
/**
*   @file Bus.c
*   @version 1.0.0
*
*   @brief    This file contains BUS CDD driver
*   @details  Contains the BUS function(basic function and stl functions)
*
*   @addtogroup Bus
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Bus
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
extern "C"{
#endif

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */
#include "Bus.h"
#include "Bus_Hw.h"
#include "Diag.h"
#include "Diag_Cfg.h"
#include "McalLib.h"
#include "Reg_eSys_Common.h"
#include "StdRegMacros.h"
#if (CONFIG_SAFETY_BUS_AXERA_STL == STD_ON)
#include "Bus_stl.h"
#endif

/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */
/* Control debug print information output */
//#define BUS_DEBUG_PRINT

#ifdef BUS_DEBUG_PRINT
#define Bus_Debug(fmt, ...) (void)Mcal_Printf("[BUS DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
#define Bus_Debug(fmt, ...) (void)0
#endif
#define Bus_Print(fmt, ...) (void)Mcal_Printf("[BUS] " fmt "\n", ##__VA_ARGS__)

/* Safety Bus max iso nums */
#define   MAX_BUS_ISO_NUM     (5U)

/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */

/* ========================================================================== */
/*                 Internal Function Declarations                             */
/* ========================================================================== */

/* ========================================================================== */
/*                            Global Variables                                */
/* ========================================================================== */
#define BUS_START_SEC_VAR_INIT_UNSPECIFIED
#include "Bus_MemMap.h"

/* Safety Bus iso info */
static Bus_Iso_InfoType Bus_Iso_Info[] = {
	{ISO_MASTER, AXERA_ISO_M_10_BASEADDR},  /* SafetyIsland OUT  M_10 */
	{ISO_SLAVE,  AXERA_ISO_S_1_BASEADDR},   /* SafetyIsland OUT  S_1 */
	{ISO_MASTER, AXERA_ISO_M_9_BASEADDR},   /* SafetyIsland IN   M_9 */
	{ISO_SLAVE,  AXERA_ISO_S_0_BASEADDR},   /* SafetyIsland IN   S_0 */
	{ISO_MASTER, AXERA_ISO_M_7_BASEADDR},   /* SafetyIsland CE   M_7 */
};

#define BUS_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Bus_MemMap.h"

/* ========================================================================== */
/*                            Local Variables                                */
/* ========================================================================== */

/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */
#define BUS_START_SEC_CODE
#include "Bus_MemMap.h"

/**
 * @brief Initializes the safety clock and reset registers for the bus.
 *
 * @return None.
 */
static void Bus_Iso_Eb_Rst_Init(void)
{
	uint32 addr = 0, data = 0;

	Bus_Debug("Init safety clk/rst regs: 0x%x  0x%x  0x%x",
		REG_READ32(WRAP_CK_RST_CLK_G_EB_3_ADDR32()), REG_READ32(WRAP_CK_RST_SW_RST_3_ADDR32()), REG_READ32(WRAP_CK_RST_SW_RST_4_ADDR32()));

	/* safety clk/pclk enable(iso  s1 s0  m10 m9 m7) */
	addr = WRAP_CK_RST_CLK_G_EB_3_ADDR32();
	data = REG_READ32(addr);
	//data |= (BIT(28) | BIT(27) | BIT(26) | BIT(25) | BIT(23) | BIT(22) | BIT(21) | BIT(20) | BIT(19) | BIT(17));
	data |= CLK_G_EB_3_CLK_ISO_S1_24M_EB_MASK_U32 | CLK_G_EB_3_CLK_ISO_S0_24M_EB_MASK_U32 | CLK_G_EB_3_CLK_ISO_M10_24M_EB_MASK_U32 | CLK_G_EB_3_CLK_ISO_M9_24M_EB_MASK_U32 \
			| CLK_G_EB_3_CLK_ISO_M7_24M_EB_MASK_U32 | CLK_G_EB_3_PCLK_ISO_S1_EB_MASK_U32 | CLK_G_EB_3_PCLK_ISO_S0_EB_MASK_U32 | CLK_G_EB_3_PCLK_ISO_M10_EB_MASK_U32 \
			| CLK_G_EB_3_PCLK_ISO_M9_EB_MASK_U32 | CLK_G_EB_3_PCLK_ISO_M7_EB_MASK_U32;
	REG_WRITE32((uint32 *)addr, data);

	/* safety deassert rst/prst(iso  s1 s0  m10 m9 m7) */
	addr = WRAP_CK_RST_SW_RST_3_ADDR32();
	data = REG_READ32(addr);
	//data &= ~(BIT(31) | BIT(30) | BIT(29) | BIT(28) | BIT(27) | BIT(25));
	data &= ~(SW_RST_3_ISO_M7_24M_SW_RST_MASK_U32 | SW_RST_3_ISO_S1_SW_PRST_MASK_U32 | SW_RST_3_ISO_S0_SW_PRST_MASK_U32 \
			| SW_RST_3_ISO_M10_SW_PRST_MASK_U32 | SW_RST_3_ISO_M9_SW_PRST_MASK_U32 | SW_RST_3_ISO_M7_SW_PRST_MASK_U32);
	REG_WRITE32((uint32 *)addr, data);

	addr = WRAP_CK_RST_SW_RST_4_ADDR32();
	data = REG_READ32(addr);
	//data &= ~(BIT(4) | BIT(3) | BIT(2) | BIT(1));
	data &= ~(SW_RST_4_ISO_S1_24M_SW_RST_MASK_U32 | SW_RST_4_ISO_S0_24M_SW_RST_MASK_U32 | SW_RST_4_ISO_M10_24M_SW_RST_MASK_U32 | SW_RST_4_ISO_M9_24M_SW_RST_MASK_U32);
	REG_WRITE32((uint32 *)addr, data);

	Bus_Debug("Update safety clk/rst regs: 0x%x  0x%x  0x%x\n",
		REG_READ32(WRAP_CK_RST_CLK_G_EB_3_ADDR32()), REG_READ32(WRAP_CK_RST_SW_RST_3_ADDR32()), REG_READ32(WRAP_CK_RST_SW_RST_4_ADDR32()));

	return;
}

/**
 * @brief Initializes the bus isolation registers for the specified type (master/slave).
 *
 * @param iso_type The type of isolation
 *
 * @param iso_base_addr The base address of the isolation registers
 *
 * @return None.
 */
static void Bus_Iso_Init(Iso_M_S_Type iso_type, uint32 iso_base_addr)
{
	uint32 addr = 0, data = 0;

	Bus_Debug("Init M/S:%d  base_addr:0x%x", iso_type, iso_base_addr);
	if(ISO_MASTER == iso_type) {
		/* sw_rst */
		addr = iso_base_addr + ISO_M_MISC_SW_RST;
		data = REG_READ32(addr);
		data |= ISO_M_MISC_SW_RST_MASK_RST;
		REG_WRITE32((uint32 *)addr, data);
		Mcal_DelayUs(1);
		data &= ~(ISO_M_MISC_SW_RST_MASK_RST);
		REG_WRITE32((uint32 *)addr, data);

		/* glb_cfg(fault_int_en, rd_chn_bypass, wr_chn_bypass, timeout_value, auto_gt_en) */
		addr = iso_base_addr + ISO_M_MISC_GLB_CFG;
		data = REG_READ32(addr);
		data |=  (ISO_M_MISC_GLB_CFG_MASK_FAULT_INT_EN  | ISO_M_MISC_GLB_CFG_MASK_AUTO_GT_EN);
		data &= ~(ISO_M_MISC_GLB_CFG_MASK_RD_CHN_BYPASS | ISO_M_MISC_GLB_CFG_MASK_WR_CHN_BYPASS);
		#if 0     /* optional: config timeout from defalut 0xfffff --> 0x1 */
		data &= ~(0xffff<<ISO_M_MISC_GLB_CFG_SHIFT_TIMEOUT_VALUE);
		data |= (0x1<<ISO_M_MISC_GLB_CFG_SHIFT_TIMEOUT_VALUE);
		#endif
		REG_WRITE32((uint32 *)addr, data);

		/* cfg_update */
		addr = iso_base_addr + ISO_M_MISC_CFG_UPDATE;
		data = REG_READ32(addr);
		data |= ISO_M_MISC_CFG_UPDATE_MASK_UPDATE;
		REG_WRITE32((uint32 *)addr, data);
		Mcal_DelayUs(1);
		data &= ~(ISO_M_MISC_CFG_UPDATE_MASK_UPDATE);
		REG_WRITE32((uint32 *)addr, data);

		/* int_cfg int_mask clr for gic */
		REG_WRITE32((uint32 *)(iso_base_addr + ISO_M_MISC_INT_CFG_CLR), (uint32)0x7fU << (uint32)ISO_M_MISC_INT_CFG_CLR_SHIFT_INT_MASK_CLR);

		Bus_Debug("Update glb_cfg 0x%x\n", REG_READ32(iso_base_addr + ISO_M_MISC_GLB_CFG));
	} else if(ISO_SLAVE == iso_type) {
		/* sw_rst */
		addr = iso_base_addr + ISO_S_MISC_SW_RST;
		data = REG_READ32(addr);
		data |= ISO_S_MISC_SW_RST_MASK_RST;
		REG_WRITE32((uint32 *)addr, data);
		Mcal_DelayUs(1);
		data &= ~(ISO_S_MISC_SW_RST_MASK_RST);
		REG_WRITE32((uint32 *)addr, data);

		/* glb_cfg(fault_int_en, rd_chn_bypass, wr_chn_bypass, timeout_value, auto_gt_en) */
		addr = iso_base_addr + ISO_S_MISC_GLB_CFG;
		data = REG_READ32(addr);
		data |=  (ISO_S_MISC_GLB_CFG_MASK_FAULT_INT_EN | ISO_S_MISC_GLB_CFG_MASK_AUTO_GT_EN);
		data &= ~(ISO_S_MISC_GLB_CFG_MASK_RD_CHN_BYPASS | ISO_S_MISC_GLB_CFG_MASK_WR_CHN_BYPASS);
		#if 0     /* optional: config timeout from defalut 0xfffff --> 0x1 */
		data &= ~(0xffff<<ISO_S_MISC_GLB_CFG_SHIFT_TIMEOUT_VALUE);
		data |= (0x1<<ISO_S_MISC_GLB_CFG_SHIFT_TIMEOUT_VALUE);
		#endif
		REG_WRITE32((uint32 *)addr, data);

		/* cfg_update */
		addr = iso_base_addr + ISO_S_MISC_CFG_UPDATE;
		data = REG_READ32(addr);
		data |= ISO_S_MISC_CFG_UPDATE_MASK_UPDATE;
		REG_WRITE32((uint32 *)addr, data);
		Mcal_DelayUs(1);
		data &= ~(ISO_S_MISC_CFG_UPDATE_MASK_UPDATE);
		REG_WRITE32((uint32 *)addr, data);

		/* int_cfg int_mask clr for gic */
		REG_WRITE32((uint32 *)(iso_base_addr + ISO_S_MISC_INT_CFG_CLR), (uint32)0x3ffU << (uint32)ISO_S_MISC_INT_CFG_CLR_SHIFT_INT_MASK_CLR);

		Bus_Debug("Update glb_cfg 0x%x\n", REG_READ32(iso_base_addr + ISO_S_MISC_GLB_CFG));
	}

	return;
}

/**
 * @brief Clears the interrupt and exits the flush mode for the specified isolation type.
 *
 * @param iso_type The type of isolation (master/slave).
 *
 * @param iso_base_addr The base address of the isolation registers.
 *
 * @return None.
 */
static void Bus_Iso_Irq_Clr_Exit(Iso_M_S_Type iso_type, uint32 iso_base_addr)
{
	uint32 data = 0;

	if(ISO_MASTER == iso_type) {
		Bus_Debug("SW Clr irq and exit flush mode:  ISO_M  base_addr:0x%x\n", iso_base_addr);
		data = REG_READ32(iso_base_addr + ISO_M_MISC_FLUSH);
		if(0U != (data & ISO_M_MISC_FLUSH_MASK_ENTER)) {  /* flush bit1:sw enter flush mode(first clr if set) */
			Mcal_DelayUs(1);
			REG_WRITE32((uint32 *)(iso_base_addr +  ISO_M_MISC_FLUSH_CLR), ISO_M_MISC_FLUSH_CLR_MASK_ENTER_SW_CLR);
			Mcal_DelayUs(1);
		}
		if(0U != (data & ISO_M_MISC_FLUSH_MASK_STATUS)) { /* flush bit2:status(when in flush mode) */
			/* int_cfg irq_clr */
			REG_WRITE32((uint32 *)(iso_base_addr +  ISO_M_MISC_INT_CFG_SET), ISO_M_MISC_INT_CFG_SET_INT_CLR_SET);
			Mcal_DelayUs(1);
			REG_WRITE32((uint32 *)(iso_base_addr +  ISO_M_MISC_INT_CFG_CLR), ISO_M_MISC_INT_CFG_CLR_INT_CLR_CLR);
			/* flush exit_sw */
			REG_WRITE32((uint32 *)(iso_base_addr +  ISO_M_MISC_FLUSH_SET), ISO_M_MISC_FLUSH_SET_MASK_EXIT_SW_SET);
			Mcal_DelayUs(1);
			while((REG_READ32(iso_base_addr + ISO_M_MISC_FLUSH) & ISO_M_MISC_FLUSH_MASK_STATUS) != 0x0U);
			REG_WRITE32((uint32 *)(iso_base_addr +  ISO_M_MISC_FLUSH_CLR), ISO_M_MISC_FLUSH_CLR_MASK_EXIT_SW_CLR);
		}
	} else if(ISO_SLAVE == iso_type) {
		Bus_Debug("SW Clr irq and exit flush mode:  ISO_S  base_addr:0x%x\n", iso_base_addr);
		data = REG_READ32(iso_base_addr + ISO_S_MISC_FLUSH);
		if(0U != (data & ISO_S_MISC_FLUSH_MASK_ENTER)) {  /* flush bit1:sw enter flush mode(first clr if set)  */
			Mcal_DelayUs(1);
			REG_WRITE32((uint32 *)(iso_base_addr +  ISO_S_MISC_FLUSH_CLR), ISO_S_MISC_FLUSH_CLR_MASK_ENTER_CLR);
			Mcal_DelayUs(1);
		}
		if(0U != (data & ISO_S_MISC_FLUSH_MASK_STATUS)) { /* flush bit2:status(when in flush mode)  */
			/* int_cfg irq_clr */
			REG_WRITE32((uint32 *)(iso_base_addr +  ISO_S_MISC_INT_CFG_SET), ISO_S_MISC_INT_CFG_SET_INT_CLR_SET);
			Mcal_DelayUs(1);
			REG_WRITE32((uint32 *)(iso_base_addr +  ISO_S_MISC_INT_CFG_CLR), ISO_S_MISC_INT_CFG_CLR_INT_CLR_CLR);
			/* flush exit_sw */
			REG_WRITE32((uint32 *)(iso_base_addr +  ISO_S_MISC_FLUSH_SET), ISO_S_MISC_FLUSH_SET_MASK_EXIT_SET);
			Mcal_DelayUs(1);
			while((REG_READ32(iso_base_addr + ISO_S_MISC_FLUSH) & ISO_S_MISC_FLUSH_MASK_STATUS) != 0x0U);
			REG_WRITE32((uint32 *)(iso_base_addr +  ISO_S_MISC_FLUSH_CLR), ISO_S_MISC_FLUSH_CLR_MASK_EXIT_CLR);
		}
	}

	return;
}

/**
 * @brief Checks the ISO (Isolation) status for the specified ISO type and base address.
 *
 * This function performs diagnostic checks and prints relevant information
 * about the ISO master or slave based on the provided ISO type and base address.
 * It also handles error reporting for specific conditions when Safety Bus STL
 * (Self-Test Library) is enabled.
 *
 * @param iso_type      The type of ISO (ISO_MASTER or ISO_SLAVE).
 * @param iso_base_addr The base address of the ISO module.
 *
 * @note This function is conditionally compiled based on the configuration macro
 *       `CONFIG_SAFETY_BUS_AXERA_STL`.
 */
static void Bus_Iso_Stat_Check(Iso_M_S_Type iso_type, uint32 iso_base_addr)
{
	boolean in_flush_status = FALSE;
#if (CONFIG_SAFETY_BUS_AXERA_STL == STD_ON)
	DIAG_ERROR(bus_err_m10, (int)DIAG_MID_SAFETY_BUS, (int)DIAG_EID_SAFETY_BUS_SCIC_OUT_M10_ERROR, (int)0);
	DIAG_ERROR(bus_err_s1,  (int)DIAG_MID_SAFETY_BUS, (int)DIAG_EID_SAFETY_BUS_SCIC_OUT_S1_ERROR,  (int)0);
	DIAG_ERROR(bus_err_m9,  (int)DIAG_MID_SAFETY_BUS, (int)DIAG_EID_SAFETY_BUS_SCIC_IN_M9_ERROR,   (int)0);
	DIAG_ERROR(bus_err_s0,  (int)DIAG_MID_SAFETY_BUS, (int)DIAG_EID_SAFETY_BUS_SCIC_IN_S0_ERROR,   (int)0);
	DIAG_ERROR(bus_err_m7,  (int)DIAG_MID_SAFETY_BUS, (int)DIAG_EID_SAFETY_BUS_CE_M7_ERROR,        (int)0);
#endif

	if(ISO_MASTER == iso_type) {
		in_flush_status = (boolean)((REG_READ32(iso_base_addr + ISO_M_MISC_FLUSH) & ISO_M_MISC_FLUSH_MASK_STATUS) >> ISO_M_MISC_FLUSH_SHIFT_STATUS);
	} else if(ISO_SLAVE == iso_type) {
		in_flush_status = (boolean)((REG_READ32(iso_base_addr + ISO_S_MISC_FLUSH) & ISO_S_MISC_FLUSH_MASK_STATUS) >> ISO_S_MISC_FLUSH_SHIFT_STATUS);
	}
	if(TRUE == in_flush_status) {
		if(ISO_MASTER == iso_type) {
			Bus_Debug("INFO: ISO_M  base_addr:0x%x", iso_base_addr);
			Bus_Debug("bypass_sta:0x%x  flush:0x%x  int_cfg:0x%x",
				REG_READ32(iso_base_addr + ISO_M_MISC_BYPASS_STA), REG_READ32(iso_base_addr + ISO_M_MISC_FLUSH), REG_READ32(iso_base_addr + ISO_M_MISC_INT_CFG));
			Bus_Debug("wch cmd0: 0x%x 0x%x 0x%x, rch cmd0: 0x%x 0x%x 0x%x\n",
				REG_READ32(iso_base_addr + ISO_M_WCH_BASE+ISO_M_WCH_INFO_WADDR_H), REG_READ32(iso_base_addr + ISO_M_WCH_BASE+ISO_M_WCH_INFO_WADDR_L), REG_READ32(iso_base_addr + ISO_M_WCH_BASE+ISO_M_WCH_INFO_WID),
				REG_READ32(iso_base_addr + ISO_M_WCH_BASE+ISO_M_RCH_INFO_RADDR_H), REG_READ32(iso_base_addr + ISO_M_WCH_BASE+ISO_M_RCH_INFO_RADDR_L), REG_READ32(iso_base_addr + ISO_M_WCH_BASE+ISO_M_RCH_INFO_RID));
		} else if(ISO_SLAVE == iso_type) { /*PRQA S 2991,2995 */
			Bus_Debug("INFO: ISO_S  base_addr:0x%x", iso_base_addr);
			Bus_Debug("bypass_sta:0x%x  flush:0x%x  int_cfg:0x%x  int_status:0x%x",
				REG_READ32(iso_base_addr + ISO_S_MISC_BYPASS_STA), REG_READ32(iso_base_addr + ISO_S_MISC_FLUSH), REG_READ32(iso_base_addr + ISO_S_MISC_INT_CFG), REG_READ32(iso_base_addr + ISO_S_MISC_INT_STATUS));
			Bus_Debug("wch cmd0: 0x%x 0x%x 0x%x, rch cmd0: 0x%x 0x%x 0x%x\n",
				REG_READ32(iso_base_addr + ISO_S_WCH_BASE+ISO_S_WCH_INFO_WADDR_H), REG_READ32(iso_base_addr + ISO_S_WCH_BASE+ISO_S_WCH_INFO_WADDR_L), REG_READ32(iso_base_addr + ISO_S_WCH_BASE+ISO_S_WCH_INFO_WID),
				REG_READ32(iso_base_addr + ISO_S_WCH_BASE+ISO_S_RCH_INFO_RADDR_H), REG_READ32(iso_base_addr + ISO_S_WCH_BASE+ISO_S_RCH_INFO_RADDR_L), REG_READ32(iso_base_addr + ISO_S_WCH_BASE+ISO_S_RCH_INFO_RID));
		}
	}

	/* Bus STL */
#if (CONFIG_SAFETY_BUS_AXERA_STL == STD_ON)
	if( (TRUE == in_flush_status) && (AXERA_ISO_M_10_BASEADDR == iso_base_addr) ) {
		(void)Diag_SendError(&bus_err_m10);
	}
	if( (TRUE == in_flush_status) && (AXERA_ISO_S_1_BASEADDR == iso_base_addr) ) {
		(void)Diag_SendError(&bus_err_s1);
	}
	if( (TRUE == in_flush_status) && (AXERA_ISO_M_9_BASEADDR == iso_base_addr) ) {
		(void)Diag_SendError(&bus_err_m9);
	}
	if( (TRUE == in_flush_status) && (AXERA_ISO_S_0_BASEADDR == iso_base_addr) ) {
		(void)Diag_SendError(&bus_err_s0);
	}
	if( (TRUE == in_flush_status) && (AXERA_ISO_M_7_BASEADDR == iso_base_addr) ) {
		(void)Diag_SendError(&bus_err_m7);
	}
#endif

	return;
}

/**
 * @brief Interrupt Service Routine (ISR) for handling Safety Bus events.
 *
 * This ISR is responsible for processing and clearing interrupt requests
 * for the Safety Bus. It iterates through all bus isolation (ISO) units
 * and performs the following actions:
 *
 * 1. Checks the status of each ISO unit based on its type (master or slave).
 * 2. Clears the interrupt and exits the interrupt handling for each ISO unit.
 *
 * @return None.
 */
ISR(Safety_Bus_IrqHandle)
{
	uint32 i = 0;

	for(i = 0; i < MAX_BUS_ISO_NUM; i++) {
		if(ISO_MASTER == Bus_Iso_Info[i].iso_type) {
			Bus_Iso_Stat_Check(ISO_MASTER, Bus_Iso_Info[i].iso_base_addr);
		} else if(ISO_SLAVE == Bus_Iso_Info[i].iso_type) {
			Bus_Iso_Stat_Check(ISO_SLAVE,  Bus_Iso_Info[i].iso_base_addr);
		}
	}

	for(i = 0; i < MAX_BUS_ISO_NUM; i++) {
		if(ISO_MASTER == Bus_Iso_Info[i].iso_type) {
			Bus_Iso_Irq_Clr_Exit(ISO_MASTER, Bus_Iso_Info[i].iso_base_addr);
		} else if(ISO_SLAVE == Bus_Iso_Info[i].iso_type) {
			Bus_Iso_Irq_Clr_Exit(ISO_SLAVE,  Bus_Iso_Info[i].iso_base_addr);
		}
	}

	#if (CONFIG_SAFETY_BUS_AXERA_STL == STD_ON)
	Safety_Bus_Reserver_Access_Handler();
	#endif

	return;
}


/**
 * @brief Initializes the Bus module.
 *
 * This function performs the following steps:
 * - Initializes the Bus isolation reset functionality.
 * - Iterates through all Bus isolation configurations and initializes them
 *   based on their type (ISO_MASTER or ISO_SLAVE).
 * - If the Safety Test Library (STL) is enabled, initializes the STL functions
 *   and reports an error if the initialization fails.
 *
 * @note The STL initialization is conditional and depends on the configuration
 *       macro `CONFIG_SAFETY_BUS_AXERA_STL`.
 *
 * @return void
 */
void Bus_Init(void)
{
	/* Bus basic functions */
	uint32 i = 0;

	Bus_Iso_Eb_Rst_Init();

	for(i = 0; i < MAX_BUS_ISO_NUM; i++) {
		if(ISO_MASTER == Bus_Iso_Info[i].iso_type) {
			Bus_Iso_Init(ISO_MASTER, Bus_Iso_Info[i].iso_base_addr);
		} else if(ISO_SLAVE == Bus_Iso_Info[i].iso_type) {
			Bus_Iso_Init(ISO_SLAVE,  Bus_Iso_Info[i].iso_base_addr);
		}
	}

	/* Bus STL */
#if (CONFIG_SAFETY_BUS_AXERA_STL == STD_ON)
	Std_ReturnType ret = E_OK;

	ret = Bus_Stl_Init();
	if (ret != (Std_ReturnType)E_OK) {
		/* Report error */
		Bus_Print("Failed to init bus stl\n");
	}
#endif

	return;
}

#define BUS_STOP_SEC_CODE
#include "Bus_MemMap.h"


#ifdef __cplusplus
}
#endif
