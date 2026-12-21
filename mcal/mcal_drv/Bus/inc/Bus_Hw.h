/**
*   @file Bus_Hw.h
*   @version 1.0.0
*
*   @brief    BUS CDD driver external interface
*   @details  ...
*
*   @addtogroup BUS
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


#ifndef BUS_HW_H_
#define BUS_HW_H_

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */

#ifdef __cplusplus
extern "C"
{
#endif

/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */
/* Bus axi_iso_m regs offset */
#define ISO_M_MISC_BASE         (0x0U)
#define ISO_M_MISC_SW_RST       (ISO_M_MISC_BASE + 0x0U)
#define ISO_M_MISC_CFG_UPDATE   (ISO_M_MISC_BASE + 0xcU)
#define ISO_M_MISC_FAULT_INJECT (ISO_M_MISC_BASE + 0x18U)
#define ISO_M_MISC_FLUSH        (ISO_M_MISC_BASE + 0x24U)
#define ISO_M_MISC_FLUSH_SET    (ISO_M_MISC_BASE + 0x28U)
#define ISO_M_MISC_FLUSH_CLR    (ISO_M_MISC_BASE + 0x2cU)
#define ISO_M_MISC_GLB_CFG      (ISO_M_MISC_BASE + 0x30U)
#define ISO_M_MISC_INT_CFG      (ISO_M_MISC_BASE + 0x3cU)
#define ISO_M_MISC_INT_CFG_SET  (ISO_M_MISC_BASE + 0x40U)
#define ISO_M_MISC_INT_CFG_CLR  (ISO_M_MISC_BASE + 0x44U)
#define ISO_M_MISC_FAULT_CFG    (ISO_M_MISC_BASE + 0x48U)
#define ISO_M_MISC_TWOS         (ISO_M_MISC_BASE + 0x54U)
#define ISO_M_MISC_TROS         (ISO_M_MISC_BASE + 0x58U)
#define ISO_M_MISC_BYPASS_STA   (ISO_M_MISC_BASE + 0x5CU)

#define ISO_M_MISC_SW_RST_MASK_RST              BIT(0)

#define ISO_M_MISC_CFG_UPDATE_MASK_UPDATE       BIT(0)

#define ISO_M_MISC_FLUSH_SHIFT_STATUS           (2U)
#define ISO_M_MISC_FLUSH_MASK_STATUS            BIT(2)
#define ISO_M_MISC_FLUSH_MASK_ENTER             BIT(1)
#define ISO_M_MISC_FLUSH_MASK_EXIT              BIT(0)

#define ISO_M_MISC_FLUSH_SET_MASK_ENTER_SW_SET  BIT(1)
#define ISO_M_MISC_FLUSH_SET_MASK_EXIT_SW_SET   BIT(0)

#define ISO_M_MISC_FLUSH_CLR_MASK_ENTER_SW_CLR  BIT(1)
#define ISO_M_MISC_FLUSH_CLR_MASK_EXIT_SW_CLR   BIT(0)

#define ISO_M_MISC_GLB_CFG_SHIFT_TIMEOUT_VALUE  (16U)
#define ISO_M_MISC_GLB_CFG_MASK_FAULT_INT_EN    BIT(3)
#define ISO_M_MISC_GLB_CFG_MASK_RD_CHN_BYPASS   BIT(2)
#define ISO_M_MISC_GLB_CFG_MASK_WR_CHN_BYPASS   BIT(1)
#define ISO_M_MISC_GLB_CFG_MASK_AUTO_GT_EN      BIT(0)

#define ISO_M_MISC_INT_CFG_SET_INT_CLR_SET      BIT(0)
#define ISO_M_MISC_INT_CFG_CLR_INT_CLR_CLR      BIT(0)
#define ISO_M_MISC_INT_CFG_CLR_SHIFT_INT_MASK_CLR (8U)


#define ISO_M_WCH_BASE          (0x2000U)
#define ISO_M_WCH_CMD_CNT       (256U)
#define ISO_M_WCH_INFO_WADDR_H  (0x0U)
#define ISO_M_WCH_INFO_WADDR_L  (0x4U)
#define ISO_M_WCH_INFO_WID      (0x8U)

#define ISO_M_RCH_BASE          (0x3000U)
#define ISO_M_RCH_CMD_CNT       (256U)
#define ISO_M_RCH_INFO_RADDR_H  (0x0U)
#define ISO_M_RCH_INFO_RADDR_L  (0x4U)
#define ISO_M_RCH_INFO_RID      (0x8U)


/* Bus axi_iso_s regs offset */
#define ISO_S_MISC_BASE         (0x0U)
#define ISO_S_MISC_SW_RST       (ISO_S_MISC_BASE + 0x0U)
#define ISO_S_MISC_CFG_UPDATE   (ISO_S_MISC_BASE + 0xcU)
#define ISO_S_MISC_FAULT_INJECT (ISO_S_MISC_BASE + 0x18U)
#define ISO_S_MISC_FLUSH        (ISO_S_MISC_BASE + 0x24U)
#define ISO_S_MISC_FLUSH_SET    (ISO_S_MISC_BASE + 0x28U)
#define ISO_S_MISC_FLUSH_CLR    (ISO_S_MISC_BASE + 0x2cU)
#define ISO_S_MISC_GLB_CFG      (ISO_S_MISC_BASE + 0x30U)

#define ISO_S_MISC_INT_STATUS   (ISO_S_MISC_BASE + 0x3cU)
#define ISO_S_MISC_INT_CFG      (ISO_S_MISC_BASE + 0x40U)
#define ISO_S_MISC_INT_CFG_SET  (ISO_S_MISC_BASE + 0x44U)
#define ISO_S_MISC_INT_CFG_CLR  (ISO_S_MISC_BASE + 0x48U)

#define ISO_S_MISC_FAULT_CFG    (ISO_S_MISC_BASE + 0x4CU)
#define ISO_S_MISC_TWOS         (ISO_S_MISC_BASE + 0x58U)
#define ISO_S_MISC_TROS         (ISO_S_MISC_BASE + 0x5CU)
#define ISO_S_MISC_BYPASS_STA   (ISO_S_MISC_BASE + 0x60U)

#define ISO_S_MISC_SW_RST_MASK_RST              BIT(0)

#define ISO_S_MISC_CFG_UPDATE_MASK_UPDATE       BIT(0)

#define ISO_S_MISC_FLUSH_SHIFT_STATUS           (2U)
#define ISO_S_MISC_FLUSH_MASK_STATUS            BIT(2)
#define ISO_S_MISC_FLUSH_MASK_ENTER             BIT(1)
#define ISO_S_MISC_FLUSH_MASK_EXIT              BIT(0)

#define ISO_S_MISC_FLUSH_SET_MASK_ENTER_SET     BIT(1)
#define ISO_S_MISC_FLUSH_SET_MASK_EXIT_SET      BIT(0)

#define ISO_S_MISC_FLUSH_CLR_MASK_ENTER_CLR     BIT(1)
#define ISO_S_MISC_FLUSH_CLR_MASK_EXIT_CLR      BIT(0)

#define ISO_S_MISC_GLB_CFG_SHIFT_TIMEOUT_VALUE  (16U)
#define ISO_S_MISC_GLB_CFG_MASK_FAULT_INT_EN    BIT(3)
#define ISO_S_MISC_GLB_CFG_MASK_RD_CHN_BYPASS   BIT(2)
#define ISO_S_MISC_GLB_CFG_MASK_WR_CHN_BYPASS   BIT(1)
#define ISO_S_MISC_GLB_CFG_MASK_AUTO_GT_EN      BIT(0)

#define ISO_S_MISC_INT_CFG_SET_INT_CLR_SET      BIT(0)
#define ISO_S_MISC_INT_CFG_CLR_INT_CLR_CLR      BIT(0)
#define ISO_S_MISC_INT_CFG_CLR_SHIFT_INT_MASK_CLR (16U)


#define ISO_S_WCH_BASE          (0x1000U)
#define ISO_S_WCH_CMD_CNT       (256U)
#define ISO_S_WCH_INFO_WADDR_H  (0x0U)
#define ISO_S_WCH_INFO_WADDR_L  (0x4U)
#define ISO_S_WCH_INFO_WID      (0x8U)

#define ISO_S_RCH_BASE          (0x2000U)
#define ISO_S_RCH_CMD_CNT       (512U)
#define ISO_S_RCH_INFO_RADDR_H  (0x0U)
#define ISO_S_RCH_INFO_RADDR_L  (0x4U)
#define ISO_S_RCH_INFO_RID      (0x8U)


/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */


/* ========================================================================== */
/*                          Function Declarations                             */
/* ========================================================================== */

#ifdef __cplusplus
}
#endif

#endif  /* #ifndef BUS_H_ */

/* @} */
