/**
*	@file	 Spi_Ipw.c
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

#ifdef __cplusplus
extern "C"{
#endif
/**
* @page misra_violations MISRA-C:2004 violations
*
* @section [global]
* Violates MISRA 2004 Required Rule 20.2, Names of new objects shall be checked in order to
* not cause confusion with standard object names.
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters.
*
* @section Spi_IPW_c_REF_1
* Violates MISRA 2004 Advisory Rule 19.1,
* #include statements in a file should only be preceded by other preprocessor directives or comments.
* AUTOSAR imposes the specification of the sections in which certain parts of the driver must be placed.
*
* @section Spi_IPW_c_REF_2
* Violates MISRA 2004 Required Rule 19.15,
* Precautions shall be taken in order to prevent the contents of a header file being included twice.
* This comes from the order of includes in the .c file and from include dependencies. As a safe
* approach, any file must include all its dependencies. Header files are already protected against
* double inclusions. The inclusion of Spi_MemMap.h is as per Autosar requirement MEMMAP003.
*
* @section Spi_IPW_c_REF_3
* Violates MISRA 2004 Required Rule 1.4,
* The compiler/linker shall be checked to ensure that 31 character significance and case sensitivity are
* supported for external identifiers.
* This violation is due to the requirement that requests to have a file version check.
*
* @section Spi_IPW_c_REF_4
* Violates MISRA 2004 Required Rule 17.4,
* Array indexing shall be the only allowed form of pointer arithmetic.
* Gain in generated code speed
*
*/
/*==================================================================================================
*										 INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Spi.h"
#include "Spi_IPW.h"

/*==================================================================================================
*							   SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define SPI_IPW_MODULE_ID_C						83
#define SPI_IPW_VENDOR_ID_C					    212
#define SPI_IPW_AR_RELEASE_MAJOR_VERSION_C		4
#define SPI_IPW_AR_RELEASE_MINOR_VERSION_C		4
#define SPI_IPW_AR_RELEASE_REVISION_VERSION_C	0
#define SPI_IPW_SW_MAJOR_VERSION_C				1
#define SPI_IPW_SW_MINOR_VERSION_C				0
#define SPI_IPW_SW_PATCH_VERSION_C				7
/*==================================================================================================
*									   FILE VERSION CHECKS
==================================================================================================*/
/* Check if this header file and Spi.h are of the same vendor */
#if (SPI_IPW_VENDOR_ID_C != SPI_VENDOR_ID)
    #error "Spi_IPW.C and Spi.h have different vendor ids"
#endif
#if (SPI_IPW_MODULE_ID_C != SPI_MODULE_ID)
    #error "Spi_IPW.c and Spi.h have different module ids"
#endif
#if (( SPI_IPW_AR_RELEASE_MAJOR_VERSION_C    != SPI_AR_RELEASE_MAJOR_VERSION) || \
     ( SPI_IPW_AR_RELEASE_MINOR_VERSION_C    != SPI_AR_RELEASE_MINOR_VERSION) || \
     ( SPI_IPW_AR_RELEASE_REVISION_VERSION_C != SPI_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Spi_IPW.c and Spi.h are different"
#endif
#if (( SPI_IPW_SW_MAJOR_VERSION_C != SPI_SW_MAJOR_VERSION) || \
     ( SPI_IPW_SW_MINOR_VERSION_C != SPI_SW_MINOR_VERSION) || \
     ( SPI_IPW_SW_PATCH_VERSION_C != SPI_SW_PATCH_VERSION))
#error "Software Version Numbers of Spi_IPW.c and Spi.h are different"
#endif

/* Check if this header file and Spi_IPW.h are of the same vendor */
#if (SPI_IPW_VENDOR_ID_C != SPI_IPW_VENDOR_ID)
    #error "Spi_IPW.c and Spi_IPW.h have different vendor ids"
#endif
#if (SPI_IPW_MODULE_ID_C != SPI_IPW_MODULE_ID)
    #error "Spi_IPW.c and Spi_IPW.h have different module ids"
#endif
#if (( SPI_IPW_AR_RELEASE_MAJOR_VERSION_C    != SPI_IPW_AR_RELEASE_MAJOR_VERSION) || \
     ( SPI_IPW_AR_RELEASE_MINOR_VERSION_C    != SPI_IPW_AR_RELEASE_MINOR_VERSION) || \
     ( SPI_IPW_AR_RELEASE_REVISION_VERSION_C != SPI_IPW_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Spi_IPW.c and Spi_IPW.h are different"
#endif
#if (( SPI_IPW_SW_MAJOR_VERSION_C != SPI_IPW_SW_MAJOR_VERSION) || \
     ( SPI_IPW_SW_MINOR_VERSION_C != SPI_IPW_SW_MINOR_VERSION) || \
     ( SPI_IPW_SW_PATCH_VERSION_C != SPI_IPW_SW_PATCH_VERSION))
#error "Software Version Numbers of Spi_IPW.c and Spi_IPW.h are different"
#endif

/*==================================================================================================
*						   LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*										LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*										LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*										LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*										GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*										GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*									LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*										LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*										GLOBAL FUNCTIONS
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

/*================================================================================================*/
/**
* Initialize function.
* Initialize the specific Spi unit with all configuration
* parameters like Baud Rate, CS, Clock polarity, etc.
*/
/*================================================================================================*/
void Spi_Ipw_Init(Spi_HWUnitType HWUnit, Spi_StatusType *pStatus)
{
    Spi_DWspi_Init(HWUnit, pStatus);
}

/*================================================================================================*/
/**
* This function performs the de-initialization of a specific peripheral unit.
* This function de-initializes all configured values
*
*/
/*================================================================================================*/
void Spi_Ipw_DeInit(Spi_HWUnitType HWUnit)
{
    Spi_DWspi_DeInit(HWUnit);
}

/*================================================================================================*/
/**
*	 This function performs the synchronous transmission for a sequence.
*/
/*================================================================================================*/
#if ( (SPI_LEVEL_DELIVERED == LEVEL2) || (SPI_LEVEL_DELIVERED == LEVEL0) )
Std_ReturnType Spi_Ipw_SyncTransmit(Spi_SequenceType Sequence)
{
    Std_ReturnType Ipw_Status = (Std_ReturnType)E_NOT_OK;
    Ipw_Status = Spi_DWspi_SyncTransmit(Sequence);
    return Ipw_Status;
}
#endif /* #if ( (SPI_LEVEL_DELIVERED == LEVEL2) || (SPI_LEVEL_DELIVERED == LEVEL0) ) */

/*================================================================================================*/
/**
* @brief   Job Transfer functions.
*/
/*================================================================================================*/
#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
void Spi_Ipw_JobTransfer(Spi_JobConfigType *pcJobConfig)
{
    Spi_DWspi_JobTransfer(pcJobConfig);
}
#endif

/*================================================================================================*/
/**
* @brief   IRQ configure functions.
*/
/*================================================================================================*/
#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
void Spi_Ipw_IrqConfig(Spi_HWUnitType HWUnit, Spi_AsyncModeType AsyncMode)
{
    Spi_DWspi_IrqConfig(HWUnit, AsyncMode);
}
#endif

/*================================================================================================*/
/**
* IRQ polling functions.
* Configures DMA unit to detect received data via
*		   interrupt or by polling a bit in the IER register.
*/
/*================================================================================================*/
#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
void Spi_Ipw_IrqPoll(Spi_HWUnitType HWUnit)
{
    Spi_DWspi_IrqPoll(HWUnit);
}
#endif

/*================================================================================================*/
/**
*
* This function is used to request the cancelation of the given sequence for Slave and stop sequence immediately.
*/
/*================================================================================================*/
#if ((SPI_CANCEL_API == STD_ON) && (SPI_SLAVE_SUPPORT == STD_ON))
void Spi_Ipw_SlaveCancel(Spi_SequenceType Sequence)
{
    Spi_DWspi_SlaveCancel(Sequence);
}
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
/** @} */
