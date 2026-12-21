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
#include "Spi_Nor.h"
#include "Dw_Spi.h"
#include "McalLib.h"
#include "StdRegMacros.h"
#if defined(FLS_NORFLASH_DRIVER)
#define FLS_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Fls_MemMap.h"

static struct spinor_device spinor;

#define FLS_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Fls_MemMap.h"

#define FLS_START_SEC_VAR_INIT_8
#include "Fls_MemMap.h"

static uint8 spi_nor_volatile_write = 0U;
static uint8 spinor_qe_rdsr = 0x35U;
static uint8 spinor_qe_wrsr = 0x31U;
static uint8 spinor_qe_bit = 1U;

#define FLS_STOP_SEC_VAR_INIT_8
#include "Fls_MemMap.h"

#define FLS_START_SEC_CODE
#include "Fls_MemMap.h"

static int w25q128_init(Ospi_FlsOps* nor_ops, Ospi_Object *ospiObj);
static int gd25f64f_init(Ospi_FlsOps* nor_ops, Ospi_Object *ospiObj);
static int gd25lq64_init(Ospi_FlsOps* nor_ops, Ospi_Object *ospiObj);
static int en25qh32_init(Ospi_FlsOps* nor_ops, Ospi_Object *ospiObj);
static int w25q64jv_init(Ospi_FlsOps* nor_ops, Ospi_Object *ospiObj);

#define FLS_STOP_SEC_CODE
#include "Fls_MemMap.h"

#define FLS_START_SEC_CONST_UNSPECIFIED
#include "Fls_MemMap.h"
//PRQA S 0686 EOF
static const struct flash_info spi_nor_ids[] = {
    {   .name = "w25q128jw", .id = {0xef, 0x60, 0x18}, .id_len = 3, .sector_size = 4 * 1024, .n_sectors = 4096, .page_size = 256, \
        //.flash = (SECT_4K | SPI_NOR_DUAL_READ | SPI_NOR_QUAD_READ | SPI_NOR_HAS_LOCK | SPI_NOR_HAS_TB),
        .protocol = SPI_PROTOCOL_4S,
        .fixup = NULL_PTR,
        .init = w25q128_init,
    },
    {   .name = "gd25f64f", .id = {0xc8, 0x43, 0x17}, .id_len = 3, .sector_size = 4 * 1024, .n_sectors = 2048, .page_size = 256, \
        //.flash = (SECT_4K | SPI_NOR_DUAL_READ | SPI_NOR_QUAD_READ | SPI_NOR_HAS_LOCK | SPI_NOR_HAS_TB),
        .protocol = SPI_PROTOCOL_4S,
        .fixup = NULL_PTR,
        .init = gd25f64f_init,
    },
    {   .name = "gd25lq64", .id = {0xc8, 0x60, 0x17}, .id_len = 3, .sector_size = 4 * 1024, .n_sectors = 2048, .page_size = 256, \
        //.flash = (SECT_4K | SPI_NOR_DUAL_READ | SPI_NOR_QUAD_READ | SPI_NOR_HAS_LOCK | SPI_NOR_HAS_TB),
        .protocol = SPI_PROTOCOL_4S,
        .fixup = NULL_PTR,
        .init = gd25lq64_init,
    },
    {   .name = "en25qh32", .id = {0x1c, 0x70, 0x16}, .id_len = 3, .sector_size = 4 * 1024, .n_sectors = 1024, .page_size = 256, \
        //.flash = (SECT_4K | SPI_NOR_DUAL_READ | SPI_NOR_QUAD_READ | SPI_NOR_HAS_LOCK | SPI_NOR_HAS_TB),
        .protocol = SPI_PROTOCOL_4S,
        .fixup = NULL_PTR,
        .init = en25qh32_init,
    },
    {   .name = "w25q64jv", .id = {0xef, 0x40, 0x17}, .id_len = 3, .sector_size = 4 * 1024, .n_sectors = 2048, .page_size = 256, \
        //.flash = (SECT_4K | SPI_NOR_DUAL_READ | SPI_NOR_QUAD_READ | SPI_NOR_HAS_LOCK | SPI_NOR_HAS_TB),
        .protocol = SPI_PROTOCOL_4S,
        .fixup = NULL_PTR,
        .init = w25q64jv_init,
    },
};

#define FLS_STOP_SEC_CONST_UNSPECIFIED
#include "Fls_MemMap.h"

#define FLS_START_SEC_CODE
#include "Fls_MemMap.h"

static int spinor_read_reg(uint32 flash_type, uint8 opcode, uint8 *val, int len)
{
    // struct spi_mem_op op = SPINOR_READ_REG_OP(opcode, len, val);
    struct spi_mem_op op = FlsOps.read_reg;
    op.cmd.opcode = opcode;
    op.data.buf.in = val;
    op.data.nbytes = (uint32)len;

    return spi_mem_exec_op(flash_type, &op);
}

static int spinor_write_reg(uint32 flash_type, uint8 opcode, uint8 *buf, int len)
{
    struct spi_mem_op op = FlsOps.write_reg;
    op.cmd.opcode = opcode;
    op.data.buf.out = buf;
    op.data.nbytes = (uint32)len;

    return spi_mem_exec_op(flash_type, &op);
}

static int read_sr(uint32 flash_type, uint8 opcode, void *val)
{
    return spinor_read_reg(flash_type, opcode, val, 1);
}

static int write_sr(uint32 flash_type, uint8 opcode, uint8 val)
{
    return spinor_write_reg(flash_type, opcode, &val, 1);
}

int write_enable(uint32 flash_type)
{
    return spinor_write_reg(flash_type, ((spi_nor_volatile_write != 0U) ? SPINOR_OP_VOLATILE_WRITE : SPINOR_OP_WREN), NULL_PTR, 0);
}

int spinor_check_ready(uint32 flash_type)
{
    uint8 sr = 0;
    int ret;

    ret = read_sr(flash_type, SPINOR_OP_RDSR, &sr);
    if (ret < 0)
        return (int)FLS_INTERNAL_JOB_FAIL;

    if((sr & (uint8)SR_WIP) == 0U) { //PRQA S 2991, 2995
        return (int)FLS_INTERNAL_JOB_DONE;
    } else {
        Fls_DrvObj.timeOutVal --;
        if (Fls_DrvObj.timeOutVal == 0U)
            return (int)FLS_INTERNAL_JOB_FAIL;
        else
            return (int)FLS_INTERNAL_JOB_WAIT;
    }
}

int spinor_wait_till_ready(uint32 flash_type)
{
    long timeout = 100000; //MAX = 1600ms for 32K blk erase
    uint8 sr = 0;
    int ret;

    while (timeout != 0) {
        ret = read_sr(flash_type, SPINOR_OP_RDSR, &sr);
        if (ret < 0)
            return ret;

        if((sr & (uint8)SR_WIP) == 0U) //PRQA S 2991, 2995
            break;

        timeout--;
    }

    if(timeout <= 0) //PRQA S 2992, 2996
        return -1;

    return 0;
}

int spinor_read_data(uint32 flash_type, uint32 addr, uint32 len, uint8 *buf)
{
    struct spi_mem_op op = FlsOps.read_data;
    uint32 remaining = len;
    int ret;

    op.addr.val = addr;
    op.data.buf.in = buf;

    while (remaining != 0U) {
        op.data.nbytes = remaining;
        ret = spi_mem_adjust_op_size(&op);
        if (ret != 0)
            return ret;

        ret = spi_mem_exec_op(flash_type, &op);
        if (ret != 0)
        {
            //trace(NOR, NOR_READ_DATA_FAIL);
            return ret;
        }

        op.addr.val += op.data.nbytes;
        remaining -= op.data.nbytes;
        op.data.buf.in = (void *)((uint8 *)op.data.buf.in + op.data.nbytes);
    }

    return (int)len;
}

static int spinor_read_id(uint32 flash_type, uint8 *buf)
{
    struct spi_mem_op op = SPINOR_RDID_OP(buf, SPINOR_MAX_ID_LEN); //PRQA S 3432
    return spi_mem_exec_op(flash_type, &op);
}

#if 0
static int write_disable(uint32 flash_type)
{
    return spinor_write_reg(flash_type, SPINOR_OP_WRDI, NULL_PTR, 0);
}
#endif

int spinor_write_data(uint32 flash_type, uint32 addr, uint32 len, const uint8 *buf)
{
    int ret;
    struct spi_mem_op op = FlsOps.write_data;

    op.data.nbytes = len;
    ret = spi_mem_adjust_op_size(&op);
    if (ret != 0)
        return ret;

    op.addr.val = addr;
    op.data.buf.out = buf;
    op.data.nbytes = len < op.data.nbytes ? len : op.data.nbytes;

    ret = spi_mem_exec_op(flash_type, &op);
    if (ret != 0)
        return ret;

    return (int)op.data.nbytes;
}

int spinor_erase_sector(uint32 flash_type, uint32 addr)
{
    struct spi_mem_op op = FlsOps.block_erase;
    op.addr.val = addr;

    return spi_mem_exec_op(flash_type, &op);
}

int spinor_reset(uint32 flash_type)
{
    int ret;
    ret = spinor_write_reg(flash_type, SPINOR_OP_RSTEN, NULL_PTR, 0);
    if (ret < 0)
        return ret;
    ret = spinor_write_reg(flash_type, SPINOR_OP_RESET, NULL_PTR, 0);
    if (ret < 0)
        return ret;

    /* bug fix: RESET cmd needs an recover time */
    Mcal_DelayUs(100);

    return 0;
}

int spinor_quad_enable(uint32 flash_type, uint8 enable)
{
    int ret;
    uint8 val = 0U;

    (void)write_enable(flash_type);
    ret = read_sr(flash_type, spinor_qe_rdsr, &val);
    if (ret < 0)
        return ret;

    if (enable != (uint8)0U) {
        if ((val & ((uint8)1U << spinor_qe_bit)) != (uint8)0U) //PRQA S 2992, 2996
            return 0;
        val |= (uint8)1U << spinor_qe_bit; //PRQA S 2986
    } else {
        if ((val & ((uint8)1U << spinor_qe_bit)) == (uint8)0U) //PRQA S 2991, 2995
            return 0;
        val &= ~((uint8)1U << spinor_qe_bit);
    }

    (void)write_sr(flash_type, spinor_qe_wrsr, val);
    ret = spinor_wait_till_ready(flash_type);
    if (ret != 0)
        return ret;

    return 0;
}
//gd25lq
static int gd25lq64_quad_enable(uint32 flash_type, uint8 enable)
{
    int ret;
    uint8 val[2] = {0U, 0U};

    (void)write_enable(flash_type);
    ret = read_sr(flash_type, (uint8)0x05U, &val[0]);
    if (ret < 0)
        return ret;

    ret = read_sr(flash_type, spinor_qe_rdsr, &val[1]);
    if (ret < 0)
        return ret;

    if (enable != (uint8)0U) {
        if ((val[1] & ((uint8)1U << spinor_qe_bit)) != (uint8)0U) //PRQA S 2992, 2996
            return 0;
        val[1] |= (uint8)1U << spinor_qe_bit; //PRQA S 2986
    } else {
        if ((val[1] & ((uint8)1U << spinor_qe_bit)) == (uint8)0U) //PRQA S 2991, 2995
            return 0;
        val[1] &= ~((uint8)1U << spinor_qe_bit);
    }
    (void)spinor_write_reg(flash_type, (uint8)0x01U, val, 2);
    ret = spinor_wait_till_ready(flash_type);
    if (ret != 0)
        return ret;

    return 0;
}

static const struct flash_info * spinor_check_id(Ospi_FlsOps* nor_ops)
{
    uint32 chipIndex = nor_ops->chipIndex;
    uint8 *detectId = nor_ops->id;
    int ret;

    if (chipIndex > sizeof(spi_nor_ids)) {
        //Qspi_Print("unknown chip index %d, spi_nor_ids num %d\r\n",
        //      chipIndex, sizeof(spi_nor_ids));
        return NULL_PTR;
    }

    ret = ax_memcmp(spi_nor_ids[chipIndex].id, detectId, spi_nor_ids[chipIndex].id_len);
    if(ret != 0) {
        //Qspi_Print("unknown chip id %02x %02x %02x\r\n",
        //      detectId[0], detectId[1], detectId[2]);
        return NULL_PTR;
    }

    return &spi_nor_ids[chipIndex];
}

static int w25q128_init(Ospi_FlsOps* nor_ops, Ospi_Object *ospiObj)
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
            ret = spinor_quad_enable(nor_ops->flash_type, 1);
            if(ret == 0) {
                nor_ops->protocol = SPI_PROTOCOL_4S;
            }
            break;
        case OSPI_OCTAL_MODE:
            Qspi_Print("unsupport octal io mode\n");
            ret = -1;
            break;
        default:
            Qspi_Print("Invalid io mode\n");
            ret = -1;
            break;
    }
    return ret;
}

static int gd25f64f_init(Ospi_FlsOps* nor_ops, Ospi_Object *ospiObj)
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
            /* The Quad Enable (QE) bit of the GD25 is permanently enabled. */
            nor_ops->protocol = SPI_PROTOCOL_4S;
            break;
        case OSPI_OCTAL_MODE:
            Qspi_Print("unsupport octal io mode\n");
            ret = -1;
            break;
        default:
            Qspi_Print("Invalid io mode\n");
            ret = -1;
            break;
    }
    return ret;
}

static int gd25lq64_init(Ospi_FlsOps* nor_ops, Ospi_Object *ospiObj)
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
            ret = gd25lq64_quad_enable(nor_ops->flash_type, 1);
            if(ret == 0) {
                nor_ops->protocol = SPI_PROTOCOL_4S;
            }
            break;
        case OSPI_OCTAL_MODE:
            Qspi_Print("unsupport octal io mode\n");
            ret = -1;
            break;
        default:
            Qspi_Print("Invalid io mode\n");
            ret = -1;
            break;
    }
    return ret;
}

static int en25qh32_init(Ospi_FlsOps* nor_ops, Ospi_Object *ospiObj)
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
            /* The Quad Enable (QE) bit of the GD25 is permanently enabled. */
            nor_ops->protocol = SPI_PROTOCOL_4S;
            break;
        case OSPI_OCTAL_MODE:
            Qspi_Print("unsupport octal io mode\n");
            ret = -1;
            break;
        default:
            Qspi_Print("Invalid io mode\n");
            ret = -1;
            break;
    }
    return ret;
}

static int w25q64jv_init(Ospi_FlsOps* nor_ops, Ospi_Object *ospiObj)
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
            ret = spinor_quad_enable(nor_ops->flash_type, 1);
            if(ret == 0) {
                nor_ops->protocol = SPI_PROTOCOL_4S;
            }
            break;
        case OSPI_OCTAL_MODE:
            Qspi_Print("unsupport octal io mode\n");
            ret = -1;
            break;
        default:
            Qspi_Print("Invalid io mode\n");
            ret = -1;
            break;
    }
    return ret;
}

int spi_nor_init(Ospi_FlsOps* nor_ops, Ospi_Object *ospiObj)
{
    int ret;
    const struct flash_info *flsinfo = NULL_PTR;

    /* Reset SPI protocol for all commands. */
    nor_ops->protocol = SPI_PROTOCOL_1S;
    nor_ops->read_reg = SPINOR_READ_REG_OP(0, 1, 0); //PRQA S 3432
    nor_ops->write_reg = SPINOR_WRITE_REG_OP(0, 1, 0); //PRQA S 3432
    nor_ops->block_erase = SPINOR_BLK_ERASE_OP(0); //PRQA S 3432
    nor_ops->read_data = SPINOR_READ_DATA_OP(0, 0, 0); //PRQA S 3432
    nor_ops->write_data = SPINOR_PROG_LOAD(0, 0, 0); //PRQA S 3432
    spinor.flash_type = nor_ops->flash_type;

    ret = spinor_reset(nor_ops->flash_type);
    if (ret < 0)
    {
        Qspi_Print("spinor_reset error ret %d\r\n", ret);
        return ret;
    }

    ret = spinor_read_id(nor_ops->flash_type, nor_ops->id);
    if (ret < 0)
    {
        Qspi_Print("spinor_read_id error ret %d\r\n", ret);
        return ret;
    }
    Qspi_Print("spinor_read_id list %x %x %x\r\n", nor_ops->id[0], nor_ops->id[1], nor_ops->id[2]);

    flsinfo = spinor_check_id(nor_ops);
    if (flsinfo == NULL_PTR)
    {
        //Qspi_Print("spinor_check_id error\r\n");
        return -1;
    }
    (void)ax_memcpy(spinor.id, nor_ops->id, SPINOR_MAX_ID_LEN);

    if (flsinfo->init != NULL_PTR) {
        ret = flsinfo->init(nor_ops, ospiObj);
        if (ret < 0)
        {
            Qspi_Print("%s init error\r\n", flsinfo->name);
            return ret;
        }
    }

    spinor.blocknum = flsinfo->n_sectors;
    spinor.erasesize = flsinfo->sector_size;
    spinor.pagesize = flsinfo->page_size;
    nor_ops->priv = (void *)&spinor;

    if (nor_ops->protocol == flsinfo->protocol) {
        nor_ops->read_reg = SPINOR_READ_REG_OP(0, 1, 0); //PRQA S 3432
        nor_ops->write_reg = SPINOR_WRITE_REG_OP(0, 1, 0); //PRQA S 3432
        nor_ops->block_erase = SPINOR_BLK_ERASE_OP(0); //PRQA S 3432
        nor_ops->read_data = SPINOR_READ_DATA_OP_X4(0, 0, 0); //PRQA S 3432
        nor_ops->write_data = SPINOR_PROG_LOAD_X4(0, 0, 0); //PRQA S 3432
    }

#if (STD_ON == FLS_CUSTOM_BLOCK_ERASE_EN)
    spinor.blocknum = spinor.blocknum / (FLS_CUSTOM_BLOCK_ERASE_SIZE / spinor.erasesize);
    spinor.erasesize = FLS_CUSTOM_BLOCK_ERASE_SIZE;
    nor_ops->block_erase = SPINOR_BLK_ERASE_OP_EX(FLS_CUSTOM_BLOCK_ERASE_CMD, 0);
#endif

    if (flsinfo->fixup != NULL_PTR) {
        ret = flsinfo->fixup(nor_ops, ospiObj);
        if (ret < 0)
        {
            Qspi_Print("%s fixup error\r\n", flsinfo->name);
            return ret;
        }
    }

    return (ret);
}

int spi_nor_deinit(Ospi_FlsOps* nor_ops)
{
    int ret;

    /* Reset flash */
    ret = spinor_reset(nor_ops->flash_type);
    if (ret < 0)
    {
        Qspi_Print("spinor_reset error ret %d\r\n", ret);
        return ret;
    }
    ax_memset(&spinor, 0, sizeof(spinor));
    return (ret);
}

#define FLS_STOP_SEC_CODE
#include "Fls_MemMap.h"
#endif /* #if defined(FLS_NORFLASH_DRIVER) */