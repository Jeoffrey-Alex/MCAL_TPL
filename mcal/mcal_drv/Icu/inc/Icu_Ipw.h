/**
*	  @file Icu_Ipw.h
*	  @version 1.0.0
*
*	  @brief   AUTOSAR Icu - Brief description.
*	  @details Detailed description.
*
*	  @addtogroup ICU_MODULE
*	  @{
*/
/*==================================================================================================
*	  Project AUTOSAR 4.4 MCAL
*	  Platform M57
*	  Peripheral Ecap WKPU EXTIRQ
*	  Dependencies none
*
*	  Autosar ConfVariant
*	  SWVersion 1.0.0
*	  BuildVersion M57_MCAL_1_0_0_RTM_ASR_REL_4_4_REV_0001_20240423
*
*     (c) Copyright 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*	  All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef ICU_IPW_H
#define ICU_IPW_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Icu_Ipw_h_REF_1
*		Violates MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*		Middle layer between AUTOSAR and hardware needs a way to map HLD
*		functions to IP functions.
*
* @section Icu_Ipw_h_REF_2
*		Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to prevent
*		the contents of a header file being included twice
*		This is not a violation since all header files are protected against multiple inclusions
*
* @section Icu_Ipw_h_REF_3
*		Violates MISRA 2004 Required Rule 19.4, C macros shall only expand to a braced
*		initialiser, a constant, a parenthesised expression, a type qualifier, a storage class
*		specifier, or a do-while-zero construct.
*		This is used to route calls from AUTOSAR to hardware layer
*
* @section [global]
*		Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
*		on the significance of more than 31 characters. The used compilers use more than 31 chars
*		for identifiers.
*
* @section [global]
*		Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure
*		that 31 character significance and case sensitivity are supported for external
*		identifiers.
*
*/

/*==================================================================================================
*										   INCLUDE FILES
*  1) system and project includes
*  2) needed interfaces from external units
*  3) internal and external interfaces from this unit
==================================================================================================*/

#include "Icu_Ipw_Types.h"

/*==================================================================================================
*								 SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ICU_IPW_VENDOR_ID						212
#define ICU_IPW_MODULE_ID						122

#define ICU_IPW_AR_RELEASE_MAJOR_VERSION		4
#define ICU_IPW_AR_RELEASE_MINOR_VERSION		4
#define ICU_IPW_AR_RELEASE_REVISION_VERSION		0
#define ICU_IPW_SW_MAJOR_VERSION				1
#define ICU_IPW_SW_MINOR_VERSION				0
#define ICU_IPW_SW_PATCH_VERSION				3

/*==================================================================================================
*										FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Icu_Ipw_Types.h file are of the same version */
#if (ICU_IPW_VENDOR_ID != ICU_IPW_TYPES_VENDOR_ID)
    #error "Icu_Ipw.h and Icu_Ipw_Types.h have different vendor ids"
#endif
#if (ICU_IPW_MODULE_ID != ICU_IPW_TYPES_MODULE_ID)
    #error "Icu_Ipw.h and Icu_Ipw_Types.h have different module ids"
#endif
#if ((ICU_IPW_AR_RELEASE_MAJOR_VERSION    != ICU_IPW_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_IPW_AR_RELEASE_MINOR_VERSION    != ICU_IPW_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (ICU_IPW_AR_RELEASE_REVISION_VERSION != ICU_IPW_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu_Ipw.h and Icu_Ipw_Types.h are different"
#endif
#if ((ICU_IPW_SW_MAJOR_VERSION != ICU_IPW_TYPES_SW_MAJOR_VERSION) || \
     (ICU_IPW_SW_MINOR_VERSION != ICU_IPW_TYPES_SW_MINOR_VERSION) || \
     (ICU_IPW_SW_PATCH_VERSION != ICU_IPW_TYPES_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu_Ipw.h and Icu_Ipw_Types.h are different"
#endif

/*==================================================================================================
*											 CONSTANTS
==================================================================================================*/

/*==================================================================================================
*										 DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*											   ENUMS
==================================================================================================*/


/*==================================================================================================
*								   STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*								   GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*									   FUNCTION PROTOTYPES
==================================================================================================*/

#define ICU_START_SEC_CODE
/*
* @violates @ref Icu_Ipw_h_REF_2 Precautions shall be taken in order to prevent the contents of a
* header file being included twice
*/
#include "Icu_MemMap.h"

void Icu_Ipw_Init(Icu_IpConfigType *pIpConfig);

#if (ICU_DE_INIT_API == STD_ON)
void Icu_Ipw_DeInit(Icu_IpConfigType *pIpConfig);
#endif

#if (ICU_SET_MODE_API == STD_ON)
void Icu_Ipw_SetSleepMode(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig);

void Icu_Ipw_SetNormalMode(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig);
#endif	/* ICU_SET_MODE_API == STD_ON */


void Icu_Ipw_SetActivationCondition(
	Icu_ChannelType nChannelNumber,
	Icu_ActivationType Activation,
	Icu_MeasurementModeType Mode,
	Icu_IpConfigType *pIpConfig);

#if (ICU_GET_INPUT_STATE_API == STD_ON)
Icu_InputStateType Icu_Ipw_GetInputState(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig);
#endif	/* ICU_GET_INPUT_STATE_API == STD_ON */

#if (ICU_TIMESTAMP_API == STD_ON)
void Icu_Ipw_StartTimestamp(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig, Icu_ValueType *pBufferPtr, uint16 u16BufferSize);

void Icu_Ipw_StopTimestamp(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig);
#endif	/* ICU_TIMESTAMP_API == STD_ON */

#if (ICU_EDGE_COUNT_API == STD_ON)
void Icu_Ipw_ResetEdgeCount(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig);

void Icu_Ipw_EnableEdgeCount(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig);

void Icu_Ipw_DisableEdgeCount(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig);

Icu_EdgeNumberType Icu_Ipw_GetEdgeNumbers(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig);
#endif	/* ICU_EDGE_COUNT_API == STD_ON */

#if (ICU_EDGE_DETECT_API == STD_ON)
void Icu_Ipw_EnableEdgeDetection(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig);
void Icu_Ipw_DisableEdgeDetection(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig);
#endif /* ICU_EDGE_DETECT_API */

#if (ICU_SIGNAL_MEASUREMENT_API == STD_ON)
void Icu_Ipw_StartSignalMeasurement(
	Icu_ChannelType nChannelNumber,
	Icu_IpConfigType *pIpConfig,
	Icu_ActivationType StartEdge,
	Icu_SignalMeasurementPropertyType MeasProperty);
#endif	/* ICU_SIGNAL_MEASUREMENT_API == STD_ON */

#if (ICU_SIGNAL_MEASUREMENT_API == STD_ON)
void Icu_Ipw_StopSignalMeasurement(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig);
#endif	/* ICU_SIGNAL_MEASUREMENT_API == STD_ON */

#if ((ICU_EDGE_COUNT_API == STD_ON) || (ICU_TIMESTAMP_API == STD_ON) || \
	 (ICU_GET_TIME_ELAPSED_API == STD_ON) || (ICU_GET_DUTY_CYCLE_VALUES_API == STD_ON))
boolean Icu_Ipw_Get_Overflow(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig);
#endif	/* ICU_EDGE_COUNT_API == STD_ON */

#if (ICU_TIMESTAMP_API == STD_ON)
int Icu_Ipw_SetUserConfigInfo(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig, Icu_UserConfigType *pUserCfg);
#endif

#define ICU_STOP_SEC_CODE
/*
* @violates @ref Icu_Ipw_h_REF_2 Precautions shall be taken in order to prevent the contents of a
* header file being included twice
*/
#include "Icu_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif	/* ICU_IPW_H */
/** @} */

