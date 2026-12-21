/**
*   @file    Reg_eSys_Common.h
*   @version 1.0.0
*
*   @brief   AUTOSAR Base - Global register.
*   @details Global register of the IP modules.
*
*   @addtogroup BASE_COMPONENT
*   @{
*/
/*==================================================================================================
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
/**
* @file        Reg_eSys_Common.h
*
*/

#ifndef REG_ESYS_COMMON_H
#define REG_ESYS_COMMON_H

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
#include "Reg_eSys.h"

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define REG_ESYS_COMMON_VENDOR_ID                    212
#define REG_ESYS_COMMON_AR_RELEASE_MAJOR_VERSION     4
#define REG_ESYS_COMMON_AR_RELEASE_MINOR_VERSION     4
#define REG_ESYS_COMMON_AR_RELEASE_REVISION_VERSION  0
#define REG_ESYS_COMMON_SW_MAJOR_VERSION             1
#define REG_ESYS_COMMON_SW_MINOR_VERSION             0
#define REG_ESYS_COMMON_SW_PATCH_VERSION             0

/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and include file are of the same vendor */
#if (REG_ESYS_COMMON_VENDOR_ID != REG_ESYS_VENDOR_ID)
    #error "Reg_eSys_Common.h and Reg_eSys.h have different vendor ids"
#endif

/* Check if current file and include file are of the same Autosar version */
#if ((REG_ESYS_COMMON_AR_RELEASE_MAJOR_VERSION != REG_ESYS_AR_RELEASE_MAJOR_VERSION) || \
     (REG_ESYS_COMMON_AR_RELEASE_MINOR_VERSION != REG_ESYS_AR_RELEASE_MINOR_VERSION) || \
     (REG_ESYS_COMMON_AR_RELEASE_REVISION_VERSION != REG_ESYS_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Reg_eSys_Common.h and Reg_eSys.h are different"
#endif

/* Check if current file and include file are of the same Software version */
#if ((REG_ESYS_COMMON_SW_MAJOR_VERSION != REG_ESYS_SW_MAJOR_VERSION) || \
     (REG_ESYS_COMMON_SW_MINOR_VERSION != REG_ESYS_SW_MINOR_VERSION) || \
     (REG_ESYS_COMMON_SW_PATCH_VERSION != REG_ESYS_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Reg_eSys_Common.h and Reg_eSys.h are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/

/**
* @{
* @brief safety island wrap_ck_rst registers address
*/
#define WRAP_CK_RST_CLK_MUX_0_ADDR32()                  (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x0UL)

#define WRAP_CK_RST_CLK_M_EB_0_ADDR32()                 (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x20UL)

#define WRAP_CK_RST_CLK_G_EB_0_ADDR32()                 (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x40UL)

#define WRAP_CK_RST_CLK_G_EB_1_ADDR32()                 (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x44UL)

#define WRAP_CK_RST_CLK_G_EB_2_ADDR32()                 (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x48UL)

#define WRAP_CK_RST_CLK_G_EB_3_ADDR32()                 (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x4CUL)

#define WRAP_CK_RST_SW_RST_0_ADDR32()                   (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x120UL)

#define WRAP_CK_RST_SW_RST_1_ADDR32()                   (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x124UL)

#define WRAP_CK_RST_SW_RST_2_ADDR32()                   (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x128UL)

#define WRAP_CK_RST_SW_RST_3_ADDR32()                   (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x12CUL)

#define WRAP_CK_RST_SW_RST_4_ADDR32()                   (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x130UL)

#define WRAP_CK_RST_CAN_SOFT_RESET_ADDR32()             (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x160UL)

#define WRAP_CK_RST_CLK_SAFE_EMAC_RMII_RX_DIV_ADDR32()  (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x164UL)

#define WRAP_CK_RST_CLK_SAFE_EMAC_RMII_RX_EB_ADDR32()   (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x168UL)

#define WRAP_CK_RST_PTEST_CLK_CTRL_ADDR32()             (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x170UL)

#define WRAP_CK_RST_CLK_SAFE_R5F_CNT_ADDR32()           (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x174UL)

#define WRAP_CK_RST_CLK_SAFE_CE_BUS_CNT_ADDR32()        (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x178UL)

#define WRAP_CK_RST_CLK_SAFE_RGMII_TX_CNT_ADDR32()      (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x17CUL)

#define WRAP_CK_RST_CLK_MUX_0_SET_ADDR32()               (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x400UL)

#define WRAP_CK_RST_CLK_M_EB_0_SET_ADDR32()              (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x420UL)

#define WRAP_CK_RST_CLK_G_EB_0_SET_ADDR32()              (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x440UL)

#define WRAP_CK_RST_CLK_G_EB_1_SET_ADDR32()              (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x444UL)

#define WRAP_CK_RST_CLK_G_EB_2_SET_ADDR32()              (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x448UL)

#define WRAP_CK_RST_CLK_G_EB_3_SET_ADDR32()              (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x44CUL)

#define WRAP_CK_RST_SW_RST_0_SET_ADDR32()                (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x520UL)

#define WRAP_CK_RST_SW_RST_1_SET_ADDR32()                (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x524UL)

#define WRAP_CK_RST_SW_RST_2_SET_ADDR32()                (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x528UL)

#define WRAP_CK_RST_SW_RST_3_SET_ADDR32()                (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x52CUL)

#define WRAP_CK_RST_SW_RST_4_SET_ADDR32()                (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x530UL)

#define WRAP_CK_RST_CAN_SOFT_RESET_SET_ADDR32()          (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x560UL)

#define WRAP_CK_RST_CLK_SAFE_EMAC_RMII_RX_DIV_SET_ADDR32() (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x564UL)

#define WRAP_CK_RST_CLK_SAFE_EMAC_RMII_RX_EB_SET_ADDR32()  (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x568UL)

#define WRAP_CK_RST_CLK_MUX_0_CLR_ADDR32()                 (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x800UL)

#define WRAP_CK_RST_CLK_M_EB_0_CLR_ADDR32()                (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x820UL)

#define WRAP_CK_RST_CLK_G_EB_0_CLR_ADDR32()                (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x840UL)

#define WRAP_CK_RST_CLK_G_EB_1_CLR_ADDR32()                (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x844UL)

#define WRAP_CK_RST_CLK_G_EB_2_CLR_ADDR32()                (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x848UL)

#define WRAP_CK_RST_CLK_G_EB_3_CLR_ADDR32()                (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x84CUL)

#define WRAP_CK_RST_SW_RST_0_CLR_ADDR32()                  (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x920UL)

#define WRAP_CK_RST_SW_RST_1_CLR_ADDR32()                  (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x924UL)

#define WRAP_CK_RST_SW_RST_2_CLR_ADDR32()                  (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x928UL)

#define WRAP_CK_RST_SW_RST_3_CLR_ADDR32()                  (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x92CUL)

#define WRAP_CK_RST_SW_RST_4_CLR_ADDR32()                  (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x930UL)

#define WRAP_CK_RST_CAN_SOFT_RESET_CLR_ADDR32()            (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x960UL)

#define WRAP_CK_RST_CLK_SAFE_EMAC_RMII_RX_DIV_CLR_ADDR32() (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x964UL)

#define WRAP_CK_RST_CLK_SAFE_EMAC_RMII_RX_EB_CLR_ADDR32()  (AXERA_WRAP_CK_RST_BASEADDR + (uint32)0x968UL)

/**
* @brief clk_mux_0 registers bit mask.
*/
#define CLK_MUX_0_CLK_SAFE_R5F_SEL_MASK_U32             ((uint32)0x00000003UL)
#define CLK_MUX_0_CLK_SAFE_QSPI_SEL_MASK_U32            ((uint32)0x0000000CUL)
#define CLK_MUX_0_CLK_SAFE_CE_BUS_SEL_MASK_U32          ((uint32)0x00000030UL)
#define CLK_MUX_0_CLK_SAFE_GPIO_SEL_MASK_U32            ((uint32)0x00000040UL)
#define CLK_MUX_0_CLK_SAFE_TMR0_SEL_MASK_U32            ((uint32)0x00000080UL)
#define CLK_MUX_0_CLK_SAFE_TMR1_SEL_MASK_U32            ((uint32)0x00000100UL)
#define CLK_MUX_0_CLK_SAFE_WDT_SEL_MASK_U32             ((uint32)0x00000200UL)
#define CLK_MUX_0_CLK_SAFE_SER_SEL_MASK_U32             ((uint32)0x00000C00UL)
#define CLK_MUX_0_CLK_SAFE_RGMII_TX_SEL_MASK_U32        ((uint32)0x00003000UL)
#define CLK_MUX_0_CLK_SAFE_CAN_PE_SEL_MASK_U32          ((uint32)0x0000C000UL)
#define CLK_MUX_0_CLK_SAFE_EPHY_REF_SEL_MASK_U32        ((uint32)0x00030000UL)

/**
* @brief clk_m_eb_0 registers bit mask.
*/
#define CLK_M_EB_0_SAFE_QSPI_EB_MASK_U32                ((uint32)0x00000001UL)
#define CLK_M_EB_0_SAFE_GPIO_EB_MASK_U32                ((uint32)0x00000002UL)
#define CLK_M_EB_0_SAFE_TMR0_EB_MASK_U32                ((uint32)0x00000004UL)
#define CLK_M_EB_0_SAFE_TMR1_EB_MASK_U32                ((uint32)0x00000008UL)
#define CLK_M_EB_0_SAFE_WDT_EB_MASK_U32                 ((uint32)0x00000010UL)
#define CLK_M_EB_0_SAFE_SER_EB_MASK_U32                 ((uint32)0x00000020UL)
#define CLK_M_EB_0_SAFE_RGMII_TX_EB_MASK_U32            ((uint32)0x00000040UL)
#define CLK_M_EB_0_SAFE_RMII_PHY_EB_MASK_U32            ((uint32)0x00000080UL)
#define CLK_M_EB_0_SAFE_CAN_PE_EB_MASK_U32              ((uint32)0x00000100UL)
#define CLK_M_EB_0_SAFE_EPHY_REF_EB_MASK_U32            ((uint32)0x00000200UL)
#define CLK_M_EB_0_SAFE_EMAC_PTP_EB_MASK_U32            ((uint32)0x00000400UL)
#define CLK_M_EB_0_SAFE_8M_EB_MASK_U32                  ((uint32)0x00000800UL)

/**
* @brief clk_g_eb_0 registers bit mask.
*/
#define CLK_G_EB_0_PCLK_SAFE_SPI_S_EB_MASK_U32           ((uint32)0x00000001UL)
#define CLK_G_EB_0_CLK_SAFE_SPI_S_EB_MASK_U32            ((uint32)0x00000002UL)
#define CLK_G_EB_0_HCLK_SAFE_QSPI_EB_MASK_U32            ((uint32)0x00000004UL)
#define CLK_G_EB_0_ACLK_SAFE_EMAC_EB_MASK_U32            ((uint32)0x00000008UL)
#define CLK_G_EB_0_PCLK_SAFE_AXERA_SW_INT1_EB_MASK_U32   ((uint32)0x00000010UL)
#define CLK_G_EB_0_PCLK_SAFE_AXERA_PWM1_EB_MASK_U32      ((uint32)0x00000020UL)
#define CLK_G_EB_0_CLK_SAFE_AXERA_PWM11_EB_MASK_U32      ((uint32)0x00000040UL)
#define CLK_G_EB_0_CLK_SAFE_AXERA_PWM12_EB_MASK_U32      ((uint32)0x00000080UL)
#define CLK_G_EB_0_CLK_SAFE_AXERA_PWM13_EB_MASK_U32      ((uint32)0x00000100UL)
#define CLK_G_EB_0_CLK_SAFE_AXERA_PWM14_EB_MASK_U32      ((uint32)0x00000200UL)
#define CLK_G_EB_0_CLK_SAFE_AXERA_PWM15_EB_MASK_U32      ((uint32)0x00000400UL)
#define CLK_G_EB_0_CLK_SAFE_AXERA_PWM16_EB_MASK_U32      ((uint32)0x00000800UL)
#define CLK_G_EB_0_CLK_SAFE_AXERA_PWM17_EB_MASK_U32      ((uint32)0x00001000UL)
#define CLK_G_EB_0_CLK_SAFE_AXERA_PWM18_EB_MASK_U32      ((uint32)0x00002000UL)
#define CLK_G_EB_0_PCLK_SAFE_AXERA_PWM2_EB_MASK_U32      ((uint32)0x00004000UL)
#define CLK_G_EB_0_CLK_SAFE_AXERA_PWM21_EB_MASK_U32      ((uint32)0x00008000UL)
#define CLK_G_EB_0_CLK_SAFE_AXERA_PWM22_EB_MASK_U32      ((uint32)0x00010000UL)
#define CLK_G_EB_0_CLK_SAFE_AXERA_PWM23_EB_MASK_U32      ((uint32)0x00020000UL)
#define CLK_G_EB_0_CLK_SAFE_AXERA_PWM24_EB_MASK_U32      ((uint32)0x00040000UL)
#define CLK_G_EB_0_CLK_SAFE_AXERA_PWM25_EB_MASK_U32      ((uint32)0x00080000UL)
#define CLK_G_EB_0_CLK_SAFE_AXERA_PWM26_EB_MASK_U32      ((uint32)0x00100000UL)
#define CLK_G_EB_0_CLK_SAFE_AXERA_PWM27_EB_MASK_U32      ((uint32)0x00200000UL)
#define CLK_G_EB_0_CLK_SAFE_AXERA_PWM28_EB_MASK_U32      ((uint32)0x00400000UL)
#define CLK_G_EB_0_PCLK_SAFE_AXERA_ECAP_EB_MASK_U32      ((uint32)0x00800000UL)
#define CLK_G_EB_0_CLK_SAFE_AXERA_ECAP_EB_MASK_U32       ((uint32)0x01000000UL)
#define CLK_G_EB_0_PCLK_SAFE_GZIP_EB_MASK_U32            ((uint32)0x02000000UL)
#define CLK_G_EB_0_ACLK_SAFE_GZIP_EB_MASK_U32            ((uint32)0x04000000UL)
#define CLK_G_EB_0_PCLK_SAFE_FW0_EB_MASK_U32             ((uint32)0x08000000UL)
#define CLK_G_EB_0_PCLK_SAFE_FW1_EB_MASK_U32             ((uint32)0x10000000UL)
#define CLK_G_EB_0_PCLK_SAFE_FW2_EB_MASK_U32             ((uint32)0x20000000UL)
#define CLK_G_EB_0_PCLK_SAFE_CRC_ENGINE_EB_MASK_U32      ((uint32)0x40000000UL)
#define CLK_G_EB_0_CLK_SAFE_CRC_ENGINE_EB_MASK_U32       ((uint32)0x80000000UL)

/**
* @brief clk_g_eb_1 registers bit mask.
*/
#define CLK_G_EB_1_PCLK_SAFE_AX_DMA_PER_EB_MASK_U32      ((uint32)0x00000001UL)
#define CLK_G_EB_1_CLK_SAFE_AX_DMA_PER_EB_MASK_U32       ((uint32)0x00000002UL)
#define CLK_G_EB_1_PCLK_SAFE_AX_DMA_EB_MASK_U32          ((uint32)0x00000004UL)
#define CLK_G_EB_1_CLK_SAFE_AX_DMA_EB_MASK_U32           ((uint32)0x00000008UL)
#define CLK_G_EB_1_PCLK_SAFE_UART0_EB_MASK_U32           ((uint32)0x00000010UL)
#define CLK_G_EB_1_CLK_SAFE_UART0_EB_MASK_U32            ((uint32)0x00000020UL)
#define CLK_G_EB_1_PCLK_SAFE_SPI_M1_EB_MASK_U32          ((uint32)0x00000040UL)
#define CLK_G_EB_1_CLK_SAFE_SPI_M1_EB_MASK_U32           ((uint32)0x00000080UL)
#define CLK_G_EB_1_PCLK_SAFE_SPI_M2_EB_MASK_U32          ((uint32)0x00000100UL)
#define CLK_G_EB_1_CLK_SAFE_SPI_M2_EB_MASK_U32           ((uint32)0x00000200UL)
#define CLK_G_EB_1_PCLK_SAFE_SPI_M3_EB_MASK_U32          ((uint32)0x00000400UL)
#define CLK_G_EB_1_CLK_SAFE_SPI_M3_EB_MASK_U32           ((uint32)0x00000800UL)
#define CLK_G_EB_1_PCLK_SAFE_SPI_M4_EB_MASK_U32          ((uint32)0x00001000UL)
#define CLK_G_EB_1_CLK_SAFE_SPI_M4_EB_MASK_U32           ((uint32)0x00002000UL)
#define CLK_G_EB_1_PCLK_SAFE_SPI_M6_EB_MASK_U32          ((uint32)0x00004000UL)
#define CLK_G_EB_1_CLK_SAFE_SPI_M6_EB_MASK_U32           ((uint32)0x00008000UL)
#define CLK_G_EB_1_PCLK_SAFE_I2C2_EB_MASK_U32            ((uint32)0x00010000UL)
#define CLK_G_EB_1_PCLK_SAFE_I2C3_EB_MASK_U32            ((uint32)0x00020000UL)
#define CLK_G_EB_1_CLK_SAFE_I2C2_EB_MASK_U32             ((uint32)0x00040000UL)
#define CLK_G_EB_1_CLK_SAFE_I2C3_EB_MASK_U32             ((uint32)0x00080000UL)
#define CLK_G_EB_1_PCLK_SAFE_CAN2_EB_MASK_U32            ((uint32)0x00100000UL)
#define CLK_G_EB_1_PCLK_SAFE_CAN3_EB_MASK_U32            ((uint32)0x00200000UL)
#define CLK_G_EB_1_PCLK_SAFE_CAN4_EB_MASK_U32            ((uint32)0x00400000UL)
#define CLK_G_EB_1_PCLK_SAFE_CAN5_EB_MASK_U32            ((uint32)0x00800000UL)
#define CLK_G_EB_1_PCLK_SAFE_CAN6_EB_MASK_U32            ((uint32)0x01000000UL)
#define CLK_G_EB_1_CLK_SAFE_CAN2_CORE_EB_MASK_U32        ((uint32)0x02000000UL)
#define CLK_G_EB_1_CLK_SAFE_CAN3_CORE_EB_MASK_U32        ((uint32)0x04000000UL)
#define CLK_G_EB_1_CLK_SAFE_CAN4_CORE_EB_MASK_U32        ((uint32)0x08000000UL)
#define CLK_G_EB_1_CLK_SAFE_CAN5_CORE_EB_MASK_U32        ((uint32)0x10000000UL)
#define CLK_G_EB_1_CLK_SAFE_CAN6_CORE_EB_MASK_U32        ((uint32)0x20000000UL)
#define CLK_G_EB_1_TIME_STAMP_CLK_SAFE_CAN2_EB_MASK_U32  ((uint32)0x40000000UL)
#define CLK_G_EB_1_TIME_STAMP_CLK_SAFE_CAN3_EB_MASK_U32  ((uint32)0x80000000UL)

/**
* @brief clk_g_eb_2 registers bit mask.
*/
#define CLK_G_EB_2_TIME_STAMP_CLK_SAFE_CAN4_EB_MASK_U32  ((uint32)0x00000001UL)
#define CLK_G_EB_2_TIME_STAMP_CLK_SAFE_CAN5_EB_MASK_U32  ((uint32)0x00000002UL)
#define CLK_G_EB_2_TIME_STAMP_CLK_SAFE_CAN6_EB_MASK_U32  ((uint32)0x00000004UL)
#define CLK_G_EB_2_PCLK_SAFE_GPIO1_EB_MASK_U32           ((uint32)0x00000008UL)
#define CLK_G_EB_2_PCLK_SAFE_GPIO2_EB_MASK_U32           ((uint32)0x00000010UL)
#define CLK_G_EB_2_PCLK_SAFE_GPIO3_EB_MASK_U32           ((uint32)0x00000020UL)
#define CLK_G_EB_2_CLK_SAFE_GPIO1_EB_MASK_U32            ((uint32)0x00000040UL)
#define CLK_G_EB_2_CLK_SAFE_GPIO2_EB_MASK_U32            ((uint32)0x00000080UL)
#define CLK_G_EB_2_CLK_SAFE_GPIO3_EB_MASK_U32            ((uint32)0x00000100UL)
#define CLK_G_EB_2_PCLK_SAFE_MAILBOX_EB_MASK_U32         ((uint32)0x00000200UL)
#define CLK_G_EB_2_PCLK_SAFE_SPINLOCK_EB_MASK_U32        ((uint32)0x00000400UL)
#define CLK_G_EB_2_PCLK_SAFE_R5F0_DBGMNR_EB_MASK_U32     ((uint32)0x00000800UL)
#define CLK_G_EB_2_PCLK_SAFE_R5F1_DBGMNR_EB_MASK_U32     ((uint32)0x00001000UL)
#define CLK_G_EB_2_PCLK_SAFE_DMA_PER_DBGMNR_EB_MASK_U32  ((uint32)0x00002000UL)
#define CLK_G_EB_2_PCLK_SAFE_OCM_DBGMNR_EB_MASK_U32      ((uint32)0x00004000UL)
#define CLK_G_EB_2_ACLK_SAFE_R5F0_DBGMNR_EB_MASK_U32     ((uint32)0x00008000UL)
#define CLK_G_EB_2_ACLK_SAFE_R5F1_DBGMNR_EB_MASK_U32     ((uint32)0x00010000UL)
#define CLK_G_EB_2_ACLK_SAFE_DMA_PER_DBGMNR_EB_MASK_U32  ((uint32)0x00020000UL)
#define CLK_G_EB_2_ACLK_SAFE_OCM_DBGMNR_EB_MASK_U32      ((uint32)0x00040000UL)
#define CLK_G_EB_2_PCLK_SAFE_TMR32_4_EB_MASK_U32         ((uint32)0x00080000UL)
#define CLK_G_EB_2_PCLK_SAFE_TMR32_5_EB_MASK_U32         ((uint32)0x00100000UL)
#define CLK_G_EB_2_PCLK_SAFE_TMR32_6_EB_MASK_U32         ((uint32)0x00200000UL)
#define CLK_G_EB_2_PCLK_SAFE_TMR32_7_EB_MASK_U32         ((uint32)0x00400000UL)
#define CLK_G_EB_2_PCLK_SAFE_TMR32_8_EB_MASK_U32         ((uint32)0x00800000UL)
#define CLK_G_EB_2_PCLK_SAFE_TMR32_9_EB_MASK_U32         ((uint32)0x01000000UL)
#define CLK_G_EB_2_PCLK_SAFE_TMR32_10_EB_MASK_U32        ((uint32)0x02000000UL)
#define CLK_G_EB_2_PCLK_SAFE_TMR32_11_EB_MASK_U32        ((uint32)0x04000000UL)
#define CLK_G_EB_2_TCLK_SAFE_TMR32_4_EB_MASK_U32         ((uint32)0x08000000UL)
#define CLK_G_EB_2_TCLK_SAFE_TMR32_5_EB_MASK_U32         ((uint32)0x10000000UL)
#define CLK_G_EB_2_TCLK_SAFE_TMR32_6_EB_MASK_U32         ((uint32)0x20000000UL)
#define CLK_G_EB_2_TCLK_SAFE_TMR32_7_EB_MASK_U32         ((uint32)0x40000000UL)
#define CLK_G_EB_2_TCLK_SAFE_TMR32_8_EB_MASK_U32         ((uint32)0x80000000UL)

/**
* @brief clk_g_eb_3 registers bit mask.
*/
#define CLK_G_EB_3_TCLK_SAFE_TMR32_9_EB_MASK_U32         ((uint32)0x00000001UL)
#define CLK_G_EB_3_TCLK_SAFE_TMR32_10_EB_MASK_U32        ((uint32)0x00000002UL)
#define CLK_G_EB_3_TCLK_SAFE_TMR32_11_EB_MASK_U32        ((uint32)0x00000004UL)
#define CLK_G_EB_3_PCLK_SAFE_WWDT4_EB_MASK_U32           ((uint32)0x00000008UL)
#define CLK_G_EB_3_PCLK_SAFE_WWDT5_EB_MASK_U32           ((uint32)0x00000010UL)
#define CLK_G_EB_3_TCLK_SAFE_WWDT4_EB_MASK_U32           ((uint32)0x00000020UL)
#define CLK_G_EB_3_TCLK_SAFE_WWDT5_EB_MASK_U32           ((uint32)0x00000040UL)
#define CLK_G_EB_3_CLK_SAFE_THM_ADC_EB_MASK_U32          ((uint32)0x00000080UL)
#define CLK_G_EB_3_PCLK_SAFE_THM_ADC_EB_MASK_U32         ((uint32)0x00000100UL)
#define CLK_G_EB_3_PCLK_SAFE_CE_EB_MASK_U32              ((uint32)0x00000200UL)
#define CLK_G_EB_3_CLK_SAFE_CE_CNT_EB_MASK_U32           ((uint32)0x00000400UL)
#define CLK_G_EB_3_CLK_SAFE_CE_EB_MASK_U32               ((uint32)0x00000800UL)
#define CLK_G_EB_3_PCLK_SAFE_TIMESTAMP0_EB_MASK_U32      ((uint32)0x00001000UL)
#define CLK_G_EB_3_CLK_SAFE_TIMESTAMP0_EB_MASK_U32       ((uint32)0x00002000UL)
#define CLK_G_EB_3_PCLK_R5F0_ADDR_REMAP_EB_MASK_U32      ((uint32)0x00004000UL)
#define CLK_G_EB_3_PCLK_R5F1_ADDR_REMAP_EB_MASK_U32      ((uint32)0x00008000UL)
#define CLK_G_EB_3_PCLK_SAFETY_CLK_MNR_EB_MASK_U32       ((uint32)0x00010000UL)
#define CLK_G_EB_3_PCLK_ISO_M7_EB_MASK_U32               ((uint32)0x00020000UL)
#define CLK_G_EB_3_PCLK_ISO_M8_EB_MASK_U32               ((uint32)0x00040000UL)
#define CLK_G_EB_3_PCLK_ISO_M9_EB_MASK_U32               ((uint32)0x00080000UL)
#define CLK_G_EB_3_PCLK_ISO_M10_EB_MASK_U32              ((uint32)0x00100000UL)
#define CLK_G_EB_3_PCLK_ISO_S0_EB_MASK_U32               ((uint32)0x00200000UL)
#define CLK_G_EB_3_PCLK_ISO_S1_EB_MASK_U32               ((uint32)0x00400000UL)
#define CLK_G_EB_3_CLK_ISO_M7_24M_EB_MASK_U32            ((uint32)0x00800000UL)
#define CLK_G_EB_3_CLK_ISO_M8_24M_EB_MASK_U32            ((uint32)0x01000000UL)
#define CLK_G_EB_3_CLK_ISO_M9_24M_EB_MASK_U32            ((uint32)0x02000000UL)
#define CLK_G_EB_3_CLK_ISO_M10_24M_EB_MASK_U32           ((uint32)0x04000000UL)
#define CLK_G_EB_3_CLK_ISO_S0_24M_EB_MASK_U32            ((uint32)0x08000000UL)
#define CLK_G_EB_3_CLK_ISO_S1_24M_EB_MASK_U32            ((uint32)0x10000000UL)
#define CLK_G_EB_3_PCLK_SAFE_I2C10_EB_MASK_U32           ((uint32)0x20000000UL)
#define CLK_G_EB_3_CLK_SAFE_I2C10_EB_MASK_U32            ((uint32)0x40000000UL)

/**
* @brief sw_rst_0 registers bit mask.
*/
#define SW_RST_0_SAFE_SPI_S_SW_PRST_MASK_U32            ((uint32)0x00000200UL)
#define SW_RST_0_SAFE_SPI_S_SW_RST_MASK_U32             ((uint32)0x00000400UL)
#define SW_RST_0_SAFE_QSPI_SW_HRST_MASK_U32             ((uint32)0x00000800UL)
#define SW_RST_0_SAFE_QSPI_SW_RST_MASK_U32              ((uint32)0x00001000UL)
#define SW_RST_0_SAFE_EMAC_SW_ARST_MASK_U32             ((uint32)0x00002000UL)
#define SW_RST_0_SAFE_AXERA_SW_INT1_SW_PRST_MASK_U32    ((uint32)0x00004000UL)
#define SW_RST_0_SAFE_AXERA_PWM1_SW_PRST_MASK_U32       ((uint32)0x00008000UL)
#define SW_RST_0_SAFE_AXERA_PWM11_SW_RST_MASK_U32       ((uint32)0x00010000UL)
#define SW_RST_0_SAFE_AXERA_PWM12_SW_RST_MASK_U32       ((uint32)0x00020000UL)
#define SW_RST_0_SAFE_AXERA_PWM13_SW_RST_MASK_U32       ((uint32)0x00040000UL)
#define SW_RST_0_SAFE_AXERA_PWM14_SW_RST_MASK_U32       ((uint32)0x00080000UL)
#define SW_RST_0_SAFE_AXERA_PWM15_SW_RST_MASK_U32       ((uint32)0x00100000UL)
#define SW_RST_0_SAFE_AXERA_PWM16_SW_RST_MASK_U32       ((uint32)0x00200000UL)
#define SW_RST_0_SAFE_AXERA_PWM17_SW_RST_MASK_U32       ((uint32)0x00400000UL)
#define SW_RST_0_SAFE_AXERA_PWM18_SW_RST_MASK_U32       ((uint32)0x00800000UL)
#define SW_RST_0_SAFE_AXERA_PWM2_SW_PRST_MASK_U32       ((uint32)0x01000000UL)
#define SW_RST_0_SAFE_AXERA_PWM21_SW_RST_MASK_U32       ((uint32)0x02000000UL)
#define SW_RST_0_SAFE_AXERA_PWM22_SW_RST_MASK_U32       ((uint32)0x04000000UL)
#define SW_RST_0_SAFE_AXERA_PWM23_SW_RST_MASK_U32       ((uint32)0x08000000UL)
#define SW_RST_0_SAFE_AXERA_PWM24_SW_RST_MASK_U32       ((uint32)0x10000000UL)
#define SW_RST_0_SAFE_AXERA_PWM25_SW_RST_MASK_U32       ((uint32)0x20000000UL)
#define SW_RST_0_SAFE_AXERA_PWM26_SW_RST_MASK_U32       ((uint32)0x40000000UL)
#define SW_RST_0_SAFE_AXERA_PWM27_SW_RST_MASK_U32       ((uint32)0x80000000UL)

/**
* @brief sw_rst_1 registers bit mask.
*/
#define SW_RST_1_SAFE_AXERA_PWM28_SW_RST_MASK_U32       ((uint32)0x00000001UL)
#define SW_RST_1_SAFE_AXERA_ECAP_SW_PRST_MASK_U32       ((uint32)0x00000002UL)
#define SW_RST_1_SAFE_AXERA_ECAP_SW_RST_MASK_U32        ((uint32)0x00000004UL)
#define SW_RST_1_GZIP_SW_PRST_MASK_U32                  ((uint32)0x00000008UL)
#define SW_RST_1_GZIP_SW_ARST_MASK_U32                  ((uint32)0x00000010UL)
#define SW_RST_1_SAFE_FW0_SW_PRST_MASK_U32              ((uint32)0x00000020UL)
#define SW_RST_1_SAFE_FW1_SW_PRST_MASK_U32              ((uint32)0x00000040UL)
#define SW_RST_1_SAFE_FW2_SW_PRST_MASK_U32              ((uint32)0x00000080UL)
#define SW_RST_1_SAFE_CRC_ENGINE_SW_PRST_MASK_U32       ((uint32)0x00000100UL)
#define SW_RST_1_SAFE_CRC_ENGINE_SW_RST_MASK_U32        ((uint32)0x00000200UL)
#define SW_RST_1_SAFE_AX_DMA_PER_SW_PRST_MASK_U32       ((uint32)0x00000400UL)
#define SW_RST_1_SAFE_AX_DMA_PER_SW_RST_MASK_U32        ((uint32)0x00000800UL)
#define SW_RST_1_SAFE_AX_DMA_SW_PRST_MASK_U32           ((uint32)0x00001000UL)
#define SW_RST_1_SAFE_AX_DMA_SW_RST_MASK_U32            ((uint32)0x00002000UL)
#define SW_RST_1_SAFE_UART0_SW_PRST_MASK_U32            ((uint32)0x00004000UL)
#define SW_RST_1_SAFE_UART0_SW_RST_MASK_U32             ((uint32)0x00008000UL)
#define SW_RST_1_SAFE_SPI_M1_SW_PRST_MASK_U32           ((uint32)0x00010000UL)
#define SW_RST_1_SAFE_SPI_M1_SW_RST_MASK_U32            ((uint32)0x00020000UL)
#define SW_RST_1_SAFE_SPI_M2_SW_PRST_MASK_U32           ((uint32)0x00040000UL)
#define SW_RST_1_SAFE_SPI_M2_SW_RST_MASK_U32            ((uint32)0x00080000UL)
#define SW_RST_1_SAFE_SPI_M3_SW_PRST_MASK_U32           ((uint32)0x00100000UL)
#define SW_RST_1_SAFE_SPI_M3_SW_RST_MASK_U32            ((uint32)0x00200000UL)
#define SW_RST_1_SAFE_SPI_M4_SW_PRST_MASK_U32           ((uint32)0x00400000UL)
#define SW_RST_1_SAFE_SPI_M4_SW_RST_MASK_U32            ((uint32)0x00800000UL)
#define SW_RST_1_SAFE_SPI_M6_SW_PRST_MASK_U32           ((uint32)0x01000000UL)
#define SW_RST_1_SAFE_SPI_M6_SW_RST_MASK_U32            ((uint32)0x02000000UL)
#define SW_RST_1_SAFE_I2C2_SW_PRST_MASK_U32             ((uint32)0x04000000UL)
#define SW_RST_1_SAFE_I2C2_SW_RST_MASK_U32              ((uint32)0x08000000UL)
#define SW_RST_1_SAFE_I2C3_SW_PRST_MASK_U32             ((uint32)0x10000000UL)
#define SW_RST_1_SAFE_I2C3_SW_RST_MASK_U32              ((uint32)0x20000000UL)
#define SW_RST_1_CAN2_SW_PRST_MASK_U32                  ((uint32)0x40000000UL)
#define SW_RST_1_CAN3_SW_PRST_MASK_U32                  ((uint32)0x80000000UL)

/**
* @brief sw_rst_2 registers bit mask.
*/
#define SW_RST_2_CAN4_SW_PRST_MASK_U32                  ((uint32)0x00000001UL)
#define SW_RST_2_CAN5_SW_PRST_MASK_U32                  ((uint32)0x00000002UL)
#define SW_RST_2_CAN6_SW_PRST_MASK_U32                  ((uint32)0x00000004UL)
#define SW_RST_2_CAN2_CORE_SW_RST_MASK_U32              ((uint32)0x00000008UL)
#define SW_RST_2_CAN3_CORE_SW_RST_MASK_U32              ((uint32)0x00000010UL)
#define SW_RST_2_CAN4_CORE_SW_RST_MASK_U32              ((uint32)0x00000020UL)
#define SW_RST_2_CAN5_CORE_SW_RST_MASK_U32              ((uint32)0x00000040UL)
#define SW_RST_2_CAN6_CORE_SW_RST_MASK_U32              ((uint32)0x00000080UL)
#define SW_RST_2_CAN2_TMR_SW_RST_MASK_U32               ((uint32)0x00000100UL)
#define SW_RST_2_CAN3_TMR_SW_RST_MASK_U32               ((uint32)0x00000200UL)
#define SW_RST_2_CAN4_TMR_SW_RST_MASK_U32               ((uint32)0x00000400UL)
#define SW_RST_2_CAN5_TMR_SW_RST_MASK_U32               ((uint32)0x00000800UL)
#define SW_RST_2_CAN6_TMR_SW_RST_MASK_U32               ((uint32)0x00001000UL)
#define SW_RST_2_SAFE_GPIO1_SW_PRST_MASK_U32            ((uint32)0x00002000UL)
#define SW_RST_2_SAFE_GPIO1_SW_RST_MASK_U32             ((uint32)0x00004000UL)
#define SW_RST_2_SAFE_GPIO2_SW_PRST_MASK_U32            ((uint32)0x00008000UL)
#define SW_RST_2_SAFE_GPIO2_SW_RST_MASK_U32             ((uint32)0x00010000UL)
#define SW_RST_2_SAFE_GPIO3_SW_PRST_MASK_U32            ((uint32)0x00020000UL)
#define SW_RST_2_SAFE_GPIO3_SW_RST_MASK_U32             ((uint32)0x00040000UL)
#define SW_RST_2_SAFE_DMA_PER_DBGMNR_SW_PRST_MASK_U32   ((uint32)0x00800000UL)
#define SW_RST_2_SAFE_DMA_PER_DBGMNR_SW_ARST_MASK_U32   ((uint32)0x08000000UL)
#define SW_RST_2_TMR32_4_SW_PRST_MASK_U32               ((uint32)0x40000000UL)
#define SW_RST_2_TMR32_5_SW_PRST_MASK_U32               ((uint32)0x80000000UL)

/**
* @brief sw_rst_3 registers bit mask.
*/
#define SW_RST_3_TMR32_6_SW_PRST_MASK_U32               ((uint32)0x00000001UL)
#define SW_RST_3_TMR32_7_SW_PRST_MASK_U32               ((uint32)0x00000002UL)
#define SW_RST_3_TMR32_8_SW_PRST_MASK_U32               ((uint32)0x00000004UL)
#define SW_RST_3_TMR32_9_SW_PRST_MASK_U32               ((uint32)0x00000008UL)
#define SW_RST_3_TMR32_10_SW_PRST_MASK_U32              ((uint32)0x00000010UL)
#define SW_RST_3_TMR32_11_SW_PRST_MASK_U32              ((uint32)0x00000020UL)
#define SW_RST_3_TMR32_4_SW_TRST_MASK_U32               ((uint32)0x00000040UL)
#define SW_RST_3_TMR32_5_SW_TRST_MASK_U32               ((uint32)0x00000080UL)
#define SW_RST_3_TMR32_6_SW_TRST_MASK_U32               ((uint32)0x00000100UL)
#define SW_RST_3_TMR32_7_SW_TRST_MASK_U32               ((uint32)0x00000200UL)
#define SW_RST_3_TMR32_8_SW_TRST_MASK_U32               ((uint32)0x00000400UL)
#define SW_RST_3_TMR32_9_SW_TRST_MASK_U32               ((uint32)0x00000800UL)
#define SW_RST_3_TMR32_10_SW_TRST_MASK_U32              ((uint32)0x00001000UL)
#define SW_RST_3_TMR32_11_SW_TRST_MASK_U32              ((uint32)0x00002000UL)
#define SW_RST_3_WWDT4_SW_PRST_MASK_U32                 ((uint32)0x00004000UL)
#define SW_RST_3_WWDT5_SW_PRST_MASK_U32                 ((uint32)0x00008000UL)
#define SW_RST_3_WWDT4_SW_TRST_MASK_U32                 ((uint32)0x00010000UL)
#define SW_RST_3_WWDT5_SW_TRST_MASK_U32                 ((uint32)0x00020000UL)
#define SW_RST_3_THM_ADC_SW_RST_MASK_U32                ((uint32)0x00040000UL)
#define SW_RST_3_THM_ADC_SW_PRST_MASK_U32               ((uint32)0x00080000UL)
#define SW_RST_3_SAFE_TIMESTAMP0_SW_PRST_MASK_U32       ((uint32)0x00100000UL)
#define SW_RST_3_SAFE_TIMESTAMP0_SW_RST_MASK_U32        ((uint32)0x00200000UL)
#define SW_RST_3_R5F0_ADDR_REMAP_SW_PRST_MASK_U32       ((uint32)0x00400000UL)
#define SW_RST_3_R5F1_ADDR_REMAP_SW_PRST_MASK_U32       ((uint32)0x00800000UL)
#define SW_RST_3_SAFETY_CLK_MNR_SW_PRST_MASK_U32        ((uint32)0x01000000UL)
#define SW_RST_3_ISO_M7_SW_PRST_MASK_U32                ((uint32)0x02000000UL)
#define SW_RST_3_ISO_M8_SW_PRST_MASK_U32                ((uint32)0x04000000UL)
#define SW_RST_3_ISO_M9_SW_PRST_MASK_U32                ((uint32)0x08000000UL)
#define SW_RST_3_ISO_M10_SW_PRST_MASK_U32               ((uint32)0x10000000UL)
#define SW_RST_3_ISO_S0_SW_PRST_MASK_U32                ((uint32)0x20000000UL)
#define SW_RST_3_ISO_S1_SW_PRST_MASK_U32                ((uint32)0x40000000UL)
#define SW_RST_3_ISO_M7_24M_SW_RST_MASK_U32             ((uint32)0x80000000UL)

/**
* @brief sw_rst_4 registers bit mask.
*/
#define SW_RST_4_ISO_M8_24M_SW_RST_MASK_U32             ((uint32)0x00000001UL)
#define SW_RST_4_ISO_M9_24M_SW_RST_MASK_U32             ((uint32)0x00000002UL)
#define SW_RST_4_ISO_M10_24M_SW_RST_MASK_U32            ((uint32)0x00000004UL)
#define SW_RST_4_ISO_S0_24M_SW_RST_MASK_U32             ((uint32)0x00000008UL)
#define SW_RST_4_ISO_S1_24M_SW_RST_MASK_U32             ((uint32)0x00000010UL)
#define SW_RST_4_SAFE_I2C10_SW_PRST_MASK_U32            ((uint32)0x00000020UL)
#define SW_RST_4_SAFE_I2C10_SW_RST_MASK_U32             ((uint32)0x00000040UL)

/**
* @brief can_soft_reset registers bit mask.
*/
#define CAN_SOFT_RESET_SAFE_CAN2_SOFT_RESET_MASK_U32    ((uint32)0x00000001UL)
#define CAN_SOFT_RESET_SAFE_CAN3_SOFT_RESET_MASK_U32    ((uint32)0x00000002UL)
#define CAN_SOFT_RESET_SAFE_CAN4_SOFT_RESET_MASK_U32    ((uint32)0x00000004UL)
#define CAN_SOFT_RESET_SAFE_CAN5_SOFT_RESET_MASK_U32    ((uint32)0x00000008UL)
#define CAN_SOFT_RESET_SAFE_CAN6_SOFT_RESET_MASK_U32    ((uint32)0x00000010UL)

/**
* @brief clk_safe_emac_rmii_rx_div registers bit mask.
*/
#define CLK_SAFE_EMAC_RMII_RX_DIV_UPDATE_MASK_U32       ((uint32)0x00000010UL)

/**
* @brief clk_safe_emac_rmii_rx_div registers bit mask.
*/
#define CLK_SAFE_EMAC_RMII_RX_EB_MASK_U32               ((uint32)0x00000001UL)


/**
* @brief clk_m_eb_0_set registers bit mask.
*/
#define CLK_M_EB_0_SET_SAFE_QSPI_EB_SET_MASK_U32                ((uint32)0x00000001UL)
#define CLK_M_EB_0_SET_SAFE_GPIO_EB_SET_MASK_U32                ((uint32)0x00000002UL)
#define CLK_M_EB_0_SET_SAFE_TMR0_EB_SET_MASK_U32                ((uint32)0x00000004UL)
#define CLK_M_EB_0_SET_SAFE_TMR1_EB_SET_MASK_U32                ((uint32)0x00000008UL)
#define CLK_M_EB_0_SET_SAFE_WDT_EB_SET_MASK_U32                 ((uint32)0x00000010UL)
#define CLK_M_EB_0_SET_SAFE_SER_EB_SET_MASK_U32                 ((uint32)0x00000020UL)
#define CLK_M_EB_0_SET_SAFE_RGMII_TX_EB_SET_MASK_U32            ((uint32)0x00000040UL)
#define CLK_M_EB_0_SET_SAFE_RMII_PHY_EB_SET_MASK_U32            ((uint32)0x00000080UL)
#define CLK_M_EB_0_SET_SAFE_CAN_PE_EB_SET_MASK_U32              ((uint32)0x00000100UL)
#define CLK_M_EB_0_SET_SAFE_EPHY_REF_EB_SET_MASK_U32            ((uint32)0x00000200UL)
#define CLK_M_EB_0_SET_SAFE_EMAC_PTP_EB_SET_MASK_U32            ((uint32)0x00000400UL)
#define CLK_M_EB_0_SET_SAFE_8M_EB_SET_MASK_U32                  ((uint32)0x00000800UL)

/**
* @brief clk_m_eb_0_clr registers bit mask.
*/
#define CLK_M_EB_0_CLR_SAFE_QSPI_EB_CLR_MASK_U32                ((uint32)0x00000001UL)
#define CLK_M_EB_0_CLR_SAFE_GPIO_EB_CLR_MASK_U32                ((uint32)0x00000002UL)
#define CLK_M_EB_0_CLR_SAFE_TMR0_EB_CLR_MASK_U32                ((uint32)0x00000004UL)
#define CLK_M_EB_0_CLR_SAFE_TMR1_EB_CLR_MASK_U32                ((uint32)0x00000008UL)
#define CLK_M_EB_0_CLR_SAFE_WDT_EB_CLR_MASK_U32                 ((uint32)0x00000010UL)
#define CLK_M_EB_0_CLR_SAFE_SER_EB_CLR_MASK_U32                 ((uint32)0x00000020UL)
#define CLK_M_EB_0_CLR_SAFE_RGMII_TX_EB_CLR_MASK_U32            ((uint32)0x00000040UL)
#define CLK_M_EB_0_CLR_SAFE_RMII_PHY_EB_CLR_MASK_U32            ((uint32)0x00000080UL)
#define CLK_M_EB_0_CLR_SAFE_CAN_PE_EB_CLR_MASK_U32              ((uint32)0x00000100UL)
#define CLK_M_EB_0_CLR_SAFE_EPHY_REF_EB_CLR_MASK_U32            ((uint32)0x00000200UL)
#define CLK_M_EB_0_CLR_SAFE_EMAC_PTP_EB_CLR_MASK_U32            ((uint32)0x00000400UL)
#define CLK_M_EB_0_CLR_SAFE_8M_EB_CLR_MASK_U32                  ((uint32)0x00000800UL)

/**
* @brief clk_g_eb_1_set register bit mask.
*/
#define CLK_G_EB_1_CLK_SAFE_I2C2_EB_SET_MASK_U32                 ((uint32)0x40000UL)
#define CLK_G_EB_1_PCLK_SAFE_I2C2_EB_SET_MASK_U32                ((uint32)0x10000UL)
#define CLK_G_EB_1_CLK_SAFE_I2C3_EB_SET_MASK_U32                 ((uint32)0x80000UL)
#define CLK_G_EB_1_PCLK_SAFE_I2C3_EB_SET_MASK_U32                ((uint32)0x20000UL)

/**
* @brief clk_g_eb_2_set register bit mask.
*/
#define CLK_G_EB_2_SET_PCLK_SAFE_TMR32_4_EB_SET_MASK_U32         ((uint32)0x00080000UL)
#define CLK_G_EB_2_SET_PCLK_SAFE_TMR32_5_EB_SET_MASK_U32         ((uint32)0x00100000UL)
#define CLK_G_EB_2_SET_PCLK_SAFE_TMR32_6_EB_SET_MASK_U32         ((uint32)0x00200000UL)
#define CLK_G_EB_2_SET_PCLK_SAFE_TMR32_7_EB_SET_MASK_U32         ((uint32)0x00400000UL)
#define CLK_G_EB_2_SET_PCLK_SAFE_TMR32_8_EB_SET_MASK_U32         ((uint32)0x00800000UL)
#define CLK_G_EB_2_SET_PCLK_SAFE_TMR32_9_EB_SET_MASK_U32         ((uint32)0x01000000UL)
#define CLK_G_EB_2_SET_PCLK_SAFE_TMR32_10_EB_SET_MASK_U32        ((uint32)0x02000000UL)
#define CLK_G_EB_2_SET_PCLK_SAFE_TMR32_11_EB_SET_MASK_U32        ((uint32)0x04000000UL)
#define CLK_G_EB_2_SET_TCLK_SAFE_TMR32_4_EB_SET_MASK_U32         ((uint32)0x08000000UL)
#define CLK_G_EB_2_SET_TCLK_SAFE_TMR32_5_EB_SET_MASK_U32         ((uint32)0x10000000UL)
#define CLK_G_EB_2_SET_TCLK_SAFE_TMR32_6_EB_SET_MASK_U32         ((uint32)0x20000000UL)
#define CLK_G_EB_2_SET_TCLK_SAFE_TMR32_7_EB_SET_MASK_U32         ((uint32)0x40000000UL)
#define CLK_G_EB_2_SET_TCLK_SAFE_TMR32_8_EB_SET_MASK_U32         ((uint32)0x80000000UL)


/**
* @brief clk_g_eb_3_set register bit mask.
*/
#define CLK_G_EB_3_SET_TCLK_SAFE_TMR32_9_EB_SET_MASK_U32          ((uint32)0x00000001UL)
#define CLK_G_EB_3_SET_TCLK_SAFE_TMR32_10_EB_SET_MASK_U32         ((uint32)0x00000002UL)
#define CLK_G_EB_3_SET_TCLK_SAFE_TMR32_11_EB_SET_MASK_U32         ((uint32)0x00000004UL)
#define CLK_G_EB_3_SET_PCLK_SAFE_WWDT4_EB_SET_MASK_U32            ((uint32)0x00000008UL)
#define CLK_G_EB_3_SET_PCLK_SAFE_WWDT5_EB_SET_MASK_U32            ((uint32)0x00000010UL)
#define CLK_G_EB_3_SET_TCLK_SAFE_WWDT4_EB_SET_MASK_U32            ((uint32)0x00000020UL)
#define CLK_G_EB_3_SET_TCLK_SAFE_WWDT5_EB_SET_MASK_U32            ((uint32)0x00000040UL)
#define CLK_G_EB_3_CLK_SAFE_I2C10_EB_SET_MASK_U32                 ((uint32)0x40000000UL)
#define CLK_G_EB_3_PCLK_SAFE_I2C10_EB_SET_MASK_U32                ((uint32)0x20000000UL)

/**
* @brief sw_rst_1_set register bit mask.
*/
#define  SW_RST_1_SAFE_I2C3_SW_RST_SET_MASK                         ((uint32)0x20000000UL)
#define  SW_RST_1_SAFE_I2C3_SW_PRST_SET_MASK                        ((uint32)0x10000000UL)
#define  SW_RST_1_SAFE_I2C2_SW_RST_SET_MASK                         ((uint32)0x8000000UL)
#define  SW_RST_1_SAFE_I2C2_SW_PRST_SET_MASK                        ((uint32)0x4000000UL)

/**
* @brief sw_rst_4_set register bit mask.
*/
#define  SW_RST_4_SAFE_I2C10_SW_RST_SET_MASK                         ((uint32)0x40UL)
#define  SW_RST_4_SAFE_I2C10_SW_PRST_SET_MASK                        ((uint32)0x20UL)

/**
* @brief sw_rst_1_clr register bit mask.
*/
#define  SW_RST_1_CLR_SAFE_I2C3_SW_RST_CLR_MASK                     ((uint32)0x20000000UL)
#define  SW_RST_1_CLR_SAFE_I2C3_SW_PRST_CLR_MASK                    ((uint32)0x10000000UL)
#define  SW_RST_1_CLR_SAFE_I2C2_SW_RST_CLR_MASK                     ((uint32)0x8000000UL)
#define  SW_RST_1_CLR_SAFE_I2C2_SW_PRST_CLR_MASK                    ((uint32)0x4000000UL)

/**
* @brief sw_rst_2_clr register bit mask.
*/
#define SW_RST_2_CLR_TMR32_4_SW_PRST_CLR_MASK_U32               ((uint32)0x40000000UL)
#define SW_RST_2_CLR_TMR32_5_SW_PRST_CLR_MASK_U32               ((uint32)0x80000000UL)

/**
* @brief sw_rst_3_clr register bit mask.
*/
#define SW_RST_3_CLR_TMR32_6_SW_PRST_CLR_MASK_U32               ((uint32)0x00000001UL)
#define SW_RST_3_CLR_TMR32_7_SW_PRST_CLR_MASK_U32               ((uint32)0x00000002UL)
#define SW_RST_3_CLR_TMR32_8_SW_PRST_CLR_MASK_U32               ((uint32)0x00000004UL)
#define SW_RST_3_CLR_TMR32_9_SW_PRST_CLR_MASK_U32               ((uint32)0x00000008UL)
#define SW_RST_3_CLR_TMR32_10_SW_PRST_CLR_MASK_U32              ((uint32)0x00000010UL)
#define SW_RST_3_CLR_TMR32_11_SW_PRST_CLR_MASK_U32              ((uint32)0x00000020UL)
#define SW_RST_3_CLR_TMR32_4_SW_TRST_CLR_MASK_U32               ((uint32)0x00000040UL)
#define SW_RST_3_CLR_TMR32_5_SW_TRST_CLR_MASK_U32               ((uint32)0x00000080UL)
#define SW_RST_3_CLR_TMR32_6_SW_TRST_CLR_MASK_U32               ((uint32)0x00000100UL)
#define SW_RST_3_CLR_TMR32_7_SW_TRST_CLR_MASK_U32               ((uint32)0x00000200UL)
#define SW_RST_3_CLR_TMR32_8_SW_TRST_CLR_MASK_U32               ((uint32)0x00000400UL)
#define SW_RST_3_CLR_TMR32_9_SW_TRST_CLR_MASK_U32               ((uint32)0x00000800UL)
#define SW_RST_3_CLR_TMR32_10_SW_TRST_CLR_MASK_U32              ((uint32)0x00001000UL)
#define SW_RST_3_CLR_TMR32_11_SW_TRST_CLR_MASK_U32              ((uint32)0x00002000UL)
#define SW_RST_3_CLR_WWDT4_SW_PRST_CLR_MASK_U32                 ((uint32)0x00004000UL)
#define SW_RST_3_CLR_WWDT5_SW_PRST_CLR_MASK_U32                 ((uint32)0x00008000UL)
#define SW_RST_3_CLR_WWDT4_SW_TRST_CLR_MASK_U32                 ((uint32)0x00010000UL)
#define SW_RST_3_CLR_WWDT5_SW_TRST_CLR_MASK_U32                 ((uint32)0x00020000UL)


/**
* @brief sw_rst_4_clr register bit mask.
*/
#define  SW_RST_4_CLR_SAFE_I2C10_SW_RST_CLR_MASK                    ((uint32)0x40UL)
#define  SW_RST_4_CLR_SAFE_I2C10_SW_PRST_CLR_MASK                   ((uint32)0x20UL)


/* GPIO_PORTA[n]_FUNC register data bit mask */
#define  GPIO_PORTAn_FUNC_DR_BIT_MASK                               ((uint32)0x00000001U)
#define  GPIO_PORTAn_FUNC_DDR_BIT_MASK                              ((uint32)0x00000002U)
#define  GPIO_PORTAn_FUNC_SH_MODE_BIT_MASK                          ((uint32)0x00000004U)
#define  GPIO_PORTAn_FUNC_INT_EN_MASK                               ((uint32)0x00000008U)
#define  GPIO_PORTAn_FUNC_INT_MASK                                  ((uint32)0x00000010U)
#define  GPIO_PORTAn_FUNC_INT_TYPE_MASK                             ((uint32)0x00000020U)
#define  GPIO_PORTAn_FUNC_INT_POL_MASK                              ((uint32)0x00000040U)
#define  GPIO_PORTAn_FUNC_INT_DEBOUNCE_MASK                         ((uint32)0x00000080U)
#define  GPIO_PORTAn_FUNC_EOI_MASK                                  ((uint32)0x00000100U)
#define  GPIO_PORTAn_FUNC_INT_BOTHEDGE_MASK                         ((uint32)0x00000200U)

#ifdef __cplusplus
}
#endif

#endif  /* REG_ESYS_COMMON_H */

/** @} */
