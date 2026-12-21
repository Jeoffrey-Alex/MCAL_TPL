/**
*   @file    Reg_eSys_Mcu.h
*
*   @version 1.0.0
*   @brief   AUTOSAR Mcu module Registers
*   @details Contains information about the Mcu's registers
*
*   @addtogroup  Mcu
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : none
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef REG_ESYS_MCU_H
#define REG_ESYS_MCU_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/**
* @brief Include Memory mapping specification
* @violates @ref Reg_eSys_Mcu_h_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice*/
#include "Reg_eSys_Common.h"

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define REG_ESYS_MCU_VENDOR_ID                    212
#define REG_ESYS_MCU_AR_RELEASE_MAJOR_VERSION     4
#define REG_ESYS_MCU_AR_RELEASE_MINOR_VERSION     4
#define REG_ESYS_MCU_AR_RELEASE_REVISION_VERSION  0
#define REG_ESYS_MCU_SW_MAJOR_VERSION             1
#define REG_ESYS_MCU_SW_MINOR_VERSION             0
#define REG_ESYS_MCU_SW_PATCH_VERSION             3

/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and include file are of the same vendor */
#if (REG_ESYS_COMMON_VENDOR_ID != REG_ESYS_MCU_VENDOR_ID)
    #error "Reg_eSys_Common.h and Reg_eSys_Mcu.h have different vendor ids"
#endif

/* Check if current file and include file are of the same Autosar version */
#if ((REG_ESYS_COMMON_AR_RELEASE_MAJOR_VERSION != REG_ESYS_MCU_AR_RELEASE_MAJOR_VERSION) || \
     (REG_ESYS_COMMON_AR_RELEASE_MINOR_VERSION != REG_ESYS_MCU_AR_RELEASE_MINOR_VERSION) || \
     (REG_ESYS_COMMON_AR_RELEASE_REVISION_VERSION != REG_ESYS_MCU_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Reg_eSys_Common.h and Reg_eSys_Mcu.h are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/

/**
* @{
* @brief safety island glb module registers address
*/
#define GLB_OCM_ADDR32()                                (AXERA_SAFETY_SYS_GLB_BASEADDR + (uint32)0xE4UL)

/**
* @{
* @brief safety island glb_aon module registers address
*/
#define GLB_AON_SAFETY_CTRL_ADDR32()                    (AXERA_GLB_AON_BASEADDR + (uint32)0x00UL)

#define GLB_AON_SAFETY_CTRL_SET_ADDR32()                (AXERA_GLB_AON_BASEADDR + (uint32)0x04UL)

#define GLB_AON_SAFETY_CTRL_CLR_ADDR32()                (AXERA_GLB_AON_BASEADDR + (uint32)0x08UL)

#define GLB_AON_SAFETY_RST_CTRL_ADDR32()                (AXERA_GLB_AON_BASEADDR + (uint32)0x0CUL)

#define GLB_AON_SAFETY_RST_CTRL_SET_ADDR32()            (AXERA_GLB_AON_BASEADDR + (uint32)0x10UL)

#define GLB_AON_SAFETY_RST_CTRL_CLR_ADDR32()            (AXERA_GLB_AON_BASEADDR + (uint32)0x14UL)

#define GLB_AON_SAFETY_RST_ALARM_ADDR32()               (AXERA_GLB_AON_BASEADDR + (uint32)0x18UL)

#define GLB_AON_BOOT_ADDR32()                           (AXERA_GLB_AON_BASEADDR + (uint32)0x1CUL)

#define GLB_AON_CLK_AUX_ADDR32()                        (AXERA_GLB_AON_BASEADDR + (uint32)0xF0UL)

/**
* @{
* @brief safety island top_ck_rst registers address
*/
#define TOP_CK_RST_CLK_MUX_0_ADDR32()                  (AXERA_TOP_CK_RST_BASEADDR + (uint32)0x0UL)

#define TOP_CK_RST_CLK_M_EB_0_ADDR32()                 (AXERA_TOP_CK_RST_BASEADDR + (uint32)0x20UL)

#define TOP_CK_RST_CLK_G_EB_0_ADDR32()                 (AXERA_TOP_CK_RST_BASEADDR + (uint32)0x40UL)

#define TOP_CK_RST_SW_RST_0_ADDR32()                   (AXERA_TOP_CK_RST_BASEADDR + (uint32)0x120UL)

#define TOP_CK_RST_CLK_M_EB_0_SET_ADDR32()             (AXERA_TOP_CK_RST_BASEADDR + (uint32)0x420UL)

#define TOP_CK_RST_CLK_G_EB_0_SET_ADDR32()             (AXERA_TOP_CK_RST_BASEADDR + (uint32)0x440UL)

#define TOP_CK_RST_CLK_M_EB_0_CLR_ADDR32()             (AXERA_TOP_CK_RST_BASEADDR + (uint32)0x820UL)

#define TOP_CK_RST_SW_RST_0_CLR_ADDR32()               (AXERA_TOP_CK_RST_BASEADDR + (uint32)0x920UL)

/**
* @{
* @brief fcu_cfg registers address
*/
#define FCU_CFG_SW_DATA0_SET()                         (AXERA_FCU_BASEADDR + (uint32)0x4UL)


/**
* @brief OCM registers bit mask.
*/
#define OCM_RAM_INIT_MASK_U32                           ((uint32)0x00000002UL)

/**
* @brief safety_rst_alarm registers bit mask.
*/
#define SAFETY_RST_ALARM_ABORT_SWRST_ALARM_MASK_U32     ((uint32)0x00000001UL)
#define SAFETY_RST_ALARM_ABORT_FOSU_ALARM_MASK_U32      ((uint32)0x00000002UL)
#define SAFETY_RST_ALARM_ABORT_FCU_ALARM_MASK_U32       ((uint32)0x00000004UL)
#define SAFETY_RST_ALARM_ABORT_WDT4_ALARM_MASK_U32      ((uint32)0x00000008UL)
#define SAFETY_RST_ALARM_ABORT_WDT5_ALARM_MASK_U32      ((uint32)0x00000010UL)
#define SAFETY_RST_ALARM_ABORT_THM_ALARM_MASK_U32       ((uint32)0x00000020UL)
#define SAFETY_RST_ALARM_ABORT_LBIST_ALARM_MASK_U32     ((uint32)0x00000040UL)

/**
* @brief safety_rst_ctrl registers bit mask.
*/
#define SAFETY_RST_CTRL_ABORT_CLR_MASK_U32              ((uint32)0x0000007FUL)
#define SAFETY_RST_CTRL_CHIP_RST_SW_MASK_U32            ((uint32)0x00000080UL)

/**
* @brief top clk_mux_0 registers bit mask.
*/
#define TOP_CLK_MUX_0_CLK_SAFE_FOSU_SEL_MASK_U32        ((uint32)0x00000001UL)

/**
* @brief top clk_m_eb_0 registers bit mask.
*/
#define TOP_CLK_M_EB_0_SAFE_FOSU_EB_MASK_U32            ((uint32)0x00000001UL)

/**
* @brief top clk_m_eb_0_set registers bit mask.
*/
#define TOP_CLK_M_EB_0_SET_SAFE_FOSU_EB_SET_MASK_U32    ((uint32)0x00000001UL)

/**
* @brief top clk_m_eb_0_clr registers bit mask.
*/
#define TOP_CLK_M_EB_0_CLR_SAFE_FOSU_EB_CLR_MASK_U32    ((uint32)0x00000001UL)

/**
* @brief top clk_m_eb_0_set registers bit mask.
*/
#define TOP_CLK_G_EB_0_SET_PCLK_SAFE_PINREG_EB_SET_MASK_U32     ((uint32)0x00000001UL)
#define TOP_CLK_G_EB_0_SET_CLK_SAFE_LPC_EB_SET_MASK_U32         ((uint32)0x00000002UL)
#define TOP_CLK_G_EB_0_SET_CLK_SAFE_EFS_CTRL0_EB_SET_MASK_U32   ((uint32)0x00000004UL)
#define TOP_CLK_G_EB_0_SET_CLK_SAFE_EFS_CTRL1_EB_SET_MASK_U32   ((uint32)0x00000008UL)
#define TOP_CLK_G_EB_0_SET_PCLK_SAFETY_PLL_CTRL_EB_SET_MASK_U32 ((uint32)0x00000010UL)

/**
* @brief top sw_rst_0_clr registers bit mask.
*/
#define TOP_SW_RST_0_CLR_SAFE_PINREG_SW_PRST_CLR_MASK_U32       ((uint32)0x00000001UL)
#define TOP_SW_RST_0_CLR_SAFE_LPC_SW_RST_CLR_MASK_U32           ((uint32)0x00000002UL)
#define TOP_SW_RST_0_CLR_SAFETY_PLL_CTRL_SW_PRST_CLR_MASK_U32   ((uint32)0x00000004UL)

/**
* @brief fcu_cfg registers bit mask.
*/
#define FCU_CFG_SW_DATA0_SET_R5F_SUCCESS_MASK_U32       ((uint32)0x80000000UL)

#ifdef __cplusplus
}
#endif

#endif  /* REG_ESYS_MCU_H */

/** @} */
