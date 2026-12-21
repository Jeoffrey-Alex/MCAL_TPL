/**
*	@file	 Spi_IPW.h
*	@version 1.0.0
*
*	@brief	 AUTOSAR Spi - Spi middle level driver header file.
*	@details This file is the header containing all the necessary information for SPI
*			 LLD.
*	@addtogroup [SPI_MODULE]
*	@{
*/
/*==================================================================================================
*	Project				 : AUTOSAR 4.4 MCAL
*	Platform			 : M57
*	Peripheral			 : DWSPI
*	Dependencies		 : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*	All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef SPI_IPW_H
#define SPI_IPW_H

#ifdef __cplusplus
extern "C"
{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters.
*
* @section Spi_IPW_h_REF_1
* Violates MISRA 2004 Advisory Rule 19.7,
* A function should be used in preference to a function-like macro.
* This violation is due to function like macros defined for register operations.
* Function like macros are used to reduce code complexity.
*
* @section Spi_IPW_h_REF_2
* Violates MISRA 2004 Required Rule 19.4,
* C macros shall only expand to a braced initialiser, a constant, a string literal, a parenthesised expression,
* a type qualifier, a storage class specifier, or a do-while-zero construct.
*
* @section Spi_IPW_h_REF_3
* Violates MISRA 2004 Required Rule 1.4,
* The compiler/linker shall be checked to ensure that 31 character significance and case sensitivity
* are supported for external identifiers.
*/

/*==================================================================================================
*										 INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

#include "Spi_DWSPI.h"

/*==================================================================================================
*								SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define SPI_IPW_MODULE_ID						83
#define SPI_IPW_VENDOR_ID					    212
#define SPI_IPW_AR_RELEASE_MAJOR_VERSION		4
#define SPI_IPW_AR_RELEASE_MINOR_VERSION		4
#define SPI_IPW_AR_RELEASE_REVISION_VERSION		0
#define SPI_IPW_SW_MAJOR_VERSION				1
#define SPI_IPW_SW_MINOR_VERSION				0
#define SPI_IPW_SW_PATCH_VERSION				7

/*==================================================================================================
*									  FILE VERSION CHECKS
==================================================================================================*/
/* Check if this header file and Spi_DWSPI.h are of the same vendor */
#if (SPI_IPW_VENDOR_ID != SPI_VENDOR_ID_DWSPI)
    #error "Spi_IPW.h and Spi_DWSPI.h have different vendor ids"
#endif
#if (SPI_IPW_MODULE_ID != SPI_MODULE_ID_DWSPI)
    #error "Spi_IPW.h and Spi_DWSPI.h have different module ids"
#endif
#if (( SPI_IPW_AR_RELEASE_MAJOR_VERSION    != SPI_AR_RELEASE_MAJOR_VERSION_DWSPI) || \
     ( SPI_IPW_AR_RELEASE_MINOR_VERSION    != SPI_AR_RELEASE_MINOR_VERSION_DWSPI) || \
     ( SPI_IPW_AR_RELEASE_REVISION_VERSION != SPI_AR_RELEASE_REVISION_VERSION_DWSPI))
#error "AutoSar Version Numbers of Spi_DWSPI.h and Spi_IPW.h are different"
#endif

#if (( SPI_IPW_SW_MAJOR_VERSION != SPI_SW_MAJOR_VERSION_DWSPI) || \
     ( SPI_IPW_SW_MINOR_VERSION != SPI_SW_MINOR_VERSION_DWSPI) || \
     ( SPI_IPW_SW_PATCH_VERSION != SPI_SW_PATCH_VERSION_DWSPI))
#error "Software Version Numbers of Spi_IPW.h and Spi_DWSPI.h are different"
#endif
/*==================================================================================================
*										   CONSTANTS
==================================================================================================*/

/*==================================================================================================
*									   DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*											 ENUMS
==================================================================================================*/

/*==================================================================================================
*								 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*								 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*									 FUNCTION PROTOTYPES
==================================================================================================*/
#define SPI_START_SEC_CODE
/*
* @violates @ref Spi_IPW_c_REF_1 #include directives should only be preceded by preprocessor directives or comments.
* <MA>_Spi_MemMap.h is included after each section define in order to set the current memory section as defined by AUTOSAR.
*/
/*
* @violates @ref Spi_IPW_c_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
 #include "Spi_MemMap.h"


void Spi_Ipw_Init(Spi_HWUnitType HWUnit, Spi_StatusType *pStatus);

void Spi_Ipw_DeInit(Spi_HWUnitType HWUnit);

#if ( (SPI_LEVEL_DELIVERED == LEVEL2) || (SPI_LEVEL_DELIVERED == LEVEL0) )
Std_ReturnType Spi_Ipw_SyncTransmit(Spi_SequenceType Sequence);
#endif /* #if ( (SPI_LEVEL_DELIVERED == LEVEL2) || (SPI_LEVEL_DELIVERED == LEVEL0) ) */

#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
void Spi_Ipw_JobTransfer(Spi_JobConfigType *pcJobConfig);
#endif

#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
void Spi_Ipw_IrqConfig(Spi_HWUnitType HWUnit, Spi_AsyncModeType AsyncMode);
#endif

#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
void Spi_Ipw_IrqPoll(Spi_HWUnitType HWUnit);
#endif

#if ((SPI_CANCEL_API == STD_ON) && (SPI_SLAVE_SUPPORT == STD_ON))
void Spi_Ipw_SlaveCancel(Spi_SequenceType Sequence);
#endif /* #if ((SPI_CANCEL_API == STD_ON) && (SPI_SLAVE_SUPPORT == STD_ON)) */

#define SPI_STOP_SEC_CODE
/*
* @violates @ref Spi_IPW_c_REF_1 #include directives should only be preceded by preprocessor directives or comments.
* <MA>_Spi_MemMap.h is included after each section define in order to set the current memory section as defined by AUTOSAR.
*/
/*
* @violates @ref Spi_IPW_c_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
 #include "Spi_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /*SPI_IPW_H*/

/** @} */
