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
#ifndef __SPI_MEM_H__
#define __SPI_MEM_H__

#include "Std_Types.h"
#include "McalLib.h"

#define QSPI_PRINT_DEBUG 0
#if (1 == QSPI_PRINT_DEBUG)
#define Qspi_Print(format, ...) printf(format, ##__VA_ARGS__)
#else
#define Qspi_Print(format, ...)
#endif

#define SPI_MEM_OP_DTR .dtr = 1

#define SPI_MEM_OP_CMD(__opcode, __buswidth)            \
    {                           \
        .buswidth = __buswidth,             \
        .opcode = __opcode,             \
        .nbytes = 1,                \
        .dtr = 0,               \
    }

#define SPI_MEM_OP_EXT_CMD(__nbytes, __opcode, __buswidth, ...) \
    {                           \
        .buswidth = __buswidth,             \
        .opcode = __opcode,             \
        .nbytes = __nbytes,             \
        __VA_ARGS__                 \
    }

#define SPI_MEM_OP_ADDR(__nbytes, __val, __buswidth)        \
    {                           \
        .nbytes = __nbytes,             \
        .val = __val,                   \
        .buswidth = __buswidth,             \
        .dtr = 0,               \
    }

#define SPI_MEM_OP_EXT_ADDR(__nbytes, __val, __buswidth, ...)   \
    {                           \
        .nbytes = __nbytes,             \
        .val = __val,                   \
        .buswidth = __buswidth,             \
        __VA_ARGS__                 \
    }

#define SPI_MEM_OP_NO_ADDR  SPI_MEM_OP_ADDR(0, 0, 0)

#define SPI_MEM_OP_DUMMY(__nbytes, __buswidth)          \
    {                           \
        .nbytes = __nbytes,             \
        .buswidth = __buswidth,             \
        .dtr = 0,               \
    }

#define SPI_MEM_OP_EXT_DUMMY(__nbytes, __buswidth, ...)     \
    {                           \
        .nbytes = __nbytes,             \
        .buswidth = __buswidth,             \
        __VA_ARGS__                 \
    }

#define SPI_MEM_OP_NO_DUMMY SPI_MEM_OP_DUMMY(0, 0)

#define SPI_MEM_OP_DATA_IN(__nbytes, __buf, __buswidth)     \
    {                           \
        .dir = SPI_MEM_DATA_IN,             \
        .nbytes = __nbytes,             \
        .buf.in = __buf,                \
        .buswidth = __buswidth,             \
        .dtr = 0,               \
    }

#define SPI_MEM_OP_EXT_DATA_IN(__nbytes, __buf, __buswidth, ...)    \
    {                           \
        .dir = SPI_MEM_DATA_IN,             \
        .nbytes = __nbytes,             \
        .buf.in = __buf,                \
        .buswidth = __buswidth,             \
        __VA_ARGS__                 \
    }

#define SPI_MEM_OP_DATA_OUT(__nbytes, __buf, __buswidth)    \
    {                           \
        .dir = SPI_MEM_DATA_OUT,            \
        .nbytes = __nbytes,             \
        .buf.out = __buf,               \
        .buswidth = __buswidth,             \
        .dtr = 0,               \
    }

#define SPI_MEM_OP_EXT_DATA_OUT(__nbytes, __buf, __buswidth, ...)   \
    {                           \
        .dir = SPI_MEM_DATA_OUT,            \
        .nbytes = __nbytes,             \
        .buf.out = __buf,               \
        .buswidth = __buswidth,             \
        __VA_ARGS__                 \
    }

#define SPI_MEM_OP_NO_DATA  SPI_MEM_OP_DATA_OUT(0, 0, 0)

/**
 * enum spi_mem_data_dir - describes the direction of a SPI memory data
 *             transfer from the controller perspective
 * @SPI_MEM_NO_DATA: no data transferred
 * @SPI_MEM_DATA_IN: data coming from the SPI memory
 * @SPI_MEM_DATA_OUT: data sent the SPI memory
 */
enum spi_mem_data_dir {
    SPI_MEM_NO_DATA,
    SPI_MEM_DATA_IN,
    SPI_MEM_DATA_OUT,
};

/**
 * struct spi_mem_op - describes a SPI memory operation
 * @cmd.buswidth: number of IO lines used to transmit the command
 * @cmd.opcode: operation opcode
 * @addr.nbytes: number of address bytes to send. Can be zero if the operation
 *       does not need to send an address
 * @addr.buswidth: number of IO lines used to transmit the address cycles
 * @addr.val: address value. This value is always sent MSB first on the bus.
 *        Note that only @addr.nbytes are taken into account in this
 *        address value, so users should make sure the value fits in the
 *        assigned number of bytes.
 * @dummy.nbytes: number of dummy bytes to send after an opcode or address. Can
 *        be zero if the operation does not require dummy bytes
 * @dummy.buswidth: number of IO lanes used to transmit the dummy bytes
 * @data.buswidth: number of IO lanes used to send/receive the data
 * @data.dir: direction of the transfer
 * @data.buf.in: input buffer
 * @data.buf.out: output buffer
 */
struct spi_mem_op {
    struct {
        uint8 nbytes;
        uint8 buswidth;
        unsigned int dtr : 1;
        uint16 opcode;
    } cmd;

    struct {
        uint8 nbytes;
        uint8 buswidth;
        unsigned int dtr : 1;
        uint32 val;
    } addr;

    struct {
        uint8 nbytes;
        uint8 buswidth;
        unsigned int dtr;
    } dummy;

    struct {
        uint8 buswidth;
        unsigned int dtr : 1;
        enum spi_mem_data_dir dir;
        unsigned int nbytes;
        /* buf.{in,out} must be DMA-able. */
        union {
            void *in;
            const void *out;
        } buf;
    } data;
};

#define CMD_BYTEORDER_CONVERT       BIT(31)
#define DATA_BYTEORDER_CONVERT      BIT(30)
#define SPINAND_HAS_OCTAL_DTR_3ADDR_BIT BIT(29) // W35N04JW need



#define SPI_MEM_OP(__cmd, __addr, __dummy, __data)      \
    (struct spi_mem_op) {\
        .cmd = __cmd,                   \
        .addr = __addr,                 \
        .dummy = __dummy,               \
        .data = __data,                 \
    }

#define SPINOR_MAX_ID_LEN       4U //*max id length must be align 4bytes*/

enum spi_protocol {
    SPI_PROTOCOL_1S,
    SPI_PROTOCOL_2S,
    SPI_PROTOCOL_4S,
    SPI_PROTOCOL_8S,
    SPI_PROTOCOL_8D,
};

typedef struct {
    uint32 flash_type;
    uint32 chipIndex;
    uint8 id[SPINOR_MAX_ID_LEN];
    struct spi_mem_op read_reg;
    struct spi_mem_op write_reg;
    struct spi_mem_op block_erase;
    struct spi_mem_op read_data;
    struct spi_mem_op write_data;
    enum spi_protocol protocol;
    void *priv;
} Ospi_FlsOps;

typedef enum
{
    OSPI_DEFT_MODE = 0U,
    /**< standard spi mode*/
    OSPI_DUAL_MODE,
    /**< dual spi mode */
    OSPI_QUAD_MODE,
    /**< quad spi mode */
    OSPI_OCTAL_MODE,
    /**< octal spi mode */
} Ospi_IoMode;

typedef struct Ospi_Object_s {
    void            *hwi;
    /**< Hardware interrupt object */
    uint32          waitTimeout;
    /**< Wait time out */
    Ospi_IoMode     ioMode;
    /**< Number of transfer Lines */
    uint32          rdDummyClks; //nouse
    /**< Number of dummy clock cycles for read op */
    uint32          intrPollMode; //nouse
    /**< Interrupt or polling mode */
    uint32          flash_type;

    uint32          Ospi_clk;

    uint8           cmdConvert;

    uint8           dataConvert;

    uint8           csGpioGroup;

    uint8           csGpioOffset;

    uint8           rxds_en;
    /**< flag to indicate whether RXDS is enabled or not */
    uint8           rxds_revert_en;
    /**< flag to indicate whether RXDS revert is enabled or not */
    uint8           rxds_sample_delay;
    /**< RXDS sample delay, 0-127 */
    uint8           mainOspiClkSrc;
    /**< flash clock source */
    boolean         isOpen;
    /**< flag to indicate module is open */

} Ospi_Object;

#endif  // __SPI_MEM_H__
