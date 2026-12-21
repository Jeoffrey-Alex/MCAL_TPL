/**
* @file    Port_Ipw.h
*
* @version 1.0.1
* @brief   AUTOSAR Port - PORT driver low level driver interface.
* @details Interface between the high level driver (Autosar dependent) and the low level driver(IP dependent).
*          It is platform specific.
*
* @addtogroup  Port
* @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Port PinMux
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifndef PORT_IPW_H
#define PORT_IPW_H

#ifdef __cplusplus
extern "C"{
#endif

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Port_Pmux.h"

/*=================================================================================================
*                              SOURCE FILE VERSION INFORMATION
=================================================================================================*/

/**
* @brief Parameters that shall be published within the Port driver header file and also in the
*        module's description file.
*
*/
#define PORT_VENDOR_ID_IPW_H                    212
/** @violates @ref PORT_IPW_H_REF_1 MISRA 2004 Rule 1.4, The used compilers use more than 31 chars for identifiers */
#define PORT_AR_RELEASE_MAJOR_VERSION_IPW_H     4
/** @violates @ref PORT_IPW_H_REF_1 MISRA 2004 Rule 1.4, The used compilers use more than 31 chars for identifiers */
#define PORT_AR_RELEASE_MINOR_VERSION_IPW_H     4
/** @violates @ref PORT_IPW_H_REF_1 MISRA 2004 Rule 1.4, The used compilers use more than 31 chars for identifiers */
#define PORT_AR_RELEASE_REVISION_VERSION_IPW_H  0

#define PORT_SW_MAJOR_VERSION_IPW_H             1
#define PORT_SW_MINOR_VERSION_IPW_H             0
#define PORT_SW_PATCH_VERSION_IPW_H             1

/*=================================================================================================
*                                     FILE VERSION CHECKS
=================================================================================================*/

/* Check if Port_Ipw.h and Port_Pmux.h file are of the same vendor */
#if (PORT_VENDOR_ID_IPW_H != PORT_PMUX_VENDOR_ID_H)
    #error "Port_Ipw.h and Port_Pmux.h have different vendor ids"
#endif

/* Check if Port_Ipw.h and Port_Pmux.h file are of the same Autosar version */
#if ((PORT_AR_RELEASE_MAJOR_VERSION_IPW_H    != PORT_PMUX_AR_RELEASE_MAJOR_VERSION_H) || \
     (PORT_AR_RELEASE_MINOR_VERSION_IPW_H    != PORT_PMUX_AR_RELEASE_MINOR_VERSION_H) || \
     (PORT_AR_RELEASE_REVISION_VERSION_IPW_H != PORT_PMUX_AR_RELEASE_REVISION_VERSION_H) \
    )
   #error "AutoSar Version Numbers of Port_Ipw.h and Port_Pmux.h are different"
#endif

/* Check if Port_Ipw.h and Port_Pmux.h file are of the same software version */
#if ((PORT_SW_MAJOR_VERSION_IPW_H != PORT_PMUX_SW_MAJOR_VERSION_H) || \
     (PORT_SW_MINOR_VERSION_IPW_H != PORT_PMUX_SW_MINOR_VERSION_H) || \
     (PORT_SW_PATCH_VERSION_IPW_H != PORT_PMUX_SW_PATCH_VERSION_H)    \
    )
   #error "Software Version Numbers of Port_Ipw.h and Port_Pmux.h are different"
#endif

/*=================================================================================================
*                                          CONSTANTS
=================================================================================================*/

/*=================================================================================================
*                                      DEFINES AND MACROS
=================================================================================================*/


/**
* @brief  Mapping between low level layer and high level layer for Port_Ipw_Init function.
*/
#define Port_Ipw_Init                               (Port_Pmux_Init)

#if (STD_ON == PORT_SET_PIN_DIRECTION_API)
/**
* @brief  Mapping between low level layer and high level layer for Port_Ipw_SetPinDirection.
*/
#define Port_Ipw_SetPinDirection                    (Port_Pmux_SetPinDirection)

#endif /* (STD_ON == PORT_SET_PIN_DIRECTION_API) */

/**
* @brief  Mapping between low level layer and high level layer for Port_Ipw_RefreshPortDirection function.
*/
#define Port_Ipw_RefreshPortDirection               (Port_Pmux_RefreshPortDirection)

/*=================================================================================================
*                                             ENUMS
=================================================================================================*/


/*=================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
=================================================================================================*/


/*=================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
=================================================================================================*/


/*=================================================================================================
*                                     FUNCTION PROTOTYPES
=================================================================================================*/

/* Allocate defined section for PORT code */
#define PORT_START_SEC_CODE
/**
* @violates @ref PORT_IPW_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Port_MemMap.h"

#if (STD_ON == PORT_SET_PIN_MODE_API)
/**
* Sets the port pin mode.
*/
Std_ReturnType Port_Ipw_SetPinMode(Port_PinType PinIndex, Port_PinModeType PinMode, const Port_ConfigType *pConfigPtr);
#endif /* (STD_ON == PORT_SET_PIN_MODE_API) */

#define PORT_STOP_SEC_CODE
/**
* @violates @ref PORT_IPW_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Port_MemMap.h"


#ifdef __cplusplus
}
#endif

#endif /*PORT_IPW_H*/
/** @} */

