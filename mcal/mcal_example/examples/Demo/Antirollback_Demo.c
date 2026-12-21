
/**
*   @file    Antirollback_Demo.c
*   @implements     Antirollback_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup Antirollback_MODULE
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
#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "McalLib.h"
#include "Antirollback_Demo.h"
#include "ReservedMemory_cfg.h"
#include "revision.h"

int Antirollback_Demo(void)
{
    uint32 rtos_cur_version = PRODUCT_SW_VERSION;
    uint32 *rtos_version_addr = (uint32 *)AX_RESV_MEM_ADDR_RTOS_VERSION;

    //Mcal_Printf("\n\r Rtos version:%d\n\r", rtos_cur_version);
    //Mcal_Printf("\n\r Rtos rollback version:%d\n\r", pBootParams->rtos_rollback_version);
    *rtos_version_addr = rtos_cur_version;
#if ENABLE_ANTIROLLBACK
    if (rtos_cur_version < pBootParams->rtos_rollback_version)
    {
        Mcal_Printf("Rtos version check failed! Current version:0x%x < Rollback version:0x%x\n\r",
                    rtos_cur_version, pBootParams->rtos_rollback_version);
        return -1;
    }
#endif

    return 0;
}
#ifdef __cplusplus
}
#endif
