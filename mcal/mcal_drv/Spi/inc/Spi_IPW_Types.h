/**
*	@file	 Spi_IPW_Types.h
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

#ifndef SPI_IPW_TYPES_H
#define SPI_IPW_TYPES_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters.
*
*/

/*==================================================================================================
*										 INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
*								SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define SPI_IPW_TYPES_MODULE_ID						  83
#define SPI_IPW_TYPES_VENDOR_ID						  212
#define SPI_IPW_TYPES_AR_RELEASE_MAJOR_VERSION		  4
#define SPI_IPW_TYPES_AR_RELEASE_MINOR_VERSION		  4
#define SPI_IPW_TYPES_AR_RELEASE_REVISION_VERSION	  0
#define SPI_IPW_TYPES_SW_MAJOR_VERSION				  1
#define SPI_IPW_TYPES_SW_MINOR_VERSION				  0
#define SPI_IPW_TYPES_SW_PATCH_VERSION				  7

/*==================================================================================================
*									  FILE VERSION CHECKS
==================================================================================================*/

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

/**
* @brief Internal structure used to manage the channel attributes.
*/
typedef struct
{
    uint32 u32BitsPerWord;	/* bits per word:8/16/32 */
    boolean bMSB;			/* LSB or MSB */
    boolean bFlip;			/* Flip AB->BA or ABCD->DCBA */
} Spi_Ipw_ChannelAttributesConfigType;

/**
* @brief Internal structure used to manage the DWSPI unit attributes.
*/
typedef struct
{
    boolean bCsViaGpio;			/**< @brief Device CS via gpio. */
    uint32 u32CsIdlePolarity;	/**< @brief Device CS idle polarity. */
    uint32 u32CsGpioGroup;		/**< @brief Device CS gpio group. */
    uint32 u32CsOffset;			/**< @brief Device CS gpio offset. */

    uint32 u32CPOL;				/**< @brief Device SCPOL. */
    uint32 u32CPHA;				/**< @brief Device SCPHA. */
    uint32 u32RATE;				/**< @brief Device rate. */
} Spi_Ipw_DeviceAttributesConfigType;

/**
* @brief Internal structure used to manage LLD attributes.
*/
typedef struct
{
    /**< @brief Array of configuration channel attributes. */
    const Spi_Ipw_ChannelAttributesConfigType *pcChannelAttributesConfig;
    /**< @brief Array of DWSPI units attributes. */
    const Spi_Ipw_DeviceAttributesConfigType *pcDeviceAttributesConfig;
} Spi_Ipw_AttributesConfigType;

/*==================================================================================================
*								 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*									 FUNCTION PROTOTYPES
==================================================================================================*/


#ifdef __cplusplus
}
#endif

#endif /*SPI_IPW_TYPES_H*/

/** @} */
