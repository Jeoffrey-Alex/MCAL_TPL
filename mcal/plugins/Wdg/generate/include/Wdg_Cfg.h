/**
*   @file     Wdg_Cfg.h
*   @implements Wdg_Cfg.h_Artifact
*   @version  1.0.0
*
*   @brief    AUTOSAR Wdg - Contains the implementation of the Watchdog API
*   @details  It contains the layer requested by autosar. The functions are independent of
*             hardware settings.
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

#ifndef WDG_CFG_H
#define WDG_CFG_H

#ifdef __cplusplus
extern "C"{
#endif


/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

#include "WdgIf_Types.h"
/** @violates @ref Wdg_Cfg_h_REF_1 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
 *                of a header file being included twice */
#include "Mcal.h"
[!NOCODE!][!//
[!VAR "WdgDisableDemReport" = "0"!]
[!IF "node:exists(WdgDemEventParameterRefs)"!]
  [!VAR "WdgDisableDemReport" = "0"!]
[!ELSE!]
  [!VAR "WdgDisableDemReport" = "1"!]
[!ENDIF!]
[!ENDNOCODE!][!//
[!IF "$WdgDisableDemReport = 0"!]
#include "Dem.h"
[!ENDIF!]

[!INCLUDE "Wdg.m"!][!//

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Wdg_Cfg.h
*/
#define WDG_VENDOR_ID_CFG                    212
#define WDG_MODULE_ID_CFG                    102
/** @violates @ref Wdg_Cfg_h_REF_4 MISRA 2004 Rule 1.4 */
#define WDG_AR_RELEASE_MAJOR_VERSION_CFG     4
/** @violates @ref Wdg_Cfg_h_REF_4 MISRA 2004 Rule 1.4 */
#define WDG_AR_RELEASE_MINOR_VERSION_CFG     4
/** @violates @ref Wdg_Cfg_h_REF_4 MISRA 2004 Rule 1.4 */
#define WDG_AR_RELEASE_REVISION_VERSION_CFG  0
#define WDG_SW_MAJOR_VERSION_CFG             1
#define WDG_SW_MINOR_VERSION_CFG             0
#define WDG_SW_PATCH_VERSION_CFG             1

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/



/* Check if source file and WdgIf_Types header file are of the same Autosar version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if (( WDG_AR_RELEASE_MAJOR_VERSION_CFG != WDGIF_TYPES_AR_RELEASE_MAJOR_VERSION) || \
         ( WDG_AR_RELEASE_MINOR_VERSION_CFG != WDGIF_TYPES_AR_RELEASE_MINOR_VERSION))
        #error "AutoSar Version Numbers of Wdg_Cfg.h and WdgIf_Types.h are different"
    #endif
#endif
[!IF "$WdgDisableDemReport = 0"!]
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
     /* Check if source file and Dem header file are of the same Autosar version */
     #if (( WDG_AR_RELEASE_MAJOR_VERSION_CFG != DEM_AR_RELEASE_MAJOR_VERSION) || \
          ( WDG_AR_RELEASE_MINOR_VERSION_CFG != DEM_AR_RELEASE_MINOR_VERSION))
         #error "AutoSar Version Numbers of Wdg_Cfg.c and Dem.h are different"
     #endif
 #endif
[!ENDIF!]
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
/* Check if current file and Mcal header file are of the same vendor */
#if (WDG_VENDOR_ID_CFG != MCAL_VENDOR_ID)
    #error "Wdg_Cfg.h and Mcal.h have different vendor ids"
#endif

/* Check if current file and Mcal header file are of the same Autosar version */
#if ((WDG_AR_RELEASE_MAJOR_VERSION_CFG    != MCAL_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_AR_RELEASE_MINOR_VERSION_CFG    != MCAL_AR_RELEASE_MINOR_VERSION) || \
     (WDG_AR_RELEASE_REVISION_VERSION_CFG != MCAL_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Wdg_Cfg.h and Mcal.h are different"
#endif
#endif
/*==================================================================================================
*                                       GLOBAL CONSTANTS
==================================================================================================*/
#define WDG_START_SEC_CONST_UNSPECIFIED
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_Cfg_h_REF_1 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice*/
#include "Wdg_MemMap.h"
 /**
 * @brief Dem error codes
 */
[!IF "node:exists(WdgDemEventParameterRefs)"!][!//
/*@violates @ref Wdg_Cfg_h_REF_3 MISRA Rule 8.7 Objects shall be defined at block scope if they are only accessed from within a single function */
extern const Mcal_DemErrorType Wdg_E_Disable_Rejected;
[!ENDIF!][!//
[!IF "node:exists(WdgDemEventParameterRefs)"!][!//
/*@violates @ref Wdg_Cfg_h_REF_3 MISRA Rule 8.7 Objects shall be defined at block scope if they are only accessed from within a single function */
extern const Mcal_DemErrorType Wdg_E_Mode_Failed;
[!ENDIF!][!//
#define WDG_STOP_SEC_CONST_UNSPECIFIED
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_Cfg_h_REF_1 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
[!NOCODE!][!CALL "WdgCheckCbkNotification","SwtInstance"="'WWDT4'"!][!CALL "WdgCheckCbkNotification","SwtInstance"="'WWDT5'"!][!ENDNOCODE!]
[!CALL "WdgInstanceMacro","SwtInstance" = "'WWDT4'"!]
[!CALL "WdgInstanceMacro","SwtInstance" = "'WWDT5'"!]
/**
* @brief  This define indicate that the watchdog is internal
*/
#define WDG_INTERNAL_MODULE         (0U)

/**
* @brief  This define indicate that the watchdog is external connected on SPI
*/
#define WDG_EXTERNAL_MODULE_SPI     (1U)

/**
* @brief  This define indicate that the watchdog is external connected on DIO
*/
#define WDG_EXTERNAL_MODULE_DIO     (2U)

/**
* @brief  This define indicate the number of HW IPs available on the Platform
*/
#define WDG_NO_OF_INSTANCES            ([!"num:i($WdgMaxNumberOfInstances)"!]U)

/**
* @brief  This variable will indicate which type of driver is in use
*/
#define WDG_TYPE                    (WDG_INTERNAL_MODULE)

/**
* @brief  Compile switch to enable/disable development error detection for this module
*/
#define WDG_DEV_ERROR_DETECT   ([!IF "WdgGeneral/WdgDevErrorDetect"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief  Switch to globaly enable/disable the production error reporting.
*/
#define WDG_DISABLE_DEM_REPORT_ERROR_STATUS           [!IF "$WdgDisableDemReport = 1"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/**
* @brief  Compile switch to allow/forbid disabling the watchdog driver during runtime
*/
#define WDG_DISABLE_ALLOWED    ([!IF "WdgGeneral/WdgDisableAllowed"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief  Compile switch to enable/disable the version information
*/
#define WDG_VERSION_INFO_API   ([!IF "WdgGeneral/WdgVersionInfoApi"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief  This variable will indicate the Wdg Initial Timeout parameter in miliseconds
*/
#define WDG_INITIAL_TIMEOUT_U16 ((uint16)[!"num:i(WdgGeneral/WdgInitialTimeout * 1000)"!])

/**
* @brief  This variable will indicate the Wdg Max Timeout parameter in miliseconds
*/
#define WDG_MAX_TIMEOUT_U16     ([!"num:i(WdgGeneral/WdgMaxTimeout * 1000)"!]U)


[!CALL "WdgIsr"!]
/**
* @brief  This variable will indicate RAM/ROM execution
*/
[!IF "WdgGeneral/WdgRunArea = 'ROM'"!][!//
#define WDG_ROM
[!ELSEIF "WdgGeneral/WdgRunArea = 'RAM'"!][!//
#define WDG_RAM
[!ENDIF!][!//

[!IF "((IMPLEMENTATION_CONFIG_VARIANT != 'VariantPostBuild') and (variant:size()>1)) or (IMPLEMENTATION_CONFIG_VARIANT = 'VariantPostBuild')"!]
    [!CALL "WdgExportDriverConfiguration"!]
[!ENDIF!]

/**
* @brief Defines the use of Pre compile (PC) support
*/
[!INDENT "0"!][!//
[!IF "IMPLEMENTATION_CONFIG_VARIANT='VariantPreCompile' or IMPLEMENTATION_CONFIG_VARIANT='VariantLinkTime' "!][!//
  [!IF "variant:size()<=1"!][!//
    #define WDG_PRECOMPILE_SUPPORT  (STD_ON)
  [!ELSE!][!//
    #define WDG_PRECOMPILE_SUPPORT  (STD_OFF)
  [!ENDIF!][!//
[!ELSE!][!//
  #define WDG_PRECOMPILE_SUPPORT  (STD_OFF)
[!ENDIF!][!//
[!ENDINDENT!][!//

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
*                                   FUNCTION PROTOTYPES
==================================================================================================*/


#ifdef __cplusplus
}
#endif

#endif /* WDG_CFG_H */
/** @} */
