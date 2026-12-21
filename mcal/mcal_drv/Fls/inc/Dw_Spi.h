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
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/
#ifndef __DW_SPI_H
#define __DW_SPI_H

#include "Spi_Mem.h"
#include "Fls_Cfg.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

#define PLATFORM_HAPS         (2U)
#define TEST_PLATFORM         (1U)
#if (TEST_PLATFORM == PLATFORM_HAPS)
#define SPI_HAPS_DEBUG
#endif
/* Register offsets */
// OSPI pin config reg, pin_reg_g9
#define PIN_CTRL                0x0U
#define PIN_CTRL_SET                0x4U
#define PIN_CTRL_CLR                0x8U
#define OSPI_SIO0               0x90U
#define OSPI_SIO1               0x78U
#define OSPI_SIO2               0x54U
#define OSPI_SIO3               0x84U
#define OSPI_SIO4               0x48U
#define OSPI_SIO5               0x30U
#define OSPI_SIO6               0x24U
#define OSPI_SIO7               0x0CU
#define OSPI_CSN0               0x60U
#define OSPI_CSN1               0x3CU
#define OSPI_CLK                0x6CU
#define OSPI_RWDS               0x18U
// safety qspi config, pin_reg_g2
#define QSPI_SIO0               0x0CU
#define QSPI_SIO1               0x3CU
#define QSPI_SIO2               0x30U
#define QSPI_SIO3               0x18U
#define QSPI_CLK                0x24U
#define QSPI_CS0_N              0x48U


#define DW_SPI_BASE             0x1a00000U

#define DW_SPI_CTRL0                0x00U
#define DW_SPI_CTRL1                0x04U
#define DW_SPI_SSIENR               0x08U
#define DW_SPI_MWCR             0x0cU
#define DW_SPI_SER              0x10U
#define DW_SPI_BAUDR                0x14U
#define DW_SPI_TXFLTR               0x18U
#define DW_SPI_RXFLTR               0x1cU
#define DW_SPI_TXFLR                0x20U
#define DW_SPI_RXFLR                0x24U
#define DW_SPI_SR               0x28U
#define DW_SPI_IMR              0x2cU
#define DW_SPI_ISR              0x30U
#define DW_SPI_RISR             0x34U
#define DW_SPI_TXOICR               0x38U
#define DW_SPI_RXOICR               0x3cU
#define DW_SPI_RXUICR               0x40U
#define DW_SPI_MSTICR               0x44U
#define DW_SPI_ICR              0x48U
#define DW_SPI_DMACR                0x4cU
#define DW_SPI_DMATDLR              0x50U
#define DW_SPI_DMARDLR              0x54U
#define DW_SPI_IDR              0x58U
#define DW_SPI_VERSION              0x5cU
#define DW_SPI_DR               0x60U
#define DW_SPI_RX_SAMPLE_DELAY          0xf0U
#define DW_SPI_SPI_CTRL0            0xf4U
#define DW_SPI_DDR_DRIVE_EDGE           0xf8U
#define DW_SPI_DLL_MST_CTRL     0x14cU
#define DW_SPI_DLL_SLV_CTRL     0x150U
#define DW_SPI_DLL_OBS_REG1     0x154U
#define DW_SPI_DLL_OBS_REG2     0x158U
#define DW_SPI_RESETN_TO_PAD    0x15cU
#define DW_SPI_INTN_IN          0x160U
#define DW_SPI_EXT_CTRL         0x164U
#define DW_SPI_MST_CTRL_SET     0x168U
#define DW_SPI_MST_CTRL_CLR     0x16cU
#define DW_SPI_SLV_CTRL_SET     0x170U
#define DW_SPI_SLV_CTRL_CLR     0x174U
#define DW_SPI_EXT_CTRL_SET     0x178U
#define DW_SPI_EXT_CTRL_CLR     0x17cU

/* Bit fields in CTRLR0 */
#define SPI_DFS_OFFSET              0U
#define DFS_8_BIT               8U
#define DFS_32_BIT              32U

#define SPI_FRF_OFFSET              6U
#define SPI_FRF_SPI             0U
#define SPI_FRF_SSP             1U
#define SPI_FRF_MICROWIRE           2U
#define SPI_FRF_RESV                3U

#define SPI_MODE_OFFSET             8U
#define SPI_SCPH_OFFSET             8U
#define SPI_SCOL_OFFSET             9U

#define SPI_TMOD_OFFSET             10U
#define SPI_TMOD_MASK               (3U << SPI_TMOD_OFFSET)
#define SPI_TMOD_TR             0U      /* xmit & recv */
#define SPI_TMOD_TO             1U      /* xmit only */
#define SPI_TMOD_RO             2U      /* recv only */
#define SPI_TMOD_EPROMREAD          3U      /* eeprom read mode */

#define SPI_SLVOE_OFFSET            12U
#define SPI_SLVOE_MASK              (1U << SPI_SLVOE_OFFSET)
#define SPI_SLVOE_ENABLE            0U
#define SPI_SLVOE_DISABLE           1U

#define SPI_SRL_OFFSET              13U
#define SPI_CFS_OFFSET              16U

#define SPI_SPI_FRF_OFFSET          22U
#define SPI_SPI_FRF_MASK            (3U << SPI_FRF_OFFSET)
#define SPI_STANDARD_MODE           0U
#define SPI_DUAL_MODE               1U
#define SPI_QAUD_MODE               2U
#define SPI_OCTAL_MODE              3U

/* Bit fields in SPI_CTRLR0 */
#define SPI_TRANS_TYPE_OFFSET           0U
#define SPI_CTRLR0_TRANS_TYPE_OFFSET        0U
#define SPI_CTRLR0_TRANS_TYPE_MASK      GENMASK(1U, 0U)
#define SPI_CTRLR0_TRANS_TYPE_TT0       0U /* Instruction and Address will be sent in Standard SPI Mode */
#define SPI_CTRLR0_TRANS_TYPE_TT1       1U /* Instruction will be sent in Standard SPI Mode and Address will be sent in the mode specified by CTRLR0.SPI_FRF */
#define SPI_CTRLR0_TRANS_TYPE_TT2       2U /* Both Instruction and Address will be sent in the mode specified by SPI_FRF */
#define SPI_CTRLR0_TRANS_TYPE_TT3       3U /* Reserved */

#define SPI_BOTH_IN_SPIFRF_MODE         2U
#define SPI_ADDR_L_OFFSET           2U
#define SPI_ADDR_L_8_BITS           2U
#define SPI_ADDR_L_16_BITS          4U
#define SPI_ADDR_L_32_BITS          8U
#define SPI_CLK_STRETCH_EN_OFFSET       30U
#define SPI_CLK_STRETCH_EN          1U

#define SPI_CTRLR0_INST_L_OFFSER        8
#define SPI_CTRLR0_INST_L_MASK          GENMASK(9U, 8U)
#define SPI_CTRLR0_NO_INST          0U
#define SPI_CTRLR0_INST_L4          1U
#define SPI_CTRLR0_INST_L8          2U
#define SPI_CTRLR0_INST_L16         3U

#define SPI_CTRLR0_WAIT_CYCLE_OFFSET        11U
#define SPI_CTRLR0_WAIT_CYCLE_MASK      GENMASK(15U, 11U)

/* Bit fields in TXFTLR */
#define SPI_TXFTHR_OFFSET           16U

/* Bit fields in SR, 7 bits */
#define SR_MASK                 GENMASK(6U, 0U) /* cover 7 bits */
#define SR_BUSY                 BIT(0)
#define SR_TF_NOT_FULL              BIT(1)
#define SR_TF_EMPT              BIT(2)
#define SR_RF_NOT_EMPT              BIT(3)
#define SR_RF_FULL              BIT(4)
#define SR_TX_ERR               BIT(5)
#define SR_DCOL                 BIT(6)

/* Bit fields in ISR, IMR, RISR, 7 bits */
#define SPI_INT_TXEI            (1U << 0U)
#define SPI_INT_TXOI            (1U << 1U)
#define SPI_INT_RXUI            (1U << 2U)
#define SPI_INT_RXOI            (1U << 3U)
#define SPI_INT_RXFI            (1U << 4U)
#define SPI_INT_MSTI            (1U << 5U)

/* Bit fields in VERSION */
#define SPI_VERSION_102A            0x3130322aU
#define SPI_VERSION_103A            0x3130332aU
#define SPI_VERSION_200A            0x3230302aU

#define SPI_MAX_BUS_CLK             24000000U
#define SPI_PLL_200M_MAX_BUS_CLK        200000000U
#define SPI_PLL_300M_MAX_BUS_CLK        300000000U
#define SPI_PLL_400M_MAX_BUS_CLK        400000000U
#define SPI_PLL_600M_MAX_BUS_CLK        600000000U
#define SPI_PLL_800M_MAX_BUS_CLK        800000000U

#define RX_TIMEOUT              10000
#define DW_SPI_FIFO_LEN             64U
#define SPI_MST_DMA_TXRX_DLR            (DW_SPI_FIFO_LEN >> 1) //half fifo depth
#define DW_SPI_SLV_FIFO_LEN         32U
#define SPI_SLV_DMA_TXRX_DLR            16U

/* only used by 8 io mode */
#define INST_ADDR_LEN_16BIT
// #define INST_ADDR_LEN_8BIT

#if (STD_ON == FLS_QSPI_DMA_USED)
#define MAX_WRITE_SIZE          (32U << 10U) //32KB
#define MAX_READ_SIZE           (32U << 10U) //32KB
#else
#define MAX_WRITE_SIZE          64U
#define MAX_READ_SIZE           64U
#endif

#define SPI_XFER_BEGIN          BIT(0)  /* Assert CS before transfer */
#define SPI_XFER_END            BIT(1)  /* Deassert CS after transfer */
#define SPI_XFER_ONCE           (SPI_XFER_BEGIN | SPI_XFER_END)
#define SPI_XFER_OPCODE         BIT(2)
#define SPI_XFER_DATA           BIT(3)

#define CLK_SPI_S_SEL_OFFSET        (20U)
#define CLK_SPI_S_SEL_MASK      (3U << CLK_SPI_S_SEL_OFFSET)
#define CLK_SPI_S_SEL_CPLL_24M      (0U)
#define CLK_SPI_S_SEL_EPLL_125M     (1U)
#define CLK_SPI_S_SEL_CPLL_156M     (2U)
#define CLK_SPI_S_SEL_CPLL_208M     (3U)
#define CLK_SPI_S_SEL_MAX       (4U)

#define FLASH_SAFETY_NOR                0U
#define FLASH_SAFETY_NAND_2K            1U
#define FLASH_SAFETY_NAND_4K            2U
#define FLASH_SAFETY_NAND_2KMP          3U
#define FLASH_SAFETY_NAND_4KMP          4U
#define FLASH_EMMC_DUAL_BOOT            7U
#define FLASH_NOR                       8U
#define FLASH_NAND_2K                   9U
#define FLASH_NAND_4K                   10U
#define FLASH_NAND_2KMP                 11U
#define FLASH_NAND_4KMP                 12U
#define FLASH_EMMC_BOOT                 13U
#define FLASH_EMMC                      14U
#define FLASH_HYPER                     15U

//#define readl(reg)            REG_READ32(reg)
//#define writel(reg, val)      REG_WRITE32(reg, val)

struct dw_poll_priv {
    uint32 entries;
    void *tx;
    void *rx;
    uint32 fifowidth;
};

struct dw_spi_priv {
    uint32 mode;
    const void *tx;
    const void *tx_end;
    void *rx;
    void *rx_end;
    uint32 fifo_len;            /* depth of the FIFO buffer */
    uint32 max_xfer;            /* Maximum transfer size (in bits) */
    uint32 bits_per_word;
    uint32 len;
    uint8 cs;               /* chip select pin */
    uint8 tmode;            /* TR/TO/RO/EEPROM */
    uint8 type;         /* SPI/SSP/MicroWire */
    uint8 frf;          /* standard/dual/qaud/octal */
    uint32 ndf;
    uint8 trans_type;   /* tt0/tt1/tt2/tt3 */
    uint8 addr_l;
    uint8 inst_l;
    uint8 spi_ddr;
    uint8 inst_ddr;
    uint8 rxds_en;
    uint8 rxds_vl;
    uint8 clk_streth;
    uint8 wait_cycle;
    uint32 txftlr;
    uint32 rxftlr;
    uint32 ext_ctrl;
    uint8 xfer_data;
    volatile uint32 complete;
#if (STD_ON == FLS_QSPI_DMA_USED)
    /**< @brief Address of SPI Fifo. */
    uint32 u32DmaAddr;
    /**< @brief Channel ID used for dma TX. */
    sint32 s32DmaTxCh;
    /**< @brief Channel ID used for dma RX. */
    sint32 s32DmaRxCh;
    /**< @brief Req ID used for request DMA TX channel. */
    uint32 u32DmaTxReqId;
    /**< @brief Req ID used for request DMA RX channel. */
    uint32 u32DmaRxReqId;
#endif
};

#define FLS_START_SEC_CODE
#include "Fls_MemMap.h"

/* spi master APIs */
void spi_hw_init(Ospi_Object* OspiObj);
void spi_hw_deinit(void);
void spi_hw_updatecfg(Ospi_Object* OspiObj);
void spi_delay_init(uint32 flash_delay_setting);
int spi_mem_adjust_op_size(struct spi_mem_op *op);
int spi_mem_exec_op(uint32 flash_type, const struct spi_mem_op *op);

#define FLS_STOP_SEC_CODE
#include "Fls_MemMap.h"

#endif
