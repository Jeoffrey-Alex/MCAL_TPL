/**
*   @file    Reg_eSys_Axdma.h
*
*   @version 1.0.0
*   @brief   AUTOSAR Axdma module Registers
*   @details Contains information about the Axdma's registers
*
*   @addtogroup  Axdma
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : AXDMA
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef REG_ESYS_AXDMA_H
#define REG_ESYS_AXDMA_H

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
* @violates @ref Reg_eSys_Axdma_h_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice*/
#include "Axdma.h"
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
* @brief AX_DMA module registers address
*/
#define AXDMA_REG_CH               (AXERA_DMA_1_BASEADDR + 0x00U)
#define AXDMA_REG_CTRL             (AXERA_DMA_1_BASEADDR + 0x04U)
#define AXDMA_REG_TRIG             (AXERA_DMA_1_BASEADDR + 0x08U)
#define AXDMA_REG_START            (AXERA_DMA_1_BASEADDR + 0x0CU)
#define AXDMA_REG_STA              (AXERA_DMA_1_BASEADDR + 0x10U)
#define AXDMA_REG_LLI_BASE_H       (AXERA_DMA_1_BASEADDR + 0x14U)
#define AXDMA_REG_LLI_BASE_L       (AXERA_DMA_1_BASEADDR + 0x18U)
#define AXDMA_REG_CLEAR            (AXERA_DMA_1_BASEADDR + 0x1CU)
#define AXDMA_REG_INT_GLB_MASK     (AXERA_DMA_1_BASEADDR + 0xECU)
#define AXDMA_REG_INT_GLB_RAW      (AXERA_DMA_1_BASEADDR + 0xF0U)
#define AXDMA_REG_INT_GLB_STA      (AXERA_DMA_1_BASEADDR + 0xF4U)
#define AXDMA_REG_INT_MASK         (AXERA_DMA_1_BASEADDR + 0xF8U)
#define AXDMA_REG_INT_CLR          (AXERA_DMA_1_BASEADDR + 0xFCU)
#define AXDMA_REG_INT_RAW          (AXERA_DMA_1_BASEADDR + 0x100U)
#define AXDMA_REG_INT_MASK_X(x)    (AXERA_DMA_1_BASEADDR + 0xF8U + (uint32)(x) * 0x10U)
#define AXDMA_REG_INT_CLR_X(x)     (AXERA_DMA_1_BASEADDR + 0xFCU + (uint32)(x) * 0x10U)
#define AXDMA_REG_INT_RAW_X(x)     (AXERA_DMA_1_BASEADDR + 0x100U + (uint32)(x) * 0x10U)
#define AXDMA_REG_INT_STA_X(x)     (AXERA_DMA_1_BASEADDR + 0x104U + (uint32)(x) * 0x10U)
#define AXDMA_REG_CHECKSUME        (AXERA_DMA_1_BASEADDR + 0x20U)

#define AXDMA_CH0                  (0x1)
#define AXDMA_START                (0x1)
#define AXDMA_TRIG_CH0             (0x0)
#define AXDMA_OFF_TYPE_64B         (0x0)
#define AXDMA_INT_MASK             (0x3D)
#define AXDMA_INT_CLR              (0x3F)
#define AXDMA_XFER_ERR             (0x38U)
#define AXDMA_XFER_DONE            (0x01U)


#define AXDMA_PCLK_SHIFT           (2)
#define AXDMA_ACLK_SHIFT           (3)
#define AXDMA_PRST_SHIFT           (12)
#define AXDMA_ARST_SHIFT           (13)

#define AXDMA_CLK_EB               (BIT(AXDMA_PCLK_SHIFT) | BIT(AXDMA_ACLK_SHIFT))
#define AXDMA_SW_RESET             (BIT(AXDMA_PRST_SHIFT) | BIT(AXDMA_ARST_SHIFT))
#define AXDMA_CLK_EB_SET           (AXERA_WRAP_CK_RST_BASEADDR + 0x444U)
#define AXDMA_CLK_EB_CLR           (AXERA_WRAP_CK_RST_BASEADDR + 0x844U)
#define AXDMA_SW_RESET_SET         (AXERA_WRAP_CK_RST_BASEADDR + 0x524U)
#define AXDMA_SW_RESET_CLR         (AXERA_WRAP_CK_RST_BASEADDR + 0x924U)


#ifdef __cplusplus
}
#endif

#endif  /* REG_ESYS_AXDMA_H */

/** @} */
