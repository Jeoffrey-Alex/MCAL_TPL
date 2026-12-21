/**
*   @file    Uart.h
*   @implements     Uart.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Uart - Uart driver header file.
*   @details Uart driver header file, containing the Autosar API specification and other variables
*            and functions that are exported by the Uart driver.
*
*   @addtogroup Uart_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/
#ifndef  UART_H
#define  UART_H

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
#include "Uart_Cfg.h"
#include "Uart_Ipw.h"
#include "Mcal.h"

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define UART_VENDOR_ID                       212
#define UART_MODULE_ID                       255
#define UART_AR_RELEASE_MAJOR_VERSION        4
#define UART_AR_RELEASE_MINOR_VERSION        4
/** @violates @ref Uart_H_REF_1 The compiler/linker shall be checked to ensure that 31 character
* significance and case sensitivity are supported for external identifiers.
*/
#define UART_AR_RELEASE_REVISION_VERSION     0
#define UART_SW_MAJOR_VERSION                1
#define UART_SW_MINOR_VERSION                0
#define UART_SW_PATCH_VERSION                0

/**
* @brief Instance ID of this Uart driver.
*
*/
#define UART_INSTANCE_ID   ((uint8)0U)

#if (UART_DEV_ERROR_DETECT == STD_ON)

/* Uart Driver not initialized */
#define UART_UNINITIALISED                0x0U
/* Uart Driver is initialized */
#define UART_INITIALISED                  0x01U

/**
* @brief Development and Safety error code values
*/
/* API service used without module initialization */
#define UART_E_UNINIT                       ((uint8)0x00)

/* API service used with an invalid channel identifier */
#define UART_E_INVALID_CHANNEL              ((uint8)0x01)

/* API service used with an invalid/NULL pointer */
#define UART_E_PARAM_POINTER                ((uint8)0x02)

/* API service called when channel is in busy state. */
#define UART_E_STATE_BUSY                   ((uint8)0x03)

/* Module initialization failed */
#define UART_E_INIT_FAILED                  ((uint8)0x04)

/* API service called with invalid data length parameter */
#define UART_E_INVALID_SIZE                 ((uint8)0x05)

/* API service(init) called when driver is already init */
#define UART_E_ALREADY_INITIALIZED          ((uint8)0x06)

/* Spurious receive isr */
#define UART_E_SPURIOUS_INTERRUPT           ((uint8)0x07)

/* IRQ handler called with invalid hardware unit identifier */
#define UART_E_INVALID_HW_UNIT              ((uint8)0x08)

/* Fill level not matched with number of bytes filled in TXFIFO.*/
#define UART_E_TXFIFO_FILL_ERR              ((uint8)0x09)

/**
* @brief API Service ID's
*/
/* API Service identifier init function */
#define UART_SID_INIT                       ((uint8)215)

/* API Service ID for Uart_Read() */
#define UART_SID_READ                       ((uint8)217)

/* API Service ID for Uart_Write() */
#define UART_SID_WRITE                      ((uint8)218)

/* API Service ID for Uart_GetStatus() */
#define UART_SID_GETSTATUS                  ((uint8)221)

#if (UART_DEINIT_API == STD_ON)
/* API Service ID for Uart_DeInit() */
#define UART_SID_DEINIT                     ((uint8)222)
#endif

#if(UART_VERSION_INFO_API == STD_ON)
/* API Service ID for Uart_GetVersionInfo() */
#define UART_SID_VERINFO                    ((uint8)223)
#endif

/* API Service ID for Uart_MainFunction_Read() */
#define UART_SID_MAIN_READ                  ((uint8)224)

/* API Service ID for Uart_MainFunction_Write() */
#define UART_SID_MAIN_WRITE                 ((uint8)225)

/* API Service ID for Uart_IsrError() */
#define UART_SID_ISR_ERROR                  ((uint8)226)

/* API Service ID for Uart_IsrReceive() */
#define UART_SID_ISR_RECEIVE                ((uint8)227)

/* API Service ID for Uart_IsrTransmit() */
#define UART_SID_ISR_TRANSMIT               ((uint8)228)

#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
/**
* @brief This type specifies whether a given API(read/write) was called without any errors
*        for a given channel or not or the channel was busy was with some other(read/write)
*        operation on the same channel.
*
* @implements Uart_ReturnType_enumeration
*/
typedef enum
{
  UART_E_OK = 0,                    /**< @brief API execute without error */
  UART_E_NOT_OK,                    /**< @brief API execute with error */
  UART_E_BUSY                       /**< @brief UART channel is busy in same operation which is requested by API */
} Uart_ReturnType;

/**
* @brief This type definition specifies the Status of the particular channel at the time of request.
*
* @implements Uart_StatusType_enumeration
*/
typedef enum
{
  UART_IDLE = 0,                    /**< @brief Channel in idle state */
  UART_BUSY_RECEIVE,                /**< @brief Channel is busy in receive operation */
  UART_BUSY_TRANSMIT,               /**< @brief Channel is busy in transmit operation */
  UART_BUSY_TRANSMIT_RECEIVE,       /**< @brief Channel is busy in transmit and receive operation */
} Uart_StatusType;


/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
* @brief This type definition holds the Uart driver configuration data.
*
* @implements   Uart_ConfigType_structure
*/
typedef struct
{
  /**< @brief  Pointer to channel communication */
  const Uart_ChannelConfigType *ChannelConfigPtr;
  /**< @brief  Number of channels configured */
  uint8 NoOfChannels;
} Uart_ConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#define UART_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Uart_MemMap.h"

extern const Uart_ChannelConfigType Uart_ChannelConfig[];

extern const Uart_ConfigType *Uart_ConfigPtr;

extern const Uart_ConfigType Uart_Config;

#define UART_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Uart_MemMap.h"
/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define UART_START_SEC_CODE
/** @violates @ref Uart_H_REF_2 Repeated include file MemMap.h */
#include "Uart_MemMap.h"

void Uart_Init(const Uart_ConfigType *const pConfigPtr);

#if (UART_DEINIT_API == STD_ON)
extern void Uart_DeInit(void);
#endif /* (UART_DEINIT_API == STD_ON) */

Uart_ReturnType Uart_Read(const Uart_ChannelIdType Channel, Uart_MemType *const pMemPtr, const Uart_SizeType Size);

Uart_ReturnType Uart_Write(const Uart_ChannelIdType Channel, Uart_MemType *const pMemPtr, const Uart_SizeType Size);

Uart_StatusType Uart_GetStatus(const Uart_ChannelIdType Channel);

#if((UART_TX_MODE != UART_POLLING_MODE)||(UART_RX_MODE != UART_POLLING_MODE))
ISR(Uart_0_IrqHandle);
#endif /* ((UART_TX_MODE != UART_POLLING_MODE)||(UART_RX_MODE != UART_POLLING_MODE)) */

#if(UART_TX_MODE != UART_INTERRUPT_MODE)
void Uart_MainFunction_Write(void);
#endif /* (UART_TX_MODE != UART_INTERRUPT_MODE) */

#if(UART_RX_MODE != UART_INTERRUPT_MODE)
void Uart_MainFunction_Read(void);
#endif /* (UART_RX_MODE != UART_INTERRUPT_MODE) */

#if(UART_VERSION_INFO_API == STD_ON)
void Uart_GetVersionInfo(Std_VersionInfoType *const pVersionInfo);
#endif /* (UART_VERSION_INFO_API == STD_ON) */

uint8 Uart_IsIpAvailable(void);

#define UART_STOP_SEC_CODE
/** @violates @ref Uart_H_REF_2 Repeated include file MemMap.h */
#include "Uart_MemMap.h"


#ifdef __cplusplus
}
#endif

#endif /*UART_H*/
