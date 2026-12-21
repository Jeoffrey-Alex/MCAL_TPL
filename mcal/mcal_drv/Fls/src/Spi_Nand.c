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

#include "Spi_Nand.h"
#include "Dw_Spi.h"
#include "McalLib.h"
#include "StdRegMacros.h"
#if defined(FLS_NANDFLASH_DRIVER)
#define FLS_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Fls_MemMap.h"

static struct spinand_device spinand;

#define FLS_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Fls_MemMap.h"

#define FLS_START_SEC_VAR_INIT_32
#include "Fls_MemMap.h"

/* Flash memory chips have varying write alignment requirements.
When marking bad blocks, ensure the data length is sufficiently large to guarantee reliable write operations.
Due to varying OOB (Out-of-Band) area sizes across flash chips (commonly 64B or 128B),
ensure the write data length does not exceed the OOB area size to maintain cross-chip compatibility. */
static uint32 spinand_oob_len = 64U;
static uint32 spinand_markbad_len = 2U;
uint32 spinand_eraseblock_no = 0U;

#define FLS_STOP_SEC_VAR_INIT_32
#include "Fls_MemMap.h"

#define FLS_START_SEC_VAR_INIT_UNSPECIFIED
#include "Fls_MemMap.h"

static struct spinand_ctrl_ops spinand_default_ctrl_ops =
        SPINAND_CTRL_OPS(SPI_PROTOCOL_1S, //PRQA S 0685, 3430, 3432, 3493, 4549
            SPINAND_RESET_OP, //PRQA S 3432
            SPINAND_GET_FEATURE_OP(0, NULL_PTR), //PRQA S 3432
            SPINAND_SET_FEATURE_OP(0, NULL_PTR), //PRQA S 3432
            SPINAND_WR_EN_DIS_OP(1), //PRQA S 3432
            SPINAND_BLK_ERASE_OP(0), //PRQA S 3432
            SPINAND_PAGE_READ_OP(0), //PRQA S 3432
            SPINAND_PROG_EXEC_OP(0)); //PRQA S 3432

static struct spinand_data_ops spinand_default_data_ops =
        SPINAND_DATA_OPS( //PRQA S 0685, 3432
            SPINAND_PAGE_READ_FROM_CACHE_OP(0, 1, NULL_PTR, 0), //PRQA S 3432
            SPINAND_PROG_LOAD(0, NULL_PTR, 0), //PRQA S 3432
            SPINAND_PROG_LOAD(0, NULL_PTR, 0)); //PRQA S 3432

static struct spinand_data_ops spinand_data_ops_quad_sdr =
        SPINAND_DATA_OPS( //PRQA S 0685, 3432
            SPINAND_PAGE_READ_FROM_CACHE_X4_OP(0, 1, NULL_PTR, 0), //PRQA S 3432
            SPINAND_PROG_LOAD_X4(0, NULL_PTR, 0), //PRQA S 3432
            SPINAND_PROG_LOAD_X4(0, NULL_PTR, 0)); //PRQA S 3432

static struct spinand_ctrl_ops spinand_ctrl_ops_octal_dtr =
        SPINAND_CTRL_OPS(SPI_PROTOCOL_8D, //PRQA S 0685, 3430, 3432, 3493, 4549
            SPINAND_RESET_OP_OCTAL_DTR, //PRQA S 3432
            SPINAND_GET_FEATURE_OP_OCTAL_DTR(0, NULL_PTR), //PRQA S 3432
            SPINAND_SET_FEATURE_OP_OCTAL_DTR(0, NULL_PTR), //PRQA S 3432
            SPINAND_WR_EN_DIS_OP_OCTAL_DTR(1), //PRQA S 3432
            SPINAND_BLK_ERASE_OP_OCTAL_DTR(0), //PRQA S 3432
            SPINAND_PAGE_READ_OP_OCTAL_DTR(0), //PRQA S 3432
            SPINAND_PROG_EXEC_OP_OCTAL_DTR(0)); //PRQA S 3432

static struct spinand_data_ops spinand_data_ops_octal_dtr =
        SPINAND_DATA_OPS( //PRQA S 0685, 3430, 3432, 3493, 3494, 4549
                SPINAND_PAGE_READ_FROM_CACHE_OCTALIO_DTR_OP(0, 24, NULL_PTR, 0), //PRQA S 3432
                SPINAND_PROG_LOAD_OCTALIO_DTR(1, 0, NULL_PTR, 0), //PRQA S 3432
                SPINAND_PROG_LOAD_OCTALIO_DTR(0, 0, NULL_PTR, 0)); //PRQA S 3432

#define FLS_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Fls_MemMap.h"

#define FLS_START_SEC_CODE
#include "Fls_MemMap.h"

static int w35n01jw_init(Ospi_FlsOps* nand_ops, Ospi_Object *ospiObj);
static int w25n02kw_init(Ospi_FlsOps* nand_ops, Ospi_Object *ospiObj);
static int f35xqb004g_init(Ospi_FlsOps* nand_ops, Ospi_Object *ospiObj);

#define FLS_STOP_SEC_CODE
#include "Fls_MemMap.h"

#define FLS_START_SEC_CONST_UNSPECIFIED
#include "Fls_MemMap.h"

static const struct nand_info spi_nand_ids[] = {
    {   .name = "W35N01JW", .id = {0xef, 0xdc, 0x21}, .id_len = 3, .sector_size = 256 * 1024, \
        .n_sectors = 512, .page_size = 4096, .oobsize = 128, .planes = 1, .maxBBnum = 10, \
        //.flags = (SECT_4K | SPI_NOR_DUAL_READ | SPI_NOR_QUAD_READ | SPI_NOR_HAS_LOCK | SPI_NOR_HAS_TB),
        .flags = (uint32)(CMD_BYTEORDER_CONVERT | DATA_BYTEORDER_CONVERT),
        .protocol = SPI_PROTOCOL_8D, \
        .ctrl_ops = &spinand_ctrl_ops_octal_dtr, \
        .data_ops = &spinand_data_ops_octal_dtr, \
        .init = w35n01jw_init,
    },
    {   .name = "W35N04JW", .id = {0xef, 0xdf, 0x23}, .id_len = 3, .sector_size = 256 * 1024, \
        .n_sectors = 2048, .page_size = 4096, .oobsize = 128, .planes = 1, .maxBBnum = 10, \
        //.flags = (SECT_4K | SPI_NOR_DUAL_READ | SPI_NOR_QUAD_READ | SPI_NOR_HAS_LOCK | SPI_NOR_HAS_TB),
        .flags = (uint32)(CMD_BYTEORDER_CONVERT | DATA_BYTEORDER_CONVERT | SPINAND_HAS_OCTAL_DTR_3ADDR_BIT),
        .protocol = SPI_PROTOCOL_8D, \
        .ctrl_ops = &spinand_ctrl_ops_octal_dtr, \
        .data_ops = &spinand_data_ops_octal_dtr, \
        .init = w35n01jw_init,
    },
    {   .name = "W25N02KW", .id = {0xef, 0x60, 0x18}, .id_len = 3, .sector_size = 4 * 1024, \
        .n_sectors = 4096, .page_size = 256, .oobsize = 64, .planes = 1, .maxBBnum = 10, \
        //.flash = (SECT_4K | SPI_NOR_DUAL_READ | SPI_NOR_QUAD_READ | SPI_NOR_HAS_LOCK | SPI_NOR_HAS_TB),
        .protocol = SPI_PROTOCOL_4S, \
        .ctrl_ops = &spinand_default_ctrl_ops, \
        .data_ops = &spinand_data_ops_quad_sdr, \
        .init = w25n02kw_init,
    },
    {   .name = "GD5F4G", .id = {0xc8, 0x45, 0x0}, .id_len = 2, .sector_size = 128 * 1024, \
        .n_sectors = 4096, .page_size = 2048, .oobsize = 128, .planes = 1, .maxBBnum = 10, \
        //.flash = (SECT_4K | SPI_NOR_DUAL_READ | SPI_NOR_QUAD_READ | SPI_NOR_HAS_LOCK | SPI_NOR_HAS_TB),
        .protocol = SPI_PROTOCOL_4S, \
        .ctrl_ops = &spinand_default_ctrl_ops, \
        .data_ops = &spinand_data_ops_quad_sdr, \
        .init = w25n02kw_init, //PRQA S 0686
    },
    {   .name = "GD5F2GQ5RE", .id = {0xc8, 0x42, 0x0}, .id_len = 2, .sector_size = 128 * 1024, \
        .n_sectors = 2048, .page_size = 2048, .oobsize = 128, .planes = 1, .maxBBnum = 10, \
        //.flash = (SECT_4K | SPI_NOR_DUAL_READ | SPI_NOR_QUAD_READ | SPI_NOR_HAS_LOCK | SPI_NOR_HAS_TB),
        .protocol = SPI_PROTOCOL_4S, \
        .ctrl_ops = &spinand_default_ctrl_ops, \
        .data_ops = &spinand_data_ops_quad_sdr, \
        .init = w25n02kw_init, //PRQA S 0686
    },
    {	.name = "DS35M4GB", .id = {0xe5, 0x64, 0x0}, .id_len = 2, .sector_size = 128 * 1024, \
        .n_sectors = 4096, .page_size = 2048, .oobsize = 128, .planes = 1, .maxBBnum = 10, \
        //.flash = (SECT_4K | SPI_NOR_DUAL_READ | SPI_NOR_QUAD_READ | SPI_NOR_HAS_LOCK | SPI_NOR_HAS_TB),
        .protocol = SPI_PROTOCOL_4S, \
        .ctrl_ops = &spinand_default_ctrl_ops, \
        .data_ops = &spinand_data_ops_quad_sdr, \
        .init = w25n02kw_init,
    },
    {	.name = "F35UQB004G", .id = {0xcd, 0x43, 0x0}, .id_len = 2, .sector_size = 64 * 4 * 1024, \
        .n_sectors = 2048, .page_size = 4096, .oobsize = 128, .planes = 1, .maxBBnum =40, \
        //.flash = (SECT_4K | SPI_NOR_DUAL_READ | SPI_NOR_QUAD_READ | SPI_NOR_HAS_LOCK | SPI_NOR_HAS_TB),
        .protocol = SPI_PROTOCOL_4S, \
        .ctrl_ops = &spinand_default_ctrl_ops, \
        .data_ops = &spinand_data_ops_quad_sdr, \
        .init = f35xqb004g_init,
    },
    { },
};

#define FLS_STOP_SEC_CONST_UNSPECIFIED
#include "Fls_MemMap.h"

#define FLS_START_SEC_CODE
#include "Fls_MemMap.h"

static int spinand_read_reg_op(uint32 flash_type, uint8 reg, uint8 *val)
{
    struct spi_mem_op op = spinand.ctrl_ops->ops.get_feature;
    op.data.buf.out = val;
    ax_memset(&op.addr.val, reg, op.addr.nbytes);
    return spi_mem_exec_op(flash_type, &op);
}

static int spinand_write_reg_op(uint32 flash_type, uint8 reg, uint8 val)
{
    struct spi_mem_op op = spinand.ctrl_ops->ops.set_feature;
    op.data.buf.out = &val;
    (void)ax_memset(&op.addr.val, reg, op.addr.nbytes);
    return spi_mem_exec_op(flash_type, &op);
}

static int spinand_read_status(uint32 flash_type, uint8 *status)
{
    return spinand_read_reg_op(flash_type, REG_STATUS, status);
}

static int spinand_upd_cfg(uint32 flash_type, uint8 mask, uint8 val)
{
    int ret;
    uint32 cfg = 0U;

    ret = spinand_read_reg_op(flash_type, REG_CFG, (uint8 *)&cfg);
    if (ret != 0)
        return ret;

    cfg = (cfg & (~(uint32)mask)) | (((uint32)val) & (uint32)mask); //PRQA S 2986

    ret = spinand_write_reg_op(flash_type, REG_CFG, (uint8)cfg);
    if (ret != 0)
        return ret;

    return 0;
}

static int spinand_load_page_op(uint32 flash_type, uint32 row)
{
    struct spi_mem_op op = spinand.ctrl_ops->ops.page_read;
    SPINAND_UPDATE_OPCODE(spinand, op, row);

    op.addr.val = row;
    return spi_mem_exec_op(flash_type, &op);
}


static void spinand_cache_op_adjust_colum(uint32 *column)
{
    unsigned int shift;

    if (spinand.planes < 2U)
        return;

    /* The plane number is passed in MSB just above the column address */
    shift = (uint32)fls32(spinand.pagesize) - 1U;
    *column |= ((spinand_eraseblock_no % spinand.planes) << shift);
    //info("shift=%d, col=0x%x\r\n", shift, *column);
}

static int spinand_read_from_cache_op(uint32 flash_type, uint8 *pbuf, uint32 column, uint32 nbytes)
{
    struct spi_mem_op op = spinand.data_ops->read_cache;
    int ret;

    spinand_cache_op_adjust_colum(&column);
    op.addr.val = column;
    /*
     * Some controllers are limited in term of max RX data size. In this
     * case, just repeat the READ_CACHE operation after updating the
     * column.
     */
    while (nbytes != 0U) {
        op.data.buf.in = pbuf;
        op.data.nbytes = nbytes;
        ret = spi_mem_adjust_op_size(&op);
        if (ret != 0)
            return ret;

        ret = spi_mem_exec_op(flash_type, &op);
        if (ret != 0)
            return ret;

        pbuf += op.data.nbytes;
        nbytes -= op.data.nbytes;
        op.addr.val += op.data.nbytes;
    }

    return 0;
}

static int spinand_wait(uint32 flash_type, uint8 *s)
{
    uint32 status = 0U;
    int ret;

    uint32 timeout = 10000U; //PRQA S 2983
    do {
        ret = spinand_read_status(flash_type, (uint8 *)&status);
        if (ret != 0)
            return ret;

        if (((status & STATUS_BUSY) == 0U))//PRQA S 2991, 2995
            goto out;

        timeout--;
    } while (timeout > 0U);

    /*
     * Extra read, just in case the STATUS_READY bit has changed
     * since our last check
     */
    ret = spinand_read_status(flash_type, (uint8 *)&status);
    if (ret != 0)
        return ret;

out:
    if (s != NULL_PTR)
        *s = (uint8)status;
//  Qspi_Print("spinand_wait status %x\r\n", status);
    return ((status & STATUS_BUSY) != 0U) ? -1 : 0;//PRQA S 2996, 2998
}

static int spinand_check_ready(uint32 flash_type, uint8 *s)
{
    uint32 status = 0U;
    int ret;

    ret = spinand_read_status(flash_type, (uint8 *)&status);
    if (ret != 0)
        return (int)FLS_INTERNAL_JOB_FAIL;

    if (s != NULL_PTR)
        *s = (uint8)status;

    if (((status & STATUS_BUSY) == 0U)) { //PRQA S 2991, 2995
        return (int)FLS_INTERNAL_JOB_DONE;
    } else {
        Fls_DrvObj.timeOutVal --;
        if (Fls_DrvObj.timeOutVal == 0U)
            return (int)FLS_INTERNAL_JOB_FAIL;
        else
            return (int)FLS_INTERNAL_JOB_WAIT;
    }
}

#if (STD_ON == FLS_SINGLE_FLASH_MODE)
static int spinand_octal_dtr_reset_op(uint32 flash_type)
{
    struct spi_mem_op op = SPINAND_J_RESETEN_OP_OCTAL_DTR;
    int ret = 0;

    ret = spi_mem_exec_op(flash_type, &op);
    if (ret)
        return ret;

    op = (struct spi_mem_op)SPINAND_J_RESET_OP_OCTAL_DTR;
    ret = spi_mem_exec_op(flash_type, &op);
    if (ret)
        return ret;

    /* PoR can take max 500 us to complete, so sleep for 500 us*/
    Mcal_DelayUs(500);
    return 0;
}
#endif

static int spinand_soft_reset_op(uint32 flash_type)
{
    struct spi_mem_op op1, op2;
    int ret = 0;
    if (spinand.protocol == SPI_PROTOCOL_8D) {
        op1 = (struct spi_mem_op)SPINAND_J_RESETEN_OP_OCTAL_DTR;
        op2 = (struct spi_mem_op)SPINAND_J_RESET_OP_OCTAL_DTR;
    } else {
        op1 = (struct spi_mem_op)SPINAND_J_RESETEN_OP;
        op2 = (struct spi_mem_op)SPINAND_J_RESET_OP;
    }
    ret = spi_mem_exec_op(flash_type, &op1);
    if (ret)
        return ret;

    ret = spi_mem_exec_op(flash_type, &op2);
    if (ret)
        return ret;

    /* PoR can take max 500 us to complete, so sleep for 500 us*/
    Mcal_DelayUs(500);
    return 0;
}

static int spinand_reset_op(uint32 flash_type)
{
    struct spi_mem_op op = spinand.ctrl_ops->ops.reset;
    int ret;

    ret = spi_mem_exec_op(flash_type, &op);
    if (ret != 0)
        return ret;
    Mcal_DelayUs(500);

    return spinand_wait(flash_type, NULL_PTR);
}

static int spinand_check_ecc_status(uint8 status)
{
    int ret = 0;

    switch (status & (uint8)STATUS_ECC_MASK) {//PRQA S 0499
        case STATUS_ECC_NO_BITFLIPS:
            ret = 0;
            break;
        case STATUS_ECC_HAS_BITFLIPS:
            ret = 0;
            break;
        case STATUS_ECC_UNCOR_ERROR:
            ret = -1;
            break;
        default:
            ret = -1;
            break;
    }

    return ret;
}

static int spinand_write_enable_op(uint32 flash_type)
{
    struct spi_mem_op op = spinand.ctrl_ops->ops.write_enable;
    return spi_mem_exec_op(flash_type, &op);
}

static int spinand_read_id_op(uint32 flash_type, uint8 *pbuf)
{
    struct spi_mem_op op = SPINAND_READID_OP(1, pbuf, SPINAND_MAX_ID_LEN);//PRQA S 3432
    return spi_mem_exec_op(flash_type, &op);
}

static const struct nand_info *spinand_check_id(Ospi_FlsOps* nand_ops)
{
    uint32 chipIndex = nand_ops->chipIndex - (uint32)W35N01JW_NANDRFLASH_CHIP;
    uint8 *detectId = nand_ops->id;
    int ret;

    if (chipIndex > sizeof(spi_nand_ids)) {
        Qspi_Print("unknown chip index %d, spi_nor_ids num %d\r\n",
                chipIndex, sizeof(spi_nand_ids));
        return NULL_PTR;
    }

    ret = ax_memcmp(spi_nand_ids[chipIndex].id, detectId, spi_nand_ids[chipIndex].id_len);
    if(ret != 0) {
        Qspi_Print("unknown chip id %02x %02x %02x\r\n",
                detectId[0], detectId[1], detectId[2]);
        return NULL_PTR;
    }

    return &spi_nand_ids[chipIndex];
}

static int spinand_lock_block(uint32 flash_type, uint8 lock)
{
    return spinand_write_reg_op(flash_type, REG_BLOCK_LOCK, lock);
}

static int spinand_ecc_enable(uint32 flash_type, uint8 enable)
{
    return spinand_upd_cfg(flash_type, (uint8)CFG_ECC_ENABLE, (enable != 0U) ? (uint8)CFG_ECC_ENABLE : (uint8)0U);
}

static int spinand_write_to_cache_op(uint32 flash_type, uint8 *pbuf, uint32 column, uint32 nbytes)
{
    //struct spi_mem_op op = spinand.data_ops->write_cache;
    struct spi_mem_op op = spinand.data_ops->update_cache;
    int ret;

    spinand_cache_op_adjust_colum(&column);
    op.addr.val = column;
    /*
     * Some controllers are limited in term of max TX data size. In this
     * case, split the operation into one LOAD CACHE and one or more
     * LOAD RANDOM CACHE.
     */
    while (nbytes != 0U) {
        op.data.buf.out = pbuf;
        op.data.nbytes = nbytes;

        ret = spi_mem_adjust_op_size(&op);
        if (ret != 0)
            return ret;

        ret = spi_mem_exec_op(flash_type, &op);
        if (ret != 0)
            return ret;

        pbuf += op.data.nbytes;
        nbytes -= op.data.nbytes;
        op.addr.val += op.data.nbytes;
    }

    return 0;
}

static int spinand_program_op(uint32 flash_type, uint32 row)
{
    struct spi_mem_op op = spinand.ctrl_ops->ops.program_execute;
    SPINAND_UPDATE_OPCODE(spinand, op, row);

    op.addr.val = row;
    return spi_mem_exec_op(flash_type, &op);
}

static int spinand_erase_op(uint32 flash_type, uint32 addr)
{
    unsigned int row = addr >> (uint32)(fls32(spinand.pagesize) -1);
    struct spi_mem_op op = spinand.ctrl_ops->ops.block_erase;
    SPINAND_UPDATE_OPCODE(spinand, op, row);

    op.addr.val = row;
    return spi_mem_exec_op(flash_type, &op);
}

int spinand_write_page(uint32 flash_type, uint32 addr, uint8 *pbuf, uint32 nbytes, uint8 oob_op)
{
    uint8 status;
    int ret;
    uint32 row = addr >> (uint32)(fls32(spinand.pagesize) -1);
    uint32 column = (oob_op != 0U) ? spinand.pagesize : \
        (addr & ((uint32)spinand.pagesize - 1U));

    if ((oob_op != 0U) && (nbytes > spinand.oobsize))
        return -1;

    if ((oob_op == 0U) && ((column + nbytes) > spinand.pagesize))
        return -1;

    if (nbytes < (uint32)(spinand.pagesize + spinand.oobsize)) {
        ret = spinand_load_page_op(flash_type, row);
        if (ret != 0)
            return ret;

        ret = spinand_wait(flash_type, &status);
        if (ret < 0)
            return ret;

        ret = spinand_check_ecc_status(status);
        if (ret < 0)
            return ret;
    }

    ret = spinand_write_enable_op(flash_type);
    if (ret != 0)
        return ret;

    ret = spinand_write_to_cache_op(flash_type, pbuf, column, nbytes);
    if (ret != 0)
        return ret;

    ret = spinand_program_op(flash_type, row);
    if (ret != 0)
        return ret;

    ret = spinand_wait(flash_type, &status);
    if ((ret == 0) && ((status & STATUS_PROG_FAILED) != 0U))
        ret = -1;

    return ret;
}

int spinand_write_page_async(uint32 flash_type, uint32 addr, uint8 *pbuf, uint32 nbytes, uint8 oob_op)
{
    uint8 status;
    int ret = 0;
    Fls_InternalStateType   waitStatus;
    uint32 row = addr >> (uint32)(fls32(spinand.pagesize) -1);
    uint32 column = (oob_op != 0U) ? spinand.pagesize : \
        (addr & (uint32)(spinand.pagesize - 1U));

    if ((oob_op != 0U) && (nbytes > spinand.oobsize))
        return -1;

    if ((oob_op == 0U) && ((column + nbytes) > spinand.pagesize))
        return -1;

    switch (FlsLldStage)
    {
        case FLS_S_DELAY_0_STAGE:
        {
            waitStatus = (Fls_InternalStateType)spinand_check_ready(flash_type, &status);
            if (waitStatus == FLS_INTERNAL_JOB_DONE)
            {
                ret = 0;
                FlsLldStage = FLS_S_PRELOAD_STAGE;
            }
            else if (waitStatus == FLS_INTERNAL_JOB_FAIL)
            {
                ret = -1;
                FlsLldStage = FLS_S_DEFAULT;
            }
            break;
        }
        case FLS_S_PRELOAD_STAGE:
        {
            if (nbytes < (uint32)(spinand.pagesize + spinand.oobsize)) {
                ret = spinand_load_page_op(flash_type, row);
                if (ret != 0) {
                    ret = -1;
                    FlsLldStage = FLS_S_DEFAULT;
                    break;
                }

                ret = spinand_wait(flash_type, &status);
                if (ret < 0) {
                    ret = -1;
                    FlsLldStage = FLS_S_DEFAULT;
                    break;
                }

                ret = spinand_check_ecc_status(status);
                if (ret < 0) {
                    ret = -1;
                    FlsLldStage = FLS_S_DEFAULT;
                    break;
                }
            }
            ret = 0;
            FlsLldStage = FLS_S_INVALID_ADDRESS;
            break;
        }
        case FLS_S_INVALID_ADDRESS:
        {
            ret = spinand_write_enable_op(flash_type);
            if (ret != 0) {
                ret = -1;
                FlsLldStage = FLS_S_DEFAULT;
            } else {
                ret = 0;
                FlsLldStage = FLS_S_DELAY_1_STAGE;
                Fls_DrvObj.timeOutVal = NAND_WRR_WRITE_TIMEOUT;
            }
            break;
        }
        case FLS_S_DELAY_1_STAGE:
        {
            waitStatus = (Fls_InternalStateType)spinand_check_ready(flash_type, &status);
            if (waitStatus == FLS_INTERNAL_JOB_DONE)
            {
                ret = 0;
                FlsLldStage = FLS_S_CMD_STAGE;
            }
            else if (waitStatus == FLS_INTERNAL_JOB_FAIL)
            {
                ret = -1;
                FlsLldStage = FLS_S_DEFAULT;
            }
            break;
        }
        case FLS_S_CMD_STAGE:
        {
            ret = spinand_write_to_cache_op(flash_type, pbuf, column, nbytes);
            if (ret != 0) {
                ret = -1;
                FlsLldStage = FLS_S_DEFAULT;
                break;
            }
            ret = spinand_program_op(flash_type, row);
            if (ret != 0) {
                ret = -1;
                FlsLldStage = FLS_S_DEFAULT;
                break;
            }
            ret = 0;
            FlsLldStage = FLS_S_DELAY_2_STAGE;
            Fls_DrvObj.timeOutVal = NAND_PAGE_PROG_TIMEOUT;
            break;
        }
        case FLS_S_DELAY_2_STAGE:
        {
            waitStatus = (Fls_InternalStateType)spinand_check_ready(flash_type, &status);
            if (waitStatus == FLS_INTERNAL_JOB_DONE)
            {
                if ((status & STATUS_PROG_FAILED) != 0U) {
                    ret = -1;
                } else {
                    ret = (int)nbytes; //return written length
                }
                FlsLldStage = FLS_S_DEFAULT;
            }
            else if (waitStatus == FLS_INTERNAL_JOB_FAIL)
            {
                ret = -1;
                FlsLldStage = FLS_S_DEFAULT;
            }
            break;
        }
        default:
            ret = -1;
            break;
    }
    return ret;
}

int spinand_block_markbad(uint32 flash_type, uint32 addr)
{
    int ret;
    uint8 oob_op = 1;
    uint8 oob_buf[64];
    addr &= ~(spinand.erasesize - 1U);

    for (int i = 0; i < (int)sizeof(oob_buf); i++) {
        oob_buf[i] = 0xff;
    }
    for (int i = 0; i < (int)spinand_markbad_len; i++) {
        oob_buf[i] = 0xaa;
    }

    ret = spinand_write_page(flash_type, addr, oob_buf, spinand_oob_len, oob_op);
    if (ret != 0)
        return ret;

    return 0;
}

int spinand_read_page(uint32 flash_type, uint32 addr, uint8 *pbuf, uint32 nbytes, uint8 oob_op)
{
    int ret;
    uint8 status;
    uint32 row = addr >> (uint32)(fls32(spinand.pagesize) -1);
    uint32 column = (oob_op != 0U) ? spinand.pagesize : \
        (addr & (uint32)(spinand.pagesize - 1U));

    if ((oob_op != 0U) && (nbytes > spinand.oobsize))
        return -1;

    if ((oob_op == 0U) && ((column + nbytes) > spinand.pagesize))
        return -1;

    ret = spinand_load_page_op(flash_type, row);
    if (ret != 0)
        return ret;

    ret = spinand_wait(flash_type, &status);
    if (ret < 0)
        return ret;

    ret = spinand_read_from_cache_op(flash_type, pbuf, column, nbytes);
    if (ret != 0)
        return ret;

    return spinand_check_ecc_status(status);
}

int spinand_read_page_async(uint32 flash_type, uint32 addr, uint8 *pbuf, uint32 nbytes, uint8 oob_op)
{
    return 0;
}

int spinand_block_isbad(uint32 flash_type, uint32 addr)
{
    int ret;
    uint8 oob_op = 1;
    uint8 oob_buf[512];
    addr &= ~(spinand.erasesize - 1U);

    spinand_eraseblock_no = addr >> (uint32)(fls32(spinand.erasesize) - 1);
    ret = spinand_read_page(flash_type, addr, oob_buf, spinand.oobsize, oob_op);
    if (ret != 0)
        return ret;

    for (int i = 0; i < (int)spinand_markbad_len; i++) {
        if(oob_buf[i] != 0xffU)
            return 1;
    }

    return 0;
}

int spinand_erase_sector(uint32 flash_type, uint32 addr)
{
    uint8 status;
    int ret;

    ret = spinand_write_enable_op(flash_type);
    if (ret != 0)
        return ret;

    ret = spinand_erase_op(flash_type, addr);
    if (ret != 0)
        return ret;

    ret = spinand_wait(flash_type, &status);
    if ((ret == 0) && ((status & STATUS_ERASE_FAILED) != 0U))
        return -1;

    return 0;
}

int spinand_erase_sector_async(uint32 flash_type, uint32 addr)
{
    uint8 status;
    int ret = 0;
    Fls_InternalStateType   waitStatus;

    switch (FlsLldStage)
    {
        case FLS_S_DELAY_0_STAGE:
        {
            waitStatus = (Fls_InternalStateType)spinand_check_ready(flash_type, &status);
            if (waitStatus == FLS_INTERNAL_JOB_DONE)
            {
                ret = 0;
                FlsLldStage = FLS_S_INVALID_ADDRESS;
            }
            else if (waitStatus == FLS_INTERNAL_JOB_FAIL)
            {
                ret = -1;
                FlsLldStage = FLS_S_DEFAULT;
            }
            break;
        }
        case FLS_S_INVALID_ADDRESS:
        {
            ret = spinand_write_enable_op(flash_type);
            if (ret != 0) {
                ret = -1;
                FlsLldStage = FLS_S_DEFAULT;
            } else {
                ret = 0;
                FlsLldStage = FLS_S_DELAY_1_STAGE;
                Fls_DrvObj.timeOutVal = NAND_WRR_WRITE_TIMEOUT;
            }
            break;
        }
        case FLS_S_DELAY_1_STAGE:
        {
            waitStatus = (Fls_InternalStateType)spinand_check_ready(flash_type, &status);
            if (waitStatus == FLS_INTERNAL_JOB_DONE)
            {
                ret = 0;
                FlsLldStage = FLS_S_CMD_STAGE;
            }
            else if (waitStatus == FLS_INTERNAL_JOB_FAIL)
            {
                ret = -1;
                FlsLldStage = FLS_S_DEFAULT;
            }
            break;
        }
        case FLS_S_CMD_STAGE:
        {
            ret = spinand_erase_op(flash_type, addr);
            if (ret != 0) {
                ret = -1;
                FlsLldStage = FLS_S_DEFAULT;
            } else {
                ret = 0;
                FlsLldStage = FLS_S_DELAY_2_STAGE;
                Fls_DrvObj.timeOutVal = NAND_SECTOR_ERASE_TIMEOUT;
            }
            break;
        }
        case FLS_S_DELAY_2_STAGE:
        {
            waitStatus = (Fls_InternalStateType)spinand_check_ready(flash_type, &status);
            if (waitStatus == FLS_INTERNAL_JOB_DONE)
            {
                if ((status & STATUS_ERASE_FAILED) != 0U) {
                    ret = -1;
                } else {
                    ret = (int)spinand.erasesize;
                }
                FlsLldStage = FLS_S_DEFAULT;
            }
            else if (waitStatus == FLS_INTERNAL_JOB_FAIL)
            {
                ret = -1;
                FlsLldStage = FLS_S_DEFAULT;
            }
            break;
        }
        default:
            ret = -1;
            break;
    }
    return ret;
}

static int spinand_quad_enable(uint32 flash_type, uint8 enable)
{
    return spinand_upd_cfg(flash_type, (uint8)CFG_QUAD_ENABLE, (enable != 0U) ? (uint8)CFG_QUAD_ENABLE : (uint8)0U);
}

static int winbond_write_vcr_op(uint32 flash_type, uint8 reg, uint8 val)
{
    int ret;
    struct spi_mem_op op =
        SPI_MEM_OP(SPI_MEM_OP_CMD(0x81, 1), //PRQA S 3432
               SPI_MEM_OP_ADDR(3, reg, 1), //PRQA S 3432
               SPI_MEM_OP_NO_DUMMY, //PRQA S 3432
               SPI_MEM_OP_DATA_OUT(1, &val, 1)); //PRQA S 3432

    ret = spinand_write_enable_op(flash_type);
    if (ret != 0)
        return ret;

    ret = spi_mem_exec_op(flash_type, &op);
    if (ret != 0)
        return ret;

    /*
     * Write VCR operation doesn't set the busy bit in SR, so can't perform
     * a status poll. Minimum time of 50ns is needed to complete the write.
     * So, give thrice the minimum required delay.
     */
    Mcal_DelayUs(1000);
    return 0;
}

static int winbond_spinand_octal_dtr_enable(Ospi_FlsOps* nand_ops)
{
    int ret;
    uint8 id[SPINAND_MAX_ID_LEN];
    struct spi_mem_op op;

    ret = winbond_write_vcr_op(nand_ops->flash_type, WINBOND_VCR_DUMMY_CLK_ADDR,
                   WINBOND_VCR_DUMMY_CLK_COUNT);
    if (ret != 0)
        return ret;

    ret = winbond_write_vcr_op(nand_ops->flash_type, WINBOND_VCR_IO_MODE_ADDR,
                   WINBOND_VCR_IO_MODE_OCTAL_DTR);
    if (ret != 0)
        return ret;

    /* Read flash ID to make sure the switch was successful. */
    op = SPI_MEM_OP(SPI_MEM_OP_EXT_CMD(2, 0x9f9f, 8, SPI_MEM_OP_DTR), //PRQA S 3432
               SPI_MEM_OP_NO_ADDR, //PRQA S 3432
               SPI_MEM_OP_EXT_DUMMY(16, 8, SPI_MEM_OP_DTR), //PRQA S 3432
               SPI_MEM_OP_EXT_DATA_IN(SPINAND_MAX_ID_LEN, id, 8, SPI_MEM_OP_DTR)); //PRQA S 3432

    ret = spi_mem_exec_op(nand_ops->flash_type, &op);
    if (ret != 0)
        return ret;
    Qspi_Print("Device id:ddr mode %02x %02x %02x\r\n", id[0], id[1], id[2]);
    if (ax_memcmp(id, nand_ops->id, WINBOND_ID_LEN) != 0)
        return -1;

    // Qspi_Print("oddr enable success\r\n");
    return 0;
}


static int w25n02kw_init(Ospi_FlsOps* nand_ops, Ospi_Object *ospiObj)
{
    return spinand_quad_enable(nand_ops->flash_type, 1);
}

static int f35xqb004g_init(Ospi_FlsOps* nand_ops, Ospi_Object *ospiObj)
{
    return spinand_quad_enable(nand_ops->flash_type, 1);
}

static int w35n01jw_init(Ospi_FlsOps* nand_ops, Ospi_Object *ospiObj)
{
    int ret = 0;

    switch (ospiObj->ioMode) {
        case OSPI_DEFT_MODE:
            break;
        case OSPI_DUAL_MODE:
            Qspi_Print("unsupport dual io mode\n");
            ret = -1;
            break;
        case OSPI_QUAD_MODE:
            Qspi_Print("unsupport quad io mode\n");
            ret = -1;
            break;
        case OSPI_OCTAL_MODE:
            spi_hw_updatecfg(ospiObj);
            ret = winbond_spinand_octal_dtr_enable(nand_ops);
            if(ret == 0) {
                nand_ops->protocol = SPI_PROTOCOL_8D;
            }
            break;
        default:
            Qspi_Print("Invalid io mode\n");
            ret = -1;
            break;
    }
    return ret;
}

int spinand_init(Ospi_FlsOps* nand_ops, Ospi_Object *ospiObj)
{
    int ret;
    const struct nand_info *flsinfo = NULL_PTR;

    nand_ops->protocol = SPI_PROTOCOL_1S;
    spinand.flash_type = nand_ops->flash_type;
    spinand.ctrl_ops = &spinand_default_ctrl_ops;
    spinand.data_ops = &spinand_default_data_ops;

#if (STD_ON == FLS_SINGLE_FLASH_MODE)
    ret = spinand_octal_dtr_reset_op(nand_ops->flash_type);
    if (ret != 0) {
        Qspi_Print("spinand_octal_dtr_reset_op error ret %d\r\n", ret);
        return ret;
    }
#endif
    ret = spinand_reset_op(nand_ops->flash_type);
    if (ret != 0) {
        Qspi_Print("spinand_reset_op error ret %d\r\n", ret);
        return ret;
    }

    // 1. match id
    ret = spinand_read_id_op(nand_ops->flash_type, nand_ops->id);
    if (ret < 0)
    {
        Qspi_Print("spinand_read_id error ret %d\r\n", ret);
        return ret;
    }

    flsinfo = spinand_check_id(nand_ops);
    if (flsinfo == NULL_PTR)
    {
        Qspi_Print("spinand_check_id error\r\n");
        return -1;
    }
    (void)ax_memcpy(spinand.id, nand_ops->id, SPINAND_MAX_ID_LEN);

    ret = spinand_upd_cfg(nand_ops->flash_type, (uint8)CFG_OTP_ENABLE, 0U);
    if (ret != 0)
        return ret;

    ret = spinand_ecc_enable(nand_ops->flash_type, 1U);
    if (ret != 0)
        return ret;

    ret = spinand_lock_block(nand_ops->flash_type, BL_ALL_UNLOCKED);
    if (ret != 0)
        return ret;

    if((flsinfo->flags & (uint32)CMD_BYTEORDER_CONVERT) == (uint32)CMD_BYTEORDER_CONVERT)
        ospiObj->cmdConvert = 1;
    if((flsinfo->flags & (uint32)DATA_BYTEORDER_CONVERT) == (uint32)DATA_BYTEORDER_CONVERT)
        ospiObj->dataConvert = 1;

    if (flsinfo->init != NULL_PTR) {
        ret = flsinfo->init(nand_ops, ospiObj);
        if (ret < 0)
        {
            Qspi_Print("%s init error\r\n", flsinfo->name);
            return ret;
        }
    }
    spinand.flags = flsinfo->flags;
    spinand.blocknum = flsinfo->n_sectors;
    spinand.erasesize = flsinfo->sector_size;
    spinand.pagesize = flsinfo->page_size;
    spinand.oobsize = flsinfo->oobsize;
    spinand.planes = flsinfo->planes;
    spinand.maxBBnum = flsinfo->maxBBnum;
    nand_ops->priv = (void *)&spinand;

    if(nand_ops->protocol == flsinfo->protocol) {
        spinand.protocol = flsinfo->protocol;
        spinand.ctrl_ops = flsinfo->ctrl_ops;
        spinand.data_ops = flsinfo->data_ops;
    }

    if (flsinfo->fixup != NULL_PTR) {
        ret = flsinfo->fixup(nand_ops, ospiObj);
        if (ret < 0)
        {
            Qspi_Print("%s fixup error\r\n", flsinfo->name);
            return ret;
        }
    }
    Qspi_Print("spinand_init %s finish\r\n", flsinfo->name);
    return ret;
}

int spinand_deinit(Ospi_FlsOps* nand_ops)
{
    int ret;
    // reset flash
    ret = spinand_soft_reset_op(nand_ops->flash_type);
    if (ret < 0)
    {
        return ret;
    }
    ax_memset(&spinand, 0, sizeof(spinand));
    spinand_eraseblock_no = 0U;

    return 0;
}

#define FLS_STOP_SEC_CODE
#include "Fls_MemMap.h"
#endif /* #if defined(FLS_NANDFLASH_DRIVER) */
