/**
* @file    Wdg_PBCfg.c
* @version 1.0.0
* @brief   AUTOSAR Wdg - contains the data exported by the watchodg module
* @details Contains the information that will be exported by the module, as requested by Autosar.
*
* @addtogroup  Wdg
* @{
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

#ifdef __cplusplus
extern "C"{
#endif
/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/**
* @file           Wdg_PBCfg.c
*/

#include "Wdg_Channel.h"



/*==================================================================================================
 *                              SOURCE FILE VERSION INFORMATION
 ==================================================================================================*/
 /**
 * @file           Wdg__PBcfg.c
 */
 #define WDG_VENDOR_ID_PBCFG_C                    212
 #define WDG_AR_RELEASE_MAJOR_VERSION_PBCFG_C     4
 #define WDG_AR_RELEASE_MINOR_VERSION_PBCFG_C     4
/** @violates @ref Wdg_43_Instance0_PBcfg_c_REF_2 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure
*  that 31 character significance and case sensitivity are supported for external identifiers. */
 #define WDG_AR_RELEASE_REVISION_VERSION_PBCFG_C  0
 #define WDG_SW_MAJOR_VERSION_PBCFG_C             1
 #define WDG_SW_MINOR_VERSION_PBCFG_C             0
 #define WDG_SW_PATCH_VERSION_PBCFG_C             1

 /*==================================================================================================
 *                                      FILE VERSION CHECKS
 ==================================================================================================*/

  /* Check if current file and Wdg header file are of the same vendor */
 #if (WDG_VENDOR_ID_PBCFG_C != WDG_CHANNEL_VENDOR_ID)
     #error "Wdg_PBcfg.c and Wdg_Channel.h have different vendor ids"
 #endif

 /* Check if source file and Wdg header file are of the same Autosar version */
 #if ((WDG_AR_RELEASE_MAJOR_VERSION_PBCFG_C != WDG_CHANNEL_AR_RELEASE_MAJOR_VERSION) || \
      (WDG_AR_RELEASE_MINOR_VERSION_PBCFG_C != WDG_CHANNEL_AR_RELEASE_MINOR_VERSION) || \
      (WDG_AR_RELEASE_REVISION_VERSION_PBCFG_C != WDG_CHANNEL_AR_RELEASE_REVISION_VERSION))
     #error "AutoSar Version Numbers of Wdg_PBcfg.c and Wdg_Channel.h are different"
 #endif
 /* Check if source file and Wdg header file are of the same Software version */
 #if ((WDG_SW_MAJOR_VERSION_PBCFG_C != WDG_CHANNEL_SW_MAJOR_VERSION) || \
      (WDG_SW_MINOR_VERSION_PBCFG_C != WDG_CHANNEL_SW_MINOR_VERSION) || \
      (WDG_SW_PATCH_VERSION_PBCFG_C != WDG_CHANNEL_SW_PATCH_VERSION))
     #error "Software Version Numbers of Wdg_PBcfg.c and Wdg_Channel.h are different"
 #endif


/*==================================================================================================
*                                     GLOBAL FUNCTIONS
==================================================================================================*/
#define WDG_START_SEC_CODE
 /**
 * @brief Include Memory mapping specification
 * @violates @ref Wdg_PBcfg_c_REF_1 MISRA 2004 Required Rule 19.15, precautions to prevent the contents
 *                of a header file being included twice
 * @violates @ref Wdg_PBcfg_c_REF_4 MISRA 2004 Required Rule 19.1, only preprocessor statements
 *                and comments before '#include'
 */
#include "Wdg_MemMap.h"

/**
 * @brief Callback function from plugin.m
 * @violates @ref Wdg_PBcfg_c_REF_5 MISRA 2004 Required Rule 8.8, An external object or function shall be declared in
 * one and only one file. This is an callback function from a macrofile
 */
#if (WDG_INSTANCE0 == STD_ON)



/**
 *   @brief External Notifications for Wdg Interrupt
 */

extern void WdgExpire_Callback0(void);





#endif
#if (WDG_INSTANCE1 == STD_ON)




/**
 *   @brief External Notifications for Wdg Interrupt
 */

extern void WdgExpire_Callback1(void);




#endif
#define WDG_STOP_SEC_CODE
 /**
 * @brief Include Memory mapping specification
 * @violates @ref Wdg_PBcfg_c_REF_1 MISRA 2004 Required Rule 19.15, precautions to prevent the contents
 *                of a header file being included twice
 * @violates @ref Wdg_PBcfg_c_REF_4 MISRA 2004 Required Rule 19.1, only preprocessor statements
 *                and comments before '#include'
 */
#include "Wdg_MemMap.h"
/*==================================================================================================
*                                       GLOBAL CONSTANTS
==================================================================================================*/
#define WDG_START_SEC_CONFIG_DATA_UNSPECIFIED
 /**
 * @brief Include Memory mapping specification
 * @violates @ref Wdg_PBcfg_c_REF_1 MISRA 2004 Required Rule 19.15, precautions to prevent the contents
 *                of a header file being included twice
 * @violates @ref Wdg_PBcfg_c_REF_4 MISRA 2004 Required Rule 19.1, only preprocessor statements
 *                and comments before '#include'
 */
#include "Wdg_MemMap.h"
#if (WDG_INSTANCE0 == STD_ON)



/**
 * @violates @ref Wdg_PBcfg_c_REF_3  MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
 * functions at file scope shall have internal linkage unless external linkage is required.
 */
const Wdg_Wdt_ConfigType Wdg_Wdt_OffModeSettings_0=
{
    (uint32)0x00000000,  /* WDG Control and configuration */
    (uint32)0x0001ffff,  /*Timeout config*/
    (uint32)0x00000000,  /* Window config */
    (uint32)24000        /* Internal clock frequency in KHz*/
};



 /** @violates @ref Wdg_PBcfg_c_REF_3  MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
  *   functions at file scope shall have internal linkage unless external linkage is required.
  */
const Wdg_Wdt_ConfigType Wdg_Wdt_SlowModeSettings_0=
{
    (uint32)(WDG_ENABLED_U32| WDG_INTERRUPT_ENABLE_U32 ), /* WDG Control and configuration */
    (uint32)0x00249f00,  /* Time-out config */
    (uint32)0x00249f00,  /* Window config */
    (uint32)24000 /*WDT internal clock frequency in KHz*/
};


/** @violates @ref Wdg_PBcfg_c_REF_3  MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
 *   functions at file scope shall have internal linkage unless external linkage is required.
 */
const Wdg_Wdt_ConfigType Wdg_Wdt_FastModeSettings_0=
{
    (uint32)(WDG_ENABLED_U32| WDG_INTERRUPT_ENABLE_U32 ), /* WDG Control and configuration */
    (uint32)0x00075300,  /* Time-out config */
    (uint32)0x00075300,  /* Window config */
    (uint32)24000 /*WDT internal clock frequency in KHz*/
};


/**
* @brief  This constant contains the configuration set for the postbuild time
*/
/** @violates @ref Wdg_PBcfg_c_REF_3  MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
 *   functions at file scope shall have internal linkage unless external linkage is required. */

const Wdg_ConfigType WdgSettingsConfig_0 =
{
    WDGIF_OFF_MODE,
    WDG_IPW_INSTANCE0,
    (Gpt_ChannelType)GptConf_GptChannelConfiguration_GPT_WDG_Trigger0,
    (uint32)24000,
    { &Wdg_Wdt_OffModeSettings_0, &Wdg_Wdt_SlowModeSettings_0, &Wdg_Wdt_FastModeSettings_0},
    &WdgExpire_Callback0 /* WdgCallbackNotification */
};




#endif
#if (WDG_INSTANCE1 == STD_ON)



/**
 * @violates @ref Wdg_PBcfg_c_REF_3  MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
 * functions at file scope shall have internal linkage unless external linkage is required.
 */
const Wdg_Wdt_ConfigType Wdg_Wdt_OffModeSettings_1=
{
    (uint32)0x00000000,  /* WDG Control and configuration */
    (uint32)0x0001ffff,  /*Timeout config*/
    (uint32)0x00000000,  /* Window config */
    (uint32)24000        /* Internal clock frequency in KHz*/
};





 /** @violates @ref Wdg_PBcfg_c_REF_3  MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
  *   functions at file scope shall have internal linkage unless external linkage is required.
  */
const Wdg_Wdt_ConfigType Wdg_Wdt_SlowModeSettings_1=
{
    (uint32)(WDG_ENABLED_U32| WDG_INTERRUPT_ENABLE_U32 ), /* WDG Control and configuration */
    (uint32)0x00249f00,  /* Time-out config */
    (uint32)0x00249f00,  /* Window config */
    (uint32)24000 /*WDT internal clock frequency in KHz*/
};


/** @violates @ref Wdg_PBcfg_c_REF_3  MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
 *   functions at file scope shall have internal linkage unless external linkage is required.
 */
const Wdg_Wdt_ConfigType Wdg_Wdt_FastModeSettings_1=
{
    (uint32)(WDG_ENABLED_U32| WDG_INTERRUPT_ENABLE_U32 ), /* WDG Control and configuration */
    (uint32)0x00075300,  /* Time-out config */
    (uint32)0x00075300,  /* Window config */
    (uint32)24000 /*WDT internal clock frequency in KHz*/
};


/**
* @brief  This constant contains the configuration set for the postbuild time
*/
/** @violates @ref Wdg_PBcfg_c_REF_3  MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
 *   functions at file scope shall have internal linkage unless external linkage is required. */

const Wdg_ConfigType WdgSettingsConfig_1 =
{
    WDGIF_OFF_MODE,
    WDG_IPW_INSTANCE1,
    (Gpt_ChannelType)GptConf_GptChannelConfiguration_GPT_WDG_Trigger1,
    (uint32)24000,
    { &Wdg_Wdt_OffModeSettings_1, &Wdg_Wdt_SlowModeSettings_1, &Wdg_Wdt_FastModeSettings_1},
    &WdgExpire_Callback1 /* WdgCallbackNotification */
};


#endif
#define WDG_STOP_SEC_CONFIG_DATA_UNSPECIFIED
 /**
 * @brief Include Memory mapping specification
 * @violates @ref Wdg_PBcfg_c_REF_1 MISRA 2004 Required Rule 19.15, precautions to prevent the contents
 *                of a header file being included twice
 * @violates @ref Wdg_PBcfg_c_REF_4 MISRA 2004 Required Rule 19.1, only preprocessor statements
 *                and comments before '#include'
 */
#include "Wdg_MemMap.h"
/*==================================================================================================
*                                       GLOBAL VARIABLES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

