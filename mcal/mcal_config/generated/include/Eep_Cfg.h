/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Eep
*   Dependencies         : I2C or Spi
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/

#ifndef EEP_CFG_H
#define EEP_CFG_H

#include "Std_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EEP_CFG_VENDOR_ID                    212
#define EEP_CFG_AR_RELEASE_MAJOR_VERSION     4
#define EEP_CFG_AR_RELEASE_MINOR_VERSION     4
#define EEP_CFG_AR_RELEASE_REVISION_VERSION  0
#define EEP_CFG_SW_MAJOR_VERSION             1
#define EEP_CFG_SW_MINOR_VERSION             0
#define EEP_CFG_SW_PATCH_VERSION             0

/*==================================================================================================
*                                      DRIVER SELECTION
==================================================================================================*/
#define EEP_BUS_TYPE_I2C                     0U
#define EEP_BUS_TYPE_SPI                     1U

#define EEP_BUS_TYPE                         EEP_BUS_TYPE_I2C

#include "I2C_Cfg.h"


#define EEP_I2C_CHANNEL_INDEX                AXERA_I2C_2
#define EEP_I2C_DEVICE_ADDR                  0x3U
#define EEP_ONCE_I2C_RW_DATA_BYTE_NUM        8U
#define EEP_I2C_STATUS_POLL_LIMIT            2000UL

#define EEP_MAX_READ_FAST_MODE               128UL
#define EEP_MAX_READ_NORMAL_MODE             128UL
#define EEP_MAX_WRITE_FAST_MODE              128UL
#define EEP_MAX_WRITE_NORMAL_MODE            128UL

/*==================================================================================================
*                                      AUTOSAR API SWITCHES
==================================================================================================*/
#define EEP_DEV_ERROR_DETECT                 STD_OFF
#define EEP_INSTANCE_ID                      1U
#define EEP_SET_MODE_API                     STD_OFF
#define EEP_VERSION_INFO_API                 STD_OFF
#define EEP_COMPARE_API                      STD_OFF
#define EEP_ASYNC_OPERATIONS_ENABLED         STD_OFF
#define EEP_GET_JOB_RESULT_API               STD_OFF

/*==================================================================================================
*                                      DEVICE GEOMETRY
==================================================================================================*/
#define EEP_TOTAL_SIZE                       0x10000UL
#define EEP_PAGE_SIZE                        0x80UL
#define EEP_PAGE_OFFSET_MASK                 0x7fUL
#define EEP_ERASED_VALUE                     0xffU


#endif /* EEP_CFG_H */
