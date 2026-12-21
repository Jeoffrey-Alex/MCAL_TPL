/**
*   @file    Efuse_Demo.c
*   @version 1.0.0
*
*
*   @brief   AUTOSAR eFuse - module interface
*   @details This is the eFuse source file, mainly implemented for the eFuse hardware IP.
*
*   @addtogroup Efuse
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Efuse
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
#include "Efuse.h"

#ifdef EFUSE_WRITE_TEST
static Std_ReturnType Efuse_Write_Test(void)
{
    Std_ReturnType RetVal = E_NOT_OK;

    RetVal = Efuse_Init();
    if (RetVal != E_OK) {
        Mcal_Printf("Efuse init fail\n");
        return RetVal;
    }
    RetVal = Efuse_Write(10, 0x5a5a5a5a);
    if (RetVal != E_OK) {
        Mcal_Printf("Efuse write fail\n");
        return RetVal;
    }
    RetVal = Efuse_Write(70, 0xa5a5a5a5);
    if (RetVal != E_OK) {
        Mcal_Printf("Efuse write fail\n");
        return RetVal;
    }
    return E_OK;
}
#endif

static Std_ReturnType Efuse_Read_Test(void)
{
    Std_ReturnType RetVal = E_NOT_OK;
    uint32 i = 0;
    uint32 u32Val;

    RetVal = Efuse_Init();
    if (RetVal != E_OK) {
        Mcal_Printf("Efuse init fail\n");
        return RetVal;
    }
    for (i = 0; i < 128; i++) {
        RetVal = Efuse_Read(i, &u32Val);
        if (RetVal != E_OK) {
            Mcal_Printf("Efuse read fail\n");
            return RetVal;
        }
#ifdef EFUSE_READ_DEBUG
        Mcal_Printf("eFuse %d:0x%08x\n", i, u32Val);
#endif
    }
    return E_OK;
}

void Efuse_Demo(void)
{
    Std_ReturnType RetVal = E_NOT_OK;

#ifdef EFUSE_WRITE_TEST
    Efuse_Write_Test();
#endif
    RetVal = Efuse_Read_Test();
    if (RetVal != E_OK) {
        Mcal_Printf("M57TEST-SAFETY-Efuse-0001 Test Fail\n");
    } else {
        Mcal_Printf("M57TEST-SAFETY-Efuse-0001 Test Success\n");
    }
}

#ifdef __cplusplus
}
#endif

