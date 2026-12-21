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
#ifndef __SPINAND_H
#define __SPINAND_H
#include "Spi_Mem.h"
#include "Fls_Lld.h"

#define BBT_BUF_LEN_MAX     (512U)

/**
 * Standard SPI NAND flash operations
 */
#define SPINAND_RESET_OP                        \
    SPI_MEM_OP(SPI_MEM_OP_CMD(0xff, 1),             \
           SPI_MEM_OP_NO_ADDR,                  \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_NO_DATA)

#define SPINAND_J_RESETEN_OP                  \
    SPI_MEM_OP(SPI_MEM_OP_CMD(0x66, 1),    \
           SPI_MEM_OP_NO_ADDR,                  \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_NO_DATA)

#define SPINAND_J_RESET_OP                   \
    SPI_MEM_OP(SPI_MEM_OP_CMD(0x99, 1),    \
           SPI_MEM_OP_NO_ADDR,                  \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_NO_DATA)

#define SPINAND_WR_EN_DIS_OP(enable)                    \
    SPI_MEM_OP(SPI_MEM_OP_CMD((enable) ? 0x06 : 0x04, 1),       \
           SPI_MEM_OP_NO_ADDR,                  \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_NO_DATA)

#define SPINAND_READID_OP(ndummy, buf, len)             \
    SPI_MEM_OP(SPI_MEM_OP_CMD(0x9f, 1),             \
           SPI_MEM_OP_NO_ADDR,                  \
           SPI_MEM_OP_DUMMY((ndummy), 1),               \
           SPI_MEM_OP_DATA_IN((len), (buf), 1))

#define SPINAND_SET_FEATURE_OP(reg, valptr)             \
    SPI_MEM_OP(SPI_MEM_OP_CMD(0x1f, 1),             \
           SPI_MEM_OP_ADDR(1, (reg), 1),                \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_DATA_OUT(1, (valptr), 1))

#define SPINAND_GET_FEATURE_OP(reg, valptr)             \
    SPI_MEM_OP(SPI_MEM_OP_CMD(0x0f, 1),             \
           SPI_MEM_OP_ADDR(1, (reg), 1),                \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_DATA_IN(1, (valptr), 1))

#define SPINAND_BLK_ERASE_OP(addr)                  \
    SPI_MEM_OP(SPI_MEM_OP_CMD(0xd8, 1),             \
           SPI_MEM_OP_ADDR(3, (addr), 1),               \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_NO_DATA)

#define SPINAND_PAGE_READ_OP(addr)                  \
    SPI_MEM_OP(SPI_MEM_OP_CMD(0x13, 1),             \
           SPI_MEM_OP_ADDR(3, (addr), 1),               \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_NO_DATA)

#define SPINAND_PAGE_READ_FROM_CACHE_OP(addr, ndummy, buf, len) \
    SPI_MEM_OP(SPI_MEM_OP_CMD(0x03, 1),     \
           SPI_MEM_OP_ADDR(2, (addr), 1),               \
           SPI_MEM_OP_DUMMY((ndummy), 1),               \
           SPI_MEM_OP_DATA_IN((len), (buf), 1))

#define SPINAND_PAGE_READ_FROM_CACHE_X4_OP(addr, ndummy, buf, len)  \
    SPI_MEM_OP(SPI_MEM_OP_CMD(0x6b, 1),     \
           SPI_MEM_OP_ADDR(2, (addr), 1),               \
           SPI_MEM_OP_DUMMY((ndummy), 1),               \
           SPI_MEM_OP_DATA_IN((len), (buf), 4))

#define SPINAND_PROG_EXEC_OP(addr)                  \
    SPI_MEM_OP(SPI_MEM_OP_CMD(0x10, 1),             \
           SPI_MEM_OP_ADDR(3, (addr), 1),               \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_NO_DATA)

#define SPINAND_PROG_LOAD(addr, buf, len)           \
    SPI_MEM_OP(SPI_MEM_OP_CMD(0x84, 1),     \
           SPI_MEM_OP_ADDR(2, (addr), 1),               \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_DATA_OUT((len), (buf), 1))

#define SPINAND_PROG_LOAD_X4(addr, buf, len)            \
    SPI_MEM_OP(SPI_MEM_OP_CMD(0x34, 1),     \
           SPI_MEM_OP_ADDR(2, (addr), 1),               \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_DATA_OUT((len), (buf), 4))

#define SPINAND_RESET_OP_OCTAL_DTR                  \
    SPI_MEM_OP(SPI_MEM_OP_EXT_CMD(2, 0xffff, 8, SPI_MEM_OP_DTR),    \
           SPI_MEM_OP_NO_ADDR,                  \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_NO_DATA)

#define SPINAND_J_RESETEN_OP_OCTAL_DTR                  \
    SPI_MEM_OP(SPI_MEM_OP_EXT_CMD(2, 0x6666, 8, SPI_MEM_OP_DTR),    \
           SPI_MEM_OP_NO_ADDR,                  \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_NO_DATA)

#define SPINAND_J_RESET_OP_OCTAL_DTR                    \
    SPI_MEM_OP(SPI_MEM_OP_EXT_CMD(2, 0x9999, 8, SPI_MEM_OP_DTR),    \
           SPI_MEM_OP_NO_ADDR,                  \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_NO_DATA)

#define SPINAND_WR_EN_DIS_OP_OCTAL_DTR(enable)              \
    SPI_MEM_OP(SPI_MEM_OP_EXT_CMD(2, (enable) ? 0x0606 : 0x0404, 8, \
                      SPI_MEM_OP_DTR),          \
           SPI_MEM_OP_NO_ADDR,                  \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_NO_DATA)

#define SPINAND_SET_FEATURE_OP_OCTAL_DTR(reg, valptr)           \
    SPI_MEM_OP(SPI_MEM_OP_EXT_CMD(2, 0x1f1f, 8, SPI_MEM_OP_DTR),    \
           SPI_MEM_OP_EXT_ADDR(2, (reg), 8, SPI_MEM_OP_DTR),        \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_EXT_DATA_OUT(2, (valptr), 8, SPI_MEM_OP_DTR))

#define SPINAND_GET_FEATURE_OP_OCTAL_DTR(reg, valptr)           \
    SPI_MEM_OP(SPI_MEM_OP_EXT_CMD(2, 0x0f0f, 8, SPI_MEM_OP_DTR),    \
           SPI_MEM_OP_EXT_ADDR(2, (reg), 8, SPI_MEM_OP_DTR),        \
           SPI_MEM_OP_EXT_DUMMY(14, 8, SPI_MEM_OP_DTR),     \
           SPI_MEM_OP_EXT_DATA_IN(2, (valptr), 8, SPI_MEM_OP_DTR))

#define SPINAND_BLK_ERASE_OP_OCTAL_DTR(addr)                \
    SPI_MEM_OP(SPI_MEM_OP_EXT_CMD(2, 0xd8d8, 8, SPI_MEM_OP_DTR),    \
           SPI_MEM_OP_EXT_ADDR(2, (addr), 8, SPI_MEM_OP_DTR),       \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_NO_DATA)

#define SPINAND_PAGE_READ_OP_OCTAL_DTR(addr)                \
    SPI_MEM_OP(SPI_MEM_OP_EXT_CMD(2, 0x1313, 8, SPI_MEM_OP_DTR),    \
           SPI_MEM_OP_EXT_ADDR(2, (addr), 8, SPI_MEM_OP_DTR),       \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_NO_DATA)

#define SPINAND_PAGE_READ_FROM_CACHE_OCTALIO_DTR_OP(addr, ndummy, buf, len) \
    SPI_MEM_OP(SPI_MEM_OP_EXT_CMD(2, 0x9d9d, 8, SPI_MEM_OP_DTR),    \
           SPI_MEM_OP_EXT_ADDR(2, (addr), 8, SPI_MEM_OP_DTR),       \
           SPI_MEM_OP_EXT_DUMMY((ndummy), 8, SPI_MEM_OP_DTR),       \
           SPI_MEM_OP_EXT_DATA_IN((len), (buf), 8, SPI_MEM_OP_DTR))

#define SPINAND_PROG_EXEC_OP_OCTAL_DTR(addr)                \
    SPI_MEM_OP(SPI_MEM_OP_EXT_CMD(2, 0x1010, 8, SPI_MEM_OP_DTR),    \
           SPI_MEM_OP_EXT_ADDR(2, (addr), 8, SPI_MEM_OP_DTR),       \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_NO_DATA)

#define SPINAND_PROG_LOAD_OCTALIO_DTR(reset, addr, buf, len)        \
    SPI_MEM_OP(SPI_MEM_OP_EXT_CMD(2, (reset) ? 0x0202 : 0x8484, 8,  \
                      SPI_MEM_OP_DTR),          \
           SPI_MEM_OP_EXT_ADDR(2, (addr), 8, SPI_MEM_OP_DTR),       \
           SPI_MEM_OP_NO_DUMMY,                 \
           SPI_MEM_OP_EXT_DATA_OUT((len), (buf), 8, SPI_MEM_OP_DTR))

/* feature register */
#define REG_BLOCK_LOCK      0xa0U
#define BL_ALL_UNLOCKED     0x00U

/* configuration register */
#define REG_CFG             0xb0U
#define CFG_OTP_ENABLE      BIT(6)
#define CFG_ECC_ENABLE      BIT(4)
#define CFG_QUAD_ENABLE     BIT(0)

/* status register */
#define REG_STATUS      0xc0U
#define STATUS_BUSY     BIT(0)
#define STATUS_ERASE_FAILED BIT(2)
#define STATUS_PROG_FAILED  BIT(3)
#define STATUS_ECC_MASK     GENMASK(5U, 4U)
#define STATUS_ECC_NO_BITFLIPS  (0U << 4U)
#define STATUS_ECC_HAS_BITFLIPS (1U << 4U)
#define STATUS_ECC_UNCOR_ERROR  (2U << 4U)

#define SPINAND_MAX_ID_LEN            4U //*max id length must be align 4bytes*/
#define SPINAND_MAX_LOGIC_BLK         34U
#define MAX_PARTITION_MAPPING 4
#define SPINAND_SBL_MAX_LOGIC_BLK     6U
#define SPINAND_AUTOSAR_MAX_LOGIC_BLK 32U
#define SIZE_KB(size)                 (size * 1024U)

#define SPINAND_BB_SKIPPED      1U
#define SPINAND_DEBUG_ENABLE    0U

#define SPINAND_DEFAULT_CLK     (6000000U)
#define SPINAND_25M_CLK     (25000000U)
#define SPINAND_50M_CLK     (50000000U)

/* Octal DTR SPI mode (8D-8D-8D) with Data Strobe output*/
#define WINBOND_VCR_IO_MODE_OCTAL_DTR   0xE7U
#define WINBOND_VCR_IO_MODE_SINGLE_STR  0xFFU
#define WINBOND_VCR_IO_MODE_ADDR    0x00U

/* Use 12 dummy clk cycles for using Octal DTR SPI at max 120MHZ */
#define WINBOND_VCR_DUMMY_CLK_COUNT 12U
#define WINBOND_VCR_DUMMY_CLK_DEFAULT   0xFFU
#define WINBOND_VCR_DUMMY_CLK_ADDR  0x01U

#define WINBOND_ID_LEN          3U

#define NAND_PAGE_PROG_TIMEOUT        (400U)
#define NAND_SECTOR_ERASE_TIMEOUT     (600U * 1000U)
#define NAND_WRR_WRITE_TIMEOUT        (600U * 1000U)

#define SPINAND_UPDATE_OPCODE(spinand, op, row) \
    do { \
        if ((((spinand).flags & SPINAND_HAS_OCTAL_DTR_3ADDR_BIT) != 0U) && \
                ((spinand).protocol == SPI_PROTOCOL_8D)) { \
            (op).cmd.opcode &= 0xff00U; \
            (op).cmd.opcode |= (uint16)(((row) >> 15U) & 0xffU); \
            (row) = (row) & 0x7fffU; \
        } \
    } while (0)
struct spinand_ctrl_ops {
    struct {
        struct spi_mem_op reset;
        struct spi_mem_op get_feature;
        struct spi_mem_op set_feature;
        struct spi_mem_op write_enable;
        struct spi_mem_op block_erase;
        struct spi_mem_op page_read;
        struct spi_mem_op program_execute;
    } ops;
    const enum spi_protocol protocol;
};

#define SPINAND_CTRL_OPS(__protocol, __reset, __get_feature, __set_feature, \
             __write_enable, __block_erase, __page_read,        \
             __program_execute)                 \
    {                                   \
        .ops = {                            \
            .reset = __reset,                   \
            .get_feature = __get_feature,               \
            .set_feature = __set_feature,               \
            .write_enable = __write_enable,             \
            .block_erase = __block_erase,               \
            .page_read = __page_read,               \
            .program_execute = __program_execute,           \
        },                              \
        .protocol = __protocol,                     \
    }

struct spinand_data_ops{
    struct spi_mem_op read_cache;
    struct spi_mem_op write_cache;
    struct spi_mem_op update_cache;
};

#define SPINAND_DATA_OPS(__read_cache, __write_cache, __update_cache)\
    {                                   \
        .read_cache = __read_cache,                     \
        .write_cache = __write_cache,                       \
        .update_cache = __update_cache,                     \
    }

struct spinand_device {
    uint32 flash_type;
    uint8 id[SPINAND_MAX_ID_LEN];
    struct spinand_ctrl_ops *ctrl_ops;
    struct spinand_data_ops *data_ops;
    enum spi_protocol protocol;
    uint32 flags;
    uint32 erasesize;
    uint16 blocknum;
    uint16 pagesize;
    uint16 oobsize;
    uint16 planes;
    uint16 maxBBnum;
};

struct nand_info {
    const char  *name;
    /*
     * This array stores the ID bytes.
     * The first three bytes are the JEDIC ID.
     * JEDEC ID zero means "no ID" (mostly older chips).
     */
    uint8       id[SPINAND_MAX_ID_LEN];
    uint8       id_len;
    /* The size listed here is what works with SPINOR_OP_SE, which isn't
     * necessarily called a "sector" by the vendor.
     */
    uint32      sector_size;
    uint16      n_sectors;
    uint16      page_size;
    uint16      oobsize;
    uint16      planes;
    uint16      maxBBnum;
    uint16      addr_width;
    uint32      flags; /* bit31 -> cmd byteorder convert bit30 -> data byteorder convert*/
    enum spi_protocol protocol;
    struct spinand_ctrl_ops *ctrl_ops;
    struct spinand_data_ops *data_ops;
    int (*init)(Ospi_FlsOps* nand_ops, Ospi_Object *ospiObj);//flash init: dummyclk, addr mode, io/sdr/ddr mode config
    int (*fixup)(Ospi_FlsOps* nand_ops, Ospi_Object *ospiObj);
};

#define FLS_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Fls_MemMap.h"

extern uint32 spinand_eraseblock_no;
extern uint8 FlsLldStage;

#define FLS_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Fls_MemMap.h"

#define FLS_START_SEC_CODE
#include "Fls_MemMap.h"

int spinand_block_markbad(uint32 flash_type, uint32 addr);
int spinand_block_isbad(uint32 flash_type, uint32 addr);

int spinand_read_page(uint32 flash_type, uint32 addr, uint8 *pbuf, uint32 nbytes, uint8 oob_op);
int spinand_read_page_async(uint32 flash_type, uint32 addr, uint8 *pbuf, uint32 nbytes, uint8 oob_op);
int spinand_erase_sector(uint32 flash_type, uint32 addr);
int spinand_erase_sector_async(uint32 flash_type, uint32 addr);
int spinand_write_page(uint32 flash_type, uint32 addr, uint8 *pbuf, uint32 nbytes, uint8 oob_op);
int spinand_write_page_async(uint32 flash_type, uint32 addr, uint8 *pbuf, uint32 nbytes, uint8 oob_op);


int spinand_init(Ospi_FlsOps* nand_ops, Ospi_Object *ospiObj);
int spinand_deinit(Ospi_FlsOps* nand_ops);

#define FLS_STOP_SEC_CODE
#include "Fls_MemMap.h"

#endif /* ___SPINAND_H */

