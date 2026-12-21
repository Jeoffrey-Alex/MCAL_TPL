/**
*   @file    Eep_Types.h
*   @implements Eep_Types.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Eep - AUTOSAR Module Eeprom Driver.
*   @details Definitions of all Eeprom driver exported types.
*
*   @addtogroup EEP
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : eep
*   Dependencies         : none
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef EEP_TYPES_H
#define EEP_TYPES_H

#ifdef __cplusplus
extern "C"{
#endif


/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"
#include "MemIf_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EEP_TYPES_VENDOR_ID                    212
#define EEP_TYPES_MODULE_ID                    90
#define EEP_TYPES_AR_RELEASE_MAJOR_VERSION     4
#define EEP_TYPES_AR_RELEASE_MINOR_VERSION     4
#define EEP_TYPES_AR_RELEASE_REVISION_VERSION  0
#define EEP_TYPES_SW_MAJOR_VERSION             1
#define EEP_TYPES_SW_MINOR_VERSION             0
#define EEP_TYPES_SW_PATCH_VERSION             0
/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/
/*=================================================================================================
                                      DEFINES AND MACROS
==================================================================================================*/
typedef enum
{
    /**
    * @brief erase one or more complete eeprom sectors
    */
    EEP_JOB_ERASE = 0,
    /**
    * @brief write one or more complete eeprom pages
    */
    EEP_JOB_WRITE,
    /**
    * @brief read one or more bytes from eeprom memory
    */
    EEP_JOB_READ,
    /**
    * @brief compare data buffer with content of eeprom memory
    */
    EEP_JOB_COMPARE

} Eep_JobType;

typedef enum
{
    EEPROM_E_OK = 0,                 /**< @brief operation succeeded */
    EEPROM_E_FAILED,                 /**< @brief operation failed due to hardware error */
    EEPROM_E_BLOCK_INCONSISTENT,     /**< @brief data buffer doesn't match with content of eeprom memory */
    EEPROM_E_PENDING,                /**< @brief operation is pending */
    EEPROM_E_WRITE_REQUESTED        /**< @brief only for the write async mode; page write request was sent to hardware */
} Eep_Eeprom_ReturnType;

/*==================================================================================================
                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/**
* @brief          Eep Address Type.
* @details        Address offset from the configured eeprom base address to access a certain eeprom
*                 memory area.
* @implements Eep_AddressType_typedef
*/
typedef uint32 Eep_AddressType;

/**
* @brief          Eep Length Type.
* @details        Number of bytes to read,write,erase,compare
* @implements Eep_LengthType_typedef
*/
typedef uint32 Eep_LengthType;

/**
* @brief          EEPROM low-level driver initialization function pointer type.
* @details        Initializes the configured EEPROM device and its bus adapter.
*/
typedef Eep_Eeprom_ReturnType (*Eep_DriverInitPtrType)(void);

/**
* @brief          EEPROM low-level driver read function pointer type.
* @details        Reads one transfer chunk from the configured EEPROM device.
*/
typedef Eep_Eeprom_ReturnType (*Eep_DriverReadPtrType)
(
    Eep_AddressType Address,
    uint8 *DataBufferPtr,
    Eep_LengthType Length
);

/**
* @brief          EEPROM low-level driver write function pointer type.
* @details        Writes one transfer chunk to the configured EEPROM device.
*/
typedef Eep_Eeprom_ReturnType (*Eep_DriverWritePtrType)
(
    Eep_AddressType Address,
    const uint8 *DataBufferPtr,
    Eep_LengthType Length
);

/**
* @brief          Uniform low-level EEPROM driver API.
* @details        The configured callback table hides I2C/SPI and device-specific details
*                 from the AUTOSAR Eep module.
*/
typedef struct
{
    Eep_DriverInitPtrType init;
    Eep_DriverReadPtrType read;
    Eep_DriverWritePtrType write;
} Eep_DriverApiType;

/**
* @brief          Eep Job End Notification Pointer Type
* @details        Pointer type of Eep_JobEndNotification function
*
*/
typedef void (*Eep_JobEndNotificationPtrType)(void);

/**
* @brief          Eep Job Error Notification Pointer Type
* @details        Pointer type of Eep_JobErrorNotification function
*
*/
typedef void (*Eep_JobErrorNotificationPtrType)(void);

typedef struct
{
    /**
    * @brief pointer to job end notification function
    */
    Eep_JobEndNotificationPtrType jobEndNotificationPtr;
    /**
    * @brief pointer to job error notification function
    */
    Eep_JobErrorNotificationPtrType jobErrorNotificationPtr;
    /**
    * @brief low-level EEPROM driver callback table
    */
    const Eep_DriverApiType *driverApiPtr;
    /**
    * @brief total EEPROM capacity in bytes
    */
    Eep_LengthType totalSize;
    /**
    * @brief physical EEPROM page size in bytes
    */
    Eep_LengthType pageSize;
    /**
    * @brief value written by Eep_Erase
    */
    uint8 erasedValue;
    /**
    * @brief default EEP device mode after initialization (MEMIF_MODE_FAST, MEMIF_MODE_SLOW)
    */
    MemIf_ModeType eDefaultMode;
    /**
    * @brief max number of bytes to read in one cycle of Eep_MainFunction (fast mode)
    */
    Eep_LengthType u32MaxReadFastMode;
    /**
    * @brief max number of bytes to read in one cycle of  Eep_MainFunction (normal mode)
    */
    Eep_LengthType u32MaxReadNormalMode;
    /**
    * @brief max number of bytes to write in one cycle of Eep_MainFunction (fast mode)
    */
    Eep_LengthType u32MaxWriteFastMode;
    /**
    * @brief max number of bytes to write in one cycle of  Eep_MainFunction (normal mode)
    */
    Eep_LengthType u32MaxWriteNormalMode;
} Eep_ConfigType;


#ifdef __cplusplus
}
#endif

#endif /* EEP_TYPES_H */

/** @}*/
