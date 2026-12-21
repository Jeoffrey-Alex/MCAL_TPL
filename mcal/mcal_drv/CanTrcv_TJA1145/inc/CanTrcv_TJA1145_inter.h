/**
*   @file    CDD_CANTRCV_TJA1145_INTER.h
*   @version 1.0.0
*
*   @brief   AUTOSAR CanTrcv -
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

#ifndef CANTRCV_TJA1145_INTER_H
#define CANTRCV_TJA1145_INTER_H

#include "Std_Types.h"
#include "CanTrcv_TJA1145_types.h"

#define Dummy_Byte          (uint8)0xFF
#define TJA1145_WRITE       (uint8)0X00
#define TJA1145_READ        (uint8)0X01

void TJA1145_setModeControlReg_Config(TJA1145_Mode_Control_t enMC, CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_getModeControlReg_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);

void TJA1145_setSystemEventEnable_Config(TJA1145_Over_Temperature_Warning_Enable_t enOTWE,
                                        TJA1145_SPI_Failure_Detect_Enable_t enSPIFE,
                                        CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);


void TJA1145_setCANControl_Config(TJA1145_CAN_FD_tolerance_t enCFDC,
                                    TJA1145_Partial_Network_Config_t enPNCOK,
                                    TJA1145_CAN_Selective_WakeUp_t enCPNC,
                                    TJA1145_CAN_Mode_Selection_t enCMC,
                                    CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);


void TJA1145_setTransceiverEventEnable_Config(TJA1145_CAN_Bus_Silence_Detect_t enCBSE,
                                              TJA1145_CAN_Failure_Detect_t enCFE,
                                              TJA1145_CAN_WakeUp_Detect_t enCWE,
                                              CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);


void TJA1145_setDataRate_Config(TJA1145_CAN_Data_Rate_t enCDR, CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);


void TJA1145_setCANIdentifier0_Config(TJA1145_CAN_ID0700_t enID0700, CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_setCANIdentifier1_Config(TJA1145_CAN_ID1508_t enID1508, CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_setCANIdentifier2_Config(TJA1145_CAN_ID2318_t enID2318,
                                        TJA1145_CAN_ID1716_t enID1716,
                                        CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_setCANIdentifier3_Config(TJA1145_CAN_ID2824_t enID2824, CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);


void TJA1145_setCANMask0_Config(TJA1145_CAN_M0700_t enM0700, CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_setCANMask1_Config(TJA1145_CAN_M1508_t enM1508, CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_setCANMask2_Config(TJA1145_CAN_M2318_t enM2318,
                                TJA1145_CAN_M1716_t enM1716,
                                CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_setCANMask3_Config(TJA1145_CAN_M2824_t enM2824, CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);


void TJA1145_setFrameControl_Config(TJA1145_Identifier_Format_t enIDE,
                                    TJA1145_Partial_Network_Data_Mask_t enPNDM,
                                    TJA1145_CAN_Data_Length_t enDLC,
                                    CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);

void TJA1145_setWakePinEnable_Config(TJA1145_Wake_Pin_Rising_Edge_Detect_t enWPRE,
                                    TJA1145_Wake_Pin_Falling_Edge_Detect_t enWPFE,
                                    CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);

void TJA1145_ClearGlobalEventStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_ClearSystemEventStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_ClearTransceiverEventStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_ClearWakePinEvent_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);

void TJA1145_ReadGlobalEventStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_ReadSystemEventStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_ReadTransceiverEventStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_ReadWakePinEvent_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);

void TJA1145_getIdentification_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_getMainStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_ClearTrcvStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_getTrcvStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);

void TJA1145_LockControl_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet,uint8* pLockSet);
void TJA1145_Mem0To3_Write(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet,uint8* pDataW4);
void TJA1145_Mem0_Write(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet,uint8* pDataW);
void TJA1145_Mem1_Write(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet,uint8* pDataW);
void TJA1145_Mem2_Write(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet,uint8* pDataW);
void TJA1145_Mem3_Write(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet,uint8* pDataW);

void TJA1145_Mem0To3_Read(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet4);
void TJA1145_Mem0_Read(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_Mem1_Read(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_Mem2_Read(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
void TJA1145_Mem3_Read(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet);
#endif

