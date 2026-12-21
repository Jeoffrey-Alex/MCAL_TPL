/**
*	  @version 1.0.0
*
*	  @brief   AUTOSAR Icu - Ecap source file support for ICU driver.
*	  @details Ecap source file, containing the variables and functions that are exported by the driver.
*
*	  @addtogroup ICU_MODULE
*	  @{
*/
/*==================================================================================================
*	  Project			  : AUTOSAR 4.4 MCAL
*	  Platform			  : M57
*	  Peripheral		  : Ecap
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


/**
* @page misra_violations MISRA-C:2004 violations
*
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
#include "Icu_Cfg.h"
#include "Icu_Ipw_Types.h"
#include "Icu_Ecap.h"
#include "Mcal.h"
/*==================================================================================================
*								 SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/**
* @{
* @brief		  Source file version information
* */
#define ICU_ECAP_IRQ_VENDOR_ID_C					212
#define ICU_ECAP_IRQ_MODULE_ID_C					122
#define ICU_ECAP_IRQ_AR_RELEASE_MAJOR_VERSION_C		4
#define ICU_ECAP_IRQ_AR_RELEASE_MINOR_VERSION_C		4
#define ICU_ECAP_IRQ_AR_RELEASE_REVISION_VERSION_C	0
#define ICU_ECAP_IRQ_SW_MAJOR_VERSION_C				1
#define ICU_ECAP_IRQ_SW_MINOR_VERSION_C				0
#define ICU_ECAP_IRQ_SW_PATCH_VERSION_C				3
/**@}*/

/*==================================================================================================
*										FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Icu_Cfg.h file are of the same version */
#if (ICU_ECAP_IRQ_VENDOR_ID_C != ICU_VENDOR_ID_CFG)
    #error "Icu_Ecap_Irq.c and Icu_Cfg.h have different vendor ids"
#endif
#if (ICU_ECAP_IRQ_MODULE_ID_C != ICU_MODULE_ID_CFG)
    #error "Icu_Ecap_Irq.c and Icu_Cfg.h have different module ids"
#endif
#if ((ICU_ECAP_IRQ_AR_RELEASE_MAJOR_VERSION_C    != ICU_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (ICU_ECAP_IRQ_AR_RELEASE_MINOR_VERSION_C    != ICU_AR_RELEASE_MINOR_VERSION_CFG) || \
     (ICU_ECAP_IRQ_AR_RELEASE_REVISION_VERSION_C != ICU_AR_RELEASE_REVISION_VERSION_CFG))
    #error "AutoSar Version Numbers of Icu_Ecap_Irq.c and Icu_Cfg.h are different"
#endif
#if ((ICU_ECAP_IRQ_SW_MAJOR_VERSION_C != ICU_SW_MAJOR_VERSION_CFG) || \
     (ICU_ECAP_IRQ_SW_MINOR_VERSION_C != ICU_SW_MINOR_VERSION_CFG) || \
     (ICU_ECAP_IRQ_SW_PATCH_VERSION_C != ICU_SW_PATCH_VERSION_CFG))
    #error "Software Version Numbers of Icu_Ecap_Irq.c and Icu_Cfg.h are different"
#endif

/* Check if current file and Icu_Ipw_Types.h file are of the same version */
#if (ICU_ECAP_IRQ_VENDOR_ID_C != ICU_IPW_TYPES_VENDOR_ID)
    #error "Icu_Ecap_Irq.c and Icu_Ipw_Types.h have different vendor ids"
#endif
#if (ICU_ECAP_IRQ_MODULE_ID_C != ICU_IPW_TYPES_MODULE_ID)
    #error "Icu_Ecap_Irq.c and Icu_Ipw_Types.h have different module ids"
#endif
#if ((ICU_ECAP_IRQ_AR_RELEASE_MAJOR_VERSION_C    != ICU_IPW_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_ECAP_IRQ_AR_RELEASE_MINOR_VERSION_C    != ICU_IPW_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (ICU_ECAP_IRQ_AR_RELEASE_REVISION_VERSION_C != ICU_IPW_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu_Ecap_Irq.c and Icu_Ipw_Types.h are different"
#endif
#if ((ICU_ECAP_IRQ_SW_MAJOR_VERSION_C != ICU_IPW_TYPES_SW_MAJOR_VERSION) || \
     (ICU_ECAP_IRQ_SW_MINOR_VERSION_C != ICU_IPW_TYPES_SW_MINOR_VERSION) || \
     (ICU_ECAP_IRQ_SW_PATCH_VERSION_C != ICU_IPW_TYPES_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu_Ecap_Irq.c and Icu_Ipw_Types.h are different"
#endif

/* Check if current file and Icu_Ecap.h file are of the same version */
#if (ICU_ECAP_IRQ_VENDOR_ID_C != ICU_ECAP_VENDOR_ID)
    #error "Icu_Ecap_Irq.c and Icu_Ecap.h have different vendor ids"
#endif
#if (ICU_ECAP_IRQ_MODULE_ID_C != ICU_ECAP_MODULE_ID)
    #error "Icu_Ecap_Irq.c and Icu_Ecap.h have different module ids"
#endif
#if ((ICU_ECAP_IRQ_AR_RELEASE_MAJOR_VERSION_C    != ICU_ECAP_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_ECAP_IRQ_AR_RELEASE_MINOR_VERSION_C    != ICU_ECAP_AR_RELEASE_MINOR_VERSION) || \
     (ICU_ECAP_IRQ_AR_RELEASE_REVISION_VERSION_C != ICU_ECAP_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu_Ecap_Irq.c and Icu_Ecap.h are different"
#endif
#if ((ICU_ECAP_IRQ_SW_MAJOR_VERSION_C != ICU_ECAP_SW_MAJOR_VERSION) || \
     (ICU_ECAP_IRQ_SW_MINOR_VERSION_C != ICU_ECAP_SW_MINOR_VERSION) || \
     (ICU_ECAP_IRQ_SW_PATCH_VERSION_C != ICU_ECAP_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu_Ecap_Irq.c and Icu_Ecap.h are different"
#endif

/*==================================================================================================
*							LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*										LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*										 LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*										 LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*										 GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*										 GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*									 LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#if (ICU_ECAP_EN == STD_ON)
ISR(Icu_AxeraEcap_Isr);
#endif

/*==================================================================================================
*										 LOCAL FUNCTIONS
==================================================================================================*/
#define ICU_START_SEC_CODE
#include "Icu_MemMap.h"

/*==================================================================================================
*										 GLOBAL FUNCTIONS
==================================================================================================*/

/*================================================================================================*/
/**
* @brief	 Interrupt handler
* @details	 Process the interrupt
*
* @isr
*
* *
*/
/*================================================================================================*/
#if (ICU_ECAP_EN == STD_ON)
ISR(Icu_AxeraEcap_Isr)
{
	Icu_AxeraEcap_IrqHandle();
}
#endif

#define ICU_STOP_SEC_CODE
#include "Icu_MemMap.h"


#ifdef __cplusplus
}
#endif
/** @} */
