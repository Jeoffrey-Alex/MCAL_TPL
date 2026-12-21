/**
*   @file    Logtty_Demo.h
*   @implements     CddIpc_Demo.h_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup LOGTTY_DEMO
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

#ifndef LOGTTY_DEMO_H
#define LOGTTY_DEMO_H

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
#include "Ipc_cfg.h"
#include "Logtty.h"
#include "Logtty_Cfg.h"
#include "McalLib.h"

void IpcLogProcess(void);

#ifdef __cplusplus
}
#endif

#endif //LOGTTY_DEMO_H