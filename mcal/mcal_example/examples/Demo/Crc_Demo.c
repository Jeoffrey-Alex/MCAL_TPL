/**
*   @file    Crc_Demo.c
*   @implements     Crc_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup CRC_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : none
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"
#include "Crc.h"
#include "McalLib.h"
#include "Irq.h"
/*==================================================================================================
*                                      GLOBAL FUNCTIONS PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANT PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
static volatile uint8 CRC_WaitFlag;
static volatile uint64 CRC_Async_Ret;
/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
#define CRC_START_SEC_CODE
/** @violates @ref Only preprocessor statements and comments before '#include' */
/** @violates @ref MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
#include "Crc_MemMap.h"

static Std_ReturnType Crc8_Callback(uint8 data)
{
    CRC_Async_Ret = data;
    CRC_WaitFlag = 0;
    return 0;
}

static Std_ReturnType Crc16_Callback(uint16 data)
{
    CRC_Async_Ret = data;
    CRC_WaitFlag = 0;
    return 0;
}

static Std_ReturnType Crc32_Callback(uint32 data)
{
    CRC_Async_Ret = data;
    CRC_WaitFlag = 0;
    return 0;
}

static Std_ReturnType Crc64_Callback(uint64 data)
{
    CRC_Async_Ret = data;
    CRC_WaitFlag = 0;
    return 0;
}

/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/

/**
 * @brief       This is Crc demo function.
 * @details     This function is called user application.
 *
 * @param[in]   None.
 * @return      None.
 *
 * */
void Crc_Demo(void)
{
    uint64 ret;
    uint8 buf[] = {0x33, 0x22, 0x55, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    uint8 len = sizeof(buf) / sizeof(buf[0]);

    Crc_Init();
	Irq_Request(IRQ_NUM_SAFETY_AXERA_CRC_1, Crc_IrqHandler);
	Irq_Enable(IRQ_NUM_SAFETY_AXERA_CRC_1);
    printf("===== CRC_8 Sync FirstCall Test =====\n");
    ret = Crc_CalculateCRC8(buf, len, 0, TRUE);
    printf("M57TEST-SAFETY-CRC-0001 Test %s\n", ret == 0xCB ? "Success" : "Fail");
    printf("===== CRC_8 Sync No FirstCall Test =====\n");
    ret = Crc_CalculateCRC8(buf, len - 4, 0, TRUE);
    ret = Crc_CalculateCRC8(&buf[len - 4], 4, ret, FALSE);
    printf("M57TEST-SAFETY-CRC-0002 Test %s\n", ret == 0xCB ? "Success" : "Fail");

    printf("===== CRC_8 Async Test =====\n");
    CRC_Async_Ret = 0;
    CRC_WaitFlag = 1;
    ret = Crc_AsyncCalculateCRC8(buf, len, 0, TRUE, Crc8_Callback);
    while(CRC_WaitFlag);
    printf("M57TEST-SAFETY-CRC-0003 Test %s\n", CRC_Async_Ret == 0xCB ? "Success" : "Fail");


    printf("===== CRC_8H2F Sync FirstCall Test =====\n");
    ret = Crc_CalculateCRC8H2F(buf, len, 0, TRUE);
    printf("M57TEST-SAFETY-CRC-0004 Test %s\n", ret == 0x11 ? "Success" : "Fail");
    printf("===== CRC_8H2F Sync No FirstCall Test =====\n");
    ret = Crc_CalculateCRC8H2F(buf, len - 4, 0, TRUE);
    ret = Crc_CalculateCRC8H2F(&buf[len - 4], 4, ret, FALSE);
    printf("M57TEST-SAFETY-CRC-0005 Test %s\n", ret == 0x11 ? "Success" : "Fail");

    printf("===== CRC_8H2F Async Test =====\n");
    CRC_Async_Ret = 0;
    CRC_WaitFlag = 1;
    ret = Crc_AsyncCalculateCRC8H2F(buf, len, 0, TRUE, Crc8_Callback);
    while(CRC_WaitFlag);
    printf("M57TEST-SAFETY-CRC-0006 Test %s\n", CRC_Async_Ret == 0x11 ? "Success" : "Fail");


    printf("===== CRC_16 Sync FirstCall Test =====\n");
    ret = Crc_CalculateCRC16(buf, len, 0, TRUE);
    printf("M57TEST-SAFETY-CRC-0007 Test %s\n", ret == 0xF53F ? "Success" : "Fail");
    printf("===== CRC_16 Sync No FirstCall Test =====\n");
    ret = Crc_CalculateCRC16(buf, len - 4, 0, TRUE);
    ret = Crc_CalculateCRC16(&buf[len - 4], 4, ret, FALSE);
    printf("M57TEST-SAFETY-CRC-0008 Test %s\n", ret == 0xF53F ? "Success" : "Fail");

    printf("===== CRC_16 Async Test =====\n");
    CRC_Async_Ret = 0;
    CRC_WaitFlag = 1;
    ret = Crc_AsyncCalculateCRC16(buf, len, 0, TRUE, Crc16_Callback);
    while(CRC_WaitFlag);
    printf("M57TEST-SAFETY-CRC-0009 Test %s\n", CRC_Async_Ret == 0xF53F ? "Success" : "Fail");


    printf("===== CRC_16ARC Sync FirstCall Test =====\n");
    ret = Crc_CalculateCRC16ARC(buf, len, 0, TRUE);
    printf("M57TEST-SAFETY-CRC-00010 Test %s\n", ret == 0xAE98 ? "Success" : "Fail");
    printf("===== CRC_16ARC Sync No FirstCall Test =====\n");
    ret = Crc_CalculateCRC16ARC(buf, len - 4, 0, TRUE);
    ret = Crc_CalculateCRC16ARC(&buf[len - 4], 4, ret, FALSE);
    printf("M57TEST-SAFETY-CRC-00011 Test %s\n", ret == 0xAE98 ? "Success" : "Fail");

    printf("===== CRC_16ARC Async Test =====\n");
    CRC_Async_Ret = 0;
    CRC_WaitFlag = 1;
    ret = Crc_AsyncCalculateCRC16ARC(buf, len, 0, TRUE, Crc16_Callback);
    while(CRC_WaitFlag);
    printf("M57TEST-SAFETY-CRC-00012 Test %s\n", CRC_Async_Ret == 0xAE98 ? "Success" : "Fail");


    printf("===== CRC_32 Sync FirstCall Test =====\n");
    ret = Crc_CalculateCRC32(buf, len, 0, TRUE);
    printf("M57TEST-SAFETY-CRC-00013 Test %s\n", ret == 0xB0AE863D ? "Success" : "Fail");
    printf("===== CRC_32 Sync No FirstCall Test =====\n");
    ret = Crc_CalculateCRC32(buf, len - 4, 0, TRUE);
    ret = Crc_CalculateCRC32(&buf[len - 4], 4, ret, FALSE);
    printf("M57TEST-SAFETY-CRC-00014 Test %s\n", ret == 0xB0AE863D ? "Success" : "Fail");

    printf("===== CRC_32 Async Test =====\n");
    CRC_Async_Ret = 0;
    CRC_WaitFlag = 1;
    ret = Crc_AsyncCalculateCRC32(buf, len, 0, TRUE, Crc32_Callback);
    while(CRC_WaitFlag);
    printf("M57TEST-SAFETY-CRC-00015 Test %s\n", CRC_Async_Ret == 0xB0AE863D ? "Success" : "Fail");


    printf("===== CRC_32P4 Sync FirstCall Test =====\n");
    ret = Crc_CalculateCRC32P4(buf, len, 0, TRUE);
    printf("M57TEST-SAFETY-CRC-00016 Test %s\n", ret == 0xA65A343D ? "Success" : "Fail");
    printf("===== CRC_32P4 Sync No FirstCall Test =====\n");
    ret = Crc_CalculateCRC32P4(buf, len - 4, 0, TRUE);
    ret = Crc_CalculateCRC32P4(&buf[len - 4], 4, ret, FALSE);
    printf("M57TEST-SAFETY-CRC-00017 Test %s\n", ret == 0xA65A343D ? "Success" : "Fail");

    printf("===== CRC_32P4 Async Test =====\n");
    CRC_Async_Ret = 0;
    CRC_WaitFlag = 1;
    ret = Crc_AsyncCalculateCRC32P4(buf, len, 0, TRUE, Crc32_Callback);
    while(CRC_WaitFlag);
    printf("M57TEST-SAFETY-CRC-00018 Test %s\n", CRC_Async_Ret == 0xA65A343D ? "Success" : "Fail");


    printf("===== CRC_64 Sync FirstCall Test =====\n");
    ret = Crc_CalculateCRC64(buf, len, 0, TRUE);
    printf("M57TEST-SAFETY-CRC-00019 Test %s\n", ret == 0x701ECEB219A8E5D5 ? "Success" : "Fail");
    printf("===== CRC_64 Sync No FirstCall Test =====\n");
    ret = Crc_CalculateCRC64(buf, len - 4, 0, TRUE);
    ret = Crc_CalculateCRC64(&buf[len - 4], 4, ret, FALSE);
    printf("M57TEST-SAFETY-CRC-00020 Test %s\n", ret == 0x701ECEB219A8E5D5 ? "Success" : "Fail");

    printf("===== CRC_64 Async Test =====\n");
    CRC_Async_Ret = 0;
    CRC_WaitFlag = 1;
    ret = Crc_AsyncCalculateCRC64(buf, len, 0, TRUE, Crc64_Callback);
    while(CRC_WaitFlag);
    printf("M57TEST-SAFETY-CRC-00021 Test %s\n", CRC_Async_Ret == 0x701ECEB219A8E5D5 ? "Success" : "Fail");
}

#define CRC_STOP_SEC_CODE
/** @violates @ref Only preprocessor statements and comments before '#include' */
/** @violates @ref MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
#include "Crc_MemMap.h"
