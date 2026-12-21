/**
*   @file    CDD_CANTRCV_TJA1145.c
*   @version 1.0.0
*
*   @brief   AUTOSAR CanTrcv
*   @details This file contains declarations of the functions defined by AutoSAR.
*
*   @addtogroup CanTrcv
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : CanTrcv
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/
#include "Spi.h"
#include "Spi_Cfg.h"
#include "Std_Types.h"
#include "CanTrcv_TJA1145.h"
#include "CanTrcv_TJA1145_Reg.h"
#include "CanTrcv_TJA1145_types.h"
#include "CanTrcv_TJA1145_Cfg.h"
#include "CanTrcv_TJA1145_inter.h"
#include "McalLib.h"

Spi_DataBufferType CanTrcv_30_Tja1145_SpiOutBuffer[(MAX_BLOCK_NUM)<<3];
Spi_DataBufferType CanTrcv_30_Tja1145_SpiInBuffer [(MAX_BLOCK_NUM)<<3];

static uint8 SPI_TJA1145_BYTE_READ_FLAG = 0U;   // 0:read not finish or not start, 1:read finish
static uint8 SPI_TJA1145_BYTE_WRITE_FLAG = 0U;  // 0:Write not finish or not start, 1:write finish
static uint8 SPI_TJA1145_BLOCK_WR_FLAG = 0U;  // 0:Write/Read not finish or not start, 1:write/read finish

/*Call back Function*/
void SPI_TJA1145_Byte_Job_Write_Start(void)
{
    ax_memset(&CanTrcv_30_Tja1145_SpiInBuffer[0],0, (8));
    SPI_TJA1145_BYTE_READ_FLAG = 0U;
    SPI_TJA1145_BYTE_WRITE_FLAG = 0U;
    #ifdef CANTRCV_TJA1145_DEBUG
    printf("SPI_TJA1145_JOB_Byte_Write_Start\r\n");
    printf("CanTrcv_30_Tja1145_SpiOutBuffer,%x,%x,%x,%x,%x\r\n", CanTrcv_30_Tja1145_SpiOutBuffer[0],
                                                                CanTrcv_30_Tja1145_SpiOutBuffer[1],
                                                                CanTrcv_30_Tja1145_SpiOutBuffer[2],
                                                                CanTrcv_30_Tja1145_SpiOutBuffer[3],
                                                                CanTrcv_30_Tja1145_SpiOutBuffer[4]);
    #endif
}

void SPI_TJA1145_Byte_Job_Write_End(void)
{
    SPI_TJA1145_BYTE_WRITE_FLAG = 1U;
    #ifdef CANTRCV_TJA1145_DEBUG
    printf("SPI_TJA1145_JOB_Byte_Write_End\r\n");
    printf("CanTrcv_30_Tja1145_SpiInBuffer,%x,%x,%x,%x,%x\r\n", CanTrcv_30_Tja1145_SpiInBuffer[0],
                                                                CanTrcv_30_Tja1145_SpiInBuffer[1],
                                                                CanTrcv_30_Tja1145_SpiInBuffer[2],
                                                                CanTrcv_30_Tja1145_SpiInBuffer[3],
                                                                CanTrcv_30_Tja1145_SpiInBuffer[4]);
    #endif

}

void SPI_TJA1145_Byte_Job_Read_Start(void)
{
    ax_memset(&CanTrcv_30_Tja1145_SpiInBuffer[0],0, (8));
    SPI_TJA1145_BYTE_READ_FLAG = 0U;
    SPI_TJA1145_BYTE_WRITE_FLAG = 0U;
    #ifdef CANTRCV_TJA1145_DEBUG
    printf("SPI_TJA1145_JOB_Byte_Read_Start\r\n");
    printf("CanTrcv_30_Tja1145_SpiOutBuffer,%x,%x,%x,%x,%x\r\n", CanTrcv_30_Tja1145_SpiOutBuffer[0],
                                                                CanTrcv_30_Tja1145_SpiOutBuffer[1],
                                                                CanTrcv_30_Tja1145_SpiOutBuffer[2],
                                                                CanTrcv_30_Tja1145_SpiOutBuffer[3],
                                                                CanTrcv_30_Tja1145_SpiOutBuffer[4]);
    #endif

}

void SPI_TJA1145_Byte_Job_Read_End(void)
{
    SPI_TJA1145_BYTE_READ_FLAG =1U;
    #ifdef CANTRCV_TJA1145_DEBUG
    printf("SPI_TJA1145_JOB_Byte_Read_End \r\n");
    printf("CanTrcv_30_Tja1145_SpiInBuffer,%x,%x,%x,%x,%x\r\n", CanTrcv_30_Tja1145_SpiInBuffer[0],
                                                                CanTrcv_30_Tja1145_SpiInBuffer[1],
                                                                CanTrcv_30_Tja1145_SpiInBuffer[2],
                                                                CanTrcv_30_Tja1145_SpiInBuffer[3],
                                                                CanTrcv_30_Tja1145_SpiInBuffer[4]);
    #endif
}

void SPI_TJA1145_Block_Job_RW_Start(void)
{
    ax_memset(&CanTrcv_30_Tja1145_SpiInBuffer[0],0, (MAX_BLOCK_NUM)<<3);
    SPI_TJA1145_BLOCK_WR_FLAG = 0U;
    #ifdef CANTRCV_TJA1145_DEBUG
    printf("SPI_TJA1145_JOB_Block_RW_Start\r\n");
    printf("CanTrcv_30_Tja1145_SpiOutBuffer,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x\r\n", CanTrcv_30_Tja1145_SpiOutBuffer[0],
                                                                                                    CanTrcv_30_Tja1145_SpiOutBuffer[1],
                                                                                                    CanTrcv_30_Tja1145_SpiOutBuffer[2],
                                                                                                    CanTrcv_30_Tja1145_SpiOutBuffer[3],
                                                                                                    CanTrcv_30_Tja1145_SpiOutBuffer[4],
                                                                                                    CanTrcv_30_Tja1145_SpiOutBuffer[5],
                                                                                                    CanTrcv_30_Tja1145_SpiOutBuffer[6],
                                                                                                    CanTrcv_30_Tja1145_SpiOutBuffer[7],
                                                                                                    CanTrcv_30_Tja1145_SpiOutBuffer[8],
                                                                                                    CanTrcv_30_Tja1145_SpiOutBuffer[9],
                                                                                                    CanTrcv_30_Tja1145_SpiOutBuffer[10],
                                                                                                    CanTrcv_30_Tja1145_SpiOutBuffer[11],
                                                                                                    CanTrcv_30_Tja1145_SpiOutBuffer[12],
                                                                                                    CanTrcv_30_Tja1145_SpiOutBuffer[13],
                                                                                                    CanTrcv_30_Tja1145_SpiOutBuffer[14],
                                                                                                    CanTrcv_30_Tja1145_SpiOutBuffer[15]);
    #endif
}

void SPI_TJA1145_Block_Job_RW_End(void)
{
    SPI_TJA1145_BLOCK_WR_FLAG = 1U;
    #ifdef CANTRCV_TJA1145_DEBUG
    printf("SPI_TJA1145_JOB_Block_RW_End\r\n");
    printf("CanTrcv_30_Tja1145_SpiInBuffer,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x\r\n", CanTrcv_30_Tja1145_SpiInBuffer[0],
                                                                                                CanTrcv_30_Tja1145_SpiInBuffer[1],
                                                                                                CanTrcv_30_Tja1145_SpiInBuffer[2],
                                                                                                CanTrcv_30_Tja1145_SpiInBuffer[3],
                                                                                                CanTrcv_30_Tja1145_SpiInBuffer[4],
                                                                                                CanTrcv_30_Tja1145_SpiInBuffer[5],
                                                                                                CanTrcv_30_Tja1145_SpiInBuffer[6],
                                                                                                CanTrcv_30_Tja1145_SpiInBuffer[7],
                                                                                                CanTrcv_30_Tja1145_SpiInBuffer[8],
                                                                                                CanTrcv_30_Tja1145_SpiInBuffer[9],
                                                                                                CanTrcv_30_Tja1145_SpiInBuffer[10],
                                                                                                CanTrcv_30_Tja1145_SpiInBuffer[11],
                                                                                                CanTrcv_30_Tja1145_SpiInBuffer[12],
                                                                                                CanTrcv_30_Tja1145_SpiInBuffer[13],
                                                                                                CanTrcv_30_Tja1145_SpiInBuffer[14],
                                                                                                CanTrcv_30_Tja1145_SpiInBuffer[15]);
    #endif
}

void SPI_TJA1145_Block_Seq_RW_End(void)
{
    #ifdef CANTRCV_TJA1145_DEBUG
    printf("SPI_TJA1145_SEQ_Block_RW_End\r\n");
    #endif
}

/*Local Function*/

static Std_ReturnType  CanTrcv_30_Tja1145_PrepareTxBlock(uint8 blockIdx, const CanTrcv_30_Tja1145_SpiTxBlockSeqType* blockInfo, Spi_ChannelType spiChannel,TJA1145_SPI_RW_MODE WRModeSet)
{
    /* ----- Local Variables ---------------------------------------------- */
    uint8 i;
    uint8 bufferSize;
    uint8 bufferOffset;
    Std_ReturnType retval;
    const CanTrcv_30_Tja1145_SpiTxBlockType *curBlock;
  /* ----- Implementation ----------------------------------------------- */
    curBlock = &blockInfo->block[blockIdx];
    bufferSize = curBlock->size + 1u;
    bufferOffset = (uint8)(blockIdx << 3);

    CanTrcv_30_Tja1145_SpiOutBuffer[bufferOffset] =  (curBlock->regAddr);

    /* #110 Copy data into out-buffer. */
    if (curBlock->pData != NULL_PTR)
    {
        for (i = 1; i < bufferSize; ++i)
        {
        CanTrcv_30_Tja1145_SpiOutBuffer[bufferOffset + i] = curBlock->pData[i-1U]; /* SBSW_CANTRCV_LL_TJA1145_5 */
        }
    }

    /* #120 Set up the previously initialized out-buffer as external buffer within the SPI-driver. */
    retval = Spi_SetupEB(
        spiChannel,
        &CanTrcv_30_Tja1145_SpiOutBuffer[bufferOffset],
        &CanTrcv_30_Tja1145_SpiInBuffer[bufferOffset],
        bufferSize); /* SBSW_CANTRCV_LL_TJA1145_5 */
    return retval;
}

static Std_ReturnType CanTrcv_30_Tja1145_SpiTransmit (Spi_SequenceType Sequence, boolean isSync)
{
    /* ----- Local Variables ----- */
    Std_ReturnType retval;
    /* ----- Implementation ----- */
    if (isSync == FALSE)
    {
    /* #100 Do an asynchronous SPI-transmission if required. (only asynchronous SPI-interface)*/
    retval = Spi_AsyncTransmit (Sequence);
    /* ESCAN00092619: No adaption of retval required, already either E_OK or E_NOT_OK is returned. */
    }
    else
    {
        retval = Spi_SyncTransmit (Sequence);

    }
    if (E_OK != retval)
    {
        /* Correct return value */
        retval = E_NOT_OK;
    }
    return retval;
}

static Std_ReturnType CanTrcv_30_Tja1145_Spi_Handle(const CanTrcv_30_Tja1145_SpiTxBlockSeqType* blockInfo,TJA1145_SPI_RW_MODE WRModeSet)
{

Std_ReturnType retval;
Spi_SequenceType sequence;
Spi_ChannelType spiChannel;
ax_memset(&CanTrcv_30_Tja1145_SpiOutBuffer[0],0, (MAX_BLOCK_NUM)<<3);
switch(blockInfo->numberOfBlocks) {
    case 2:{
        Spi_ChannelType spiChannel2 = SpiConf_SpiChannel_SpiChannel_CanTrcv_Block_RW2;
        Spi_ChannelType spiChannel1 = SpiConf_SpiChannel_SpiChannel_CanTrcv_Block_RW1;
        retval= CanTrcv_30_Tja1145_PrepareTxBlock   (1, blockInfo,spiChannel2,WRModeSet);
        retval |= CanTrcv_30_Tja1145_PrepareTxBlock (0, blockInfo,spiChannel1,WRModeSet);
        break;
    }
    case 1:{
        if(WRModeSet == TJA1145_Spi_ByteWrite)
        {
            spiChannel = SpiConf_SpiChannel_SpiChannel_CanTrcv_Byte_W;
        }
        else if (WRModeSet == TJA1145_Spi_ByteRead)
        {
            spiChannel = SpiConf_SpiChannel_SpiChannel_CanTrcv_Byte_R;
        }
        else
        {
            spiChannel = SpiConf_SpiChannel_SpiChannel_CanTrcv_Block_RW1; // fix ARMCC COMPILE ERROR
        }
        retval = CanTrcv_30_Tja1145_PrepareTxBlock (0, blockInfo,spiChannel,WRModeSet);
        break;
    }
    default:
        retval =  E_NOT_OK;
    break;
    return retval;
}
/* #110 Determine the correct SPI-sequence from passed parameters */
if(WRModeSet == TJA1145_Spi_ByteWrite)
{
    sequence = SpiConf_SpiSequence_SpiSequence_TJA1145_Byte_Write;
}
else if (WRModeSet == TJA1145_Spi_ByteRead)
{
    sequence = SpiConf_SpiSequence_SpiSequence_TJA1145_Byte_Read;
}
else
{
    sequence = SpiConf_SpiSequence_SpiSequence_TJA1145_Block_RW;
}

if (retval == E_OK)
{
    #ifdef CANTRCV_TJA1145_SPI_ASYNC
    retval = CanTrcv_30_Tja1145_SpiTransmit (sequence, FALSE); // default is asynchronous
    #else
    retval = CanTrcv_30_Tja1145_SpiTransmit (sequence, TRUE); // synchronous
    #endif
}

return retval;
}

/*GLOBAL FUNCTION*/

/*Mode control register (address 01h)*/
Std_ReturnType CanTrcv_Tja1145_Mode_Set (TJA1145_Mode_Control_t enMC)
{
    Std_ReturnType retVal;
    uint8 u8TimeOut = 100U;
    static  CanTrcv_30_Tja1145_SpiTxBlockSeqType ModeCtrlSetSeq ={0U};
    CanTrcv_30_Tja1145_SpiTxBlockType ModeCtrlSet= {0U};

    TJA1145_setModeControlReg_Config(enMC,&ModeCtrlSet);
    ModeCtrlSetSeq.numberOfBlocks = 1;
    ModeCtrlSetSeq.block[0] = ModeCtrlSet;
    retVal = CanTrcv_30_Tja1145_Spi_Handle(&ModeCtrlSetSeq,TJA1145_Spi_ByteWrite);
    if(retVal != E_OK)
    {
        return E_NOT_OK;
    }
    while ((SPI_TJA1145_BYTE_WRITE_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }
    if (u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_WRITE_FLAG = 0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 write timeout\r\n");
        #endif
    }
    return retVal;
}
/*Mode control register (address 01h)*/
static uint8 CanTrcv_Tja1145_Mode_Read (void)
{
    uint32 u8TimeOut = 100U;
    uint8 modeSta =0U;
    static  CanTrcv_30_Tja1145_SpiTxBlockSeqType ModeStatusReadSeq = {0U};
    CanTrcv_30_Tja1145_SpiTxBlockType ModeStatusRead = {0U};
    TJA1145_getModeControlReg_Config(&ModeStatusRead);
    ModeStatusReadSeq.numberOfBlocks = 1;
    ModeStatusReadSeq.block[0] = ModeStatusRead;
    (void)CanTrcv_30_Tja1145_Spi_Handle(&ModeStatusReadSeq,TJA1145_Spi_ByteRead);

    while ((SPI_TJA1145_BYTE_READ_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }
    if(u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_READ_FLAG = 0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 read mode control timeout\r\n");
        #endif
        return 0xFF; // error code
    }
    else
    {
        modeSta = CanTrcv_30_Tja1145_SpiInBuffer[1];
        SPI_TJA1145_BYTE_READ_FLAG = 0U;
    }
    return modeSta;
}

/*Device ID register (address 7Eh)*/
uint8 CanTrcv_Tja1145_ID_Read (void)
{
    uint8 Chip_ID;
    uint32 u8TimeOut = 100U;
    static  CanTrcv_30_Tja1145_SpiTxBlockSeqType ChipIDReadSeq = {0U};
    CanTrcv_30_Tja1145_SpiTxBlockType ChipIDRead = {0U};
    TJA1145_getIdentification_Config(&ChipIDRead);
    ChipIDReadSeq.numberOfBlocks = 1;
    ChipIDReadSeq.block[0] = ChipIDRead;
    (void)CanTrcv_30_Tja1145_Spi_Handle(&ChipIDReadSeq,TJA1145_Spi_ByteRead);

    while ((SPI_TJA1145_BYTE_READ_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }

    if(u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_READ_FLAG = 0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 read chip ID timeout\r\n");
        #endif
        return 0xFF; // error code
    }
    else
    {
        Chip_ID = CanTrcv_30_Tja1145_SpiInBuffer[1];
        SPI_TJA1145_BYTE_READ_FLAG = 0U;
        return Chip_ID;
    }
}

/*Main status register (address 03h)*/
uint8 CanTrcv_Tja1145_MainStatus_Read (void)
{
    uint32 u8TimeOut = 100U;
    uint8 mainstatus =0U;
    static CanTrcv_30_Tja1145_SpiTxBlockSeqType MainStatusReadSeq = {0U};
    CanTrcv_30_Tja1145_SpiTxBlockType MainStatusRead = {0U};
    TJA1145_getMainStatus_Config(&MainStatusRead);
    MainStatusReadSeq.numberOfBlocks = 1;
    MainStatusReadSeq.block[0] = MainStatusRead;
    (void)CanTrcv_30_Tja1145_Spi_Handle(&MainStatusReadSeq,TJA1145_Spi_ByteRead);

    while ((SPI_TJA1145_BYTE_READ_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }
    if(u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_READ_FLAG = 0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 read main status timeout\r\n");
        #endif
        return 0xFF; // error code
    }
    else
    {
        mainstatus = CanTrcv_30_Tja1145_SpiInBuffer[1];
        SPI_TJA1145_BYTE_READ_FLAG = 0U;
    }
    mainstatus &= TJA1145_MAIN_STATUS_REG_MASK;
    return mainstatus;
}

/*CAN control register (address 20h) */
Std_ReturnType CanTrcv_Tja1145_CanControl_Set ( TJA1145_CAN_Mode_Selection_t enCMC)
{
    Std_ReturnType retVal;
    uint8 u8TimeOut = 100U;
    static  CanTrcv_30_Tja1145_SpiTxBlockSeqType CanCtrlSetSeq;
    CanTrcv_30_Tja1145_SpiTxBlockType CanCtrlSet;
    #if (CANTRCV_TJA1145_PN_SUPPORT == STD_ON)
    //set CAN control: CFDC = 1, PNCOK = 1, CPNC = 1, CMC = 10
    TJA1145_setCANControl_Config(TJA1145_CFDC_CAN_FD_TOLERANCE_ENABLED,\
                                TJA1145_PNCOK_PARTIAL_NETWORK_CONFIGURATION_SUCCESSFUL,\
                                TJA1145_CPNC_CAN_SELECTIVE_WAKEUP_ENABLE,\
                                enCMC,\
                                &CanCtrlSet);
    #else
    //set CAN control: CFDC = 1, PNCOK = 0, CPNC = 0, CMC = 10
    TJA1145_setCANControl_Config(TJA1145_CFDC_CAN_FD_TOLERANCE_ENABLED,\
                                TJA1145_PNCOK_PARTIAL_NETWORK_CONFIGURATION_INVALID,\
                                TJA1145_CPNC_CAN_SELECTIVE_WAKEUP_DISABLE,\
                                enCMC,\
                                &CanCtrlSet);
    #endif
    CanCtrlSetSeq.numberOfBlocks = 1;
    CanCtrlSetSeq.block[0] = CanCtrlSet;

    retVal = CanTrcv_30_Tja1145_Spi_Handle(&CanCtrlSetSeq,TJA1145_Spi_ByteWrite);
    if(retVal != E_OK)
    {
        return E_NOT_OK;
    }
    while ((SPI_TJA1145_BYTE_WRITE_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }
    if (u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_WRITE_FLAG =0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 write timeout\r\n");
        #endif
    }
    return retVal;
}

/*Transceiver status register (address 22h)*/
uint8 CanTrcv_Tja1145_CANTrcvStatus_Read (void)
{
    uint32 u8TimeOut = 100U;
    uint8 Trcvstatus =0U;
    static CanTrcv_30_Tja1145_SpiTxBlockSeqType TrcvStatusReadSeq = {0U};
    CanTrcv_30_Tja1145_SpiTxBlockType TrcvStatusRead = {0U};
    TJA1145_getTrcvStatus_Config(&TrcvStatusRead);
    TrcvStatusReadSeq.numberOfBlocks = 1;
    TrcvStatusReadSeq.block[0] = TrcvStatusRead;
    (void)CanTrcv_30_Tja1145_Spi_Handle(&TrcvStatusReadSeq,TJA1145_Spi_ByteRead);

    while ((SPI_TJA1145_BYTE_READ_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }

    if(u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_READ_FLAG = 0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 read Trcv status timeout\r\n");
        #endif
        return 0xFF; // error code
    }
    else
    {
        Trcvstatus = CanTrcv_30_Tja1145_SpiInBuffer[1];
        SPI_TJA1145_BYTE_READ_FLAG = 0U;
    }
    return Trcvstatus;
}

/*Transceiver status register (address 22h)*/
Std_ReturnType CanTrcv_Tja1145_CANTrcvStatus_Clr (void)
{
    Std_ReturnType retVal;
    uint32 u8TimeOut = 100U;
    static CanTrcv_30_Tja1145_SpiTxBlockSeqType TrcvStatusClrSeq = {0U};
    CanTrcv_30_Tja1145_SpiTxBlockType TrcvStatusClr = {0U};
    TJA1145_ClearTrcvStatus_Config(&TrcvStatusClr);
    TrcvStatusClrSeq.numberOfBlocks = 1;
    TrcvStatusClrSeq.block[0] = TrcvStatusClr;
    retVal = CanTrcv_30_Tja1145_Spi_Handle(&TrcvStatusClrSeq,TJA1145_Spi_ByteWrite);

    while ((SPI_TJA1145_BYTE_WRITE_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }

    if(u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_WRITE_FLAG = 0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 clear Trcv status timeout\r\n");
        #endif
        return 0xFF; // error code
    }
    return retVal;
}


#if (CANTRCV_TJA1145_PN_SUPPORT == STD_ON)
/*Data rate register (address 26h)*/
Std_ReturnType CanTrcv_Tja1145_PNRate_Set (TJA1145_CAN_Data_Rate_t enCDR)
{
    Std_ReturnType retVal;
    uint8 u8TimeOut = 100U;

    static CanTrcv_30_Tja1145_SpiTxBlockSeqType DataRateSetSeq;
    CanTrcv_30_Tja1145_SpiTxBlockType DataRateSet;
    TJA1145_setDataRate_Config(enCDR,&DataRateSet);
    DataRateSetSeq.numberOfBlocks = 1;
    DataRateSetSeq.block[0] = DataRateSet;
    retVal = CanTrcv_30_Tja1145_Spi_Handle(&DataRateSetSeq,TJA1145_Spi_ByteWrite);
    if(retVal != E_OK)
    {
        return E_NOT_OK;
    }
    while ((SPI_TJA1145_BYTE_WRITE_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }
    if (u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_WRITE_FLAG = 0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 write timeout\r\n");
        #endif
    }
    return retVal;
}

/*ID registers 0 to 3 (addresses 29h to 2Ah), 11 bit CAN ID*/
Std_ReturnType CanTrcv_Tja1145_PnIdentifier_Set(uint16 CANID_Wake)
{
    Std_ReturnType retVal;
    uint8 u8TimeOut = 100U;
    // Example :wakeup id 0x7A5:  0111 10/10 0101
    static CanTrcv_30_Tja1145_SpiTxBlockSeqType WakeUpID_B05_SetSeq;
    CanTrcv_30_Tja1145_SpiTxBlockType WakeUpID_B05_Set;
    // BIT 5 ~ BIT 0 : 0X25
    uint8 WakeUpID_B05 = (uint8)(CANID_Wake & 0x3F);
    TJA1145_setCANIdentifier2_Config(WakeUpID_B05,0X0,&WakeUpID_B05_Set);
    WakeUpID_B05_SetSeq.numberOfBlocks = 1;
    WakeUpID_B05_SetSeq.block[0] = WakeUpID_B05_Set;

    retVal = CanTrcv_30_Tja1145_Spi_Handle(&WakeUpID_B05_SetSeq,TJA1145_Spi_ByteWrite);
    if(retVal != E_OK)
    {
        return E_NOT_OK;
    }
    while ((SPI_TJA1145_BYTE_WRITE_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }
    if (u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_WRITE_FLAG =0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 write timeout\r\n");
        #endif
    }

    static CanTrcv_30_Tja1145_SpiTxBlockSeqType WakeUpID_B610_SetSeq;
    CanTrcv_30_Tja1145_SpiTxBlockType WakeUpID_B610_Set;
    // Example :wakeup id 0x7A5: BIT 10  ~ BIT 6 0X1E
    uint8 WakeUpID_B10B6 = (uint8)((CANID_Wake & 0x7C0)>>6);
    TJA1145_setCANIdentifier3_Config(WakeUpID_B10B6,&WakeUpID_B610_Set);
    WakeUpID_B610_SetSeq.numberOfBlocks = 1;
    WakeUpID_B610_SetSeq.block[0] = WakeUpID_B610_Set;
    u8TimeOut = 100U;
    retVal = CanTrcv_30_Tja1145_Spi_Handle(&WakeUpID_B610_SetSeq,TJA1145_Spi_ByteWrite);
    if(retVal != E_OK)
    {
        return E_NOT_OK;
    }
    while ((SPI_TJA1145_BYTE_WRITE_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }
    if (u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_WRITE_FLAG =0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 write timeout\r\n");
        #endif
    }
    return retVal;
}

/*Frame control register (address 2Fh)*/
Std_ReturnType CanTrcv_Tja1145_FrameControl_Set(void)
{
    Std_ReturnType retVal;
    uint8 u8TimeOut = 100U;
    SPI_TJA1145_BYTE_WRITE_FLAG =0;
    //Filter standard frames
    CanTrcv_30_Tja1145_SpiTxBlockSeqType FrameSetSeq;
    CanTrcv_30_Tja1145_SpiTxBlockType FrameSet;
    TJA1145_setFrameControl_Config(TJA1145_IDE_STANDARD_FRAME_FORMAT_11_BIT,
                                    TJA1145_PNDM_DATA_LENGTH_CODE_AND_DATA_FIELD_ARE_DO_NOT_CARE_FOR_WAKE_UP,
                                    TJA1145_DLC_EXPECTED_CAN_FRAME_BYTES_0,
                                    &FrameSet);
    FrameSetSeq.numberOfBlocks = 1;
    FrameSetSeq.block[0] = FrameSet;
    retVal = CanTrcv_30_Tja1145_Spi_Handle(&FrameSetSeq,TJA1145_Spi_ByteWrite);
    if(retVal != E_OK)
    {
        return E_NOT_OK;
    }
    while ((SPI_TJA1145_BYTE_WRITE_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }
    if (u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_WRITE_FLAG =0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 write timeout\r\n");
        #endif
    }
    return retVal;
}

/*ID mask registers 0 to 3 (addresses 2Bh to 2Eh)*/
/*set single filter id mask default is 0,  all ID bit is check*/

/*Data mask registers (addresses 68h to 6Fh)*/
/*set Data mask , not check data field, only CAN ID wake up*/
#endif
/*event capture status register (address 60h)*/
static Std_ReturnType CanTrcv_Tja1145_EventCaptureSta_Clear(void)
{
    Std_ReturnType retVal;
    uint32 u8TimeOut = 100U;
    static CanTrcv_30_Tja1145_SpiTxBlockSeqType EventCSClrSeq = {0U};
    CanTrcv_30_Tja1145_SpiTxBlockType EventCSClr = {0U};
    TJA1145_ClearGlobalEventStatus_Config(&EventCSClr);
    EventCSClrSeq.numberOfBlocks = 1;
    EventCSClrSeq.block[0] = EventCSClr;

    retVal = CanTrcv_30_Tja1145_Spi_Handle(&EventCSClrSeq,TJA1145_Spi_ByteWrite);

    while ((SPI_TJA1145_BYTE_WRITE_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }

    if(u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_WRITE_FLAG = 0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 clear Trcv status timeout\r\n");
        #endif
        return 0xFF; // error code
    }
    return retVal;
}

/*System event status register (address 61h)*/
static Std_ReturnType CanTrcv_Tja1145_SysEvent_Clear(void)
{
    Std_ReturnType retVal;
    uint32 u8TimeOut = 100U;
    static CanTrcv_30_Tja1145_SpiTxBlockSeqType SysEventClrSeq = {0U};
    CanTrcv_30_Tja1145_SpiTxBlockType SysEventClr = {0U};
    TJA1145_ClearSystemEventStatus_Config(&SysEventClr);
    SysEventClrSeq.numberOfBlocks = 1;
    SysEventClrSeq.block[0] = SysEventClr;

    retVal = CanTrcv_30_Tja1145_Spi_Handle(&SysEventClrSeq,TJA1145_Spi_ByteWrite);

    while ((SPI_TJA1145_BYTE_WRITE_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }

    if(u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_WRITE_FLAG = 0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 clear Trcv status timeout\r\n");
        #endif
        return 0xFF; // error code
    }
    return retVal;
}

/*Transceiver Event Status  register (address 63h)*/
static Std_ReturnType CanTrcv_Tja1145_TrcvEvent_Clear(void)
{
    Std_ReturnType retVal;
    uint32 u8TimeOut = 100U;
    static CanTrcv_30_Tja1145_SpiTxBlockSeqType TrcvEventClrSeq = {0U};
    CanTrcv_30_Tja1145_SpiTxBlockType TrcvEventClr = {0U};
    TJA1145_ClearTransceiverEventStatus_Config(&TrcvEventClr);
    TrcvEventClrSeq.numberOfBlocks = 1;
    TrcvEventClrSeq.block[0] = TrcvEventClr;
    retVal = CanTrcv_30_Tja1145_Spi_Handle(&TrcvEventClrSeq,TJA1145_Spi_ByteWrite);

    while ((SPI_TJA1145_BYTE_WRITE_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }

    if(u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_WRITE_FLAG = 0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 clear Trcv status timeout\r\n");
        #endif
        return 0xFF; // error code
    }
    return retVal;
}

/*Global event status register (address 60h) */
static uint8 CanTrcv_Tja1145_GlobalEventStatus_Read (void)
{
    uint32 u8TimeOut = 100U;
    uint8 GlobalEventStatus =0U;
    static CanTrcv_30_Tja1145_SpiTxBlockSeqType GlobalEventStatusReadSeq = {0U};
    CanTrcv_30_Tja1145_SpiTxBlockType GlobalEventStatusRead = {0U};
    TJA1145_ReadGlobalEventStatus_Config(&GlobalEventStatusRead);
    GlobalEventStatusReadSeq.numberOfBlocks = 1;
    GlobalEventStatusReadSeq.block[0] = GlobalEventStatusRead;

    (void)CanTrcv_30_Tja1145_Spi_Handle(&GlobalEventStatusReadSeq,TJA1145_Spi_ByteRead);

    while ((SPI_TJA1145_BYTE_READ_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }

    if(u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_READ_FLAG = 0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 read SysEventStatus  timeout\r\n");
        #endif
        return 0xFF; // error code
    }
    else
    {
        GlobalEventStatus = CanTrcv_30_Tja1145_SpiInBuffer[1];
    }
    return GlobalEventStatus;
}

/*System Event Status register (address 61h) */
static uint8 CanTrcv_Tja1145_SysEventStatus_Read (void)
{
    uint32 u8TimeOut = 100U;
    uint8 GlobalEventStatus =0U;
    static CanTrcv_30_Tja1145_SpiTxBlockSeqType SysEventStatusReadSeq = {0U};
    CanTrcv_30_Tja1145_SpiTxBlockType SysEventStatusRead = {0U};
    TJA1145_ReadSystemEventStatus_Config(&SysEventStatusRead);
    SysEventStatusReadSeq.numberOfBlocks = 1;
    SysEventStatusReadSeq.block[0] = SysEventStatusRead;

    (void)CanTrcv_30_Tja1145_Spi_Handle(&SysEventStatusReadSeq,TJA1145_Spi_ByteRead);

    while ((SPI_TJA1145_BYTE_READ_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }

    if(u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_READ_FLAG = 0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 read SysEventStatus  timeout\r\n");
        #endif
        return 0xFF; // error code
    }
    else
    {
        GlobalEventStatus = CanTrcv_30_Tja1145_SpiInBuffer[1];
    }
    return GlobalEventStatus;
}

/*Global event status register (address 63h) */
static uint8 CanTrcv_Tja1145_TrcvEventStatus_Read (void)
{
    uint32 u8TimeOut = 100U;
    uint8 TrcvEventStatus =0U;
    static CanTrcv_30_Tja1145_SpiTxBlockSeqType TrcvEventStatusReadSeq = {0U};
    CanTrcv_30_Tja1145_SpiTxBlockType TrcvEventStatusRead = {0U};
    TJA1145_ReadSystemEventStatus_Config(&TrcvEventStatusRead);
    TrcvEventStatusReadSeq.numberOfBlocks = 1;
    TrcvEventStatusReadSeq.block[0] = TrcvEventStatusRead;

    (void)CanTrcv_30_Tja1145_Spi_Handle(&TrcvEventStatusReadSeq,TJA1145_Spi_ByteRead);

    while ((SPI_TJA1145_BYTE_READ_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }

    if(u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_READ_FLAG = 0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 read SysEventStatus  timeout\r\n");
        #endif
        return 0xFF; // error code
    }
    else
    {
        TrcvEventStatus = CanTrcv_30_Tja1145_SpiInBuffer[1];
    }
    return TrcvEventStatus;
}

/*System event capture enable register (address 04h)*/
static Std_ReturnType CanTrcv_Tja1145_SysEvent_Set(void)
{
    Std_ReturnType retVal;
    uint8 u8TimeOut = 100U;
    static CanTrcv_30_Tja1145_SpiTxBlockSeqType SysEventSetSeq ={0U};
    CanTrcv_30_Tja1145_SpiTxBlockType SysEventSet= {0U};

    /*System event capture enable register (address 04h)*/
    TJA1145_setSystemEventEnable_Config(TJA1145_OTWE_OVER_TEMPERATURE_WARNING_DISABLED,\
                                        TJA1145_SPIFE_SPI_FAILURE_DETECTION_DISABLED,\
                                        &SysEventSet);
    SysEventSetSeq.numberOfBlocks = 1;
    SysEventSetSeq.block[0] = SysEventSet;
    retVal = CanTrcv_30_Tja1145_Spi_Handle(&SysEventSetSeq,TJA1145_Spi_ByteWrite);
    if(retVal != E_OK)
    {
        return E_NOT_OK;
    }
    while ((SPI_TJA1145_BYTE_WRITE_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }
    if (u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_WRITE_FLAG = 0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 write timeout\r\n");
        #endif
    }
    return retVal;
}

/*Transceiver event capture enable register (address 23h)*/
static Std_ReturnType CanTrcv_Tja1145_TrcvEvent_Set(void)
{
    Std_ReturnType retVal;
    uint8 u8TimeOut = 100U;
    static CanTrcv_30_Tja1145_SpiTxBlockSeqType TrcvEventSetSeq ={0U};
    CanTrcv_30_Tja1145_SpiTxBlockType TrcvEventSet= {0U};

    /*Transceiver event capture enable register (address 23h)*/
    TJA1145_setTransceiverEventEnable_Config(TJA1145_CBSE_CAN_BUS_SILENCE_DETECTION_DISABLED,\
                                            TJA1145_CFE_CAN_FAILURE_DETECTION_DISABLE,\
                                            TJA1145_CWE_CAN_WAKEUP_DETECTION_ENABLE,\
                                            &TrcvEventSet);
    TrcvEventSetSeq.numberOfBlocks = 1;
    TrcvEventSetSeq.block[0] = TrcvEventSet;
    retVal = CanTrcv_30_Tja1145_Spi_Handle(&TrcvEventSetSeq,TJA1145_Spi_ByteWrite);
    if(retVal != E_OK)
    {
        return E_NOT_OK;
    }
    while ((SPI_TJA1145_BYTE_WRITE_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }
    if (u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_WRITE_FLAG = 0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 write timeout\r\n");
        #endif
    }
    return retVal;
}

/*WAKE pin event capture enable register (address 4Ch)*/
static Std_ReturnType CanTrcv_Tja1145_WakePin_Set(void)
{
    Std_ReturnType retVal;
    uint8 u8TimeOut = 100U;
    //enable/disable wake-up event
    static CanTrcv_30_Tja1145_SpiTxBlockSeqType WakePinEventSetSeq={0};
    CanTrcv_30_Tja1145_SpiTxBlockType WakePinEventSet={0};
    /*WAKE pin event capture enable register (address 4Ch)*/
    TJA1145_setWakePinEnable_Config(TJA1145_WPRE_WAKEPIN_RISING_EDGE_DETECT_DISABLE,\
                                    TJA1145_WPFE_WAKEPIN_FALLING_EDGE_DETECT_DISABLE,\
                                    &WakePinEventSet);

    WakePinEventSetSeq.numberOfBlocks = 1;
    WakePinEventSetSeq.block[0] = WakePinEventSet;

    retVal = CanTrcv_30_Tja1145_Spi_Handle(&WakePinEventSetSeq,TJA1145_Spi_ByteWrite);
    if(retVal != E_OK)
    {
        return E_NOT_OK;
    }
    while ((SPI_TJA1145_BYTE_WRITE_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }
    if (u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_WRITE_FLAG =0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 write timeout\r\n");
        #endif
    }
    return retVal;
}

static Std_ReturnType CanTrcv_Tja1145_AllEvent_Clear(void)
{
    Std_ReturnType Ret = E_NOT_OK;
    Ret = CanTrcv_Tja1145_EventCaptureSta_Clear();
    Ret += CanTrcv_Tja1145_SysEvent_Clear();
    Ret += CanTrcv_Tja1145_TrcvEvent_Clear();
    Ret += CanTrcv_Tja1145_CANTrcvStatus_Clr();
    return Ret;
}

static Std_ReturnType CanTrcv_Tja1145_SetPreSleepCondition(void)
{
    Std_ReturnType Ret = E_NOT_OK;
    Ret = CanTrcv_Tja1145_TrcvEvent_Set();
     /* Write WPRE-WPFE flag bit to WAKE pin event capture enable register, disable WAKE PIN */
    Ret += CanTrcv_Tja1145_WakePin_Set();

    Ret += CanTrcv_Tja1145_CanControl_Set(TJA1145_CMC_OFFLINE_MODE);

    return Ret;
}

#if (CANTRCV_TJA1145_PN_SUPPORT == STD_ON)
static Std_ReturnType CanTrcv_Tja1145_Driver_PnWakeUpSet(void)
{
    Std_ReturnType retVal = E_OK;
    //baud rate 500k:
    retVal = CanTrcv_Tja1145_PNRate_Set(TJA1145_CDR_500_KBIT_PER_S);
    //WAKEUP ID: 0x7A5
    retVal += CanTrcv_Tja1145_PnIdentifier_Set(0x7A5);
    // Filter standard frames
    retVal += CanTrcv_Tja1145_FrameControl_Set();
    // NO ID MASK, default is 0 ,all bit check
    // NO DATA MASK,DLC = 0,only CAN ID wake up,data field is not check
    return retVal;
}
#endif

#if (TJA1145_MEM_TEST == STD_ON)
#if (TJA1145_MEM_MULTIPLE_CHANNEL == STD_ON)
/*Lock control register (address 0Ah)*/
static Std_ReturnType CanTrcv_Tja1145_LockControl(uint8* pLockContorl)
{
    Std_ReturnType retVal;
    uint8 u8TimeOut = 100U;
    SPI_TJA1145_BYTE_WRITE_FLAG =0;
    //Filter standard frames
    static CanTrcv_30_Tja1145_SpiTxBlockSeqType LockControlSetSeq={0};
    CanTrcv_30_Tja1145_SpiTxBlockType LockControlSet={0};
    TJA1145_LockControl_Config(&LockControlSet,pLockContorl);
    LockControlSetSeq.numberOfBlocks = 1;
    LockControlSetSeq.block[0] = LockControlSet;
    SPI_TJA1145_BYTE_WRITE_FLAG =0U;
    retVal = CanTrcv_30_Tja1145_Spi_Handle(&LockControlSetSeq,TJA1145_Spi_ByteWrite);
    if(retVal != E_OK)
    {
        return E_NOT_OK;
    }
    while ((SPI_TJA1145_BYTE_WRITE_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }
    if (u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_WRITE_FLAG =0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 Lock coontrol timeout\r\n");
        #endif
    }
    return retVal;
}

static Std_ReturnType CanTrcv_Tja1145_MemBlock_WriteTest(uint8* pDataWrite)
{
    Std_ReturnType retVal;
    uint8 unlockall =0U;
    uint8 u8TimeOut = 100U;

    static CanTrcv_30_Tja1145_SpiTxBlockSeqType MemBlockWriteSeq ={0};
    CanTrcv_30_Tja1145_SpiTxBlockType Mem0_Write={0};
    // CanTrcv_30_Tja1145_SpiTxBlockType Mem1_Write={0};
    CanTrcv_30_Tja1145_SpiTxBlockType Mem2_Write={0};
    // CanTrcv_30_Tja1145_SpiTxBlockType Mem3_Write={0};
    /*mem0 (address 06h)*/
    TJA1145_Mem0_Write(&Mem0_Write,&pDataWrite[0]);
    /*mem1 (address 07h)*/
    // TJA1145_Mem1_Write(&Mem1_Write,&pDataWrite[1]);
    /*mem2 (address 08h)*/
    TJA1145_Mem2_Write(&Mem2_Write,&pDataWrite[2]);
    /*mem3 (address 09h)*/
    // TJA1145_Mem3_Write(&Mem3_Write,&pDataWrite[3]);
    // multiple channel write or read make sure the addr is not continuous
    MemBlockWriteSeq.numberOfBlocks = 2;
    MemBlockWriteSeq.block[0] = Mem0_Write;
    MemBlockWriteSeq.block[1] = Mem2_Write;

    SPI_TJA1145_BLOCK_WR_FLAG = 0U;
    retVal = CanTrcv_Tja1145_LockControl(&unlockall);
    retVal = CanTrcv_30_Tja1145_Spi_Handle(&MemBlockWriteSeq,TJA1145_Spi_BlockRW);

    if(retVal != E_OK)
    {
        return E_NOT_OK;
    }

    while ((SPI_TJA1145_BLOCK_WR_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }
    if (u8TimeOut == 0U)
    {
        SPI_TJA1145_BLOCK_WR_FLAG =0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 mem block write timeout\r\n");
        #endif
    }
    return retVal;
}

static Std_ReturnType CanTrcv_Tja1145_MemBlock_ReadTest(uint8* pDataRead)
{
    Std_ReturnType retVal;
    uint8 u8TimeOut = 100U;

    static CanTrcv_30_Tja1145_SpiTxBlockSeqType MemBlockReadSeq ={0};
    CanTrcv_30_Tja1145_SpiTxBlockType Mem0_Read={0};
    // CanTrcv_30_Tja1145_SpiTxBlockType Mem1_Read={0};
    CanTrcv_30_Tja1145_SpiTxBlockType Mem2_Read={0};
    // CanTrcv_30_Tja1145_SpiTxBlockType Mem3_Read={0};
    /*mem0 (address 06h)*/
    TJA1145_Mem0_Read(&Mem0_Read);
    /*mem1 (address 07h)*/
    // TJA1145_Mem1_Read(&Mem1_Read);
    /*mem2 (address 08h)*/
    TJA1145_Mem2_Read(&Mem2_Read);
    /*mem3 (address 09h)*/
    // TJA1145_Mem3_Read(&Mem3_Read);
    // multiple channel write or read make sure the addr is not continuous
    MemBlockReadSeq.numberOfBlocks = 2;
    MemBlockReadSeq.block[0] = Mem0_Read;
    MemBlockReadSeq.block[1] = Mem2_Read;

    SPI_TJA1145_BLOCK_WR_FLAG = 0U;
    retVal = CanTrcv_30_Tja1145_Spi_Handle(&MemBlockReadSeq,TJA1145_Spi_BlockRW);

    if(retVal != E_OK)
    {
        return E_NOT_OK;
    }

    while ((SPI_TJA1145_BLOCK_WR_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }
    if (u8TimeOut == 0U)
    {
        pDataRead = &CanTrcv_30_Tja1145_SpiInBuffer[0];
        SPI_TJA1145_BLOCK_WR_FLAG =0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 mem block Read timeout\r\n");
        #endif
    }

    return retVal;
}
#else
static Std_ReturnType CanTrcv_Tja1145_MemxByte_WriteTest(uint8* pDataWrite)
{
    Std_ReturnType retVal;
    uint8 u8TimeOut = 100U;
    static CanTrcv_30_Tja1145_SpiTxBlockSeqType MemxBlockWriteSeq ={0};
    CanTrcv_30_Tja1145_SpiTxBlockType Memx_write={0};
    // TJA1145_Mem2_Write(&Memx_write,&pDataWrite[0]);
    TJA1145_Mem0To3_Write(&Memx_write,pDataWrite);
    MemxBlockWriteSeq.numberOfBlocks = 1;
    MemxBlockWriteSeq.block[0] = Memx_write;
    SPI_TJA1145_BYTE_WRITE_FLAG =0U;
    retVal = CanTrcv_30_Tja1145_Spi_Handle(&MemxBlockWriteSeq,TJA1145_Spi_ByteWrite);
    if(retVal != E_OK)
    {
        return E_NOT_OK;
    }
    while ((SPI_TJA1145_BYTE_WRITE_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }

    if (u8TimeOut == 0U)
    {
        SPI_TJA1145_BYTE_WRITE_FLAG =0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 mem BYTE WRITE timeout\r\n");
        #endif
    }
    return retVal;
}

static Std_ReturnType CanTrcv_Tja1145_MemxByte_ReadTest(uint8* pDataRead)
{
    Std_ReturnType retVal;
    uint8 u8TimeOut = 100U;
    static CanTrcv_30_Tja1145_SpiTxBlockSeqType MemxBlockReadSeq ={0};
    CanTrcv_30_Tja1145_SpiTxBlockType Memx_Read={0};
    TJA1145_Mem2_Read(&Memx_Read);
    // TJA1145_Mem0To3_Read(&Memx_Read);
    MemxBlockReadSeq.numberOfBlocks = 1;
    MemxBlockReadSeq.block[0] = Memx_Read;
    SPI_TJA1145_BYTE_READ_FLAG =0U;
    retVal = CanTrcv_30_Tja1145_Spi_Handle(&MemxBlockReadSeq,TJA1145_Spi_ByteRead);
    if(retVal != E_OK)
    {
        return E_NOT_OK;
    }
    while ((SPI_TJA1145_BYTE_READ_FLAG == 0U) && (u8TimeOut != 0U))
    {
        Mcal_DelayUs(100U);
        u8TimeOut--;
    }
    if (u8TimeOut == 0U)
    {
        pDataRead = &CanTrcv_30_Tja1145_SpiInBuffer[0];
        SPI_TJA1145_BYTE_READ_FLAG =0U;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 mem BYTE Read timeout\r\n");
        #endif
    }
    return retVal;
}
#endif
void CanTrcv_Tja1145_MemBlock_WR_Test(uint8* pDataWrite)
{
    static uint8 DataRead[16] = {0};
    #if (TJA1145_MEM_MULTIPLE_CHANNEL == STD_ON)
    (void) CanTrcv_Tja1145_MemBlock_WriteTest(pDataWrite);
    (void)CanTrcv_Tja1145_MemBlock_ReadTest(DataRead);
    #else
    (void)CanTrcv_Tja1145_MemxByte_WriteTest(pDataWrite);
    (void)CanTrcv_Tja1145_MemxByte_ReadTest(DataRead);
    #endif
    return;
}

#endif

static Std_ReturnType CanTrcv_Tja1145_DeInit(void)
{
    Std_ReturnType result = E_OK;
    result = CanTrcv_Tja1145_AllEvent_Clear();
    result += CanTrcv_Tja1145_Driver_PnWakeUpSet();
    result += CanTrcv_Tja1145_SetPreSleepCondition();
    return result;
}

Std_ReturnType CanTrcv_Tja1145_Init (void)
{
    Std_ReturnType retVal = E_NOT_OK;
    uint8 main_sta_read =0xFF;
    #if (CANTRCV_TJA1145_PN_SUPPORT == STD_ON)
    uint8 CNPS_sta = 0x0;
    #endif

    retVal = CanTrcv_Tja1145_AllEvent_Clear();

    #if (CANTRCV_TJA1145_PN_SUPPORT == STD_ON)
    retVal += CanTrcv_Tja1145_Driver_PnWakeUpSet();
    #endif
    //wake up Event Set
    retVal += CanTrcv_Tja1145_SysEvent_Set();
    retVal += CanTrcv_Tja1145_TrcvEvent_Set();
    retVal += CanTrcv_Tja1145_WakePin_Set();

    //CAN Controller set
    retVal += CanTrcv_Tja1145_CanControl_Set(TJA1145_CMC_ACTIVE_WITH_VCC_UNDERVOLTAGE_DETECTION_OFF);

    #if (CANTRCV_TJA1145_PN_SUPPORT == STD_ON)
    CNPS_sta = CanTrcv_Tja1145_CANTrcvStatus_Read();
    #ifdef CANTRCV_TJA1145_DEBUG
    printf("Init : CanTrcv Status is: %x\r\n",CNPS_sta);
    #endif
    CNPS_sta &=TJA1145_CPNS_MASK ;
    CNPS_sta = CNPS_sta >> TJA1145_NMS_SHIFT;
    #endif
    //set mode control : normal
    #if (CANTRCV_TJA1145_PN_SUPPORT == STD_ON)
    if((retVal == E_OK) && (CNPS_sta == 1U))
    {
        retVal = CanTrcv_Tja1145_Mode_Set(TJA1145_MC_NORMAL_MODE);
    }
    else
    {
        return E_NOT_OK;
    }
    #else
    if(retVal == E_OK)
    {
        retVal = CanTrcv_Tja1145_Mode_Set(TJA1145_MC_NORMAL_MODE);
    }
    else
    {
        return E_NOT_OK;
    }
    #endif
    //read main status register to check if initialization is successful
    main_sta_read = CanTrcv_Tja1145_MainStatus_Read();
    #ifdef CANTRCV_TJA1145_DEBUG
    printf("main_sta_read = %x\r\n",main_sta_read);
    #endif
    main_sta_read = main_sta_read >> TJA1145_NMS_SHIFT;
    if(main_sta_read != 0)
    {
        return E_NOT_OK;
    }
    else
    {
        return E_OK;
    }
}

Std_ReturnType CanTrcv_Tja1145_Sleep(void)
{
    Std_ReturnType retVal = E_NOT_OK;
    uint8 TrcvSta =0;
    uint8 TrcvEvent =0;
    uint8 GlobalEvent = 0;
    uint8 SysEvent = 0;
    uint8 Sleep_Cnt =5;
    uint8 curret_mode;
    retVal = CanTrcv_Tja1145_DeInit();
    if(retVal == E_OK)
    {
        (void)CanTrcv_Tja1145_Mode_Set(TJA1145_MC_SLEEP_MODE);
    }
    curret_mode = CanTrcv_Tja1145_Mode_Read();

    while((curret_mode != TJA1145_MC_SLEEP_MODE) && (Sleep_Cnt >0))
    {
        GlobalEvent = CanTrcv_Tja1145_GlobalEventStatus_Read();
        GlobalEvent &= 0xF;
        SysEvent = CanTrcv_Tja1145_SysEventStatus_Read();
        TrcvEvent = CanTrcv_Tja1145_TrcvEventStatus_Read();
        TrcvSta = CanTrcv_Tja1145_CANTrcvStatus_Read();
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Sleep  :Trcv Status is :%x ,Global Event  Status is: %x Trcv Event is：%x SysEvent is : %x\r\n",TrcvSta,GlobalEvent,TrcvEvent,SysEvent);
        #endif
        if ((GlobalEvent != 0U))
        {
            (void)CanTrcv_Tja1145_EventCaptureSta_Clear();
        }
        if (SysEvent != 0)
        {
            (void)CanTrcv_Tja1145_SysEvent_Clear();
        }
        if(TrcvEvent !=0)
        {
            (void)CanTrcv_Tja1145_TrcvEvent_Clear();
        }
        if(TrcvSta != 0)
        {
            (void)CanTrcv_Tja1145_CANTrcvStatus_Clr();
        }
        (void)CanTrcv_Tja1145_Mode_Set(TJA1145_MC_SLEEP_MODE);
        curret_mode = CanTrcv_Tja1145_Mode_Read();
        Sleep_Cnt --;
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("curret_mode is %d \r\n",curret_mode);
        #endif
    }

    if(curret_mode != TJA1145_MC_SLEEP_MODE)
    {
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 set sleep mode failed\r\n");
        #endif
        return E_NOT_OK;
    }
    else
    {
        #ifdef CANTRCV_TJA1145_DEBUG
        printf("Tja1145 set sleep mode success\r\n");
        #endif
        return E_OK;
    }
}


