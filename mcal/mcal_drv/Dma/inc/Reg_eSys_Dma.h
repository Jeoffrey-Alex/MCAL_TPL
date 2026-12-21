/**
*   @file    Reg_eSys_Dma.h
*
*   @version 1.0.0
*   @brief   AUTOSAR Dma module Registers
*   @details Contains information about the Dma's registers
*
*   @addtogroup  Dma
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : DMA PER
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef REG_ESYS_DMA_H
#define REG_ESYS_DMA_H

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
* @violates @ref Reg_eSys_Dma_h_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice*/
#include "Dma.h"
#include "Reg_eSys.h"
#include "StdRegMacros.h"
#include "McalLib.h"

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/

/**
* @{
* @brief DMA module registers address
*/
#define AX_DMAPER_CHN_EN                (AXERA_DMA_PER_2_BASEADDR + (uint32)0x00UL)
#define CHN_MASK                        ((uint32)0xFFFFUL)
#define AX_DMAPER_CTRL                  (AXERA_DMA_PER_2_BASEADDR + (uint32)0x04UL)
#define LLI_BLOCK_SMALLER_MSIZE_SHIFT   ((uint32)18UL)
#define LLI_BLOCK_SMALLER_MSIZE_MASK    ((uint32)1UL)
#define LLI_RD_PREFETCH_SHIFT           ((uint32)17UL)
#define LLI_RD_PREFETCH_MASK            ((uint32)1UL)
#define LLI_SUSPEND_EN_SHIFT            ((uint32)16UL)
#define LLI_SUSPEND_EN_MASK             ((uint32)1UL)
#define LLI_CHN_SUSPEND_EN_SHIFT        ((uint32)0UL)
#define LLI_CHN_SUSPEND_EN_MASK         ((uint32)0xFFFFUL)
#define AX_DMAPER_START                 (AXERA_DMA_PER_2_BASEADDR + (uint32)0x0CUL)
#define AX_DMAPER_STA                   (AXERA_DMA_PER_2_BASEADDR + (uint32)0x10UL)
#define AX_DMAPER_TIMEOUT_REQ           (AXERA_DMA_PER_2_BASEADDR + (uint32)0x14UL)
#define AX_DMAPER_TIMEOUT_RD            (AXERA_DMA_PER_2_BASEADDR + (uint32)0x18UL)
#define REQ_TIMEMOUT_CHN_SEL_SHIFT      ((uint32)5UL)
#define REQ_TIMEMOUT_CHN_SEL_MASK       ((uint32)0xFUL)
#define TIMEMOUT_BYPASS_SHIFT           ((uint32)4UL)
#define TIMEMOUT_BYPASS_MASK            ((uint32)1UL)
#define TIMEMOUT_LVL_SEL_SHIFT          ((uint32)0UL)
#define TIMEMOUT_LVL_MASK               ((uint32)0xFUL)
#define AX_DMAPER_CHN_PRIORITY          (AXERA_DMA_PER_2_BASEADDR + (uint32)0x1CUL)
#define AX_DMAPER_CHN_LLI_H(x)          (AXERA_DMA_PER_2_BASEADDR + (uint32)0x20UL + (uint32)(x) * 0x8UL)
#define AX_DMAPER_CHN_LLI_L(x)          (AXERA_DMA_PER_2_BASEADDR + (uint32)0x24UL + (uint32)(x) * 0x8UL)
#define AX_DMAPER_CLEAR                 (AXERA_DMA_PER_2_BASEADDR + (uint32)0xA0UL)
#define TOTAL_CLR_EN_SHIFT              ((uint32)16UL)
#define TOTAL_CLR_EN_MASK               ((uint32)1UL)
#define CHN_CLR_EN_SHIFT                ((uint32)0UL)
#define CHN_CLR_EN_MASK                 ((uint32)0xFFFFUL)

#define AX_DMAPER_HIGH_PERF             (AXERA_DMA_PER_2_BASEADDR + (uint32)0xA4UL)
#define AX_DMAPER_INT_GLB_MASK          (AXERA_DMA_PER_2_BASEADDR + (uint32)0xD8UL)
#define AX_DMAPER_INT_GLB_RAW           (AXERA_DMA_PER_2_BASEADDR + (uint32)0xDCUL)
#define AX_DMAPER_INT_GLB_STA           (AXERA_DMA_PER_2_BASEADDR + (uint32)0xE0UL)
#define AX_DMAPER_INT_RESP_ERR_MASK     (AXERA_DMA_PER_2_BASEADDR + (uint32)0xE4UL)
#define AX_DMAPER_INT_RESP_ERR_CLR      (AXERA_DMA_PER_2_BASEADDR + (uint32)0xE8UL)
#define AX_DMAPER_INT_RESP_ERR_RAW      (AXERA_DMA_PER_2_BASEADDR + (uint32)0xECUL)
#define AX_DMAPER_INT_RESP_ERR_STA      (AXERA_DMA_PER_2_BASEADDR + (uint32)0xF0UL)
#define AX_DMAPER_INT_MASK(x)           (AXERA_DMA_PER_2_BASEADDR + (uint32)0xF4UL + (uint32)(x) * 0x10UL)
#define AX_DMAPER_INT_CLR(x)            (AXERA_DMA_PER_2_BASEADDR + (uint32)0xF8UL + (uint32)(x) * 0x10UL)
#define AX_DMAPER_INT_RAW(x)            (AXERA_DMA_PER_2_BASEADDR + (uint32)0xFCUL + (uint32)(x) * 0x10UL)
#define AX_DMAPER_INT_STA(x)            (AXERA_DMA_PER_2_BASEADDR + (uint32)0x100UL + (uint32)(x) * 0x10UL)
#define AX_DMAPER_SRC_ADDR_H(x)         (AXERA_DMA_PER_2_BASEADDR + (uint32)0x1F4UL + (uint32)(x) * 0x10UL)
#define AX_DMAPER_SRC_ADDR_L(x)         (AXERA_DMA_PER_2_BASEADDR + (uint32)0x1F8UL + (uint32)(x) * 0x10UL)
#define AX_DMAPER_DST_ADDR_H(x)         (AXERA_DMA_PER_2_BASEADDR + (uint32)0x1FCUL + (uint32)(x) * 0x10UL)
#define AX_DMAPER_DST_ADDR_L(x)         (AXERA_DMA_PER_2_BASEADDR + (uint32)0x200UL + (uint32)(x) * 0x10UL)


/* for safety_sys dma_per*/
#define AX_DMAPER_SAFETY_REQ_BASE       ((uint32)0x601000UL)
#define AX_DMAPER_SAFETY_REQ_SEL_SET(x) (AX_DMAPER_SAFETY_REQ_BASE + (uint32)0x174UL + (uint32)(x) * 0xCUL)
#define AX_DMAPER_SAFETY_REQ_SEL_CLR(x) (AX_DMAPER_SAFETY_REQ_BASE + (uint32)0x178UL + (uint32)(x) * 0xCUL)
#define AX_DMAPER_SAFETY_BOOT_SET       (AX_DMAPER_SAFETY_REQ_BASE + (uint32)0x10UL)
#define AX_DMAPER_SAFETY_BOOT_CLR       (AX_DMAPER_SAFETY_REQ_BASE + (uint32)0x14UL)
#define AX_DMAPER_SAFETY_BOOT_SHIFT     ((uint32)0UL)
#define AX_DMAPER_REQ_ID_FOR_CAN2       (18)
#define AX_DMAPER_REQ_ID_FOR_CAN3       (19)
#define AX_DMAPER_REQ_ID_FOR_CAN4       (20)
#define AX_DMAPER_REQ_ID_FOR_CAN5       (21)
#define AX_DMAPER_REQ_ID_FOR_CAN6       (22)

#define AX_DMAPER_SAFETY_CLK_RST_BASE   ((uint32)0x600000UL)
#define AX_DMAPER_SAFETY_CLK_EB_SET     (AX_DMAPER_SAFETY_CLK_RST_BASE + (uint32)0x444UL)
#define AX_DMAPER_SAFETY_CLK_EB_CLR     (AX_DMAPER_SAFETY_CLK_RST_BASE + (uint32)0x844UL)
#define AX_DMAPER_SAFETY_RST_SET        (AX_DMAPER_SAFETY_CLK_RST_BASE + (uint32)0x524UL)
#define AX_DMAPER_SAFETY_RST_CLR        (AX_DMAPER_SAFETY_CLK_RST_BASE + (uint32)0x924UL)
#define AX_DMAPER_SAFETY_ACLK_SHIFT     ((uint32)1UL)
#define AX_DMAPER_SAFETY_PCLK_SHIFT     ((uint32)0UL)
#define AX_DMAPER_SAFETY_PRST_SHIFT     ((uint32)10UL)
#define AX_DMAPER_SAFETY_ARST_SHIFT     ((uint32)11UL)

#define MAX_BLK_SIZE                    ((uint32)0x3FFFF0UL)
#define LLI_SIZE                        ((uint32)0x40UL)
#define MAX_LLI_NUM                     (15U)
#define MAX_DMAPER_CHN                  ((uint32)8UL)
#define MAX_DMAPER_REQ                  (0x7FU) //GENMASK(6, 0)

enum {
    CHN_SUSPEND      = 0xFFFF, //GENMASK(15, 0),
    AXI_LLI_RD_BUSY  = BIT(16),
    AXI_SRC_RD_BUSY  = BIT(17),
    AXI_WR_BUSY      = BIT(18),
    STA_SUSPEND      = BIT(19),
};

enum {
    INT_RESP_ERR      = BIT(16),
    RESP_ALL_ERR      = 0x000F, //GENMASK(3, 0),
    RD_TIMEOUT_ERR    = BIT(3),
    DST_WR_RESP_ERR   = BIT(2),
    SRC_RD_RESP_ERR   = BIT(1),
    LLI_RD_RESP_ERR   = BIT(0),
    GLB_CHN_INT       = 0xFFFF, //GENMASK(15, 0),
    CHN_INTR_ALL      = 0x003F, //GENMASK(5, 0),
    HSK_TIMEOUT_ERR   = BIT(2),
    CHN_BLOCK_DONE    = BIT(1),
    CHN_TRANSF_DONE   = BIT(0),
};


#ifdef __cplusplus
}
#endif

#endif  /* REG_ESYS_DMA_H */

/** @} */
