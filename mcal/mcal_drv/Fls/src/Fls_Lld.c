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
/**
 *  \file     Fls_Lld.c
 *
 *  \brief    This file contains FLS MCAL driver internal functions for Board Nor OSPI
 *
 */
/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */
#include "Fee_Cbk.h"
#include "Spi_Nor.h"
#include "Spi_Nand.h"
#include "Fls_Lld.h"
#include "Dw_Spi.h"
#include "McalLib.h"
#include "StdRegMacros.h"
#include "mmc.h"

/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */
#define MAX_CHUNK_SIZE 4096U
/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */

/* None */

/* ========================================================================== */
/*                 Internal Function Declarations                             */
/* ========================================================================== */

/* ========================================================================== */
/*                            Global Variables                                */
/* ========================================================================== */
#define FLS_START_SEC_VAR_INIT_8
#include "Fls_MemMap.h"

/*Initial erase stage*/
uint8 FlsLldStage = FLS_S_DEFAULT;

#define FLS_STOP_SEC_VAR_INIT_8
#include "Fls_MemMap.h"

#define FLS_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Fls_MemMap.h"
static Fls_SectorType FlsSectorList[FLS_SECTOR_COUNT];
#ifndef FLS_EMMCFLASH_DRIVER
/* QSPI configuration structure */
static Ospi_Object OspiObjects;
Ospi_FlsOps FlsOps;
#endif
#define FLS_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Fls_MemMap.h"

#define FLS_START_SEC_VAR_NO_INIT_8
#include "Fls_MemMap.h"

#if (STD_ON == FLS_BLANK_CHECK_API) || (STD_ON == FLS_COMPARE_API)
static uint8 readData_Buf[MAX_CHUNK_SIZE];
#endif

#if defined(FLS_EMMCFLASH_DRIVER)
static uint8 mmc_buf[MMC_BLOCK_SIZE];
#endif

#define FLS_STOP_SEC_VAR_NO_INIT_8
#include "Fls_MemMap.h"

/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */

#define FLS_START_SEC_CODE
#include "Fls_MemMap.h"

#ifndef FLS_EMMCFLASH_DRIVER
static void Fls_OSPI_initcfg(Ospi_Object* OspiObj)
{
    if (OspiObj != NULL_PTR)
    {
        /* Mark the object as available */
        //copy from generate .c/h.
        OspiObj->flash_type = (uint32)Fls_DrvObj.flashType;
        OspiObj->Ospi_clk = (uint32)Fls_DrvObj.clkSpeed;
        OspiObj->ioMode = (Ospi_IoMode)Fls_DrvObj.xferlines;
        OspiObj->waitTimeout = 0;
        OspiObj->rdDummyClks = 0;
        OspiObj->cmdConvert = 0;
        OspiObj->dataConvert = 0;
        OspiObj->csGpioGroup = FLS_CS_GPIO_GROUP;
        OspiObj->csGpioOffset = FLS_CS_GPIO_OFFSET;
        OspiObj->mainOspiClkSrc = (uint8)Fls_DrvObj.CfgPtr->flashClkSrc;
#if (STD_ON == FLS_RXDS_ENABLE)
        OspiObj->rxds_en = 1U;
        OspiObj->rxds_sample_delay = (uint8)FLS_RXDS_SAMPLE_DELAY;
    #if (STD_ON == FLS_RXDS_REVERT_ENABLE)
        OspiObj->rxds_revert_en = 1U;
    #else
        OspiObj->rxds_revert_en = 0U;
    #endif
#else
        OspiObj->rxds_en = 0U;
        OspiObj->rxds_sample_delay = 0U;
        OspiObj->rxds_revert_en = 0U;
#endif
        OspiObj->isOpen = FALSE;
    }
}

static void Fls_Ops_initcfg(Ospi_FlsOps* Ops)
{
    if (Ops != NULL_PTR)
    {
        /* Mark the object as available */
        //copy from generate .c/h.
        Ops->flash_type = (uint32)Fls_DrvObj.flashType;
        Ops->chipIndex = (uint32)Fls_DrvObj.chipIndex;
    }
}
#endif

static Std_ReturnType Fls_checkDeviceAttributes(void)
{
    Std_ReturnType retVal = E_OK;
#ifndef FLS_EMMCFLASH_DRIVER
    struct spinand_device *spinand;
    struct spinor_device *spinor;
    uint32 i;
#endif

    switch(Fls_DrvObj.flashType)
    {
#ifndef FLS_EMMCFLASH_DRIVER
        case FLS_FLASH_SAFETY_NOR:
            spinor = (struct spinor_device *)Fls_DrvObj.FlsOps->priv;
            if (spinor == NULL_PTR) {
                retVal = E_NOT_OK;
                break;
            }
            for(i = 0; i < Fls_DrvObj.sectorListNum; i++) {
                (*(Fls_DrvObj.sectorListPtr))[i].sectorPageSize = spinor->pagesize;
                if ((*(Fls_DrvObj.sectorListPtr))[i].sectorSize != spinor->erasesize) {
                    retVal = E_NOT_OK;
                    break;
                }
            }
            break;
        case FLS_FLASH_NAND_2K:
        case FLS_FLASH_NAND_4K:
            spinand = (struct spinand_device *)Fls_DrvObj.FlsOps->priv;
            if (spinand == NULL_PTR) {
                retVal = E_NOT_OK;
                break;
            }
            for(i = 0; i < Fls_DrvObj.sectorListNum; i++) {
                (*(Fls_DrvObj.sectorListPtr))[i].sectorPageSize = spinand->pagesize;
                if ((*(Fls_DrvObj.sectorListPtr))[i].sectorSize != spinand->erasesize) {
                    retVal = E_NOT_OK;
                    break;
                }
            }
            break;
#else
        case FLS_FLASH_EMMC:
            /* todo ... emmc类型的参数检查，没有可以不实现 */
            break;
#endif
        default:
            retVal = E_NOT_OK;
            break;
    }
    return retVal;
}

uint32 getSectorIndex(Fls_AddressType TargetAddress)
{
    uint32 ret = 0;
    uint32 startAddr = 0U;
    uint32 endAddr = 0U;
    uint32 index;

    for(index = 0; index < Fls_DrvObj.sectorListNum; index++) {
        startAddr = (*(Fls_DrvObj.sectorListPtr))[index].sectorStartaddress;
        endAddr = startAddr + (*(Fls_DrvObj.sectorListPtr))[index].sectorSize * (*(Fls_DrvObj.sectorListPtr))[index].numberOfSectors - 1U;
        if ((TargetAddress >= startAddr) && (TargetAddress <= endAddr)) {

            ret = index;
            break;
        }
    }
    return ret;
}
#if defined(FLS_EMMCFLASH_DRIVER)
Std_ReturnType Fls_emmcHwUnitInit(void)
{
    Std_ReturnType retVal;

    /* Whether the detected device attributes match the configured device attributes */
    retVal = Fls_checkDeviceAttributes();
    if (retVal != E_OK) {
        EMMC_Print("emmc check device attributes failed\r\n");
        return E_NOT_OK;
    }

    Fls_DrvObj.xferlines = 1;
    Fls_DrvObj.timingMode = MMC_TIMING_LEGACY;
    Fls_DrvObj.clkSpeed = 0;

    retVal = emmc_init();
    if (retVal != E_OK) {
         EMMC_Print("emmc init failed\r\n");
         return E_NOT_OK;
    }

    return E_OK;
}

Std_ReturnType Fls_emmcHwUnitDeInit(void)
{
    //Std_ReturnType retVal;
    /* todo deinit*/

    return E_OK;
}
#else
Std_ReturnType Fls_hwUnitInit(void)
{
    Std_ReturnType retVal;

    Fls_OSPI_initcfg(&OspiObjects);

    Fls_DrvObj.spiObj = &OspiObjects;

    Fls_Ops_initcfg(&FlsOps);

    Fls_DrvObj.FlsOps = &FlsOps;

    retVal = Fls_LldOpen();
    if (retVal != E_OK) {
        Fls_DrvObj.spiObj = NULL_PTR;
        Fls_DrvObj.FlsOps = NULL_PTR;
        return E_NOT_OK;
    }

    /* Whether the detected device attributes match the configured device attributes */
    retVal = Fls_checkDeviceAttributes();
    if (retVal != E_OK) {
        Fls_DrvObj.spiObj = NULL_PTR;
       Fls_DrvObj.FlsOps = NULL_PTR;
       return E_NOT_OK;
   }

    return E_OK;
}

Std_ReturnType Fls_hwUnitDeInit(void)
{
    Std_ReturnType retVal;

    retVal = Fls_LldClose();
    if (retVal != E_OK) {
        return E_NOT_OK;
    }

    ax_memset(&OspiObjects, 0U, sizeof(Ospi_Object));
    ax_memset(&FlsOps, 0U, sizeof(Ospi_FlsOps));
    Fls_DrvObj.spiObj = NULL_PTR;
    Fls_DrvObj.FlsOps = NULL_PTR;

    return E_OK;
}
#endif
static void ReportFlsError(Fls_JobType job)
{
#if (STD_ON == FLS_DEV_ERROR_DETECT)
    switch(job) {
        case FLS_JOB_COMPARE:
            (void) Det_ReportTransientFault(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_COMPARE, FLS_E_COMPARE_FAILED);
            break;
        case FLS_JOB_ERASE:
            (void) Det_ReportTransientFault(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_ERASE, FLS_E_ERASE_FAILED);
            break;
        case FLS_JOB_READ:
            (void) Det_ReportTransientFault(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_READ, FLS_E_READ_FAILED);
            break;
        case FLS_JOB_WRITE:
            (void) Det_ReportTransientFault(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_WRITE, FLS_E_WRITE_FAILED);
            break;
        /* FLS_CoverageGap_03:Dynamic branch coverage for this check for default case is an additional check. */
        default:
            ;/* Do nothing - should not happen in Fully Trusted Environment;
                    'default' clause added to fulfil MISRA Rule 15.3 */
            break;
    }
#else
    (void)job;
#endif
    Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
    Fls_DrvObj.status = MEMIF_IDLE;
}

#if defined(FLS_NORFLASH_DRIVER)
static Std_ReturnType Fls_norRead(uint32 actualChunkSize)
{
    Ospi_FlsOps* Ops = Fls_DrvObj.FlsOps;
    uint32 addr     = Fls_DrvObj.flashAddr;
    uint8 *buf      = Fls_DrvObj.ramAddr;
    uint32 len = actualChunkSize;
    Std_ReturnType retVal = E_OK;
    int            ret;

    if (Ops != NULL_PTR)
    {
        //Qspi_Print("Read > addr %x len %d\r\n", addr, len);
        ret = spinor_read_data(Ops->flash_type, addr, len, buf);
        if( ret != (int)len)
            retVal = E_NOT_OK;
        //Qspi_Print("Read > readlen %d ret %d\r\n", ret, retVal);
    }
    else
    {
        retVal = E_NOT_OK; /*Handle is NULL_PTR*/
    }
    return retVal;
}
#if (STD_ON == FLS_WRITE_ASYNC)
static Std_ReturnType Fls_norAsyncWrite(uint32 actualChunkSize)
{
    Ospi_FlsOps* Ops = Fls_DrvObj.FlsOps;
    struct spinor_device *spinor;
    uint32 addr = Fls_DrvObj.flashAddr;
    uint8 *buf = Fls_DrvObj.ramAddr;
    uint32 len = actualChunkSize;
    uint32 pagesize;
    uint32 page_offset, page_remain;
    static uint32 written = 0U;
    Std_ReturnType retVal = E_OK;
    int            ret;
    Fls_InternalStateType   waitStatus;

    if(Ops != NULL_PTR)
    {
        spinor = (struct spinor_device *)Ops->priv;
        if (spinor == NULL_PTR) {
            return E_NOT_OK;
        }
        pagesize = spinor->pagesize;
         switch (FlsLldStage)
        {
            case FLS_S_DELAY_0_STAGE:
            {
                //Qspi_Print("Write > FLS_S_DELAY_0_STAGE\r\n");
                waitStatus = (Fls_InternalStateType)spinor_check_ready(Ops->flash_type);
                if (waitStatus == FLS_INTERNAL_JOB_DONE)
                {
                    retVal = E_OK;
                    FlsLldStage = FLS_S_INVALID_ADDRESS;
                }
                else if (waitStatus == FLS_INTERNAL_JOB_FAIL)
                {
                    retVal = E_NOT_OK;
                    FlsLldStage = FLS_S_DEFAULT;
                }
                break;
            }
            case FLS_S_INVALID_ADDRESS:
            {
                //Qspi_Print("Write > FLS_S_INVALID_ADDRESS\r\n");
                (void)write_enable(Ops->flash_type);
                retVal = E_OK;
                FlsLldStage = FLS_S_DELAY_1_STAGE;
                Fls_DrvObj.timeOutVal = NOR_WRR_WRITE_TIMEOUT;
                break;
            }
            case FLS_S_DELAY_1_STAGE:
            {
                //Qspi_Print("Write > FLS_S_DELAY_1_STAGE\r\n");
                waitStatus = (Fls_InternalStateType)spinor_check_ready(Ops->flash_type);
                if (waitStatus == FLS_INTERNAL_JOB_DONE)
                {
                    retVal = E_OK;
                    FlsLldStage = FLS_S_CMD_STAGE;
                }
                else if (waitStatus == FLS_INTERNAL_JOB_FAIL)
                {
                    retVal = E_NOT_OK;
                    FlsLldStage = FLS_S_DEFAULT;
                }
                break;
            }
            case FLS_S_CMD_STAGE:
            {
                uint32 offset = addr + written;

                page_offset = offset & (pagesize - 1U);
                /* the size of data remaining on the first page */
                page_remain = (pagesize - page_offset) < (len - written) ? \
                (pagesize - page_offset) : (len - written);
                //Qspi_Print("Write > FLS_S_CMD_STAGE addr %d len %d\r\n", offset, page_remain);
                ret = spinor_write_data(Ops->flash_type, offset, page_remain, buf + written);
                if (ret >= 0)
                {
                    retVal = E_OK;
                    written += (uint32)ret;
                    //Qspi_Print("Write > FLS_S_CMD_STAGE written %d ret %d\r\n", written, ret);
                    FlsLldStage = FLS_S_DELAY_2_STAGE;
                    Fls_DrvObj.timeOutVal = NOR_PAGE_PROG_TIMEOUT;
                }
                else
                {
                    retVal = E_NOT_OK;
                    FlsLldStage = FLS_S_DEFAULT;
                }
                break;
            }
            case FLS_S_DELAY_2_STAGE:
            {
                //Qspi_Print("Write > FLS_S_DELAY_2_STAGE\r\n");
                waitStatus = (Fls_InternalStateType)spinor_check_ready(Ops->flash_type);
                if (waitStatus == FLS_INTERNAL_JOB_DONE)
                {
                    retVal = E_OK;
                    if(written == len)
                    {
                        written = 0U;
                        FlsLldStage = FLS_S_DEFAULT;
                    }
                    else
                    {
                        FlsLldStage = FLS_S_INVALID_ADDRESS;
                    }
                }
                else if (waitStatus == FLS_INTERNAL_JOB_FAIL)
                {
                    retVal = E_NOT_OK;
                    FlsLldStage = FLS_S_DEFAULT;
                }
                break;
            }
            default:
            {
                retVal = E_NOT_OK;
                FlsLldStage = FLS_S_DEFAULT;
                break;
            }
        }
    }
    else
    {
        retVal = E_NOT_OK; /*handle is NULL_PTR */
    }

    return retVal;
}
#else
static Std_ReturnType Fls_norWrite(uint32 actualChunkSize)
{
    Ospi_FlsOps* Ops = Fls_DrvObj.FlsOps;
    struct spinor_device *spinor;
    uint32 addr = Fls_DrvObj.flashAddr;
    uint8 *buf = Fls_DrvObj.ramAddr;
    uint32 len = actualChunkSize;
    uint32 pagesize;
    uint32 page_offset, page_remain, i;
    Std_ReturnType retVal = E_OK;
    int            ret = 0;

    if(Ops != NULL_PTR)
    {
        spinor = (struct spinor_device *)Ops->priv;
        if (spinor == NULL_PTR) {
            return E_NOT_OK;
        }
        pagesize = spinor->pagesize;
        for (i = 0; i < len; ) {
            int written;
            uint32 offset = addr + i;

            page_offset = offset & (pagesize - 1);
            /* the size of data remaining on the first page */
            page_remain = (pagesize - page_offset) < (len - i) ? \
            (pagesize - page_offset) : (len - i);

            (void)write_enable(Ops->flash_type);
            ret = spinor_write_data(Ops->flash_type, offset, page_remain, buf + i);
            if (ret < 0)
                break;
            written = ret;

            ret = spinor_wait_till_ready(Ops->flash_type);
            if (ret < 0)
                break;
            i += (uint32)written;
        }
        if(ret < 0)
            retVal = E_NOT_OK;

    }
    else
    {
        retVal = E_NOT_OK; /*handle is NULL */
    }

    return retVal;
}
#endif
/*
 * Each call only completes one stage instead of all 5 (wait, cmdWrite, wait, CmdWrite, wait)
 */
#if (STD_ON == FLS_ERASE_ASYNC)
static Std_ReturnType Fls_norAsyncErase(uint32 actualChunkSize)
{
    Ospi_FlsOps* Ops = Fls_DrvObj.FlsOps;
    struct spinor_device *spinor;
    uint32 addr = Fls_DrvObj.flashAddr;
    uint32 sector_count;
    uint32 sector_size;
    uint32 sector;
    uint32 leftover;
    uint32 rightover;
    Std_ReturnType retVal = E_OK;
    int            ret;
    Fls_InternalStateType   waitStatus;

    if (Ops != NULL_PTR)
    {
        spinor = (struct spinor_device *)Ops->priv;
        if (spinor == NULL_PTR) {
            return E_NOT_OK;
        }
        sector_count = spinor->blocknum;
        sector_size = spinor->erasesize;
        sector = Fls_DrvObj.flashAddr / sector_size;
        leftover = Fls_DrvObj.flashAddr % sector_size;
        rightover = actualChunkSize % sector_size;
        /*Calculate sector number based on flashAddr, erase one sector at a time*/

        if ((leftover != 0U ) || (rightover != 0U ) || (sector > sector_count))
        {
            return E_NOT_OK;
        }

        switch (FlsLldStage)
        {
            case FLS_S_DELAY_0_STAGE:
            {
                //Qspi_Print("Erase > FLS_S_DELAY_0_STAGE\r\n");
                waitStatus = (Fls_InternalStateType)spinor_check_ready(Ops->flash_type);
                if (waitStatus == FLS_INTERNAL_JOB_DONE)
                {
                    retVal = E_OK;
                    FlsLldStage = FLS_S_INVALID_ADDRESS;
                }
                else if (waitStatus == FLS_INTERNAL_JOB_FAIL)
                {
                    retVal = E_NOT_OK;
                    FlsLldStage = FLS_S_DEFAULT;
                }
                break;
            }
            case FLS_S_INVALID_ADDRESS:
            {
                //Qspi_Print("Erase > FLS_S_INVALID_ADDRESS\r\n");
                (void)write_enable(Ops->flash_type);
                retVal = E_OK;
                FlsLldStage = FLS_S_DELAY_1_STAGE;
                Fls_DrvObj.timeOutVal = NOR_WRR_WRITE_TIMEOUT;
                break;
            }
            case FLS_S_DELAY_1_STAGE:
            {
                //Qspi_Print("Erase > FLS_S_DELAY_1_STAGE\r\n");
                waitStatus = (Fls_InternalStateType)spinor_check_ready(Ops->flash_type);
                if (waitStatus == FLS_INTERNAL_JOB_DONE)
                {
                    retVal = E_OK;
                    FlsLldStage = FLS_S_CMD_STAGE;
                }
                else if (waitStatus == FLS_INTERNAL_JOB_FAIL)
                {
                    retVal = E_NOT_OK;
                    FlsLldStage = FLS_S_DEFAULT;
                }
                break;
            }
            case FLS_S_CMD_STAGE:
            {
                //Qspi_Print("Erase > FLS_S_CMD_STAGE\r\n");
                ret = spinor_erase_sector(Ops->flash_type, addr);
                if (ret == 0)
                {
                    retVal = E_OK;
                    FlsLldStage = FLS_S_DELAY_2_STAGE;
                    Fls_DrvObj.timeOutVal = NOR_SECTOR_ERASE_TIMEOUT;
                }
                else
                {
                    retVal = E_NOT_OK;
                    FlsLldStage = FLS_S_DEFAULT;
                }
                break;
            }
            case FLS_S_DELAY_2_STAGE:
            {
                //Qspi_Print("Erase > FLS_S_DELAY_2_STAGE\r\n");
                waitStatus = (Fls_InternalStateType)spinor_check_ready(Ops->flash_type);
                if (waitStatus == FLS_INTERNAL_JOB_DONE)
                {
                    retVal = E_OK;
                    FlsLldStage = FLS_S_DEFAULT;
                }
                else if (waitStatus == FLS_INTERNAL_JOB_FAIL)
                {
                    retVal = E_NOT_OK;
                    FlsLldStage = FLS_S_DEFAULT;
                }
                break;
            }
            default:
            {
                retVal = E_NOT_OK;
                FlsLldStage = FLS_S_DEFAULT;
                break;
            }
        }
    }
    else
    {
        retVal = E_NOT_OK;
    }

    return retVal;
}
#else
static Std_ReturnType Fls_norErase(uint32 actualChunkSize)
{
    Ospi_FlsOps* Ops = Fls_DrvObj.FlsOps;
    struct spinor_device *spinor;
    uint32 addr = Fls_DrvObj.flashAddr;
    uint32 sector_count;
    uint32 sector_size;
    uint32 sector;
    uint32 leftover;
    uint32 rightover;
    uint32 nsec_size = actualChunkSize;
    Std_ReturnType retVal = E_OK;
    int            ret;

    if (Ops != NULL_PTR)
    {
        spinor = (struct spinor_device *)Ops->priv;
        if (spinor == NULL_PTR) {
            return E_NOT_OK;
        }
        sector_count = spinor->blocknum;
        sector_size = spinor->erasesize;
        sector = Fls_DrvObj.flashAddr / sector_size;
        leftover = Fls_DrvObj.flashAddr % sector_size;
        rightover = actualChunkSize % sector_size;
        /*Calculate sector number based on flashAddr, erase one sector at a time*/

        if ((leftover != 0U ) || (rightover != 0U ) || (sector > sector_count))
        {
            return E_NOT_OK;
        }
        while (nsec_size > 0U) {
            (void)write_enable(Ops->flash_type);

            ret = spinor_erase_sector(Ops->flash_type, addr);
            if (ret != 0) {
                retVal = E_NOT_OK;
                break;
            }

            addr += sector_size;
            nsec_size -= sector_size;

            ret = spinor_wait_till_ready(Ops->flash_type);
            if (ret != 0) {
                retVal = E_NOT_OK;
                break;
            }
        }
    }
    else
    {
        retVal = E_NOT_OK;
    }

    return retVal;
}
#endif

#if (STD_ON == FLS_COMPARE_API)
static Std_ReturnType Fls_norCompare(uint32 actualChunkSize)
{
    Ospi_FlsOps* Ops = Fls_DrvObj.FlsOps;
    uint32 len = actualChunkSize;
    uint32 addr     = Fls_DrvObj.flashAddr;
    uint8 *expDataBuf = Fls_DrvObj.ramAddr;
    Std_ReturnType retVal = E_OK;
    int            ret;

    if (actualChunkSize > MAX_CHUNK_SIZE)
    {
        Qspi_Print("Fls_norCompare > Invalid length %d\r\n", actualChunkSize);
        return E_NOT_OK;
    }
    if (Ops != NULL_PTR)
    {
        //Qspi_Print("Compare(read) > addr %x len %d\r\n", addr, len);
        ret = spinor_read_data(Ops->flash_type, addr, len, readData_Buf);
            if (ret == (int)len)
            {
                if (Fls_VerifyData_priv(expDataBuf, readData_Buf, len) == (boolean)TRUE)
                {
                    retVal = E_OK;
                }
                else
                {
                    retVal = E_COMPARE_MISMATCH;
                }
            }
            else
            {
                retVal = E_NOT_OK;
            }
    }
    else
    {
        retVal = E_NOT_OK; /* Handle is NULL*/
    }
    return retVal;
}
#endif /* #if (STD_ON == FLS_COMPARE_API) */

#if (STD_ON == FLS_BLANK_CHECK_API)
static Std_ReturnType Fls_norBlankCheck(uint32 actualChunkSize)
{
    Ospi_FlsOps* Ops = Fls_DrvObj.FlsOps;
    uint32 len = actualChunkSize;
    uint32 addr     = Fls_DrvObj.flashAddr;
    Std_ReturnType retVal = E_OK;
    int            ret;

    if (actualChunkSize > MAX_CHUNK_SIZE)
    {
        Qspi_Print("Fls_norBlankCheck > Invalid length %d\r\n", actualChunkSize);
        return E_NOT_OK;
    }
    if (Ops != NULL_PTR)
    {
        //Qspi_Print("BlankCheck(read) > addr %x len %d\r\n", addr, len);
        ret = spinor_read_data(Ops->flash_type, addr, len, readData_Buf);
        if (ret == (int)len)
        {
            if (Fls_VerifyData_priv(NULL_PTR, readData_Buf, len) == (boolean)TRUE)
            {
                retVal = E_OK;
            }
            else
            {
                retVal = E_BLANKCHECK_MISMATCH;
            }
        }
        else
        {
            retVal = E_NOT_OK;
        }
    }
    else
    {
        retVal = E_NOT_OK; /*Handle is NULL*/
    }
    return retVal;
}
#endif /* #if (STD_ON == FLS_BLANK_CHECK_API) */

static void processnorJobs(Fls_JobType job)
{
    uint32 chunkSize;
    Std_ReturnType retVal = E_NOT_OK;
    /*Get the MIN of two*/
    if (Fls_DrvObj.length < Fls_DrvObj.jobChunkSize)
    {
        chunkSize = Fls_DrvObj.length;
    }
    else
    {
        chunkSize = Fls_DrvObj.jobChunkSize;
    }

    switch(job) {
        case FLS_JOB_COMPARE:
#if (STD_ON == FLS_COMPARE_API)
            retVal = Fls_norCompare(chunkSize);
#endif
            break;
        case FLS_JOB_ERASE:
#if (STD_ON == FLS_TIMEOUT_SUPERVISION_ENABLED)
            if (FlsLldStage == FLS_S_DEFAULT)
            {
                Fls_DrvObj.prevFlashaddr = Fls_DrvObj.flashAddr;
            }
#endif
#if (STD_ON == FLS_ERASE_ASYNC)
            if (FlsLldStage == FLS_S_DEFAULT)
            {
                FlsLldStage = FLS_S_DELAY_0_STAGE;
                Fls_DrvObj.timeOutVal = NOR_WRR_WRITE_TIMEOUT;

            }
            retVal = Fls_norAsyncErase(chunkSize);
#else
            retVal = Fls_norErase(chunkSize);
#endif
#if (STD_ON == FLS_TIMEOUT_SUPERVISION_ENABLED)
#if (STD_ON == FLS_BLANK_CHECK_API)
            if (retVal == E_OK && FlsLldStage == FLS_S_DEFAULT)
            {
                Fls_DrvObj.flashAddr =  Fls_DrvObj.prevFlashaddr;
                retVal = Fls_norBlankCheck(chunkSize);
                Fls_DrvObj.flashAddr = Fls_DrvObj.prevFlashaddr + Fls_DrvObj.sectorList[0].sectorSize;
            }
            else{
                /* Do Nothing */
            }
#endif
#endif
            break;
        case FLS_JOB_READ:
            retVal = Fls_norRead(chunkSize);
            break;
        case FLS_JOB_WRITE:
#if (STD_ON == FLS_TIMEOUT_SUPERVISION_ENABLED)
#if (STD_ON == FLS_BLANK_CHECK_API)
            retVal = Fls_norBlankCheck(chunkSize);
            if (retVal != E_OK)
              {
                break;
              }
              else{
                  /* Do Nothing */
              }
#endif
#endif
#if (STD_ON == FLS_WRITE_ASYNC)
            if (FlsLldStage == FLS_S_DEFAULT)
            {
                FlsLldStage = FLS_S_DELAY_0_STAGE;
                Fls_DrvObj.timeOutVal = NOR_WRR_WRITE_TIMEOUT;

            }
            retVal = Fls_norAsyncWrite(chunkSize);
#else
            retVal = Fls_norWrite(chunkSize);
#endif
#if (STD_ON == FLS_TIMEOUT_SUPERVISION_ENABLED)
#if (STD_ON == FLS_COMPARE_API)
            if (retVal == E_OK)
              {
                retVal = Fls_norCompare(chunkSize);
              }
              else{
                  /* Do Nothing */
              }
#endif
#endif
            break;
        case FLS_JOB_BLANKCHECK:
#if (STD_ON == FLS_BLANK_CHECK_API)
            retVal = Fls_norBlankCheck(chunkSize);
#endif
            break;
        default:
            retVal = E_NOT_OK;
            break;
    }

    if ((retVal == E_OK) && (FlsLldStage == FLS_S_DEFAULT))
    {
        if(Fls_DrvObj.ramAddr != NULL_PTR) //read write compare need
        {
            Fls_DrvObj.ramAddr = &Fls_DrvObj.ramAddr[chunkSize];
        }

        Fls_DrvObj.flashAddr += chunkSize;
        Fls_DrvObj.length -= chunkSize;
        Fls_DrvObj.transferred += chunkSize;
        //Qspi_Print("Update Fls_DrvObj Fls_DrvObj.flashAddr %x, Fls_DrvObj.length %d, Fls_DrvObj.transferred %d chunkSize %d\r\n", Fls_DrvObj.flashAddr, Fls_DrvObj.length, Fls_DrvObj.transferred, chunkSize);
        if( 0U == Fls_DrvObj.length )
        {
            Fls_DrvObj.jobResultType = MEMIF_JOB_OK;
            Fls_DrvObj.status = MEMIF_IDLE;
            Fls_DrvObj.jobType = FLS_JOB_NONE;
            Fls_DrvObj.transferred = 0;
            if( Fls_DrvObj.Fls_JobEndNotification != NULL_PTR )
            {
                Fls_DrvObj.Fls_JobEndNotification();
            }
        }
    }
    else if (retVal != E_OK) /*if retval == E_NOT_OK or E_COMPARE_MISMATCH*/
    {
        if ((E_BLANKCHECK_MISMATCH == retVal) || (E_COMPARE_MISMATCH == retVal))
        {
            Fls_DrvObj.jobResultType = MEMIF_BLOCK_INCONSISTENT;
            Fls_DrvObj.status = MEMIF_IDLE;
            Fls_DrvObj.jobType = FLS_JOB_NONE;
            Fls_DrvObj.transferred = 0;

            if (FLS_JOB_BLANKCHECK == job)//PRQA S 2992, 2996
            {
#if (STD_ON == FLS_DEV_ERROR_DETECT)
                (void)Det_ReportRuntimeError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_BLANK_CHECK, FLS_E_VERIFY_ERASE_FAILED);
#endif
            }
            else /*if (FLS_JOB_COMPARE == job)*/
            {
#if (STD_ON == FLS_DEV_ERROR_DETECT)
                (void)Det_ReportRuntimeError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_COMPARE, FLS_E_VERIFY_WRITE_FAILED);
#endif
            }

            if( Fls_DrvObj.Fls_JobErrorNotification != NULL_PTR )
            {
                Fls_DrvObj.Fls_JobErrorNotification();
            }
        }
        else /*if retVal == E_NOT_OK*/
        {
            /*Hardware/driver internal error occured*/
            ReportFlsError(job);
            if( Fls_DrvObj.Fls_JobErrorNotification != NULL_PTR )
            {
                Fls_DrvObj.Fls_JobErrorNotification();
            }
        }
        FlsLldStage = FLS_S_DEFAULT;
    }
    else
    {
        /*Do Nothing*/
    }

    return;
}
#endif
#if defined(FLS_NANDFLASH_DRIVER)
#if (STD_ON == FLS_SKIP_BADBLOCK)
static Std_ReturnType Fls_AjustOffset(uint32 flashType, const Fls_SectorType *part, uint32 partOffset, uint32 *phyAddr)
{
    uint32 i;
    uint32 phy_blk_addr;
    Fls_MapTableType (*L2P_table)[] = part->blocksMapTable;
    uint32 blkSizeShift = fls32(part->sectorSize) - 1U;
    uint32 totalPhyBlks = part->numberOfSectors + part->spareSectors;
    uint32 logicBlkNum = (partOffset >> blkSizeShift);
    uint32 blkOffset = partOffset & ((1 << blkSizeShift) - 1);

    if (logicBlkNum >= part->numberOfSectors)
        return E_NOT_OK;

    if ((*L2P_table)[logicBlkNum] != FLS_MAPTABLE_INVALID) {
        *phyAddr = (((*L2P_table)[logicBlkNum] << blkSizeShift) + blkOffset);
        Qspi_Print("get good phyAddr 0x%08x\n", *phyAddr);
        return E_OK;
    }

    for (i = 0U; i < totalPhyBlks; i++) {
        if ((*L2P_table)[i] == FLS_MAPTABLE_INVALID)
            break;
    }

    phy_blk_addr = i > 0U ? (((*L2P_table)[i-1U] + 1U) << blkSizeShift) : part->sectorStartaddress;
    while (i <= logicBlkNum) {
        if (!spinand_block_isbad(flashType, phy_blk_addr))
            (*L2P_table)[i++] = phy_blk_addr >> blkSizeShift;
        phy_blk_addr += (1U << blkSizeShift);
        if (phy_blk_addr >= (part->sectorStartaddress + part->sectorSize * totalPhyBlks))
            break;
    }
    if (i > logicBlkNum) {
        *phyAddr = (((*L2P_table)[logicBlkNum] << blkSizeShift) + blkOffset);
        Qspi_Print("find good phyAddr 0x%08x\n", *phyAddr);
        return E_OK;
    } else {
        return E_NOT_OK;
    }
}

static Std_ReturnType Fls_nandL2P(uint32 flashType, uint32 logicAddr, uint32 *phyAddr)
{
    const Fls_SectorType (*p)[] = Fls_DrvObj.sectorListPtr;
    uint32 index = getSectorIndex(logicAddr);
    uint32 partOffset = logicAddr - (*p)[index].sectorStartaddress;
    Std_ReturnType ret = E_NOT_OK;

    ret = Fls_AjustOffset(flashType, &(*p)[index], partOffset, phyAddr);
    Qspi_Print("logicAddr 0x%08x switch to phyAddr 0x%08x %s!\n", logicAddr, *phyAddr, (ret == E_OK ? "success" : "failed"));
    return ret;
}

static void Fls_nandBbtinit(void)
{
    uint32 i;
    uint32 totalLgcBlks;
    Fls_MapTableType (*bmt)[] = NULL_PTR;

    for (i = 0; i < Fls_DrvObj.sectorListNum; i++) {
        totalLgcBlks = (*Fls_DrvObj.sectorListPtr)[i].numberOfSectors;
        bmt = (*Fls_DrvObj.sectorListPtr)[i].blocksMapTable;
        ax_memset((void *)bmt, 0xffU, sizeof(Fls_MapTableType) * totalLgcBlks);
    }
}
#endif

static Std_ReturnType Fls_nandRead(boolean Async)
{
    Ospi_FlsOps* Ops = Fls_DrvObj.FlsOps;
    Fls_AddressType phyAddr;
    struct spinand_device *spinand;
    uint32 chunkSize = Fls_DrvObj.jobChunkSize;
    uint32 currentTransferred = 0;
    uint32 page_offset, page_remain;
    int ret = 0;

    if (Ops == NULL_PTR) {
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_NOT_OK;
    }

    spinand = (struct spinand_device *)Ops->priv;
    if (spinand == NULL_PTR) {
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_NOT_OK;
    }

#if (STD_ON == FLS_SKIP_BADBLOCK)
    if (Fls_nandL2P(spinand->flash_type, Fls_DrvObj.flashAddr, &phyAddr) != E_OK) {
        Qspi_Print("%s: No available good blocks.\n", __func__);
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_NOT_OK;
    }
#else
    phyAddr = Fls_DrvObj.flashAddr;
#endif

     page_offset = phyAddr & (uint32)(spinand->pagesize - 1U);
     /* the size of data remaining on the first page */
     page_remain = (spinand->pagesize - page_offset) < Fls_DrvObj.length ? \
     (spinand->pagesize - page_offset) : Fls_DrvObj.length;
     if(chunkSize > page_remain) {
         chunkSize = page_remain;
     }

     spinand_eraseblock_no = phyAddr >> (uint32)(fls32(spinand->erasesize) - 1);

     if(Async == (boolean)TRUE) {
        ret = spinand_read_page_async(Ops->flash_type, phyAddr, Fls_DrvObj.ramAddr, chunkSize, 0);
     } else {
        ret = spinand_read_page(Ops->flash_type, phyAddr, Fls_DrvObj.ramAddr, chunkSize, 0);
     }
     if (ret < 0) {
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
         return E_NOT_OK;
     }

    if(Async == (boolean)TRUE)
        currentTransferred = (uint32)ret;
     else
        currentTransferred = chunkSize;

    Fls_DrvObj.flashAddr += currentTransferred;
    Fls_DrvObj.ramAddr += currentTransferred;
    Fls_DrvObj.length -= currentTransferred;
    Fls_DrvObj.transferred += currentTransferred;
    if( 0U == Fls_DrvObj.length)
    {
        //Qspi_Print("Fls_nandRead finish \r\n");
        Fls_DrvObj.jobResultType = MEMIF_JOB_OK;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
    }
     return E_OK;
}

#if (STD_ON == FLS_BLANK_CHECK_API)
static Std_ReturnType Fls_nandBlankCheck(void)
{
    Std_ReturnType retVal = E_NOT_OK;
    uint32 lastTransferred, currentTransferred;

    if(Fls_DrvObj.jobChunkSize > MAX_CHUNK_SIZE)
    {
        Qspi_Print("Fls_nandCompare compare error jobChunkSize is too big %x\r\n", Fls_DrvObj.jobChunkSize);
        return E_NOT_OK;
    }

    Fls_DrvObj.ramAddr = readData_Buf;
    lastTransferred = Fls_DrvObj.transferred;
    retVal = Fls_nandRead(FALSE);
    if (retVal != E_OK) {
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_NOT_OK;
    }

    currentTransferred = Fls_DrvObj.transferred - lastTransferred;
    if (Fls_VerifyData_priv(NULL_PTR, readData_Buf, currentTransferred) != (boolean)TRUE)
    {
        Qspi_Print("Fls_nandBlankCheck compare error currentTransferred %d\r\n", currentTransferred);
        Fls_DrvObj.jobResultType = MEMIF_BLOCK_INCONSISTENT;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_BLANKCHECK_MISMATCH;
    }

    if( 0U == Fls_DrvObj.length)
    {
        //Qspi_Print("Fls_nandBlankCheck finish\r\n");
        Fls_DrvObj.jobResultType = MEMIF_JOB_OK;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
    }
    return E_OK;
}
#endif /* #if (STD_ON == FLS_BLANK_CHECK_API) */

#if (STD_ON == FLS_COMPARE_API)
static Std_ReturnType Fls_nandCompare(void)
{
    Std_ReturnType retVal = E_NOT_OK;
    uint32 lastTransferred, currentTransferred;

    if(Fls_DrvObj.jobChunkSize > MAX_CHUNK_SIZE)
    {
        Qspi_Print("Fls_nandCompare compare error jobChunkSize is too big %x\r\n", Fls_DrvObj.jobChunkSize);
        return E_NOT_OK;
    }
    Fls_DrvObj.ramAddr = readData_Buf;
    lastTransferred = Fls_DrvObj.transferred;
    retVal = Fls_nandRead(FALSE);
    if (retVal != E_OK) {
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_NOT_OK;
    }
    currentTransferred = Fls_DrvObj.transferred - lastTransferred;
    if (Fls_VerifyData_priv(Fls_DrvObj.cmpRamAddr, readData_Buf, currentTransferred) != (boolean)TRUE)
    {
        Qspi_Print("Fls_nandCompare compare error currentTransferred %d cmpdata %x readdata %x\r\n", \
                currentTransferred, *(uint32 *)Fls_DrvObj.cmpRamAddr, *(uint32 *)readData_Buf);

        Fls_DrvObj.jobResultType = MEMIF_BLOCK_INCONSISTENT;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_COMPARE_MISMATCH;
    }

    Fls_DrvObj.cmpRamAddr += currentTransferred;
    if( 0U == Fls_DrvObj.length)
    {
        Fls_DrvObj.jobResultType = MEMIF_JOB_OK;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
    }
    return E_OK;
}
#endif /* #if (STD_ON == FLS_COMPARE_API) */

static Std_ReturnType Fls_nandErase(boolean Async)
{
    Ospi_FlsOps* Ops = Fls_DrvObj.FlsOps;
    Fls_AddressType phyAddr;
    struct spinand_device *spinand;
    uint32 currentTransferred = 0;
    int ret = 0;

    if (Ops == NULL_PTR) {
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_NOT_OK;
    }

    spinand = (struct spinand_device *)Ops->priv;
    if (spinand == NULL_PTR) {
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_NOT_OK;
    }

#if (STD_ON == FLS_SKIP_BADBLOCK)
    if (Fls_nandL2P(spinand->flash_type, Fls_DrvObj.flashAddr, &phyAddr) != E_OK) {
        Qspi_Print("%s: No available good blocks.\n", __func__);
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_NOT_OK;
    }
#else
    phyAddr = Fls_DrvObj.flashAddr;
#endif

    if(Async == (boolean)TRUE) {
        ret = spinand_erase_sector_async(Ops->flash_type, phyAddr);
    } else {
        ret = spinand_erase_sector(Ops->flash_type, phyAddr);
    }
    if (ret < 0) {
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_NOT_OK;
    }

    if (Async == (boolean)TRUE) {
        currentTransferred = (uint32)ret;
    } else {
        currentTransferred = spinand->erasesize;
    }
    Fls_DrvObj.flashAddr += currentTransferred;
    Fls_DrvObj.length -= currentTransferred;
    Fls_DrvObj.transferred += currentTransferred;
    if (0U == Fls_DrvObj.length)
    {
        Fls_DrvObj.jobResultType = MEMIF_JOB_OK;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        //Fls_DrvObj.transferred = 0;
    }

    return E_OK;
}

static Std_ReturnType Fls_nandWrite(boolean Async)
{
    Ospi_FlsOps* Ops = Fls_DrvObj.FlsOps;
    Fls_AddressType phyAddr;
    struct spinand_device *spinand;
    uint32 chunkSize = Fls_DrvObj.jobChunkSize;
    uint32 currentTransferred = 0;
    uint32 page_offset, page_remain;
    int ret = 0;

    if (Ops == NULL_PTR) {
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_NOT_OK;
    }

    spinand = (struct spinand_device *)Ops->priv;
    if (spinand == NULL_PTR) {
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_NOT_OK;
    }
#if (STD_ON == FLS_SKIP_BADBLOCK)
    if (Fls_nandL2P(spinand->flash_type, Fls_DrvObj.flashAddr, &phyAddr) != E_OK) {
        Qspi_Print("%s: No available good blocks.\n", __func__);
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_NOT_OK;
    }
#else
    phyAddr = Fls_DrvObj.flashAddr;
#endif

    page_offset = phyAddr & (uint32)(spinand->pagesize - 1U);
    /* the size of data remaining on the first page */
    page_remain = (spinand->pagesize - page_offset) < Fls_DrvObj.length ? \
    (spinand->pagesize - page_offset) : Fls_DrvObj.length;

    if(chunkSize > page_remain) {
        chunkSize = page_remain;
    }

    spinand_eraseblock_no = phyAddr >> (uint32)(fls32(spinand->erasesize) - 1);
    //Qspi_Print("Fls_nandWrite1: Fls_DrvObj.flashAddr %x Fls_DrvObj.ramAddr %x, chunkSize %x\r\n", Fls_DrvObj.flashAddr, Fls_DrvObj.ramAddr, chunkSize);
    if(Async == (boolean)TRUE) {
        ret = spinand_write_page_async(Ops->flash_type, phyAddr, Fls_DrvObj.ramAddr, chunkSize, 0);
    } else {
        ret = spinand_write_page(Ops->flash_type, phyAddr, Fls_DrvObj.ramAddr, chunkSize, 0);
    }
    if (ret < 0) {
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_NOT_OK;
    }

    if (Async == (boolean)TRUE) {
        currentTransferred = (uint32)ret;
    } else {
        currentTransferred = chunkSize;
    }
    Fls_DrvObj.flashAddr += currentTransferred;
    Fls_DrvObj.ramAddr += currentTransferred;
    Fls_DrvObj.length -= currentTransferred;
    Fls_DrvObj.transferred += currentTransferred;
    /*Qspi_Print("Fls_nandWrite2: Fls_DrvObj.flashAddr %x Fls_DrvObj.ramAddr %x, Fls_DrvObj.transferred %x Fls_DrvObj.length %x\r\n", \
            Fls_DrvObj.flashAddr, Fls_DrvObj.ramAddr, Fls_DrvObj.transferred, Fls_DrvObj.length);*/
    if( 0U == Fls_DrvObj.length )
    {
        Fls_DrvObj.jobResultType = MEMIF_JOB_OK;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
    }

    return E_OK;
}

static void processnandJobs(Fls_JobType job)
{
    Std_ReturnType retVal = E_NOT_OK;

    switch(job) {
        case FLS_JOB_COMPARE:
#if (STD_ON == FLS_COMPARE_API)
            retVal = Fls_nandCompare();
#endif
            break;
        case FLS_JOB_ERASE:
#if (STD_ON == FLS_TIMEOUT_SUPERVISION_ENABLED)
            if (FlsLldStage == FLS_S_DEFAULT)
            {
                Fls_DrvObj.prevFlashaddr = Fls_DrvObj.flashAddr;
            }
#endif
#if (STD_ON == FLS_ERASE_ASYNC)
            if (FlsLldStage == FLS_S_DEFAULT)
            {
                FlsLldStage = FLS_S_DELAY_0_STAGE;
                Fls_DrvObj.timeOutVal = NAND_WRR_WRITE_TIMEOUT;

            }
            retVal = Fls_nandErase(TRUE);
#else
            retVal = Fls_nandErase(FALSE);
#endif
#if (STD_ON == FLS_TIMEOUT_SUPERVISION_ENABLED)
#if (STD_ON == FLS_BLANK_CHECK_API)
            if (retVal == E_OK && FlsLldStage == FLS_S_DEFAULT)
            {
                Fls_DrvObj.flashAddr =  Fls_DrvObj.prevFlashaddr;
                retVal = Fls_nandBlankCheck();
                Fls_DrvObj.flashAddr = Fls_DrvObj.prevFlashaddr + Fls_DrvObj.sectorList[0].sectorSize;
            }
            else{
                /* Do Nothing */
            }
#endif
#endif
            break;
        case FLS_JOB_READ:
            retVal = Fls_nandRead(FALSE);
            break;
        case FLS_JOB_WRITE:
#if (STD_ON == FLS_TIMEOUT_SUPERVISION_ENABLED)
#if (STD_ON == FLS_BLANK_CHECK_API)
            retVal = Fls_nandBlankCheck();
            if (retVal != E_OK)
              {
                break;
              }
              else{
                  /* Do Nothing */
              }
#endif
#endif
#if (STD_ON == FLS_WRITE_ASYNC)
            if (FlsLldStage == FLS_S_DEFAULT)
            {
                FlsLldStage = FLS_S_DELAY_0_STAGE;
                Fls_DrvObj.timeOutVal = NAND_WRR_WRITE_TIMEOUT;

            }
            retVal = Fls_nandWrite(TRUE);
#else
            retVal = Fls_nandWrite(FALSE);
#endif
#if (STD_ON == FLS_TIMEOUT_SUPERVISION_ENABLED)
#if (STD_ON == FLS_COMPARE_API)
            if (retVal == E_OK)
              {
                retVal = Fls_nandCompare();
              }
              else{
                  /* Do Nothing */
              }
#endif
#endif
            break;
        case FLS_JOB_BLANKCHECK:
#if (STD_ON == FLS_BLANK_CHECK_API)
            retVal = Fls_nandBlankCheck();
#endif
            break;
        default:
            retVal = E_NOT_OK;
            break;
    }

    if ((retVal == E_OK) && (Fls_DrvObj.jobResultType == MEMIF_JOB_OK)) {
        if( Fls_DrvObj.Fls_JobEndNotification != NULL_PTR )
        {
            Fls_DrvObj.Fls_JobEndNotification();
        }

    }
    if (retVal != E_OK) /*if retval == E_NOT_OK or E_COMPARE_MISMATCH*/
    {
        if ((E_BLANKCHECK_MISMATCH == retVal) || (E_COMPARE_MISMATCH == retVal))
        {
            if (FLS_JOB_BLANKCHECK == job)
            {
#if (STD_ON == FLS_DEV_ERROR_DETECT)
                (void)Det_ReportRuntimeError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_BLANK_CHECK, FLS_E_VERIFY_ERASE_FAILED);
#endif
            }
            else /*if (FLS_JOB_COMPARE == job)*/
            {
#if (STD_ON == FLS_DEV_ERROR_DETECT)
                (void)Det_ReportRuntimeError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_COMPARE, FLS_E_VERIFY_WRITE_FAILED);
#endif
            }

            if( Fls_DrvObj.Fls_JobErrorNotification != NULL_PTR )
            {
                Fls_DrvObj.Fls_JobErrorNotification();
            }
        }
        else /*if retVal == E_NOT_OK*/
        {
            /*Hardware/driver internal error occured*/
            ReportFlsError(job);
            if( Fls_DrvObj.Fls_JobErrorNotification != NULL_PTR )
            {
                Fls_DrvObj.Fls_JobErrorNotification();
            }
        }
    }

    return;
}
#endif
#if defined(FLS_EMMCFLASH_DRIVER)
static Std_ReturnType Fls_emmcRead(boolean Async)
{
    uint32 flashaddr = Fls_DrvObj.flashAddr;  //flashaddr by byte
    uint8 *buf = Fls_DrvObj.ramAddr;
    uint32 len2read = Fls_DrvObj.length;
    uint32 transfered, length;
    uint32 offset = flashaddr % MMC_BLOCK_SIZE;
    uint32 start;  //used record start block to read in process
    uint32 blk_cnt = 0;
    uint32 start_blk = flashaddr / MMC_BLOCK_SIZE;
    uint32 end_blk = (flashaddr + Fls_DrvObj.length - 1) / MMC_BLOCK_SIZE;
    Std_ReturnType retVal = E_OK;
    int ret = 0;

	EMMC_Print("Fls_emmcRead addr:%u len:%d, start_blk:%u, end_blk:%u\n\r",
			flashaddr, len2read, start_blk, end_blk);
	EMMC_Print("Fls_emmcRead ram_addr:0x%x\n\r", (uint32)buf);
	start = start_blk;
    //all data in 1 block or start addr not align to block
    if ((start_blk == end_blk) || offset) {
        blk_cnt = 1;
        start = start_blk;
        ret = emmc_read(start, blk_cnt, mmc_buf);
        if(ret) {
            EMMC_Print("emmc_read block failed:%d\r\n", ret);
            retVal = E_NOT_OK;
            goto emmc_rd_return;
        } else {
            length = (len2read > (MMC_BLOCK_SIZE - offset)) ? (MMC_BLOCK_SIZE - offset) : len2read;
            memcpy(buf, mmc_buf + offset, length);
            if (start_blk == end_blk) {
                retVal = E_OK;
                goto emmc_rd_return;
            }
        }
    }

    len2read -= offset ? (MMC_BLOCK_SIZE - offset) : 0;
    transfered = offset ? (MMC_BLOCK_SIZE - offset) : 0;
    if (end_blk - start_blk >= 1) {
        start += blk_cnt;
        if (len2read % MMC_BLOCK_SIZE)
			blk_cnt = end_blk - start_blk;
		else
			blk_cnt = end_blk - start_blk + 1;
        length = blk_cnt * MMC_BLOCK_SIZE;
        ret = emmc_read(start, blk_cnt, buf + transfered);
        if(ret) {
            EMMC_Print("emmc_read block failed:%d\r\n", ret);
            retVal = E_NOT_OK;
            goto emmc_rd_return;
        } else {
            len2read -= length;
            transfered += length;
        }
    }

    if (len2read != 0) {
        start = end_blk;
        blk_cnt = 1;
        length = len2read;
        ret = emmc_read(start, blk_cnt, mmc_buf);
        if(ret) {
            retVal = E_NOT_OK;
            EMMC_Print("emmc_read block failed:%d\r\n", ret);
            goto emmc_rd_return;
        } else {
            memcpy(buf + transfered, mmc_buf, length);
            len2read -= length;
            transfered += length;
        }
    }

emmc_rd_return:
    if (ret) {
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
    } else {
        Fls_DrvObj.jobResultType = MEMIF_JOB_OK;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
    }

    return retVal;
}

#if (STD_ON == FLS_BLANK_CHECK_API)
static Std_ReturnType Fls_emmcBlankCheck(void)
{
    Std_ReturnType retVal = E_NOT_OK;
    uint32 lastTransferred, currentTransferred;

    if(Fls_DrvObj.jobChunkSize > MAX_CHUNK_SIZE)
    {
        Qspi_Print("Fls_nandCompare compare error jobChunkSize is too big %x\r\n", Fls_DrvObj.jobChunkSize);
        return E_NOT_OK;
    }

    Fls_DrvObj.ramAddr = readData_Buf;
    lastTransferred = Fls_DrvObj.transferred;
    retVal = Fls_emmcRead(FALSE);
    if (retVal != E_OK) {
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_NOT_OK;
    }

    currentTransferred = Fls_DrvObj.transferred - lastTransferred;
    if (Fls_VerifyData_priv(NULL_PTR, readData_Buf, currentTransferred) != (boolean)TRUE)
    {
        Qspi_Print("Fls_nandBlankCheck compare error currentTransferred %d\r\n", currentTransferred);
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_BLANKCHECK_MISMATCH;
    }

    if( 0U == Fls_DrvObj.length)
    {
        //Qspi_Print("Fls_nandBlankCheck finish\r\n");
        Fls_DrvObj.jobResultType = MEMIF_JOB_OK;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
    }
    return E_OK;
}
#endif /* #if (STD_ON == FLS_BLANK_CHECK_API) */

#if (STD_ON == FLS_COMPARE_API)
static Std_ReturnType Fls_emmcCompare(void)
{
    Std_ReturnType retVal = E_NOT_OK;
    uint32 lastTransferred, currentTransferred;

    if(Fls_DrvObj.jobChunkSize > MAX_CHUNK_SIZE)
    {
        Qspi_Print("Fls_nandCompare compare error jobChunkSize is too big %x\r\n", Fls_DrvObj.jobChunkSize);
        return E_NOT_OK;
    }
    Fls_DrvObj.ramAddr = readData_Buf;
    lastTransferred = Fls_DrvObj.transferred;
    retVal = Fls_emmcRead(FALSE);
    if (retVal != E_OK) {
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_NOT_OK;
    }
    currentTransferred = Fls_DrvObj.transferred - lastTransferred;
    if (Fls_VerifyData_priv(Fls_DrvObj.cmpRamAddr, readData_Buf, currentTransferred) != (boolean)TRUE)
    {
        Qspi_Print("Fls_nandCompare compare error currentTransferred %d cmpdata %x readdata %x\r\n", \
                currentTransferred, *(uint32 *)Fls_DrvObj.cmpRamAddr, *(uint32 *)readData_Buf);

        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_COMPARE_MISMATCH;
    }

    Fls_DrvObj.cmpRamAddr += currentTransferred;
    if( 0U == Fls_DrvObj.length)
    {
        Fls_DrvObj.jobResultType = MEMIF_JOB_OK;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
    }
    return E_OK;
}
#endif /* #if (STD_ON == FLS_COMPARE_API) */

static Std_ReturnType Fls_emmcErase(boolean Async)
{
    Fls_AddressType phyAddr = Fls_DrvObj.flashAddr;
    Fls_LengthType len = Fls_DrvObj.length;
    int ret = 0;
    uint32 start = phyAddr / MMC_BLOCK_SIZE;
    uint32 blkcnt = (len + MMC_BLOCK_SIZE - 1) / MMC_BLOCK_SIZE;

    if(Async == (boolean)TRUE) {
        ret = emmc_erase_async(start, blkcnt);
    } else {
        ret = emmc_erase(start, blkcnt);
    }
    if (ret < 0) {
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
        return E_NOT_OK;
    } else if (0U == ret) {
        Fls_DrvObj.jobResultType = MEMIF_JOB_OK;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
    }

    return E_OK;
}

static Std_ReturnType Fls_emmcWrite(boolean Async)
{
    uint32 flashaddr = Fls_DrvObj.flashAddr;  //flashaddr by byte
    uint8 *buf = Fls_DrvObj.ramAddr;
    uint32 len2write = Fls_DrvObj.length;
    uint32 transfered, length;
    uint32 offset = flashaddr % MMC_BLOCK_SIZE;
    uint32 start;  //used record start block to read in process
    uint32 blk_cnt = 0;
    uint32 start_blk = flashaddr / MMC_BLOCK_SIZE;
    uint32 end_blk = (flashaddr + Fls_DrvObj.length - 1) / MMC_BLOCK_SIZE;
    Std_ReturnType retVal = E_OK;
    int ret = 0;

	EMMC_Print("Fls_emmcWrite fls_addr:%u len:%d, start_blk:%u, end_blk:%u\n\r",
			flashaddr, len2write, start_blk, end_blk);
	EMMC_Print("Fls_emmcWrite ram_addr:0x%x\n\r", (uint32)buf);
    start = start_blk;
    //all data in 1 block or start addr not align to block
    if ((start_blk == end_blk) || offset) {
        blk_cnt = 1;
        if (offset) {
            ret = emmc_read(start, blk_cnt, mmc_buf);
            if(ret) {
                EMMC_Print("emmc_read block:%u failed:%d\r\n", start, ret);
                retVal = E_NOT_OK;
                goto emmc_wr_return;
            }

            length = (len2write > (MMC_BLOCK_SIZE - offset)) ? (MMC_BLOCK_SIZE - offset) : len2write;
            memcpy(mmc_buf + offset, buf, length);
        }
        ret = emmc_write(start, blk_cnt, offset ? mmc_buf : buf);
        if(ret) {
            EMMC_Print("emmc_write block:%u failed:%d\r\n", start, ret);
            retVal = E_NOT_OK;
            goto emmc_wr_return;
        }
        if (start_blk == end_blk) {
            retVal = E_OK;
            goto emmc_wr_return;
        }
    }

    len2write -= offset ? (MMC_BLOCK_SIZE - offset) : 0;
    transfered = offset ? (MMC_BLOCK_SIZE - offset) : 0;
    if (end_blk - start_blk >= 1) {
        start += blk_cnt;
		if (len2write % MMC_BLOCK_SIZE)
			blk_cnt = end_blk - start_blk;
		else
			blk_cnt = end_blk - start_blk + 1;
        length = blk_cnt * MMC_BLOCK_SIZE;
        ret = emmc_write(start, blk_cnt, buf + transfered);
        if(ret) {
            EMMC_Print("emmc_read block:%u failed:%d\r\n", start, ret);
            retVal = E_NOT_OK;
            goto emmc_wr_return;
        } else {
            len2write -= length;
            transfered += length;
        }
    }

    if (len2write != 0) {
        start = end_blk;
        blk_cnt = 1;
        length = len2write;
        ret = emmc_read(start, blk_cnt, mmc_buf);
        if(ret) {
            retVal = E_NOT_OK;
            EMMC_Print("emmc_read block:%u failed:%d\r\n", start, ret);
            goto emmc_wr_return;
        } else {
            memcpy(mmc_buf, buf + transfered, length);
            ret = emmc_write(start, blk_cnt, mmc_buf);
            if(ret) {
                EMMC_Print("emmc_write block:%u failed:%d\r\n", start, ret);
                retVal = E_NOT_OK;
                goto emmc_wr_return;
            }
                len2write -= length;
                transfered += length;
            }
    }

emmc_wr_return:
    if (ret) {
        Fls_DrvObj.jobResultType = MEMIF_JOB_FAILED;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
    } else {
        Fls_DrvObj.jobResultType = MEMIF_JOB_OK;
        Fls_DrvObj.status = MEMIF_IDLE;
        Fls_DrvObj.jobType = FLS_JOB_NONE;
    }

    return retVal;
}

static void processemmcJobs(Fls_JobType job)
{
    Std_ReturnType retVal = E_NOT_OK;

    switch(job) {
        case FLS_JOB_COMPARE:
#if (STD_ON == FLS_COMPARE_API)
            retVal = Fls_emmcCompare();
#endif
            break;
        case FLS_JOB_ERASE:
#if (STD_ON == FLS_TIMEOUT_SUPERVISION_ENABLED)
            if (FlsLldStage == FLS_S_DEFAULT)
            {
                Fls_DrvObj.prevFlashaddr = Fls_DrvObj.flashAddr;
            }
#endif
#if (STD_ON == FLS_ERASE_ASYNC)
            if (FlsLldStage == FLS_S_DEFAULT)
            {
                FlsLldStage = FLS_S_DELAY_0_STAGE;
                Fls_DrvObj.timeOutVal = NAND_WRR_WRITE_TIMEOUT;

            }
            retVal = Fls_emmcErase(TRUE);
#else
            retVal = Fls_emmcErase(FALSE);
#endif
#if (STD_ON == FLS_TIMEOUT_SUPERVISION_ENABLED)
#if (STD_ON == FLS_BLANK_CHECK_API)
            if (retVal == E_OK && FlsLldStage == FLS_S_DEFAULT)
            {
                Fls_DrvObj.flashAddr =  Fls_DrvObj.prevFlashaddr;
                retVal = Fls_emmcBlankCheck();
                Fls_DrvObj.flashAddr = Fls_DrvObj.prevFlashaddr + Fls_DrvObj.sectorList[0].sectorSize;
            }
            else{
                /* Do Nothing */
            }
#endif
#endif
            break;
        case FLS_JOB_READ:
            retVal = Fls_emmcRead(FALSE);
            break;
        case FLS_JOB_WRITE:
#if (STD_ON == FLS_TIMEOUT_SUPERVISION_ENABLED)
#if (STD_ON == FLS_BLANK_CHECK_API)
            retVal = Fls_emmcBlankCheck();
            if (retVal != E_OK)
              {
                break;
              }
              else{
                  /* Do Nothing */
              }
#endif
#endif
#if (STD_ON == FLS_WRITE_ASYNC)
            if (FlsLldStage == FLS_S_DEFAULT)
            {
                FlsLldStage = FLS_S_DELAY_0_STAGE;
                Fls_DrvObj.timeOutVal = NAND_WRR_WRITE_TIMEOUT;

            }
            retVal = Fls_emmcWrite(TRUE);
#else
            retVal = Fls_emmcWrite(FALSE);
#endif
#if (STD_ON == FLS_TIMEOUT_SUPERVISION_ENABLED)
#if (STD_ON == FLS_COMPARE_API)
            if (retVal == E_OK)
              {
                retVal = Fls_emmcCompare();
              }
              else{
                  /* Do Nothing */
              }
#endif
#endif
            break;
        case FLS_JOB_BLANKCHECK:
#if (STD_ON == FLS_BLANK_CHECK_API)
            retVal = Fls_emmcBlankCheck();
#endif
            break;
        default:
            retVal = E_NOT_OK;
            break;
    }

    if ((retVal == E_OK) && (Fls_DrvObj.jobResultType == MEMIF_JOB_OK)) {
        if( Fls_DrvObj.Fls_JobEndNotification != NULL_PTR )
        {
            Fls_DrvObj.Fls_JobEndNotification();
        }

    }
    if (retVal != E_OK) /*if retval == E_NOT_OK or E_COMPARE_MISMATCH*/
    {
        if ((E_BLANKCHECK_MISMATCH == retVal) || (E_COMPARE_MISMATCH == retVal))
        {
            if (FLS_JOB_BLANKCHECK == job)
            {
#if (STD_ON == FLS_DEV_ERROR_DETECT)
                (void)Det_ReportRuntimeError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_BLANK_CHECK, FLS_E_VERIFY_ERASE_FAILED);
#endif
            }
            else /*if (FLS_JOB_COMPARE == job)*/
            {
                Fls_DrvObj.jobResultType = MEMIF_BLOCK_INCONSISTENT;
#if (STD_ON == FLS_DEV_ERROR_DETECT)
                (void)Det_ReportRuntimeError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_COMPARE, FLS_E_VERIFY_WRITE_FAILED);
#endif
            }

            if( Fls_DrvObj.Fls_JobErrorNotification != NULL_PTR )
            {
                Fls_DrvObj.Fls_JobErrorNotification();
            }
        }
        else /*if retVal == E_NOT_OK*/
        {
            /*Hardware/driver internal error occured*/
            ReportFlsError(job);
            if( Fls_DrvObj.Fls_JobErrorNotification != NULL_PTR )
            {
                Fls_DrvObj.Fls_JobErrorNotification();
            }
        }
    }

    return;
}
#endif
void processJobs(Fls_JobType job)
{
    switch(Fls_DrvObj.flashType)
    {
#if defined(FLS_NORFLASH_DRIVER)
        case FLS_FLASH_SAFETY_NOR:
            processnorJobs(job);
            break;
#endif
#if defined(FLS_NANDFLASH_DRIVER)
        case FLS_FLASH_NAND_2K:
        case FLS_FLASH_NAND_4K:
            processnandJobs(job);
            break;
#endif
#if defined(FLS_EMMCFLASH_DRIVER)
        case FLS_FLASH_EMMC:
            processemmcJobs(job);
            break;
#endif
        default: //PRQA S 2016
            ;
            break;
    }
}

boolean Fls_VerifyData_priv(const uint8 *expData,
                const uint8 *rxData,
                uint32 length)
{
    uint32 idx = 0U;
    uint32 match = 1U;
    boolean retVal = FALSE;
    const uint8 *expData_local = (const uint8 *)expData;
    const uint8 *rxData_local = (const uint8 *)rxData;

    if (rxData_local == NULL_PTR)
        return FALSE;

    for(idx = 0; ((idx < length) && (match != 0U)); idx++)
    {
        if (expData_local == NULL_PTR) {
            if(NOR_ERASED_DATA != *rxData_local)
            {
                match = 0U;
            }
        } else {
            if(*expData_local != *rxData_local)
            {
                match = 0U;
            }
            expData_local++;
        }
        rxData_local++;
    }
    if(match == 1U)
    {
        retVal = TRUE;
    }
    return retVal;
}

#ifndef FLS_EMMCFLASH_DRIVER
Std_ReturnType Fls_LldOpen(void)
{
    Std_ReturnType             retVal = E_OK;
    Ospi_Object* ospi_obj = Fls_DrvObj.spiObj;
    Ospi_FlsOps* fls_ops = Fls_DrvObj.FlsOps;
    uint32 flash_delay_setting = 0;
    int ret;


    if(Fls_DrvObj.sampleEdge == OSPI_SAMPLE_EDGE_NEGATIVE)
        flash_delay_setting |= BIT(8);
    if(Fls_DrvObj.sampleDelay != 0U)
        flash_delay_setting |= (uint32)(Fls_DrvObj.sampleDelay & 0xffU); //PRQA S 2985
    spi_delay_init(flash_delay_setting);

    spi_hw_init(ospi_obj);

    switch ((Fls_FlashType)ospi_obj->flash_type)
    {
#if defined(FLS_NORFLASH_DRIVER)
        case FLS_FLASH_SAFETY_NOR:
            ret = spi_nor_init(fls_ops, ospi_obj);
            if(ret != 0)
                retVal = E_NOT_OK;
            break;
#endif
#if defined(FLS_NANDFLASH_DRIVER)
        case FLS_FLASH_NAND_2K:
        case FLS_FLASH_NAND_4K:
            ret = spinand_init(fls_ops, ospi_obj);
            if(ret != 0)
                retVal = E_NOT_OK;
#if (STD_ON == FLS_SKIP_BADBLOCK)
            Fls_nandBbtinit();
#endif
            break;
#endif
        default:
            retVal = E_NOT_OK;
            break;
    }

    return retVal;

}

Std_ReturnType Fls_LldClose(void)
{
    Std_ReturnType             retVal = E_OK;
    Ospi_Object* ospi_obj = Fls_DrvObj.spiObj;
    Ospi_FlsOps* fls_ops = Fls_DrvObj.FlsOps;
    int ret;

    switch ((Fls_FlashType)ospi_obj->flash_type)
    {
#if defined(FLS_NORFLASH_DRIVER)
        case FLS_FLASH_SAFETY_NOR:
            ret = spi_nor_deinit(fls_ops);
            if(ret != 0)
                retVal = E_NOT_OK;
            break;
#endif
#if defined(FLS_NANDFLASH_DRIVER)
        case FLS_FLASH_NAND_2K:
        case FLS_FLASH_NAND_4K:
            ret = spinand_deinit(fls_ops);
            if(ret != 0)
                retVal = E_NOT_OK;
            break;
#endif
        default:
            retVal = E_NOT_OK;
            break;
    }

    spi_hw_deinit();
    FlsLldStage = FLS_S_DEFAULT;

    return retVal;
}
#endif
void Fls_copyConfig(Fls_DriverObjType *drvObj,
    const Fls_ConfigType *cfgPtr)
{
    drvObj->Fls_JobEndNotification = cfgPtr->Fls_JobEndNotification;
    drvObj->Fls_JobErrorNotification = cfgPtr->Fls_JobErrorNotification;
    drvObj->maxReadChunkSize = cfgPtr->maxReadNormalMode;
    drvObj->maxWriteChunkSize = cfgPtr->maxWriteNormalMode;
    drvObj->flashType = cfgPtr->flashType;
    drvObj->clkSpeed = (uint32)cfgPtr->clkSpeed;
    drvObj->xferlines = cfgPtr->xferlines;
    ax_memcpy(FlsSectorList, cfgPtr->sectorListPtr, FLS_SECTOR_COUNT * sizeof(Fls_SectorType));
    drvObj->sectorListPtr = &FlsSectorList;
    drvObj->sectorListNum = cfgPtr->sectorListNum;
    drvObj->flsTotalSize = FLS_TOTAL_SIZE;
#ifndef FLS_EMMCFLASH_DRIVER
    drvObj->sampleEdge =  cfgPtr->sampleEdge;
    drvObj->sampleDelay =  cfgPtr->sampleDelay;
    drvObj->chipIndex = cfgPtr->chipIndex;
#else
    drvObj->timingMode = cfgPtr->timingMode;
    drvObj->emmcDllDelay = cfgPtr->emmcDllDelay;
    drvObj->emmcDllDelayHS = cfgPtr->emmcDllDelayHS;
    drvObj->emmcDllDelayStrobe = cfgPtr->emmcDllDelayStrobe;
    drvObj->emmcLegacyInputDelay = cfgPtr->emmcLegacyInputDelay;
    drvObj->emmcSDRInputDelay = cfgPtr->emmcSDRInputDelay;
    drvObj->emmcDDRInputDelay = cfgPtr->emmcDDRInputDelay;
    /* todo emmc���ò���copy */
#endif
    drvObj->CfgPtr = cfgPtr;
    return;
}

void Fls_resetDrvObj(Fls_DriverObjType *drvObj)
{
    drvObj->Fls_JobEndNotification = NULL_PTR;
    drvObj->Fls_JobErrorNotification = NULL_PTR;
    drvObj->maxReadChunkSize = 0U;
    drvObj->maxWriteChunkSize = 0U;
    drvObj->flashType = FLS_FLASH_SAFETY_NOR;
    drvObj->clkSpeed = 0U;
    drvObj->status = MEMIF_UNINIT;
    drvObj->jobResultType = MEMIF_JOB_OK;
    drvObj->jobType = FLS_JOB_NONE;
    drvObj->flashAddr = 0U;
    drvObj->ramAddr = NULL_PTR;
    drvObj->length = 0U;
    drvObj->mode = MEMIF_MODE_SLOW;
    drvObj->jobChunkSize = 0U;
    drvObj->transferred = 0U;
    drvObj->timeOutVal = NOR_WRR_WRITE_TIMEOUT;
    drvObj->sectorListPtr = NULL_PTR;
    drvObj->sectorListNum = 0;
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
    drvObj->lockStatus = FLS_LOCKSTATUS_UNLOCKED;
#endif
#ifndef FLS_EMMCFLASH_DRIVER
    drvObj->spiObj = NULL_PTR;
    drvObj->FlsOps = NULL_PTR;
#else
    /* todo emmc˽�����ݽṹ��� */
#endif
    drvObj->CfgPtr = NULL_PTR;

    ax_memset(FlsSectorList, 0U, FLS_SECTOR_COUNT  * sizeof(Fls_SectorType));
    return;
}


#define FLS_STOP_SEC_CODE
#include "Fls_MemMap.h"
