/**
*	  @file    Icu_ExtIrq_Types.h
*	  @version 1.0.0
*
*	  @brief   AUTOSAR Icu - ExtIrq low level driver exported structures.
*	  @details Interface between the high level driver (Autosar dependent) and the low level driver(platform dependent).
*
*	  *		@addtogroup ICU_MODULE
*	  @{
*/
/*==================================================================================================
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
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef ICU_EXTIRQ_TYPES
#define ICU_EXTIRQ_TYPES


#ifdef __cplusplus
extern "C"
{
#endif

/*==================================================================================================
*								 SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ICU_EXTIRQ_TYPES_VENDOR_ID					 212
#define ICU_EXTIRQ_TYPES_MODULE_ID					 122
#define ICU_EXTIRQ_TYPES_AR_RELEASE_MAJOR_VERSION	 4
#define ICU_EXTIRQ_TYPES_AR_RELEASE_MINOR_VERSION	 4
#define ICU_EXTIRQ_TYPES_AR_RELEASE_REVISION_VERSION 0
#define ICU_EXTIRQ_TYPES_SW_MAJOR_VERSION			 1
#define ICU_EXTIRQ_TYPES_SW_MINOR_VERSION			 0
#define ICU_EXTIRQ_TYPES_SW_PATCH_VERSION			 3
/**@}*/


/*==================================================================================================
*										FILE VERSION CHECKS
==================================================================================================*/


/*==================================================================================================
*											 CONSTANTS
==================================================================================================*/

/*==================================================================================================
*								   GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*										 DEFINES AND MACROS
==================================================================================================*/

/**@}*/
/*==================================================================================================
*											   ENUMS
==================================================================================================*/

/*==================================================================================================
*								   STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
typedef uint16  Icu_ExtIrq_ChannelType;

typedef enum
{
	E_EXTIRQ_TYPE_EDGE_FALLING = 0U,
	E_EXTIRQ_TYPE_EDGE_RISING,
	E_EXTIRQ_TYPE_EDGE_DOUBLE,
	E_EXTIRQ_TYPE_LEVEL_HIGH,
	E_EXTIRQ_TYPE_LEVEL_LOW,
	E_EXTIRQ_TYPE_LEVEL_MAX
} Icu_ExtIrq_IrqType;

typedef struct
{
	/** @brief Assigned ExtIrq channel id*/
	Icu_ExtIrq_ChannelType nHwChannel;
	/** @brief If used for wakeup */
	boolean bIcuWakeupEn;
	/** @brief Port index which used for external irq */
	uint32 nIcuPortIdx;
	/** @brief Icu channel index */
	uint32 nIcuChannelIdx;
} Icu_ExtIrq_ChannelConfigType;

/**
* @brief	  ExtIrq IP specific configuration structure type
*/
typedef struct
{
	/** @brief Number of ExtIrq channels in the Icu configuration */
	Icu_ExtIrq_ChannelType nNumChannels;
	/** @brief Pointer to the configured channels for ExtIrq */
	Icu_ExtIrq_ChannelConfigType (*pChannelsConfig)[];
} Icu_ExtIrq_IpConfigType;
/*==================================================================================================
*									   FUNCTION PROTOTYPES
==================================================================================================*/


#ifdef __cplusplus
}
#endif

#endif	/* ICU_EXTIRQ_TYPES */
/** @} */

