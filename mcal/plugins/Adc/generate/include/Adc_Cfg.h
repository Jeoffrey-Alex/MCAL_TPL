/**
*   @file    Adc_Cfg.h
*   @implements Adc_Cfg.h_Artifact
*
*   @version 1.0.0
*
*   @brief   AUTOSAR Adc configuration header.
*   @details This file is the Autosar Adc driver configuration header. This
*            file is automatically generated, do not modify manually.
*
*   @addtogroup ADC_CFG
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : ADC
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/


#ifndef ADC_CFG_H_
#define ADC_CFG_H_

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */

#include "Std_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define ADC_VENDOR_ID_CFG                       212
#define ADC_MODULE_ID_CFG                       123
#define ADC_AR_RELEASE_MAJOR_VERSION_CFG        4
#define ADC_AR_RELEASE_MINOR_VERSION_CFG        4
#define ADC_AR_RELEASE_REVISION_VERSION_CFG     0
#define ADC_SW_MAJOR_VERSION_CFG                1
#define ADC_SW_MINOR_VERSION_CFG                0
#define ADC_SW_PATCH_VERSION_CFG                4

/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */
/**
*  \brief ADC Build Variant.
*   Build variants.(i.e Pre Compile,Post Build)
*/
[!IF "as:modconf('Adc')[1]/IMPLEMENTATION_CONFIG_VARIANT = 'VariantPreCompile'"!]
#define ADC_VARIANT_PRE_COMPILE (STD_ON)
#define ADC_VARIANT_POST_BUILD	(STD_OFF)
[!ELSE!]
#define ADC_VARIANT_POST_BUILD	(STD_ON)
#define ADC_VARIANT_PRE_COMPILE (STD_OFF)
[!ENDIF!]

/**
 *  \brief Pre Compile config macro name.
 */
[!LOOP "as:modconf('Adc')[1]/AdcConfigSet"!]
/** \brief ADC Configuration struct declaration */
extern const struct Adc_ConfigType_s [!"@name"!];
[!ENDLOOP!]
[!IF "as:modconf('Adc')[1]/IMPLEMENTATION_CONFIG_VARIANT = 'VariantPreCompile'"!]
[!LOOP "as:modconf('Adc')[1]/AdcConfigSet"!]
#define ADC_INIT_CONFIG_PC       [!"@name"!]
[!ENDLOOP!]
[!ENDIF!]

/** \brief Enable/disable ADC dev detect error */
#define ADC_DEV_ERROR_DETECT            [!IF "as:modconf('Adc')[1]/AdcGeneral/AdcDevErrorDetect   = 'true'"!] (STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/** \brief Enable/disable ADC get version info API */
#define ADC_VERSION_INFO_API            [!IF "as:modconf('Adc')[1]/AdcGeneral/AdcVersionInfoApi  = 'true'"!] (STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/** \brief Read group API */
#define ADC_READ_GROUP_API              [!IF "as:modconf('Adc')[1]/AdcGeneral/AdcReadGroupApi   = 'true'"!] (STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/** \brief Enable/disable ADC enable/disable group notify API */
#define ADC_GRP_NOTIF_CAPABILITY_API    [!IF "as:modconf('Adc')[1]/AdcGeneral/AdcGrpNotifCapability = 'true'"!] (STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/** \brief Enable/disable ADC start/stop group notify API */
#define ADC_ENABLE_START_STOP_GROUP_API [!IF "as:modconf('Adc')[1]/AdcGeneral/AdcEnableStartStopGroupApi = 'true'"!] (STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/** \brief Enable/disable ADC deinit API */
#define ADC_DEINIT_API                  [!IF "as:modconf('Adc')[1]/AdcGeneral/AdcDeInitApi = 'true'"!] (STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/** \brief Determines whether a priority mechanism is available for
 *   prioritization of the conversion requests and if available, the type of
 *   prioritization mechanism */
#define ADC_PRIORITY_IMPLEMENTATION     ([!" as:modconf('Adc')[1]/AdcGeneral/AdcPriorityImplementation"!])

/** \brief Determines, default STD_ON
 *   mechanism disabled */
#define ADC_ENABLE_QUEUING              [!IF "as:modconf('Adc')[1]/AdcGeneral/AdcEnableQueuing = 'true'"!] (STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/** \brief Determines, not support
 *   mechanism disabled */
#define ADC_ENABLE_LIMIT_CHECK          [!IF "as:modconf('Adc')[1]/AdcGeneral/AdcEnableLimitCheck = 'true'"!] (STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

[!LOOP "as:modconf('Adc')[1]/AdcConfigSet"!]
/** \brief Maximum group across all hwunit */
#define ADC_MAX_GROUP                   ((uint8)[!" num:i(count(AdcHwUnit/*/AdcGroup/*) + 2)"!]U)

/** \brief Maximum channels across all hwunit */
#define ADC_MAX_CHANNEL                 ((uint8)[!"num:i(count(AdcHwUnit/*/AdcChannel/*) + 6 + count(AdcHwUnit/*/AdcGroup/*) + 2)"!]U)
[!ENDLOOP!]

/**
 *  \brief Maximum HW unit - This should match the sum for the below units ISR
 *  which are ON.
 */
#define ADC_MAX_HW_UNIT                 ((uint8)[!" as:modconf('Adc')[1]/AdcGeneral/AdcMaxHwUnitCount"!]U)

/*
 * All below macros are used for enabling the ISR for a particular hardware.
 */
/*!< ADC UNIT 0 INSTANCE */
#define ADC_INSTANCE_0

/** \brief Counter ID for counter used to count wait ticks */
#define ADC_OS_COUNTER_ID               ((CounterType)0U)

/**
*  \brief ADC timeout - used in ADC AFE busy wait and FSM busy wait.
*/
#define ADC_TIMEOUT_DURATION            (10000U)

/**
 *  \name Adc Group Id names
 *
 *  Defines for symbolic names for the AdcGroupId
 *  @{
 */
[!LOOP "as:modconf('Adc')[1]/AdcConfigSet"!][!//
[!VAR "GrpLpCnt" = "0"!][!//
[!LOOP "AdcHwUnit/*"!][!//
[!LOOP "AdcGroup/*"!][!//
#define AdcConf_AdcHwUnit_[!"../../@name"!]_AdcGroup_[!"@name"!]   ([!"num:i($GrpLpCnt)"!]U)
#define ADC_GROUP_ID_[!"num:i($GrpLpCnt)"!] AdcConf_AdcHwUnit_[!"../../@name"!]_AdcGroup_[!"@name"!]
[!VAR "GrpLpCnt" = "$GrpLpCnt+1"!]
[!ENDLOOP!][!ENDLOOP!][!ENDLOOP!][!//

#define AdcConf_AdcHwUnit_AdcHwUnit_0_AdcGroup_AdcGroup_16   (16U)
#define ADC_GROUP_ID_16 AdcConf_AdcHwUnit_AdcHwUnit_0_AdcGroup_AdcGroup_16

#define AdcConf_AdcHwUnit_AdcHwUnit_0_AdcGroup_AdcGroup_17   (17U)
#define ADC_GROUP_ID_17 AdcConf_AdcHwUnit_AdcHwUnit_0_AdcGroup_AdcGroup_17
/* @} */

/**
 *  \name Adc Hw Unit Id names
 *
 *  Defines for symbolic names for the AdcHwUnitId
 *  @{
 */
[!LOOP "as:modconf('Adc')[1]/AdcConfigSet"!][!//
[!LOOP "AdcHwUnit/*"!][!//
#define AdcConf_AdcHwUnit_[!"@name"!]   ([!"AdcHwUnitId"!])
#define ADC_HW_UNIT_ID_[!"@index"!] AdcConf_AdcHwUnit_[!"@name"!]
[!ENDLOOP!][!ENDLOOP!][!//
/* @} */

/**
 *  \name ADC DEM Error codes to report
 *
 *  Pre-compile switches for enabling/disabling DEM events
 *  @{
 */
#define DemConf_DemEventParameter_ADC_DEM_NO_EVENT (0xFFFFU)
#define ADC_DEM_NO_EVENT DemConf_DemEventParameter_ADC_DEM_NO_EVENT

#ifndef ADC_E_HARDWARE_ERROR
/** \brief Hardware failed */
#define ADC_E_HARDWARE_ERROR          ([!IF "not(node:empty(as:modconf('Adc')[1]/AdcDemEventParameterRefs/ADC_E_HARDWARE_ERROR))"!]DemConf_DemEventParameter_[!"node:name(node:ref(as:modconf('Adc')[1]/AdcDemEventParameterRefs/ADC_E_HARDWARE_ERROR))"!][!ELSE!]ADC_DEM_NO_EVENT[!ENDIF!])
#endif

/**
 *  \name ADC HW unit Info
 *  @{
 */
/** \brief ADC0 instance */
#define ADC0                      ((Adc_HWUnitType) 0U)

/**
 *  \brief Total HW units - used for array allocation. This should be +1 of the
 *  max unit number
 */
#define ADC_HW_UNIT_CNT                 (1U)


/* @} */

/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */


/* ========================================================================== */
/*                          Function Declarations                             */
/* ========================================================================== */


#ifdef __cplusplus
}
#endif

#endif  /* #ifndef ADC_CFG_H_ */

/* @} */
