/**
*   @file    CDD_CANTRCV_TJA1145_types.h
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

#ifndef CANTRCV_TJA1145_TYPES_H
#define CANTRCV_TJA1145_TYPES_H
#include "Std_Types.h"

#define MAX_BLOCK_NUM 2

typedef enum
{
	TJA1145_Spi_ByteWrite = 0,
	TJA1145_Spi_ByteRead,
	TJA1145_Spi_BlockRW, /*max 4 spi channel*/
} TJA1145_SPI_RW_MODE;

typedef struct {
	uint8 	regAddr;
	uint8 	size;
	uint8* 	pData;
} CanTrcv_30_Tja1145_SpiTxBlockType;


typedef struct {
    uint8 numberOfBlocks;
	CanTrcv_30_Tja1145_SpiTxBlockType block[MAX_BLOCK_NUM];
} CanTrcv_30_Tja1145_SpiTxBlockSeqType;

#endif