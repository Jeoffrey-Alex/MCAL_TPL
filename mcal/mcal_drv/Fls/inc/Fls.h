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
 *  \file     Fls.h
 *
 *  \brief    This file contains interface header for Fls MCAL driver
 *
 */

/**
 *  \defgroup MCAL_FLS_API FLS Driver API
 *
 *  The flash driver provides services for reading, writing and erasing
 *  flash memory.<br>
 *  The Flash Driver implements a standardized interface specified in the
 *  AUTOSAR_SWS_FlashDriver document.<br>
 *
 *  Only the following combinations of modes are supported:
 *      - Direct Access Mode, Double Transfer Rate
 *      - Direct Access Mode, Single Transfer Rate
 *      - Indirect Access Mode, Double Tranfer Rate
 *      - Indirect Access Mode, Single Transfer Rate
 *      - Direct Access Mode, Poll Mode
 *      - Indirect Access Mode, Poll Mode
 *      - Indirect Access Mode, Interrupt Mode
 *      - Direct Access Mode, XIP mode
 *
 *  Following combinations of modes are not supported:
 *      - Direct Access Mode with Interrupt Mode, Cancel API
 *
 *  @sa MCAL_FLS_CFG
 *  @{
 */

/*
 * Below are the global requirements which are met by this FLS
 * driver which can't be mapped to a particular source ID
 */

 #ifndef FLS_H_
 #define FLS_H_

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */
#include "Std_Types.h"
#include "Fls_Cfg.h"
#include "MemIf_Types.h"

#ifdef __cplusplus
extern "C"
{
#endif


/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */

/**
 *  \name FLS Driver ISR category level
 *
 *  Defines for FLS Driver ISR ISR category level
 *  @{
 */
/** \brief void ISR type */
#define FLS_ISR_VOID                    (0x00U)
/** \brief Category 1 ISR type */
#define FLS_ISR_CAT1                    (0x01U)
/** \brief Category 2 ISR type */
#define FLS_ISR_CAT2                    (0x02U)
/* @} */

/**
 *  \name FLS Driver Module SW Version Info
 *
 *  Defines for FLS Driver version used for compatibility checks
 *  @{
 */
/** \brief Driver Implementation Major Version */
#define FLS_SW_MAJOR_VERSION            (1U)
/** \brief Driver Implementation Minor Version */
#define FLS_SW_MINOR_VERSION            (0U)
/** \brief Driver Implementation Patch Version */
#define FLS_SW_PATCH_VERSION            (15U)
/* @} */

/**
 *  \name FLS Driver Module AUTOSAR Version Info
 *
 *  Defines for FLS Driver AUTOSAR version used for compatibility checks
 *  @{
 */
/** \brief AUTOSAR Major version specification implemented by FLS Driver */
#define FLS_AR_RELEASE_MAJOR_VERSION    (4U)
/** \brief AUTOSAR Minor  version specification implemented by FLS Driver */
#define FLS_AR_RELEASE_MINOR_VERSION    (4U)
/** \brief AUTOSAR Patch version specification implemented by FLS Driver */
#define FLS_AR_RELEASE_REVISION_VERSION (0U)
/* @} */

/**
 *  \name FLS Driver ID Info
 *  @{
 */
/** \brief Axera Vendor ID */
#define FLS_VENDOR_ID                   ( 212U)
/** \brief FLS Driver Module ID */
#define FLS_MODULE_ID                   (92U)
/** \brief FLS Driver Instance ID */
#define FLS_INSTANCE_ID                 (0U)
/* @} */


/** \brief Type of address type */
typedef uint32 Fls_AddressType;
typedef uint32 Fls_LengthType;
#if (STD_ON == FLS_SKIP_BADBLOCK)
/** \brief Type of bad block tables, store block no. The range is 0 ~ 0xfffe. 0xffff is invaid. */
typedef uint16 Fls_MapTableType;
#define FLS_MAPTABLE_INVALID  ((Fls_MapTableType)-1)
#endif


/**
 *  \name FLS Error Codes
 *
 *  Error codes returned by FLS functions
 *  @{
 */
#ifndef FLS_E_PARAM_CONFIG
/** \brief API service called with wrong parameter */
#define FLS_E_PARAM_CONFIG                      ((uint8) 0x01U)
#endif
#ifndef FLS_E_PARAM_ADDRESS
/** \brief API service called with wrong parameter */
#define FLS_E_PARAM_ADDRESS                     ((uint8) 0x02U)
#endif
#ifndef FLS_E_PARAM_LENGTH
/** \brief API service called with wrong parameter */
#define FLS_E_PARAM_LENGTH                      ((uint8) 0x03U)
#endif
#ifndef FLS_E_PARAM_DATA
/** \brief API service called with wrong parameter */
#define FLS_E_PARAM_DATA                        ((uint8) 0x04U)
#endif
#ifndef FLS_E_UNINIT
/** \brief API service used without module initiali-zation */
#define FLS_E_UNINIT                            ((uint8) 0x05U)
#endif
#ifndef FLS_E_BUSY
/** \brief APIs called when module is busy */
#define FLS_E_BUSY                              ((uint8) 0x06U)
#endif
#ifndef FLS_E_PARAM_POINTER
/** \brief APIs called with a Null Pointer */
#define FLS_E_PARAM_POINTER                     ((uint8) 0x0AU)
#endif
#ifndef FLS_E_LOCKED
/** \brief APIs called when the driver is locked */
#define FLS_E_LOCKED                            ((uint8) 0x0BU)
#endif
#ifndef FLS_E_VERIFY_ERASE_FAILED
/** \brief APIs service Erase Verification (BlankCheck) failed */
#define FLS_E_VERIFY_ERASE_FAILED               ((uint8) 0x07U)
#endif
#ifndef FLS_E_VERIFY_WRITE_FAILED
/** \brief APIs serice Write Verification (Compare) failed */
#define FLS_E_VERIFY_WRITE_FAILED               ((uint8) 0x08U)
#endif
#ifndef FLS_E_TIMEOUT
/** \brief APIs Timeout Exceeded*/
#define FLS_E_TIMEOUT                           ((uint8) 0x09U)
#endif


/*TRANSIENT FAULTS WITH HW*/
#ifndef FLS_E_ERASE_FAILED
/** \brief Flash Erase Failed in HW*/
#define FLS_E_ERASE_FAILED                      ((uint8) 0x01U)
#endif
#ifndef FLS_E_WRITE_FAILED
/** \brief Flash Write Failed in HW*/
#define FLS_E_WRITE_FAILED                      ((uint8) 0x02U)
#endif
#ifndef FLS_E_READ_FAILED
/** \brief Flash Read Failed in HW */
#define FLS_E_READ_FAILED                       ((uint8) 0x03U)
#endif
#ifndef FLS_E_COMPARE_FAILED
/** \brief Flash Compare Failediin HW */
#define FLS_E_COMPARE_FAILED                    ((uint8) 0x04U)
#endif
#ifndef FLS_E_UNEXPECTED_FLASH_ID
/** \brief Expected HW ID not matched */
#define FLS_E_UNEXPECTED_FLASH_ID               ((uint8) 0x05U)
#endif


/**
 *  \name FLS Service Ids
 *
 *  The Service Id is one of the argument to Det_ReportError function and
 *  is used to identify the source of the error
 *  @{
 */
/** \brief FLS_Init() API Service ID */
#define FLS_SID_INIT                            ((uint8) 0x00U)
/** \brief FLS_Erase() API Service ID */
#define FLS_SID_ERASE                           ((uint8) 0x01U)
/** \brief FLS_Write() API Service ID */
#define FLS_SID_WRITE                           ((uint8) 0x02U)
/** \brief FLS_Cancel() API Service ID */
#define FLS_SID_CANCEL                          ((uint8) 0x03U)
/** \brief FLS_GetStatus() API Service ID */
#define FLS_SID_GET_STATUS                      ((uint8) 0x04U)
/** \brief Fls_GetJobResult() API Service ID */
#define FLS_SID_GET_JOB_RESULT                  ((uint8) 0x05U)
/** \brief FLS_Read() API Service ID */
#define FLS_SID_READ                            ((uint8) 0x07U)
/** \brief FLS_Compare() API Service ID */
#define FLS_SID_COMPARE                         ((uint8) 0x08U)
/** \brief FLS_SetMode() API Service ID */
#define FLS_SID_SET_MODE                        ((uint8) 0x09U)
/** \brief Fls_GetVersionInfo() API Service ID */
#define FLS_SID_GET_VERSION_INFO                ((uint8) 0x10U)
/** \brief FLS_BlankCheck() API Service ID */
#define FLS_SID_BLANK_CHECK                     ((uint8) 0x0AU)
/** \brief FLS_MainFunction() API Service ID */
#define FLS_SID_MAIN_FUNCTION                   ((uint8) 0x06U)
/** \brief FLS_DeInit() API Service ID */
#define FLS_SID_DEINIT                          ((uint8) 0x0BU)

/* @} */

/**
 *  \addtogroup MCAL_FLS_CFG FLS Configuration
 *  @{
 */

/** \brief Typedef for job end notification function pointer */
/* Requirements : SWS_FLS_00192 */
typedef void (*Fls_JobEndNotifyType)(void);

/** \brief Typedef for job error notification function pointer */
/* Requirements : SWS_FLS_00193 */
typedef void (*Fls_JobErrorNotifyType)(void);

/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */

/**
 *  \addtogroup MCAL_FLS_CFG FLS Configuration
 *  @{
 */

/**
 *  \brief FLS Module Flashable Sectors and pages
 */
typedef struct
{
        Fls_LengthType        numberOfSectors;
        /**< Number of total Sectors in the Flash Device */
        Fls_LengthType        sectorPageSize;
        /**< Page size of the Flash Device */
        Fls_LengthType        sectorSize;
        /**< Size of each sector in the Flash Device */
        Fls_AddressType       sectorStartaddress;
        /**< Start address of first sector of the Flash Device */
#if (STD_ON == FLS_SKIP_BADBLOCK)
        Fls_LengthType        spareSectors;
        /**< For bad block replacement,
         * so the flash driver will use a total number of sectors as the sum of spare sectors (spareSectors) and normal sectors (numberOfSectors) */
        Fls_MapTableType      (*blocksMapTable)[];
        /**< Store good block index in current sectorlist. */
#endif
} Fls_SectorType;

typedef enum
{
    FLS_LOCKSTATUS_UNLOCKED = 0U,
    FLS_LOCKSTATUS_NEEDLOCK,
    FLS_LOCKSTATUS_LOCKED,
} Fls_LockStatusType;

typedef enum
{
    FLS_FLASH_SAFETY_NOR = 0U,
    FLS_FLASH_SAFETY_NAND_2K,
    FLS_FLASH_SAFETY_NAND_4K,
    FLS_FLASH_SAFETY_NAND_2KMP,
    FLS_FLASH_SAFETY_NAND_4KMP,
    FLS_FLASH_NOR = 8U,
    FLS_FLASH_NAND_2K,
    FLS_FLASH_NAND_4K,
    FLS_FLASH_NAND_2KMP,
    FLS_FLASH_NAND_4KMP,
    FLS_FLASH_EMMC = 14U,
    FLS_FLASH_HYPER = 15U
} Fls_FlashType;
typedef enum
{
    OSPI_SAMPLE_EDGE_POSITIVE = 0U,
    /**< positive edge is used */
    OSPI_SAMPLE_EDGE_NEGATIVE,
    /**< negative edge is used */
} OSPI_DriveEdge;
/**
 *  \brief  Number of lines used for OSPI/EMMC read/write transaction
 */
typedef enum
{
    FLS_XFER_LINES_SINGLE = 0U,
    /**< Single line is used */
    FLS_XFER_LINES_DUAL,
    /**< Two lines are used */
    FLS_XFER_LINES_QUAD,
    /**< Four lines are used */
    FLS_XFER_LINES_OCTAL
    /**< Eight lines are used */
} Fls_xferLines;
/**
 *  \brief  Flash chip select
 */
typedef enum
{
    W25Q128_NORFLASH_CHIP = 0U,
    /**< w25q128 norflash is used */
    GD25F64F_NORFLASH_CHIP,
    /**< gd25f64f norflash is used */
    GD25LQ64_NORFLASH_CHIP,
    /**< gd25lq64 norflash is used */
    EN25QH32_NORFLASH_CHIP,
    /**< en25qh32 norflash is used */
    W25Q64JV_NORFLASH_CHIP,
    /**< w25q64jv norflash is used */

    W35N01JW_NANDRFLASH_CHIP = 100U,
    /**< w35n01jw nandflash is used */
    W35N04JW_NANDRFLASH_CHIP,
    /**< w35n04jw nandflash is used */
    W25N02KW_NANDRFLASH_CHIP,
    /**< w25n02jw nandflash is used */
    GD5F4G_NANDRFLASH_CHIP,
    /**< gd5f4g nandflash is used */
    GD5F2GQ5RE_NANDRFLASH_CHIP,
    /**< gd5f2gq5re nandflash is used */
    DS35M4GB_NANDRFLASH_CHIP,
    /**< DS35M4GB nandflash is used */
     F35UQB004G_NANDRFLASH_CHIP,
    /**< F35UQB004G nandflash is used */
} OSPI_FlashChip;
/**
 *  \brief  Main flash clock source
 */
typedef enum
{
    CLK_FLASH_OSPI_SEL_PLL_24M = 0U,
    /**< Default clock source */
    CLK_FLASH_OSPI_SEL_PLL_400M,
    /**< PLL 400M clock source */
    CLK_FLASH_OSPI_SEL_PLL_600M,
    /**< PLL 600M clock source */
    CLK_FLASH_OSPI_SEL_PLL_800M,
    /**< PLL 800M clock source */
} OSPI_MainFlashClkSrc;

typedef enum
{
    MMC_TIMING_LEGACY = 0U,
    MMC_TIMING_MMC_HS,
    MMC_TIMING_MMC_DDR52,
    MMC_TIMING_MMC_HS200,
    MMC_TIMING_MMC_HS400,
    MMC_TIMING_MMC_HS400ES
} EMMC_TimingMode;

/**
 *  \brief FLS Module Configuration Structure
 */
typedef struct Fls_ConfigType_s
{
        Fls_JobEndNotifyType            Fls_JobEndNotification;
        /**<    Mapped to the job end notification routine provided by some upper layer
         *      module, typically the Fee module. */
        Fls_JobErrorNotifyType          Fls_JobErrorNotification;
        /**<    Mapped to the job error notification routine provided by some upper layer
         *      module, typically the Fee module. */
        uint32                          maxReadNormalMode;
        /**<    The maximum number of bytes to read or compare in one cycle of the
         *      flash driver's job processing function in normal mode. */
        uint32                          maxWriteNormalMode;
        /**<    The maximum number of bytes to write in one cycle of the
         *      flash driver's job processing function in normal mode. */
        uint32                          maxReadFastMode;
        /**<    The maximum number of bytes to read or compare in one cycle of the
         *      flash driver's job processing function in normal mode. */
        uint32                          maxWriteFastMode;
        /**<    The maximum number of bytes to write in one cycle of the
         *      flash driver's job processing function in normal mode. */
        const Fls_SectorType                  (*sectorListPtr)[];
        /**<     The maximum number of bytes to write in one cycle of the flash driver's job
         *       processing function in normal mode.
         *       Using Fls Info Structure instead of this for now. */
        uint32                          sectorListNum;
        /**<    Number of sector items */
        Fls_FlashType                   flashType;
        /**<    Flash type, support nor/nand/hyper in main or safety domain */
        uint64                          clkSpeed;
        /**<    OSPI/EMMC Clock Speed */
        Fls_xferLines                   xferlines;
        /**<    Select the OSPI/EMMC read/write transaction Lines. */
#ifndef FLS_EMMCFLASH_DRIVER
        OSPI_DriveEdge                  sampleEdge;
        /**<    Receive Data (rxd) Sampling Edge. */
        uint8                           sampleDelay;
        /**<    Receive Data (rxd) Sample Delay. */
        OSPI_FlashChip                  chipIndex;
        /**<     Select flash chip. */
        OSPI_MainFlashClkSrc            flashClkSrc;
        /**<    Select flash clock source. */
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
#endif
} Fls_ConfigType;

/* @} */

/* ========================================================================== */
/*                          Function Declarations                             */
/* ========================================================================== */
#define FLS_START_SEC_CODE
#include "Fls_MemMap.h"

/**
 *  \brief Initializes the Flash Driver.
 *
 *  \verbatim
 *  Service name        : Fls_Init
 *  Syntax              : void Fls_Init( const Fls_ConfigType* ConfigPtr )
 *  Mode                : Supervisor Mode (Privileged Mode)
 *  Service ID[hex]     : 0x00
 *  Sync/Async          : Synchronous
 *  Reentrancy          : Non Reentrant
 *  Parameters (in)     : ConfigPtr - Pointer to flash driver configuration set
 *  Parameters (inout)  : None
 *  Parameters (out)    : None
 *  Return value        : None
 *  Description         : Initializes the Flash Driver
 *  \endverbatim
 */
void Fls_Init(const Fls_ConfigType* ConfigPtr);

/**
 *  \brief Erases flash sector(s).
 *
 *  \verbatim
 *  Service name        : Fls_Erase
 *  Syntax              : Std_ReturnType Fls_Erase(Fls_AddressType TargetAddress
 *                        ,Fls_LengthType Length)
 *  Mode                : Supervisor Mode (Privileged Mode)
 *  Service ID[hex]     : 0x01
 *  Sync/Async          : Asynchronous
 *  Reentrancy          : Non Reentrant
 *  Parameters (in)     : TargetAddress - Target address in flash memory.
 *                        This address offset will be added to the flash memory
 *                        base address.
 *                        Length - Number of bytes to erase
 *  Parameters (inout)  : None
 *  Parameters (out)    : None
 *  Return value        : Std_ReturnType -
 *                        E_OK: erase command has been accepted
 *                        E_NOT_OK: erase command has not been accepted
 *  Description         : Erases flash sector(s).
 *  \endverbatim
 */
Std_ReturnType Fls_Erase(Fls_AddressType TargetAddress, Fls_LengthType Length);

/**
 *  \brief  Writes one or more complete flash pages.
 *
 *  \verbatim
 *  Service name        : Fls_Write
 *  Syntax              : Std_ReturnType Fls_Write(Fls_AddressType TargetAddress
 *                        ,const uint8* SourceAddressPtr,
 *                        Fls_LengthType Length)
 *  Mode                : Supervisor Mode (Privileged Mode)
 *  Service ID[hex]     : 0x02
 *  Sync/Async          : Asynchronous
 *  Reentrancy          : Non Reentrant
 *  Parameters (in)     : TargetAddress - Target address in flash memory.
 *                        This address offset will be added to the flash memory
 *                        base address.
 *                        SourceAddressPtr - Pointer to source data buffer
 *                        Length - Number of bytes to erase
 *  Parameters (inout)  : None
 *  Parameters (out)    : None
 *  Return value        : Std_ReturnType -
 *                        E_OK: write command has been accepted
 *                        E_NOT_OK: write command has not been accepted
 *  Description         : Writes one or more complete flash pages.
 *  \endverbatim
 */
Std_ReturnType Fls_Write(Fls_AddressType TargetAddress,
    const uint8 *SourceAddressPtr, Fls_LengthType Length);

/**
 *  \brief Reads from flash memory..
 *
 *  \verbatim
 *  Service name        : Fls_Read
 *  Syntax              : Std_ReturnType Fls_Read((Fls_AddressType SourceAddress
 *                        ,const uint8* TargetAddressPtr,
 *                        Fls_LengthType Length)
 *  Mode                : Supervisor Mode (Privileged Mode)
 *  Service ID[hex]     : 0x07
 *  Sync/Async          : Asynchronous
 *  Reentrancy          : Non Reentrant
 *  Parameters (in)     : SourceAddress - source address in flash memory.
 *                        This address offset will be added to the flash memory
 *                        base address.
 *                        TargetAddressPtr - Pointer to source data buffer
 *                        Length - Number of bytes to erase
 *  Parameters (inout)  : None
 *  Parameters (out)    : None
 *  Return value        : Std_ReturnType -
 *                        E_OK: read command has been accepted
 *                        E_NOT_OK: read command has not been accepted
 *  Description         : Reads from flash memory.
 *  \endverbatim
 */
Std_ReturnType Fls_Read(Fls_AddressType SourceAddress,
                    uint8 *TargetAddressPtr,
                    Fls_LengthType Length);

/**
 *  \brief Compares the contents of an area of flash memory with
 *  that of an application data buffer.
 *
 *  \verbatim
 *  Service name        : Fls_Compare
 *  Syntax              : Std_ReturnType Fls_Compare
 *                        (Fls_AddressType SourceAddress,
 *                        const uint8* TargetAddressPtr,
 *                        Fls_LengthType Length)
 *  Mode                : User Mode (Non-Privileged Mode)
 *  Service ID[hex]     : 0x08
 *  Sync/Async          : Asynchronous
 *  Reentrancy          : Non Reentrant
 *  Parameters (in)     : SourceAddress - Target address in flash memory.
 *                        This address offset will be added to the flash memory
 *                        base address.
 *                        TargetAddressPtr - Pointer to source data buffer
 *                        Length - Number of bytes to erase
 *  Parameters (inout)  : None
 *  Parameters (out)    : None
 *  Return value        : Std_ReturnType -
 *                        E_OK: compare command has been accepted
 *                        E_NOT_OK: compare command has not been accepted
 *  Description         : Compares the contents of an area of flash memory
 *                        with that of an application data buffer.
 *  \endverbatim
 */
#if (STD_ON == FLS_COMPARE_API)
Std_ReturnType Fls_Compare(Fls_AddressType SourceAddress, const uint8 *TargetAddressPtr, Fls_LengthType Length);
#endif

/**
 *  \brief The function Fls_BlankCheck shall verify,
 *         whether a given memory area has been
 *         erased but not (yet) programmed.
 *
 *  \verbatim
 *  Service name        : Fls_BlankCheck
 *  Syntax              : Std_ReturnType Fls_Compare
 *                        (Fls_AddressType TargetAddress,,
 *                        Fls_LengthType Length)
 *  Mode                : User Mode (Non-Privileged Mode)
 *  Service ID[hex]     : 0x0a
 *  Sync/Async          : Asynchronous
 *  Reentrancy          : Non Reentrant
 *  Parameters (in)     : TargetAddress - Target address in flash memory.
 *                        This address offset will be added to the flash memory
 *                        base address.
 *                        SourceAddressPtr - Pointer to source data buffer
 *                        Length - Number of bytes to erase
 *  Parameters (inout)  : None
 *  Parameters (out)    : None
 *  Return value        : Std_ReturnType -
 *                        E_OK: BlankCheck command has been accepted
 *                        E_NOT_OK: BlankCheck command has not been accepted
 *  Description         : The function Fls_BlankCheck shall verify,
 *                        whether a given memory area has been
 *                        erased but not (yet) programmed.
 *  \endverbatim
 */
#if (STD_ON == FLS_BLANK_CHECK_API)
Std_ReturnType Fls_BlankCheck(Fls_AddressType TargetAddress, Fls_LengthType Length);
#endif

/**
 *  \brief Returns the driver state.
 *
 *  \verbatim
 *  Service name        : Fls_GetStatus
 *  Syntax              : MemIf_StatusType Fls_GetStatus( void )
 *  Mode                : User Mode (Non-Privileged Mode)
 *  Service ID[hex]     : 0x04
 *  Sync/Async          : Synchronous
 *  Reentrancy          : Reentrant
 *  Parameters (in)     : None
 *  Parameters (inout)  : None
 *  Parameters (out)    : None
 *  Return value        : MemIf_StatusType
 *  Description         : Returns the driver state.
 *  \endverbatim
 */
#if (STD_ON == FLS_GET_STATUS_API)
MemIf_StatusType Fls_GetStatus( void );
#endif

/**
 *  \brief This service returns the version information of this module.
 *
 *  \verbatim
 *  Service name        : Fls_GetVersionInfo
 *  Syntax              : void Fls_GetVersionInfo( Std_VersionInfoType*
 *                                                                 VersioninfoPtr )
 *  Mode                : User Mode (Non-Privileged Mode)
 *  Service ID[hex]     : 0x10
 *  Sync/Async          : Synchronous
 *  Reentrancy          : Reentrant
 *  Parameters (in)     : None
 *  Parameters (inout)  : VersioninfoPtr - Pointer to where to store the version
 *                        information of this module
 *  Parameters (out)    : None
 *  Return value        : None
 *  Description         : This service returns the version information of this
 *                        module
 *  \endverbatim
 */
#if (STD_ON == FLS_VERSION_INFO_API)
void Fls_GetVersionInfo(Std_VersionInfoType *VersioninfoPtr);
#endif

/**
 *  \brief Returns the result of the last job.
 *
 *  \verbatim
 *  Service name        : Fls_GetJobResult
 *  Syntax              : MemIf_JobResultType Fls_GetJobResult(void)
 *  Mode                : User Mode (Non-Privileged Mode)
 *  Service ID[hex]     : 0x05
 *  Sync/Async          : Synchronous
 *  Reentrancy          : Reentrant
 *  Parameters (in)     : None
 *  Parameters (inout)  : None
 *  Parameters (out)    : None
 *  Return value        : MemIf_JobResultType
 *  Description         : Returns the result of the last job.
 *  \endverbatim
 */
#if (STD_ON == FLS_GET_JOB_RESULT_API)
MemIf_JobResultType Fls_GetJobResult( void );
#endif

/**
 *  \brief Performs the processing of jobs.
 *
 *  \verbatim
 *  Service name        : Fls_MainFunction
 *  Syntax              : void Fls_MainFunction(void)
 *  Mode                : Supervisor Mode (Privileged Mode)
 *  Service ID[hex]     : 0x06
 *  Description         : Performs the processing of jobs.
 *  \endverbatim
 */
void Fls_MainFunction(void);

/**
 * @brief           Sets the FLS module's operation mode to the given Mode.
 * @details         Every given mode determines maximum bytes for read-write
 *                  operations. Every mode has a set of pre-configured values.
 *
 * @param[in]        Mode        MEMIF_MODE_FAST or MEMIF_MODE_SLOW.
 *
 * @api
 *
 * @pre            The module has to be initialized and not busy.
 * @post           @p Fls_SetMode changes internal variables @p Fls_u32MaxRead and
 *                 @p Fls_u32MaxWrite.
 *
 * @implements       Fls_SetMode_Activity
 *
 */
#if ( STD_ON == FLS_SET_MODE_API )
void Fls_SetMode(MemIf_ModeType Mode);
#endif

Fls_LengthType Fls_GetBlockSize(Fls_AddressType BlockAddress);

/**
 *  \brief Cancels an ongoing job.
 *
 *  \verbatim
 *  Service name        : Fls_Cancel
 *  Syntax              : void Fls_Cancel(void)
 *  Mode                : User Mode (Non-Privileged Mode)
 *  Service ID[hex]     : 0x03
 *  Sync/Async          : Synchronous
 *  Reentrancy          : Non Reentrant
 *  Parameters (in)     : None
 *  Parameters (inout)  : None
 *  Parameters (out)    : None
 *  Return value        : None
 *  Description         : Cancels an ongoing job.
 *  \endverbatim
 */
void Fls_Cancel(void);

/**
 *  \brief De-Initializes the Flash Driver.
 *
 *  \verbatim
 *  Service name        : Fls_DeInit
 *  Syntax              : void Fls_DeInit(void)
 *  Mode                : Supervisor Mode (Privileged Mode)
 *  Service ID[hex]     : 0x0B
 *  Sync/Async          : Synchronous
 *  Reentrancy          : Non Reentrant
 *  Parameters (in)     : None
 *  Parameters (inout)  : None
 *  Parameters (out)    : None
 *  Return value        : None
 *  Description         : De-Initializes the Flash Driver
 *  \endverbatim
 */
void Fls_DeInit(void);

/**
 *  \brief Re-Initializes the Flash Driver.
 *
 *  \verbatim
 *  Service name        : Fls_ReInit
 *  Syntax              : void Fls_ReInit(void)
 *  Mode                : Supervisor Mode (Privileged Mode)
 *  Service ID[hex]     : 0x0D
 *  Sync/Async          : Synchronous
 *  Reentrancy          : Non Reentrant
 *  Parameters (in)     : ConfigPtr - Pointer to flash driver configuration set
 *  Parameters (inout)  : None
 *  Parameters (out)    : None
 *  Return value        : None
 *  Description         : Re-Initializes the Flash Driver
 *  \endverbatim
 */
void Fls_ReInit(const Fls_ConfigType* ConfigPtr);

/**
 *  \brief  The function Fls_raiseLockPriority shall control the locking priority.
 *
 *  \verbatim
 *  Service name        : Fls_raiseLockPriority
 *  Syntax              : void Fls_raiseLockPriority(boolean Enable)
 *  Mode                : Supervisor Mode (Privileged Mode)
 *  Service ID[hex]     : 0x0C
 *  Sync/Async          : Synchronous
 *  Reentrancy          : Non Reentrant
 *  Parameters (in)     : Enable - Flag to enable (TRUE) or disable (FALSE)
 *  Parameters (inout)  : None
 *  Parameters (out)    : None
 *  Return value        : None
 *  Description         : The function Fls_raiseLockPriority controls the lock priority.
 *  \endverbatim
 */
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
extern boolean Fls_InitIsRun;
extern boolean Fls_DeInitIsRun;
void Fls_raiseLockPriority(boolean Enable);
#endif

uint32 getSectorIndex(Fls_AddressType TargetAddress);

#define FLS_STOP_SEC_CODE
#include "Fls_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif  /* #ifndef FLS_H_ */

/* @} */
