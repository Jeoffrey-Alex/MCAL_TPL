/**
*   @file    I2C_DW.h
*   @version 1.0.0
*
*   @brief   AUTOSAR I2c - Low level driver header file.
*   @details This file includes the function prototypes defined in the I2C low level driver for LPI2C.
*
*   @addtogroup I2C
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : I2C_DW
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef I2C_DW_H
#define I2C_DW_H

#ifdef __cplusplus
extern "C"
{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters. The used compilers use more than 31 chars for
* identifiers.
*
* @section I2C_DW_h_REF_1
* Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken
* in order to prevent the contents of a header file being included twice.
* This comes from the order of includes in the .c file and from
* include dependencies. As a safe approach, any file must include all
* its dependencies. Header files are already protected against double
* inclusions.
*
* @section I2C_DW_h_REF_2
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall
* be checked to ensure that 31 character significance and
* case sensitivity are supported for external identifiers.
* This violation is due to the requirement that requests to have
* a file version check.
*
* @section I2C_DW_h_REF_3
* Violates MISRA 2004 Advisory Rule 19.1, #include statements in a file should only be preceded
* by other preprocessor directives or comments. AUTOSAR imposes the specification of the
* sections in which certain parts of the driver must be placed.
*
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

#include "I2C_Types.h"
#include "I2C_Types.h"
#include "I2C_Cfg.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/
/**
* @brief            API service used without module initialization
* @details          The I2C Driver module shall report the development error "I2C_E_UNINIT (0x01)",
*                   when the API Service is used without module initialization.
*
* @api
*/
#define I2C_E_UNINIT            ((uint8)0x01U)

/**
* @brief            API service used with an invalid or inactive channel parameter
* @details          The I2C Driver module shall report the development error
*                   "I2C_E_INVALID_CHANNEL (0x02)", when API Service used with
*                   an invalid or inactive channel parameter.
*
* @api
*/
#define I2C_E_INVALID_CHANNEL   ((uint8)0x02U)

/**
* @brief            API service called with invalid configuration pointer
* @details          The I2C Driver module shall report the development error
*                   "I2C_E_INVALID_POINTER (0x03)", when API Service is called
*                   with invalid configuration pointer.
*
* @api
*/
#define I2C_E_INVALID_POINTER   ((uint8)0x03U)

/**
* @brief            Initialization called when already initialized
* @details          The I2C Driver module shall report the development error
*                   "I2C_E_ALREADY_INITIALIZED (0x04)", when initialization is called
*                   when the driver is already initialized.
*
* @api
*/
#define I2C_E_BUSY  ((uint8)0x04U)

/**
* @brief            Number of bytes is exceeded, if a limit exists for the channel
* @details          The I2C Driver module shall report the development error
*                   "I2C_E_INVALID_BUFFER_SIZE (0x05)", when I2c_SyncTransmit or
*                   I2c_AsyncTransmit are called with a number of bytes that exceed the
*                   maximum number of bytes supported for that channel.
*
* @api
*/
#define I2C_E_INVALID_BUFFER_SIZE   ((uint8)0x05U)

#define I2C_E_TIMEOUT               ((uint8)0x06U)

#define I2C_E_ABRT                  ((uint8)0x08U)

#define I2C_E_NACK                  ((uint8)0x09U)

#define I2C_E_NOT_ENABLE            ((uint8)0x0AU)

#define I2C_E_OTHER                 ((uint8)0x0BU)

#if (I2C_DEV_ERROR_DETECT == STD_ON)
#define I2C_UNINIT                  ((uint8)0x01U)

#define I2C_INIT                    ((uint8)0x02U)
#endif
/*==================================================================================================
                                       DEFINES AND MACROS
==================================================================================================*/
// #define I2C_DRV_DEBUG
/*==================================================================================================

                                            ENUMS
==================================================================================================*/

/*==================================================================================================
                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
                                     FUNCTION PROTOTYPES
==================================================================================================*/
#define I2C_START_SEC_CODE
/**
* @violates @ref I2C_DW_h_REF_1 Precautions shall be taken in order to prevent the contents
* of a header file being included twice.
*/
#include "I2c_MemMap.h"


void I2C_MasterModeInit(uint8 u8ChanIndex);

void I2C_MasterModeDeInit(uint8 u8ChanIndex);

Std_ReturnType I2C_MasterTransfer_ISR(uint8 u8ChanIndex,I2C_AddressType SlaveAddr,volatile I2C_Msg_Type* pMsgs, uint8 num_msgs,const I2C_HwChannelConfigType* pHwChanConfigSet);
uint8 I2C_Master_Write_Poll(uint8 u8ChanIndex,I2C_AddressType SlaveAddr,volatile I2C_Msg_Type* pMsgs,const I2C_HwChannelConfigType* pHwChanConfigSet);
uint8 I2C_Master_Read_Poll(uint8 u8ChanIndex,volatile I2C_Msg_Type* pMsgs);

#ifdef AXERA_I2C_2
ISR (I2C_Isr_2);
#endif

#ifdef AXERA_I2C_3
ISR (I2C_Isr_3);
#endif

#ifdef AXERA_I2C_10
ISR (I2C_Isr_10);
#endif

#define I2C_STOP_SEC_CODE
/**
* @violates @ref I2C_DW_h_REF_1 #include statements in a file should only be preceded
* by other preprocessor directives or comments.
*
* @violates @ref I2C_DW_h_REF_3 Precautions shall be taken in order to prevent the contents
* of a header file being included twice.
*/
#include "I2c_MemMap.h"


#ifdef __cplusplus
}
#endif

#endif /* I2C_LPI2C_H */

/** @} */
