/**
*   @file    Reg_eSys_DWSPI.h
*   @version 1.0.0
*
*   @brief   AUTOSAR SPI - Spi low level driver register defines.
*   @details The description of the registers of the SPI module.
*
*   @addtogroup SPI
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : SPI
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/


#ifndef SPI_DW_H__
#define SPI_DW_H__

#ifdef __cplusplus
extern "C"{
#endif

#include "Reg_eSys.h"
#include "StdRegMacros.h"

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define REG_ESYS_DWSPI_MODULE_ID                       83
#define REG_ESYS_DWSPI_VENDOR_ID                       212
#define REG_ESYS_DWSPI_AR_RELEASE_MAJOR_VERSION        4
#define REG_ESYS_DWSPI_AR_RELEASE_MINOR_VERSION        4
#define REG_ESYS_DWSPI_AR_RELEASE_REVISION_VERSION     0
#define REG_ESYS_DWSPI_SW_MAJOR_VERSION                1
#define REG_ESYS_DWSPI_SW_MINOR_VERSION                0
#define REG_ESYS_DWSPI_SW_PATCH_VERSION                7

/*==================================================================================================
*									  FILE VERSION CHECKS
==================================================================================================*/
/* Check if this header file and Reg_eSys.h are of the same vendor */
#if (REG_ESYS_DWSPI_VENDOR_ID != REG_ESYS_VENDOR_ID)
	#error "Reg_eSys_DWSPI.h and Reg_eSys.h have different vendor ids"
#endif

#if (( REG_ESYS_DWSPI_AR_RELEASE_MAJOR_VERSION    != REG_ESYS_AR_RELEASE_MAJOR_VERSION) || \
	 ( REG_ESYS_DWSPI_AR_RELEASE_MINOR_VERSION    != REG_ESYS_AR_RELEASE_MINOR_VERSION) || \
	 ( REG_ESYS_DWSPI_AR_RELEASE_REVISION_VERSION != REG_ESYS_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Reg_eSys_DWSPI.h and Reg_eSys.h are different"
#endif

/* Check if this header file and StdRegMacros.h are of the same vendor */
#if (REG_ESYS_DWSPI_VENDOR_ID != STDREGMACROS_VENDOR_ID)
	#error "Reg_eSys_DWSPI.h and StdRegMacros.h have different vendor ids"
#endif

#if (( REG_ESYS_DWSPI_AR_RELEASE_MAJOR_VERSION    != STDREGMACROS_AR_RELEASE_MAJOR_VERSION) || \
	 ( REG_ESYS_DWSPI_AR_RELEASE_MINOR_VERSION    != STDREGMACROS_AR_RELEASE_MINOR_VERSION) || \
	 ( REG_ESYS_DWSPI_AR_RELEASE_REVISION_VERSION != STDREGMACROS_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Reg_eSys_DWSPI.h and StdRegMacros.h are different"
#endif
/*==================================================================================================
*										   CONSTANTS
==================================================================================================*/
#define SPI_START_SEC_CONST_32
/*
* @violates @ref Reg_eSys_DWSPI_h_REF_2 Precautions shall be taken in order to prevent the contents of a header
* file being included twice.
*/
 #include "Spi_MemMap.h"


/* HWUnit base address mapping array */
extern const uint32 Spi_DWspi_au32BaseAddrs[6];

#define SPI_STOP_SEC_CONST_32
/*
* @violates @ref Reg_eSys_DWSPI_h_REF_2 Precautions shall be taken in order to prevent the contents of a header
* file being included twice.
*/
 #include "Spi_MemMap.h"
 /*==================================================================================================
*									   DEFINES AND MACROS
==================================================================================================*/
#define DWSPI_GET_BASE_ADDRESS_U32(offset) ((uint32)Spi_DWspi_au32BaseAddrs[(offset)])

/* Synopsys DW SSI IP-core virtual IDs */
#define DW_PSSI_ID			0
#define DW_HSSI_ID			1

#define BITS_PER_BYTE		8U
/* DW SPI controller capabilities */
#define DW_SPI_CAP_CS_OVERRIDE		BIT(0)
#define DW_SPI_CAP_DFS32			BIT(1)

/* Register offsets (Generic for both DWC APB SSI and DWC SSI IP-cores) */
#define DW_SPI_CTRLR0			0x00
#define DW_SPI_CTRLR1			0x04
#define DW_SPI_SSIENR			0x08
#define DW_SPI_MWCR				0x0c
#define DW_SPI_SER				0x10
#define DW_SPI_BAUDR			0x14
#define DW_SPI_TXFTLR			0x18
#define DW_SPI_RXFTLR			0x1c
#define DW_SPI_TXFLR			0x20
#define DW_SPI_RXFLR			0x24
#define DW_SPI_SR				0x28
#define DW_SPI_IMR				0x2c
#define DW_SPI_ISR				0x30
#define DW_SPI_RISR				0x34
#define DW_SPI_TXOICR			0x38
#define DW_SPI_RXOICR			0x3c
#define DW_SPI_RXUICR			0x40
#define DW_SPI_MSTICR			0x44
#define DW_SPI_ICR				0x48
#define DW_SPI_DMACR			0x4c
#define DW_SPI_DMATDLR			0x50
#define DW_SPI_DMARDLR			0x54
#define DW_SPI_IDR				0x58
#define DW_SPI_VERSION			0x5c
#define DW_SPI_DR				0x60
#define DW_SPI_RX_SAMPLE_DLY	0xf0
#define DW_SPI_CS_OVERRIDE		0xf4
#define DW_SPI_AXERA_CTL		0xfc

/* Bit fields in CTRLR0 (DWC APB SSI) */
#define DW_PSSI_CTRLR0_DFS_MASK			GENMASK(3, 0)
#define DW_PSSI_CTRLR0_DFS_OFFSET		0
#define DW_PSSI_CTRLR0_DFS32_MASK		GENMASK(20, 16)
#define DW_PSSI_CTRLR0_DFS32_OFFSET		16

#define DW_PSSI_CTRLR0_FRF_MASK			GENMASK(5, 4)
#define DW_SPI_CTRLR0_FRF_MOTO_SPI		0x0
#define DW_SPI_CTRLR0_FRF_TI_SSP		0x1
#define DW_SPI_CTRLR0_FRF_NS_MICROWIRE	0x2
#define DW_SPI_CTRLR0_FRF_RESV			0x3
#define DW_PSSI_CTRLR0_FRF_OFFSET		4

#define DW_PSSI_CTRLR0_MODE_MASK		GENMASK(7, 6)
#define DW_PSSI_CTRLR0_SCPHA			BIT(6)
#define DW_PSSI_CTRLR0_SCPOL			BIT(7)

#define DW_PSSI_CTRLR0_TMOD_MASK		GENMASK(9, 8)
#define DW_SPI_CTRLR0_TMOD_TR			0x0	/* xmit & recv */
#define DW_SPI_CTRLR0_TMOD_TO			0x1	/* xmit only */
#define DW_SPI_CTRLR0_TMOD_RO			0x2	/* recv only */
#define DW_SPI_CTRLR0_TMOD_EPROMREAD	0x3	/* eeprom read mode */
#define DW_PSSI_CTRLR0_TMOD_OFFSET		8

#define DW_PSSI_CTRLR0_SLV_OE			BIT(10)
#define DW_PSSI_CTRLR0_SRL				BIT(11)
#define DW_PSSI_CTRLR0_CFS				BIT(12)

/* Bit fields in CTRLR0 (DWC SSI with AHB interface) */
#define DW_HSSI_CTRLR0_DFS_MASK			GENMASK(4, 0)
#define DW_HSSI_CTRLR0_FRF_MASK			GENMASK(7, 6)
#define DW_HSSI_CTRLR0_SCPHA			BIT(8)
#define DW_HSSI_CTRLR0_SCPOL			BIT(9)
#define DW_HSSI_CTRLR0_TMOD_MASK		GENMASK(11, 10)
#define DW_HSSI_CTRLR0_SRL				BIT(13)
#define DW_HSSI_CTRLR0_MST				BIT(31)

/* Bit fields in CTRLR1 */
#define DW_SPI_NDF_MASK					GENMASK(15, 0)

/* Bit fields in SR, 7 bits */
#define DW_SPI_SR_MASK					GENMASK(6, 0)
#define DW_SPI_SR_BUSY					BIT(0)
#define DW_SPI_SR_TF_NOT_FULL			BIT(1)
#define DW_SPI_SR_TF_EMPT				BIT(2)
#define DW_SPI_SR_RF_NOT_EMPT			BIT(3)
#define DW_SPI_SR_RF_FULL				BIT(4)
#define DW_SPI_SR_TX_ERR				BIT(5)
#define DW_SPI_SR_DCOL					BIT(6)

/* Bit fields in ISR, IMR, RISR, 7 bits */
#define DW_SPI_INT_MASK					GENMASK(5, 0)
#define DW_SPI_INT_TXEI					BIT(0)
#define DW_SPI_INT_TXOI					BIT(1)
#define DW_SPI_INT_RXUI					BIT(2)
#define DW_SPI_INT_RXOI					BIT(3)
#define DW_SPI_INT_RXFI					BIT(4)
#define DW_SPI_INT_MSTI					BIT(5)

/* Bit fields in DMACR */
#define DW_SPI_DMACR_RDMAE				BIT(0)
#define DW_SPI_DMACR_TDMAE				BIT(1)

/* Mem/DMA operations helpers */
#define DW_SPI_WAIT_RETRIES				5
#define DW_SPI_BUF_SIZE \
	(sizeof_field(struct spi_mem_op, cmd.opcode) + \
	 sizeof_field(struct spi_mem_op, addr.val) + 256)
#define DW_SPI_GET_BYTE(_val, _idx) \
	((_val) >> (BITS_PER_BYTE * (_idx)) & 0xff)

/* Bit fields in AXERA_CTL */
#define DW_SPI_AXERA_CTL_LSB			(BIT(2) | BIT(3))
#define DW_SPI_AXERA_CTL_NONE_FLIP		0x00
/* 32bit high and low bytes flipped ABCD->DCBA*/
#define DW_SPI_AXERA_CTL_WORD_FLIP		0x0a
/* 16bit high and low bytes flipped ABCD->BADC */
#define DW_SPI_AXERA_CTL_HALFWORD_FLIP	0x05
#define DW_SPI_AXERA_CTL_FLIP_OFFSET	4

static inline uint32 dw_readl(Spi_DWspi_DeviceStateType *pDWspiDev, uint32 offset)
{
	return REG_READ32(pDWspiDev->u32DWspiBaseAddress + offset);
}

static inline void dw_writel(Spi_DWspi_DeviceStateType *pDWspiDev, uint32 offset, uint32 val)
{
	REG_WRITE32(pDWspiDev->u32DWspiBaseAddress + offset, val);
}

#if 0
static inline uint32 dw_read_io_reg(struct dw_spi *dws, uint32 offset)
{
	switch (dws->reg_io_width) {
	case 2:
		return readw_relaxed(dws->regs + offset);
	case 4:
	default:
		return readl_relaxed(dws->regs + offset);
	}
}

static inline void dw_write_io_reg(struct dw_spi *dws, uint32 offset, uint32 val)
{
	switch (dws->reg_io_width) {
	case 2:
		writew_relaxed(val, dws->regs + offset);
		break;
	case 4:
	default:
		writel_relaxed(val, dws->regs + offset);
		break;
	}
}
#endif

static inline void dw_spi_enable_chip(Spi_DWspi_DeviceStateType *pDWspiDev, uint8 enable)
{
	dw_writel(pDWspiDev, DW_SPI_SSIENR, (enable ? 1U : 0U)); //PRQA S 4559
}

static inline void dw_spi_set_clk(Spi_DWspi_DeviceStateType *pDWspiDev, uint16 clock_div)
{
	dw_writel(pDWspiDev, DW_SPI_BAUDR, clock_div);
}

/* Disable IRQ bits */
static inline void dw_spi_mask_intr(Spi_DWspi_DeviceStateType *pDWspiDev, uint32 mask)
{
	uint32 new_mask;

	new_mask = dw_readl(pDWspiDev, DW_SPI_IMR) & ~mask;
	dw_writel(pDWspiDev, DW_SPI_IMR, new_mask);
}

/* Enable IRQ bits */
static inline void dw_spi_umask_intr(Spi_DWspi_DeviceStateType *pDWspiDev, uint32 mask)
{
	uint32 new_mask;

	new_mask = dw_readl(pDWspiDev, DW_SPI_IMR) | mask;
	dw_writel(pDWspiDev, DW_SPI_IMR, new_mask);
}

/*
 * This disables the SPI controller, interrupts, clears the interrupts status
 * and CS, then re-enables the controller back. Transmit and receive FIFO
 * buffers are cleared when the device is disabled.
 */
static inline void dw_spi_reset_chip(Spi_DWspi_DeviceStateType *pDWspiDev)
{
	dw_spi_enable_chip(pDWspiDev, 0);
	dw_spi_mask_intr(pDWspiDev, 0xff);
	(void)dw_readl(pDWspiDev, DW_SPI_ICR);
	dw_writel(pDWspiDev, DW_SPI_SER, 0);
	dw_spi_enable_chip(pDWspiDev, 1);
}

static inline void dw_spi_shutdown_chip(Spi_DWspi_DeviceStateType *pDWspiDev)
{
	dw_spi_enable_chip(pDWspiDev, 0);
	dw_spi_set_clk(pDWspiDev, 0);
}

#ifdef __cplusplus
}
#endif

#endif /* SPI_DW_H__ */
