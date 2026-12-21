/**
*   @file    Fls_Cfg.h
*   @implements Fls_Cfg.h_Artifact
*
*   @version 1.0.0
*
*   @brief   AUTOSAR Fls configuration header.
*   @details This file is the Autosar FLS driver configuration header. This
*            file is automatically generated, do not modify manually.
*
*   @addtogroup FLS_CFG
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : FLS
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/


#ifndef FLS_CFG_H_
#define FLS_CFG_H_

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */
#include "Std_Types.h"
[!IF "as:modconf('Fls')[1]/FlsGeneral/FlsDevErrorDetect = 'true'"!]#include "Det.h"[!ENDIF!]


#ifdef __cplusplus
extern "C" {
#endif

[!NOCODE!][!//
[!INCLUDE "Fls.m"!]
[!ENDNOCODE!][!//

[!IF "as:modconf('Fls')[1]/FlsGeneral/FlsDevErrorDetect = 'true'"!]
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define FLS_VENDOR_ID_CFG                       212
#define FLS_MODULE_ID_CFG                       92
#define FLS_AR_RELEASE_MAJOR_VERSION_CFG        4
#define FLS_AR_RELEASE_MINOR_VERSION_CFG        4
#define FLS_AR_RELEASE_REVISION_VERSION_CFG     0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if source file and FLS header file are of the same vendor */
#if (FLS_VENDOR_ID_CFG != DET_VENDOR_ID)
    #error "Fls_Cfg.h and Det.h have different vendor ids"
#endif

/* Check if source file and FLS header file are of the same Autosar version */
#if ((FLS_AR_RELEASE_MAJOR_VERSION_CFG != DET_AR_RELEASE_MAJOR_VERSION) || \
     (FLS_AR_RELEASE_MINOR_VERSION_CFG != DET_AR_RELEASE_MINOR_VERSION) || \
     (FLS_AR_RELEASE_REVISION_VERSION_CFG != DET_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Fls_Cfg.h and Det.h are different"
#endif

[!ENDIF!]
/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */
/**
*  \brief FLS Build Variant.
*   Build variants.(i.e Pre Compile,Post Build or Link time)
*/
[!IF "as:modconf('Fls')[1]/IMPLEMENTATION_CONFIG_VARIANT = 'VariantPreCompile'"!]
#define FLS_POST_BUILD_VARIANT	(STD_OFF)
#define FLS_PRE_COMPILE_VARIANT (STD_ON)
[!ELSEIF "as:modconf('Fls')[1]/IMPLEMENTATION_CONFIG_VARIANT = 'VariantPostBuild'"!]
#define FLS_POST_BUILD_VARIANT	(STD_ON)
#define FLS_PRE_COMPILE_VARIANT (STD_OFF)
[!ENDIF!]

/**
 *  \brief Pre Compile config macro name.
 */
[!IF "as:modconf('Fls')[1]/IMPLEMENTATION_CONFIG_VARIANT = 'VariantPreCompile'"!]
[!LOOP "as:modconf('Fls')[1]/FlsConfigSet"!]
#define FLS_INIT_CONFIG_PC       [!"@name"!]
[!ENDLOOP!]
[!ENDIF!]

[!NOCODE!][!//
    [!SELECT "node:ref(FlsConfigSet/QspiClkSrcRef)"!][!//
    [!VAR "CoreFrequency" = "McuClockReferencePointFrequency"!][!//
    [!ENDSELECT!]
[!ENDNOCODE!][!//
#define QSPI_CLK_SEL_HZ       ((uint32)([!"num:i($CoreFrequency)"!]))

/** \brief Flash Memory start address, defines lower boundary for read/writ/erase/compare jobs */
#define FLS_BASE_ADDRESS             ([!"as:modconf('Fls')[1]/FlsGeneral/FlsBaseAddress"!]U)

/** \brief Enable/disable FLS Blank Check API */
#define FLS_BLANK_CHECK_API          ([!IF "as:modconf('Fls')[1]/FlsGeneral/FlsBlankCheckApi = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/** \brief Enable/disable FLS compare API */
#define FLS_COMPARE_API              ([!IF "as:modconf('Fls')[1]/FlsGeneral/FlsCompareApi = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/** \brief Enable/disable FLS cancel API */
#define FLS_CANCEL_API              ([!IF "as:modconf('Fls')[1]/FlsGeneral/FlsCancelApi = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/** \brief Enable/disable FlsTimeoutSupervisionEnabled */
#define FLS_TIMEOUT_SUPERVISION_ENABLED             ([!IF "as:modconf('Fls')[1]/FlsGeneral/FlsTimeoutSupervisionEnabled = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/** \brief Enable/disable FLS dev detect error */
#define FLS_DEV_ERROR_DETECT         ([!IF "as:modconf('Fls')[1]/FlsGeneral/FlsDevErrorDetect = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/** \brief Index of driver, used by FEE */
#define FLS_DRIVER_INDEX             ([!"as:modconf('Fls')[1]/FlsGeneral/FlsDriverIndex"!]U)

/** \brief Enable/disable FLS  Fls_GetJobResult function API */
#define FLS_GET_JOB_RESULT_API        ([!IF "as:modconf('Fls')[1]/FlsGeneral/FlsGetJobResultApi = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/** \brief Enable/disable FLS  Fls_GetStatus function API */
#define FLS_GET_STATUS_API            ([!IF "as:modconf('Fls')[1]/FlsGeneral/FlsGetStatusApi = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/** \brief Enable/disable FLS  Fls_SetMode function API */
#define FLS_SET_MODE_API            ([!IF "as:modconf('Fls')[1]/FlsGeneral/FlsSetModeApi = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/** \brief Total amount of flash memory in bytes */
#define FLS_TOTAL_SIZE                ([!"as:modconf('Fls')[1]/FlsGeneral/FlsTotalSize"!]U)

/** \brief Use DMA to transfer data. */
#define FLS_QSPI_DMA_USED             ([!IF "as:modconf('Fls')[1]/FlsGeneral/FlsUseDma = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/** \brief Enable/disable FLS get version info API */
#define FLS_VERSION_INFO_API           ([!IF "as:modconf('Fls')[1]/FlsGeneral/FlsVersionInfoApi = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/** \brief Enable/disable FLS asynchronous write operations */
#define FLS_WRITE_ASYNC                   ([!IF "as:modconf('Fls')[1]/FlsGeneral/FlsWriteAsync = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/** \brief Enable/disable FLS asynchronous erase operations */
#define FLS_ERASE_ASYNC                   ([!IF "as:modconf('Fls')[1]/FlsGeneral/FlsEraseAsync = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/** \brief Max Erase time in millisec*/
#define FLS_MAX_ERASE_TIME                ([!"as:modconf('Fls')[1]/FlsPublishedInformation/FlsEraseTime"!]UL)

/** \brief Max Write time in millisec*/
#define FLS_MAX_WRITE_TIME                ([!"as:modconf('Fls')[1]/FlsPublishedInformation/FlsWriteTime"!]UL)
[!IF "as:modconf('Fls')[1]/FlsConfigSet/FlsTypeSelect != 'FLS_FLASH_EMMC'"!]
/** \brief Enable/disable FLS skip bad block */
#define FLS_SKIP_BADBLOCK                 ([!IF "as:modconf('Fls')[1]/FlsConfigSet/FlsSkipBadBlock = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])
[!ELSE!]
/** \brief Enable/disable FLS skip bad block */
#define FLS_SKIP_BADBLOCK                 (STD_OFF)
[!ENDIF!]
/** \brief Enable/disable FLS singleflash mode */
#define FLS_SINGLE_FLASH_MODE              ([!IF "as:modconf('Fls')[1]/FlsConfigSet/FlsSingleFlashMode = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

[!IF "as:modconf('Fls')[1]/FlsConfigSet/FlsTypeSelect != 'FLS_FLASH_EMMC'"!]
[!NOCODE!][!//
    [!//*Check configuration of qspi cs */
    [!CALL "FLS_CHECK_GPIO_CS_VALID"!][!//
[!ENDNOCODE!][!//
[!ENDIF!]
/** \brief Index of gpio group */
#define FLS_CS_GPIO_GROUP                 ([!"as:modconf('Fls')[1]/FlsConfigSet/FlsCsGpioGroup"!]U)

/** \brief Gpio offset */
#define FLS_CS_GPIO_OFFSET                ([!"as:modconf('Fls')[1]/FlsConfigSet/FlsCsGpioOffset"!]U)

/** \brief Enable/disable FLS read data strobe */
#define FLS_RXDS_ENABLE                   ([!IF "as:modconf('Fls')[1]/FlsConfigSet/FlsRxDsEnable = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/** \brief Enable/disable FLS read data strobe revert */
#define FLS_RXDS_REVERT_ENABLE            ([!IF "as:modconf('Fls')[1]/FlsConfigSet/FlsRxDsRevertEnable = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/** \brief Enable/disable FLS read data strobe sample delay */
#define FLS_RXDS_SAMPLE_DELAY             ([!"as:modconf('Fls')[1]/FlsConfigSet/FlsRxDsSampleDelay"!]U)

/** \brief Enable/disable FLS nor, nand or emmc flash driver */
[!IF "as:modconf('Fls')[1]/FlsConfigSet/FlsTypeSelect = 'FLS_FLASH_SAFETY_NOR' or as:modconf('Fls')[1]/FlsConfigSet/FlsTypeSelect = 'FLS_FLASH_NOR'"!]
#define FLS_NORFLASH_DRIVER
[!ELSEIF "as:modconf('Fls')[1]/FlsConfigSet/FlsTypeSelect = 'FLS_FLASH_EMMC'"!]
#define FLS_EMMCFLASH_DRIVER
[!ELSE!]
#define FLS_NANDFLASH_DRIVER
[!ENDIF!]
/** \brief FLS sector count  */
#define FLS_SECTOR_COUNT                  ([!"num:i(count(as:modconf('Fls')[1]/FlsConfigSet/FlsSectorList/FlsSector/*))"!]U)

/** \brief Enable/disable FLS custom block erase command select (STD_ON: enable custom, STD_OFF: use default, only support norflash) */
#define FLS_CUSTOM_BLOCK_ERASE_EN         ([!IF "as:modconf('Fls')[1]/FlsConfigSet/FlsCustomBlockEraseEnable = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/** \brief Custom block erase command code (valid only when FLS_CUSTOM_BLOCK_ERASE_EN = STD_ON) */
#define FLS_CUSTOM_BLOCK_ERASE_CMD        ([!"as:modconf('Fls')[1]/FlsConfigSet/FlsCustomBlockEraseCmd"!]U)

/** \brief Custom block erase size in bytes (valid only when FLS_CUSTOM_BLOCK_ERASE_EN = STD_ON) */
#define FLS_CUSTOM_BLOCK_ERASE_SIZE       ([!"as:modconf('Fls')[1]/FlsConfigSet/FlsCustomBlockEraseSize"!]U)
[!IF "as:modconf('Fls')[1]/FlsConfigSet/FlsTypeSelect != 'FLS_FLASH_EMMC'"!]
[!NOCODE!][!//
    [!//*Check configuration of qspi cs */
    [!CALL "FLS_CHECK_FLASH_TYPE_VALID"!][!//
[!ENDNOCODE!][!//

[!NOCODE!][!//
    [!//*Check configuration of flash chip info */
    [!CALL "FLS_CHECK_CHIP_INFO_VALID"!][!//
[!ENDNOCODE!][!//

[!NOCODE!][!//
    [!//*Check configuration of ref freq & qspi freq */
    [!CALL "FLS_CHECK_FLASH_REF_FREQ_VALID"!][!//
[!ENDNOCODE!][!//

[!NOCODE!][!//
    [!//*Check configuration of sparesectors */
    [!CALL "FLS_CHECK_SKIP_BAD_BLOCK_VALID"!][!//
[!ENDNOCODE!][!//
[!ENDIF!]

/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */
[!LOOP "as:modconf('Fls')[1]/FlsConfigSet"!]
/** \brief FLS Configuration struct declaration */
extern const struct Fls_ConfigType_s [!"@name"!];
[!ENDLOOP!]

/* ========================================================================== */
/*                          Function Declarations                             */
/* ========================================================================== */

/* None */

#ifdef __cplusplus
}
#endif

#endif  /* #ifndef FLS_CFG_H_ */

/* @} */
