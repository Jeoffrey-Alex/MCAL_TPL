/**
*   @file    CddIpc_Demo.h
*   @implements     CddIpc_Demo.h_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup CDDIPC_DEMO
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : IPC
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifndef CDDIPC_DEMO_H
#define CDDIPC_DEMO_H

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
#include "Ipc.h"
#include "hwmailbox.h"
#include "Ipc_cfg.h"

#define IPC_START_SEC_CODE
#include "Ipc_MemMap.h"

void Cdd_Ipc_demo_initial(void);
void Cdd_Ipc_Demo_process(IpcEptIdx ept_idx);
void Cdd_Ipc_Demo_RW_Test(IpcEptIdx ept_idx);
int Cdd_Ipc_Demo_WR_Test(IpcEptIdx ept_idx);
void Cdd_Ipc_RB_Test(void);


#define IPC_STOP_SEC_CODE
#include "Ipc_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif