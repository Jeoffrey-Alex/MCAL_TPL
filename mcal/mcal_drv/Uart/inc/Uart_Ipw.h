/**
*   @file    Uart_Ipw.h
*   @implements     Uart_Ipw.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Uart_Ipw - Uart driver header file.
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
#ifndef  UART_IPW_H
#define  UART_IPW_H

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
#include "Reg_eSys_Common.h"
#include "Reg_eSys_Uart.h"
#include "StdRegMacros.h"
#include "Uart_Cfg.h"


/* Inlet and outlet width for FIFO depending on the data length congfigured */
#define UART_TXFIFOCONREG_INW_2BYTE       (2U)
#define UART_RXFIFOCONREG_OUTW_2BYTE      (2U)
#define UART_STEPSIZE_2BYTE               (2U)
#define UART_TXFIFOCONREG_INW_1BYTE       (1U)
#define UART_RXFIFOCONREG_OUTW_1BYTE      (1U)
#define UART_STEPSIZE_1BYTE               (1U)

/* Define for 9 bit frame length configured */
#define UART_NINEBIT_DATLEN               (9U)

/* UART FIFO Buffer Size */
#define UART_BUFFER_SIZE                  (32U)

/* RXFIFO buffer interrupt level is set to store 16 bytes */
#define UART_RX_FIFO_INT_LEVEL_MAX        (15U)

/* Shift by 8 bit position */
#define UART_SHIFT_EIGHT_BIT               (8U)
/* Shift by 1 bit position */
#define UART_SHIFT_ONE_BIT                 (1U)

/* Receive notification status */
#define UART_RX_NOTFN_TRIGGERED            (1U)
#define UART_RX_NOTFN_NOT_TRIGGERED        (0U)

#define UART0_AVAILABLE             (((REG_READ32(AXERA_GLB_AON_BASEADDR+0xD0UL) & BIT13) | (REG_READ32(AXERA_SEC_GLB_1_BASEADDR+0x474UL) & BIT0)) == 0x0UL)
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
/**
* @brief This type definition specifies the error if they have occured during the data
*        transmission and reception on a particular Uart channel.
*
* @implements Uart_ErrorIdType_enumeration
*/
typedef enum
{
  UART_E_NO_ERR = 0,                    /**< @brief No error */
  UART_E_PARITY_ERR,                    /**< @brief Parity error */
  UART_E_FRAME_ERR,                     /**< @brief Frame error */
  UART_E_RXFIFO_OVERFLOW                /**< @brief RXFIFO overflow error */
} Uart_ErrorIdType;
/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
* @brief Data type of the buffer used by the UART channels for data reception and transmission.
*
* @implements Uart_MemType
*/
typedef uint8 Uart_MemType;

/**
* @brief The Uart_SizeType specifies the number of data bytes to be transmitted/received.
*
* @implements Uart_SizeType
*/
typedef uint16 Uart_SizeType;

/**
* @brief The Uart_ChannelIdType specifies the Datatype of the Logical Channel Ids
*
* @implements Uart_ChannelIdType
*/
typedef uint8 Uart_ChannelIdType;

/**
* @brief Type definition of notification function
*
* @implements Uart_ChannelIdType
*/
typedef void(*Uart_NotificationPtrType)(Uart_ErrorIdType ErrorId);

/**
* @brief  This enumerated type contains the UART channel transmit state.
*/
typedef enum
{
    /**< @brief UART channel in idle state (No transmit in progress) */
    UART_TX_IDLE,
    /**< @brief UART channel transmit preparation in progress. */
    UART_TX_PREP_IN_PROGRESS,
    /**< @brief UART channel transmit in progress. */
    UART_TX_IN_PROGRESS,
    /**< @brief UART channel TXFIFO copy in progress. */
    UART_TX_FIFO_COPY_IN_PROGRESS
} Uart_TxStateType;

/**
* @brief  This enumerated type contains the UART channel receive state.
*/
typedef enum
{
    /**< @brief UART Channel in idle state (No receive operation in progress) */
    UART_RX_IDLE,
    /**< @brief UART channel receive preparation in progress. */
    UART_RX_PREP_IN_PROGRESS,
    /**< @brief UART channel receive in progress. */
    UART_RX_IN_PROGRESS,
    /**< @brief UART channel RXFIFO copy in progress. */
    UART_RX_FIFO_COPY_IN_PROGRESS
} Uart_RxStateType;

/**
* @brief  Structure contains all required runtime information for transmit and receive
*   operation.
*/
typedef struct
{
    /**< @brief Receive buffer pointer */
    Uart_MemType *RxBuffPtr;
    /**< @brief Transmit buffer pointer */
    Uart_MemType *TxBuffPtr;
    /**< @brief Channel Transmit state */
    Uart_TxStateType ChanTxState;
    /**< @brief Channel receive state */
    Uart_RxStateType ChanRxState;
    /**< @brief Number of bytes pending to transmit */
    Uart_SizeType TxDataLeft;
    /**< @brief Number of bytes pending to receive */
    Uart_SizeType RxDataLeft;
    /**< @brief Number of bytes transmited */
    Uart_SizeType TotalDataTxd;
    /**< @brief Number of bytes received */
    Uart_SizeType TotalDataRxd;
    /**< @brief Interrupt level set for RXFIFO  */
    uint8 RxIntLevel;
    /**< @brief Receive notification triggered */
    uint8 RxNotfn;
} Uart_ChannelInfoType;

/**
* @brief This type definition contains the Call back function pointers which would be called after
*        completion of a particular Operation.
*
* @implements   Uart_NotifType_structure
*/
typedef struct
{
  Uart_NotificationPtrType UartTransmitNotifPtr;
  Uart_NotificationPtrType UartReceiveNotifPtr;
} Uart_NotifType;

/**
* @brief This type definition holds complete configuration data needed for a channel
*
* @implements   Uart_ChannelConfigType_structure
*/
typedef struct
{
  /**< @brief Channel ID */
  uint32 ChannelId;
  /**< @brief Structure containing call-back function pointers */
  Uart_NotifType UartNotif;
  /**< @brief Uart Clock Frequence*/
  uint32 ClkFreq;
  /**< @brief Channel baud rate */
  uint32 ChanBaudRate;
  /**< @brief Number of stop Bits */
  uint8 StopBits;
  /**< @brief Frame length */
  uint8 FrameLength;
  /**< @brief Identifies the parity is enabled */
  uint8 ParityEnable;
  /**< @brief Identifies the parity is even or odd */
  uint8 Parity;
  /**< @brief Identifies the receive operation mode polling/interrupt */
  uint8 RxMode;
  /**< @brief Identifies the transmit operation mode polling/interrupt */
  uint8 TxMode;
} Uart_ChannelConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define UART_START_SEC_CODE
/** @violates @ref Uart_H_REF_2 Repeated include file MemMap.h */
#include "Uart_MemMap.h"

Std_ReturnType Uart_Ipw_Init(const Uart_ChannelConfigType *pHwChannelConfig);

void Uart_Ipw_Write(Uart_ChannelInfoType *const ChannelInfoPtr, const Uart_ChannelConfigType *const ChannelConfigPtr);

void Uart_Ipw_TrasmitComplete(Uart_ChannelInfoType *const ChannelInfoPtr, const Uart_ChannelConfigType *const ChannelConfigPtr);

void Uart_Ipw_Read(Uart_ChannelInfoType *const ChannelInfoPtr, const Uart_ChannelConfigType *const ChannelConfigPtr,
                       const uint8 ReceiveFillLevel);

void Uart_Ipw_ReceiveError(const Uart_ChannelConfigType *const ChannelConfigPtr, Uart_ChannelInfoType *const ChannelInfoPtr);

#if(UART_RX_MODE != UART_POLLING_MODE)
void Uart_IsrReceive(const uint8 HwUnit, Uart_ChannelInfoType *const ChannelInfoPtr, const Uart_ChannelConfigType *const ChannelConfigPtr);
#endif /* (UART_RX_MODE != UART_POLLING_MODE) */

#if(UART_TX_MODE != UART_POLLING_MODE)
void Uart_IsrTransmit(const uint8 HwUnit, Uart_ChannelInfoType *const ChannelInfoPtr, const Uart_ChannelConfigType *const ChannelConfigPtr);
#endif /* (UART_TX_MODE != UART_POLLING_MODE) */

#if((UART_TX_MODE != UART_POLLING_MODE)||(UART_RX_MODE != UART_POLLING_MODE))
void Uart_IsrError(const uint8 HwUnit, Uart_ChannelInfoType *const ChannelInfoPtr, const Uart_ChannelConfigType *const ChannelConfigPtr);
#endif /* ((UART_TX_MODE != UART_POLLING_MODE)||(UART_RX_MODE != UART_POLLING_MODE)) */

#if (UART_DEINIT_API == STD_ON)
void Uart_Ipw_Reset(void);
#endif

static inline void Uart_Ipw_DisableReceiveInterrupt(void)
{
    /* Disable receive data interrupt */
    REG_BIT_CLEAR32(UART0_IER_ADDR32(), IER_ERBFI_MASK_U32);
}

static inline void Uart_Ipw_DisableTransmitInterrupt(void)
{
    /* Disable transmit data interrupt */
    REG_BIT_CLEAR32(UART0_IER_ADDR32(), IER_ETBEI_MASK_U32);
}

static inline void Uart_Ipw_EnableReceiveInterrupt(void)
{
    /* Enable receive data interrupt */
    REG_BIT_SET32(UART0_IER_ADDR32(), IER_ERBFI_MASK_U32);
}

static inline void Uart_Ipw_EnableTransmitInterrupt(void)
{
    /* Enable transmit data interrupt */
    REG_BIT_SET32(UART0_IER_ADDR32(), IER_ETBEI_MASK_U32);
}

#define UART_STOP_SEC_CODE
/** @violates @ref Uart_H_REF_2 Repeated include file MemMap.h */
#include "Uart_MemMap.h"


#ifdef __cplusplus
}
#endif

#endif /*UART_H*/
