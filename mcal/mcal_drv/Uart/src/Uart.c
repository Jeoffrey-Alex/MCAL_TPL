/**
*   @file    Uart.c
*   @implements Uart.c_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Uart - Implementation of external interface.
*   @details High level validation of the data managed to/from high level.
*
*   @addtogroup Uart
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           :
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

/**
* @brief Uart.c shall include Uart.h
*/
#include "Uart.h"

/* Get the prototypes of IPW functions. */
#include "Uart_Ipw.h"

#if (UART_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif /* (Uart_DEV_ERROR_DETECT == STD_ON) */



/*==================================================================================================
                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/


/*==================================================================================================
                                       LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/
#define UART_START_SEC_VAR_NO_INIT_8
/**
* @violates @ref Uart_c_REF_2 Only preprocessor statements and comments before '#include' MemMap.h */
/** @violates @ref Uart_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Uart_MemMap.h"

/**
* @brief            Uart driver status.
*/
static uint8 Uart_InitStatus;

static uint8 Uart_IsAvailable;

#define UART_STOP_SEC_VAR_NO_INIT_8
/**
* @violates @ref Uart_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor statements and
* comments before '#include' MemMap.h
*/
/** @violates @ref Uart_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Uart_MemMap.h"

#define UART_START_SEC_VAR_NO_INIT_UNSPECIFIED
/**
* @violates @ref Uart_c_REF_2 Only preprocessor statements and comments before '#include' MemMap.h */
/** @violates @ref Uart_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Uart_MemMap.h"

/**
* @brief            Local copy of the pointer to the configuration data
*/
/**
* @violates @ref Uart_c_REF_6 Violates MISRA 2004 Required Rule 8.10, global declaration of function
*/
const Uart_ConfigType *Uart_ConfigPtr = NULL_PTR;

/**
* @brief            Variable hold runtime information of all configured Uart channel.
*/
static Uart_ChannelInfoType Uart_ChannelInfo[1];

#define UART_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/**
* @violates @ref Uart_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor statements and
* comments before '#include' MemMap.h
*/
/** @violates @ref Uart_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Uart_MemMap.h"

/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/


/*==================================================================================================
                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
                                       LOCAL FUNCTIONS
==================================================================================================*/
#define UART_START_SEC_CODE
/**
* @violates @ref Uart_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor statements and
* comments before '#include' MemMap.h
*/
/** @violates @ref Uart_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Uart_MemMap.h"

#if (UART_RX_MODE != UART_INTERRUPT_MODE)
/**
* @brief            Uart read main function.
* @details          Schedule function to handle receives operation in polling mode
*
* @param[in]        None
*
* @return           void
*
*/
void Uart_MainFunction_Read(void)
{
    const Uart_ChannelConfigType *ChannelConfigPtr;
    Uart_ChannelInfoType *ChannelInfoPtr;
    uint8 ChannelNo;
    uint8 MaxChannel;
    uint8 RecFillLevel = 0;

    if(Uart_IsAvailable == 0u)
    {
        return ;
    }

    #if (UART_DEV_ERROR_DETECT == STD_ON)

    /* Check uart driver is initialized  */
    if (Uart_InitStatus != UART_UNINITIALISED)
    #endif
    {
        MaxChannel = Uart_ConfigPtr->NoOfChannels;

        for(ChannelNo = 0U; ChannelNo < MaxChannel; ChannelNo++)
        {
            ChannelConfigPtr = &(Uart_ConfigPtr->ChannelConfigPtr[ChannelNo]);
            ChannelInfoPtr = &Uart_ChannelInfo[ChannelNo];

            /* Check read configure in polling mode and receive in progress */
            if((ChannelConfigPtr->RxMode == UART_POLLING_MODE) && \
                (ChannelInfoPtr->ChanRxState == UART_RX_IN_PROGRESS))
            {
                ChannelInfoPtr->ChanRxState = UART_RX_FIFO_COPY_IN_PROGRESS;

                /* Check receive error flag set */
                if((REG_READ32(UART0_LSR_ADDR32()) & (LSR_RFE_MASK_U32 | LSR_OE_MASK_U32)) != 0U)
                {
                    Uart_Ipw_ReceiveError(ChannelConfigPtr, ChannelInfoPtr);
                }
                else
                {
                    /* Extract received data filled level */
                    RecFillLevel = (uint8)REG_READ32(UART0_RFL_ADDR32());

                    if((RecFillLevel > 0U) && ((REG_READ32(UART0_LSR_ADDR32()) & LSR_DR_MASK_U32) != 0U))
                    {
                        Uart_Ipw_Read(ChannelInfoPtr, ChannelConfigPtr, RecFillLevel);
                    }

                    if(ChannelInfoPtr->ChanRxState == UART_RX_FIFO_COPY_IN_PROGRESS)
                    {
                        ChannelInfoPtr->ChanRxState = UART_RX_IN_PROGRESS;
                    }
                }
            }
        }
    }
}
#endif /* ( UART_RX_MODE != UART_INTERRUPT_MODE ) */

#if(UART_TX_MODE != UART_INTERRUPT_MODE)
/**
* @brief            Uart write main function.
* @details          Schedule function to handle transmits operation in polling mode
*
* @param[in]        None
*
* @return           void
*
*/
void Uart_MainFunction_Write(void)
{
    const Uart_ChannelConfigType *ChannelConfigPtr;
    Uart_ChannelInfoType *ChannelInfoPtr;
    uint8 CfgCount;
    uint8 MaxChannel;

    if(Uart_IsAvailable == 0u)
    {
        return ;
    }

    #if (UART_DEV_ERROR_DETECT == STD_ON)
    /* Check uart driver is initialized  */
    if (Uart_InitStatus != UART_UNINITIALISED)
    #endif
    {
        MaxChannel = Uart_ConfigPtr->NoOfChannels;
        for(CfgCount = 0U; CfgCount < MaxChannel; CfgCount++)
        {
            ChannelConfigPtr = &(Uart_ConfigPtr->ChannelConfigPtr[CfgCount]);
            ChannelInfoPtr = &Uart_ChannelInfo[CfgCount];
            /* Check channel configure in polling mode and write operation on going */
            if((ChannelConfigPtr->TxMode == UART_POLLING_MODE) && \
                (ChannelInfoPtr->ChanTxState == UART_TX_IN_PROGRESS))
            {
                /* Set tx in copy state */
                ChannelInfoPtr->ChanTxState = UART_TX_FIFO_COPY_IN_PROGRESS;
                /* Check last frame transmit in progress */
                if(ChannelInfoPtr->TxDataLeft == 0U)
                {
                    if((REG_READ32(UART0_LSR_ADDR32()) & LSR_TEMT_MASK_U32) != 0U)
                    {
                        /* handle transmit complete*/
                        Uart_Ipw_TrasmitComplete(ChannelInfoPtr, ChannelConfigPtr);
                    }
                }
                else if((REG_READ32(UART0_LSR_ADDR32()) & LSR_THRE_MASK_U32) != 0U)
                {
                    /* Prepare TXFIFO for next transmition */
                    Uart_Ipw_Write(ChannelInfoPtr, ChannelConfigPtr);
                }
                else
                {
                    /* Do nothing */
                }

                if(ChannelInfoPtr->ChanTxState == UART_TX_FIFO_COPY_IN_PROGRESS)
                {
                    ChannelInfoPtr->ChanTxState = UART_TX_IN_PROGRESS;
                }
            }
        }
    }
}
#endif /* (UART_TX_MODE != UART_INTERRUPT_MODE) */

/**
* @brief            Uart driver initialization function.
* @details          Function initialize all Uart configured channels.
*
* @param[in]        pConfigPtr Pointer to Uart driver configuration set
*
* @return           void
*
*/
void Uart_Init(const Uart_ConfigType *const pConfigPtr)
{
    Uart_ChannelInfoType *ChannelInfoPtr;
    const Uart_ChannelConfigType *ChannelConfigPtr;
    uint8 ChannelCounter;
    uint8 MaxChannel;
    uint8 InitFailureCounter = 0;

    if(UART0_AVAILABLE) //PRQA S 0404
    {
        Uart_IsAvailable = 1u;
    }
    else
    {
        Uart_IsAvailable = 0u;
        return;
    }

    #if (UART_DEV_ERROR_DETECT == STD_ON)
    Std_ReturnType DevErrorStatus = E_OK;

    /* Check for NULL pointer passed */
    if(pConfigPtr == NULL_PTR)
    {
        (void)Det_ReportError(UART_MODULE_ID, UART_INSTANCE_ID, UART_SID_INIT, UART_E_INIT_FAILED);
        DevErrorStatus  = E_NOT_OK;
    }
    /* Check Uart driver is initialized */
    else if(Uart_InitStatus == UART_INITIALISED)
    {
        (void)Det_ReportError(UART_MODULE_ID, UART_INSTANCE_ID, UART_SID_INIT, UART_E_ALREADY_INITIALIZED);
        DevErrorStatus  = E_NOT_OK;
    }
    else
    {
    /* Do Nothing */
    }

    /* Check DET is set */
    if(DevErrorStatus == (Std_ReturnType)E_OK)
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */
    {
        MaxChannel = pConfigPtr->NoOfChannels;

        /* Initialize all configured channel */
        for(ChannelCounter = 0U; ChannelCounter < MaxChannel; ChannelCounter++)
        {
            ChannelConfigPtr = &(pConfigPtr->ChannelConfigPtr[ChannelCounter]);
            ChannelInfoPtr = &Uart_ChannelInfo[ChannelCounter];

            /* Initialize the Uart hardware */
            if((Std_ReturnType)E_NOT_OK == Uart_Ipw_Init(ChannelConfigPtr))
            {
                InitFailureCounter++;
            }

            /* Set Uart channel state to init */
            ChannelInfoPtr->ChanTxState = UART_TX_IDLE;
            ChannelInfoPtr->ChanRxState = UART_RX_IDLE;
        }

        if(0U == InitFailureCounter)
        {
            /* Set uart configuration pointer */
            Uart_ConfigPtr = pConfigPtr;

            #if (UART_DEV_ERROR_DETECT == STD_ON)
            /* Set driver state to init  */
            Uart_InitStatus = UART_INITIALISED;
            #endif
        }
        #if (UART_DEV_ERROR_DETECT == STD_ON)
        else
        {
            /* Set driver state to un-initialized */
            Uart_InitStatus = UART_UNINITIALISED;
        }
        #endif
    }
}

#if (UART_DEINIT_API == STD_ON)
/**
* @brief            Uart driver deinitialization function.
* @details          Uart driver deinitialization function.
*
* @param[in]        none
*
* @return           void
*
*/
void Uart_DeInit(void)
{
    #if ((UART_RX_MODE != UART_POLLING_MODE) || (UART_TX_MODE != UART_POLLING_MODE))
    const Uart_ChannelConfigType *ChannelConfigPtr;
    #endif
    Uart_ChannelInfoType *ChannelInfoPtr;
    uint8 MaxChannel;
    uint8 Channel;

    if(Uart_IsAvailable == 0u)
    {
        return ;
    }

    #if(UART_DEV_ERROR_DETECT == STD_ON)
    /* Check uart driver is initialized  */
    if(Uart_InitStatus == UART_UNINITIALISED)
    {
        (void)Det_ReportError(UART_MODULE_ID, UART_INSTANCE_ID, UART_SID_DEINIT, UART_E_UNINIT);
    }
    else
    #endif
    {

        #if (UART_DEV_ERROR_DETECT == STD_ON)
        /* Set Uart driver un-initialization state */
        Uart_InitStatus = UART_UNINITIALISED;
        #endif

        Uart_Ipw_Reset();

        /* Extract total number of channel's configured. */
        MaxChannel = Uart_ConfigPtr->NoOfChannels;

        for(Channel = 0U; Channel < MaxChannel; Channel++)
        {
            #if ((UART_RX_MODE != UART_POLLING_MODE) || (UART_TX_MODE != UART_POLLING_MODE))
            ChannelConfigPtr = &(Uart_ConfigPtr->ChannelConfigPtr[Channel]);
            #endif
            ChannelInfoPtr = &Uart_ChannelInfo[Channel];

            /* Reset channel information */
            ChannelInfoPtr->ChanTxState = UART_TX_IDLE;
            ChannelInfoPtr->ChanRxState = UART_RX_IDLE;
            ChannelInfoPtr->TxDataLeft = 0U;
            ChannelInfoPtr->RxDataLeft = 0U;
            ChannelInfoPtr->TotalDataTxd = 0U;
            ChannelInfoPtr->TotalDataRxd = 0U;
            ChannelInfoPtr->TxBuffPtr = NULL_PTR;
            ChannelInfoPtr->RxBuffPtr = NULL_PTR;
            ChannelInfoPtr->RxIntLevel = 0U;

            #if (UART_RX_MODE != UART_POLLING_MODE)
            /* Check channel RX configured in polling mode */
            if(ChannelConfigPtr->RxMode != UART_POLLING_MODE)
            {
                Uart_Ipw_DisableReceiveInterrupt();
            }
            #endif

            #if (UART_TX_MODE != UART_POLLING_MODE)
            /* Check channel TX configured in polling mode */
            if(ChannelConfigPtr->TxMode != UART_POLLING_MODE)
            {
                Uart_Ipw_DisableTransmitInterrupt();
            }
            #endif
        }
    }
}
#endif

/**
* @brief            Uart read function.
* @details          Api to configure the given UART Channel for reception of the specified number
*                   of data bytes and the memory location to be used to store the received data.
*
* @param[in]        Channel     Uart channel to be addressed.
*                   pMemPtr      Memory location where data needs to be stored.
*                   Size        Number of data bytes to be received.If channel frame length configured
*                               with greater than 8 bit then number of bytes should be multiple of 2.
*
*
* @return          UART_E_OK    Read operation was initiated successfully.
*                  UART_E_NOT_OK Read operation couldn't be initiated due to development errors.
*                  UART_E_BUSY  Uart channel is busy with other read operation.
*/
Uart_ReturnType Uart_Read(const Uart_ChannelIdType Channel,
                          Uart_MemType *const pMemPtr,
                          const Uart_SizeType Size)
{
    Uart_ChannelInfoType* ChannelInfoPtr;
    Uart_ReturnType RetValue;

    RetValue = UART_E_OK;
    ChannelInfoPtr = &Uart_ChannelInfo[Channel];

    if(Uart_IsAvailable == 0u)
    {
        return UART_E_NOT_OK;
    }

    /* Check read operation is ongoing for same channel */
    if(ChannelInfoPtr->ChanRxState != UART_RX_IDLE)
    {
        RetValue = UART_E_BUSY;
    }
    else
    {
        #if (UART_DEV_ERROR_DETECT == STD_ON)
            ChannelInfoPtr = &Uart_ChannelInfo[Channel];
        #endif

        /* Update Uart_ChannelInfo for Read Operation */
        ChannelInfoPtr->ChanRxState = UART_RX_PREP_IN_PROGRESS;
        ChannelInfoPtr->RxBuffPtr = pMemPtr;
        ChannelInfoPtr->RxDataLeft = Size;
        ChannelInfoPtr->TotalDataRxd = 0U;
        ChannelInfoPtr->RxNotfn = UART_RX_NOTFN_NOT_TRIGGERED;
        ChannelInfoPtr->RxIntLevel = 0;

        /* Receive FIFO reset */
        REG_BIT_SET32(UART0_FCR_ADDR32(), FCR_RFIFOR_MASK_U32);

        ChannelInfoPtr->ChanRxState = UART_RX_IN_PROGRESS;
        #if (UART_RX_MODE != UART_POLLING_MODE)
        /* Check read operation for current channel configured in interrupt mode */
        if(Uart_ConfigPtr->ChannelConfigPtr[Channel].RxMode != UART_POLLING_MODE)
        {
            /* Enable RXFIFO level and error interrupt */
            Uart_Ipw_EnableReceiveInterrupt();
        }
        #endif
    }

    return RetValue;
}

/**
* @brief            Uart write function.
* @details          Function to transmit data from user memory location (App Buffer)on to the
*                   given channel.
*
* @param[in]        Channel     Uart channel to be addressed.
*                   pMemPtr      Memory location where data needs to be stored.
*                   Size        Number of data bytes to be received.If channel frame length configured
*                               with greater than 8 bit then number of bytes should be multiple of 2.
*
* @return          UART_E_OK    Read operation was initiated successfully.
*                  UART_E_NOT_OK Read operation couldn't be initiated due to development errors.
*                  UART_E_BUSY  Uart channel is busy with other read operation.
*/
Uart_ReturnType Uart_Write(const Uart_ChannelIdType Channel,
                           Uart_MemType *const pMemPtr,
                           const Uart_SizeType Size)
{
    const Uart_ChannelConfigType *ChannelConfigPtr;
    Uart_ChannelInfoType *ChannelInfoPtr;
    Uart_ReturnType RetValue;

    RetValue = UART_E_OK;
    ChannelInfoPtr = &Uart_ChannelInfo[Channel];

    if(Uart_IsAvailable == 0u)
    {
        return UART_E_NOT_OK;
    }

    /* No other Uart write operation is in progress */
    if(ChannelInfoPtr->ChanTxState != UART_TX_IDLE)
    {
        /* Set return variable with busy. */
        RetValue = UART_E_BUSY;
    }
    else
    {
        #if (UART_DEV_ERROR_DETECT == STD_ON)
        ChannelInfoPtr = &Uart_ChannelInfo[Channel];
        #endif
        /* Update channel state */
        ChannelInfoPtr->ChanTxState = UART_TX_PREP_IN_PROGRESS;

        ChannelConfigPtr = &(Uart_ConfigPtr->ChannelConfigPtr[Channel]);

        /* Update channel info to initiate data transmision */
        ChannelInfoPtr->TxBuffPtr = pMemPtr;
        ChannelInfoPtr->TxDataLeft = Size;
        ChannelInfoPtr->TotalDataTxd = 0U;

        /* Transmit FIFO reset */
        REG_BIT_SET32(UART0_FCR_ADDR32(), FCR_XFIFOR_MASK_U32);
        ChannelInfoPtr->ChanTxState = UART_TX_IN_PROGRESS;
        /* Copy application buffer data to TXFIFO */
        Uart_Ipw_Write(ChannelInfoPtr, ChannelConfigPtr);

    }

    return RetValue;
}

/**
* @brief            Get channel status.
* @details          API to read an UART channels status.
*
* @param[in]        Channel     Uart channel to be addressed.
*
* @return           UART_BUSY_TRANSMIT    UART channel busy in transmit operation.
*                   UART_BUSY_RECEIVE    UART channel busy in receive operation.
*                   UART_BUSY_TRANSMIT_RECEIVE  UART channel busy in receive and transmit operation.
*                   UART_IDLE   Idle state (no transmits or receive operation in progress).
*/
Uart_StatusType Uart_GetStatus(const Uart_ChannelIdType Channel)
{
    Uart_StatusType UartChanState;
    const Uart_ChannelInfoType *ChannelInfoPtr;
    Uart_TxStateType ChanTxState;
    Uart_RxStateType ChanRxState;

    #if (UART_DEV_ERROR_DETECT == STD_ON)
    Uart_ReturnType ErrorFlag = UART_E_OK;

    /* Check for driver initialization */
    if (Uart_InitStatus == UART_UNINITIALISED)
    {
        (void)Det_ReportError(UART_MODULE_ID, UART_INSTANCE_ID, UART_SID_GETSTATUS, UART_E_UNINIT);

        ErrorFlag = UART_E_NOT_OK;
    }

    /* Channel state set to idle */
    UartChanState = UART_IDLE;

    if(ErrorFlag == UART_E_OK)
    #endif
    {
        ChannelInfoPtr = &Uart_ChannelInfo[Channel];

        ChanTxState = ChannelInfoPtr->ChanTxState;
        ChanRxState = ChannelInfoPtr->ChanRxState;

        /* Return state as BUSY if channel is busy in read or write operation */
        if((ChanTxState != UART_TX_IDLE) && (ChanRxState != UART_RX_IDLE))
        {
            UartChanState = UART_BUSY_TRANSMIT_RECEIVE;
        }
        else if(ChanTxState != UART_TX_IDLE)
        {
            UartChanState = UART_BUSY_TRANSMIT;
        }
        else if(ChanRxState != UART_RX_IDLE)
        {
            UartChanState = UART_BUSY_RECEIVE;
        }
        else
        {
            UartChanState = UART_IDLE;
        }
    }

    return UartChanState;
}

#if(UART_VERSION_INFO_API == STD_ON)
/**
* @brief            This function returns the Version Information for the Uart module.
* @details          This function returns the vendor id, module id, major, minor and patch version.
*
* @param[in,out]    pVersionInfo   A pointer to a variable to store version info.
*
* @return           void
*/
void Uart_GetVersionInfo(Std_VersionInfoType *const pVersionInfo)
{

  #if (UART_DEV_ERROR_DETECT == STD_ON)
  if (pVersionInfo == NULL_PTR)
  {
    /* Report to DET */
    (void)Det_ReportError(UART_MODULE_ID, UART_INSTANCE_ID, UART_SID_VERINFO, UART_E_PARAM_POINTER);
  }
  else
  #endif
  {
    /* Update version information */
    pVersionInfo->moduleID = (uint16)UART_MODULE_ID;
    pVersionInfo->vendorID = (uint16)UART_VENDOR_ID;
    pVersionInfo->sw_major_version = (uint8)UART_SW_MAJOR_VERSION;
    pVersionInfo->sw_minor_version = (uint8)UART_SW_MINOR_VERSION;
    pVersionInfo->sw_patch_version = (uint8)UART_SW_PATCH_VERSION;
  }
}
#endif

#if ((UART_TX_MODE != UART_POLLING_MODE)||(UART_RX_MODE != UART_POLLING_MODE))
/**
* @brief            Uart Interrupt handler function.
* @details          IRQ handler for Uart interrupts.
*
* @param[in]        NONE
*
* @return           void
*/
ISR(Uart_0_IrqHandle)
{
    uint32 u32RegVal;

    if(Uart_IsAvailable == 0u)
    {
        return ;
    }

    u32RegVal = REG_READ32(UART0_IIR_ADDR32());

#if(UART_RX_MODE != UART_POLLING_MODE)
    if(((u32RegVal & IIR_IID_MASK_U32) == IIR_IID_RECEIVED_DATA_VALIABLE_MASK_U32)
    || ((u32RegVal & IIR_IID_MASK_U32) == IIR_IID_CHAR_TIMEOUT_MASK_U32))
    {
        Uart_IsrReceive(UART_0, &Uart_ChannelInfo[0], &(Uart_ConfigPtr->ChannelConfigPtr[0]));
    }
#endif

#if (UART_TX_MODE != UART_POLLING_MODE)
    if((u32RegVal & IIR_IID_MASK_U32) == IIR_IID_THR_EMPTY_MASK_U32)
    {
        Uart_IsrTransmit(UART_0, &Uart_ChannelInfo[0], &(Uart_ConfigPtr->ChannelConfigPtr[0]));
    }
#endif

    if((u32RegVal & IIR_IID_MASK_U32) == IIR_IID_RECEIVER_LINE_STATUS_MASK_U32)
    {
        Uart_IsrError(UART_0, &Uart_ChannelInfo[0], &(Uart_ConfigPtr->ChannelConfigPtr[0]));
    }
}
#endif

uint8 Uart_IsIpAvailable(void)
{
   return Uart_IsAvailable;
}


#define UART_STOP_SEC_CODE
/**
* @violates @ref Uart_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor statements and
* comments before '#include' MemMap.h
*/
/** @violates @ref Uart_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Uart_MemMap.h"



