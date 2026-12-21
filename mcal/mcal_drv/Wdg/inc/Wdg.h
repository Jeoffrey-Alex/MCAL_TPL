/**
*   @file   Wdg.h
*   @implements Wdg.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Wdg - contains the data exported by the watchodg module
*   @details Contains the information that will be exported by the module, as requested by Autosar.
*
*   @addtogroup  Wdg
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : wdt
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef WDG_H
#define WDG_H


#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Wdg_Channel.h"

#if (WDG_INSTANCE0 == STD_ON)
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Wdg.h
*/
#define WDG_VENDOR_ID                    212
#define WDG_MODULE_ID                    102
/** @violates @ref Wdg_H_REF_2 MISRA 2004 Rule 1.4 */
/** @violates @ref Wdg_H_REF_3 MISRA 2004 Rule 5.1 */
#define WDG_AR_RELEASE_MAJOR_VERSION     4
/** @violates @ref Wdg_H_REF_2 MISRA 2004 Rule 1.4 */
/** @violates @ref Wdg_H_REF_3 MISRA 2004 Rule 5.1 */
#define WDG_AR_RELEASE_MINOR_VERSION     4

/** @violates @ref Wdg_H_REF_2 MISRA 2004 Rule 1.4 */
/** @violates @ref Wdg_H_REF_3 MISRA 2004 Rule 5.1 */
#define WDG_AR_RELEASE_REVISION_VERSION  0

#define WDG_SW_MAJOR_VERSION             1
#define WDG_SW_MINOR_VERSION             0
#define WDG_SW_PATCH_VERSION             1
/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and WDG channel header file are of the same Autosar version */
/* Check if current file and WDG configuration header file are of the same vendor */
#if (WDG_VENDOR_ID != WDG_CHANNEL_VENDOR_ID)
    #error "Wdg.h and Wdg_Channel.h have different vendor ids"
#endif

#if ((WDG_AR_RELEASE_MAJOR_VERSION     != WDG_CHANNEL_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_AR_RELEASE_MINOR_VERSION     != WDG_CHANNEL_AR_RELEASE_MINOR_VERSION) || \
     (WDG_AR_RELEASE_REVISION_VERSION != WDG_CHANNEL_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Wdg.h and Wdg_Channel.h are different"
#endif
/* Check if current file and WDG configuration header file are of the same software version */
#if ((WDG_SW_MAJOR_VERSION != WDG_CHANNEL_SW_MAJOR_VERSION) || \
     (WDG_SW_MINOR_VERSION != WDG_CHANNEL_SW_MINOR_VERSION) || \
     (WDG_SW_PATCH_VERSION != WDG_CHANNEL_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Wdg.h and Wdg_Channel.h are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef WDG_ROM
#define WDG_START_SEC_CODE
#else
#define WDG_START_SEC_RAMCODE
#endif
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_H_REF_1 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"


/**
* @brief   This function initializes the WDG module.
* @details The @p Wdg_Init function shall initialize the Wdg module and the
*          watchdog hardware, i.e. it shall set the default watchdog mode and
*          timeout period as provided in the configuration set.
*
* @param[in] ConfigPtr     Pointer to configuration set.
*
* @implements      Wdg_InstanceNo_Init_Activity
*
* @api
*/
void Wdg_Init(const Wdg_ConfigType *pConfigPtr);

/**
* @brief   Switches the watchdog into the mode Mode.
* @details By choosing one of a limited number of statically configured
*          settings (e.g. toggle or window watchdog, different timeout periods)
*          the Wdg module and the watchdog hardware can be switched between the
*          following three different watchdog modes using the @p  Wdg_SetMode
*          function:<br>
*          - WDGIF_OFF_MODE,
*          - WDGIF_SLOW_MODE,
*          - WDGIF_FAST_MODE.
*          .
*
* @param[in] Mode      One of the following statically configured modes:<br>
*                      -# WDGIF_OFF_MODE,
*                      -# WDGIF_SLOW_MODE,
*                      -# WDGIF_FAST_MODE.
*                      .
*
* @return              Std_ReturnType.
* @retval  E_OK        Mode switch executed completely and successfully.
* @retval  E_NOT_OK    The mode switch encountered errors.
*
* @implements      Wdg_InstanceNo_SetMode_Activity
*
* @api
*/
Std_ReturnType Wdg_SetMode(WdgIf_ModeType Mode);

/**
 * @brief   Reset the watchdog timeout counter according to the timeout value passed.
 * @details
 *
 * @param[in] Timeout value (milliseconds) for setting the trigger counter.
 *
 * @implements      Wdg_InstanceNo_SetTriggerCondition_Activity
 *
 * @api
 * @violates @ref Wdg_H_REF_3 MISRA 2004 Rule 5.1 */
void Wdg_SetTriggerCondition(uint16 u16Timeout);

#if (WDG_VERSION_INFO_API == STD_ON)
/**
* @brief   Returns the version information of the module.
* @details The Wdg_ChannelGetVersionInfo function shall return the version
*          information of this module. The version information includes:
*          - Module Id,
*          - Vendor Id,
*          - Vendor specific version numbers.
*          .
*
* @pre    This function is only required if the WDG_VERSION_INFO_API has to be
*         equal STD_ON.
*
* @param[in,out] pVersioninfo   Pointer to where to store the version
*                              information of this module.
*
* @api
*
* @implements     Wdg_InstanceNo_GetVersionInfo_Activity
*
*/
void Wdg_GetVersionInfo(Std_VersionInfoType *pVersioninfo);
#endif /* WDG_VERSION_INFO_API == STD_ON */


#ifdef WDG_ROM
#define WDG_STOP_SEC_CODE
#else
#define WDG_STOP_SEC_RAMCODE
#endif
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_H_REF_1 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"

#endif /*#if (WDG_INSTANCE0 == STD_ON)*/

#ifdef __cplusplus
}
#endif

#endif /* Wdg_H*/
