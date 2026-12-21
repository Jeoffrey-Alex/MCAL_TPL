/**
*   @file    Fls_Demo.c
*   @implements     FLs_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup FLS_MODULE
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
#include "Mcal.h"
#include "Fls.h"
#include "McalLib.h"
#include "Diag.h"
#if (STD_ON == MCAL_QSPI_STL)
#include "Qspi_Stl.h"
#endif /*STD_ON == MCAL_QSPI_STL*/
#if (STD_ON == FLS_QSPI_DMA_USED)
#include "Dma.h"
#endif

/*==================================================================================================
*                                      GLOBAL FUNCTIONS PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANT PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
#define DATA_SIZE_TEST 4096U
#define DATA_VALUE 0xABU
#define PRINT_DEBUG 0
//#define PERF_TEST

#if (1 == PRINT_DEBUG)
#define Fls_Print(format, ...) printf(format, ##__VA_ARGS__)
#else
#define Fls_Print(format, ...)
#endif

uint32 offset = FLS_TOTAL_SIZE - (1024U*1024U);
/* Buffer containing the known data that needs to be written to flash */
uint8 txBuf_test[DATA_SIZE_TEST] __attribute__((aligned(8))) = {0U};
/* Buffer containing the received data */
uint8 rxBuf_test[DATA_SIZE_TEST] __attribute__((aligned(8))) = {0U};
volatile uint32 Fls_JobDoneSuccess = 0;
volatile uint32 Fls_JobDoneError;
#ifdef PERF_TEST
uint64 startTime = 0U;
uint64 elapsedTime = 0U;
float  xferRate = 0.0f;
uint32 xferRateInt = 0U;
#endif
/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/
#if (STD_OFF == FLS_SINGLE_FLASH_MODE)
static void main_handling()
{
    Fls_Print(": Job Processing in Progress.\r\n");
    Fls_JobDoneSuccess = 0U;
    Fls_JobDoneError = 0U;
    while (1U)
    {
        Fls_MainFunction();
        if ( Fls_JobDoneSuccess == 1U)
        {
            Fls_Print(": Job Ends: SUCCESS\n");
            break;
        }
        if ( Fls_JobDoneError == 1U)
        {
            Fls_Print(": Job Ends: ERROR\n");
            break;
        }
    }
    return;
}
#endif

static Std_ReturnType Fls_Test(void)
{
#if (STD_OFF == FLS_SINGLE_FLASH_MODE)
    Std_ReturnType job_accepted;

// #if (STD_ON == FLS_QSPI_DMA_USED)
// 	Dma_Init(NULL_PTR);
// #endif

//     Fls_Print("Fls init:\r\n");
//     //Fls_Init((const Fls_ConfigType *) NULL_PTR);
//     Fls_Init(&FlsConfigSet);

    Fls_Print("Fls_SetMode:\r\n");
#if ( FLS_SET_MODE_API == STD_ON )
    Fls_SetMode(MEMIF_MODE_FAST);
#endif

#if (STD_ON == FLS_VERSION_INFO_API)
    Std_VersionInfoType versioninfo;

    /* Get and print version */
    Fls_GetVersionInfo(&versioninfo);
    Fls_Print(" \r\n");
    Fls_Print("FLS MCAL Version Info\r\n");
    Fls_Print("---------------------\r\n");
    Fls_Print("Vendor ID           : %d\r\n", versioninfo.vendorID);
    Fls_Print("Module ID           : %d\r\n", versioninfo.moduleID);
    Fls_Print("SW Major Version    : %d\r\n", versioninfo.sw_major_version);
    Fls_Print("SW Minor Version    : %d\r\n", versioninfo.sw_minor_version);
    Fls_Print("SW Patch Version    : %d\r\n", versioninfo.sw_patch_version);
    Fls_Print(" \r\n");
#endif  /* #if (FLS_VERSION_INFO_API == STD_ON) */

/* FLS driver should be free now - check */
#if ( STD_ON == FLS_GET_STATUS_API)
    MemIf_StatusType      status;
    Fls_Print("Fls GetStatus:\r\n");
    status = Fls_GetStatus();
    if (status != MEMIF_IDLE)
    {
        Fls_Print("FLS driver is not IDLE!!\r\n");
        return E_NOT_OK;
    }
#endif
    Fls_Print("FLS driver is IDLE!!\r\n");

    Fls_Print(": DATA SIZE TEST is 0x%x \r\n", DATA_SIZE_TEST);
    Fls_Print(": Offset is 0x%x \r\n", offset);

    volatile uint32 idx;
    volatile uint8 *txPtr_test = txBuf_test;
    volatile uint8 *rxPtr_test = rxBuf_test;

    for(idx = 0U; idx < DATA_SIZE_TEST; idx++)
    {
       *txPtr_test++ = (uint8)idx;//DATA_VALUE;
       *rxPtr_test++ = (uint8)0U;
    }

    Fls_Print(": Erasing \r\n");

    job_accepted = Fls_Erase(offset, (*(FlsConfigSet.sectorListPtr))[0].sectorSize);
    if (E_OK != job_accepted)
    {
        Fls_Print("error %d\r\n", job_accepted);
        return E_NOT_OK;
    }

    main_handling();
    if (Fls_JobDoneError == 1)
        return E_NOT_OK;

#if ( STD_ON == FLS_BLANK_CHECK_API)
    Fls_Print(": Blank Checking \n");

    job_accepted = Fls_BlankCheck(offset, DATA_SIZE_TEST);
    if (E_OK != job_accepted)
    {
        Fls_Print("error %d\r\n", job_accepted);
        return E_NOT_OK;
    }

    main_handling();
    if (Fls_JobDoneError == 1)
        return E_NOT_OK;
#endif /*STD_ON == FLS_BLANK_CHECK_API*/

    Fls_Print(": Writing \n");

    job_accepted = Fls_Write(offset, &txBuf_test[0], DATA_SIZE_TEST);
    if (E_OK != job_accepted)
    {
        Fls_Print("error %d\r\n", job_accepted);
        return E_NOT_OK;
    }

#ifdef PERF_TEST
    /* Get start time stamp for the write performance measurement */
    startTime = Mcal_GetCurrTime(TIME_USEC);
#endif
    main_handling();
    if (Fls_JobDoneError == 1)
        return E_NOT_OK;
#ifdef PERF_TEST
    elapsedTime = Mcal_GetCurrTime(TIME_USEC) - startTime;
    /* calculate the write transfer rate in Kbps */
    xferRate = (float) (((float) (DATA_SIZE_TEST)) / elapsedTime) * 1000U;
    xferRateInt = (uint32)xferRate;
    Fls_Print(": \n Write %d bytes at transfer rate %d KB/s \r\n",  DATA_SIZE_TEST, xferRateInt);
#endif

    Fls_Print(": Reading \n");

    job_accepted = Fls_Read(offset, &rxBuf_test[0], DATA_SIZE_TEST);
    if (E_OK != job_accepted)
    {
        Fls_Print("error %d\r\n", job_accepted);
        return E_NOT_OK;
    }

#ifdef PERF_TEST
    /* Get start time stamp for the write performance measurement */
    startTime = Mcal_GetCurrTime(TIME_USEC);
#endif
    main_handling();
    if (Fls_JobDoneError == 1)
        return E_NOT_OK;
#ifdef PERF_TEST
    elapsedTime = Mcal_GetCurrTime(TIME_USEC) - startTime;
    /* calculate the write transfer rate in Kbps */
    xferRate = (float) (((float) (DATA_SIZE_TEST)) / elapsedTime) * 1000U;
    xferRateInt = (uint32)xferRate;
    Fls_Print(": \n Read %d bytes at transfer rate %d KB/s \r\n",  DATA_SIZE_TEST, xferRateInt);
#endif

#if 0
    uint32 i = 0;
    while(i != DATA_SIZE_TEST) {
        if(i%64 == 0)
            Fls_Print("\r\n");
        Fls_Print(" %x", rxBuf_test[i++]);
    }
#endif

#if ( STD_ON == FLS_COMPARE_API)
    Fls_Print(": Comparing \n");

    job_accepted = Fls_Compare(offset, &txBuf_test[0], DATA_SIZE_TEST);
    if (E_OK != job_accepted)
    {
        Fls_Print("error %d\r\n", job_accepted);
        return E_NOT_OK;
    }

    main_handling();
    if (Fls_JobDoneError == 1)
        return E_NOT_OK;
#endif /*STD_ON == FLS_COMPARE_API*/

#if ( STD_ON == FLS_CANCEL_API)
    Fls_Print(": Reading \n");

    job_accepted = Fls_Read(offset, &rxBuf_test[0], DATA_SIZE_TEST);
    if (E_OK != job_accepted)
    {
        Fls_Print("error %d\r\n", job_accepted);
        return E_NOT_OK;
    }
    status = Fls_GetStatus();
    Fls_Print("FLS driver current status is %d!!\r\n", status);
    Fls_Print(": Cancel \n");
    Fls_Cancel();
    status = Fls_GetStatus();
    Fls_Print("FLS driver current status is %d!!\r\n", status);

    //main_handling();
    //if (Fls_JobDoneError == 1)
        //return E_NOT_OK;
#endif /*STD_ON == FLS_CANCEL_API*/

#endif /*STD_OFF == FLS_SINGLE_FLASH_MODE*/


    /*ALL TESTS DONE*/
    Fls_Print(": All tests have been completed! \r\n");

    return E_OK;
}

#if (STD_ON == MCAL_QSPI_STL)
Std_ReturnType Qspi_Stl_Test(void)
{
    Std_ReturnType Ret = E_OK;

    Qspi_Stl_Data.Qspi_TxRx_Data[0] = 0;
    Qspi_Stl_Data.Qspi_TxRx_Data[1] = 0;
    Qspi_Stl_Data.Qspi_TxRx_Data[2] = 0;
    Qspi_Stl_Data.Qspi_TxRx_Data[3] = 0;
    Qspi_Stl_Data.Inject_Flag = TRUE;
    Qspi_STL_RequestInterrupt();
    Qspi_STL_ErrInject(QSPI_TXFIFO_CHANNEL);
    Qspi_STL_ErrInject(QSPI_RXFIFO_CHANNEL);
    Mcal_DelayMs(1);

    if(Qspi_Stl_Data.Qspi_TxRx_Data[0] == 1) {
        Fls_Print("DIAG_EID_QSPI_TXFIFO_ECC_CORRECTABLE test ok\n");
    } else {
        Fls_Print("DIAG_EID_QSPI_TXFIFO_ECC_CORRECTABLE test fail\n");
        Ret |= E_NOT_OK;
    }
    if(Qspi_Stl_Data.Qspi_TxRx_Data[1] == 1) {
        Fls_Print("DIAG_EID_QSPI_TXFIFO_ECC_CHECK test ok\n");
    } else {
        Fls_Print("DIAG_EID_QSPI_TXFIFO_ECC_CHECK test fail\n");
        Ret |= E_NOT_OK;
    }
    if(Qspi_Stl_Data.Qspi_TxRx_Data[2] == 1) {
        Fls_Print("DIAG_EID_QSPI_RXFIFO_ECC_CORRECTABLE test ok\n");
    } else {
        Fls_Print("DIAG_EID_QSPI_RXFIFO_ECC_CORRECTABLE test fail\n");
        Ret |= E_NOT_OK;
    }
    if(Qspi_Stl_Data.Qspi_TxRx_Data[3] == 1) {
        Fls_Print("DIAG_EID_QSPI_RXFIFO_ECC_CHECK test ok\n");
    } else {
        Fls_Print("DIAG_EID_QSPI_RXFIFO_ECC_CHECK test fail\n");
        Ret |= E_NOT_OK;
    }
    Qspi_Stl_Data.Inject_Flag = FALSE;
    Qspi_Stl_Data.Qspi_TxRx_Data[0] = 0;
    Qspi_Stl_Data.Qspi_TxRx_Data[1] = 0;
    Qspi_Stl_Data.Qspi_TxRx_Data[2] = 0;
    Qspi_Stl_Data.Qspi_TxRx_Data[3] = 0;

    return Ret;
}
#endif /*STD_ON == MCAL_QSPI_STL*/

#define TEST_WRCYCLE_SKIP_COUNT 300U
#define TEST_LOOPRD_TOTAL_COUNT 300U
uint32 Fls_count = 0U;
uint32 test_stop = 0U;
Std_ReturnType SingleNand_testPassed = E_OK;

/* for single nand mode test, must be run Fls_Demo first */
void Fls_LoopRd_Test(void)
{
#if (STD_ON == FLS_SINGLE_FLASH_MODE)

    if (test_stop != 0U) {
        if (test_stop == 1U) {
            printf("M57TEST-SAFETY-FLS-0003 Test %s\n", E_OK == SingleNand_testPassed ? "Success" : "Fail");
            test_stop ++;
        }
        return ; // stop the loop
    }

    if (Fls_GetStatus() != MEMIF_IDLE)
        return;

    if(Fls_GetJobResult() != MEMIF_JOB_OK) {
        Fls_Print("Fls_LoopRd_Test: FLS job result is not OK!!\r\n");
        SingleNand_testPassed = E_NOT_OK;
        test_stop = 1U;
    }

    if(Fls_count % TEST_WRCYCLE_SKIP_COUNT == 0U) {
        Fls_Print("FLs_erase:: offset=0x%08x\n", offset);
        if(Fls_Erase(offset, (*(FlsConfigSet.sectorListPtr))[0].sectorSize) != E_OK) {
            SingleNand_testPassed = E_NOT_OK;
            test_stop = 1U;
            Fls_Print("FLs_Erase error\n");
        }
    } else if (Fls_count % TEST_WRCYCLE_SKIP_COUNT == 1U) {
        for (int i = 0; i < DATA_SIZE_TEST; i++) {
            txBuf_test[i] = i;
        }
        Fls_Print("FLs_Write:: offset=0x%08x len=%d\n", offset, DATA_SIZE_TEST);
        if(Fls_Write(offset, txBuf_test, DATA_SIZE_TEST) != E_OK) {
            SingleNand_testPassed = E_NOT_OK;
            test_stop = 1U;
            Fls_Print("FLs_Write error\n");
        }
    } else if (Fls_count % TEST_WRCYCLE_SKIP_COUNT == 2U) {
        Fls_Print("FLs_Read:: offset=0x%08x len=%d\n", offset, DATA_SIZE_TEST);
        if(Fls_Read(offset, rxBuf_test, DATA_SIZE_TEST) != E_OK) {
            SingleNand_testPassed = E_NOT_OK;
            test_stop = 1U;
            Fls_Print("FLs_Read error\n");
        }
    } else if (Fls_count % TEST_WRCYCLE_SKIP_COUNT == 3U) {
        Fls_Print("FLs_DataCmp::\n");
        if (ax_memcmp(txBuf_test, rxBuf_test, DATA_SIZE_TEST) != 0U) {
            SingleNand_testPassed = E_NOT_OK;
            test_stop = 1U;
            Fls_Print("Data compare error\n");
        }
    } else { /* test read stress */
        Fls_Print("FLs_Read:: offset=0x%08x len=%d\n", offset, DATA_SIZE_TEST);
        if(Fls_Read(offset, rxBuf_test, DATA_SIZE_TEST) != E_OK) {
            SingleNand_testPassed = E_NOT_OK;
            test_stop = 1U;
            Fls_Print("FLs_Read error\n");
        }
    }
    Fls_count ++;
    if (Fls_count >= TEST_LOOPRD_TOTAL_COUNT)
    {
        Fls_Print("Fls_LoopRd_Test: test stop, count = %d\n", Fls_count);
        test_stop = 1U;
        SingleNand_testPassed = E_OK;
    }
#endif
}

void Fls_Demo(void)
{
    Std_ReturnType testPassed = 0;
    testPassed = Fls_Test();
    printf("M57TEST-SAFETY-FLS-0001 Test %s\n", E_OK == testPassed ? "Success" : "Fail");
#if (STD_ON == MCAL_QSPI_STL)
    testPassed = Qspi_Stl_Test();
    printf("M57TEST-SAFETY-FLS-0002 Test %s\n", E_OK == testPassed ? "Success" : "Fail");
#endif /*STD_ON == MCAL_QSPI_STL*/
}