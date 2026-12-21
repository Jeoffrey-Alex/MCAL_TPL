/**
*   @file    CDD_I2c_Cfg.h
*   @version 1.0.0
*
*   @brief   AUTOSAR I2c - High level header of I2c driver.
*   @details This file contains declarations of the functions defined by AutoSAR.
*
*   @addtogroup I2c
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : I2C_DW
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef I2C_CFG_H
#define I2C_CFG_H

#ifdef __cplusplus
extern "C"
{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely on the significance of more than 31 characters.
* The used compilers use more than 31 chars for identifiers.
*
* @section CDD_I2c_Cfg_h_REF_1
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure that 31 character significance and case sensitivity are supported
* for external identifiers. This violation is due to the requirement that requests to have a file version check.
*
* @section CDD_I2c_Cfg_h_REF_2
* Violates MISRA 2004 Required Rule 8.7, Objects shall be defined at block scope if they are only accessed from within a single function
*
* @section CDD_I2c_Cfg_h_REF_3
* Violates MISRA 2004 Advisory Rule 19.7, Function-like macro defined. This violation is due to function like macros defined for register operations.
* Function like macros are used to reduce code complexity.
*
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Mcal.h"
#include "Std_Types.h"
#include "I2C_Types.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/* Inclusion of incompatible header files shall be avoided */

#define I2C_VENDOR_ID_CFG                    212
#define I2C_MODULE_ID_CFG                    255
#define I2C_AR_RELEASE_MAJOR_VERSION_CFG     4
#define I2C_AR_RELEASE_MINOR_VERSION_CFG     4
#define I2C_AR_RELEASE_REVISION_VERSION_CFG  0
#define I2C_SW_MAJOR_VERSION_CFG             1
#define I2C_SW_MINOR_VERSION_CFG             0
#define I2C_SW_PATCH_VERSION_CFG             0
/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/**
* @brief          Precompile Support On.
* @details        VARIANT-PRE-COMPILE: Only parameters with "Pre-compile time"
*                 configuration are allowed in this variant.
*
* @api
*/
#define I2C_PRECOMPILE_SUPPORT   (STD_OFF)

/*I2C Clock source : SafeSer_Clk*/
#define I2C_CLK_SEL_HZ              ((uint32)(200000000))

/**
* @brief   Total number of available hardware I2c channels.
*/
#define I2C_HW_MAX_MODULES          (3U)

/**
* @brief   Number of loops before returning I2C_E_TIMEOUT.
*
* @api
*/
#define  I2C_TIMEOUT_MUTEX          1000U


#define I2C_RW_TIMEOUT_CNT          20000U

/**
* @brief   Switches the Development Error Detection and Notification ON or OFF.
*
* @api
*/
#define I2C_DEV_ERROR_DETECT      (STD_OFF) /* Disable Development Error Detection */

/**
* @brief          Support for version info API.
* @details        Switches the I2c_GetVersionInfo() API ON or OFF.
*
* @api
*/
#define I2C_VERSION_INFO_API      (STD_ON)  /* Enable API I2c_GetVersionInfo      */


/**
* @brief          Link I2c channels symbolic names with I2c channel IDs.
* @details        Link I2c channels symbolic names with I2c channel IDs.
*
* @api
*/

#define AXERA_I2C_2    0U

#define AXERA_I2C_3    1U

#define AXERA_I2C_10   2U

#define         AXERA_I2C_CHANNEL_NUM               3U

#define         AXERA_I2C_CHANNEL_CONFIG            1U

#define         I2C_2_USED                (STD_ON)
#define         I2C_2_EXDEV_MODE_CONFIG_NUM         1U

#define         I2C_3_USED                (STD_OFF)
#define         I2C_3_EXDEV_MODE_CONFIG_NUM         0U

#define         I2C_10_USED                (STD_OFF)
#define         I2C_10_EXDEV_MODE_CONFIG_NUM         0U

/**
* @brief            DMA is used for at least one channel (STD_ON/STD_OFF)
*/
#define     I2C_DMA_USED                  (STD_OFF)

#define     I2C_SPEED_HIGH_USED           (STD_OFF) // High Speed, 3.4Mhz ，hcnt and lcnt need calcullate by user
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
extern const I2C_MasterConfigType I2c_ChannelConfig[AXERA_I2C_CHANNEL_CONFIG];
/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/


#ifdef __cplusplus
}
#endif

#endif /* I2C_CFG_H */
