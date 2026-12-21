/**
*   @file    driver_25LCxx.c
*   @brief   25LCxx-compatible SPI EEPROM driver example.
*   @details Uses one AUTOSAR Spi channel/sequence per complete EEPROM transaction.
*/

#include "driver_25LCxx.h"
#include "Eep_Cfg.h"
#include "Spi.h"

#define EEP_25LCXX_ADDRESS_LENGTH          2UL
#define EEP_25LCXX_COMMAND_LENGTH          (1UL + EEP_25LCXX_ADDRESS_LENGTH)
#define EEP_25LCXX_BUFFER_LENGTH           (EEP_25LCXX_COMMAND_LENGTH + EEP_PAGE_SIZE)

static uint8 Eep_au8SpiTxBuffer[EEP_25LCXX_BUFFER_LENGTH];
static uint8 Eep_au8SpiRxBuffer[EEP_25LCXX_BUFFER_LENGTH];

static Std_ReturnType Eep_25LCxxTransfer(Eep_LengthType length)
{
    Std_ReturnType result;

    result = Spi_SetupEB(EEP_SPI_CHANNEL,
                         Eep_au8SpiTxBuffer,
                         Eep_au8SpiRxBuffer,
                         (Spi_NumberOfDataType)length);
    if (E_OK == result)
    {
        result = Spi_SyncTransmit(EEP_SPI_SEQUENCE);
    }

    return result;
}

static Eep_Eeprom_ReturnType Eep_25LCxxWaitReady(void)
{
    uint32 pollCount;

    for (pollCount = 0UL; pollCount < EEP_SPI_STATUS_POLL_LIMIT; pollCount++)
    {
        Eep_au8SpiTxBuffer[0] = E_25LCXXX_RDSR_REG;
        Eep_au8SpiTxBuffer[1] = 0xFFU;

        if (E_OK != Eep_25LCxxTransfer(2UL))
        {
            return EEPROM_E_FAILED;
        }

        if (0U == (Eep_au8SpiRxBuffer[1] & E_25LCXXX_WIP_MASK))
        {
            return EEPROM_E_OK;
        }
    }

    return EEPROM_E_FAILED;
}

static Eep_Eeprom_ReturnType Eep_25LCxxInit(void)
{
    /* Spi_Init is performed by the MCAL initialization sequence. */
    return Eep_25LCxxWaitReady();
}

static Eep_Eeprom_ReturnType Eep_25LCxxRead(Eep_AddressType address,
                                             uint8 *dataBufferPtr,
                                             Eep_LengthType length)
{
    Eep_LengthType index;

    if ((NULL_PTR == dataBufferPtr) ||
        (0UL == length) ||
        (length > (Eep_LengthType)EEP_PAGE_SIZE) ||
        (address > 0xFFFFUL) ||
        (length > ((Eep_LengthType)EEP_TOTAL_SIZE - address)))
    {
        return EEPROM_E_FAILED;
    }

    Eep_au8SpiTxBuffer[0] = E_25LCXXX_READ_REG;
    Eep_au8SpiTxBuffer[1] = (uint8)(address >> 8U);
    Eep_au8SpiTxBuffer[2] = (uint8)(address & 0xFFU);

    for (index = 0UL; index < length; index++)
    {
        Eep_au8SpiTxBuffer[EEP_25LCXX_COMMAND_LENGTH + index] = 0xFFU;
    }

    if (E_OK != Eep_25LCxxTransfer(EEP_25LCXX_COMMAND_LENGTH + length))
    {
        return EEPROM_E_FAILED;
    }

    for (index = 0UL; index < length; index++)
    {
        dataBufferPtr[index] = Eep_au8SpiRxBuffer[EEP_25LCXX_COMMAND_LENGTH + index];
    }

    return EEPROM_E_OK;
}

static Eep_Eeprom_ReturnType Eep_25LCxxWrite(Eep_AddressType address,
                                              const uint8 *dataBufferPtr,
                                              Eep_LengthType length)
{
    Eep_LengthType index;
    Eep_LengthType pageRemaining;

    if ((NULL_PTR == dataBufferPtr) ||
        (0UL == length) ||
        (length > (Eep_LengthType)EEP_PAGE_SIZE) ||
        (address > 0xFFFFUL) ||
        (length > ((Eep_LengthType)EEP_TOTAL_SIZE - address)))
    {
        return EEPROM_E_FAILED;
    }

    pageRemaining = (Eep_LengthType)EEP_PAGE_SIZE -
                    (address % (Eep_LengthType)EEP_PAGE_SIZE);
    if (length > pageRemaining)
    {
        return EEPROM_E_FAILED;
    }

    if (EEPROM_E_OK != Eep_25LCxxWaitReady())
    {
        return EEPROM_E_FAILED;
    }

    Eep_au8SpiTxBuffer[0] = E_25LCXXX_WREN_REG;
    if (E_OK != Eep_25LCxxTransfer(1UL))
    {
        return EEPROM_E_FAILED;
    }

    Eep_au8SpiTxBuffer[0] = E_25LCXXX_WRITE_REG;
    Eep_au8SpiTxBuffer[1] = (uint8)(address >> 8U);
    Eep_au8SpiTxBuffer[2] = (uint8)(address & 0xFFU);

    for (index = 0UL; index < length; index++)
    {
        Eep_au8SpiTxBuffer[EEP_25LCXX_COMMAND_LENGTH + index] = dataBufferPtr[index];
    }

    if (E_OK != Eep_25LCxxTransfer(EEP_25LCXX_COMMAND_LENGTH + length))
    {
        return EEPROM_E_FAILED;
    }

    return Eep_25LCxxWaitReady();
}

const Eep_DriverApiType Eep_SPIDriverApi =
{
    .init = Eep_25LCxxInit,
    .read = Eep_25LCxxRead,
    .write = Eep_25LCxxWrite
};
