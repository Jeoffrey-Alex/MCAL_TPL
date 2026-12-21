/**
* @file    Port_Pmux.h
* @version 1.0.1
*
* @brief   AUTOSAR Port - Pmux low level IP driver interface.
* @details API of the Pmux low level IP driver.
*
* @addtogroup Pmux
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

#ifndef PORT_PMUX_H
#define PORT_PMUX_H

#ifdef __cplusplus
extern "C"
{
#endif

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Std_Types.h"
#include "Port_Cfg.h"


/*=================================================================================================
*                               SOURCE FILE VERSION INFORMATION
=================================================================================================*/
/*
 * @brief Parameters that shall be published within the driver header file and also in the
 *        module's description file
 */
#define PORT_PMUX_VENDOR_ID_H                     212
/* @violates @ref PORT_SIUL_H_REF_2 Violates MISRA 2004 Required Rule 1.4 */
#define PORT_PMUX_AR_RELEASE_MAJOR_VERSION_H      4
/* @violates @ref PORT_SIUL_H_REF_2 Violates MISRA 2004 Required Rule 1.4 */
#define PORT_PMUX_AR_RELEASE_MINOR_VERSION_H      4
/* @violates @ref PORT_SIUL_H_REF_2 Violates MISRA 2004 Required Rule 1.4 */
#define PORT_PMUX_AR_RELEASE_REVISION_VERSION_H   0
#define PORT_PMUX_SW_MAJOR_VERSION_H              1
#define PORT_PMUX_SW_MINOR_VERSION_H              0
#define PORT_PMUX_SW_PATCH_VERSION_H              1

/*=================================================================================================
*                                     FILE VERSION CHECKS
=================================================================================================*/

/* Check if the files Port_Pmux.h and Port_Cfg.h are of the same vendor */
#if (PORT_PMUX_VENDOR_ID_H != PORT_VENDOR_ID_CFG_H)
    #error "Port_Pmux.h and Port_Cfg.h have different vendor ids"
#endif
/* Check if the files Port_Pmux.h and Port_Cfg.h are of the same Autosar version */
#if ((PORT_PMUX_AR_RELEASE_MAJOR_VERSION_H    != PORT_AR_RELEASE_MAJOR_VERSION_CFG_H) || \
     (PORT_PMUX_AR_RELEASE_MINOR_VERSION_H    != PORT_AR_RELEASE_MINOR_VERSION_CFG_H) || \
     (PORT_PMUX_AR_RELEASE_REVISION_VERSION_H != PORT_AR_RELEASE_REVISION_VERSION_CFG_H) \
    )
  #error "AutoSar Version Numbers of Port_Pmux.h and Port_Cfg.h are different"
#endif
/* Check if the files Port_Pmux.h and Port_Cfg.h are of the same software version */
#if ((PORT_PMUX_SW_MAJOR_VERSION_H != PORT_SW_MAJOR_VERSION_CFG_H) || \
     (PORT_PMUX_SW_MINOR_VERSION_H != PORT_SW_MINOR_VERSION_CFG_H) || \
     (PORT_PMUX_SW_PATCH_VERSION_H != PORT_SW_PATCH_VERSION_CFG_H)    \
    )
  #error "Software Version Numbers of Port_Pmux.h and Port_Cfg.h are different"
#endif

/*=================================================================================================
*                                          CONSTANTS
=================================================================================================*/


/*=================================================================================================
*                               DEFINES AND MACROS
=================================================================================================*/


/*=================================================================================================
*                                             ENUMS
=================================================================================================*/


/*=================================================================================================
*                               STRUCTURES AND OTHER TYPEDEFS
=================================================================================================*/


/*=================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
=================================================================================================*/


/*=================================================================================================
*                                     FUNCTION PROTOTYPES
=================================================================================================*/

/* @brief Allocate defined section for PORT code. */
#define PORT_START_SEC_CODE
/*
* @violates @ref PORT_PMUX_H_REF_1 Violates MISRA 2004 Advisory Rule 19.15, Repeated include
* file MemMap.h
*/
#include "Port_MemMap.h"

/* @brief    Initializes the Pmux IP Driver. */
void Port_Pmux_Init(const Port_ConfigType *pConfigPtr);

#if (STD_ON == PORT_SET_PIN_DIRECTION_API) || (STD_ON == PORT_SET_PIN_MODE_API)
/*
* @brief     Sets the port pin direction
*/
Std_ReturnType Port_Pmux_SetPinDirection(Port_PinType PinIndex, Port_PinDirectionType eDirection, const Port_ConfigType *pConfigPtr);
#endif /* (STD_ON == PORT_SET_PIN_DIRECTION_API) || (STD_ON == PORT_SET_PIN_MODE_API) */

#if (STD_ON == PORT_SET_PIN_MODE_API)
/**
* @brief    Sets the port pin mode.
*/
void Port_Pmux_SetPinMode(Port_PinType PinIndex, Port_PinModeType PinMode, const Port_ConfigType *pConfigPtr);
#endif /* (STD_ON == PORT_SET_PIN_MODE_API) */

/**
* @brief   Refreshes port direction.
*/
void Port_Pmux_RefreshPortDirection(const Port_ConfigType *pConfigPtr);


#define PORT_STOP_SEC_CODE
/*
* @violates @ref PORT_PMUX_H_REF_1 Violates MISRA 2004 Advisory Rule 19.15, Repeated include
* file MemMap.h
*/
#include "Port_MemMap.h"

#ifdef __cplusplus
}
#endif
/* PORT_PMUX_H */
#endif
/** @} */


