/**
*   @file    Irq.h
*   @implements Irq.h_Artifact
*   @version 1.0.0
*
*   @brief   Irq head file.
*   @details Irq driver header file, containing the API specification and other variables
*              and functions that are exported by the Irq driver.
*
*   @addtogroup Irq_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : GIC
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/
#ifndef IRQ_H
#define IRQ_H

#ifdef __cplusplus
extern "C"{
#endif

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Std_Types.h"

/*=================================================================================================
*                                      DEFINES AND MACROS
=================================================================================================*/
/* Interrupt vector number define */
#define IRQ_NUM_ISP_ISP2AUX                   (0U)
#define IRQ_NUM_ISP_SIF2AUX                   (1U)
#define IRQ_NUM_ISP_IFE2AUX                   (2U)
#define IRQ_NUM_ISP_ITP2AUX                   (3U)
#define IRQ_NUM_SAFETY_DMA_PER                (4U)
#define IRQ_NUM_SAFETY_DMA_1                  (5U)
#define IRQ_NUM_SAFETY_NSEC_GPIO_1            (6U)
#define IRQ_NUM_SAFETY_SEC_GPIO_1             (7U)
#define IRQ_NUM_SAFETY_NSEC_GPIO_2            (8U)
#define IRQ_NUM_SAFETY_SEC_GPIO_2             (9U)
#define IRQ_NUM_SAFETY_NSEC_GPIO_3            (10U)
#define IRQ_NUM_SAFETY_SEC_GPIO_3             (11U)
#define IRQ_NUM_SAFETY_I2C_M_2                (12U)
#define IRQ_NUM_SAFETY_I2C_M_3                (13U)
#define IRQ_NUM_SAFETY_UART_0                 (14U)
#define IRQ_NUM_SAFETY_SPI_M_1                (15U)
#define IRQ_NUM_SAFETY_SPI_M_2                (16U)
#define IRQ_NUM_SAFETY_SPI_M_3                (17U)
#define IRQ_NUM_SAFETY_SPI_M_4                (18U)
#define IRQ_NUM_SAFETY_SPI_M_6                (19U)
#define IRQ_NUM_SAFETY_SPI_SLV_0              (20U)
#define IRQ_NUM_SAFETY_CAN_2                  (21U)
#define IRQ_NUM_SAFETY_CAN_3                  (22U)
#define IRQ_NUM_SAFETY_CAN_4                  (23U)
#define IRQ_NUM_SAFETY_CAN_5                  (24U)
#define IRQ_NUM_SAFETY_CAN_6                  (25U)
#define IRQ_NUM_SAFETY_SYNC_TIMESTAMP         (26U)
#define IRQ_NUM_SAFETY_PWM_1                  (27U)
#define IRQ_NUM_SAFETY_PWM_2                  (28U)
#define IRQ_NUM_SAFETY_TMR32_4                (29U)
#define IRQ_NUM_SAFETY_TMR32_5                (30U)
#define IRQ_NUM_SAFETY_TMR32_6                (31U)
#define IRQ_NUM_SAFETY_TMR32_7                (32U)
#define IRQ_NUM_SAFETY_TMR32_8                (33U)
#define IRQ_NUM_SAFETY_TMR32_9                (34U)
#define IRQ_NUM_SAFETY_TMR32_10               (35U)
#define IRQ_NUM_SAFETY_TMR32_11               (36U)
#define IRQ_NUM_SAFETY_WWDT_4                 (37U)
#define IRQ_NUM_SAFETY_WWDT_5                 (38U)
#define IRQ_NUM_SAFETY_RESERVED               (39U)
#define IRQ_NUM_SAFETY_MAILBOX1_3             (40U)
#define IRQ_NUM_SAFETY_MAILBOX1_4             (41U)
#define IRQ_NUM_SAFETY_SEMA                   (42U)
#define IRQ_NUM_SAFETY_THM_CTRL_0             (43U)
#define IRQ_NUM_SAFETY_QSPI                   (44U)
#define IRQ_NUM_SAFETY_RGMII_0                (45U)
#define IRQ_NUM_SAFETY_AXERA_CRC_1            (46U)
#define IRQ_NUM_SAFETY_FCU                    (47U)
#define IRQ_NUM_SAFETY_FCU_NMI                (48U)
#define IRQ_NUM_SAFETY_SEC_CE_0               (49U)
#define IRQ_NUM_SAFETY_NSEC_CE_0              (50U)
#define IRQ_NUM_SAFETY_SEC_CE_1               (51U)
#define IRQ_NUM_SAFETY_NSEC_CE_1              (52U)
#define IRQ_NUM_SAFETY_SEC_CE_2               (53U)
#define IRQ_NUM_SAFETY_NSEC_CE_2              (54U)
#define IRQ_NUM_SAFETY_EFUSE                  (55U)
#define IRQ_NUM_SAFETY_GZIP                   (56U)
#define IRQ_NUM_SAFETY_FAB                    (57U)
#define IRQ_NUM_SAFETY_WAKEUP_PMU             (58U)
#define IRQ_NUM_SAFETY_PMU                    (59U)
#define IRQ_NUM_SAFETY_DEB_GPIO               (60U)
#define IRQ_NUM_SAFETY_DEB_GPIO_LP            (61U)
#define IRQ_NUM_SAFETY_FCU_UNCOR_ECC          (62U)
#define IRQ_NUM_SAFETY_I2C_M_10               (63U)
#define IRQ_NUM_SAFETY_ECAP                   (64U)
#define IRQ_NUM_SAFETY_MCU_PPS                (65U)
#define IRQ_NUM_DEBUG_FAB                     (66U)
#define IRQ_NUM_DEBUG_APB2TLB_DBG_CA55        (67U)
#define IRQ_NUM_PERIPH_RGMII_1_IMU_PPS        (68U)
#define IRQ_NUM_SAFETY_R5F0_AXIRESP_ERR       (69U)
#define IRQ_NUM_SAFETY_R5F1_AXIRESP_ERR       (70U)
#define IRQ_NUM_SAFETY_R5F0_LLPP_AXIRESP_ERR  (71U)
#define IRQ_NUM_SAFETY_R5F1_LLPP_AXIRESP_ERR  (72U)
#define IRQ_NUM_SAFETY_GPIO_MERGE             (73U)
#define IRQ_NUM_SAFETY_I2C_MERGE              (74U)
#define IRQ_NUM_SAFETY_UART_MERGE             (75U)
#define IRQ_NUM_SEN_LPWM                      (76U)
#define IRQ_NUM_SEN_AXERA_PWM_0               (77U)
#define IRQ_NUM_PERIPH_RGMII_1                (78U)
#define IRQ_NUM_SAFETY_SPI_MERGE              (79U)
#define IRQ_NUM_SAFETY_CAN_MERGE              (80U)
#define IRQ_NUM_SAFETY_MAIN_ACCESS_DOWN       (81U)


#if !defined(BOARD_QEMU)
#define MAX_NUM_IRQVECTOR       (128u)
#else
#define MAX_NUM_IRQVECTOR       (256u)
#endif
#define CPUMASK_CPU0            (uint32)(1U)

struct pt_regs {
	uint32 uregs[18];
};

struct gic_chip_data {
	void   *raw_dist_base;
	void   *raw_cpu_base;
	uint32    gic_irqs;
};
/*=================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
=================================================================================================*/

/*=================================================================================================
*                                    FUNCTION PROTOTYPES
=================================================================================================*/

#define IRQ_START_SEC_CODE
#include "Irq_MemMap.h"

void gic_handle_irq(struct pt_regs *regs);

Std_ReturnType Irq_Init(void);

Std_ReturnType Irq_Request(uint32 irq_num, void (*irq_handler)(void));

Std_ReturnType Irq_Free(uint32 irq_num);

void Irq_Enable(uint32 irq_num);

void Irq_Disable(uint32 irq_num);

#define IRQ_STOP_SEC_CODE
#include "Irq_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* Irq_H */
