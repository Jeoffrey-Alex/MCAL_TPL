/**
*	@file	 Spi_DWspi_Irq.c
*	@implements		Spi_DWspi_Irq.c_Artifact
*	@version 1.0.0
*
*	@brief	 AUTOSAR Spi - Post-Build(PB) configuration file.
*	@details Generated Post-Build(PB) configuration file.
*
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
* @section Spi_DWspi_Irq_c_REF_1
* Violates MISRA 2004 Advisory Rule 19.1,
* #include statements in a file should only be preceded by other preprocessor directives or comments.
* AUTOSAR imposes the specification of the sections in which certain parts of the driver must be placed.
*
* @section Spi_DWspi_Irq_c_REF_2
* Violates MISRA 2004 Required Rule 19.15,
* Precautions shall be taken in order to prevent the contents of a header file being included twice.
* This comes from the order of includes in the .c file and from include dependencies. As a safe
* approach, any file must include all its dependencies. Header files are already protected against
* double inclusions. The inclusion of Spi_MemMap.h is as per Autosar requirement MEMMAP003.
*
* @section Spi_DWspi_Irq_c_REF_4
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure that 31
* character signifiance and case sensitivity are
* supported for external identifiers.
* This violation is due to the requirement that requests to have a file version check.
*
* @section Spi_DWspi_Irq_c_REF_5
* Violates MISRA 2004 Required Rule 11.1, Conversions shall not be performed between a pointer
* to a function
* and any type other than an integral type.
* This violation can not be avoided because it appears when addressing memory mapped registers
* or other hardware specific features.
*
* @section Spi_DWspi_Irq_c_REF_8
* Violates MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or functions
* at file scope shall
* have internal linkage unless external linkage is required.
* State variables may be used by LLD layer.
*/

/*==================================================================================================
*										 INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

#include "Spi.h"
#include "Spi_Irq.h"
#include "Spi_DWSPI.h"
/*
* @violates @ref Spi_DWspi_Irq_c_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
#include "Mcal.h"

/*==================================================================================================
*										SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*
* @violates @ref Spi_DWspi_Irq_c_REF_4 The compiler/linker shall be checked to ensure that 31 character
* signifiance and case sensitivity are supported for external identifiers.
*/

#define SPI_MODULE_ID_IRQ_C						 83
#define SPI_VENDOR_ID_IRQ_C						 212
#define SPI_AR_RELEASE_MAJOR_VERSION_IRQ_C		 4
#define SPI_AR_RELEASE_MINOR_VERSION_IRQ_C		 4
#define SPI_AR_RELEASE_REVISION_VERSION_IRQ_C	 0
#define SPI_SW_MAJOR_VERSION_IRQ_C				 1
#define SPI_SW_MINOR_VERSION_IRQ_C				 0
#define SPI_SW_PATCH_VERSION_IRQ_C				 7

/*==================================================================================================
*									  FILE VERSION CHECKS
==================================================================================================*/
/* Check if this header file and Spi.h are of the same vendor */
#if (SPI_VENDOR_ID_IRQ_C != SPI_VENDOR_ID)
    #error "Spi_DWSPI_Irq.C and Spi.h have different vendor ids"
#endif
#if (SPI_MODULE_ID_IRQ_C != SPI_MODULE_ID)
    #error "Spi_DWSPI_Irq.c and Spi.h have different module ids"
#endif
#if (( SPI_AR_RELEASE_MAJOR_VERSION_IRQ_C    != SPI_AR_RELEASE_MAJOR_VERSION) || \
     ( SPI_AR_RELEASE_MINOR_VERSION_IRQ_C    != SPI_AR_RELEASE_MINOR_VERSION) || \
     ( SPI_AR_RELEASE_REVISION_VERSION_IRQ_C != SPI_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Spi_DWSPI_Irq.c and Spi.h are different"
#endif
#if (( SPI_SW_MAJOR_VERSION_IRQ_C != SPI_SW_MAJOR_VERSION) || \
     ( SPI_SW_MINOR_VERSION_IRQ_C != SPI_SW_MINOR_VERSION) || \
     ( SPI_SW_PATCH_VERSION_IRQ_C != SPI_SW_PATCH_VERSION))
#error "Software Version Numbers of Spi_DWSPI_Irq.c and Spi.h are different"
#endif

/* Check if this header file and Spi_Irq.h are of the same vendor */
#if (SPI_VENDOR_ID_IRQ_C != SPI_VENDOR_ID_IRQ_H)
    #error "Spi_DWSPI_Irq.C and Spi_Irq.h have different vendor ids"
#endif
#if (SPI_MODULE_ID_IRQ_C != SPI_MODULE_ID_IRQ_H)
    #error "Spi_DWSPI_Irq.c and Spi_Irq.h have different module ids"
#endif
#if (( SPI_AR_RELEASE_MAJOR_VERSION_IRQ_C    != SPI_AR_RELEASE_MAJOR_VERSION_IRQ_H) || \
     ( SPI_AR_RELEASE_MINOR_VERSION_IRQ_C    != SPI_AR_RELEASE_MINOR_VERSION_IRQ_H) || \
     ( SPI_AR_RELEASE_REVISION_VERSION_IRQ_C != SPI_AR_RELEASE_REVISION_VERSION_IRQ_H))
#error "AutoSar Version Numbers of Spi_DWSPI_Irq.c and Spi_Irq.h are different"
#endif
#if (( SPI_SW_MAJOR_VERSION_IRQ_C != SPI_SW_MAJOR_VERSION_IRQ_H) || \
     ( SPI_SW_MINOR_VERSION_IRQ_C != SPI_SW_MINOR_VERSION_IRQ_H) || \
     ( SPI_SW_PATCH_VERSION_IRQ_C != SPI_SW_PATCH_VERSION_IRQ_H))
#error "Software Version Numbers of Spi_DWSPI_Irq.c and Spi_Irq.h are different"
#endif

/* Check if this header file and Spi_DWSPI.h are of the same vendor */
#if (SPI_VENDOR_ID_IRQ_C != SPI_VENDOR_ID_DWSPI)
    #error "Spi_DWSPI_Irq.c and Spi_DWSPI.h have different vendor ids"
#endif
#if (SPI_MODULE_ID_IRQ_C != SPI_MODULE_ID_DWSPI)
    #error "Spi_DWSPI_Irq.c and Spi_DWSPI.h have different module ids"
#endif
#if (( SPI_AR_RELEASE_MAJOR_VERSION_IRQ_C    != SPI_AR_RELEASE_MAJOR_VERSION_DWSPI) || \
     ( SPI_AR_RELEASE_MINOR_VERSION_IRQ_C    != SPI_AR_RELEASE_MINOR_VERSION_DWSPI) || \
     ( SPI_AR_RELEASE_REVISION_VERSION_IRQ_C != SPI_AR_RELEASE_REVISION_VERSION_DWSPI))
#error "AutoSar Version Numbers of Spi_DWSPI_Irq.c and Spi_DWSPI.h are different"
#endif
#if (( SPI_SW_MAJOR_VERSION_IRQ_C != SPI_SW_MAJOR_VERSION_DWSPI) || \
     ( SPI_SW_MINOR_VERSION_IRQ_C != SPI_SW_MINOR_VERSION_DWSPI) || \
     ( SPI_SW_PATCH_VERSION_IRQ_C != SPI_SW_PATCH_VERSION_DWSPI))
#error "Software Version Numbers of Spi_DWSPI_Irq.c and Spi_DWSPI.h are different"
#endif

/* Check if this header file and Mcal.h are of the same vendor */
#if (SPI_VENDOR_ID_IRQ_C != MCAL_VENDOR_ID)
    #error "Spi_DWSPI_Irq.c and Mcal.h have different vendor ids"
#endif

#if (( SPI_AR_RELEASE_MAJOR_VERSION_IRQ_C    != MCAL_AR_RELEASE_MAJOR_VERSION) || \
     ( SPI_AR_RELEASE_MINOR_VERSION_IRQ_C    != MCAL_AR_RELEASE_MINOR_VERSION) || \
     ( SPI_AR_RELEASE_REVISION_VERSION_IRQ_C != MCAL_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Spi_DWSPI_Irq.c and Mcal.h are different"
#endif

/*==================================================================================================
*						  LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*										LOCAL MACROS
==================================================================================================*/


/*==================================================================================================
*									   LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*									   LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*									   GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*									   GLOBAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*								   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*									   LOCAL FUNCTIONS
==================================================================================================*/
#define SPI_START_SEC_CODE
/*
* @violates @ref Spi_DWspi_Irq_c_REF_1 #include statements in a file should only be preceded
*		 by other preprocessor directives or comments.
* @violates @ref Spi_DWspi_Irq_c_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
 #include "Spi_MemMap.h"

/*==================================================================================================
*									   GLOBAL FUNCTIONS
==================================================================================================*/

/*================================================================================================*/
#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
/*================================================================================================*/
/**
* @brief   This function is the end-of-queue Rx ISR for the SPI 0.
* @details Non-AutoSar support function used by interrupt service
*		   routine of the end-of-queue Rx for SPI 0
*
* @pre Pre-compile parameter SPI_LEVEL_DELIVERED shall be LEVEL1 or LEVEL2.
* @pre Pre-compile parameter SPI_0_ENABLED shall be STD_ON.
*
*/
/*================================================================================================*/
#ifdef SPI_0_ENABLED
    #if (SPI_0_ENABLED == STD_ON)
/*
* @violates @ref Spi_DWspi_Irq_c_REF_8 All declarations and definitions of objects or
* functions at file scope shall have internal linkage unless external linkage is required.
*/
ISR(Spi_DWspi_IsrTCF_SPI_0)
{
    (void)dw_spi_transfer_irq_handler(DWSPI_HWUNIT2DWSPI(SPI_0_HWUNIT));
}
    #endif
#endif
/*================================================================================================*/
/**
* @brief   This function is the end-of-queue Rx ISR for the SPI 1.
* @details Non-AutoSar support function used by interrupt service
*		   routine of the end-of-queue Rx for SPI 1
*
* @pre Pre-compile parameter SPI_LEVEL_DELIVERED shall be LEVEL1 or LEVEL2.
* @pre Pre-compile parameter SPI_1_ENABLED shall be STD_ON.
*
*/
/*================================================================================================*/
#ifdef SPI_1_ENABLED
    #if (SPI_1_ENABLED == STD_ON)
/*
* @violates @ref Spi_DWspi_Irq_c_REF_8 All declarations and definitions of objects or
* functions at file scope shall have internal linkage unless external linkage is required.
*/
ISR(Spi_DWspi_IsrTCF_SPI_1)
{
    (void)dw_spi_transfer_irq_handler(DWSPI_HWUNIT2DWSPI(SPI_1_HWUNIT));
}
    #endif
#endif
/*================================================================================================*/
/**
* @brief   This function is the end-of-queue Rx ISR for the SPI 2.
* @details Non-AutoSar support function used by interrupt service
*		   routine of the end-of-queue Rx for SPI 2
*
* @pre Pre-compile parameter SPI_LEVEL_DELIVERED shall be LEVEL1 or LEVEL2.
* @pre Pre-compile parameter SPI_2_ENABLED shall be STD_ON.
*
*/
/*================================================================================================*/
#ifdef SPI_2_ENABLED
    #if (SPI_2_ENABLED == STD_ON)
/*
* @violates @ref Spi_DWspi_Irq_c_REF_8 All declarations and definitions of objects or
* functions at file scope shall have internal linkage unless external linkage is required.
*/
ISR(Spi_DWspi_IsrTCF_SPI_2)
{
    (void)dw_spi_transfer_irq_handler(DWSPI_HWUNIT2DWSPI(SPI_2_HWUNIT));
}
    #endif
#endif
/*================================================================================================*/
/**
* @brief   This function is the end-of-queue Rx ISR for the SPI 3.
* @details Non-AutoSar support function used by interrupt service
*		   routine of the end-of-queue Rx for SPI 3
*
* @pre Pre-compile parameter SPI_LEVEL_DELIVERED shall be LEVEL1 or LEVEL2.
* @pre Pre-compile parameter SPI_3_ENABLED shall be STD_ON.
*
*/
/*================================================================================================*/
#ifdef SPI_3_ENABLED
    #if (SPI_3_ENABLED == STD_ON)
/*
* @violates @ref Spi_DWspi_Irq_c_REF_8 All declarations and definitions of objects or
* functions at file scope shall have internal linkage unless external linkage is required.
*/
ISR(Spi_DWspi_IsrTCF_SPI_3)
{
    (void)dw_spi_transfer_irq_handler(DWSPI_HWUNIT2DWSPI(SPI_3_HWUNIT));
}
    #endif
#endif
/*================================================================================================*/
/**
* @brief   This function is the end-of-queue Rx ISR for the SPI 4.
* @details Non-AutoSar support function used by interrupt service
*		   routine of the end-of-queue Rx for SPI 4
*
* @pre Pre-compile parameter SPI_LEVEL_DELIVERED shall be LEVEL1 or LEVEL2.
* @pre Pre-compile parameter SPI_4_ENABLED shall be STD_ON.
*
*/
/*================================================================================================*/
#ifdef SPI_4_ENABLED
    #if (SPI_4_ENABLED == STD_ON)
/*
* @violates @ref Spi_DWspi_Irq_c_REF_8 All declarations and definitions of objects or
* functions at file scope shall have internal linkage unless external linkage is required.
*/
ISR(Spi_DWspi_IsrTCF_SPI_4)
{
    (void)dw_spi_transfer_irq_handler(DWSPI_HWUNIT2DWSPI(SPI_4_HWUNIT));
}
    #endif
#endif
/*================================================================================================*/
/**
* @brief   This function is the end-of-queue Rx ISR for the SPI 5.
* @details Non-AutoSar support function used by interrupt service
*		   routine of the end-of-queue Rx for SPI 5
*
* @pre Pre-compile parameter SPI_LEVEL_DELIVERED shall be LEVEL1 or LEVEL2.
* @pre Pre-compile parameter SPI_5_ENABLED shall be STD_ON.
*
*/
/*================================================================================================*/
#ifdef SPI_5_ENABLED
    #if (SPI_5_ENABLED == STD_ON)
/*
* @violates @ref Spi_DWspi_Irq_c_REF_8 All declarations and definitions of objects or
* functions at file scope shall have internal linkage unless external linkage is required.
*/
ISR(Spi_DWspi_IsrTCF_SPI_5)
{
    (void)dw_spi_transfer_irq_handler(DWSPI_HWUNIT2DWSPI(SPI_5_HWUNIT));
}
        #endif
    #endif
#endif /* End SPI_LEVEL_DELIVERED */
/*================================================================================================*/
#define SPI_STOP_SEC_CODE
/*
* @violates @ref Spi_DWspi_Irq_c_REF_1 #include statements in a file should only be preceded
*		 by other preprocessor directives or comments.
* @violates @ref Spi_DWspi_Irq_c_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
 #include "Spi_MemMap.h"

#ifdef __cplusplus
}
#endif

/** @} */
