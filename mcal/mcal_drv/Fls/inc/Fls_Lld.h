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
 *  \file     Fls_Lld.h
 *
 *  \brief    This file contains the common declarations and macros used across
 *            all the FLS MCAL driver files.
 *
 */

#ifndef FLS_LLD_H_
#define FLS_LLD_H_

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */
#include "Fls.h"
#include "Spi_Mem.h"

#ifdef __cplusplus
extern "C"
{
#endif


/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */

#define BOARD_XSPI_BAUDRATE_DIV    (6U)

#define BOARD_XSPI_BAUDRATE_DIV_133M    (4U)
#define BOARD_XSPI_BAUDRATE_DIV_200M    (6U)

/* The retVal definitions */
#define E_COMPARE_MISMATCH      (2U)
#define E_BLANKCHECK_MISMATCH   (3U)

/* FLS Stage of Erase. */
#define FLS_S_DEFAULT           (0U)
#define FLS_S_DELAY_0_STAGE     (1U)
#define FLS_S_PRELOAD_STAGE     (2U)
#define FLS_S_INVALID_ADDRESS   (3U)
#define FLS_S_DELAY_1_STAGE     (4U)
#define FLS_S_CMD_STAGE         (5U)
#define FLS_S_DELAY_2_STAGE     (6U)

/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */

#define FLS_SAFETY_NOR_TYPE           0
#define FLS_SAFETY_NAND_2K_TYPE       1
#define FLS_SAFETY_NAND_4K_TYPE       2
#define FLS_SAFETY_NAND_2KMP_TYPE     3
#define FLS_SAFETY_NAND_4KMP_TYPE     4
#define FLS_NOR_TYPE                  8
#define FLS_NAND_2K_TYPE              9
#define FLS_NAND_4K_TYPE              10
#define FLS_NAND_2KMP_TYPE            11
#define FLS_NAND_4KMP_TYPE            12
#define FLS_HYPER_TYPE                15


/**< ENUM for job type names */
typedef enum {
    FLS_JOB_NONE,
    FLS_JOB_COMPARE,
    FLS_JOB_ERASE,
    FLS_JOB_READ,
    FLS_JOB_WRITE,
    FLS_JOB_BLANKCHECK
} Fls_JobType;


/**
 * \breif FLS Driver Object, global information used by module.
 */
typedef struct {
    Fls_JobEndNotifyType            Fls_JobEndNotification;
    /**<    Mapped to the job end notification routine provided by some upper layer
     *      module, typically the Fee module. */
    Fls_JobErrorNotifyType          Fls_JobErrorNotification;
    /**<    Mapped to the job error notification routine provided by some upper layer
     *      module, typically the Fee module. */
    uint32                          maxReadChunkSize;
    /**<    The maximum number of bytes to read or compare in one cycle of the
     *      flash driver's job processing function in normal mode. */
    uint32                          maxWriteChunkSize;
    /**<    The maximum number of bytes to write in one cycle of the
     *      flash driver's job processing function in normal mode. */
    Fls_SectorType            (*sectorListPtr)[];
    /**<     The maximum number of bytes to write in one cycle of the flash driver's job
     *       processing function in normal mode.
     *       Using Fls Info Structure instead of this for now. */
    uint32                          sectorListNum;
    /**<    number of configured logical sectors */
    Fls_FlashType                   flashType;
    /**<    Flash type, support nor/nand/hyper in main or safety domain */
    uint64                          clkSpeed;
    /**<    OSPI/EMMC Clock Speed */
    Fls_xferLines                  xferlines;
    /**<    Select the OSPI read/write transaction Lines */
    MemIf_StatusType                status;
    /**< Current Module Status update variable */
    MemIf_JobResultType             jobResultType;
    /**< Current Job Result update variable */
    Fls_JobType                     jobType;
    /**< Current running job type */
    Fls_AddressType                 flashAddr;
    /**< Flash Address for the current job */
    uint8 *                         ramAddr;
    /**< Ram Address pointer for the current job */
    uint8 *                         cmpRamAddr;
    /**< Ram Address pointer for the current job */
    Fls_LengthType                  length;
    /**< Data transfer length for the current job */
    MemIf_ModeType                  mode;
    /**< Module mode setup for current job - SLOW for now */
    uint32                          jobChunkSize;
    /**< Length of Data to be transfer in current call cycle */
    Fls_LengthType                  transferred;
    /**<    Select the OSPI read/write transaction Lines */
    uint32                          timeOutVal; //async op timeout check
    /**<    timeout value used in AsyncWaitReady function*/
    uint32                          prevFlashaddr;
    /**<    Flash Previous Address. For checking blankcheck right after OSPI erase*/
    uint32                          flsTotalSize;
    /**<    Total size of the flash memory */
    Fls_LockStatusType              lockStatus;
    /**<    Lock status for the driver, used in SingleNand mode */
#ifndef FLS_EMMCFLASH_DRIVER
    OSPI_DriveEdge                  sampleEdge;
    /**<    Receive Data (rxd) Sampling Edge. */
    uint8                           sampleDelay;
    /**<    Receive Data (rxd) Sample Delay. */
    OSPI_FlashChip                  chipIndex;
    /**<     Select flash chip. */
    Ospi_FlsOps*                    FlsOps;
    /**< some ops that will used in norflash Driver */
    Ospi_Object*                     spiObj;
    /**< Handle for the SPI object that will used in OSPI Driver */
#else
    EMMC_TimingMode                 timingMode;
    /**<    Select EMMC timing mode. */
    uint8                           emmcDllDelay;
    /**<    EMMC DLL delay line setting. */
    uint8                           emmcDllDelayHS;
    /**<    EMMC DLL delay line setting for HS mode. */
    uint8                           emmcDllDelayStrobe;
    /**<    EMMC DLL delay line setting for strobe mode. */
    uint8                           emmcLegacyInputDelay;
    /**<    EMMC legacy mode input delay setting. */
    uint8                           emmcSDRInputDelay;
    /**<    EMMC SDR mode input delay setting. */
    uint8                           emmcDDRInputDelay;
    /**<    EMMC DDR mode input delay setting. */
    /* todo.. add emmc param structs */
#endif
    const Fls_ConfigType             *CfgPtr;

} Fls_DriverObjType;

/**< ENUM for Internal State type names used for Nor_xspiAsyncWaitReady*/
typedef enum {
    FLS_INTERNAL_JOB_WAIT=0,
    FLS_INTERNAL_JOB_FAIL,
    FLS_INTERNAL_JOB_DONE
} Fls_InternalStateType;

#define FLS_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Fls_MemMap.h"

extern Fls_DriverObjType Fls_DrvObj;

#define FLS_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Fls_MemMap.h"

/* ========================================================================== */
/*                           Typedefs                                         */
/* ========================================================================== */


/* ========================================================================== */
/*                          Function Declarations                             */
/* ========================================================================== */
#define FLS_START_SEC_CODE
#include "Fls_MemMap.h"

extern uint32 getSectorIndex(Fls_AddressType TargetAddress);
#ifndef FLS_EMMCFLASH_DRIVER
extern Std_ReturnType Fls_hwUnitInit(void);
extern Std_ReturnType Fls_hwUnitDeInit(void);
extern Std_ReturnType Fls_LldOpen(void);
extern Std_ReturnType Fls_LldClose(void);
#else
extern Std_ReturnType Fls_emmcHwUnitInit(void);
extern Std_ReturnType Fls_emmcHwUnitDeInit(void);
#endif
extern void processJobs(Fls_JobType job);
extern void Fls_resetDrvObj(Fls_DriverObjType *drvObj);
extern void Fls_copyConfig(Fls_DriverObjType *drvObj, const Fls_ConfigType *cfgPtr);

boolean Fls_VerifyData_priv(const uint8 *expData,
                const uint8 *rxData,
                uint32 length);

#if (STD_OFF == FLS_SINGLE_FLASH_MODE)
#ifndef FLS_EMMCFLASH_DRIVER
extern void Vspiflash_initial(void);
extern void Vspiflash_MainFunction(void);
#endif
#endif

#define FLS_STOP_SEC_CODE
#include "Fls_MemMap.h"

/*========================================================================= */
/*                       Static Function Definitions                          */
/* ========================================================================== */

/* None */

/* ========================================================================== */
/*                            Global Variables                                */
/* ========================================================================== */

/* None */

#ifdef __cplusplus
}
#endif

#endif  /* #ifndef FLS_LLD_H_ */
