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

#ifdef __cplusplus
extern "C"{
#endif

#include "Eep_Cfg.h"
#include "Eep_Types.h"


#if (EEP_BUS_TYPE == EEP_BUS_TYPE_I2C)
#include "driver_at24cxx.h"
#define EEP_SELECTED_DRIVER_API         (&Eep_I2CDriverApi)
#elif (EEP_BUS_TYPE == EEP_BUS_TYPE_SPI)
#include "driver_25LCxx.h"
#define EEP_SELECTED_DRIVER_API         (&Eep_SPIDriverApi)
#else
#error "Unsupported EEP_BUS_TYPE"
#endif

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EEP_CFG_PB_CFG_VENDOR_ID                    212
#define EEP_CFG_PB_CFG_AR_RELEASE_MAJOR_VERSION     4
#define EEP_CFG_PB_CFG_AR_RELEASE_MINOR_VERSION     4
#define EEP_CFG_PB_CFG_AR_RELEASE_REVISION_VERSION  0
#define EEP_CFG_PB_CFG_SW_MAJOR_VERSION             1
#define EEP_CFG_PB_CFG_SW_MINOR_VERSION             0
#define EEP_CFG_PB_CFG_SW_PATCH_VERSION             0





#define EEP_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eep_MemMap.h"

const Eep_ConfigType EepInitConfiguration =
{
    .jobEndNotificationPtr = NULL_PTR,
    .jobErrorNotificationPtr = NULL_PTR,
    .driverApiPtr = EEP_SELECTED_DRIVER_API,
    .totalSize = EEP_TOTAL_SIZE,
    .pageSize = EEP_PAGE_SIZE,
    .erasedValue = EEP_ERASED_VALUE,
    .eDefaultMode = MEMIF_MODE_SLOW,
    .u32MaxReadFastMode = EEP_MAX_READ_FAST_MODE,
    .u32MaxReadNormalMode = EEP_MAX_READ_NORMAL_MODE,
    .u32MaxWriteFastMode = EEP_MAX_WRITE_FAST_MODE,
    .u32MaxWriteNormalMode = EEP_MAX_WRITE_NORMAL_MODE
};

#define EEP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eep_MemMap.h"


#ifdef __cplusplus
}
#endif
