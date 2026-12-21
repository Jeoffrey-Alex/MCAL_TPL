/**
*   @file    Uart_Ipw.c
*   @implements     Uart_Ipw.c_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Uart - Uart driver source file.
*   @details Uart driver source file, containing the C implementation of functions prototypes that:
*            - are Autosar independent.
*            - are platform dependent.
*
*   @addtogroup Uart_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Uart
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Platform_Types.h"
#include "Uart_Ipw.h"

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/
#define UART_START_SEC_CONST_UNSPECIFIED
    /** @violates @ref Uart_IPW_C_REF_2 Repeated include file MemMap.h */
#include "Uart_MemMap.h"

/* Data length configuration mapping table */
static const uint8 DataLenMappingTab[4] = {5, 6 , 7, 8};

#define UART_STOP_SEC_CONST_UNSPECIFIED
    /** @violates @ref Uart_IPW_C_REF_2 Repeated include file MemMap.h */
#include "Uart_MemMap.h"
/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#if((UART_TX_MODE != UART_POLLING_MODE)||(UART_RX_MODE != UART_POLLING_MODE))
void Uart_0_IrqHandle(void);
#endif /* (UART_TX_MODE != UART_POLLING_MODE)||(UART_RX_MODE != UART_POLLING_MODE) */

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

#define UART_START_SEC_CODE
    /** @violates @ref Uart_IPW_C_REF_2 Repeated include file MemMap.h */
#include "Uart_MemMap.h"


/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
/*================================================================================================*/
/**
* @brief   Uart driver Autosar independent and IP dependent initialization function.
* @details This function is called once for each channel in the used configuration.
*
* @param[in]     pHwChannelConfig    Pointer to the channel configuration structure dependent
                                     by platform
*/
Std_ReturnType Uart_Ipw_Init(const Uart_ChannelConfigType *pHwChannelConfig)
{
    uint32 u32RegVal;
    uint8 u8Index;
    uint32 u32Baud;
	uint32 u32BaudDec;
	uint32 u32BaudTmp;

    /*
		Integer part(DLH | DLL) :     UART_BASE_CLK / (bps * 16)
		Decimal numerator part(DLF) : (UART_BASE_CLK % (bps * 16)) * 16 / (bps * 16) ,   results need to be rounded up
		Decimal part : Decimal numerator part / 16
	*/
    u32BaudTmp = pHwChannelConfig->ChanBaudRate * 16U;
	u32Baud = pHwChannelConfig->ClkFreq / u32BaudTmp;
	u32BaudDec = ((pHwChannelConfig->ClkFreq % u32BaudTmp) * 160U / u32BaudTmp + 5U) / 10U;

    /* set uart AFCE */
    REG_BIT_CLEAR32(UART0_MCR_ADDR32(), MCR_AFCE_MASK_U32);


    REG_BIT_SET32(UART0_LCR_ADDR32(), LCR_DLAB_MASK_U32);
    /* set uart DLH register */
    REG_WRITE32(UART0_DLH_ADDR32(), (uint32)((u32Baud >> 8) & 0xFFU));
    /* set uart DLL register */
    REG_WRITE32(UART0_DLL_ADDR32(), (uint32)(u32Baud & 0xFFU));
    /* set uart DLF register */
    REG_WRITE32(UART0_DLF_ADDR32(), (uint32)u32BaudDec);
    REG_BIT_CLEAR32(UART0_LCR_ADDR32(), LCR_DLAB_MASK_U32);

    /* data length select */
    if(pHwChannelConfig->FrameLength >= UART_NINEBIT_DATLEN)
    {
        /* 9 data bit per character */
        REG_BIT_SET32(UART0_LCR_EXT_ADDR32(), LCR_EXT_DLS_E_MASK_U32);
    }
    else
    {
        REG_BIT_CLEAR32(UART0_LCR_EXT_ADDR32(), LCR_EXT_DLS_E_MASK_U32);

        for(u8Index = 0U; u8Index < 4U; u8Index++)
        {
            if(DataLenMappingTab[u8Index] ==  pHwChannelConfig->FrameLength)
            {
                u32RegVal = REG_READ32(UART0_LCR_ADDR32());
                u32RegVal &= ~LCR_DLS_MASK_U32;
                u32RegVal |= (uint32)u8Index;
                REG_WRITE32(UART0_LCR_ADDR32(), u32RegVal);
                break;
            }
        }
    }

    /* set stop bit */
    if(1U == pHwChannelConfig->StopBits)
    {
        /*  1 stop bit */
        REG_BIT_CLEAR32(UART0_LCR_ADDR32(), LCR_STOP_MASK_U32);
    }
    else
    {
        /*  1.5 stop bit when DLS is zero, else 2 stop bit */
        REG_BIT_SET32(UART0_LCR_ADDR32(), LCR_STOP_MASK_U32);
    }

    if(pHwChannelConfig->ParityEnable != 0U)
    {
        /* parity enable*/
        REG_BIT_SET32(UART0_LCR_ADDR32(), LCR_PEN_MASK_U32);

        if(pHwChannelConfig->Parity != 0U)
        {
            /* an even parity is transmitted or checked */
            REG_BIT_SET32(UART0_LCR_ADDR32(), LCR_EPS_MASK_U32);
        }
        else
        {
            /* an odd parity is transmitted or checked */
            REG_BIT_CLEAR32(UART0_LCR_ADDR32(), LCR_EPS_MASK_U32);
        }
    }
    else
    {
        REG_BIT_CLEAR32(UART0_LCR_ADDR32(), LCR_PEN_MASK_U32);
    }

    /* set uart FIFO En */
    REG_BIT_SET32(UART0_FCR_ADDR32(), FCR_FIFOE_MASK_U32);
    /* Receive FIFO reset */
    REG_BIT_SET32(UART0_FCR_ADDR32(), FCR_RFIFOR_MASK_U32);
    /* Transmit FIFO reset */
    REG_BIT_SET32(UART0_FCR_ADDR32(), FCR_XFIFOR_MASK_U32);

    if(pHwChannelConfig->RxMode == UART_INTERRUPT_MODE)
    {
        /* Enable receive line status interrupt */
        REG_BIT_SET32(UART0_IER_ADDR32(), IER_ELSI_MASK_U32);
    }
    else
    {
        REG_BIT_CLEAR32(UART0_IER_ADDR32(), IER_ELSI_MASK_U32);
    }

    REG_BIT_SET32(UART0_MCR_ADDR32(), MCR_DTR_MASK_U32);
    REG_BIT_SET32(UART0_MCR_ADDR32(), MCR_RTS_MASK_U32);

    return E_OK;
}

/**
* @brief   Uart write data.
* @details Function to copy the transmit data from specified memory location(App buffer) to TXFIFO.
*
* @param[in]     ChannelConfigPtr     Channel configuration address
*                ChannelInfoPtr       Address of channel information
*
*/
void Uart_Ipw_Write(Uart_ChannelInfoType *const ChannelInfoPtr, const Uart_ChannelConfigType *const ChannelConfigPtr)
{
    Uart_MemType *BuffPtr;
    uint16 TempUartWriteData;
    uint8 WriteCount;
    uint8 NumBytesWrite;
    uint8 FrameLength;
    uint8 StepSize;

    BuffPtr = ChannelInfoPtr->TxBuffPtr;
    FrameLength = ChannelConfigPtr->FrameLength;

    if(ChannelInfoPtr->TxDataLeft <= UART_BUFFER_SIZE)
    {
        /* Update number of bytes update in FIFO with number of bytes left */
        NumBytesWrite = (uint8)ChannelInfoPtr->TxDataLeft;

        if(FrameLength >= UART_NINEBIT_DATLEN)
        {
            StepSize = UART_STEPSIZE_2BYTE;
        }
        else
        {
            StepSize = UART_STEPSIZE_1BYTE;
        }

        if(NumBytesWrite > StepSize)
        {
            NumBytesWrite -= StepSize;
        }
    }
    else
    {
        /* Update number of bytes update in FIFO with fifo size */
        NumBytesWrite = UART_BUFFER_SIZE;
    }

    /* Initiate write count with value 0, Extract frame length */
    /* Set write count with 0. */
    /* Initiate write counter with zero */
    WriteCount = 0U;

    while(WriteCount < NumBytesWrite)
    {
        if(FrameLength < UART_NINEBIT_DATLEN)
        {
            /* Update TXFIFO */
            if((REG_READ32(UART0_LSR_ADDR32()) & LSR_THRE_MASK_U32) != 0U)
            {
                REG_WRITE32(UART0_THR_ADDR32(), (uint32)BuffPtr[WriteCount]);
                WriteCount += UART_TXFIFOCONREG_INW_1BYTE;
            }
        }
        else
        {
            /* Prepare 16 bits data for transmision */
            if((REG_READ32(UART0_LSR_ADDR32()) & LSR_THRE_MASK_U32) != 0U)
            {
                TempUartWriteData = BuffPtr[WriteCount];
                TempUartWriteData |= (uint16)(((uint16)BuffPtr[WriteCount + 1U]) << UART_SHIFT_EIGHT_BIT);
                REG_WRITE32(UART0_THR_ADDR32(), (uint32)TempUartWriteData);
                WriteCount += UART_TXFIFOCONREG_INW_2BYTE;
            }
        }
    }

    /* Update channel information */
    ChannelInfoPtr->TxDataLeft -= NumBytesWrite;
    ChannelInfoPtr->TxBuffPtr = &BuffPtr[NumBytesWrite];
    ChannelInfoPtr->TotalDataTxd += NumBytesWrite;

    #if (UART_TX_MODE != UART_POLLING_MODE)
    /* Check if write operation in interrupt mode */
    if(ChannelConfigPtr->TxMode != UART_POLLING_MODE)
    {
        Uart_Ipw_EnableTransmitInterrupt();
    }
    #endif
}

/**
* @brief   Uart trasmit complete.
* @details Function to handle transmit complete and call notification function.
*
* @param[in]     ChannelConfigPtr     Channel configuration pointer
*                ChannelInfoPtr      Pointer to channel information
*
*/
void Uart_Ipw_TrasmitComplete(Uart_ChannelInfoType *const ChannelInfoPtr, const Uart_ChannelConfigType *const ChannelConfigPtr)
{
    #if (UART_TX_MODE != UART_POLLING_MODE)
    /* Check if write operation in interrupt mode */
    if(ChannelConfigPtr->TxMode != UART_POLLING_MODE)
    {
        Uart_Ipw_DisableTransmitInterrupt();
    }
    #endif

    /* Clear interrupts */
    REG_READ32(UART0_IIR_ADDR32());

    /* Transmit FIFO reset */
    REG_BIT_SET32(UART0_FCR_ADDR32(), FCR_XFIFOR_MASK_U32);

    /* Reset channel information */
    ChannelInfoPtr->TxBuffPtr = NULL_PTR;
    ChannelInfoPtr->TotalDataTxd = 0U;
    ChannelInfoPtr->TxDataLeft = 0U;
    /* Reset chgannel state */
    ChannelInfoPtr->ChanTxState = UART_TX_IDLE;

    /* Check transmit notification configured */
    if(ChannelConfigPtr->UartNotif.UartTransmitNotifPtr != NULL_PTR)
    {
        /* Call configured transmit notification function */
        ChannelConfigPtr->UartNotif.UartTransmitNotifPtr(UART_E_NO_ERR);
    }
}

/**
* @brief   Uart read.
* @details Function to copy the data from the RX FIFO buffer to the user specified memory location(App Buffer).
*
* @param[in]     ChannelConfigPtr    Channel configuration pointer
*                ChannelInfoPtr      Pointer to channel information
*                ReceiveFillLevel    RXFIFO filled level
*
*/
void Uart_Ipw_Read(Uart_ChannelInfoType *const ChannelInfoPtr, const Uart_ChannelConfigType *const ChannelConfigPtr,
                       const uint8 ReceiveFillLevel)
{
    Uart_MemType *BuffPtr;
    uint16 TempReadWord;
    uint8 UartFrameLen;
    uint8 ReadCount;

    BuffPtr =  ChannelInfoPtr->RxBuffPtr;

    /* Extract Uart frame length */
    UartFrameLen = ChannelConfigPtr->FrameLength;

    ReadCount = 0U;

    /* Copy all receive bytes in application buffer */
    while(((REG_READ32(UART0_LSR_ADDR32()) & LSR_DR_MASK_U32) != 0U) && (ReadCount < ChannelInfoPtr->RxDataLeft))
    {
        /* Check frame size is 9 bit */
        if(UartFrameLen >= UART_NINEBIT_DATLEN)
        {
            /* Prepare 16 bits data and update application buffer */
            TempReadWord = (uint16)(REG_READ32(UART0_RBR_ADDR32()));
            BuffPtr[ReadCount] = (Uart_MemType)(TempReadWord);
            BuffPtr[ReadCount + 1U] = (Uart_MemType)(TempReadWord >>  UART_SHIFT_EIGHT_BIT);
            /* Update local pointer and read count */
            ReadCount = ReadCount + UART_STEPSIZE_2BYTE;
        }
        else
        {
            /* Update application buffer  */
            BuffPtr[ReadCount] = (Uart_MemType)REG_READ32(UART0_RBR_ADDR32());
            /* Update read count  */
            ReadCount = ReadCount + UART_STEPSIZE_1BYTE;
        }
    }

    /* Update Uart channel info with total data received */
    ChannelInfoPtr->RxDataLeft -= ReadCount;
    ChannelInfoPtr->TotalDataRxd += ReadCount;

    /* Update read memory pointer */
    ChannelInfoPtr->RxBuffPtr = &BuffPtr[ReadCount];

    REG_READ32(UART0_IIR_ADDR32());

    if(ChannelInfoPtr->RxDataLeft == 0U)
    {
        /* Receive FIFO reset */
        REG_BIT_SET32(UART0_FCR_ADDR32(), FCR_RFIFOR_MASK_U32);

        #if (UART_RX_MODE != UART_POLLING_MODE)
        /* Check if read operation in interrupt mode */
        if(ChannelConfigPtr->RxMode != UART_POLLING_MODE)
        {
            Uart_Ipw_DisableReceiveInterrupt();
        }
        #endif

        ChannelInfoPtr->RxBuffPtr = NULL_PTR;
        ChannelInfoPtr->TotalDataRxd = 0U;
        ChannelInfoPtr->RxIntLevel = 0U;
        ChannelInfoPtr->RxNotfn = UART_RX_NOTFN_TRIGGERED;
        ChannelInfoPtr->ChanRxState = UART_RX_IDLE;

        /* Check receive notification configured */
        if(ChannelConfigPtr->UartNotif.UartReceiveNotifPtr != NULL_PTR)
        {
            /* Call the read notification function */
            ChannelConfigPtr->UartNotif.UartReceiveNotifPtr(UART_E_NO_ERR);
        }
    }
}

/**
* @brief   Uart receive error handle.
* @details This function is called when receive error occur Uart channel.
*
* @param[in]     ChannelConfigPtr    Channel configuration address
*                ChannelInfoPtr      Pointer to Uart Channel Information
*
*/
void Uart_Ipw_ReceiveError(const Uart_ChannelConfigType *const ChannelConfigPtr, Uart_ChannelInfoType *const ChannelInfoPtr)
{
    Uart_ErrorIdType RuntimeErrorId = UART_E_NO_ERR;
    uint32 Flag;
    uint8 RecFillLevel;

    Flag = REG_READ32(UART0_LSR_ADDR32());

    /* Check parity error */
    if ((Flag & LSR_PE_MASK_U32) != 0U)
    {
        RuntimeErrorId = UART_E_PARITY_ERR;
    }
    /* Check frame error */
    else if((Flag & LSR_FE_MASK_U32) != 0U)
    {
        RuntimeErrorId = UART_E_FRAME_ERR;
    }
    else if((Flag & LSR_OE_MASK_U32) != 0U)
    {
        RuntimeErrorId = UART_E_RXFIFO_OVERFLOW;
    }

    if(RuntimeErrorId == UART_E_RXFIFO_OVERFLOW)
    {
        RecFillLevel = (uint8)REG_READ32(UART0_RFL_ADDR32());
        Uart_Ipw_Read(ChannelInfoPtr, ChannelConfigPtr, RecFillLevel);
    }

    /* Receive FIFO reset */
    REG_BIT_SET32(UART0_FCR_ADDR32(), FCR_RFIFOR_MASK_U32);

    ChannelInfoPtr->TotalDataRxd = 0U;

    ChannelInfoPtr->RxNotfn = UART_RX_NOTFN_TRIGGERED;
    /* Reset channel rx state */
    ChannelInfoPtr->ChanRxState = UART_RX_IDLE;

    if(ChannelConfigPtr->UartNotif.UartReceiveNotifPtr != NULL_PTR)
    {
        /*Call receive notification function */
        ChannelConfigPtr->UartNotif.UartReceiveNotifPtr(RuntimeErrorId);
    }

}


#if(UART_RX_MODE != UART_POLLING_MODE)
/**
* @brief            Uart Rx Interrupt handler function.
* @details          IRQ handler for RXFIFO level interrupts.
*
* @param[in]    HwUnit  Uart channel number.
*
* @return           void
*/
void Uart_IsrReceive(const uint8 HwUnit, Uart_ChannelInfoType *const ChannelInfoPtr,const Uart_ChannelConfigType *const ChannelConfigPtr)
{
    uint8 FillLevel;

    if(HwUnit < UART_MAX_HW_UNIT)
    {
        FillLevel = REG_READ32(UART0_RFL_ADDR32());

        /* Check receive notification already triggered */
        if (ChannelInfoPtr->RxNotfn != UART_RX_NOTFN_TRIGGERED)
        {
            /* Check channel read operation is initiate */
            if((ChannelInfoPtr->ChanRxState == UART_RX_IN_PROGRESS) && \
                (FillLevel >= ChannelInfoPtr->RxIntLevel) && \
                ((REG_READ32(UART0_IER_ADDR32()) & IER_ERBFI_MASK_U32) != 0U) && \
                ((REG_READ32(UART0_LSR_ADDR32()) & LSR_DR_MASK_U32) != 0U))
            {
                /* Handle received data */
                Uart_Ipw_Read(ChannelInfoPtr, ChannelConfigPtr, FillLevel);
            }
        }
        else
        {
            ChannelInfoPtr->RxNotfn = UART_RX_NOTFN_NOT_TRIGGERED;
        }
    }
}
#endif

#if(UART_TX_MODE != UART_POLLING_MODE)
/**
* @brief            Uart Tx Interrupt handler function.
* @details          IRQ handler for TXFIFO level interrupts.
*
* @param[in,out]    HwUnit  Uart channel number.
*
* @return           void
*/
void Uart_IsrTransmit(const uint8 HwUnit, Uart_ChannelInfoType *const ChannelInfoPtr,const Uart_ChannelConfigType *const ChannelConfigPtr)
{
    uint8 FillLevel;

    if(HwUnit < UART_MAX_HW_UNIT)
    {
        FillLevel = REG_READ32(UART0_TFL_ADDR32());

        /* Check spurious interrupt */
        if((FillLevel == 0U) && \
        (ChannelInfoPtr->ChanTxState == UART_TX_IN_PROGRESS) && \
        ((REG_READ32(UART0_LSR_ADDR32()) & LSR_THRE_MASK_U32) != 0U) && \
        ((REG_READ32(UART0_IER_ADDR32()) & IER_ETBEI_MASK_U32) != 0U))
        {
            if(ChannelInfoPtr->TxDataLeft == 0U)
            {
                /* handle transmit complete*/
                Uart_Ipw_TrasmitComplete(ChannelInfoPtr, ChannelConfigPtr);
            }
            else
            {
                /* Prepare TXFIFO for next transmition */
                Uart_Ipw_Write(ChannelInfoPtr, ChannelConfigPtr);
            }

        }

    }
}
#endif

#if((UART_TX_MODE != UART_POLLING_MODE)||(UART_RX_MODE != UART_POLLING_MODE))
/**
* @brief            Uart error Interrupt handler function.
* @details          IRQ handler for error occurred during reception and handle transmit complete interrupt.
*
* @param[in,out]    HwUnit  Uart channel number.
*
* @return           void
*/
void Uart_IsrError(const uint8 HwUnit, Uart_ChannelInfoType *const ChannelInfoPtr,const Uart_ChannelConfigType *const ChannelConfigPtr)
{
    if(HwUnit < UART_MAX_HW_UNIT)
    {
        //if(ChannelInfoPtr->ChanRxState == UART_RX_IN_PROGRESS)
        {
            if(ChannelInfoPtr->RxNotfn == UART_RX_NOTFN_NOT_TRIGGERED)
            {
                Uart_Ipw_ReceiveError(ChannelConfigPtr, ChannelInfoPtr);
            }

            ChannelInfoPtr->RxNotfn = UART_RX_NOTFN_NOT_TRIGGERED;
        }
    }
}
#endif

#if (UART_DEINIT_API == STD_ON)
void Uart_Ipw_Reset(void)
{
    uint32 CtlRstReg1Val;

    /* Reset Uart0 */
    CtlRstReg1Val = REG_READ32(WRAP_CK_RST_SW_RST_1_ADDR32());
    CtlRstReg1Val &= ~(SW_RST_1_SAFE_UART0_SW_PRST_MASK_U32 | SW_RST_1_SAFE_UART0_SW_RST_MASK_U32);
    REG_WRITE32(WRAP_CK_RST_SW_RST_1_ADDR32(), CtlRstReg1Val);

    /* Clear the read and write interrupts*/
    REG_READ32(UART0_IIR_ADDR32());
}
#endif

#define UART_STOP_SEC_CODE
    /** @violates @ref Uart_IPW_C_REF_1 Only preprocessor statements and comments before "#include" */
    /** @violates @ref Uart_IPW_C_REF_2 Repeated include file MemMap.h */
#include "Uart_MemMap.h"

