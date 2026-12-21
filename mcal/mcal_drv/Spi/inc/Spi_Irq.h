/**
*	@file	 Spi_DWspi_Irq.h
*	@implements		Spi_DWspi_Irq.h_Artifact
*	@version 1.0.0
*
*	@brief	 AUTOSAR Spi - header file.
*	@details DWSPI-Irq header file.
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
#ifndef SPI_IRQ_H
#define SPI_IRQ_H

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

//#include "Spi.h"
//#include "Spi_DWSPI.h"
/*
* @violates @ref Spi_DWspi_Irq_c_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
#include "Mcal.h"

/*==================================================================================================
*										SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define SPI_MODULE_ID_IRQ_H						 83
#define SPI_VENDOR_ID_IRQ_H						 212
#define SPI_AR_RELEASE_MAJOR_VERSION_IRQ_H		 4
#define SPI_AR_RELEASE_MINOR_VERSION_IRQ_H		 4
#define SPI_AR_RELEASE_REVISION_VERSION_IRQ_H	 0
#define SPI_SW_MAJOR_VERSION_IRQ_H				 1
#define SPI_SW_MINOR_VERSION_IRQ_H				 0
#define SPI_SW_PATCH_VERSION_IRQ_H				 7

/*==================================================================================================
*									  FILE VERSION CHECKS
==================================================================================================*/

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
/**
* @brief   This function is the DMA Rx notification for the DWSPI 0.
* @details Non-AutoSar support function used by MCL interrupt service routine
            for the DMA Rx for DWSPI 0
*
* @pre Pre-compile parameter SPI_LEVEL_DELIVERED shall be LEVEL1 or LEVEL2.
* @pre Pre-compile parameter DWSPI_0_ENABLED shall be STD_ON.
*
*/
/*================================================================================================*/
#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
    #if (SPI_DMA_USED == STD_ON)
/*================================================================================================*/
/**
* @brief   This function is the DMA Rx notification for the SPI 0.
* @details Non-AutoSar support function used by MCL interrupt service routine
            for the DMA Rx for SPI 0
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
void Spi_DWspi_IsrRxDma_SPI_0(void);
    #endif
#endif
/*================================================================================================*/
/**
* @brief   This function is the DMA Rx notification for the SPI 1.
* @details Non-AutoSar support function used by MCL interrupt service routine
            for the DMA Rx for SPI 1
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
void Spi_DWspi_IsrRxDma_SPI_1(void);
    #endif
#endif
/*================================================================================================*/
/**
* @brief   This function is the DMA Rx notification for the SPI 2.
* @details Non-AutoSar support function used by MCL interrupt service routine
            for the DMA Rx for SPI 2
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
void Spi_DWspi_IsrRxDma_SPI_2(void);
#endif
#endif
/*================================================================================================*/
/**
* @brief   This function is the DMA Rx notification for the SPI 3.
* @details Non-AutoSar support function used by MCL interrupt service routine
            for the DMA Rx for SPI 3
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
void Spi_DWspi_IsrRxDma_SPI_3(void);
    #endif
#endif
/*================================================================================================*/
/**
* @brief   This function is the DMA Rx notification for the SPI 4.
* @details Non-AutoSar support function used by MCL interrupt service routine
            for the DMA Rx for SPI 4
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
void Spi_DWspi_IsrRxDma_SPI_4(void);
    #endif
#endif
/*================================================================================================*/
/**
* @brief   This function is the DMA Rx notification for the SPI 5.
* @details Non-AutoSar support function used by MCL interrupt service routine
            for the DMA Rx for SPI 5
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
void Spi_DWspi_IsrRxDma_SPI_5(void);
        #endif
    #endif
#endif /* End SPI_DMA_USED */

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
ISR(Spi_DWspi_IsrTCF_SPI_0);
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
ISR(Spi_DWspi_IsrTCF_SPI_1);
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
ISR(Spi_DWspi_IsrTCF_SPI_2);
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
ISR(Spi_DWspi_IsrTCF_SPI_3);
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
ISR(Spi_DWspi_IsrTCF_SPI_4);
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
ISR(Spi_DWspi_IsrTCF_SPI_5);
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

#endif /* SPI_IRQ_H */

/** @} */
