/**
*   @file    CddIpc_Axlookat.h
*   @implements     CddIpc_Axlookat.h_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup CDDIPC_AXLOOKAT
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

#ifndef CDDIPC_AXLOOKAT_H
#define CDDIPC_AXLOOKAT_H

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
#include "Ipc_Axlookat_cfg.h"

#if IPC_AXLOOKAT_EN
#define IPC_START_SEC_CODE
#include "Ipc_MemMap.h"


int Cdd_Ipc_Axlookat_cb(struct IpcEptType* pept, char* pmsg, sint32 data_size, uint32 src_addr);
int Cdd_Ipc_Axlookat(void);


#define IPC_STOP_SEC_CODE
#include "Ipc_MemMap.h"
#endif //IPC_AXLOOKAT_EN

#ifdef __cplusplus
}
#endif

#endif