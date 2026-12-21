/**
*   @file    CDD_CANTRCV_TJA1145.h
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
#ifndef CANTRCV_TJA1145_H
#define CANTRCV_TJA1145_H

#include "CanTrcv_TJA1145_Reg.h"
#include "CanTrcv_TJA1145_Cfg.h"


uint8 CanTrcv_Tja1145_ID_Read (void);
Std_ReturnType CanTrcv_Tja1145_Init (void);
Std_ReturnType CanTrcv_Tja1145_Sleep(void);

#if (TJA1145_MEM_TEST == STD_ON)
void CanTrcv_Tja1145_MemBlock_WR_Test(uint8* pDataWrite);
#endif
#endif