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
#include "Reg_eSys.h"
#include "Reg_eSys_Common.h"
#include "Reg_eSys_Fls.h"
#include "Dw_Spi.h"
#include "McalLib.h"
#include "StdRegMacros.h"
#if (STD_ON == FLS_QSPI_DMA_USED)
#include "Dma.h"
#endif

#ifndef FLS_EMMCFLASH_DRIVER
#define writel(value, address)  REG_WRITE32(address, value)
#define readl(address)          REG_READ32(address)

#define CLK_FLASH_OSPI_SEL_OFFSET   (2U)
#define CLK_FLASH_OSPI_SEL_MASK     (3U << CLK_FLASH_OSPI_SEL_OFFSET)
#define CLK_FLASH_OSPI_SEL_PLL_24M  (0U)
#define CLK_FLASH_OSPI_SEL_PLL_400M (1U)
#define CLK_FLASH_OSPI_SEL_PLL_600M (2U)
#define CLK_FLASH_OSPI_SEL_PLL_800M (3U)

#define CLK_SAFE_QSPI_SEL_OFFSET    (2U)
#define CLK_SAFE_QSPI_SEL_MASK      (3U << CLK_SAFE_QSPI_SEL_OFFSET)
#define CLK_SAFE_QSPI_SEL_PLL_24M   (0U)
#define CLK_SAFE_QSPI_SEL_PLL_200M  (1U)
#define CLK_SAFE_QSPI_SEL_PLL_300M  (2U)
#define CLK_SAFE_QSPI_SEL_PLL_400M  (3U)

#define RXDQS_SAMPLE_DLY_MAX        (0x7fU) /* 127 sample delays */

#define FLS_START_SEC_VAR_INIT_32
#include "Fls_MemMap.h"

static uint32 ssi_rx_sample_delay = 0U;
static uint32 ssi_ddr_drive_edge = 0U;
static uint32 ssi_version = SPI_VERSION_200A;
static uint32 flash_cs_gpio_group_addr = 0U;
static uint32 flash_cs_gpio_pin = 0U;
static uint32 flash_current_freq = 0U;
static uint32 flash_current_srcfreq = 0U;

#define FLS_STOP_SEC_VAR_INIT_32
#include "Fls_MemMap.h"

#define FLS_START_SEC_VAR_INIT_8
#include "Fls_MemMap.h"

static uint8 flash_tx_opcode_byteorder_convert = 0U;
static uint8 flash_data_byteorder_convert = 0U;
static uint8 flash_rxds_sample_delay = 0U;
static uint8 flash_rxds_en = 0U;
static uint8 flash_rxds_revert_en = 0U;
static uint8 dll_set_flag = 0U;

#define FLS_STOP_SEC_VAR_INIT_8
#include "Fls_MemMap.h"

#define FLS_START_SEC_CONST_32
#include "Fls_MemMap.h"

static const uint32 main_flash[] = {
    FLASH_HYPER,
    FLASH_NAND_2K,
    FLASH_NAND_2KMP,
    FLASH_NAND_4K,
    FLASH_NAND_4KMP,
    FLASH_NOR,
};

static const uint32 safety_flash[] = {
    FLASH_SAFETY_NAND_2K,
    FLASH_SAFETY_NAND_2KMP,
    FLASH_SAFETY_NAND_4K,
    FLASH_SAFETY_NAND_4KMP,
    FLASH_SAFETY_NOR,
};

#define FLS_STOP_SEC_CONST_32
#include "Fls_MemMap.h"

#define FLS_START_SEC_CODE
#include "Fls_MemMap.h"

static boolean is_main_flash(uint32 flash_type)
{
    uint8 i;
    for (i = 0U; i < 6U; i++) {
        if (flash_type == main_flash[i]) {
            return (boolean)TRUE;
        }
    }
    return (boolean)FALSE;
}

static boolean is_safety_flash(uint32 flash_type)
{
    uint8 i;
    for (i = 0U; i < 5U; i++) {
        if (flash_type == safety_flash[i]) {
            return (boolean)TRUE;
        }
    }
    return (boolean)FALSE;
}

static inline uint32 dw_read(uint32 flash_type, uint32 offset)
{
    uint32 dw_spi_base = FLASH_SYS_OSPI_BASE;

    if (is_safety_flash(flash_type) == (boolean)TRUE) {
        dw_spi_base = AXERA_QSPI_BASEADDR;
    }
    return readl((dw_spi_base + offset));
}

static inline void dw_write(uint32 flash_type, uint32 offset, uint32 val)
{
    uint32 dw_spi_base = FLASH_SYS_OSPI_BASE;
    if (is_safety_flash(flash_type) == (boolean)TRUE) {
        dw_spi_base = AXERA_QSPI_BASEADDR;
    }
    writel(val, (dw_spi_base + offset));
}

static void main_ospi_pin_config(void)
{
#if (STD_OFF == FLS_SINGLE_FLASH_MODE)
    uint32 val;
#endif

#ifndef SPI_HAPS_DEBUG
#if (STD_OFF == FLS_SINGLE_FLASH_MODE)
    // pull-up/pull-down and driver strength config
    writel(0x10003U, (PIN_MUX_G9_BASE + OSPI_CLK));
    writel(0x10003U, (PIN_MUX_G9_BASE + OSPI_SIO0));
    writel(0x10003U, (PIN_MUX_G9_BASE + OSPI_SIO1));
    writel(0x10003U, (PIN_MUX_G9_BASE + OSPI_SIO2));
    writel(0x10003U, (PIN_MUX_G9_BASE + OSPI_SIO3));
    writel(0x10003U, (PIN_MUX_G9_BASE + OSPI_SIO4));
    writel(0x10003U, (PIN_MUX_G9_BASE + OSPI_SIO5));
    writel(0x10003U, (PIN_MUX_G9_BASE + OSPI_SIO6));
    writel(0x10003U, (PIN_MUX_G9_BASE + OSPI_SIO7));
    writel(0x10003U, (PIN_MUX_G9_BASE + OSPI_RWDS));
    writel(0x60083U, (PIN_MUX_G9_BASE + OSPI_CSN0)); // GPIO6 A06
    writel(0x60083U, (PIN_MUX_G9_BASE + OSPI_CSN1)); // GPIO6 A17
    //software mode
    val = readl((GPIO6_BASE + 0x4U + 6U * 0x4U));
    val &= ~(1U << 2U);
    //direction
    val |= (1U << 1U);
    //default high
    val |= (1U << 0U);
    writel(val, (GPIO6_BASE + 0x4U + 6U * 0x4U));
#endif
#else
    /* gpio clk reset */
    val = readl(FLASH_SYS_CK_RST_BASE + 0x40U);
    val |= ((uint32)0x3U << 11U);
    writel(val, (FLASH_SYS_CK_RST_BASE + 0x40U));

    val = readl(FLASH_SYS_CK_RST_BASE + 0x120U);
    val &= ~((uint32)0x3U << 12U | (uint32)0x3U);
    writel(val, (FLASH_SYS_CK_RST_BASE + 0x120U));

    // gpio default high
    val = readl((GPIO6_BASE + 0x4U + 6U * 0x4U));
    val &= ~((uint32)1U << 2U);
    //direction
    val |= ((uint32)1U << 1U);
    val |= ((uint32)1U << 0U);
    writel(val, (GPIO6_BASE + 0x4U + 6U * 0x4U));
#endif
}
#if 0
static void safety_qspi_pin_config(void)
{
    uint32 val;
#ifndef SPI_HAPS_DEBUG
    // pull-up/pull-down and driver strength config
    writel(0x00003, (AXERA_PIN_REG_G2_BASEADDR + QSPI_CLK));
    writel(0x00003, (AXERA_PIN_REG_G2_BASEADDR + QSPI_SIO0));
    writel(0x00003, (AXERA_PIN_REG_G2_BASEADDR + QSPI_SIO1));
    writel(0x00003, (AXERA_PIN_REG_G2_BASEADDR + QSPI_SIO2));
    writel(0x00003, (AXERA_PIN_REG_G2_BASEADDR + QSPI_SIO3));
    writel(0x00003, (AXERA_PIN_REG_G2_BASEADDR + OSPI_SIO4));
    writel(0x60083, (AXERA_PIN_REG_G2_BASEADDR + QSPI_CS0_N)); // GPIO1 A21

    //software mode
    val = readl((AXERA_GPIO_1_BASEADDR + 0x4 + 21 * 0x4));
    val &= ~(1 << 2);
    //direction
    val |= (1 << 1);
    //default high
    val |= (1 << 0);
    writel(val, (AXERA_GPIO_1_BASEADDR + 0x4 + 21 * 0x4));
#else
    /* gpio clk reset */
    val = readl(AXERA_WRAP_CK_RST_BASEADDR + 0x20);
    val |= (1 << 1);
    writel(val, AXERA_WRAP_CK_RST_BASEADDR + 0x20);
    val = readl(AXERA_WRAP_CK_RST_BASEADDR + 0x48);
    val |= (1 << 3 | 1 << 8);
    writel(val, AXERA_WRAP_CK_RST_BASEADDR + 0x48);
    val = readl(AXERA_WRAP_CK_RST_BASEADDR + 0x128);
    val &= ~(0x3 << 13);
    writel(val, (AXERA_WRAP_CK_RST_BASEADDR + 0x128));

    // gpio default high
    val = readl((AXERA_GPIO_1_BASEADDR + 0x4 + 21 * 0x4));
    val &= ~(1 << 2);
    //direction
    val |= (1 << 1);
    val |= (1 << 0);
    writel(val, (AXERA_GPIO_1_BASEADDR + 0x4 + 21 * 0x4));
#endif
}
#endif

static void spi_pin_config(uint32 flash_type)
{
    if (is_main_flash(flash_type) == (boolean)TRUE) {
        main_ospi_pin_config();
    } else if (is_safety_flash(flash_type) == (boolean)TRUE) {
        //safety_qspi_pin_config();
    }
}

static void spi_enable_chip(uint32 flash_type, uint32 enable)
{
    dw_write(flash_type, DW_SPI_SSIENR, ((enable != 0U) ? 1U : 0U));
}

#if 0
static uint32 get_left_cnt(struct dw_spi_priv *priv, uint32 left_len)
{
    uint32 left_cnt;

    switch (priv->bits_per_word) {
    case 32:
        left_cnt = left_len / 4 + left_len % 4 ? 1 : 0;
        break;
    case 16:
        left_cnt = left_len / 2 + left_len % 2 ? 1 : 0;
        break;
    case 8:
    default:
        left_cnt = left_len;
        break;
    }

    return left_cnt;
}
#endif

/* Return the max entries we can fill into tx fifo */
static inline uint32 tx_max(uint32 flash_type, struct dw_spi_priv *priv)
{
    uint32 tx_left_len, tx_left_cnt, tx_room;

    tx_left_len = (uint32)((const uint8*)priv->tx_end - (const uint8*)priv->tx);
    tx_room = priv->fifo_len - dw_read(flash_type, DW_SPI_TXFLR);

    if (priv->xfer_data == 0U) {
        switch (priv->inst_l) {
        case SPI_CTRLR0_INST_L16:
            // tx_left_cnt = tx_left_len / 2 + tx_left_len % 2 ? 1 : 0;
            tx_left_cnt = (tx_left_len >> 1U) + (tx_left_len & 1U);
            break;
        default:
            tx_left_cnt = tx_left_len;
            break;
        }
    } else if (priv->xfer_data == 1U) {
        switch (priv->bits_per_word) {
        case 32U:
            // tx_left_cnt = tx_left_len / 4 + tx_left_len % 4 ? 1 : 0;
            tx_left_cnt = (tx_left_len >> 2U) + (((tx_left_len & 3U) != 0U) ? 1U : 0U);
            break;
        case 16U:
            // tx_left_cnt = tx_left_len / 2 + tx_left_len % 2 ? 1 : 0;
            tx_left_cnt = (tx_left_len >> 1U) + (tx_left_len & 1U);
            break;
        case 8U:
        default:
            tx_left_cnt = tx_left_len;
            break;
        }
    } else {
        tx_left_cnt = tx_left_len;
    }

    return MIN(tx_left_cnt, tx_room);
}

/* Return the max entries we should read out of rx fifo */
static inline uint32 rx_max(uint32 flash_type, struct dw_spi_priv *priv)
{
    uint32 rx_left_len, rx_left_cnt;

    rx_left_len = (uint32)((uint8*)priv->rx_end - (uint8*)priv->rx);

    switch (priv->bits_per_word) {
    case 32U:
        // rx_left_cnt = rx_left_len / 4 + rx_left_len % 4 ? 1 : 0;
        rx_left_cnt = (rx_left_len >> 2U) + (((rx_left_len & 3U) != 0U) ? 1U : 0U);
        break;
    case 16U:
        // rx_left_cnt = rx_left_len / 2 + rx_left_len % 2 ? 1 : 0;
        rx_left_cnt = (rx_left_len >> 1U) + (rx_left_len & 1U);
        break;
    case 8U:
    default:
        rx_left_cnt = rx_left_len;
        break;
    }

    return MIN(rx_left_cnt, dw_read(flash_type, DW_SPI_RXFLR));
}

#if 0
static void dw_write_cmd(uint32 flash_type, struct dw_spi_priv *priv,
                const struct spi_mem_op *op)
{
    uint16 i, txw;

    switch (priv->inst_l) {
    case SPI_CTRLR0_INST_L16:
        for (i = 0; i < op->cmd.nbytes; i += 2) {
            txw = *(uint16 *)(priv->tx + i);
            // printf("-> tx = 0x%x\r\n", txw);
            dw_write(flash_type, DW_SPI_DR, txw);
        }
        break;
    }
}

static void dw_write_addr(uint32 flash_type, struct dw_spi_priv *priv,
                const struct spi_mem_op *op)
{
    uint16 i, txw;

    switch (priv->addr_l) {
    case SPI_ADDR_L_16_BITS:
        for (i = 0; i < op->addr.nbytes; i += 2) {
            txw = *((uint16 *)(priv->tx + op->cmd.nbytes + i));
            // printf("-> tx = 0x%x\r\n", txw);
            dw_write(flash_type, DW_SPI_DR, txw);
        }
        break;
    }
}

static void dw_writer(uint32 flash_type, struct dw_spi_priv *priv,
                const struct spi_mem_op *op)
{
    uint32 max = tx_max(flash_type, priv);
    uint32 txw = 0;

    while (max--) {
        /* Set the tx word if the transfer's original "tx" is not null */
        if (priv->tx_end - priv->len) {
            if (priv->bits_per_word == 8) {
                txw = *(uint8 *)(priv->tx);
                dw_write(flash_type, DW_SPI_DR, txw);
                // printf("-> tx = 0x%x\r\n", txw);
            } else if (priv->bits_per_word == 16) {
                txw = *(uint16 *)(priv->tx);
                dw_write(flash_type, DW_SPI_DR, txw);
                // printf("-> tx = 0x%x\r\n", txw);
            } else if (priv->bits_per_word == 32) {
                if (priv->xfer_data == 0) {
                    dw_write_cmd(flash_type, priv, op);
                    dw_write_addr(flash_type, priv, op);
                }
                if (priv->xfer_data == 1) {
                    txw = *(uint32 *)(priv->tx);
                    dw_write(flash_type, DW_SPI_DR, txw);
                    // printf("-> tx = 0x%x\r\n", txw);
                }
            }
        }
        priv->tx += (priv->bits_per_word >> 3);
    }
}
#endif

#if 1
static void dw_writer(uint32 flash_type, struct dw_spi_priv *priv,
                const struct spi_mem_op *op)
{
    uint32 max = tx_max(flash_type, priv);
    uint32 txw = 0;

    while (max-- != 0U) {
        /* Set the tx word if the transfer's original "tx" is not null */
        if (priv->tx != NULL_PTR) {
            if (priv->xfer_data == 0U) {
                if (op->cmd.buswidth == 1U) {
                    txw = *(const uint8 *)(priv->tx);
                    dw_write(flash_type, DW_SPI_DR, txw);
                    // printf("-> tx = 0x%x\r\n", txw);
                    priv->tx = (const uint8 *)priv->tx + 1;
                } else if (op->cmd.buswidth == 8U) {
                    /* addr = 16bit, inst = 16bit */
                    txw = *(const uint16 *)(priv->tx);
                    dw_write(flash_type, DW_SPI_DR, txw);
                    // printf("-> tx = 0x%x\r\n", txw);
                    priv->tx = (const uint8 *)priv->tx + 2;
                }
            }
            if (priv->xfer_data == 1U) {
                if (priv->bits_per_word == 8U) {
                    txw = *(const uint8 *)(priv->tx);
                    dw_write(flash_type, DW_SPI_DR, txw);
                    // printf("-> tx = 0x%x\n", txw);
                } else if (priv->bits_per_word == 16U) {
                    txw = *(const uint16 *)(priv->tx);
                    dw_write(flash_type, DW_SPI_DR, txw);
                    // printf("-> tx = 0x%x\r\n", txw);
                } else if (priv->bits_per_word == 32U) {
                    txw = *(const uint32 *)(priv->tx);
                    dw_write(flash_type, DW_SPI_DR, txw);
                    // printf("-> tx = 0x%x\r\n", txw);
                }
                priv->tx = (const uint8 *)priv->tx + (priv->bits_per_word >> 3U);
            }
        }
    }
}
#endif

static void dw_reader(uint32 flash_type, struct dw_spi_priv *priv)
{
    uint32 max = rx_max(flash_type, priv);
    uint32 rxw;

    while (max-- != 0U) {
        uint32 bytes_left = (uint32)((uint8 *)priv->rx_end - (uint8 *)priv->rx); /*PRQA S 2823 */
		if (bytes_left == 0U) {
			break;
		}
        rxw = dw_read(flash_type, DW_SPI_DR);
        // printf("<- rx = 0x%x\r\n", rxw);

        /* Care about rx if the transfer's original "rx" is not null */
        if (priv->rx != NULL_PTR) {
            if (priv->bits_per_word == 8U) {
                *(uint8 *)(priv->rx) = (uint8)rxw;
                priv->rx = (uint8 *)priv->rx + 1U;
            } else if (priv->bits_per_word == 16U) {
                if (bytes_left == 1U) {
                    *(uint8 *)(priv->rx) = (uint8)(rxw & 0xFFU);
                    priv->rx = (uint8 *)priv->rx + 1U;
				} else {
                    *(uint16 *)(priv->rx) = (uint16)rxw;
                    priv->rx = (uint8 *)priv->rx + 2U;
				}
                //ax_memcpy(priv->rx, &rxw, 2);
            } else if (priv->bits_per_word == 32U) {
                *(uint32 *)(priv->rx) = rxw;
                priv->rx = (uint8 *)priv->rx + 4U;
                //ax_memcpy(priv->rx, &rxw, 4);
            }
        }
    }
}

#if (STD_ON == FLS_QSPI_DMA_USED)
LOCAL_INLINE int dw_spi_request_dma(uint32 flash_type, struct dw_spi_priv *priv)
{
    if (priv->s32DmaRxCh >= 0 && priv->s32DmaTxCh >= 0) {
        return 0;
    }

    priv->u32DmaRxReqId = 23U;
    priv->u32DmaTxReqId = 24U;
    priv->s32DmaRxCh = Dma_ChRequest(23U); /* request dma channel */
    priv->s32DmaTxCh = Dma_ChRequest(24U); /* request dma channel */

    if(is_main_flash(flash_type) == (boolean)TRUE) {
        priv->u32DmaAddr = FLASH_SYS_OSPI_BASE + DW_SPI_DR;
    } else {
        priv->u32DmaAddr = AXERA_QSPI_BASEADDR + DW_SPI_DR;
    }

    if (priv->s32DmaRxCh < 0 || priv->s32DmaTxCh < 0) {
        return -1;
    } else {
        return 0;
    }
}

LOCAL_INLINE void dw_spi_release_dma(struct dw_spi_priv *priv)
{
    if (priv->s32DmaRxCh >= 0) {
        Dma_ChRelease(priv->s32DmaRxCh); /* release dma channel */
        Dma_ChRelease(priv->s32DmaTxCh); /* release dma channel */
    }

    priv->s32DmaRxCh = -1;
    priv->s32DmaTxCh = -1;
}

LOCAL_INLINE void dw_spi_stop_dma(uint32 flash_type, struct dw_spi_priv *priv)
{
}

static void dw_spi_dma_done(void *data)
{
    struct dw_spi_priv *priv = (struct dw_spi_priv *)data;
    /* clear rx flag */
    priv->complete = 1U;
    dw_spi_release_dma(priv);
    //dw_spi_finalize_current_transfer(pDWspiDev, TRUE);
}

int dw_spi_dma_transfer(uint32 flash_type, struct dw_spi_priv *priv)
{
    Dma_Tr_Width dev_width;
    Dma_XferConfig spiDmaXfer;
    Dma_EventsType spiDmaEvent;
    uint32 burst_len = priv->fifo_len / 2U;

    if(0 != dw_spi_request_dma(flash_type, priv)) {
        return -1;
    }

    switch (priv->bits_per_word) {
        case 32U:
            dev_width = DMA_TR_WIDTH_32BITS;
            break;
        case 16U:
            dev_width = DMA_TR_WIDTH_16BITS;
            break;
        case 8U:
        default:
            dev_width = DMA_TR_WIDTH_8BITS;
            break;
    }

    if (priv->tx != NULL_PTR) {
    /* TX dma config */
    spiDmaXfer.req_id = priv->u32DmaTxReqId;
    spiDmaXfer.chan_id = priv->s32DmaTxCh;
    spiDmaXfer.src_addr = (uint64)(uint32)priv->tx;
    spiDmaXfer.dst_addr = (uint64)priv->u32DmaAddr;
    spiDmaXfer.xfer_len = priv->len;
    spiDmaXfer.src_width = DMA_TR_WIDTH_64BITS;
    spiDmaXfer.dst_width = dev_width;
    spiDmaXfer.burst_len = burst_len;
    spiDmaXfer.endian = DMA_ENDIAN_DISABLE;
    spiDmaXfer.direction = DMA_MEM_TO_DEV;
    } else {
    /* RX dma config */
    spiDmaXfer.req_id = priv->u32DmaRxReqId;
    spiDmaXfer.chan_id = priv->s32DmaRxCh;
    spiDmaXfer.src_addr = (uint64)priv->u32DmaAddr;
    spiDmaXfer.dst_addr = (uint64)(uint32)priv->rx;
    spiDmaXfer.xfer_len = priv->len;
    spiDmaXfer.src_width = dev_width;
    spiDmaXfer.dst_width = DMA_TR_WIDTH_64BITS;
    spiDmaXfer.burst_len = burst_len;
    spiDmaXfer.endian = DMA_ENDIAN_DISABLE;
    spiDmaXfer.direction = DMA_DEV_TO_MEM;
    }

    spiDmaEvent.Dma_Callback = dw_spi_dma_done;
    spiDmaEvent.Dma_Callback_param = priv;
    priv->complete = 0;

    /* enable underflow and overflow irq */
    //dw_spi_umask_intr(pDWspiDev, DW_SPI_INT_RXUI | DW_SPI_INT_RXOI);


    if (priv->tx != NULL_PTR) {
        dw_write(flash_type, DW_SPI_DMATDLR, priv->fifo_len - burst_len);
        /* enable dma of qspi */
        dw_write(flash_type, DW_SPI_DMACR, 2U);
        spi_enable_chip(flash_type, 1U);
        /* start dma transfer */
        Dma_ChStartTransfer((const Dma_XferConfig)spiDmaXfer, (const Dma_EventsType)spiDmaEvent);
    } else {
        /* start dma transfer */
        dw_write(flash_type, DW_SPI_DMARDLR, (burst_len - 1U));
        /* enable dma of qspi */
        dw_write(flash_type, DW_SPI_DMACR, 1U);
        spi_enable_chip(flash_type, 1U);
        Dma_ChStartTransfer((const Dma_XferConfig)spiDmaXfer, (const Dma_EventsType)spiDmaEvent);
        dw_write(flash_type, DW_SPI_DR, 0xffffffffU);
    }
    /* check dma timeout */
    return 0;
}
#endif

static int poll_transfer(uint32 flash_type, struct dw_spi_priv *priv,
                const struct spi_mem_op *op)
{
    if (priv->rx != NULL_PTR)
        /* dummy word to trigger RXONLY transfer */
        dw_write(flash_type, DW_SPI_DR, 0xffffffffU);
    do {
        if (priv->tx != NULL_PTR) {
            dw_writer(flash_type, priv, op);
        } else if (priv->rx != NULL_PTR) {
            dw_reader(flash_type, priv);
        } else {
            return -1;
        }
    } while (priv->rx_end > priv->rx || priv->tx_end > priv->tx);

    return 0;
}

static void main_ospi_ext_cs_manage(uint32 on)
{
    uint32 val;
#ifndef SPI_HAPS_DEBUG
    //value
    if (on != 0U) {//high
        val = readl((GPIO6_BASE + 0x4U + 6U * 0x4U));
        val |= ((uint32)1U << 0U);
        writel(val, (GPIO6_BASE + 0x4U + 6U * 0x4U));
    } else {//low
        val = readl((GPIO6_BASE + 0x4U + 6U * 0x4U));
        val &= ~ ((uint32)1U << 0U);
        writel(val, (GPIO6_BASE + 0x4U + 6U * 0x4U));
    }
#else
    if (on != 0U) {
        val = readl((GPIO6_BASE + 0x4U + 6U * 0x4U));
        val |= ((uint32)1U << 0U);
        writel(val, (GPIO6_BASE + 0x4U + 6U * 0x4U));
    } else {
        val = readl((GPIO6_BASE + 0x4U + 6U * 0x4U));
        val &= ~((uint32)1U << 0U);
        writel(val, (GPIO6_BASE + 0x4U + 6U * 0x4U));
    }
#endif
}

static void safety_qspi_ext_cs_manage(uint32 on)
{
    uint32 val;
    if (on != 0U) {
        val = readl((flash_cs_gpio_group_addr + 0x4U + flash_cs_gpio_pin * 0x4U));
        val |= ((uint32)1U << 0U);
        writel(val, (flash_cs_gpio_group_addr + 0x4U + flash_cs_gpio_pin * 0x4U));
    } else {
        val = readl((flash_cs_gpio_group_addr + 0x4U + flash_cs_gpio_pin * 0x4U));
        val &= ~((uint32)1U << 0U);
        writel(val, (flash_cs_gpio_group_addr + 0x4U + flash_cs_gpio_pin * 0x4U));
    }
}

static void external_cs_manage(uint32 flash_type, uint32 on)
{
    if (is_main_flash(flash_type) == (boolean)TRUE) {
        main_ospi_ext_cs_manage(on);
    } else if (is_safety_flash(flash_type) == (boolean)TRUE) {
        safety_qspi_ext_cs_manage(on);
    }
}

static void dw_spi_dwc_init(struct dw_spi_priv *priv)
{
    (void)ax_memset(priv, 0, sizeof(struct dw_spi_priv));
    priv->max_xfer = 32U;
    priv->bits_per_word = 8U;
    priv->fifo_len = DW_SPI_FIFO_LEN;
    priv->mode = 0U;
}

static void dw_spi_priv_init(struct dw_spi_priv *priv, const struct spi_mem_op *op,
                                const unsigned long flags)
{
    if ((flags & SPI_XFER_OPCODE) != 0U) {
        switch (op->cmd.buswidth) {
        case 4:
            priv->frf = SPI_QAUD_MODE;
            priv->bits_per_word = 8U;
            break;
        case 8:
            priv->frf = SPI_OCTAL_MODE;
#ifdef INST_ADDR_LEN_16BIT
            priv->bits_per_word = 16U;
            priv->ext_ctrl = 0U;
            if (flash_tx_opcode_byteorder_convert == 1U)
                priv->ext_ctrl |= ((uint32)1U << 4U);
#endif
#ifdef INST_ADDR_LEN_8BIT
            priv->bits_per_word = 8U;
#endif
            break;
        default:
            priv->frf = SPI_STANDARD_MODE;
            priv->bits_per_word = 8U;
            break;
        }
        priv->xfer_data = 0U;
    } else if ((flags & SPI_XFER_DATA) != 0U) {
        switch (op->data.buswidth) {
        case 4:
            priv->frf = SPI_QAUD_MODE;
            priv->bits_per_word = 8U;
            priv->ext_ctrl = 0U;
            break;
        case 8:
            priv->frf = SPI_OCTAL_MODE;
            priv->bits_per_word = 16U;
            priv->ext_ctrl = 0U;
            if (flash_data_byteorder_convert == 1U)
                priv->ext_ctrl |= (((uint32)1U << 6U) | ((uint32)1U << 4U));
            break;
        default:
            priv->frf = SPI_STANDARD_MODE;
            priv->bits_per_word = 8U;
            priv->ext_ctrl = 0U;
            break;
        }
        priv->xfer_data = 1U;
    }

    switch (priv->bits_per_word) {
    case 32U:
        // priv->ndf = (priv->len / 4) + (priv->len % 4 ? 1 : 0) - 1;
        priv->ndf = (priv->len >> 2U) + (((priv->len & 3U) != 0U) ? 1U : 0U) - 1U;
        break;
    case 16U:
        // priv->ndf = (priv->len / 2) + (priv->len % 2 ? 1 : 0) - 1;
        priv->ndf = (priv->len >> 1U) + (priv->len & 1U) - 1U;
        break;
    case 8U:
    default:
        priv->ndf = priv->len - 1U;
        break;
    }

    priv->inst_ddr = priv->spi_ddr = (op->cmd.dtr | op->data.dtr);

    switch (priv->frf) {
    case SPI_QAUD_MODE:
        if (priv->tx != NULL_PTR) {
            priv->trans_type = SPI_CTRLR0_TRANS_TYPE_TT2;
            priv->addr_l = SPI_ADDR_L_8_BITS;
            if ((priv->len > 0U) && (priv->len <= priv->fifo_len))
                priv->txftlr = priv->ndf << SPI_TXFTHR_OFFSET;
            // else
            //  printf("%s: pio xfer len %d error\n", __func__, priv->len);
        }
        if (priv->rx != NULL_PTR) {
            priv->wait_cycle = 0U;
            priv->clk_streth = 1U;
            priv->rxftlr = SPI_MST_DMA_TXRX_DLR + 1U;
        }
        break;
    case SPI_OCTAL_MODE:
        if (priv->tx != NULL_PTR) {
            priv->trans_type = SPI_CTRLR0_TRANS_TYPE_TT2;
            priv->rxds_en = 0U;
            //priv->rxds_vl = 0U;
            if ((flags & SPI_XFER_OPCODE) != 0U) {
#ifdef INST_ADDR_LEN_16BIT
                priv->wait_cycle = 0U;
                if (op->addr.nbytes == 0U)
                        priv->addr_l = 0U;
                else
                    priv->addr_l = SPI_ADDR_L_16_BITS;
                priv->inst_l = SPI_CTRLR0_INST_L16;
#endif
#ifdef INST_ADDR_LEN_8BIT
                priv->addr_l = SPI_ADDR_L_8_BITS;
                priv->inst_l = SPI_CTRLR0_INST_L8;
                priv->ext_ctrl = 0U;
#endif
            } else if ((flags & SPI_XFER_DATA) != 0U) {
                priv->wait_cycle = 0U;
                priv->addr_l = SPI_ADDR_L_16_BITS;
                priv->inst_l = 0U;
            }
            priv->clk_streth = 0U;

            if ((priv->len > 0U) && (priv->len <= priv->fifo_len))
                priv->txftlr = priv->ndf << SPI_TXFTHR_OFFSET;
            // else
            //  printf("%s: pio xfer len %d error\n", __func__, priv->len);
        }
        if (priv->rx != NULL_PTR) {
            priv->trans_type = SPI_CTRLR0_TRANS_TYPE_TT2;
            priv->wait_cycle = 0U;
            priv->clk_streth = 1U;
            priv->addr_l = 0U;
            priv->inst_l = 0U;
            priv->rxftlr = SPI_MST_DMA_TXRX_DLR + 1U;
            if (flash_rxds_en != 0U)
                priv->rxds_en = 1U;
        }
        break;
    case SPI_STANDARD_MODE:
        priv->inst_ddr = priv->spi_ddr = 0U;
        priv->addr_l = 0U;
        priv->inst_l = 0U;
        priv->txftlr = 0U;//priv->ndf << SPI_TXFTHR_OFFSET;
        priv->rxftlr = 0U;//SPI_MST_DMA_TXRX_DLR + 1;
        priv->trans_type = 0U;
        break;
    default:
        priv->inst_ddr = priv->spi_ddr = 0U;
        priv->addr_l = 0U;
        priv->inst_l = 0U;
        priv->txftlr = 0U;
        priv->rxftlr = 0U;
        priv->trans_type = 0U;
        break;
    }
}

static uint32 dw_spi_dwc_update_cr0(struct dw_spi_priv *priv)
{
    return ((priv->bits_per_word - 1U) | ((uint32)priv->type << 6U)
            | (priv->mode << 8U) | ((uint32)priv->tmode << 10U)
            | ((uint32)priv->frf << 22U));
}

static uint32 dw_spi_dwc_update_spicr0(struct dw_spi_priv *priv)
{
    return (((uint32)priv->addr_l << 2U) | ((uint32)priv->inst_l << 8U)
            | ((uint32)priv->spi_ddr << 16U) | ((uint32)priv->inst_ddr << 17U)
            | ((uint32)priv->clk_streth << 30U) | ((uint32)priv->trans_type)
            | ((uint32)priv->wait_cycle << 11U) | ((uint32)priv->rxds_en << 18U));
}

static void ospi_dll_config(uint32 flash_type)
{
    uint32 val, clk_div;
    uint32 count = 1000U;

    if(flash_current_freq >= 67000000U) {
        //printf("lock mode freq = %d\n", flash_current_freq);
        val = dw_read(flash_type, DW_SPI_DLL_MST_CTRL);
        val &= ~0x1U; //set lock mode
        dw_write(flash_type, DW_SPI_DLL_MST_CTRL, val);

        val = dw_read(flash_type, DW_SPI_DLL_SLV_CTRL);
        val |= 0x80U; //set dll_rxds_en
        dw_write(flash_type, DW_SPI_DLL_SLV_CTRL, val);

        val = dw_read(flash_type, DW_SPI_DLL_MST_CTRL);
        val |= 0x4U; //set dll_rst
        dw_write(flash_type, DW_SPI_DLL_MST_CTRL, val);
        do {
            val = dw_read(flash_type, DW_SPI_DLL_OBS_REG1);
            if((val & 0x2U) != 0U)
                break;
            count --;
        } while (count != 0U);
        if (count == 0U) {
            Qspi_Print("dll lock timeout, freq = %d\n", flash_current_freq);
            return;
        }
        //printf("dll lock ok, count = %d\n", count);
        if (is_main_flash(flash_type) != (boolean)TRUE) {
            clk_div = QSPI_CLK_SEL_HZ / flash_current_freq;
        } else {
            clk_div = flash_current_srcfreq / flash_current_freq;
        }
        clk_div = (clk_div + 1U) & 0xfffeU;
        dw_write(flash_type, DW_SPI_BAUDR, clk_div);

        val = dw_read(flash_type, DW_SPI_DLL_SLV_CTRL);
        val &= ~RXDQS_SAMPLE_DLY_MAX; //clear dll_rxds_delay
        val |= flash_rxds_sample_delay; //set dll_rxds_delay = 30
        dw_write(flash_type, DW_SPI_DLL_SLV_CTRL, val);

        val = dw_read(flash_type, DW_SPI_DLL_SLV_CTRL);
        val |= 0x100U; //set dll_rxds_resync
        dw_write(flash_type, DW_SPI_DLL_SLV_CTRL, val);
    } else {
        //printf("bypass mode freq = %d\n", flash_current_freq);
        val = dw_read(flash_type, DW_SPI_DLL_MST_CTRL);
        val |= 0x1U; //set bypass mode
        dw_write(flash_type, DW_SPI_DLL_MST_CTRL, val);

        val = dw_read(flash_type, DW_SPI_DLL_SLV_CTRL);
        val |= 0x80U; //set dll_rxds_en
        dw_write(flash_type, DW_SPI_DLL_SLV_CTRL, val);

        val = dw_read(flash_type, DW_SPI_DLL_MST_CTRL);
        val |= 0x4U; //set dll_rst
        dw_write(flash_type, DW_SPI_DLL_MST_CTRL, val);

        val = dw_read(flash_type, DW_SPI_DLL_SLV_CTRL);
        val &= ~RXDQS_SAMPLE_DLY_MAX; //clear dll_rxds_delay
        val |= flash_rxds_sample_delay; //set dll_rxds_delay = 30
        dw_write(flash_type, DW_SPI_DLL_SLV_CTRL, val);

        val = dw_read(flash_type, DW_SPI_DLL_SLV_CTRL);
        val |= 0x100U; //set dll_rxds_resync
        dw_write(flash_type, DW_SPI_DLL_SLV_CTRL, val);
    }
    dll_set_flag = 1U;
}

static int dw_spi_xfer(uint32 flash_type, unsigned int bitlen, const void *dout, void *din,
                unsigned int flags, const struct spi_mem_op *op)
{
    struct dw_spi_priv ax_priv;
    const uint8 *tx = dout;
    uint8 *rx = din;
    int ret = 0;
    uint32 cr0 = 0, spicr0 = 0;
    // uint32 txftlr = 0, rxftlr = 0;
    uint32 status, txEmpty, busy;
    int timeout = RX_TIMEOUT;

    dw_spi_dwc_init(&ax_priv);

    /* spi core configured to do 8 bit transfers */
    if (bitlen % 8U != 0U) {
        return -1;
    }
    ax_priv.len = bitlen >> 3U;

//  if (flags & SPI_XFER_OPCODE) {
//      switch (op->cmd.buswidth) {
//      case 8:
// #ifdef INST_ADDR_LEN_16BIT
//          ax_priv.len -= op->dummy.nbytes;
// #endif
//          break;
//      default:
//          break;
//      }
//  }

    if (tx != NULL_PTR) {
        ax_priv.tmode = SPI_TMOD_TO;
        ax_priv.tx = tx;
        ax_priv.tx_end = (const uint8 *)ax_priv.tx + ax_priv.len;
        ax_priv.rx_end = ax_priv.rx = NULL_PTR;
    } else if (rx != NULL_PTR) {
        ax_priv.tmode = SPI_TMOD_RO;
        ax_priv.rx = rx;
        ax_priv.rx_end = (uint8 *)ax_priv.rx + ax_priv.len;
        ax_priv.tx_end = ax_priv.tx = NULL_PTR;
    }

    dw_spi_priv_init(&ax_priv, op, flags);

    cr0 = dw_spi_dwc_update_cr0(&ax_priv);
    spicr0 = dw_spi_dwc_update_spicr0(&ax_priv);

    /* Start the transaction if necessary. */
    if ((flags & SPI_XFER_BEGIN) != 0U)
        external_cs_manage(flash_type, 0U);

    /* Disable controller before writing control registers */
    spi_enable_chip(flash_type, 0U);
    /* Reprogram cr0 only if changed */
    if (dw_read(flash_type, DW_SPI_CTRL0) != cr0)
        dw_write(flash_type, DW_SPI_CTRL0, cr0);

    if ((ax_priv.rxds_en == 1U) && (flash_rxds_revert_en == 1U) && (ax_priv.tmode == SPI_TMOD_RO)) { //fix: send 2 dummy cycles in Rx_only mode when dqs is reverted (w35n)
        spicr0 &= ~0x3CU;
        spicr0 |= SPI_ADDR_L_16_BITS << SPI_ADDR_L_OFFSET;

        spicr0 &= ~0xF800U;
        spicr0 |= (uint32)1U << SPI_CTRLR0_WAIT_CYCLE_OFFSET;
        //printf("rxds revert, spicr0 = 0x%x\n", spicr0);
    }

    if (dw_read(flash_type, DW_SPI_SPI_CTRL0) != spicr0)
        dw_write(flash_type, DW_SPI_SPI_CTRL0, spicr0);

    if (ax_priv.frf == SPI_OCTAL_MODE)
        dw_write(flash_type, DW_SPI_DDR_DRIVE_EDGE, 2U);

    dw_write(flash_type, DW_SPI_TXFLTR, ax_priv.txftlr);
    dw_write(flash_type, DW_SPI_RXFLTR, ax_priv.rxftlr);
    dw_write(flash_type, DW_SPI_EXT_CTRL, ax_priv.ext_ctrl);

    if(dll_set_flag == 0U) {
        if ((ax_priv.frf == SPI_OCTAL_MODE) && (ax_priv.rxds_en != 0U)) {
            ospi_dll_config(flash_type);
        }
    }
    dw_write(flash_type, DW_SPI_SER, (uint32)1U << 0U);

    // printf("--------------------------------------\r\n");
    // printf("cr0 = 0x%x, spicr0 = 0x%x, ndf = %d\r\n",
    //       dw_read(flash_type, DW_SPI_CTRL0), dw_read(flash_type, DW_SPI_SPI_CTRL0), ax_priv.ndf);

    if (rx != NULL_PTR)
        dw_write(flash_type, DW_SPI_CTRL1, ax_priv.ndf);

#if (STD_ON == FLS_QSPI_DMA_USED)
    if ((ax_priv.ndf + 1U) >= (ax_priv.fifo_len / 2U)) {
        ax_priv.s32DmaRxCh = -1;
        ax_priv.s32DmaTxCh = -1;
        ret = dw_spi_dma_transfer(flash_type, &ax_priv);
        if (ret != 0) {
            Qspi_Print("dma transfer failed\n");
            return ret;
        }
        do {
            timeout --;
            Mcal_DelayUs(1U);
        } while ((ax_priv.complete == 0U) && (timeout > 0));
        timeout = RX_TIMEOUT;
        if(ax_priv.complete == 0U)
            Qspi_Print("dma transfer timeout!\n");
        // dw_write(flash_type, DW_SPI_DMACR, 0);
    } else
#endif
    {
        dw_write(flash_type, DW_SPI_DMACR, 0U);
        spi_enable_chip(flash_type, 1U);
        ret = poll_transfer(flash_type, &ax_priv, op);
    }

    /* Wait for current transmit operation to complete. */
    do {
        status = dw_read(flash_type, DW_SPI_SR);
        txEmpty = status & SR_TF_EMPT;
        busy = status & SR_BUSY;
        timeout --;
    } while (((txEmpty == 0U) || (busy != 0U)) && (timeout > 0));

    if (timeout <= 0)
        ret = -1;

    /* Stop the transaction if necessary */
    if ((flags & SPI_XFER_END) != 0U)
        external_cs_manage(flash_type, 1U);

    return ret;
}

int spi_mem_adjust_op_size(struct spi_mem_op *op)
{
    if (op->data.dir == SPI_MEM_DATA_IN) {
        op->data.nbytes = op->data.nbytes <= MAX_READ_SIZE ? op->data.nbytes : MAX_READ_SIZE;
    } else {
        op->data.nbytes = op->data.nbytes <= MAX_WRITE_SIZE ? op->data.nbytes : MAX_WRITE_SIZE;
    }

    if (op->data.nbytes == 0U)
        return -1;

    return 0;
}

int spi_mem_exec_op(uint32 flash_type, const struct spi_mem_op *op)
{
    uint8 op_buf[64] = {0};
    unsigned int pos = 0;
    const uint8 *tx_buf = NULL_PTR;
    uint8 *rx_buf = NULL_PTR;
    uint8 op_len;
    uint32 flag;
    int ret;
    uint8 i;

#if 0
    printf("spi op: %d%s-%d%s-%d%s ", op->cmd.buswidth, op->cmd.dtr ? "D":"S",
        op->addr.buswidth, op->addr.dtr ? "D":"S",
        op->data.buswidth, op->data.dtr ? "D":"S",
        op->cmd.opcode);
    printf("cmd: %d-0x%x addr: %d-0x%x dummy:%d data %s(%d): ",
        op->cmd.nbytes, op->cmd.opcode,
        op->addr.nbytes, op->addr.val,
        op->dummy.nbytes,
        op->data.dir == 0 ? "no":op->data.dir == 1 ? "in":"out" ,
        op->data.nbytes);
    for (i = 0; i < op->data.nbytes && op->data.dir == SPI_MEM_DATA_OUT; i++) {
        printf("%x ", ((uint8 *)op->data.buf.out)[i]);
    }
    printf("\r\n");
#endif

    if (op->data.nbytes != 0U) {
        if (op->data.dir == SPI_MEM_DATA_IN)
            rx_buf = op->data.buf.in;
        else
            tx_buf = op->data.buf.out;
    }

    op_len = op->cmd.nbytes + op->addr.nbytes + op->dummy.nbytes;

    if (op->cmd.nbytes != 0U) {
        for (i = 0U; i < op->cmd.nbytes; i++)
            op_buf[pos + i] = (uint8)(op->cmd.opcode >> //PRQA S 2986
                (8U * (op->cmd.nbytes - i - 1U))); //PRQA S 2986
        pos += op->cmd.nbytes; //PRQA S 2986
    }

    if (op->addr.nbytes != 0U) {
        for (i = 0U; i < op->addr.nbytes; i++)
            op_buf[pos + i] = (uint8)(op->addr.val >>
                (8U * (op->addr.nbytes - i - 1U)));
        pos += op->addr.nbytes;
    }

    if (op->dummy.nbytes != 0U) {
        for (i = 0U; i < op->dummy.nbytes; i++)
            op_buf[pos + i] = 0xff;
        if(op->data.buswidth == 8U && op->data.dtr == 1U && flash_rxds_revert_en == 1U)
            op_len -= 2U*2U; //fix: move 2 dummy cycles to Rx_only mode when dqs is reverted (w35n)
    }

    /* 1st transfer: opcode + address + dummy cycles */
    flag = SPI_XFER_BEGIN | SPI_XFER_OPCODE;
    /* Make sure to set END bit if no tx or rx data follow */
    if ((tx_buf == NULL_PTR) && (rx_buf == NULL_PTR))
        flag |= SPI_XFER_END;

    ret = dw_spi_xfer(flash_type, (uint32)op_len * 8U, op_buf, NULL_PTR, flag, op);
    if (ret != 0)
        return ret;

    /* 2nd transfer: rx or tx data path */
    flag = SPI_XFER_END | SPI_XFER_DATA;
    if ((tx_buf != NULL_PTR) || (rx_buf != NULL_PTR)) {
        ret = dw_spi_xfer(flash_type, op->data.nbytes * 8U, tx_buf, rx_buf, flag, op);
        if (ret != 0)
            return ret;
    }

    return 0;
}

static void main_ospi_clk_h_ssi_sel(uint8 sel)
{
    uint8 val = ((sel > CLK_FLASH_OSPI_SEL_PLL_800M) ? CLK_FLASH_OSPI_SEL_PLL_24M : sel);
    if (val == ((readl(FLASH_SYS_CK_RST_BASE) & CLK_FLASH_OSPI_SEL_MASK) >> CLK_FLASH_OSPI_SEL_OFFSET))
        return;
    // clk_h_ssi_eb clr
    writel(BIT(0), FLASH_SYS_CK_RST_M_EB_CLR);
    Mcal_DelayUs(1);
    writel(CLK_FLASH_OSPI_SEL_MASK, FLASH_SYS_CK_RST_MUX0_CLR);
    writel(((uint32)val << CLK_FLASH_OSPI_SEL_OFFSET), FLASH_SYS_CK_RST_MUX0_SET);
    // clk_h_ssi_eb set
    writel(BIT(0), FLASH_SYS_CK_RST_M_EB_SET);
}


 static void safety_qspi_clk_h_ssi_sel(uint8 sel)
 {
    uint8 val = ((sel > CLK_SAFE_QSPI_SEL_PLL_400M) ? CLK_SAFE_QSPI_SEL_PLL_24M : sel);

    if (val == ((readl(WRAP_CK_RST_CLK_MUX_0_ADDR32()) & CLK_SAFE_QSPI_SEL_MASK) >> CLK_SAFE_QSPI_SEL_OFFSET))
        return;
    // clk_h_ssi_eb clr
    writel(BIT(0), WRAP_CK_RST_CLK_M_EB_0_CLR_ADDR32());
    Mcal_DelayUs(1);
    writel(CLK_SAFE_QSPI_SEL_MASK, WRAP_CK_RST_CLK_MUX_0_CLR_ADDR32());
    writel(((uint32)val << CLK_SAFE_QSPI_SEL_OFFSET), WRAP_CK_RST_CLK_MUX_0_SET_ADDR32());
    // clk_h_ssi_eb set
    writel(BIT(0), WRAP_CK_RST_CLK_M_EB_0_SET_ADDR32());
 }

static void clk_h_ssi_sel_pll_24m(uint32 flash_type)
{
    if (is_main_flash(flash_type) == (boolean)TRUE) {
        main_ospi_clk_h_ssi_sel(CLK_FLASH_OSPI_SEL_PLL_24M);
    } else if (is_safety_flash(flash_type) == (boolean)TRUE) {
        safety_qspi_clk_h_ssi_sel(CLK_SAFE_QSPI_SEL_PLL_24M);
    }
}

static void clk_h_ssi_sel_pll(uint32 flash_type, uint8 sel)
{
    if (is_main_flash(flash_type)  == (boolean)TRUE) {
        main_ospi_clk_h_ssi_sel(sel);
    } else if (is_safety_flash(flash_type) == (boolean)TRUE) {
        safety_qspi_clk_h_ssi_sel(sel);
    }
}

void spi_delay_init(uint32 flash_delay_setting)
{
    /*
     * [7:0]: Receive Data (rxd) Sample Delay
     * [8:8]: Receive Data (rxd) Sampling Edge
     * [15:9]: Reserved
     * [23:16]: TXD Drive edge register which decided the driving edge of transmit data
     * [31:17]: Reserved
     */
    ssi_rx_sample_delay = flash_delay_setting & 0xffU;
    if ((flash_delay_setting & BIT(8)) != 0U)
        ssi_rx_sample_delay |= BIT(16);
    ssi_ddr_drive_edge = (flash_delay_setting >> 16U) & 0xffU;
}

static uint32 main_clk_set_pll_div(uint32 flash_type, uint8 clksrc, uint32 clk)
{
    uint32 clk_div;

    switch(clksrc) {
        case CLK_FLASH_OSPI_SEL_PLL_24M:
            clk_h_ssi_sel_pll_24m(flash_type);
            clk_div = SPI_MAX_BUS_CLK / clk;
            clk_div = (clk_div + 1U) & 0xfffeU;
            flash_current_srcfreq = SPI_MAX_BUS_CLK;
            break;
        case CLK_FLASH_OSPI_SEL_PLL_400M:
            clk_h_ssi_sel_pll(flash_type, CLK_FLASH_OSPI_SEL_PLL_400M);
            clk_div = SPI_PLL_400M_MAX_BUS_CLK / clk;
            clk_div = (clk_div + 1U) & 0xfffeU;
            flash_current_srcfreq = SPI_PLL_400M_MAX_BUS_CLK;
            break;
        case CLK_FLASH_OSPI_SEL_PLL_600M:
            clk_h_ssi_sel_pll(flash_type, CLK_FLASH_OSPI_SEL_PLL_600M);
            clk_div = SPI_PLL_600M_MAX_BUS_CLK / clk;
            clk_div = (clk_div + 1U) & 0xfffeU;
            flash_current_srcfreq = SPI_PLL_600M_MAX_BUS_CLK;
            break;
        case CLK_FLASH_OSPI_SEL_PLL_800M:
            clk_h_ssi_sel_pll(flash_type, CLK_FLASH_OSPI_SEL_PLL_800M);
            clk_div = SPI_PLL_800M_MAX_BUS_CLK / clk;
            clk_div = (clk_div + 1U) & 0xfffeU;
            flash_current_srcfreq = SPI_PLL_800M_MAX_BUS_CLK;
            break;
        default:
            clk_div = 0; //never go to here
            break;
    }
    return clk_div;
}

/* Reset the controller, disable all interrupts, set baudrate */
void spi_hw_init(Ospi_Object* OspiObj)
{
#if (TEST_PLATFORM != PLATFORM_HAPS)
    uint32 clk_div;
#endif

    if (is_main_flash(OspiObj->flash_type) != (boolean)TRUE) {
#if (TEST_PLATFORM != PLATFORM_HAPS)
        clk_div = QSPI_CLK_SEL_HZ / OspiObj->Ospi_clk;
        clk_div = (clk_div + 1U) & 0xfffeU;
#endif
    } else {
#if (TEST_PLATFORM != PLATFORM_HAPS)
        clk_div = main_clk_set_pll_div(OspiObj->flash_type, OspiObj->mainOspiClkSrc, OspiObj->Ospi_clk);
#else
        (void)main_clk_set_pll_div(OspiObj->flash_type, OspiObj->mainOspiClkSrc, OspiObj->Ospi_clk);
#endif
    }
    flash_rxds_sample_delay = OspiObj->rxds_sample_delay;
    flash_rxds_en = OspiObj->rxds_en;
    flash_rxds_revert_en = OspiObj->rxds_revert_en;
    flash_current_freq = OspiObj->Ospi_clk;
    flash_cs_gpio_group_addr = AXERA_GPIO_1_BASEADDR + ((uint32)OspiObj->csGpioGroup - 1U) * 0x1000U;
    flash_cs_gpio_pin = (uint32)OspiObj->csGpioOffset;
    spi_pin_config(OspiObj->flash_type);

    spi_enable_chip(OspiObj->flash_type, 0U);
    dw_write(OspiObj->flash_type, DW_SPI_IMR, 0U);
#if (TEST_PLATFORM == PLATFORM_HAPS)
    dw_write(OspiObj->flash_type, DW_SPI_BAUDR, 0x8U);
#else
    dw_write(OspiObj->flash_type, DW_SPI_BAUDR, clk_div);
#endif
    ssi_version = dw_read(OspiObj->flash_type, DW_SPI_VERSION);
    if (SPI_VERSION_103A == ssi_version || SPI_VERSION_200A == ssi_version) {
        dw_write(OspiObj->flash_type, DW_SPI_SPI_CTRL0, 0);
        if ((ssi_rx_sample_delay != 0U) && (0U == (ssi_rx_sample_delay & 0xfffeff00U)))
            dw_write(OspiObj->flash_type, DW_SPI_RX_SAMPLE_DELAY, ssi_rx_sample_delay);
        else
            // dw_write(OspiObj->flash_type, DW_SPI_RX_SAMPLE_DELAY, clk_div / 2 - 1);
            dw_write(OspiObj->flash_type, DW_SPI_RX_SAMPLE_DELAY, 0U);

        dw_write(OspiObj->flash_type, DW_SPI_DDR_DRIVE_EDGE, clk_div / 4U);
    }
    //printf("clk_div = %d, ssi_rx_sample_delay = 0x%x\r\n", clk_div, ssi_rx_sample_delay);
    spi_enable_chip(OspiObj->flash_type, 1U);
}

void spi_hw_updatecfg(Ospi_Object* OspiObj)
{
    flash_tx_opcode_byteorder_convert = OspiObj->cmdConvert;
    flash_data_byteorder_convert = OspiObj->dataConvert;
}

void spi_hw_deinit(void)
{
    ssi_rx_sample_delay = 0U;
    ssi_ddr_drive_edge = 0U;
    flash_cs_gpio_group_addr = 0U;
    flash_cs_gpio_pin = 0U;
    flash_current_freq = 0U;
    flash_current_srcfreq = 0U;
    flash_tx_opcode_byteorder_convert = 0U;
    flash_data_byteorder_convert = 0U;
    flash_rxds_sample_delay = 0U;
    flash_rxds_en = 0U;
    flash_rxds_revert_en = 0U;
    dll_set_flag = 0U;
}


#define FLS_STOP_SEC_CODE
#include "Fls_MemMap.h"
#endif /* #ifndef FLS_EMMCFLASH_DRIVER */