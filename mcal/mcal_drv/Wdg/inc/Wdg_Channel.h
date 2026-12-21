/**
*   @file    Wdg_Channel.h
*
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

#ifndef WDG_CHANNEL_H
#define WDG_CHANNEL_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Wdg_Cfg.h"
#include "Wdg_Irq.h"
#include "Gpt.h"
#include "Wdg_Ipw_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Wdg_Channel.h
*/
#define WDG_CHANNEL_VENDOR_ID                    212
#define WDG_CHANNEL_MODULE_ID                    102
#define WDG_CHANNEL_AR_RELEASE_MAJOR_VERSION     4
#define WDG_CHANNEL_AR_RELEASE_MINOR_VERSION     4

#define WDG_CHANNEL_AR_RELEASE_REVISION_VERSION  0
#define WDG_CHANNEL_SW_MAJOR_VERSION             1
#define WDG_CHANNEL_SW_MINOR_VERSION             0
#define WDG_CHANNEL_SW_PATCH_VERSION             1

/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and WDG configuration header file are of the same vendor */
#if (WDG_CHANNEL_VENDOR_ID != WDG_VENDOR_ID_CFG)
    #error "Wdg_Channel.h and Wdg_Cfg.h have different vendor ids"
#endif

/* Check if current file and WDG configuration header file are of the same Autosar version */
#if ((WDG_CHANNEL_AR_RELEASE_MAJOR_VERSION    != WDG_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (WDG_CHANNEL_AR_RELEASE_MINOR_VERSION    != WDG_AR_RELEASE_MINOR_VERSION_CFG) || \
     (WDG_CHANNEL_AR_RELEASE_REVISION_VERSION != WDG_AR_RELEASE_REVISION_VERSION_CFG) \
    )
    #error "AutoSar Version Numbers of Wdg_Channel.h and Wdg_Cfg.h are different"
#endif

/* Check if current file and WDG configuration header file are of the same software version */
#if ((WDG_CHANNEL_SW_MAJOR_VERSION != WDG_SW_MAJOR_VERSION_CFG) || \
     (WDG_CHANNEL_SW_MINOR_VERSION != WDG_SW_MINOR_VERSION_CFG) || \
     (WDG_CHANNEL_SW_PATCH_VERSION != WDG_SW_PATCH_VERSION_CFG)    \
    )
    #error "Software Version Numbers of Wdg_Channel.h and Wdg_Cfg.h are different"
#endif

#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if ((WDG_CHANNEL_AR_RELEASE_MAJOR_VERSION != GPT_AR_RELEASE_MAJOR_VERSION) || \
         (WDG_CHANNEL_AR_RELEASE_MINOR_VERSION != GPT_AR_RELEASE_MINOR_VERSION)    \
        )
        #error "AutoSar Version Numbers of Wdg_Channel.h and Gpt.h are different"
    #endif
#endif
/* Check if current file and Wdg_IPW_Types header file are of the same vendor */
#if (WDG_CHANNEL_VENDOR_ID != WDG_IPW_TYPES_VENDOR_ID)
    #error "Wdg_Channel.h and Wdg_IPW_Types.h have different vendor ids"
#endif

/* Check if current file and Wdg_IPW_Types header file are of the same Autosar version */
#if ((WDG_CHANNEL_AR_RELEASE_MAJOR_VERSION    != WDG_IPW_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_CHANNEL_AR_RELEASE_MINOR_VERSION    != WDG_IPW_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (WDG_CHANNEL_AR_RELEASE_REVISION_VERSION != WDG_IPW_TYPES_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Wdg_Channel.h and Wdg_IPW_Types.h are different"
#endif

/* Check if current file and Wdg_IPW_Types header file are of the same software version */
#if ((WDG_CHANNEL_SW_MAJOR_VERSION != WDG_IPW_TYPES_SW_MAJOR_VERSION) || \
     (WDG_CHANNEL_SW_MINOR_VERSION != WDG_IPW_TYPES_SW_MINOR_VERSION) || \
     (WDG_CHANNEL_SW_PATCH_VERSION != WDG_IPW_TYPES_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Wdg_Channel.h and Wdg_IPW_Types.h are different"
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
/**
* @brief  This enumerated type will contain the service ids for the watchodg functions
*
* @pre To define WDG_GETVERSION_ID, WDG_VERSION_INFO_API has to be equal to STD_ON
*
*/
typedef enum Wdg_ServiceIdType
{
    WDG_INIT_ID                 = 0x00, /*< @brief The service id for the Wdg_Init function, used
                                            when using DET */
    WDG_SETMODE_ID              = 0x01, /*< @brief The service id for the Wdg_SetMode function, used
                                            when using DET */
    WDG_TRIGGER_ID              = 0x02,  /*< @brief The service id for the Wdg_Cbk_GptNotification function, used
                                            when using DET */
    WDG_SETTRIGGERCONDITION_ID  = 0x03, /*< @brief The service id for the Wdg_SetTriggerCondition function, used
                                            when using DET */
#if (WDG_VERSION_INFO_API == STD_ON)
    WDG_GETVERSION_ID           = 0x04  /*< @brief The service id for the Wdg_GetVersion function,
                                            used when using DET */
#endif
} Wdg_ServiceIdType;

/**
* @brief  Indicates the aditional det errors used by the watchdog driver
* @implements     Wdg_ErrorIdType_enum
*/
typedef enum Wdg_ErrorIdType
{
    WDG_E_DRIVER_STATE  = 0x10, /*< @brief API service used in wrong context (e.g. driver not
                                            initialized) */
    WDG_E_PARAM_MODE,           /*< @brief = 0x11 API service called with wrong/inconsistent
                                                   parameter(s) */
    WDG_E_PARAM_CONFIG,         /*< @brief = 0x12 API service called with wrong/inconsistent
                                                   parameter(s) */
    WDG_E_PARAM_TIMEOUT,        /*< @brief = 0x13 API service called with wrong/inconsistent
                                                   parameter(s) */
    WDG_E_PARAM_POINTER,        /*< @brief = 0x14 Wdg_GetVersionInfo service called with
                                                   NULL_PTR */
    WDG_E_INIT_FAILED           /*< @brief = 0x15 Invalid configuration set selection */
} Wdg_ErrorIdType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/*
 * @brief This type shall be chosen in order to implement a callback notification in the Wdg_Isr routine.
 */
typedef void (*Wdg_CallbackPtrType) (void);


typedef struct
{
    /**
    @brief The number of configured channels
    */
    const WdgIf_ModeType        Wdg_DefaultMode;

    /**
    @brief The instance id
    */
    const Wdg_IPW_InstanceType  Wdg_Instance;

    /**
    @brief Gpt Channel configured
    */
    const Gpt_ChannelType       Wdg_TimerChannel;

    /**
    @brief The frequency of the configured trigger timer channel in KHz
    */
    const uint32                Wdg_u32TriggerTimerSourceClock;

    /**
    @brief Pointer to Watchdog Specific implementation details
    */
    const Wdg_IPW_ConfigType*   Wdg_ModeSettings[3];

    /**
    @brief Pointer to callback notification
    */
    Wdg_CallbackPtrType         Wdg_CallbackPtr;
}Wdg_ConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#define WDG_START_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_Channel_h_REF_1 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/

#include "Wdg_MemMap.h"

extern const Wdg_Wdt_ConfigType Wdg_Wdt_OffModeSettings_0;
extern const Wdg_Wdt_ConfigType Wdg_Wdt_SlowModeSettings_0;
extern const Wdg_Wdt_ConfigType Wdg_Wdt_FastModeSettings_0;
extern const Wdg_Wdt_ConfigType Wdg_Wdt_OffModeSettings_1;
extern const Wdg_Wdt_ConfigType Wdg_Wdt_SlowModeSettings_1;
extern const Wdg_Wdt_ConfigType Wdg_Wdt_FastModeSettings_1;

#if (WDG_PRECOMPILE_SUPPORT == STD_OFF)
    WDG_CONF_PB
#endif /* (WDG_PRECOMPILE_SUPPORT == STD_OFF) */

#define WDG_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref Wdg_Channel_h_REF_1 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/

#include "Wdg_MemMap.h"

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
* @violates @ref Wdg_Channel_h_REF_1 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"

/* This function initializes the WDG module.*/
void Wdg_ChannelInit(const Wdg_ConfigType *pConfigPtr, const Wdg_IPW_InstanceType Wdg_Instance);

/* Switches the watchdog into the mode Mode.*/
Std_ReturnType Wdg_ChannelSetMode(WdgIf_ModeType Mode, const Wdg_IPW_InstanceType Wdg_Instance);

/*This function triggers the watchdog hardware.*/
void Wdg_ChannelSetTriggerCondition(uint16 u16Timeout, const Wdg_IPW_InstanceType Wdg_Instance);

/*Returns the version information of the module.*/
#if (WDG_VERSION_INFO_API == STD_ON)
void Wdg_ChannelGetVersionInfo(Std_VersionInfoType *pVersioninfo, const Wdg_IPW_InstanceType Wdg_Instance);
#endif /* WDG_VERSION_INFO_API == STD_ON */

#ifdef WDG_INSTANCE0
#if (WDG_INSTANCE0 == STD_ON)
void Wdg_Cbk_GptNotification0(void);
#endif
#endif

#ifdef WDG_INSTANCE1
#if (WDG_INSTANCE1 == STD_ON)
void Wdg_Cbk_GptNotification1(void);
#endif
#endif

#ifdef WDG_ROM
#define WDG_STOP_SEC_CODE
#else
#define WDG_STOP_SEC_RAMCODE
#endif
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_Channel_h_REF_1 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* WDG_CHANNEL_H */
/** @} */
