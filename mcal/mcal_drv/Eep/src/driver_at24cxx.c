/**
 * Copyright (c) 2015 - present LibDriver All rights reserved
 *
 * The MIT License (MIT)
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 * @file      driver_at24cxx.c
 * @brief     driver at24cxx source file
 * @version   2.0.0
 * @author    Shifeng Li
 * @date      2021-02-17
 *
 * <h3>history</h3>
 * <table>
 * <tr><th>Date        <th>Version  <th>Author      <th>Description
 * <tr><td>2021/02/17  <td>2.0      <td>Shifeng Li  <td>format the code
 * <tr><td>2020/10/15  <td>1.0      <td>Shifeng Li  <td>first upload
 * </table>
 */

#include "driver_at24cxx.h"
#include "McalLib.h"
#include "Eep_Cfg.h"
#include "I2C.h"
/**
 * @brief chip information definition
 */
#define CHIP_NAME                 "Microchip AT24CXX"       /**< chip name */
#define MANUFACTURER_NAME         "Microchip"               /**< manufacturer name */
#define SUPPLY_VOLTAGE_MIN        1.7f                      /**< chip min supply voltage */
#define SUPPLY_VOLTAGE_MAX        5.5f                      /**< chip max supply voltage */
#define MAX_CURRENT               5.0f                      /**< chip max current */
#define TEMPERATURE_MIN           -40.0f                    /**< chip min operating temperature */
#define TEMPERATURE_MAX           85.0f                     /**< chip max operating temperature */
#define DRIVER_VERSION            2000                      /**< driver version */

/**
 * @brief     initialize the chip
 * @param[in] *handle pointer to an at24cxx handle structure
 * @return    status code
 *            - 0 success
 *            - 1 iic initialization failed
 *            - 2 handle is NULL_PTR
 *            - 3 linked functions is NULL_PTR
 * @note      none
 */
uint8 at24cxx_init(at24cxx_handle_t *handle)
{
    if (handle == NULL_PTR)                                                        /* check handle */
    {
        return 2;                                                              /* return error */
    }
    if (handle->debug_print == NULL_PTR)                                           /* check debug_print */
    {
        return 3;                                                              /* return error */
    }
    // if (handle->iic_init == NULL_PTR)                                              /* check iic_init */
    // {
        // handle->debug_print("at24cxx: iic_init is NULL_PTR.\n");                   /* iic_init is NULL_PTR */

    //     return 3;                                                              /* return error */
    // }
    // if (handle->iic_deinit == NULL_PTR)                                            /* check iic_deinit */
    // {
    //     handle->debug_print("at24cxx: iic_deinit is NULL_PTR.\n");                 /* iic_deinit is NULL_PTR */

    //     return 3;                                                              /* return error */
    // }

    if (handle->iic_read_address16 == NULL_PTR)                                    /* check iic_read_address16 */
    {
        handle->debug_print("at24cxx: iic_read_address16 is NULL_PTR.\n");         /* iic_read_address16 is NULL_PTR */

        return 3;                                                              /* return error */
    }
    if (handle->iic_write_address16 == NULL_PTR)                                   /* check iic_write_address16 */
    {
        handle->debug_print("at24cxx: iic_write_address16 is NULL_PTR.\n");        /* iic_write_address16 is NULL_PTR */

        return 3;                                                              /* return error */
    }
    // if (handle->delay_ms == NULL_PTR)                                              /* check delay_ms */
    // {
    //     handle->debug_print("at24cxx: delay_ms is NULL_PTR.\n");                   /* delay_ms is NULL_PTR */

    //     return 3;                                                              /* return error */
    // }
    //NOT NEED i2c_init in EEPROM Drv
    // if (handle->iic_init() != 0)                                               /* iic init */
    // {
    //     handle->debug_print("at24cxx: iic init failed.\n");                    /* iic init failed */

    //     return 1;                                                              /* return error */
    // }
    handle->inited = 1;                                                        /* flag finish initialization */

    return 0;                                                                  /* success return 0 */
}

/**
 * @brief     close the chip
 * @param[in] *handle pointer to an at24cxx handle structure
 * @return    status code
 *            - 0 success
 *            - 1 iic deinit failed
 *            - 2 handle is NULL_PTR
 *            - 3 handle is not initialized
 * @note      none
 */
uint8 at24cxx_deinit(at24cxx_handle_t *handle)
{
    if (handle == NULL_PTR)                                              /* check handle */
    {
        return 2;                                                    /* return error */
    }
    if (handle->inited != 1)                                         /* check handle initialization */
    {
        return 3;                                                    /* return error */
    }

    // if (handle->iic_deinit() != 0)                                   /* iic deinit */
    // {
    //     handle->debug_print("at24cxx: iic deinit failed.\n");        /* iic deinit failed */

    //     return 1;                                                    /* return error */
    // }
    handle->inited = 0;                                              /* flag close */

    return 0;                                                        /* success return 0 */
}

/**
 * @brief     set the chip type
 * @param[in] *handle pointer to an at24cxx handle structure
 * @param[in] type chip type
 * @return    status code
 *            - 0 success
 *            - 2 handle is NULL_PTR
 * @note      none
 */
uint8 at24cxx_set_type(at24cxx_handle_t *handle, at24cxx_t type)
{
    if (handle == NULL_PTR)                 /* check handle */
    {
        return 2;                       /* return error */
    }

    handle->id = (uint32)type;        /* set id */

    return 0;                           /* success return 0 */
}

/**
 * @brief      get the chip type
 * @param[in]  *handle pointer to an at24cxx handle structure
 * @param[out] *type pointer to a chip type buffer
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL_PTR
 * @note       none
 */
uint8 at24cxx_get_type(at24cxx_handle_t *handle, at24cxx_t *type)
{
    if (handle == NULL_PTR)                     /* check handle */
    {
        return 2;                           /* return error */
    }

    *type = (at24cxx_t)(handle->id);        /* get id */

    return 0;                               /* success return 0 */
}

/**
 * @brief     set the chip address pin
 * @param[in] *handle pointer to an at24cxx handle structure
 * @param[in] addr_pin chip address pin
 * @return    status code
 *            - 0 success
 *            - 2 handle is NULL_PTR
 * @note      none
 */
uint8 at24cxx_set_addr_pin(at24cxx_handle_t *handle, at24cxx_address_t addr_pin)
{
    if (handle == NULL_PTR)                       /* check handle */
    {
        return 2;                             /* return error */
    }

    handle->iic_addr = 0xA0;                  /* set iic addr */
    handle->iic_addr |= addr_pin << 1;        /* set iic address */

    return 0;                                 /* success return 0 */
}

/**
 * @brief      get the chip address pin
 * @param[in]  *handle pointer to an at24cxx handle structure
 * @param[out] *addr_pin pointer to a chip address pin
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL_PTR
 * @note       none
 */
uint8 at24cxx_get_addr_pin(at24cxx_handle_t *handle, at24cxx_address_t *addr_pin)
{
    if (handle == NULL_PTR)                                                        /* check handle */
    {
        return 2;                                                              /* return error */
    }

    *addr_pin = (at24cxx_address_t)((handle->iic_addr & (~0xA0)) >> 1);        /* get iic address */

    return 0;                                                                  /* success return 0 */
}

/**
 * @brief      read bytes from the chip
 * @param[in]  *handle pointer to an at24cxx handle structure
 * @param[in]  address register address
 * @param[out] *buf pointer to a data buffer
 * @param[in]  len buffer length
 * @return     status code
 *             - 0 success
 *             - 1 read data failed
 *             - 2 handle is NULL_PTR
 *             - 3 handle is not initialized
 *             - 4 end address is over the max address
 * @note       none
 */
uint8 at24cxx_read(at24cxx_handle_t *handle, uint32 address, uint8 *buf, uint16 len)
{
    uint8 page_remain;

    if (handle == NULL_PTR)                                                                                      /* check handle */
    {
        return 2;                                                                                            /* return error */
    }
    if (handle->inited != 1)                                                                                 /* check handle initialization */
    {
        return 3;                                                                                            /* return error */
    }

    if ((address + len) > handle->id)                                                                        /* check length */
    {
        handle->debug_print("at24cxx: read out of range.\n");                                                /* read out of range */

        return 4;                                                                                            /* return error */
    }
    // one I2C write is limited to 8 bytes data payload
    page_remain = (uint8)(EEP_ONCE_I2C_RW_DATA_BYTE_NUM - address % EEP_ONCE_I2C_RW_DATA_BYTE_NUM);                                                                /* get page remain */
    if (len <= page_remain)                                                                                  /* page remain */
    {
        page_remain = (uint8)len;                                                                          /* set page remain */
    }
    if (handle->id > (uint32)AT24C16)                                                                      /* choose id to set different address */
    {
        while (1)
        {
            if (handle->iic_read_address16((uint8)(handle->iic_addr + ((address / 65536) << 1)),
                                           address % 65536, buf,
                                           page_remain) != 0)                                                /* read page */
            {
                handle->debug_print("at24cxx: read failed.\n");                                              /* read failed */

                return 1;                                                                                    /* return error */
            }
            if (page_remain == len)                                                                          /* check break */
            {
                break;                                                                                       /* break loop */
            }
            else
            {
                address += page_remain;                                                                      /* address increase */
                buf += page_remain;                                                                          /* buffer point increase */
                len -= page_remain;                                                                          /* length decrease */
                if (len < 8)                                                                                 /* check length */
                {
                    page_remain = (uint8)len;                                                              /* set the reset length */
                }
                else
                {
                    page_remain = 8;                                                                         /* set page */
                }
            }
        }
    }

    return 0;                                                                                                /* success return 0 */
}

/**
 * @brief     write bytes to the chip on one page (<= 128 Byte)
 * @param[in] *handle pointer to an at24cxx handle structure
 * @param[in] address register address
 * @param[in] *buf pointer to a data buffer
 * @param[in] len buffer length
 * @return    status code
 *            - 0 success
 *            - 1 write data failed
 *            - 2 handle is NULL_PTR
 *            - 3 handle is not initialized
 *            - 4 end address is over the max address
 * @note      none
 */
uint8 at24cxx_write(at24cxx_handle_t *handle, uint32 address, uint8 *buf, uint16 len)
{
    uint8 page_remain;

    if (handle == NULL_PTR)                                                                                       /* check handle */
    {
        return 2;                                                                                             /* return error */
    }
    if (handle->inited != 1)                                                                                  /* check handle initialization */
    {
        return 3;                                                                                             /* return error */
    }

    if ((address + len) > handle->id)                                                                         /* check length */
    {
        handle->debug_print("at24cxx: write out of range.\n");                                                /* write out of range */

        return 4;                                                                                             /* return error */
    }
    // one I2C write is limited to 8 bytes data payload
    page_remain = (uint8)(EEP_ONCE_I2C_RW_DATA_BYTE_NUM - address % EEP_ONCE_I2C_RW_DATA_BYTE_NUM);                                                                 /* set page remain */
    if (len <= page_remain)                                                                                   /* check length */
    {
        page_remain = (uint8)len;                                                                           /* set page remain */
    }
    if (handle->id > (uint32)AT24C16)                                                                       /* check id */
    {
        while (1)
        {
            if (handle->iic_write_address16((uint8)(handle->iic_addr + ((address / 65536) << 1)),
                                            address % 65536, buf,
                                            page_remain) != 0)                                                /* write page */
            {
                handle->debug_print("at24cxx: write failed.\n");                                              /* write failed */

                return 1;                                                                                     /* return error */
            }
            // handle->delay_ms(6);                                                                              /* wait 6 ms */
            if (page_remain == len)                                                                           /* check break */
            {
                break;                                                                                        /* break */
            }
            else
            {
                address += page_remain;                                                                       /* address increase */
                buf += page_remain;                                                                           /* buffer point increase */
                len -= page_remain;                                                                           /* length decrease */
                if (len < 8)                                                                                  /* check length */
                {
                    page_remain = (uint8)len;                                                               /* set the rest length */
                }
                else
                {
                    page_remain = 8;                                                                          /* set page */
                }
            }
        }
    }

    return 0;                                                                                                 /* success return 0 */
}

/**
 * @brief      get chip's information
 * @param[out] *info pointer to an at24cxx info structure
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL_PTR
 * @note       none
 */
uint8 at24cxx_info(at24cxx_info_t *info)
{
    if (info == NULL_PTR)                                               /* check handle */
    {
        return 2;                                                   /* return error */
    }

    ax_memset(info, 0, sizeof(at24cxx_info_t));                        /* initialize at24cxx info structure */
    strncpy(info->chip_name, CHIP_NAME, 32);                        /* copy chip name */
    strncpy(info->manufacturer_name, MANUFACTURER_NAME, 32);        /* copy manufacturer name */
    strncpy(info->interface, "IIC", 8);                             /* copy interface name */
    info->supply_voltage_min_v = SUPPLY_VOLTAGE_MIN;                /* set minimal supply voltage */
    info->supply_voltage_max_v = SUPPLY_VOLTAGE_MAX;                /* set maximum supply voltage */
    info->max_current_ma = MAX_CURRENT;                             /* set maximum current */
    info->temperature_max = TEMPERATURE_MAX;                        /* set minimal temperature */
    info->temperature_min = TEMPERATURE_MIN;                        /* set maximum temperature */
    info->driver_version = DRIVER_VERSION;                          /* set driver version */

    return 0;                                                       /* success return 0 */
}


/*==================================================================================================
*                              AUTOSAR EEP DRIVER ADAPTER
==================================================================================================*/
static at24cxx_handle_t Eep_sAt24cxxHandle;

static uint8 Eep_At24cxxI2cRead(uint8 deviceAddress,
                                uint16 registerAddress,
                                uint8 *dataBufferPtr,
                                uint16 length)
{
    uint8 registerBuffer[2];

    registerBuffer[0] = (uint8)(registerAddress >> 8U);
    registerBuffer[1] = (uint8)(registerAddress & 0xFFU);

    return I2C_Mainfunction_Read(EEP_I2C_CHANNEL_INDEX,
                                 deviceAddress,
                                 registerBuffer,
                                 2U,
                                 dataBufferPtr,
                                 length,
                                 NULL_PTR);
}

static uint8 Eep_At24cxxI2cWrite(uint8 deviceAddress,
                                 uint16 registerAddress,
                                 uint8 *dataBufferPtr,
                                 uint16 length)
{
    uint8 sendBuffer[2U + EEP_ONCE_I2C_RW_DATA_BYTE_NUM];

    if (length > (uint16)EEP_ONCE_I2C_RW_DATA_BYTE_NUM)
    {
        return 1U;
    }

    sendBuffer[0] = (uint8)(registerAddress >> 8U);
    sendBuffer[1] = (uint8)(registerAddress & 0xFFU);
    (void)ax_memcpy(&sendBuffer[2], dataBufferPtr, length);

    return I2C_Mainfunction_Write(EEP_I2C_CHANNEL_INDEX,
                                  deviceAddress,
                                  sendBuffer,
                                  (uint16)(length + 2U),
                                  NULL_PTR);
}

static Eep_Eeprom_ReturnType Eep_At24cxxInit(void)
{
    uint8 result;

    DRIVER_AT24CXX_LINK_INIT(&Eep_sAt24cxxHandle, at24cxx_handle_t);
    Eep_sAt24cxxHandle.iic_addr = EEP_I2C_DEVICE_ADDR;
    DRIVER_AT24CXX_LINK_IIC_READ_ADDRESS16(&Eep_sAt24cxxHandle, Eep_At24cxxI2cRead);
    DRIVER_AT24CXX_LINK_IIC_WRITE_ADDRESS16(&Eep_sAt24cxxHandle, Eep_At24cxxI2cWrite);
    DRIVER_AT24CXX_LINK_DEBUG_PRINT(&Eep_sAt24cxxHandle, Mcal_Printf);

    (void)at24cxx_set_type(&Eep_sAt24cxxHandle, (at24cxx_t)EEP_TOTAL_SIZE);
    result = at24cxx_init(&Eep_sAt24cxxHandle);

    return (0U == result) ? EEPROM_E_OK : EEPROM_E_FAILED;
}

static Eep_Eeprom_ReturnType Eep_At24cxxRead(Eep_AddressType address,
                                              uint8 *dataBufferPtr,
                                              Eep_LengthType length)
{
    uint8 result;

    if ((NULL_PTR == dataBufferPtr) || (0UL == length) || (length > 0xFFFFUL))
    {
        return EEPROM_E_FAILED;
    }

    result = at24cxx_read(&Eep_sAt24cxxHandle,
                          address,
                          dataBufferPtr,
                          (uint16)length);
    return (0U == result) ? EEPROM_E_OK : EEPROM_E_FAILED;
}

static Eep_Eeprom_ReturnType Eep_At24cxxWrite(Eep_AddressType address,
                                               const uint8 *dataBufferPtr,
                                               Eep_LengthType length)
{
    uint8 result;
    uint8 readBackValue;
    uint32 pollCount;

    if ((NULL_PTR == dataBufferPtr) || (0UL == length) || (length > 0xFFFFUL))
    {
        return EEPROM_E_FAILED;
    }

    result = at24cxx_write(&Eep_sAt24cxxHandle,
                           address,
                           (uint8 *)dataBufferPtr,
                           (uint16)length);
    if (0U != result)
    {
        return EEPROM_E_FAILED;
    }

    /* Bounded ACK polling for the EEPROM internal write cycle. */
    for (pollCount = 0UL; pollCount < EEP_I2C_STATUS_POLL_LIMIT; pollCount++)
    {
        result = at24cxx_read(&Eep_sAt24cxxHandle, address, &readBackValue, 1U);
        if (0U == result)
        {
            return EEPROM_E_OK;
        }
    }

    return EEPROM_E_FAILED;
}

const Eep_DriverApiType Eep_I2CDriverApi =
{
    .init = Eep_At24cxxInit,
    .read = Eep_At24cxxRead,
    .write = Eep_At24cxxWrite
};
