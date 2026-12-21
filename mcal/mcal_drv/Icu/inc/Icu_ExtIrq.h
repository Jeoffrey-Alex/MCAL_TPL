/**
*	  @file    Icu_ExtIrq.h
*	  @version 1.0.0
*
*	  @brief   AUTOSAR Icu - EXTIRQ low level driver exported functions.
*	  @details Interface between the high level driver (Autosar dependent) and the low level driver
			  (platform dependent).
*
*	  *		@addtogroup ICU_MODULE
*	  @{
*/
/*====================================================
*	  Project			  : AUTOSAR 4.4 MCAL
*	  Platform			  : M57
*	  Peripheral		  : EXTIRQ
*	  Dependencies		  : none
*
*	  Autosar ConfVariant :
*	  SWVersion			  : 1.0.0
*
*     (c) Copyright 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*	  All Rights Reserved.
=====================================================*/


#ifndef ICU_EXTIRQ_H
#define ICU_EXTIRQ_H


/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Icu_EXTIRQ_h_REF_1
*		Violates MISRA 2004 Advisory Rule 19.7, Function-like macro defined
*		This violation is due to function like macros defined for register operations.
*		Function like macros are used to reduce code complexity.
*
* @section Icu_EXTIRQ_h_REF_2
*		Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to
*		prevent the contents of a header file being included twice.
*		All header files are protected against multiple inclusions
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
*/


#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*										   INCLUDE FILES
*  1) system and project includes
*  2) needed interfaces from external units
*  3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
*								 SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ICU_EXTIRQ_VENDOR_ID					212
#define ICU_EXTIRQ_MODULE_ID					122

#define ICU_EXTIRQ_AR_RELEASE_MAJOR_VERSION		4
#define ICU_EXTIRQ_AR_RELEASE_MINOR_VERSION		4
#define ICU_EXTIRQ_AR_RELEASE_REVISION_VERSION	0
#define ICU_EXTIRQ_SW_MAJOR_VERSION				1
#define ICU_EXTIRQ_SW_MINOR_VERSION				0
#define ICU_EXTIRQ_SW_PATCH_VERSION				3
/**@}*/

/*==================================================================================================
*										FILE VERSION CHECKS
==================================================================================================*/


/*==================================================================================================
*											 CONSTANTS
==================================================================================================*/

/*==================================================================================================
*										 DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*											   ENUMS
==================================================================================================*/

/**
* @brief		 Icu_ExtIrq_ActivationType
* @details		 This indicates the activation type SIUL channel (Rising, Falling or Both)
*
* */
typedef enum
{
	EXTIRQ_FALLING_EDGE = 0x0U,	/**< @brief  An appropriate action shall be executed when a falling
								 * edge occurs on the SIUL input signal. */

	EXTIRQ_RISING_EDGE  = 0x1U,	/**< @brief  An appropriate action shall be executed when a rising
								 *	 edge occurs on the ICU input signal. */

	EXTIRQ_BOTH_EDGES   = 0x2U  /**< @brief	An appropriate action shall be executed when a rising
								*	edge or falling edge occurs on the ICU input signal. */
} Icu_ExtIrq_ActivationType;

/**@}*/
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
/**
* @violates @ref Icu_EXTIRQ_h_REF_2 MISRA 2004 Advisory Rule 19.15, precautions to prevent the contents
*of a header file being included twice */
#include "Icu_MemMap.h"

void Icu_ExtIrq_Init(Icu_ExtIrq_IpConfigType *pExtIrqIpConfig);

#if (ICU_DE_INIT_API == STD_ON)
void Icu_ExtIrq_DeInit(Icu_ExtIrq_IpConfigType *pExtIrqIpConfig);
#endif

#if (ICU_SET_MODE_API == STD_ON)
void Icu_ExtIrq_SetSleepMode(Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig);
void Icu_ExtIrq_SetNormalMode(Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig);
#endif	/* ICU_SET_MODE_API  */

void Icu_ExtIrq_SetActivationCondition(Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig, Icu_ExtIrq_ActivationType Activation);


#if (ICU_EDGE_DETECT_API == STD_ON)
void Icu_ExtIrq_EnableEdgeDetection(Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig);
void Icu_ExtIrq_DisableEdgeDetection(Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig);
#endif /* ICU_EDGE_DETECT_API */

void Icu_ExtIrq_ProcessInterrupt(uint32 u32PortGroup);

#if (ICU_GET_INPUT_STATE_API == STD_ON)
boolean Icu_ExtIrq_GetInputState(Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig);
#endif	/* ICU_GET_INPUT_STATE_API */

#define ICU_STOP_SEC_CODE
/**
* @violates @ref Icu_EXTIRQ_h_REF_2 MISRA 2004 Advisory Rule 19.15, precautions to prevent the contents
* of a header file being included twice  */
#include "Icu_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif	/* ICU_EXTIRQ_H */
/** @} */
