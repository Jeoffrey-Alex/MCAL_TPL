/**
*	  @file    Icu_Irq.h
*	  @version 1.0.0
*
*	  @brief   AUTOSAR Icu - ICU driver header file.
*	  @details ICU driver header file, containing the Autosar API specification and other variables
*			   and functions that are exported by the ICU driver.
*
*	  @addtogroup ICU_IRQ_MODULE
*	  @{
*/
/*==================================================================================================
*	  Project			  : AUTOSAR 4.4 MCAL
*	  Platform			  : M57
*	  Peripheral		  : ECAP WKPU EXTIRQ
*	  Dependencies		  : none
*
*	  Autosar ConfVariant :
*	  SWVersion			  : 1.0.0
*
*     (c) Copyright 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*	  All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef ICU_IRQ_H
#define ICU_IRQ_H

#ifdef __cplusplus
extern "C"
{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Icu_Irq_h_1
*		   Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to prevent
*		   the contents of a header file being included twice
*		   This is not a violation since all header files are protected against multiple inclusions
* @section [global]
*		   Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
*		   on the significance of more than 31 characters. The used compilers use more than 31 chars
*		   for identifiers.
*
*/

/*==================================================================================================
*										   INCLUDE FILES
*  1) system and project includes
*  2) needed interfaces from external units
*  3) internal and external interfaces from this unit
==================================================================================================*/
#include "Mcal.h"


/*==================================================================================================
*								 SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/* */
#define ICU_IRQ_VENDOR_ID						212
#define ICU_IRQ_MODULE_ID						122

#define ICU_IRQ_AR_RELEASE_MAJOR_VERSION		4
#define ICU_IRQ_AR_RELEASE_MINOR_VERSION		4
#define ICU_IRQ_AR_RELEASE_REVISION_VERSION		0
#define ICU_IRQ_SW_MAJOR_VERSION				1
#define ICU_IRQ_SW_MINOR_VERSION				0
#define ICU_IRQ_SW_PATCH_VERSION				3

/*==================================================================================================
*										FILE VERSION CHECKS
==================================================================================================*/


/*==================================================================================================
*											 CONSTANTS
==================================================================================================*/


/*==================================================================================================
*										 DEFINES AND MACROS
==================================================================================================*/

/*================================================================================================*/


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
* @violates @ref Icu_Irq_h_1 precautions to prevent the contents
*		 of a header file being included twice
*/
#include "Icu_MemMap.h"

void Icu_ReportWakeupAndOverflow(Icu_ChannelType Channel, boolean bOverflow);
void Icu_ReportEvents(Icu_ChannelType Channel, boolean bOverflow);

/* Irq handelr */
#if defined(ICU_EXTIRQ_PORT_G1_EN) && (ICU_EXTIRQ_PORT_G1_EN == STD_ON)
ISR(ExtIsr_Port_G1_Isr);
#endif

#if defined(ICU_EXTIRQ_PORT_G2_EN) && (ICU_EXTIRQ_PORT_G2_EN == STD_ON)
ISR(ExtIsr_Port_G2_Isr);
#endif

#if defined(ICU_EXTIRQ_PORT_G3_EN) && (ICU_EXTIRQ_PORT_G3_EN == STD_ON)
ISR(ExtIsr_Port_G3_Isr);
#endif

#if defined(ICU_ECAP_EN) && (ICU_ECAP_EN == STD_ON)
ISR(Icu_AxeraEcap_Isr);
#endif

#define ICU_STOP_SEC_CODE
/*
* @violates @ref Icu_Irq_h_1 precautions to prevent the contents
*		 of a header file being included twice
*/
#include "Icu_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif	/* ICU_IRQ_H */
/** @} */
