/**
*   @file    Firewall_Demo.c
*   @version 1.0.0
*
*
*   @brief   AUTOSAR Firewall - module interface
*   @details This is the Firewall source file, mainly implemented for the Firewall hardware IP.
*
*   @addtogroup Firewall
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Firewall
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2025 Axera Semiconductor, Inc.
*       Copyright 2019-2025 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/


#ifdef __cplusplus
extern "C"{
#endif

#include "StdRegMacros.h"
#include "McalLib.h"
#include "Firewall.h"
#include "Ipc.h"

extern const Firewall_ConfigType FW_Config;
static boolean bFirewallEnabled = FALSE;

void Firewall_Callback(Firewall_AlarmInfoType *pAlarmInfo)
{
    Mcal_Printf("Firewall_Callback: Firewall Index: %lu, Master ID: %lu, Alarm Type: %u, Illegal Address: 0x%llx\n",
                pAlarmInfo->u32FirewallIndex,
                pAlarmInfo->u32MasterId,
                pAlarmInfo->eAlarmType,
                pAlarmInfo->u64IllegalAddress);
}

void Firewall_Demo(void)
{
    Std_ReturnType RetVal = E_NOT_OK;

    RetVal = Firewall_Init(&FW_Config);
    if (RetVal != E_OK) {
        Mcal_Printf("M57TEST-SAFETY-Firewall-0001 Test Fail\n");
    } else {
        Mcal_Printf("M57TEST-SAFETY-Firewall-0001 Test Success\n");
    }
}

void Firewall_Demo_Process(void)
{
    Std_ReturnType RetVal = E_NOT_OK;

    if (IpcMainDomainHeartbeatReadyCheck() == TRUE) {
        if (bFirewallEnabled == FALSE) {
            bFirewallEnabled = TRUE;
            Mcal_Printf("Firewall_Demo_Process: Enable Firewall\n");
            RetVal = Firewall_Enable(&FW_Config);
            if (RetVal != E_OK) {
                Mcal_Printf("M57TEST-SAFETY-Firewall-0002 Test Fail\n");
            } else {
                Mcal_Printf("M57TEST-SAFETY-Firewall-0002 Test Success\n");
            }
        }
    }
}

void Firewall_Demo_Deinit(void)
{
    Std_ReturnType RetVal = E_NOT_OK;

    RetVal = Firewall_Disable(&FW_Config);
    if (RetVal != E_OK) {
        Mcal_Printf("M57TEST-SAFETY-Firewall-0003 Test Fail\n");
    } else {
        bFirewallEnabled = FALSE;
        Mcal_Printf("M57TEST-SAFETY-Firewall-0003 Test Success\n");
    }
}

#ifdef __cplusplus
}
#endif

