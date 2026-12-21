/**
*	@file	 Icu_Ecap.h
*	@version 1.0.0
*
*	@brief	 AUTOSAR Icu - Brief file description (one line).
*	@details Detailed file description (can be multiple lines).
*
*	@addtogroup ICU_MODULE
*	@{
*/
/*==================================================================================================
*	Project				 : AUTOSAR 4.4 MCAL
*	Platform			 : M57
*	Peripheral			 : Ecap
*	Dependencies		 : none
*
*
*   (c) Copyright 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*	All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/
#ifndef ICU_ECAP_H
#define ICU_ECAP_H

#ifdef __cplusplus
extern "C"
{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Icu_Ecap_h_1
* Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to prevent the
* contents of a header file being included twice
* This is not a violation since all header files are protected against multiple inclusions
*
* @section [global]
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure 31
* character significance and case sensitivity are supported for external identifiers.
* This is not a violation since all the compilers used interpret the identifiers correctly
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely on the
* significance of more than 31 characters.
*/


/*==================================================================================================
										 INCLUDE FILES
 1) system and project includes
 2) needed interfaces from external units
 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
							   SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ICU_ECAP_VENDOR_ID							  212
#define ICU_ECAP_MODULE_ID							  122
#define ICU_ECAP_AR_RELEASE_MAJOR_VERSION			  4
#define ICU_ECAP_AR_RELEASE_MINOR_VERSION			  4
#define ICU_ECAP_AR_RELEASE_REVISION_VERSION		  0
#define ICU_ECAP_SW_MAJOR_VERSION					  1
#define ICU_ECAP_SW_MINOR_VERSION					  0
#define ICU_ECAP_SW_PATCH_VERSION					  3

/*==================================================================================================
									  FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
										   CONSTANTS
==================================================================================================*/

/*==================================================================================================
									   DEFINES AND MACROS
==================================================================================================*/


/*==================================================================================================
											 ENUMS
==================================================================================================*/

/*================================================================================================*/
/**
* @brief	ECAP_ActivationType
* @details	Type that indicates the channel activation type(Rising, Falling, Both Edges or Opposite
*			Edges).
*/
/*================================================================================================*/
typedef enum
{
	/* ECAP_FALLING_EDGE = An appropriate action shall be executed when a falling edge occurs
		on the ICU input signal. */
	ECAP_FALLING_EDGE		= 0x0U,
	/* ECAP_RISING_EDGE = An appropriate action shall be executed when a rising edge occurs on
		the ICU input signal.*/
	ECAP_RISING_EDGE		= 0x1U,
	/* ECAP_RISING_EDGE = An appropriate action shall be executed when either a rising or
		falling edge occur on the ICU input signal.*/
	ECAP_BOTH_EDGES		= 0x2U
} Icu_Ecap_ActivationType;

/**
 *@brief Definition of the measurement property type.
*/
typedef enum
{
	ECAP_ICU_LOW_TIME	   = 0x01U,    /*< @brief The channel is configured for reading the
										 *			elapsed Signal Low Time. */
	ECAP_ICU_HIGH_TIME    = 0x02U,    /*< @brief The channel is configured for reading the
										 *			elapsed Signal High Time. */
	ECAP_ICU_PERIOD_TIME  = 0x04U,    /*< @brief The channel is configured for reading the
										 *			elapsed Signal Period Time. */
	ECAP_ICU_DUTY_CYCLE   = 0x08U	   /*< @brief The channel is configured to read values which
										 *			are needed for calculating the duty cycle
										 *			(coherent Active and Period Time). */
} Icu_Ecap_SignalMeasurementPropertyType;

/**
 * @brief		   The Icu_ParamType contains combined bit fields for initialization options, for
 *				   different registers.
 *
 * */
typedef uint32	Icu_Ecap_ParamType;
/*==================================================================================================
								 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/



/*==================================================================================================
								 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
									 FUNCTION PROTOTYPES
==================================================================================================*/
#define ICU_START_SEC_CODE
/**@violates @ref Icu_Ecap_h_1 precautions to prevent...*/
#include "Icu_MemMap.h"

void Icu_AxeraEcap_IrqHandle(void);

void Icu_Ecap_Init(Icu_Ecap_IpConfigType *pEcapIpConfig);

#if (ICU_DE_INIT_API == STD_ON)
void Icu_Ecap_DeInit(Icu_Ecap_IpConfigType *pEcapIpConfig);
#endif

#if (ICU_SET_MODE_API == STD_ON)
void Icu_Ecap_SetSleepMode(Icu_Ecap_ChannelType nHwChannel);
void Icu_Ecap_SetNormalMode(Icu_Ecap_ChannelType nHwChannel);
#endif	/* ICU_SET_MODE_API */


void Icu_Ecap_SetActivationCondition(Icu_Ecap_ChannelType nHwChannel, Icu_Ecap_ActivationType Activation);

#if (ICU_EDGE_DETECT_API == STD_ON)
void Icu_Ecap_EnableEdgeDetection(Icu_Ecap_ChannelType nHwChannel);
void Icu_Ecap_DisableEdgeDetection(Icu_Ecap_ChannelType nHwChannel);
#endif /* ICU_EDGE_DETECT_API */

#if (ICU_TIMESTAMP_API == STD_ON)
void Icu_Ecap_StartTimestamp(Icu_Ecap_ChannelConfigType *pEcapChannelConfig);
void Icu_Ecap_StopTimestamp(Icu_Ecap_ChannelType nHwChannel);
#endif	/* ICU_TIMESTAMP_API */

#if (ICU_EDGE_COUNT_API == STD_ON)
void Icu_Ecap_ResetEdgeCount(Icu_Ecap_ChannelType nHwChannel);
void Icu_Ecap_EnableEdgeCount(Icu_Ecap_ChannelType nHwChannel);
void Icu_Ecap_DisableEdgeCount(Icu_Ecap_ChannelType nHwChannel);
uint32 Icu_Ecap_GetEdgeNumbers(Icu_Ecap_ChannelType nHwChannel);
#endif	/* ICU_EDGE_COUNT_API */

#if (ICU_SIGNAL_MEASUREMENT_API == STD_ON)
void Icu_Ecap_StartSignalMeasurement(
	Icu_Ecap_ChannelType nHwChannel,
	Icu_Ecap_ActivationType Activation,
	Icu_Ecap_SignalMeasurementPropertyType nMeasProperty,
	boolean bWithoutInterrupt);

void Icu_Ecap_StopSignalMeasurement(Icu_Ecap_ChannelType nHwChannel);
#endif	/* ICU_SIGNAL_MEASUREMENT_API */

#if (ICU_GET_INPUT_STATE_API == STD_ON)
boolean Icu_Ecap_GetInputState(Icu_Ecap_ChannelConfigType *pEcapChannelConfig);
#endif	/* ICU_GET_INPUT_STATE_API */

void Icu_Ecap_ProcessCommonInterrupt(Icu_Ecap_ChannelType nHwChannel);

boolean Icu_Ecap_GetOverflow(Icu_Ecap_ChannelType nHwChannel);

int Icu_Ecap_SetPwmConfigration(Icu_Ecap_ChannelConfigType *pEcapChannelConfig);
#define ICU_STOP_SEC_CODE
/**@violates @ref Icu_Ecap_h_1 precautions to prevent...*/
#include "Icu_MemMap.h"


#ifdef __cplusplus
}
#endif

#endif	/* ICU_ECAP_H */

/** @} */
