//PRQA S 0292,0816,1053,4423 EOF
/**
* @file    Tsync_Cfg.c
* @version 1.0.0
* @brief   AUTOSAR tsync - contains the data exported by the tsync module
* @details Contains the information that will be exported by the module, as requested by Autosar.
*
* @addtogroup  tsync
* @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : tsync
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifdef __cplusplus
extern "C"{
#endif
/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/**
* @file           Tsync_Cfg.c
*/
#include "Tsync_Cfg.h"
#include "tsync.h"
#include "Ipc_cfg.h"



/*==================================================================================================
 *                              SOURCE FILE VERSION INFORMATION
 ==================================================================================================*/

/*==================================================================================================
*                                       GLOBAL VARIABLES
==================================================================================================*/
sint64 StimerServoFirstStepThresholdNs = 20000LL;
sint64 StimerServoStepThresholdNs = 10000000LL;

struct TsyncConfig tsynccfg = {
    .tSyncSource = UNKNOW_DEVICE,
    .EptId = SampleEpt_TimesyncID,
    .EthCtrlIdx = SYNC_ETH_CTRL_INDEX,
    .EthChanIdx = SYNC_ETH_PPSOUT_INDEX,
};

#ifdef __cplusplus
}
#endif
