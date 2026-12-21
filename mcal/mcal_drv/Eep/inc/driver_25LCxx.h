/**
*   @file    driver_25LCxx.h
*   @brief   25LCxx-compatible SPI EEPROM adapter for AUTOSAR Eep.
*/

#ifndef DRIVER_25LCXX_H
#define DRIVER_25LCXX_H

#include "Eep_Types.h"

#ifdef __cplusplus
extern "C"{
#endif

#define E_25LCXXX_READ_REG                  0x03U
#define E_25LCXXX_WRITE_REG                 0x02U
#define E_25LCXXX_WREN_REG                  0x06U
#define E_25LCXXX_RDSR_REG                  0x05U
#define E_25LCXXX_WIP_MASK                  0x01U

/** @brief Unified AUTOSAR Eep callback table for the 25LCxx SPI driver. */
extern const Eep_DriverApiType Eep_SPIDriverApi;

#ifdef __cplusplus
}
#endif

#endif /* DRIVER_25LCXX_H */
