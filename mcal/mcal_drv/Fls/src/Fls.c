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
  *  \file      Fls.c
  *
  *  \brief    This file contains Fls MCAL driver
  *
  */

 /* ========================================================================== */
 /*                             Include Files                                  */
 /* ========================================================================== */
#include "SchM_Fls.h"
#include "Fls.h"
#include "Fls_Lld.h"
#if (STD_ON == FLS_DEV_ERROR_DETECT)
#include "Det.h"
#endif
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
#include "Hwspinlock.h"
#include "ReservedMemory_cfg.h"
#endif
/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */
/**
 *  \name FLS Driver Module SW Version Info
 *
 *  Defines for FLS Driver version used for compatibility checks
 *  @{
 */
/** \brief Driver Implementation Major Version */
#define FLS_SW_MAJOR_VERSION_C            (1U)
/** \brief Driver Implementation Minor Version */
#define FLS_SW_MINOR_VERSION_C            (0U)
/** \brief Driver Implementation Patch Version */
#define FLS_SW_PATCH_VERSION_C            (15U)
/* @} */

/**
 *  \name FLS Driver Module AUTOSAR Version Info
 *
 *  Defines for FLS Driver AUTOSAR version used for compatibility checks
 *  @{
 */
/** \brief AUTOSAR Major version specification implemented by FLS Driver */
#define FLS_AR_RELEASE_MAJOR_VERSION_C    (4U)
/** \brief AUTOSAR Minor  version specification implemented by FLS Driver */
#define FLS_AR_RELEASE_MINOR_VERSION_C    (4U)
/** \brief AUTOSAR Patch version specification implemented by FLS Driver */
#define FLS_AR_RELEASE_REVISION_VERSION_C (0U)
/* @} */

/**
 *  \name FLS Driver ID Info
 *  @{
 */
/** \brief Axera Vendor ID */
#define FLS_VENDOR_ID_C                   ( 212U)
/** \brief FLS Driver Module ID */
#define FLS_MODULE_ID_C                   (92U)
/** \brief FLS Driver Instance ID */
#define FLS_INSTANCE_ID_C                 (0U)
/* @} */
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
#define FLS_RAM_LOCK_ADDR                 AX_RESV_MEM_ADDR_COMMON
#define FLS_HLOCK_TIMEOUT                 (60000U)
#define FLS_RAM_LOCK_STATUS_MASK          (0x0FU)
#define FLS_RAM_LOCK_MCAL_HOLD            BIT(0)
#define FLS_RAM_LOCK_MCAL_REQ             BIT(31)
#endif

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if source file and FLS header file are of the same vendor */
#if (FLS_VENDOR_ID_C != FLS_VENDOR_ID)
    #error "Fls.c and Fls.h have different vendor ids"
#endif

/* Check if source file and FLS header file are of the same Autosar version */
#if ((FLS_AR_RELEASE_MAJOR_VERSION_C != FLS_AR_RELEASE_MAJOR_VERSION) || \
     (FLS_AR_RELEASE_MINOR_VERSION_C != FLS_AR_RELEASE_MINOR_VERSION) || \
     (FLS_AR_RELEASE_REVISION_VERSION_C != FLS_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Fls.c and Fls.h are different"
#endif

/* Check if source file and FLS header file are of the same Software version */
#if ((FLS_SW_MAJOR_VERSION_C != FLS_SW_MAJOR_VERSION) || \
     (FLS_SW_MINOR_VERSION_C != FLS_SW_MINOR_VERSION) || \
     (FLS_SW_PATCH_VERSION_C != FLS_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Fls.c and Fls.h are different"
#endif
/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */

/* None */

/* ========================================================================== */
/*                 Internal Function Declarations                             */
/* ========================================================================== */
#define FLS_START_SEC_CODE
#include "Fls_MemMap.h"

#if (STD_ON == FLS_SINGLE_FLASH_MODE)
static boolean Fls_HigherPriority = FALSE;
static Std_ReturnType SingleFlash_Lock(void);
static void SingleFlash_UnLock(void);
#else
extern sint32 IpcZcReceiveMsgProcess(void);
#endif

#if (STD_ON == FLS_DEV_ERROR_DETECT)
/**
 * Check Flash bank ranges for a valid address
 *
 */
static Std_ReturnType checkValidAddress( Fls_AddressType SourceAddress )
{
    Std_ReturnType retVal = E_NOT_OK;
    uint32 startAddr = 0U;
    /* FLS_CoverageGap_02:Dynamic branch coverage for this check for ( SourceAddress >= startAddr ) is an additional check,
     * which will never be reached as address cannot be less than zero.
     */

#if (STD_ON == FLS_SKIP_BADBLOCK)
    uint32 i = getSectorIndex(SourceAddress);
    uint32 spareSize = (*Fls_DrvObj.sectorListPtr)[i].spareSectors * (*Fls_DrvObj.sectorListPtr)[i].sectorSize;
    if(SourceAddress <= (startAddr + Fls_DrvObj.flsTotalSize - spareSize)) //PRQA S 2986
#else
    if(SourceAddress <= (startAddr + Fls_DrvObj.flsTotalSize)) //PRQA S 2986
#endif
    {
        retVal = E_OK;
    }

    return retVal;
}
/**
 * Check Flash bank ranges for a valid sectorlist
 *
 */
static Std_ReturnType checkValidSectorList(Fls_AddressType TargetAddress, Fls_LengthType Length)
{
    Std_ReturnType retVal = E_NOT_OK;
    uint32 startAddr = 0U;
    uint32 endAddr = 0U;
    uint32 index;

    for(index = 0; index < Fls_DrvObj.sectorListNum; index++) {
        startAddr = (*(Fls_DrvObj.sectorListPtr))[index].sectorStartaddress;
        endAddr = startAddr + (*(Fls_DrvObj.sectorListPtr))[index].sectorSize * (*(Fls_DrvObj.sectorListPtr))[index].numberOfSectors - 1U;
        if ((TargetAddress >= startAddr) && ((TargetAddress + Length - 1U) <= endAddr)) {
            retVal = E_OK;
            break;
        }
    }

    return retVal;
}
#endif /*#if (STD_ON == FLS_DEV_ERROR_DETECT)*/

#define FLS_STOP_SEC_CODE
#include "Fls_MemMap.h"
/* ========================================================================== */
/*                            Global Variables                                */
/* ========================================================================== */

#define FLS_START_SEC_VAR_INIT_UNSPECIFIED
#include "Fls_MemMap.h"
/** \brief FLS driver object */
Fls_DriverObjType Fls_DrvObj =
{
    .status = MEMIF_UNINIT
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
    ,
    .lockStatus = FLS_LOCKSTATUS_UNLOCKED
#endif
};

static const Fls_ConfigType *CfgPtr = NULL_PTR;
#define FLS_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Fls_MemMap.h"

#if (STD_ON == FLS_SINGLE_FLASH_MODE)
#define FLS_START_SEC_VAR_INIT_BOOLEAN
#include "Fls_MemMap.h"
boolean Fls_InitIsRun = FALSE;
#define FLS_STOP_SEC_VAR_INIT_BOOLEAN
#include "Fls_MemMap.h"

#define FLS_START_SEC_VAR_INIT_UNSPECIFIED
#include "Fls_MemMap.h"
static volatile uint32 *Fls_SingleNandLock = (uint32 *)FLS_RAM_LOCK_ADDR;
#define FLS_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Fls_MemMap.h"
#else
#ifndef FLS_EMMCFLASH_DRIVER
#define FLS_START_SEC_VAR_INIT_8
#include "Fls_MemMap.h"
static uint8 TaskCount = 0U;
#define FLS_STOP_SEC_VAR_INIT_8
#include "Fls_MemMap.h"
#endif
#endif

#define FLS_START_SEC_VAR_INIT_BOOLEAN
#include "Fls_MemMap.h"
static boolean Fls_ResetDone = TRUE; /*PRQA S 3408 */
boolean Fls_DeInitIsRun = FALSE; /*PRQA S 3408 */
#define FLS_STOP_SEC_VAR_INIT_BOOLEAN
#include "Fls_MemMap.h"
/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */

#define FLS_START_SEC_CODE
#include "Fls_MemMap.h"

void Fls_Init(
        const Fls_ConfigType* ConfigPtr)
{
    Std_ReturnType ret;

    if (Fls_ResetDone == FALSE)
        return;

    CfgPtr = ConfigPtr;
#if (STD_ON == FLS_PRE_COMPILE_VARIANT)
    if (NULL_PTR == ConfigPtr)
    {
      CfgPtr = &FLS_INIT_CONFIG_PC;
    }
#endif  /* (STD_ON == SPI_PRE_COMPILE_VARIANT) */

#if (STD_ON == FLS_DEV_ERROR_DETECT)
    if (MEMIF_BUSY == Fls_DrvObj.status)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_INIT, FLS_E_BUSY);
    }
    else if(NULL_PTR == CfgPtr)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_INIT, FLS_E_PARAM_CONFIG);
    }
    else if ((CfgPtr->maxReadNormalMode == 0U) || (CfgPtr->maxWriteNormalMode == 0U))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_INIT, FLS_E_PARAM_CONFIG);
    }
    else if ((CfgPtr->maxReadFastMode == 0U) || (CfgPtr->maxWriteFastMode == 0U))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_INIT, FLS_E_PARAM_CONFIG);
    }
    else
#endif /* #if (STD_ON == FLS_DEV_ERROR_DETECT) */
    {
        /* Instantiate a Driver Obj to be used by module */
        Fls_resetDrvObj(&Fls_DrvObj);
        /*Copy the input config parameters to Driver Object */
        Fls_copyConfig(&Fls_DrvObj, CfgPtr);
        Fls_DrvObj.jobResultType = MEMIF_JOB_PENDING;
        /* Init the HW */
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
        HwSpinlockInit();
        if(SingleFlash_Lock() != E_OK)
        {
            //Qspi_Print("%s: SingleFlash_Lock failed!\n", __func__);
            Fls_InitIsRun = FALSE;
            return;
        }
#endif
#if defined(FLS_EMMCFLASH_DRIVER)
        ret = Fls_emmcHwUnitInit();
#else
        ret = Fls_hwUnitInit();
#endif
        if(ret == (Std_ReturnType)E_OK)
        {
            Fls_DrvObj.jobResultType = MEMIF_JOB_OK;
            Fls_DrvObj.status = MEMIF_IDLE;
        }
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
        SingleFlash_UnLock();
        Fls_InitIsRun = TRUE;
        Qspi_Print("%s: flash init finish!!!\n", __func__);
#else
#ifndef FLS_EMMCFLASH_DRIVER
        Vspiflash_initial();
#endif
#endif
    }
    return;
}

void Fls_DeInit(void)
{
    Std_ReturnType ret;

#if ( STD_ON == FLS_GET_STATUS_API)
    if(Fls_GetStatus() != MEMIF_IDLE)
    {
#if (STD_ON == FLS_DEV_ERROR_DETECT)
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_DEINIT, FLS_E_BUSY);
#endif
        Fls_DeInitIsRun = FALSE;
        return;
    }
#endif

#if (STD_ON == FLS_SINGLE_FLASH_MODE)
    if(SingleFlash_Lock() != E_OK)
    {
        //Qspi_Print("%s: SingleFlash_Lock failed!\n", __func__);
        Fls_DeInitIsRun = FALSE;
        return;
    }
#endif
#if defined(FLS_EMMCFLASH_DRIVER)
    ret = Fls_emmcHwUnitDeInit();
#else
    ret = Fls_hwUnitDeInit();
#endif
    if(ret == (Std_ReturnType)E_OK)
    {
        Fls_DrvObj.jobResultType = MEMIF_JOB_OK;
        Fls_DrvObj.status = MEMIF_IDLE;
    }

    /* Instantiate a Driver Obj to be used by module */
    Fls_resetDrvObj(&Fls_DrvObj);
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
    SingleFlash_UnLock();
    Fls_InitIsRun = FALSE;
    //HwSpinlockDeinit();
#else
    //Vspiflash_deinitial();
#endif
    Qspi_Print("%s: flash deinit finish!!!\n", __func__);
    Fls_DeInitIsRun = TRUE;
    Fls_ResetDone = FALSE;

    return;
}

void Fls_ReInit(const Fls_ConfigType* ConfigPtr)
{
    Fls_ResetDone = TRUE;
    Fls_Init(ConfigPtr);
}

Std_ReturnType Fls_Erase(
        Fls_AddressType TargetAddress, Fls_LengthType Length)
{
    Std_ReturnType      retVal = (Std_ReturnType) E_OK;

#if (STD_ON == FLS_DEV_ERROR_DETECT)
    uint32 erasesize = (*Fls_DrvObj.sectorListPtr)[getSectorIndex(TargetAddress)].sectorSize;

    if (MEMIF_UNINIT == Fls_DrvObj.status)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_ERASE, FLS_E_UNINIT);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if(MEMIF_BUSY == Fls_DrvObj.status)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_ERASE, FLS_E_BUSY);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if (E_NOT_OK == checkValidSectorList(TargetAddress, Length))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_ERASE, FLS_E_PARAM_ADDRESS);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if (E_NOT_OK == checkValidAddress(TargetAddress))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_ERASE, FLS_E_PARAM_ADDRESS);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if ((Length == 0U) || (E_NOT_OK == checkValidAddress(TargetAddress + Length)))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_ERASE, FLS_E_PARAM_LENGTH);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if (TargetAddress % erasesize != 0U)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_ERASE, FLS_E_PARAM_ADDRESS);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if (Length % erasesize != 0U)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_ERASE, FLS_E_PARAM_LENGTH);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
    else if (Fls_DrvObj.lockStatus != FLS_LOCKSTATUS_UNLOCKED)
    {
        /* If the lock status is not zero, it means that the driver is already locked */
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_ERASE, FLS_E_LOCKED);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
#endif /* #if (STD_ON == FLS_SINGLE_FLASH_MODE) */
    else
#endif /* #if (STD_ON == FLS_DEV_ERROR_DETECT) */
    {
        SchM_Enter_Fls_FLS_EXCLUSIVE_AREA_000();
        Fls_DrvObj.status = MEMIF_BUSY;
        Fls_DrvObj.jobResultType = MEMIF_JOB_PENDING;
        Fls_DrvObj.jobType = FLS_JOB_ERASE;

        Fls_DrvObj.flashAddr = TargetAddress;
        Fls_DrvObj.ramAddr = NULL_PTR;

        Fls_DrvObj.transferred = 0;
        Fls_DrvObj.length = Length;
        Fls_DrvObj.jobChunkSize = (*Fls_DrvObj.sectorListPtr)[getSectorIndex(TargetAddress)].sectorSize;
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
        Fls_DrvObj.lockStatus = FLS_LOCKSTATUS_NEEDLOCK;
#endif
        SchM_Exit_Fls_FLS_EXCLUSIVE_AREA_000();
    }

    return retVal;
}

Std_ReturnType Fls_Read(
        Fls_AddressType SourceAddress,
        uint8* TargetAddressPtr,
        Fls_LengthType Length)
{
    Std_ReturnType      retVal = (Std_ReturnType) E_OK;

#if (STD_ON == FLS_DEV_ERROR_DETECT)
    if (MEMIF_UNINIT == Fls_DrvObj.status)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_READ, FLS_E_UNINIT);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    /* FLS_CoverageGap_01:Dynamic branch coverage for this conditional else check is additional check which does not occur as there are already checks done in Fls_Init,
     * which sets the status as idle but if the API is called without initialization then there will be a DET for driver Uninit.
     */
    else if(MEMIF_BUSY == Fls_DrvObj.status)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_READ, FLS_E_BUSY);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if(NULL_PTR == TargetAddressPtr)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_READ, FLS_E_PARAM_DATA);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if (E_NOT_OK == checkValidSectorList(SourceAddress, Length))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_READ, FLS_E_PARAM_ADDRESS);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if (E_NOT_OK == checkValidAddress(SourceAddress))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_READ, FLS_E_PARAM_ADDRESS);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if ((Length == 0U) || (E_NOT_OK == checkValidAddress(SourceAddress + Length)))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_READ, FLS_E_PARAM_LENGTH);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
    else if (Fls_DrvObj.lockStatus != FLS_LOCKSTATUS_UNLOCKED)
    {
        /* If the lock status is not zero, it means that the driver is already locked */
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_ERASE, FLS_E_LOCKED);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
#endif /* #if (STD_ON == FLS_SINGLE_FLASH_MODE) */
    else
#endif /* #if (STD_ON == FLS_DEV_ERROR_DETECT) */
    {
        SchM_Enter_Fls_FLS_EXCLUSIVE_AREA_001();
        Fls_DrvObj.status = MEMIF_BUSY;
        Fls_DrvObj.jobResultType = MEMIF_JOB_PENDING;
        Fls_DrvObj.jobType = FLS_JOB_READ;

        Fls_DrvObj.flashAddr = SourceAddress;
        Fls_DrvObj.ramAddr = (uint8*) TargetAddressPtr;
        Fls_DrvObj.length = Length;
        Fls_DrvObj.transferred = 0;

        Fls_DrvObj.jobChunkSize = Fls_DrvObj.maxReadChunkSize;
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
        Fls_DrvObj.lockStatus = FLS_LOCKSTATUS_NEEDLOCK;
#endif
        SchM_Exit_Fls_FLS_EXCLUSIVE_AREA_001();
    }

    return retVal;
}

Std_ReturnType Fls_Write(
        Fls_AddressType TargetAddress,
        const uint8* SourceAddressPtr,
        Fls_LengthType Length)
{
    Std_ReturnType      retVal = (Std_ReturnType) E_OK;

#if (STD_ON == FLS_DEV_ERROR_DETECT)
    uint32 pagesize = (*CfgPtr->sectorListPtr)[getSectorIndex(TargetAddress)].sectorPageSize;

    if (MEMIF_UNINIT == Fls_DrvObj.status)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_WRITE, FLS_E_UNINIT);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    /* FLS_CoverageGap_01:Dynamic branch coverage for this conditional else check is additional check which does not occur as there are already checks done in Fls_Init,
     * which sets the status as idle but if the API is called without initialization then there will be a DET for driver Uninit.
     */
    else if(MEMIF_BUSY == Fls_DrvObj.status)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_WRITE, FLS_E_BUSY);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if(NULL_PTR == SourceAddressPtr)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_WRITE, FLS_E_PARAM_DATA);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if (E_NOT_OK == checkValidSectorList(TargetAddress, Length))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_ERASE, FLS_E_PARAM_ADDRESS);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if (((TargetAddress % pagesize) != 0U) || (E_NOT_OK == checkValidAddress(TargetAddress)))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_WRITE, FLS_E_PARAM_ADDRESS);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if (((Length == 0U) || ((((TargetAddress + Length) % pagesize) != 0U)
    || (E_NOT_OK == checkValidAddress(TargetAddress + Length)))))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_WRITE, FLS_E_PARAM_LENGTH);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
    else if (Fls_DrvObj.lockStatus != FLS_LOCKSTATUS_UNLOCKED)
    {
        /* If the lock status is not zero, it means that the driver is already locked */
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_ERASE, FLS_E_LOCKED);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
#endif /* #if (STD_ON == FLS_SINGLE_FLASH_MODE) */
    else
#endif /* #if (STD_ON == FLS_DEV_ERROR_DETECT) */
    {
        SchM_Enter_Fls_FLS_EXCLUSIVE_AREA_002();
        Fls_DrvObj.jobResultType = MEMIF_JOB_PENDING;
        Fls_DrvObj.status = MEMIF_BUSY;
        Fls_DrvObj.jobType = FLS_JOB_WRITE;

        Fls_DrvObj.flashAddr = TargetAddress;
        Fls_DrvObj.ramAddr = (uint8*)SourceAddressPtr; //PRQA S 0311
        Fls_DrvObj.length = Length;
        Fls_DrvObj.transferred = 0;

        Fls_DrvObj.jobChunkSize = Fls_DrvObj.maxWriteChunkSize;
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
        Fls_DrvObj.lockStatus = FLS_LOCKSTATUS_NEEDLOCK;
#endif
        SchM_Exit_Fls_FLS_EXCLUSIVE_AREA_002();
    }
    return retVal;

}

#if (STD_ON == FLS_COMPARE_API)
Std_ReturnType Fls_Compare(
        Fls_AddressType SourceAddress,
        const uint8* TargetAddressPtr,
        Fls_LengthType Length)
{
    Std_ReturnType      retVal = (Std_ReturnType) E_OK;

#if (STD_ON == FLS_DEV_ERROR_DETECT)
    if (MEMIF_UNINIT == Fls_DrvObj.status)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_COMPARE, FLS_E_UNINIT);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    /* FLS_CoverageGap_01:Dynamic branch coverage for this conditional else check is additional check which does not occur as there are already checks done in Fls_Init,
     * which sets the status as idle but if the API is called without initialization then there will be a DET for driver Uninit.
     */
    else if(MEMIF_BUSY == Fls_DrvObj.status)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_COMPARE, FLS_E_BUSY);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if(NULL_PTR == TargetAddressPtr)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_COMPARE, FLS_E_PARAM_DATA);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if (E_NOT_OK == checkValidSectorList(SourceAddress, Length))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_ERASE, FLS_E_PARAM_ADDRESS);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if (E_NOT_OK == checkValidAddress(SourceAddress))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_COMPARE, FLS_E_PARAM_ADDRESS);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if ((Length == 0U) || (E_NOT_OK == checkValidAddress(SourceAddress + Length)))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_COMPARE, FLS_E_PARAM_LENGTH);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
    else if (Fls_DrvObj.lockStatus != FLS_LOCKSTATUS_UNLOCKED)
    {
        /* If the lock status is not zero, it means that the driver is already locked */
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_ERASE, FLS_E_LOCKED);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
#endif /* #if (STD_ON == FLS_SINGLE_FLASH_MODE) */
    else
#endif /* #if (STD_ON == FLS_DEV_ERROR_DETECT) */
    {
        SchM_Enter_Fls_FLS_EXCLUSIVE_AREA_003();
        Fls_DrvObj.status = MEMIF_BUSY;
        Fls_DrvObj.jobResultType = MEMIF_JOB_PENDING;
        Fls_DrvObj.jobType = FLS_JOB_COMPARE;

        Fls_DrvObj.flashAddr = SourceAddress;
        // for nor
        Fls_DrvObj.ramAddr = (uint8*)TargetAddressPtr; //PRQA S 0311
        // for nand
        Fls_DrvObj.cmpRamAddr = (uint8*)TargetAddressPtr;//PRQA S 0311
        Fls_DrvObj.length = Length;
        Fls_DrvObj.transferred = 0;

        Fls_DrvObj.jobChunkSize = Fls_DrvObj.maxReadChunkSize;
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
        Fls_DrvObj.lockStatus = FLS_LOCKSTATUS_NEEDLOCK;
#endif
        SchM_Exit_Fls_FLS_EXCLUSIVE_AREA_003();
    }
    return retVal;
}
#endif


#if (STD_ON == FLS_BLANK_CHECK_API)
Std_ReturnType Fls_BlankCheck(
        Fls_AddressType TargetAddress, Fls_LengthType Length)
{
    Std_ReturnType      retVal = (Std_ReturnType) E_OK;

#if (STD_ON == FLS_DEV_ERROR_DETECT)
    if (MEMIF_UNINIT == Fls_DrvObj.status)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_BLANK_CHECK, FLS_E_UNINIT);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    /* FLS_CoverageGap_01:Dynamic branch coverage for this conditional else check is additional check which does not occur as there are already checks done in Fls_Init,
     * which sets the status as idle but if the API is called without initialization then there will be a DET for driver Uninit.
     */
    else if(MEMIF_BUSY == Fls_DrvObj.status)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_BLANK_CHECK, FLS_E_BUSY);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if (E_NOT_OK == checkValidSectorList(TargetAddress, Length))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_ERASE, FLS_E_PARAM_ADDRESS);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if (E_NOT_OK == checkValidAddress(TargetAddress))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_BLANK_CHECK, FLS_E_PARAM_ADDRESS);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
    else if ((Length == 0U) || (E_NOT_OK == checkValidAddress(TargetAddress + Length)))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_BLANK_CHECK, FLS_E_PARAM_LENGTH);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
    else if (Fls_DrvObj.lockStatus != FLS_LOCKSTATUS_UNLOCKED)
    {
        /* If the lock status is not zero, it means that the driver is already locked */
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_ERASE, FLS_E_LOCKED);
        retVal = (Std_ReturnType) E_NOT_OK;
    }
#endif /* #if (STD_ON == FLS_SINGLE_FLASH_MODE) */
    else
#endif /* #if (STD_ON == FLS_DEV_ERROR_DETECT) */
    {
        SchM_Enter_Fls_FLS_EXCLUSIVE_AREA_004();
        Fls_DrvObj.status = MEMIF_BUSY;
        Fls_DrvObj.jobResultType = MEMIF_JOB_PENDING;
        Fls_DrvObj.jobType = FLS_JOB_BLANKCHECK;

        Fls_DrvObj.flashAddr = TargetAddress;
        Fls_DrvObj.ramAddr = NULL_PTR;
        Fls_DrvObj.length = Length;
        Fls_DrvObj.transferred = 0;

        Fls_DrvObj.jobChunkSize = Fls_DrvObj.maxReadChunkSize;
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
        Fls_DrvObj.lockStatus = FLS_LOCKSTATUS_NEEDLOCK;
#endif
        SchM_Exit_Fls_FLS_EXCLUSIVE_AREA_004();
    }
    return retVal;
}
#endif



#if ( STD_ON == FLS_GET_STATUS_API)
MemIf_StatusType Fls_GetStatus( void )
{
    return Fls_DrvObj.status;
}
#endif


#if ( STD_ON == FLS_GET_JOB_RESULT_API)
MemIf_JobResultType Fls_GetJobResult( void )
{
    MemIf_JobResultType jobResult = MEMIF_JOB_FAILED;
#if (STD_ON == FLS_DEV_ERROR_DETECT)
    if (MEMIF_UNINIT == Fls_DrvObj.status)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_GET_JOB_RESULT, FLS_E_UNINIT);
    }
    else
#endif /* #if (STD_ON == FLS_DEV_ERROR_DETECT) */
    {
        jobResult = Fls_DrvObj.jobResultType;
    }
    return jobResult;
}
#endif


#if (STD_ON == FLS_VERSION_INFO_API)
void Fls_GetVersionInfo(
        Std_VersionInfoType* VersioninfoPtr)
{
#if (STD_ON == FLS_DEV_ERROR_DETECT)
    if (NULL_PTR == VersioninfoPtr)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_GET_VERSION_INFO, FLS_E_PARAM_POINTER);
        return ;
    }
    else
#endif  /* #if (STD_ON == FLS_DEV_ERROR_DETECT) */
    {
        VersioninfoPtr->vendorID         = FLS_VENDOR_ID;
        VersioninfoPtr->moduleID         = FLS_MODULE_ID;
        VersioninfoPtr->sw_major_version = (uint8) FLS_SW_MAJOR_VERSION;
        VersioninfoPtr->sw_minor_version = (uint8) FLS_SW_MINOR_VERSION;
        VersioninfoPtr->sw_patch_version = (uint8) FLS_SW_PATCH_VERSION;
    }
}
#endif  /* #if (STD_ON == FLS_VERSION_INFO_API) */


/* FLS_CoverageGap_03:Dynamic branch coverage for this check for default case is an additional check. */
void Fls_MainFunction(void)
{
#if (STD_ON == FLS_TIMEOUT_SUPERVISION_ENABLED)
    TickType startCount = 0U,tempCount = 0U, elapsedCount = 0U;
    StatusType status;
#endif
    if (Fls_ResetDone == FALSE)
        return;

#if (STD_ON == FLS_SINGLE_FLASH_MODE)
    if (Fls_DrvObj.lockStatus == FLS_LOCKSTATUS_NEEDLOCK) {
        if (SingleFlash_Lock() != E_OK) {
            //Qspi_Print("<Lock status: %d\n", Fls_DrvObj.lockStatus);
            return;
        }
        Fls_DrvObj.lockStatus = FLS_LOCKSTATUS_LOCKED;
    }
#else
#ifndef FLS_EMMCFLASH_DRIVER
    if (TaskCount%16U == 0U)
    {
        Vspiflash_MainFunction();
    }
    TaskCount++;
#endif
#endif
#if (STD_ON == FLS_DEV_ERROR_DETECT)
    if (MEMIF_UNINIT == Fls_DrvObj.status)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_MAIN_FUNCTION, FLS_E_UNINIT);
    }
    else
#endif  /* #if (STD_ON == FLS_DEV_ERROR_DETECT) */
    {
        if ( Fls_DrvObj.jobResultType == MEMIF_JOB_PENDING)
        {
            switch (Fls_DrvObj.jobType)
            {
                case FLS_JOB_COMPARE:
                    processJobs(FLS_JOB_COMPARE);
                    break;
                case FLS_JOB_ERASE:
                #if (STD_ON == FLS_TIMEOUT_SUPERVISION_ENABLED)
                    status = GetCounterValue(FLS_OS_COUNTER_ID, &startCount);
                #endif
                    processJobs(FLS_JOB_ERASE);
                #if (STD_ON == FLS_TIMEOUT_SUPERVISION_ENABLED)
                      if (E_OK == status)
                      {
                            tempCount = startCount;
                            status = GetElapsedValue(FLS_OS_COUNTER_ID, &tempCount, &elapsedCount);
                            if ((E_OK == status) && (elapsedCount > (1000000U * FLS_MAX_ERASE_TIME)))
                            {
                                Det_ReportRuntimeError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_ERASE, FLS_E_TIMEOUT);
                                if( Fls_DrvObj.Fls_JobErrorNotification != NULL_PTR )
                                {
                                    Fls_DrvObj.Fls_JobErrorNotification();
                                }
                                else{
                                    /* Do Nothing */
                                }
                            }
                            else{
                                /* Do Nothing */
                            }
                        }
                        else{
                            /* Do Nothing */
                        }
                #endif
                    break;
                case FLS_JOB_READ:
                    processJobs(FLS_JOB_READ);
                    break;
                case FLS_JOB_WRITE:
                #if (STD_ON == FLS_TIMEOUT_SUPERVISION_ENABLED)
                    status = GetCounterValue(FLS_OS_COUNTER_ID, &startCount);
                #endif
                    processJobs(FLS_JOB_WRITE);
                #if (STD_ON == FLS_TIMEOUT_SUPERVISION_ENABLED)
                    if (E_OK == status)
                    {
                        /* Below API can change start time, so use temp variable */
                        tempCount = startCount;
                        status = GetElapsedValue(FLS_OS_COUNTER_ID, &tempCount, &elapsedCount);

                        if ((E_OK == status) && (elapsedCount > (1000000U * (Fls_DrvObj.maxWriteChunkSize/(*Fls_DrvObj.sectorListPtr)[0].sectorPageSize) * FLS_MAX_WRITE_TIME)))
                        {
                          Det_ReportRuntimeError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_WRITE, FLS_E_TIMEOUT);
                              if( Fls_DrvObj.Fls_JobErrorNotification != NULL_PTR )
                              {
                                  Fls_DrvObj.Fls_JobErrorNotification();
                              }
                              else{
                                  /* Do Nothing */
                              }
                          }
                          else{
                                /* Do Nothing */
                          }
                    }
                    else{
                      /* Do Nothing */
                    }
                #endif
                    break;
                case FLS_JOB_BLANKCHECK:
                    processJobs(FLS_JOB_BLANKCHECK);
                    break;
                case FLS_JOB_NONE:
                    break;
/* FLS_CoverageGap_03:Dynamic branch coverage for this check for default case is an additional check. */
                default:
                    ; /* Do nothing - should not happen in Fully Trusted Environment;
                    'default' clause added to fulfil MISRA Rule 15.3 */
                    break;
            } /* switch */
        }   /* if */
        else if ( Fls_DrvObj.jobResultType == MEMIF_JOB_CANCELED)
        {
          if( Fls_DrvObj.Fls_JobErrorNotification != NULL_PTR )
            {
              Fls_DrvObj.Fls_JobErrorNotification();
            }
        }
#if 0
        else
        {
          if(Fls_DrvObj.Fls_JobEndNotification != NULL_PTR)
          {
           /* If not pending job, then return end notification */
           Fls_DrvObj.Fls_JobEndNotification();
          }
        }
#endif
    }
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
    if (Fls_GetStatus() == MEMIF_IDLE && Fls_DrvObj.lockStatus == FLS_LOCKSTATUS_LOCKED)
    {
        SingleFlash_UnLock();
        Fls_DrvObj.lockStatus = FLS_LOCKSTATUS_UNLOCKED;
    }
#endif
}

void Fls_SetMode(MemIf_ModeType Mode)
{
#if (STD_ON == FLS_DEV_ERROR_DETECT)
    if (MEMIF_BUSY == Fls_DrvObj.status)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_SET_MODE, FLS_E_BUSY);
    }
    else if(NULL_PTR == CfgPtr)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_SET_MODE, FLS_E_PARAM_CONFIG);
    }
    else if ((CfgPtr->maxReadNormalMode == 0U) || (CfgPtr->maxWriteNormalMode == 0U))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_SET_MODE, FLS_E_PARAM_CONFIG);
    }
    else if ((CfgPtr->maxReadFastMode == 0U) || (CfgPtr->maxWriteFastMode == 0U))
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_SET_MODE, FLS_E_PARAM_CONFIG);
    }
    else
#endif /* #if (STD_ON == FLS_DEV_ERROR_DETECT) */
    {
        switch (Mode)
        {
            case MEMIF_MODE_FAST:
                Fls_DrvObj.maxReadChunkSize = CfgPtr->maxReadFastMode;
                Fls_DrvObj.maxWriteChunkSize = CfgPtr->maxWriteFastMode;
                break;

            case MEMIF_MODE_SLOW:
                Fls_DrvObj.maxReadChunkSize  = CfgPtr->maxReadNormalMode;
                Fls_DrvObj.maxWriteChunkSize = CfgPtr->maxWriteNormalMode;
                break;

            default:
                ; /* Do nothing - should not happen in Fully Trusted Environment;
                   'default' clause added to fulfil MISRA Rule 15.3 */
                break;
        }
    }
}

Fls_LengthType Fls_GetBlockSize(Fls_AddressType BlockAddress)
{
    return (*Fls_DrvObj.sectorListPtr)[getSectorIndex(BlockAddress)].sectorSize;
}

#if (STD_ON == FLS_CANCEL_API)
void Fls_Cancel(void)
{
#if (STD_ON == FLS_DEV_ERROR_DETECT)
    if (MEMIF_UNINIT == Fls_DrvObj.status)
    {
        (void) Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_CANCEL, FLS_E_UNINIT);
    }
#endif /* #if (STD_ON == FLS_DEV_ERROR_DETECT) */

    /* Reset internal job processing variables (like address, length and data pointer) */
    SchM_Enter_Fls_FLS_EXCLUSIVE_AREA_005();
    Fls_DrvObj.flashAddr = 0U;
    Fls_DrvObj.ramAddr = NULL_PTR;
    Fls_DrvObj.length = 0U;
    Fls_DrvObj.transferred = 0;
    Fls_DrvObj.status = MEMIF_IDLE;
    Fls_DrvObj.jobType = FLS_JOB_NONE;

    if (Fls_DrvObj.jobResultType == MEMIF_JOB_PENDING)
    {
        Fls_DrvObj.jobResultType = MEMIF_JOB_CANCELED;
    }
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
    if (Fls_DrvObj.lockStatus != FLS_LOCKSTATUS_UNLOCKED)
    {
        if (Fls_DrvObj.lockStatus == FLS_LOCKSTATUS_LOCKED)
            SingleFlash_UnLock();
        Fls_DrvObj.lockStatus = FLS_LOCKSTATUS_UNLOCKED;
    }
#endif
    SchM_Exit_Fls_FLS_EXCLUSIVE_AREA_005();
    if( Fls_DrvObj.Fls_JobErrorNotification != NULL_PTR )
    {
        Fls_DrvObj.Fls_JobErrorNotification();
    }
}
#endif

#if (STD_ON == FLS_SINGLE_FLASH_MODE)
static Std_ReturnType SingleFlash_Lock(void)
{
    int LockId = -1;
    uint32 idx = FLS_HLOCK_ID;
    HWLOCK_TYPE ret;

    //Qspi_Print("SingleFlash_Lock!!!\n");
    ret = HwspinlockLockTimeout(idx, FLS_HLOCK_TIMEOUT, &LockId);
    if (ret != HWLOCK_SUCCESS) {
        Qspi_Print("%s: HwspinlockLockTimeout failed!!!\n", __func__);
        return E_NOT_OK;
    }

    if ((*Fls_SingleNandLock & FLS_RAM_LOCK_STATUS_MASK) == 0U) {
        *Fls_SingleNandLock |= FLS_RAM_LOCK_MCAL_HOLD;
        HwspinlockUnlock(idx);
        //Qspi_Print("SingleFlash_Lock finish!!!\n");
        return E_OK;
    }
    if (Fls_HigherPriority) {
        if ((*Fls_SingleNandLock & FLS_RAM_LOCK_MCAL_REQ) == 0U) {
            *Fls_SingleNandLock |= FLS_RAM_LOCK_MCAL_REQ;
        }
    }
   HwspinlockUnlock(idx);
   return E_NOT_OK;//Fls_SingleNandLock has been locked by other core, return E_NOT_OK
}

static void SingleFlash_UnLock(void)
{
    int LockId = -1;
    uint32 idx = FLS_HLOCK_ID;
    HWLOCK_TYPE ret;

    //Qspi_Print("SingleFlash_UnLock!!!\n");
    ret = HwspinlockLockTimeout(idx, FLS_HLOCK_TIMEOUT, &LockId);
    if (ret != HWLOCK_SUCCESS) {
        Qspi_Print("%s: SingleFlash_Lock failed!!!\n", __func__);
        return ;
    }
    if (Fls_HigherPriority) {
        if ((*Fls_SingleNandLock & FLS_RAM_LOCK_MCAL_REQ) == FLS_RAM_LOCK_MCAL_REQ) {
            *Fls_SingleNandLock &= ~FLS_RAM_LOCK_MCAL_REQ;
        }
    }
   if ((*Fls_SingleNandLock & FLS_RAM_LOCK_STATUS_MASK) == FLS_RAM_LOCK_MCAL_HOLD) {
        *Fls_SingleNandLock &= ~FLS_RAM_LOCK_STATUS_MASK;
   }
   HwspinlockUnlock(idx);
}

void Fls_raiseLockPriority(boolean Enable)
{
    Fls_HigherPriority = Enable;
}
#endif
#define FLS_STOP_SEC_CODE
#include "Fls_MemMap.h"
