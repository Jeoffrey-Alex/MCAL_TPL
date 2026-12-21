/**
*   @file    Gpt.h
*   @implements     Gpt.h_Artifact
*   @version 1.0.2
*
*   @brief   AUTOSAR Gpt - Gpt driver header file.
*   @details GPT driver header file, containing the Autosar API specification and other variables
*            and functions that are exported by the GPT driver.
*
*   @addtogroup GPT_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : tmr32
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/
#ifndef  GPT_H
#define  GPT_H

#ifdef __cplusplus
extern "C"{
#endif


/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"
#include "Gpt_Ipw_Types.h"
#include "Gpt_Cfg.h"

#if (GPT_WAKEUP_FUNCTIONALITY_API == STD_ON)
#include "EcuM_Cbk.h"
#endif


/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define GPT_VENDOR_ID                       212
#define GPT_MODULE_ID                       100
#define GPT_AR_RELEASE_MAJOR_VERSION        4
#define GPT_AR_RELEASE_MINOR_VERSION        4
/** @violates @ref GPT_H_REF_1 The compiler/linker shall be checked to ensure that 31 character
* significance and case sensitivity are supported for external identifiers.
*/
#define GPT_AR_RELEASE_REVISION_VERSION     0
#define GPT_SW_MAJOR_VERSION                1
#define GPT_SW_MINOR_VERSION                0
#define GPT_SW_PATCH_VERSION                3


/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if header file and Std_Types.h file are of the same Autosar version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if ((GPT_AR_RELEASE_MAJOR_VERSION != STD_AR_RELEASE_MAJOR_VERSION) || \
         (GPT_AR_RELEASE_MINOR_VERSION != STD_AR_RELEASE_MINOR_VERSION))
    #error "AutoSar Version Numbers of Gpt.h and Std_Types.h are different"
    #endif
#endif

#if (GPT_VENDOR_ID != GPT_IPW_TYPES_VENDOR_ID)
    #error "Gpt.h and Gpt_Ipw_Types.h have different vendor ids"
#endif
/* Check if this header file and GPT IPW header file are of the same Autosar version */
#if ((GPT_AR_RELEASE_MAJOR_VERSION != GPT_IPW_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (GPT_AR_RELEASE_MINOR_VERSION != GPT_IPW_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (GPT_AR_RELEASE_REVISION_VERSION != GPT_IPW_TYPES_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Gpt.h and Gpt_Ipw_Types.h are different"
#endif
/* Check if this header file and GPT IPW header file are of the same Software version */
#if ((GPT_SW_MAJOR_VERSION != GPT_IPW_TYPES_SW_MAJOR_VERSION) || \
     (GPT_SW_MINOR_VERSION != GPT_IPW_TYPES_SW_MINOR_VERSION) || \
     (GPT_SW_PATCH_VERSION != GPT_IPW_TYPES_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Gpt.h and Gpt_Ipw_Types.h are different"
#endif

/* Check if this header file and Gpt_Cfg.h header file are of the same Software version */
#if (GPT_VENDOR_ID != GPT_VENDOR_ID_CFG)
    #error "Gpt.h and Gpt_Cfg.h have different vendor ids"
#endif
/* Check if this header file and GPT_CFG header file are of the same Autosar version */
#if ((GPT_AR_RELEASE_MAJOR_VERSION != GPT_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (GPT_AR_RELEASE_MINOR_VERSION != GPT_AR_RELEASE_MINOR_VERSION_CFG) || \
     (GPT_AR_RELEASE_REVISION_VERSION != GPT_AR_RELEASE_REVISION_VERSION_CFG) \
    )
    #error "AutoSar Version Numbers of Gpt.h and Gpt_Cfg.h are different"
#endif
/* Check if this header file and GPT_CFG.H header file are of the same Software version */
#if ((GPT_SW_MAJOR_VERSION != GPT_SW_MAJOR_VERSION_CFG) || \
     (GPT_SW_MINOR_VERSION != GPT_SW_MINOR_VERSION_CFG) || \
     (GPT_SW_PATCH_VERSION != GPT_SW_PATCH_VERSION_CFG) \
    )
    #error "Software Version Numbers of Gpt.h and Gpt_Cfg.h are different"
#endif
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/
/**
* @brief function Gpt_StartTimer is called when the driver is in sleep mode for a channel which
* is not wakeup enabled
* @details Errors and exceptions that will be detected by the GPT driver
*
* @implements     Gpt_Det_ErrorCodes_define
*/
#define GPT_E_INVALID_CALL    ((uint8)0xA0U)

/**
* @brief function called without module initialization
* @details Errors and exceptions that will be detected by the GPT driver
*
* @implements     Gpt_Det_ErrorCodes_define
*/
#define GPT_E_UNINIT                ((uint8)0x0AU)

/**
* @brief function called when timer channel is still running
* @details Errors and exceptions that will be detected by the GPT driver
*
* @implements     Gpt_Det_ErrorCodes_define
*/
#define GPT_E_BUSY                  ((uint8)0x0BU)

/**
* @brief initialization called when already initialized
* @details Errors and exceptions that will be detected by the GPT driver
*
* @implements     Gpt_Det_ErrorCodes_define
*/
#define GPT_E_ALREADY_INITIALIZED   ((uint8)0x0DU)

/**
* @brief initialization called when already initialized
* @details Errors and exceptions that will be detected by the GPT driver
*
* @implements     Gpt_Det_ErrorCodes_define
*/
#define GPT_E_INIT_FAILED           ((uint8)0x0EU)

/**
* @brief initialization called when already initialized
* @details Errors and exceptions that will be detected by the GPT driver
*
* @implements     Gpt_Det_ErrorCodes_define
*/
#define GPT_E_PARAM_CHANNEL         ((uint8)0x14U)

/**
* @brief initialization called when already initialized
* @details Errors and exceptions that will be detected by the GPT driver
*
* @implements     Gpt_Det_ErrorCodes_define
*/
#define GPT_E_PARAM_VALUE           ((uint8)0x15U)

/**
* @brief initialization called when already initialized
* @details Errors and exceptions that will be detected by the GPT driver
*
* @implements     Gpt_Det_ErrorCodes_define
*/
#define GPT_E_PARAM_POINTER         ((uint8)0x16U)

/**
* @brief initialization called when already initialized
* @details Errors and exceptions that will be detected by the GPT driver
*
* @implements     Gpt_Det_ErrorCodes_define
*/
#define GPT_E_PARAM_PREDEF_TIMER    ((uint8)0x17U)

/**
* @brief initialization called when already initialized
* @details Errors and exceptions that will be detected by the GPT driver
*
* @implements     Gpt_Det_ErrorCodes_define
*/
#define GPT_E_PARAM_MODE            ((uint8)0x1FU)



/* API SERVICE IDs */
/**
* @brief API service ID for Gpt_GetVersionInfo  function
* @details Parameters used when raising an error/exception
*/
#define GPT_GETVERSIONINFO_ID       ((uint8)0x00U)

/**
* @brief API service ID for Gpt_Init function
* @details Parameters used when raising an error/exception
*/
#define GPT_INIT_ID                 ((uint8)0x01U)

/**
* @brief API service ID for Gpt_DeInit function
* @details Parameters used when raising an error/exception
*/
#define GPT_DEINIT_ID               ((uint8)0x02U)

/**
* @brief API service ID for Gpt_GetTimeElapsed function
* @details Parameters used when raising an error/exception
*/
#define GPT_TIMEELAPSED_ID          ((uint8)0x03U)

/**
* @brief API service ID for Gpt_GetTimeRemaining function
* @details Parameters used when raising an error/exception
*/
#define GPT_TIMEREMAINING_ID        ((uint8)0x04U)

/**
* @brief API service ID for Gpt_StartTimer function
* @details Parameters used when raising an error/exception
*/
#define GPT_STARTTIMER_ID           ((uint8)0x05U)

/**
* @brief API service ID for Gpt_StopTimer function
* @details Parameters used when raising an error/exception
*/
#define GPT_STOPTIMER_ID            ((uint8)0x06U)

/**
* @brief API service ID for Gpt_EnableNotification function
* @details Parameters used when raising an error/exception
*/
#define GPT_ENABLENOTIFICATION_ID   ((uint8)0x07U)

/**
* @brief API service ID for Gpt_DisableNotification function
* @details Parameters used when raising an error/exception
*/
#define GPT_DISABLENOTIFICATION_ID  ((uint8)0x08U)

/**
* @brief API service ID for Gpt_SetMode function
* @details Parameters used when raising an error/exception
*/
#define GPT_SETMODE_ID              ((uint8)0x09U)

/**
* @brief API service ID for Gpt_DisableWakeup function
* @details Parameters used when raising an error/exception
*/
#define GPT_DISABLEWAKEUP_ID        ((uint8)0x0AU)

/**
* @brief API service ID for Gpt_EnableWakeup function
* @details Parameters used when raising an error/exception
*/
#define GPT_ENABLEWAKEUP_ID         ((uint8)0x0BU)

/**
* @brief API service ID for Gpt_CheckWakeup function
* @details Parameters used when raising an error/exception
*/
#define GPT_CHECKWAKEUP_ID              ((uint8)0x0CU)

/**
* @brief API service ID for Gpt_GetPredefTimerValue function
* @details Parameters used when raising an error/exception
*/
#define GPT_GET_PREDEFTIMERVALUE_ID     ((uint8)0x0DU)


/**
* @brief Instance ID of this GPT driver.
*
*/
#define GPT_INSTANCE_ID   ((uint8)0U)


/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
/**
* @brief This enumerated type allows the selection of different power modes.
*
* @implements Gpt_ModeType_enumeration
*/
typedef enum
{
    GPT_MODE_NORMAL = 0U,                    /**< @brief GPT Normal operation mode of the GPT */
    GPT_MODE_SLEEP  = 1U                     /**< @brief GPT sleep mode */
} Gpt_ModeType;


/**
* @brief Gpt channel mode type. Indicates of whether the channel mode is "CONTINUOUS" or "ONE SHOT".
*
*/
typedef enum
{
    GPT_CH_MODE_CONTINUOUS = 0U,        /**< @brief GPT channel mode -  countinous mode */
    GPT_CH_MODE_ONESHOT    = 1U         /**< @brief GPT channel mode -  one-shot mode. */
} Gpt_ChannelModeType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
* @brief Gpt channel ID data type
*
* @implements Gpt_ChannelType_typedef
*/
typedef uint8 Gpt_ChannelType;

/**
* @brief Gpt timeout value type.Used for reading and setting the timer value in number of ticks.
*
* @implements Gpt_ValueType_typedef
*/
typedef uint32 Gpt_ValueType;

/**
* @brief Gpt channel notification type.  The callback notifications shall be configurable
* as pointers to user defined functions within the configuration structure.
*
* @implements Gpt_Notification_interface
*/
typedef void (*Gpt_NotificationPtrType)(void);


/**
* @brief Gpt channel configuration type.
*
*/
typedef struct
{
    /**<@brief GPT ch WakeUp enable */
    boolean                 Gpt_bEnableWakeup;
    /**<@brief Pointer to external callback*/
    Gpt_NotificationPtrType Gpt_pfNotification;
    /**<@brief EcuM wake up source Id */
#if ((GPT_WAKEUP_FUNCTIONALITY_API == STD_ON) && (GPT_REPORT_WAKEUP_SOURCE == STD_ON))
    EcuM_WakeupSourceType   Gpt_uWakeupSource;
#endif
    /**<@brief Channel max tick value */
    Gpt_ValueType           Gpt_uChannelTickValueMax;
    /**<@brief GPT channel mode */
    Gpt_ChannelModeType     Gpt_eChannelMode;
    /**<@brief Hardware dependent channel configuration*/
    Gpt_HwChannelConfigType Gpt_HwChannelConfig;
} Gpt_ChannelConfigType;

/**
* @brief Gpt configuration type. This is the type of the data structure including the configuration
*        set required for initializing the GPT driver.
*
* @implements   Gpt_ConfigType_structure
*/
typedef struct
{
    /**< @brief Number of GPT channels (configured in tresos plugin builder)*/
    const Gpt_ChannelType       Gpt_uChannelCount;
    /**< @brief Pointer to the GPT channel configuration */
    const Gpt_ChannelConfigType (*Gpt_pChannelConfig)[];
    /**< @brief Hardware to logic channel map table*/
    const Gpt_ChannelType       Gpt_aHw2LogicChannelMap[GPT_CHANNEL_IDX_NUM];
} Gpt_ConfigType;


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#if (GPT_PRECOMPILE_SUPPORT == STD_OFF)
#define GPT_START_SEC_CONFIG_DATA_UNSPECIFIED
/** @violates @ref GPT_H_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"

/* Import extern declarations of GPT configuration from Gpt_Cfg.h */
GPT_CONF_PB

#define GPT_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/** @violates @ref GPT_H_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"

#endif
/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define GPT_START_SEC_CODE
/** @violates @ref GPT_H_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"

#if (GPT_VERSION_INFO_API == STD_ON)
void Gpt_GetVersionInfo(Std_VersionInfoType *versioninfo);
#endif

void Gpt_Init(const Gpt_ConfigType *configPtr);

#if (GPT_DEINIT_API == STD_ON)
void Gpt_DeInit(void);
#endif

#if (GPT_TIME_ELAPSED_API == STD_ON)
Gpt_ValueType Gpt_GetTimeElapsed(Gpt_ChannelType channel);
#endif

#if (GPT_TIME_REMAINING_API == STD_ON)
Gpt_ValueType Gpt_GetTimeRemaining(Gpt_ChannelType channel);
#endif

void Gpt_StartTimer(Gpt_ChannelType channel, Gpt_ValueType value);

void Gpt_StopTimer(Gpt_ChannelType channel);

#if (GPT_ENABLE_DISABLE_NOTIFICATION_API == STD_ON)
void Gpt_EnableNotification(Gpt_ChannelType channel);

void Gpt_DisableNotification(Gpt_ChannelType channel);
#endif

#if (GPT_WAKEUP_FUNCTIONALITY_API == STD_ON)
void Gpt_SetMode(Gpt_ModeType Mode);

void Gpt_DisableWakeup(Gpt_ChannelType channel);

void Gpt_EnableWakeup(Gpt_ChannelType channel);

void Gpt_CheckWakeup(EcuM_WakeupSourceType wakeupSource);
#endif

#if(GPT_PREDEFTIMER_FUNCTIONALITY_API == STD_ON)
Std_ReturnType Gpt_GetPredefTimerValue(Gpt_PredefTimerType PredefTimer, uint32* TimeValuePtr);
#endif

#define GPT_STOP_SEC_CODE
/** @violates @ref GPT_H_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"



#ifdef __cplusplus
}
#endif

#endif /*GPT_H*/
