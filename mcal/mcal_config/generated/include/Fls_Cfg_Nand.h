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



#ifdef __cplusplus
extern "C" {
#endif



/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */
/**
*  \brief FLS Build Variant.
*   Build variants.(i.e Pre Compile,Post Build or Link time)
*/

#define FLS_POST_BUILD_VARIANT	(STD_ON)
#define FLS_PRE_COMPILE_VARIANT (STD_OFF)


/**
 *  \brief Pre Compile config macro name.
 */


#define QSPI_CLK_SEL_HZ       ((uint32)(400000000))

/** \brief Flash Memory start address, defines lower boundary for read/writ/erase/compare jobs */
#define FLS_BASE_ADDRESS             (0U)

/** \brief Enable/disable FLS Blank Check API */
#define FLS_BLANK_CHECK_API          (STD_OFF)

/** \brief Enable/disable FLS compare API */
#define FLS_COMPARE_API              (STD_OFF)

/** \brief Enable/disable FLS cancel API */
#define FLS_CANCEL_API              (STD_ON)

/** \brief Enable/disable FlsTimeoutSupervisionEnabled */
#define FLS_TIMEOUT_SUPERVISION_ENABLED             (STD_OFF)

/** \brief Enable/disable FLS dev detect error */
#define FLS_DEV_ERROR_DETECT         (STD_OFF)

/** \brief Index of driver, used by FEE */
#define FLS_DRIVER_INDEX             (0U)

/** \brief Enable/disable FLS  Fls_GetJobResult function API */
#define FLS_GET_JOB_RESULT_API        (STD_ON)

/** \brief Enable/disable FLS  Fls_GetStatus function API */
#define FLS_GET_STATUS_API            (STD_ON)

/** \brief Enable/disable FLS  Fls_SetMode function API */
#define FLS_SET_MODE_API            (STD_ON)

/** \brief Total amount of flash memory in bytes */
#define FLS_TOTAL_SIZE                (536870912U)

/** \brief Use DMA to transfer data. */
#define FLS_QSPI_DMA_USED             (STD_OFF)

/** \brief Enable/disable FLS get version info API */
#define FLS_VERSION_INFO_API           (STD_ON)

/** \brief Enable/disable FLS asynchronous write operations */
#define FLS_WRITE_ASYNC                   (STD_ON)

/** \brief Enable/disable FLS asynchronous erase operations */
#define FLS_ERASE_ASYNC                   (STD_ON)

/** \brief Max Erase time in millisec*/
#define FLS_MAX_ERASE_TIME                (0.0UL)

/** \brief Max Write time in millisec*/
#define FLS_MAX_WRITE_TIME                (0.0UL)

/** \brief Enable/disable FLS skip bad block */
#define FLS_SKIP_BADBLOCK                 (STD_ON)

/** \brief Enable/disable FLS singleflash mode */
#define FLS_SINGLE_FLASH_MODE              (STD_ON)



/** \brief Index of gpio group */
#define FLS_CS_GPIO_GROUP                 (1U)

/** \brief Gpio offset */
#define FLS_CS_GPIO_OFFSET                (21U)

/** \brief Enable/disable FLS read data strobe */
#define FLS_RXDS_ENABLE                   (STD_ON)

/** \brief Enable/disable FLS read data strobe revert */
#define FLS_RXDS_REVERT_ENABLE            (STD_ON)

/** \brief Enable/disable FLS read data strobe sample delay */
#define FLS_RXDS_SAMPLE_DELAY             (31U)

/** \brief Enable/disable FLS nor, nand or emmc flash driver */

#define FLS_NANDFLASH_DRIVER

/** \brief FLS sector count  */
#define FLS_SECTOR_COUNT                  (4U)

/** \brief Enable/disable FLS custom block erase command select (STD_ON: enable custom, STD_OFF: use default, only support norflash) */
#define FLS_CUSTOM_BLOCK_ERASE_EN         (STD_OFF)

/** \brief Custom block erase command code (valid only when FLS_CUSTOM_BLOCK_ERASE_EN = STD_ON) */
#define FLS_CUSTOM_BLOCK_ERASE_CMD        (216U)

/** \brief Custom block erase size in bytes (valid only when FLS_CUSTOM_BLOCK_ERASE_EN = STD_ON) */
#define FLS_CUSTOM_BLOCK_ERASE_SIZE       (65536U)





/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */

/** \brief FLS Configuration struct declaration */
extern const struct Fls_ConfigType_s FlsConfigSet;


/* ========================================================================== */
/*                          Function Declarations                             */
/* ========================================================================== */

/* None */

#ifdef __cplusplus
}
#endif

#endif  /* #ifndef FLS_CFG_H_ */

/* @} */
