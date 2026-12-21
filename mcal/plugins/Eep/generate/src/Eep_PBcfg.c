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

[!IF "as:modconf('Eep')[1]/IMPLEMENTATION_CONFIG_VARIANT = 'VariantPostBuild'"!]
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


[!LOOP "as:modconf('Eep')[1]/EepInitConfiguration"!][!//
[!IF "not(node:empty(EepJobEndNotification/*)) and not(text:match(EepJobEndNotification/*, 'NULL_PTR'))"!]
extern void [!"EepJobEndNotification/*"!](void);
[!ENDIF!]
[!IF "not(node:empty(EepJobErrorNotification/*)) and not(text:match(EepJobErrorNotification/*, 'NULL_PTR'))"!]
extern void [!"EepJobErrorNotification/*"!](void);
[!ENDIF!]
[!ENDLOOP!][!//

#define EEP_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eep_MemMap.h"

[!LOOP "as:modconf('Eep')[1]/EepInitConfiguration"!][!//
const Eep_ConfigType [!"as:name(.)"!] =
{
    .jobEndNotificationPtr = [!IF "not(node:empty(EepJobEndNotification/*))"!][!"EepJobEndNotification/*"!][!ELSE!]NULL_PTR[!ENDIF!],
    .jobErrorNotificationPtr = [!IF "not(node:empty(EepJobErrorNotification/*))"!][!"EepJobErrorNotification/*"!][!ELSE!]NULL_PTR[!ENDIF!],
    .driverApiPtr = EEP_SELECTED_DRIVER_API,
    .totalSize = EEP_TOTAL_SIZE,
    .pageSize = EEP_PAGE_SIZE,
    .erasedValue = EEP_ERASED_VALUE,
    .eDefaultMode = [!"EepDefaultMode"!],
    .u32MaxReadFastMode = EEP_MAX_READ_FAST_MODE,
    .u32MaxReadNormalMode = EEP_MAX_READ_NORMAL_MODE,
    .u32MaxWriteFastMode = EEP_MAX_WRITE_FAST_MODE,
    .u32MaxWriteNormalMode = EEP_MAX_WRITE_NORMAL_MODE
};
[!ENDLOOP!][!//

#define EEP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eep_MemMap.h"
[!ENDIF!]

#ifdef __cplusplus
}
#endif
