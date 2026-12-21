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
#ifndef __SPI_NOR_H__
#define __SPI_NOR_H__
#include "Spi_Mem.h"
#include "Fls_Lld.h"

/**
 * Standard SPI NOR flash operations
 */
#define SPINOR_READ_REG_OP(opcode, len, val)            \
            SPI_MEM_OP(SPI_MEM_OP_CMD((opcode), 1),     \
            SPI_MEM_OP_NO_ADDR,                         \
            SPI_MEM_OP_NO_DUMMY,                        \
            SPI_MEM_OP_DATA_IN((len), (val), 1))

#define SPINOR_WRITE_REG_OP(opcode, len, buf)           \
            SPI_MEM_OP(SPI_MEM_OP_CMD((opcode), 1),     \
            SPI_MEM_OP_NO_ADDR,                         \
            SPI_MEM_OP_NO_DUMMY,                        \
            SPI_MEM_OP_DATA_OUT((len), (buf), 1))

// ID7-ID0
#define SPINOR_READID_OP(buf, len)                      \
            SPI_MEM_OP(SPI_MEM_OP_CMD(0x90, 1),         \
            SPI_MEM_OP_ADDR(3, 0x00, 1),                \
            SPI_MEM_OP_NO_DUMMY,                        \
            SPI_MEM_OP_DATA_IN((len), (buf), 1))

// ID15-ID0
#define SPINOR_RDID_OP(buf, len)                        \
            SPI_MEM_OP(SPI_MEM_OP_CMD(0x9f, 1),         \
            SPI_MEM_OP_NO_ADDR,             \
            SPI_MEM_OP_NO_DUMMY,                        \
            SPI_MEM_OP_DATA_IN((len), (buf), 1))

#define SPINOR_BLK_ERASE_OP(addr)                       \
            SPI_MEM_OP(SPI_MEM_OP_CMD(0x20, 1),         \
            SPI_MEM_OP_ADDR(3, (addr), 1),              \
            SPI_MEM_OP_NO_DUMMY,                        \
            SPI_MEM_OP_NO_DATA)

#define SPINOR_BLK_ERASE_OP_EX(cmd, addr)               \
            SPI_MEM_OP(SPI_MEM_OP_CMD(cmd, 1),          \
            SPI_MEM_OP_ADDR(3, (addr), 1),              \
            SPI_MEM_OP_NO_DUMMY,                        \
            SPI_MEM_OP_NO_DATA)

#define SPINOR_READ_DATA_OP(addr, buf, len)     \
            SPI_MEM_OP(SPI_MEM_OP_CMD(0x03, 1), \
            SPI_MEM_OP_ADDR(3, addr, 1),                \
            SPI_MEM_OP_DUMMY(0, 1),     \
            SPI_MEM_OP_DATA_IN((len), (buf), 1))

#define SPINOR_READ_DATA_OP_X4(addr, buf, len)      \
            SPI_MEM_OP(SPI_MEM_OP_CMD(0x6b, 1), \
            SPI_MEM_OP_ADDR(3, (addr), 1),              \
            SPI_MEM_OP_DUMMY(1, 1),     \
            SPI_MEM_OP_DATA_IN((len), (buf), 4))

#define SPINOR_PROG_LOAD(addr, buf, len)            \
            SPI_MEM_OP(SPI_MEM_OP_CMD(0x02, 1), \
            SPI_MEM_OP_ADDR(3, (addr), 1),              \
            SPI_MEM_OP_NO_DUMMY,                        \
            SPI_MEM_OP_DATA_OUT((len), (buf), 1))

#define SPINOR_PROG_LOAD_X4(addr, buf, len)         \
            SPI_MEM_OP(SPI_MEM_OP_CMD(0x32, 1), \
            SPI_MEM_OP_ADDR(3, (addr), 1),              \
            SPI_MEM_OP_NO_DUMMY,                        \
            SPI_MEM_OP_DATA_OUT((len), (buf), 4))

#define SPINOR_READ_REG_OP_OCTAL_DTR(opcode, len, val)          \
            SPI_MEM_OP(SPI_MEM_OP_EXT_CMD(2, (opcode), 8, SPI_MEM_OP_DTR),      \
            SPI_MEM_OP_NO_ADDR,                         \
            SPI_MEM_OP_NO_DUMMY,                        \
            SPI_MEM_OP_EXT_DATA_IN((len), (val), 8, SPI_MEM_OP_DTR))

#define SPINOR_WRITE_REG_OP_OCTAL_DTR(opcode, len, buf)         \
            SPI_MEM_OP(SPI_MEM_OP_EXT_CMD(2, (opcode), 8, SPI_MEM_OP_DTR),      \
            SPI_MEM_OP_NO_ADDR,                         \
            SPI_MEM_OP_NO_DUMMY,                        \
            SPI_MEM_OP_EXT_DATA_OUT((len), (buf), 8, SPI_MEM_OP_DTR))

#define SPINOR_BLK_ERASE_OP_OCTAL_DTR(addr)                     \
            SPI_MEM_OP(SPI_MEM_OP_EXT_CMD(2, 0x21de, 8, SPI_MEM_OP_DTR),        \
            SPI_MEM_OP_EXT_ADDR(4, (addr), 8, SPI_MEM_OP_DTR),              \
            SPI_MEM_OP_NO_DUMMY,                \
            SPI_MEM_OP_NO_DATA)

#define SPINOR_READ_DATA_OP_OCTAL_DTR(addr, buf, len)       \
            SPI_MEM_OP(SPI_MEM_OP_EXT_CMD(2, 0xee11, 8, SPI_MEM_OP_DTR),        \
            SPI_MEM_OP_EXT_ADDR(4, (addr), 8, SPI_MEM_OP_DTR),              \
            SPI_MEM_OP_EXT_DUMMY(40, 8, SPI_MEM_OP_DTR),        \
            SPI_MEM_OP_EXT_DATA_IN((len), (buf), 8, SPI_MEM_OP_DTR))

#define SPINOR_PROG_LOAD_OCTAL_DTR(addr, buf, len)          \
            SPI_MEM_OP(SPI_MEM_OP_EXT_CMD(2, 0x02fd, 8, SPI_MEM_OP_DTR),        \
            SPI_MEM_OP_EXT_ADDR(4, (addr), 8, SPI_MEM_OP_DTR),              \
            SPI_MEM_OP_NO_DUMMY,                        \
            SPI_MEM_OP_EXT_DATA_OUT((len), (buf), 8, SPI_MEM_OP_DTR))

/* Flash opcodes. */
#define SPINOR_OP_RSTEN         0x66U   /* Reset enable */
#define SPINOR_OP_RESET         0x99U   /* Reset device */
#define SPINOR_OP_WREN          0x06U   /* Write enable */
#define SPINOR_OP_VOLATILE_WRITE    0x50U   /* Write Enable for Volatile Status Register */
#define SPINOR_OP_WRDI          0x04U   /* Write disable */
#define SPINOR_OP_RDSR          0x05U   /* Read status register */
#define SPINOR_OP_WRSR          0x01U   /* Write status register 1 byte */

#define SPINOR_OP_READ          0x03U   /* Read data bytes (low frequency) */
#define SPINOR_OP_READ_FAST     0x0bU   /* Read data bytes (high frequency) */
#define SPINOR_OP_READ_QUAD     0x6bU   /* Read data bytes (Quad Output SPI) */
#define SPINOR_OP_PP            0x02U   /* Page program (up to 256 bytes) */
#define SPINOR_OP_PP_QUAD       0x32U   /* Quad Input page program */

#define SPINOR_OP_BE_4K         0x20U   /* Erase 4KiB block */
#define SPINOR_OP_BE_32K        0x52U   /* Erase 32KiB block */
#define SPINOR_OP_BE_64K        0xd8U   /* Erase 64KiB block */
#define SPINOR_OP_CHIP_ERASE    0xc7U   /* Erase whole flash chip */
#define SPINOR_OP_RDID          0x9fU   /* Read JEDEC ID */

/* Status Register1 bits. */
#define SR_WIP                  BIT(0)  /* Write in progress */
#define SR_WEL                  BIT(1)  /* Write enable latch */
#define SR_BP0                  BIT(2)  /* Block protect 0 */
#define SR_BP1                  BIT(3)  /* Block protect 1 */
#define SR_BP2                  BIT(4)  /* Block protect 2 */
#define SR_TB                   BIT(5)  /* Top/Bottom protect */
#define SR_SRWD                 BIT(7)  /* SR write protect */

/* Used for Macronix and Winbond flashes. */
#define SPINOR_OP_EN4B          0xb7U       /* Enter 4-byte mode */
#define SPINOR_OP_EX4B          0xe9U       /* Exit 4-byte mode */
#define SPINOR_OP_RD_CR2        0x71U       /* Read configuration register 2 */
#define SPINOR_OP_WR_CR2        0x72U       /* Write configuration register 2 */
#define SPINOR_OP_MXIC_DTR_RD       0xeeU       /* Fast Read opcode in DTR mode */
#define SPINOR_REG_MXIC_CR2_MODE    0x00000000U /* For setting octal DTR mode */
#define SPINOR_REG_MXIC_OPI_DTR_EN  0x2U        /* Enable Octal DTR */
#define SPINOR_REG_MXIC_CR2_DC      0x00000300U /* For setting dummy cycles */
#define SPINOR_REG_MXIC_DC_20       0x0U        /* Setting dummy cycles to 20 */
#define MXIC_MAX_DC         20U     /* Maximum value of dummy cycles */

#define SPINOR_PAGE_SIZE        256U
#define SPINOR_ERASE_SIZE       4096U

#define SPINOR_DEFAULT_CLK      (6000000U)
#define SPINOR_25M_CLK          (25000000U)
#define SPINOR_50M_CLK          (50000000U)

#define SPINOR_DEBUG_ENABLE         0

#define NOR_ERASED_DATA              (0xFFU)

#define NOR_PAGE_PROG_TIMEOUT        (400U)
#define NOR_SECTOR_ERASE_TIMEOUT     (600U * 1000U)
#define NOR_WRR_WRITE_TIMEOUT        (600U * 1000U)

/*
 * QE bit may stay in different status register per different vendors
 * so we set the QE status register address in img header(nand_nor_cfg),
 * and only allow to configure quad mode after parsed img header.
 */
#if 0
/* Status Register2 bits. */
#define SPINOR_OP_RDSR2         0x35    /* Read status register 2 */
#define SPINOR_OP_WRSR2         0x31    /* Write status register 2 */
#define SR2_QUAD_EN             BIT(1)
#endif

struct spinor_device {
    uint32 flash_type;
    uint8 id[SPINOR_MAX_ID_LEN];
    uint32 erasesize;
    uint16 blocknum;
    uint16 pagesize;
};

struct flash_info {
    const char  *name;
    /*
     * This array stores the ID bytes.
     * The first three bytes are the JEDIC ID.
     * JEDEC ID zero means "no ID" (mostly older chips).
     */
    uint8       id[SPINOR_MAX_ID_LEN];
    uint8       id_len;
    /* The size listed here is what works with SPINOR_OP_SE, which isn't
     * necessarily called a "sector" by the vendor.
     */
    uint32      sector_size;
    uint16      n_sectors;
    uint16      page_size;
    uint16      addr_width;
    uint32      flags;
    enum spi_protocol protocol;
    /* flash fixup: fixup opcode, etc. */
    int (*fixup)(Ospi_FlsOps* nor_ops, Ospi_Object *ospiObj);
    /* flash init: dummyclk, addr mode, io/sdr/ddr mode config */
    int (*init)(Ospi_FlsOps* nor_ops, Ospi_Object *ospiObj);
};

#define FLS_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Fls_MemMap.h"

extern Ospi_FlsOps FlsOps;

#define FLS_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Fls_MemMap.h"

#define FLS_START_SEC_CODE
#include "Fls_MemMap.h"

int write_enable(uint32 flash_type);
int spinor_check_ready(uint32 flash_type);
int spinor_wait_till_ready(uint32 flash_type);
int spinor_read_data(uint32 flash_type, uint32 addr, uint32 len, uint8 *buf);
int spinor_write_data(uint32 flash_type, uint32 addr, uint32 len, const uint8 *buf);
int spinor_erase_sector(uint32 flash_type, uint32 addr);
int spinor_reset(uint32 flash_type);
int spinor_quad_enable(uint32 flash_type, uint8 enable);
int spi_nor_init(Ospi_FlsOps* nor_ops, Ospi_Object *ospiObj);
int spi_nor_deinit(Ospi_FlsOps* nor_ops);

#define FLS_STOP_SEC_CODE
#include "Fls_MemMap.h"

#endif // __SPI_NOR_H__
