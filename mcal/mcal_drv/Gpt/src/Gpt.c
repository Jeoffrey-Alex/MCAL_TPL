/**
*   @file           Gpt.c
*   @implements     Gpt.c_Artifact
*   @version 1.0.2
*
*   @brief   AUTOSAR Gpt  - GPT driver source file.
*   @details GPT driver source file, containing the C implementation of Autosar API specification
*            and other variables and functions that are exported by the GPT driver.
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
#include "Mcal.h"
#include "Gpt.h"
#include "SchM_Gpt.h"
#include "Gpt_Irq.h"
#include "Gpt_Ipw.h"
#include "Reg_eSys_tmr32.h"
#include "StdRegMacros.h"

#if (GPT_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define GPT_VENDOR_ID_C                      212
#define GPT_AR_RELEASE_MAJOR_VERSION_C       4
#define GPT_AR_RELEASE_MINOR_VERSION_C       4
/** @violates @ref GPT_C_REF_3 The compiler/linker shall be checked to ensure that 31 character
*   significance and case sensitivity are supported for external identifiers. */
#define GPT_AR_RELEASE_REVISION_VERSION_C    0
#define GPT_SW_MAJOR_VERSION_C               1
#define GPT_SW_MINOR_VERSION_C               0
#define GPT_SW_PATCH_VERSION_C               3
/** @} */

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if ((GPT_AR_RELEASE_MAJOR_VERSION_C != MCAL_AR_RELEASE_MAJOR_VERSION) || \
         (GPT_AR_RELEASE_MINOR_VERSION_C != MCAL_AR_RELEASE_MINOR_VERSION)\
        )
        #error "AutoSar Version Numbers of Gpt.c and Mcal.h are different"
    #endif
#endif

/* Check if source file and GPT header file are of the same vendor */
#if (GPT_VENDOR_ID_C != GPT_VENDOR_ID)
    #error "Gpt.c and Gpt.h have different vendor ids"
#endif
/* Check if source file and GPT header file are of the same Autosar version */
#if ((GPT_AR_RELEASE_MAJOR_VERSION_C != GPT_AR_RELEASE_MAJOR_VERSION) || \
     (GPT_AR_RELEASE_MINOR_VERSION_C != GPT_AR_RELEASE_MINOR_VERSION) || \
     (GPT_AR_RELEASE_REVISION_VERSION_C != GPT_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Gpt.c and Gpt.h are different"
#endif
/* Check if source file and GPT header file are of the same Software version */
#if ((GPT_SW_MAJOR_VERSION_C != GPT_SW_MAJOR_VERSION) || \
     (GPT_SW_MINOR_VERSION_C != GPT_SW_MINOR_VERSION) || \
     (GPT_SW_PATCH_VERSION_C != GPT_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Gpt.c and Gpt.h are different"
#endif

#if (GPT_VENDOR_ID_C != GPT_IPW_VENDOR_ID)
    #error "Gpt.c and Gpt_Ipw.h have different vendor ids"
#endif
/* Check if source file and GPT Ipw header file are of the same Autosar version */
#if ((GPT_AR_RELEASE_MAJOR_VERSION_C != GPT_IPW_AR_RELEASE_MAJOR_VERSION) || \
     (GPT_AR_RELEASE_MINOR_VERSION_C != GPT_IPW_AR_RELEASE_MINOR_VERSION) || \
     (GPT_AR_RELEASE_REVISION_VERSION_C != GPT_IPW_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Gpt.c and Gpt_Ipw.h are different"
#endif
/* Check if source file and GPT Ipw header file are of the same Software version */
#if ((GPT_SW_MAJOR_VERSION_C != GPT_IPW_SW_MAJOR_VERSION) || \
     (GPT_SW_MINOR_VERSION_C != GPT_IPW_SW_MINOR_VERSION) || \
     (GPT_SW_PATCH_VERSION_C != GPT_IPW_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Gpt.c and Gpt_Ipw.h are different"
#endif

/* Check if source file and GPT header file are of the same vendor */
#if (GPT_VENDOR_ID_C != GPT_IRQ_VENDOR_ID)
    #error "Gpt.c and Gpt_Irq.h have different vendor ids"
#endif
/* Check if source file and GPT header file are of the same Autosar version */
#if ((GPT_AR_RELEASE_MAJOR_VERSION_C != GPT_IRQ_AR_RELEASE_MAJOR_VERSION) || \
     (GPT_AR_RELEASE_MINOR_VERSION_C != GPT_IRQ_AR_RELEASE_MINOR_VERSION) || \
     (GPT_AR_RELEASE_REVISION_VERSION_C != GPT_IRQ_AR_RELEASE_REVISION_VERSION)\
    )
    #error "AutoSar Version Numbers of Gpt.c and Gpt_Irq.h are different"
#endif
/* Check if source file and GPT header file are of the same Software version */
#if ((GPT_SW_MAJOR_VERSION_C != GPT_IRQ_SW_MAJOR_VERSION) || \
     (GPT_SW_MINOR_VERSION_C != GPT_IRQ_SW_MINOR_VERSION) || \
     (GPT_SW_PATCH_VERSION_C != GPT_IRQ_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Gpt.c and Gpt_Irq.h are different"
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
/**
* @brief This enumerated type allows the selection of channel status type.
*
*/
typedef enum
{
    GPT_STATUS_UNINITIALIZED = 0,               /**< @brief GPT channel status - uninitialized */
    GPT_STATUS_INITIALIZED   = 1,               /**< @brief GPT channel status - initialized */
    GPT_STATUS_STOPPED       = 2,               /**< @brief GPT channel status - stopped */
    GPT_STATUS_EXPIRED       = 3,               /**< @brief GPT channel status - expired */
    GPT_STATUS_RUNNING       = 4                /**< @brief GPT channel status - running */
} Gpt_ChannelStatusType;


/**
* @brief Gpt runtime status type - this is the type of the data structure including the
* runtime status informations of a channel.
*
*/
typedef struct
{
    /**< @brief GPT channel runtime status */
    Gpt_ChannelStatusType   eChannelStatus;
    /**< @brief GPT channel has notification enabled at runtime */
#if (GPT_ENABLE_DISABLE_NOTIFICATION_API == STD_ON)
    boolean                 bNotificationEnabled;
#endif

#if((GPT_WAKEUP_FUNCTIONALITY_API == STD_ON) && (GPT_REPORT_WAKEUP_SOURCE == STD_ON))
    /**< @brief GPT channel has wakeup enabled at runtime*/
    boolean                 bWakeupEnabled;
    /**< @brief GPT channel executed wakeup */
    boolean                 bWakeupGenerated;
#endif
} Gpt_ChannelInfoType;


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

#define GPT_START_SEC_VAR_INIT_UNSPECIFIED
/** @violates @ref GPT_C_REF_1 Only preprocessor statements and comments before "#include" */
/** @violates @ref GPT_C_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"

/**
* @brief          Global variable used for indicating the current GPT driver mode.
*/
/** @violates @ref GPT_C_REF_7 MISRA 2004 Rule 8.7, Global variables containing configuration */
static volatile Gpt_ModeType Gpt_eMode = GPT_MODE_NORMAL;

/**
* @brief          Global variable (pointer) used for storing the GPT driver configuration data.
*/
static const Gpt_ConfigType *Gpt_pConfig  = NULL_PTR;

#define GPT_STOP_SEC_VAR_INIT_UNSPECIFIED
/** @violates @ref GPT_C_REF_1 Only preprocessor statements and comments before "#include" */
/** @violates @ref GPT_C_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"



#define GPT_START_SEC_VAR_NO_INIT_UNSPECIFIED
/** @violates @ref GPT_C_REF_1 Only preprocessor statements and comments before "#include" */
/** @violates @ref GPT_C_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"

/**
* @brief         Global array variable used to store runtime internal context of each logic channel.
*/
static Gpt_ChannelInfoType Gpt_aChannelInfo[GPT_HW_CHANNEL_NUM];

/**
* @brief         Global array variable used to store for each channel the time value when it is
*                stopped
*/
static volatile Gpt_ValueType Gpt_aStopTime[GPT_HW_CHANNEL_NUM];

/**
* @brief         Global array variable used to store for each channel the time out value
*/
static volatile Gpt_ValueType Gpt_aTimeOutValue[GPT_HW_CHANNEL_NUM];

/**
* @brief         Global array variable used to store for each channel the time start value
*/
static volatile Gpt_ValueType Gpt_aTimeStartTick[GPT_HW_CHANNEL_NUM];

#define GPT_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/** @violates @ref GPT_C_REF_1 Only preprocessor statements and comments before "#include" */
/** @violates @ref GPT_C_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"


/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

#define GPT_START_SEC_CONFIG_DATA_UNSPECIFIED
/** @violates @ref GPT_C_REF_1 Only preprocessor statements and comments before "#include" */
/** @violates @ref GPT_C_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"
#if (GPT_PRECOMPILE_SUPPORT == STD_ON)
/* Extern declarations of GPT Pre compile configuration from Gpt_Cfg.c */
/** @violates @ref GPT_C_REF_7 MISRA 2004 Rule 8.7, Global variables containing configuration */
extern const Gpt_ConfigType Gpt_PBCfgVariantPredefined;
#endif
#define GPT_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/** @violates @ref GPT_C_REF_1 Only preprocessor statements and comments before "#include" */
/** @violates @ref GPT_C_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"


/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
#define GPT_START_SEC_CODE
/** @violates @ref GPT_C_REF_1 Only preprocessor statements and comments before "#include" */
/** @violates @ref GPT_C_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"

#if (GPT_DEV_ERROR_DETECT == STD_ON)
/**
 * @brief       This function validates the call for a specific channel
 * @details     This service is a non re entrant function on channel used for validating the calls
 *              for functions that use one channel
 *
 * @param[in]   u8ServiceId      The service id of the caller function
 * @param[in]   Channel          Numeric identifier of the GPT channel
 * @return      The validity of the function call
 * @retval      E_OK             The function call is valid
 * @retval      E_NOT_OK         The function call is invalid
 *
 * */
LOCAL_INLINE Std_ReturnType Gpt_ValidateChannelCall(uint8 u8ServiceId, Gpt_ChannelType channel)
{
    Std_ReturnType retVal = (Std_ReturnType)E_NOT_OK;

    /* If driver is not initialized report error */
    if (NULL_PTR == Gpt_pConfig)
    {
        (void)Det_ReportError((uint16)GPT_MODULE_ID, (uint8)GPT_INSTANCE_ID, (uint8)u8ServiceId, (uint8)GPT_E_UNINIT);
    }
    else
    {
        /* Check if the channel is in valid range */
        if (channel >= Gpt_pConfig->Gpt_uChannelCount)
        {
            (void)Det_ReportError((uint16)GPT_MODULE_ID, (uint8)GPT_INSTANCE_ID, (uint8)u8ServiceId, (uint8)GPT_E_PARAM_CHANNEL);
        }
        else
        {
            retVal = (Std_ReturnType)E_OK;
        }
    }

    return (retVal);
}

/**
 * @brief      This function validates the global call
 * @details    This service is a non re-entrant function used for validating the calls for functions
 *             that uses all the channels - Gpt_Init, Gpt_DeInit, Gpt_SetMode.
 *
 * @param[in]  u8ServiceId The service id of the caller function
 *
 * @return      The validity of the function call
 * @retval      E_OK     The function call is valid
 * @retval      E_NOT_OK The function call is invalid
 *
 * */
LOCAL_INLINE Std_ReturnType Gpt_ValidateGlobalCall(uint8 u8ServiceId)
{
    Std_ReturnType returnValue = (Std_ReturnType)E_NOT_OK;

    if (NULL_PTR == Gpt_pConfig)
    {
        if (GPT_INIT_ID == u8ServiceId)
        {
            returnValue = (Std_ReturnType)E_OK;
        }
        else
        {
            (void)Det_ReportError((uint16)GPT_MODULE_ID, (uint8)GPT_INSTANCE_ID, (uint8)u8ServiceId, (uint8)GPT_E_UNINIT);
        }
    }
    else
    {
        if (GPT_INIT_ID == u8ServiceId)
        {
            (void)Det_ReportError((uint16)GPT_MODULE_ID, (uint8)GPT_INSTANCE_ID, (uint8)u8ServiceId, (uint8)GPT_E_ALREADY_INITIALIZED);
        }
        else
        {
            returnValue = (Std_ReturnType)E_OK;
        }
    }

    return (returnValue);
}

/**
 * @brief           This function validate the channel notification capability for a
 *                  specific channel.
 *
 * @param[in]       u8ServiceId   The service id of the caller function
 * @param[in]       channel     Numeric identifier of the GPT channel
 *
 * @return          The validity of the function call
 * @retval          E_OK     The function call is valid
 * @retval          E_NOT_OK The function call is invalid
 *
 * */
LOCAL_INLINE Std_ReturnType Gpt_ValidateChannelNotification(uint8 u8ServiceId, Gpt_ChannelType channel)
{
    Std_ReturnType returnValue = (Std_ReturnType)E_NOT_OK;

    if (NULL_PTR == (*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_pfNotification)
    {
        (void)Det_ReportError((uint16)GPT_MODULE_ID, (uint8)GPT_INSTANCE_ID, (uint8)u8ServiceId, (uint8)GPT_E_PARAM_CHANNEL);
    }
    else
    {
        returnValue = (Std_ReturnType)E_OK;
    }

    return (returnValue);
}

/**
 * @brief       This function validate the channel wakeup capability for a specific channel.Only TMR32_4_CH_0 channel support.
 *
 * @param[in]   u8ServiceId  The service id of the caller function
 * @param[in]   channel      Numeric identifier of the GPT channel
 *
 * @return      The validity of the function call
 * @retval      E_OK     The function call is valid
 * @retval      E_NOT_OK The function call is invalid
 *
 * */
LOCAL_INLINE Std_ReturnType Gpt_ValidateChannelWakeup(uint8 u8ServiceId, Gpt_ChannelType channel)
{
    Std_ReturnType returnValue = (Std_ReturnType)E_NOT_OK;

    if ((boolean)FALSE == (*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_bEnableWakeup)
    {
        (void)Det_ReportError((uint16)GPT_MODULE_ID, (uint8)GPT_INSTANCE_ID, (uint8)u8ServiceId, (uint8)GPT_E_PARAM_CHANNEL);
    }
    else
    {
        returnValue = (Std_ReturnType)E_OK;
    }

    return (returnValue);
}

/**
 * @brief       This function validate the channel status related to the caller function
 *              and to a specific channel.
 *
 * @param[in]   u8ServiceId   The service id of the caller function
 * @param[in]   channel     Numeric identifier of the GPT channel
 *
 * @return          The validity of the function call
 * @retval          E_OK     The function call is valid
 * @retval          E_NOT_OK The function call is invalid
 *
 * */
LOCAL_INLINE Std_ReturnType Gpt_ValidateChannelStatus(uint8 u8ServiceId, Gpt_ChannelType channel)
{
    Std_ReturnType returnValue = (Std_ReturnType)E_NOT_OK;

#if (GPT_WAKEUP_FUNCTIONALITY_API == STD_ON)
#if (GPT_REPORT_WAKEUP_SOURCE == STD_ON)
    /* Do not start a not enabled wakeup channel in sleep mode */
    if (
         (GPT_MODE_SLEEP == Gpt_eMode) && \
         ((boolean)FALSE == Gpt_aChannelInfo[channel].bWakeupEnabled) && \
         (GPT_STARTTIMER_ID == u8ServiceId)
       )
    {
        (void)Det_ReportError((uint16)GPT_MODULE_ID,(uint8)GPT_INSTANCE_ID,(uint8)u8ServiceId,(uint8)GPT_E_INVALID_CALL);
    }
    else
    {
#endif
#endif
        if (GPT_STATUS_RUNNING == Gpt_aChannelInfo[channel].eChannelStatus)
        {
            (void)Det_ReportError((uint16)GPT_MODULE_ID, (uint8)GPT_INSTANCE_ID, (uint8)u8ServiceId, (uint8)GPT_E_BUSY);
        }
        else
        {
            returnValue = (Std_ReturnType)E_OK;
        }
#if (GPT_WAKEUP_FUNCTIONALITY_API == STD_ON)
#if (GPT_REPORT_WAKEUP_SOURCE == STD_ON)
    }
#endif
#endif
    return (returnValue);
}

/**
 * @brief           This function validate the mode that will be set in the driver.
 *
 * @param[in]       eMode  Specifies the operation mode
 *
 * @return          The validity of the function call
 * @retval          E_OK     The function call is valid
 * @retval          E_NOT_OK The function call is invalid
 *
 * */
LOCAL_INLINE Std_ReturnType Gpt_ValidateParamMode(Gpt_ModeType eMode)
{
    Std_ReturnType returnValue = (Std_ReturnType)E_NOT_OK;

    if ((GPT_MODE_SLEEP != eMode) && (GPT_MODE_NORMAL != eMode))
    {
        (void)Det_ReportError((uint16)GPT_MODULE_ID, (uint8)GPT_INSTANCE_ID, (uint8)GPT_SETMODE_ID, (uint8)GPT_E_PARAM_MODE);
    }
    else
    {
        returnValue = (Std_ReturnType)E_OK;
    }

    return (returnValue);
}

/**
 * @brief       This function validate the time value parameter related to a specific GPT channel.
 *
 * @param[in]   u8ServiceId  The service id of the caller function
 * @param[in]   channel      Numeric identifier of the GPT channel
 * @param[in]   value        The time value which is verified
 *
 * @return          The validity of the function call
 * @retval          E_OK     The function call is valid
 * @retval          E_NOT_OK The function call is invalid
 *
 * */
LOCAL_INLINE Std_ReturnType Gpt_ValidateParamValue(uint8 u8ServiceId, Gpt_ChannelType channel, Gpt_ValueType value)
{
    Std_ReturnType returnValue = (Std_ReturnType)E_NOT_OK;

    if (
         (value > (*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_uChannelTickValueMax) || \
         ((Gpt_ValueType)0U == value)
       )
    {
        (void)Det_ReportError((uint16)GPT_MODULE_ID, (uint8)GPT_INSTANCE_ID, u8ServiceId, (uint8)GPT_E_PARAM_VALUE);
    }
    else
    {
        returnValue = (Std_ReturnType)E_OK;
    }

    return (returnValue);
}

/**
 * @brief      This function validate the initialization pointer.
 *
 * @param[in]      configPtr        Pointer to a selected configuration structure.
 *
 * @return      The validity of the function call
 * @retval      E_OK     The function call is valid
 * @retval      E_NOT_OK The function call is invalid
 *
 * @implements  Gpt_ValidateParamPtrInit_Activity
 *
 * */
LOCAL_INLINE Std_ReturnType Gpt_ValidateParamPtrInit(const Gpt_ConfigType *configPtr)
{
    Std_ReturnType retVal = (Std_ReturnType)E_NOT_OK;

    /* Post build or link time variant. */
#if (GPT_PRECOMPILE_SUPPORT == STD_OFF)
    #if (GPT_DEV_ERROR_DETECT == STD_ON)
        if (NULL_PTR == configPtr)
        {
            (void)Det_ReportError((uint16)GPT_MODULE_ID,(uint8)GPT_INSTANCE_ID,(uint8)GPT_INIT_ID,(uint8)GPT_E_PARAM_POINTER);
        }
        else
        {
            retVal = (Std_ReturnType)E_OK;
        }
    #endif
    /* Precompile variant */
#elif (GPT_PRECOMPILE_SUPPORT == STD_ON)
    #if (GPT_DEV_ERROR_DETECT == STD_ON)
        if (NULL_PTR != configPtr)
        {
            (void)Det_ReportError((uint16)GPT_MODULE_ID,(uint8)GPT_INSTANCE_ID,(uint8)GPT_INIT_ID,(uint8)GPT_E_PARAM_POINTER);
        }
        else
        {
            retVal = (Std_ReturnType)E_OK;
        }
    #endif
#endif

   return (retVal);
}
#endif
/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

/*================================================================================================*/
#if (GPT_VERSION_INFO_API == STD_ON)
/**
* @brief   This function returns the version information of this module.
* @details This service returns the version information of this module. The version information
*          includes:
*                   Module Id
*                   Vendor Id
*                   Vendor specific version numbers
*
* @param[in]      None
* @param[out]     versioninfo - pointer to location to store version info
*
* @return         None
*
* @implements     Gpt_GetVersionInfo_Activity
*/
void Gpt_GetVersionInfo(Std_VersionInfoType *versioninfo)
{
#if (GPT_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR == versioninfo)
    {
        (void)Det_ReportError((uint16)GPT_MODULE_ID, (uint8)GPT_INSTANCE_ID, (uint8)GPT_GETVERSIONINFO_ID, (uint8)GPT_E_PARAM_POINTER);
    }
    else
#endif
    {
        versioninfo->vendorID         = (uint16)GPT_VENDOR_ID;
        versioninfo->moduleID         = (uint16)GPT_MODULE_ID;
        versioninfo->sw_major_version = (uint8)GPT_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = (uint8)GPT_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = (uint8)GPT_SW_PATCH_VERSION;
    }

    return;
}
#endif

/**
* @brief   GPT driver initialization function.
* @details Service for driver initialization. The Initialization function shall initialize all
*          relevant registers of the configured hardware with the values of the structure referenced
*          by the parameter ConfigPtr.
*          All time units used within the API services of the GPT driver shall be of the unit ticks.
*          This function shall disable all interrupt notifications,controlled by the GPT driver.
*          This function shall only initialize the configured resources. Resources that are
*          not configured in the configuration file shall not be touched.
*          The following rules regarding initialization of controller registers shall apply
*          to the GPT Driver implementation:
*          [1] If the hardware allows for only one usage of the register, the driver
*              module implementing that functionality is responsible for initializing the register
*          [2] If the register can affect several hardware modules and if it is an IO register it
*              shall be initialized by the PORT driver
*          [3] If the register can affect several hardware modules and if it is not an IO register
*              it shall be initialized by the MCU driver
*          [4] One-time writable registers that require initialization directly after reset shall be
*              initialized by the startup code
*          [5] All other registers shall be initialized by the startup code
*
* @param[in]     configPtr    Pointer to a selected configuration structure
* @param[out]    None
*
* @return        None
*
* @implements    Gpt_Init_Activity
*/
void Gpt_Init(const Gpt_ConfigType *configPtr)
{
    Gpt_ChannelType channel;

#if (GPT_DEV_ERROR_DETECT == STD_ON)
    /*Validate the calling context*/
    if ((Std_ReturnType)E_OK == Gpt_ValidateGlobalCall(GPT_INIT_ID))
    {
        if ((Std_ReturnType)E_OK == Gpt_ValidateParamPtrInit(configPtr))
        {
#endif
#if (GPT_PRECOMPILE_SUPPORT == STD_ON)

            Gpt_pConfig = &Gpt_PBCfgVariantPredefined;
            (void)configPtr;
#else
            Gpt_pConfig = configPtr;
#endif
            /*Initialize for each channel the runtime status informations.*/
            for (channel = 0U; channel < (Gpt_ChannelType)Gpt_pConfig->Gpt_uChannelCount; channel++)
            {
#if (GPT_ENABLE_DISABLE_NOTIFICATION_API == STD_ON)
                /*Disable notification*/
                Gpt_aChannelInfo[channel].bNotificationEnabled = (boolean)FALSE;
#endif
#if ((GPT_WAKEUP_FUNCTIONALITY_API == STD_ON) && (GPT_REPORT_WAKEUP_SOURCE == STD_ON))
                /*Disable wakeup*/
                Gpt_aChannelInfo[channel].bWakeupEnabled = (boolean)FALSE;
                /*Clear wakeup generation status*/
                Gpt_aChannelInfo[channel].bWakeupGenerated = (boolean)FALSE;
#endif
                /* Initialize the running information of the channel*/
                Gpt_aChannelInfo[channel].eChannelStatus = GPT_STATUS_INITIALIZED;
                Gpt_aStopTime[channel] = 0U;
                Gpt_aTimeStartTick[channel] = 0U;
                Gpt_aTimeOutValue[channel] = 0xFFFFFFFFU;

                /*Initialize hardware timer channel.*/
                Gpt_Ipw_Init(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig));
                if ((boolean)FALSE == (*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig.Gpt_bFreezeEnable)
                {
                    Gpt_aChannelInfo[channel].eChannelStatus = GPT_STATUS_RUNNING;
                }
            }

            /*Set the driver to normal mode*/
            Gpt_eMode = GPT_MODE_NORMAL;
#if (GPT_DEV_ERROR_DETECT == STD_ON)
        }
    }
#endif

    return;
}

#if (GPT_DEINIT_API == STD_ON)
/**
* @brief   GPT driver de-initialization function.
* @details Service for de-initializing all hardware timer channels to their power on reset
*          state.
*          The state of the peripheral after DeInit shall be the same as after power on
*          reset.
*          The service influences only the peripherals, which are allocated by static
*          configuration and the runtime configuration set passed by the previous call of Gpt_Init()
*          The driver needs to be initialized before calling Gpt_DeInit(). Otherwise, the
*          function Gpt_DeInit shall raise the development error GPT_E_UNINIT and leave the desired
*          de-initialization functionality without any action.
*
* @param[in]     None
* @param[out]    None
*
* @return        None
*
* @implements   Gpt_DeInit_Activity
*/
void Gpt_DeInit(void)
{
    Gpt_ChannelType channel;
    Std_ReturnType  allChannelStatus = (Std_ReturnType)E_OK;

#if (GPT_DEV_ERROR_DETECT == STD_ON)
    if ((Std_ReturnType)E_OK == Gpt_ValidateGlobalCall(GPT_DEINIT_ID))
    {
        /* Initialize for each channel the runtime status informations.*/
        for (channel = 0U; channel < (Gpt_ChannelType)Gpt_pConfig->Gpt_uChannelCount; channel++)
        {
            /*Check if the channel is not running.*/
            if((Std_ReturnType)E_NOT_OK == Gpt_ValidateChannelStatus(GPT_DEINIT_ID, channel))
            {
                allChannelStatus = (Std_ReturnType)E_NOT_OK;
                break;
            }
        }
#endif
        if ((Std_ReturnType)E_OK == allChannelStatus)
        {
            for (channel = 0U; channel < (Gpt_ChannelType)Gpt_pConfig->Gpt_uChannelCount; channel++)
            {
#if (GPT_ENABLE_DISABLE_NOTIFICATION_API == STD_ON)
                /*Disable notification*/
                Gpt_aChannelInfo[channel].bNotificationEnabled = (boolean)FALSE;
#endif
#if ((GPT_WAKEUP_FUNCTIONALITY_API == STD_ON) && (GPT_REPORT_WAKEUP_SOURCE == STD_ON))
                /*Disable wakeup*/
                Gpt_aChannelInfo[channel].bWakeupEnabled = (boolean)FALSE;
                /*Clear wakeup generation status*/
                Gpt_aChannelInfo[channel].bWakeupGenerated = (boolean)FALSE;
#endif
                SchM_Enter_Gpt_GPT_EXCLUSIVE_AREA_00();
                {
                    /* De initialize the running information of the channel*/
                    Gpt_aChannelInfo[channel].eChannelStatus = GPT_STATUS_UNINITIALIZED;
                }
                SchM_Exit_Gpt_GPT_EXCLUSIVE_AREA_00();

                Gpt_aStopTime[channel] = 0U;

                Gpt_Ipw_DeInit(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig));
            }

            /* Writing NULL to configuration pointer is mandatory because that variable
            is used to test the initialization of the driver */
            Gpt_pConfig = NULL_PTR;
        }
#if (GPT_DEV_ERROR_DETECT == STD_ON)
    }
#endif

    return;
}
#endif

#if (GPT_TIME_ELAPSED_API == STD_ON)
/**
* @brief   GPT driver function for fetching the elapsed timer value.
* @details Service for querying the time already elapsed.
*          In one shot mode, this is the value relative to the point in time, the channel has been
*          started with Gpt_StartTimer.
*          In continuous mode, the function returns the timer value relative to the last timeout or
*          the start of the channel.
*          All time units used within the API services of the GPT driver shall be of the unit ticks.
*          Usage of re-entrant capability is only allowed if the callers take care that
*          there is no simultaneous usage of the same channel.
*          To get times out of register values it is necessary to know the oscillator frequency, pre
*          prescalers and so on. Since these settings are made in MCU and(or) in other modules it is
*          not possible to calculate such times. Hence the conversions between time and ticks shall
*          be part of an upper layer.
*          The driver needs to be initialized before calling Gpt_GetTimeElapsed(). Otherwise, the
*          function shall raise the development error GPT_E_UNINIT and return 0.
*
* @param[in]   channel - channel id
* @param[out]  None
*
* @return  Gpt_ValueType - Elapsed Time in number of ticks
*
* @implements Gpt_GetTimeElapsed_Activity
*/
Gpt_ValueType Gpt_GetTimeElapsed(Gpt_ChannelType channel)
{
    Gpt_HwChannelInfoType returnHwChannelInfo;
    Gpt_ValueType returnValue = (Gpt_ValueType)0U;

    returnHwChannelInfo.bChannelRollover = (boolean)FALSE;
    returnHwChannelInfo.uTargetTime = (Gpt_ValueType)0U;
#if (GPT_DEV_ERROR_DETECT == STD_ON)
    if ((Std_ReturnType)E_OK == Gpt_ValidateChannelCall(GPT_TIMEELAPSED_ID, channel))
    {
#endif
        /* Gpt_Ipw_GetTimeElapsed() shall be called first, because the occurred ISRs can change
           the logical channel state between the checking of logical channel state and timestamp
           retrieval */
        returnValue = Gpt_Ipw_GetTimeElapsed(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig), &returnHwChannelInfo);
        if((boolean)TRUE == returnHwChannelInfo.bChannelRollover)
        {
            returnValue = returnHwChannelInfo.uTargetTime - Gpt_aTimeStartTick[channel];
        }
        else
        {
            returnValue = returnValue - Gpt_aTimeStartTick[channel];
        }
        /*Check the channel status*/
        switch(Gpt_aChannelInfo[channel].eChannelStatus)
        {
            case GPT_STATUS_RUNNING:
            {
                /* If Gpt timer is in ONE-SHOT mode,the interrupt is enabled automatically.So that the logical channel timer
                   state can be set to GPT_STATUS_EXPIRED in ISR routine. But the logical channel timer state may not synchonised */
                if (
                     ((boolean)TRUE == returnHwChannelInfo.bChannelRollover) && \
                     (GPT_CH_MODE_ONESHOT == (*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_eChannelMode)
                   )
                {
                    /*The timer has already expired.The hardware timer status is not yet
                    synchronised with the logical timer status*/
                    returnValue = returnHwChannelInfo.uTargetTime - Gpt_aTimeStartTick[channel];
                }
            }break;

            case GPT_STATUS_INITIALIZED:
            {
                returnValue = (Gpt_ValueType)0;
            }break;

            case GPT_STATUS_STOPPED:
            {
                /*Return elapsed time at the when the channel was stopped*/
                returnValue = Gpt_aStopTime[channel];
            }break;

            case GPT_STATUS_EXPIRED:
            {
                returnValue = returnHwChannelInfo.uTargetTime - Gpt_aTimeStartTick[channel];
            }break;

            default:
                /*Only the above four channel states are allowed when this function is called*/
                break;
        }
#if (GPT_DEV_ERROR_DETECT == STD_ON)
    }
#endif

    return (returnValue);
}
#endif

#if (GPT_TIME_REMAINING_API == STD_ON)
/**
* @brief   GPT driver function for fetching the remaining timer value.
* @details This function returns the timer value remaining until the next timeout period will
*          expire (calculated by the normal operation function by subtracting the timeout minus
*          the current timer value and returning the absolute value)
*          All time units used within the API services of the GPT driver shall be of the unit ticks.
*          Usage of re-entrant capability is only allowed if the callers take care that there is no
*          simultaneous usage of the same channel.
*          To get times out of register values it is necessary to know the oscillator frequency,
*          pre-scalers and so on. Since these settings are made in MCU and(or) in other modules it is
*          not possible to calculate such times. Hence the conversions between time and ticks shall
*          be part of an upper layer.
*          The driver needs to be initialized before calling Gpt_GetTimeRemaining(). Otherwise, the
*          function shall raise the development error GPT_E_UNINIT and return 0.
*
* @param[in]   channel - channel id
* @param[out]  None
*
* @return  Gpt_ValueType - Remaining Time in number of ticks
*
* @implements    Gpt_GetTimeRemaining_Activity
*/
Gpt_ValueType Gpt_GetTimeRemaining(Gpt_ChannelType channel)
{
    Gpt_HwChannelInfoType returnHwChannelInfo;
    Gpt_ValueType returnValue = (Gpt_ValueType)0;

    returnHwChannelInfo.bChannelRollover = (boolean)FALSE;
    returnHwChannelInfo.uTargetTime = (Gpt_ValueType)0;
#if (GPT_DEV_ERROR_DETECT == STD_ON)
    if((Std_ReturnType)E_OK == Gpt_ValidateChannelCall(GPT_TIMEREMAINING_ID, channel))
    {
#endif
        returnValue = Gpt_Ipw_GetTimeElapsed(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig), &returnHwChannelInfo);

        /*Check the channel status*/
        switch(Gpt_aChannelInfo[channel].eChannelStatus)
        {
            case GPT_STATUS_RUNNING:
            {
                /*Check if channel counter has already roll-over*/
                if( ((boolean)TRUE == returnHwChannelInfo.bChannelRollover) && \
                    (GPT_CH_MODE_ONESHOT == (*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_eChannelMode)
                  )
                {
                    /*The timer has already expired.The hardware timer status is not yet
                    synchronised with the logical timer status*/
                    returnValue = (Gpt_ValueType)0;
                }
                else
                {
                    /*Calculate remaining time from elapsed time*/
                    returnValue = returnHwChannelInfo.uTargetTime - returnValue;
                }
            }
            break;

            case GPT_STATUS_INITIALIZED:
            {
                returnValue = (Gpt_ValueType)0;
            }
            break;

            case GPT_STATUS_STOPPED:
            {
                returnValue = returnHwChannelInfo.uTargetTime - Gpt_aStopTime[channel];
            }
            break;

            case GPT_STATUS_EXPIRED:
            {
                returnValue = (Gpt_ValueType)0;
            }
            break;

            default:
                /*Only the above four channel states are allowed when this function is called*/
                break;
        }
#if (GPT_DEV_ERROR_DETECT == STD_ON)
    }
#endif
    return(returnValue);
}
#endif

/**
* @brief   GPT driver function for starting a timer channel.
* @details The function Gpt_StartTimer shall start the selected timer channel with a defined
*          time-out period.
*          The function Gpt_StartTimer shall invoke the configured notification for that channel
*          (see also GPT292) after the time-out period referenced via the parameter value (if
*          enabled).
*          All time units used within the API services of the GPT driver shall be of the unit ticks.
*          In production mode no error is generated. The rational is that it adds no
*          additional functionality to the driver. In this case the timer will be restarted with the
*          time-out value, given as a parameter to the service.
*          Usage of re-entrant capability is only allowed if the callers take care that
*          there is no simultaneous usage of the same channel.
*          To get times out of register values it is necessary to know the oscillator
*          frequency, pre-scalers and so on. Since these settings are made in MCU and(or) in other
*          modules it is not possible to calculate such times. Hence the conversions between time
*          and ticks shall be part of an upper layer.
*          The driver needs to be initialized before calling Gpt_StartTimer(). Otherwise, the
*          function Gpt_StartTimer shall raise the development error GPT_E_UNINIT.
*
* @param[in]     channel channel id
* @param[in]     value   time-out period (in number of ticks) after a notification or a
*                        wakeup event shall occur
* @param[out]   None
*
* @return       None
*
* @implements    Gpt_StartTimer_Activity
*/
void Gpt_StartTimer(Gpt_ChannelType channel, Gpt_ValueType value)
{
#if (GPT_DEV_ERROR_DETECT == STD_ON)
    if((Std_ReturnType)E_OK == Gpt_ValidateChannelCall(GPT_STARTTIMER_ID, channel))
    {
        if ((Std_ReturnType)E_OK == Gpt_ValidateChannelStatus(GPT_STARTTIMER_ID, channel))
        {
            if ((Std_ReturnType)E_OK == Gpt_ValidateParamValue(GPT_STARTTIMER_ID, channel, value))
            {
#endif
                /*Enable hardware interrupts for the one-shot mode to set the status of channel */
                if (GPT_CH_MODE_ONESHOT == (*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_eChannelMode)
                {
                    Gpt_Ipw_EnableInterrupt(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig));
                }

                /* Change GPT channel status.Channel status change shall be made before to start
                the hardware in order to not change the channel status from EXPIRED to RUNNING*/
                SchM_Enter_Gpt_GPT_EXCLUSIVE_AREA_01();
                {
                    Gpt_aChannelInfo[channel].eChannelStatus = GPT_STATUS_RUNNING;
                }
                /* Current counter value */
                Gpt_aTimeStartTick[channel] = REG_READ32(TMR32_CNT_VAL_REG_ADDR32(TMR32_MODULE_INDEX_U32((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig.Gpt_u8HwChannel)));
                SchM_Exit_Gpt_GPT_EXCLUSIVE_AREA_01();
                Gpt_aTimeOutValue[channel] = value;

                /* Call low level start timer */
                Gpt_Ipw_StartTimer(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig), value+Gpt_aTimeStartTick[channel]);
#if (GPT_DEV_ERROR_DETECT == STD_ON)
            }
        }
    }
#endif
    return;
}

/**
* @brief   GPT driver function for stopping a timer channel.
* @details Service for stopping the selected timer channel
*          Stopping a timer channel, not been started before will not return a development error
*          Timer channels configured in one shot mode are stopped automatically, when the
*          time-out period has expired.
*          Usage of re-entrant capability is only allowed if the callers take care that
*          there is no simultaneous usage of the same channel.
*          The driver needs to be initialized before calling Gpt_StopTimer(). Otherwise,
*          the function shall raise the development error GPT_E_UNINIT.
*
* @param[in]     channel        channel id
* @param[out]   None
*
* @return       None
*
* @implements   Gpt_StopTimer_Activity
*/
void Gpt_StopTimer(Gpt_ChannelType channel)
{
    Gpt_HwChannelInfoType returnHwChannelInfo;
    Gpt_ValueType uElapsedTime;

    returnHwChannelInfo.bChannelRollover = (boolean)FALSE;
    returnHwChannelInfo.uTargetTime = (Gpt_ValueType)0;
#if (GPT_DEV_ERROR_DETECT == STD_ON)
    if((Std_ReturnType)E_OK == Gpt_ValidateChannelCall(GPT_STOPTIMER_ID, channel))
    {
#endif
        /* Gpt_Ipw_GetTimeElapsed() shall be called first, because the occurred ISRs can change
           the logical channel state between the checking of logical channel state and timestamps
           retrieval */
        /* Get the elapsed time for later use by other API calls */
        uElapsedTime = Gpt_Ipw_GetTimeElapsed((&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig)), &returnHwChannelInfo);

        /*Check the logical cchannel status*/
        if (GPT_STATUS_RUNNING == Gpt_aChannelInfo[channel].eChannelStatus)
        {
            /* Call low level stop timer */
            Gpt_Ipw_StopTimer(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig));

            SchM_Enter_Gpt_GPT_EXCLUSIVE_AREA_02();
            {
                if (
                     ((boolean)TRUE == returnHwChannelInfo.bChannelRollover) && \
                     (GPT_CH_MODE_ONESHOT == (*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_eChannelMode)
                   )
                {
                    /*This action could be executed only when the function is called during a critical
                    section implemented by disabling all interrupts*/
                    /*Set channel status to EXPIRED*/
                    Gpt_aChannelInfo[channel].eChannelStatus = GPT_STATUS_EXPIRED;
                }
                else
                {
                    /* Store the stopping time for later use by other API calls*/
                    Gpt_aStopTime[channel] = uElapsedTime;

                    /* Set GPT channel status to stopped*/
                    Gpt_aChannelInfo[channel].eChannelStatus = GPT_STATUS_STOPPED;
                }
            }
            SchM_Exit_Gpt_GPT_EXCLUSIVE_AREA_02();
        }
#if (GPT_DEV_ERROR_DETECT == STD_ON)
    }
#endif

    return;
}

#if (GPT_ENABLE_DISABLE_NOTIFICATION_API == STD_ON)
/**
* @brief   GPT driver function for enabling the notification for a timer channel.
* @details Service for enabling the notification for a channel during runtime.
*          This function can be called, while the timer is already running.
*          Usage of re-entrant capability is only allowed if the callers take care that
*          there is no simultaneous usage of the same channel.
*          The driver needs to be initialized before calling Gpt_EnableNotification(). Otherwise,
*          the function Gpt_EnableNotification shall raise the development error GPT_E_UNINIT.
*
* @param[in]     channel        channel id
* @param[out]   None
*
* @return       None
*
* @implements   Gpt_EnableNotification_Activity
*/
void Gpt_EnableNotification(Gpt_ChannelType channel)
{
#if (GPT_DEV_ERROR_DETECT == STD_ON)
    if((Std_ReturnType)E_OK == Gpt_ValidateChannelCall(GPT_ENABLENOTIFICATION_ID, channel))
    {
        if ((Std_ReturnType)E_OK == Gpt_ValidateChannelNotification(GPT_ENABLENOTIFICATION_ID, channel))
        {
#endif
            /* Set the enable notification attribute */
            Gpt_aChannelInfo[channel].bNotificationEnabled = (boolean)TRUE;

            if (GPT_MODE_NORMAL == Gpt_eMode)
            {
                /*Enable hardware interrupts*/
                Gpt_Ipw_EnableInterrupt(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig));
            }
#if (GPT_DEV_ERROR_DETECT == STD_ON)
        }
    }
#endif

    return;
}
#endif

#if (GPT_ENABLE_DISABLE_NOTIFICATION_API == STD_ON)
/**
* @brief   GPT driver function for disabling the notification for a timer channel.
* @details Service for disabling the notification for a channel during runtime.
*          This function can be called, while the timer is already running
*          When disabled, no notification will be sent. When re-enabled again, the user
*          will not be notified of events, occurred while notifications have been disabled.
*          Usage of re-entrant capability is only allowed if the callers take care that
*          there is no simultaneous usage of the same channel.
*          The driver needs to be initialized before calling Gpt_DisableNotification().
*          Otherwise, the function shall raise the development error GPT_E_UNINIT.
*
* @param[in]     channel        channel id
* @param[out]   None
*
* @return       None
*
* @implements   Gpt_DisableNotification_Activity
*/
void Gpt_DisableNotification(Gpt_ChannelType channel)
{
#if (GPT_DEV_ERROR_DETECT == STD_ON)
    if((Std_ReturnType)E_OK == Gpt_ValidateChannelCall(GPT_DISABLENOTIFICATION_ID, channel))
    {
        if ((Std_ReturnType)E_OK == Gpt_ValidateChannelNotification(GPT_DISABLENOTIFICATION_ID, channel))
        {
#endif
            /* Set the enable notification attribute */
            Gpt_aChannelInfo[channel].bNotificationEnabled = (boolean)FALSE;

            /* Disable hardware interrupts if the channel is not running in the ONE-SHUT mode.
               This is needed because the channel state is updated by ISR for ONE-SHOT mode */
            if (
                 (GPT_MODE_NORMAL == Gpt_eMode) && \
                 (
                   (GPT_CH_MODE_CONTINUOUS == (*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_eChannelMode) || \
                   (GPT_STATUS_RUNNING != Gpt_aChannelInfo[channel].eChannelStatus)
                 )
               )
            {
                /*Disable hardware interrupts*/
                Gpt_Ipw_DisableInterrupt(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig));
            }
#if (GPT_DEV_ERROR_DETECT == STD_ON)
        }
    }
#endif

    return;
}
#endif

#if (GPT_WAKEUP_FUNCTIONALITY_API == STD_ON)
/**
* @brief   GPT driver function for setting the operation mode.
* @details Service for GPT mode selection. This service shall set the operation mode to the given
*          mode parameter .
*          When sleep mode is requested, the ECU State Manager calls Gpt_SetMode with mode
*          parameter "GPT_MODE_SLEEP" and prepares the GPT for sleep mode. The MCU Driver is then
*          putting the controller into SLEEP mode
*          The driver needs to be initialized before calling Gpt_SetMode(). Otherwise, the
*          function Gpt_SetMode shall raise the development error GPT_E_UNINIT.
*
* @param[in]    Mode        operation mode
* @param[out]   None
*
* @return       None
*
* @implements     Gpt_SetMode_Activity
*/
void Gpt_SetMode(Gpt_ModeType Mode)
{
    Gpt_HwChannelInfoType returnHwChannelInfo;
    Gpt_ValueType uElapsedTime = 0U;
    Gpt_ChannelType channel;

    returnHwChannelInfo.bChannelRollover = (boolean)FALSE;
    returnHwChannelInfo.uTargetTime = (Gpt_ValueType)0;

#if (GPT_DEV_ERROR_DETECT == STD_ON)
    if((Std_ReturnType)E_OK == Gpt_ValidateGlobalCall(GPT_SETMODE_ID))
    {
        if((Std_ReturnType)E_OK == Gpt_ValidateParamMode(Mode))
        {
#endif
            /* Implements the behaviour for the sleep mode */
            if (GPT_MODE_SLEEP == Mode)
            {
                for (channel = 0U; channel < (Gpt_ChannelType)Gpt_pConfig->Gpt_uChannelCount; channel++)
                {
                    /* Check for wakeup enabled channel*/
                    if ((boolean)TRUE == Gpt_aChannelInfo[channel].bWakeupEnabled)
                    {
                        /*Enable hardware interrupts*/
                        Gpt_Ipw_EnableInterrupt(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig));
                    }
                    /* Disable interrupts and stop the channel*/
                    else
                    {
                        /*Disable hardware interrupts*/
                        Gpt_Ipw_DisableInterrupt(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig));

                        /* Gpt_Ipw_GetTimeElapsed() shall be called first, because the occurred ISRs
                           can change the logical channel state between the checking of logical channel
                           state and timestamp retrieval*/
                        /* Get the elapsed  time  for later use by other API calls */
                        uElapsedTime = Gpt_Ipw_GetTimeElapsed(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig), &returnHwChannelInfo);

                        /*Stop the running timer*/
                        if (GPT_STATUS_RUNNING == Gpt_aChannelInfo[channel].eChannelStatus)
                        {
                            SchM_Enter_Gpt_GPT_EXCLUSIVE_AREA_03();

                            if (
                                    ((boolean)TRUE == returnHwChannelInfo.bChannelRollover) && \
                                    (GPT_CH_MODE_ONESHOT == (*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_eChannelMode)
                                )
                            {
                                /*This action could be executed only when the function is called
                                during a critical section implemented by disabling all interrupts*/
                                /*Set the channel status to EXPIRED*/
                                Gpt_aChannelInfo[channel].eChannelStatus = GPT_STATUS_EXPIRED;
                            }
                            else
                            {
                                /* Store the stopping time for later use by other API calls*/
                                Gpt_aStopTime[channel] = uElapsedTime;
                                /* Set the channel status to STOPPED*/
                                Gpt_aChannelInfo[channel].eChannelStatus = GPT_STATUS_STOPPED;
                            }

                            SchM_Exit_Gpt_GPT_EXCLUSIVE_AREA_03();

                            /* Call low level stop timer */
                            Gpt_Ipw_StopTimer(&(*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig);
                        }
                    }
                }

                /*Set the driver mode to sleep */
                Gpt_eMode = GPT_MODE_SLEEP;
            }
            else
            {
                for (channel = 0U; channel < (Gpt_ChannelType)Gpt_pConfig->Gpt_uChannelCount; channel++)
                {
                    if ((boolean)TRUE == Gpt_aChannelInfo[channel].bNotificationEnabled)
                    {
                        /*Enable hardware interrupts*/
                        Gpt_Ipw_EnableInterrupt(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig));
                    }
                    else
                    {
                        /* Disable hardware interrupts if the channel is not running in the ONE-SHUT mode.
                           This is needed because the channel state is updated by ISR for ONE-SHOT mode  */
                        if(
                            (GPT_STATUS_RUNNING != Gpt_aChannelInfo[channel].eChannelStatus) || \
                            (GPT_CH_MODE_CONTINUOUS == (*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_eChannelMode)
                          )
                        {
                            /*Disable hardware interrupts*/
                            Gpt_Ipw_DisableInterrupt(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig));
                        }
                    }
                }

                /*Set the driver mode to normal mode*/
                Gpt_eMode = GPT_MODE_NORMAL;
            }
#if (GPT_DEV_ERROR_DETECT == STD_ON)
        }
    }
#endif

    return;
}
#endif

#if (GPT_WAKEUP_FUNCTIONALITY_API == STD_ON)
/**
* @brief   GPT driver function for disabling the wakeup interrupt invocation for a timer channel.
* @details This service shall disable the wakeup interrupt invocation of a single GPT
*          channel.
*          Usage of re-entrant capability is only allowed if the callers take care that
*          there is no simultaneous usage of the same channel.
*          The driver needs to be initialized before calling Gpt_DisableWakeup(). Otherwise, the
*          function Gpt_DisableWakeup shall raise the development error GPT_E_UNINIT.
*
* @param[in]    channel        channel id
* @param[out]   None
*
* @return       None
*
* @implements   Gpt_DisableWakeup_Activity
*/
void Gpt_DisableWakeup(Gpt_ChannelType channel)
{
#if (GPT_DEV_ERROR_DETECT == STD_ON)
    if((Std_ReturnType)E_OK == Gpt_ValidateChannelCall(GPT_DISABLEWAKEUP_ID, channel))
    {
        if((Std_ReturnType)E_OK == Gpt_ValidateChannelWakeup(GPT_DISABLEWAKEUP_ID, channel))
        {
#endif
            /* Set the enable wakeup attribute */
            Gpt_aChannelInfo[channel].bWakeupEnabled = (boolean)FALSE;

            /* Disable hardware interrupts if the channel is not running in the ONE-SHUT mode.
               This is needed because the channel state is updated by ISR for ONE-SHOT mode */
            if (
                 (GPT_MODE_SLEEP == Gpt_eMode) && \
                 (
                  (GPT_CH_MODE_CONTINUOUS == (*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_eChannelMode) || \
                  (GPT_STATUS_RUNNING != Gpt_aChannelInfo[channel].eChannelStatus)
                 )
               )
            {
                /*Disable hardware interrupts*/
                Gpt_Ipw_DisableInterrupt(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig));
            }
#if (GPT_DEV_ERROR_DETECT == STD_ON)
        }
    }
#endif

    return;
}
#endif

#if (GPT_WAKEUP_FUNCTIONALITY_API == STD_ON)
/**
* @brief   GPT driver function for enabling the wakeup interrupt invocation for a timer channel.
* @details This service shall re-enable the wakeup interrupt invocation of a single GPT
*          channel.
*          If supported by hardware and enabled, an internal hardware timer can serve as a
*          wakeup source
*          Usage of re-entrant capability is only allowed if the callers take care that
*          there is no simultaneous usage of the same channel.
*
* @param[in]     channel        channel id
* @param[out]   None
*
* @return       None
*
* @implements   Gpt_EnableWakeup_Activity
*/
void Gpt_EnableWakeup(Gpt_ChannelType channel)
{
#if (GPT_DEV_ERROR_DETECT == STD_ON)
    if((Std_ReturnType)E_OK == Gpt_ValidateChannelCall(GPT_ENABLEWAKEUP_ID, channel))
    {
        if((Std_ReturnType)E_OK == Gpt_ValidateChannelWakeup(GPT_ENABLEWAKEUP_ID, channel))
        {
#endif
            /* Functionality implementation */
            /* Set the enable wakeup attribute */
            Gpt_aChannelInfo[channel].bWakeupEnabled = (boolean)TRUE;

            if (GPT_MODE_SLEEP == Gpt_eMode)
            {
                /*Enable hardware interrupts*/
                Gpt_Ipw_EnableInterrupt(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig));
            }
#if (GPT_DEV_ERROR_DETECT == STD_ON)
        }
    }
#endif
    return;
}
#endif

#if (GPT_WAKEUP_FUNCTIONALITY_API == STD_ON)
/**
* @brief   GPT driver function for checking if a wakeup capable GPT channel is the source for a
*          wakeup event.
* @details Checks if a wakeup capable GPT channel is the source for a wakeup event and calls the ECU
*          state manager service EcuM_SetWakeupEvent in case of a valid GPT channel wakeup event.
*          The driver needs to be initialized before calling Gpt_CheckWakeup(). Otherwise, the
*          function Gpt_CheckWakeup shall raise the development error GPT_E_UNINIT.
*
* @param[in]     wakeupSource        wakeup source
* @param[out]   None
*
* @return       None
*
* @implements   Gpt_CheckWakeup_Activity
*/
void Gpt_CheckWakeup(EcuM_WakeupSourceType wakeupSource)
{
    Gpt_ChannelType channel;

#if (GPT_DEV_ERROR_DETECT == STD_ON)
    /* Validate the driver calling context */
    if((Std_ReturnType)E_OK == Gpt_ValidateGlobalCall(GPT_CHECKWAKEUP_ID))
    {
#endif
        for (channel = 0U; channel < (Gpt_ChannelType)Gpt_pConfig->Gpt_uChannelCount; channel++)
        {
            if (
                 ((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_uWakeupSource == wakeupSource) && \
                 ((boolean)TRUE == Gpt_aChannelInfo[channel].bWakeupGenerated)
               )
            {
                /*Reset the wakeup flag */
                Gpt_aChannelInfo[channel].bWakeupGenerated = (boolean)FALSE;

                /* Calling EcuM_SetWakeupEvent and exit*/
                EcuM_SetWakeupEvent(wakeupSource);

                break;
            }
        }
#if (GPT_DEV_ERROR_DETECT == STD_ON)
    }
#endif
    return;
}
#endif /* GPT_WAKEUP_FUNCTIONALITY_API */

#if(GPT_PREDEFTIMER_FUNCTIONALITY_API == STD_ON)
/*================================================================================================*/
/**
* @brief     Provides the current value of the given predefined free-running timer
* @details   This is a dummy function .
*
* @param[in] PredefTimer: Gpt_PredefTimerType ( GPT_PREDEF_TIMER_1US_16BIT,
                                                GPT_PREDEF_TIMER_1US_24BIT,
                                                GPT_PREDEF_TIMER_1US_32BIT
                                                GPT_PREDEF_TIMER_100US_32BIT)
*            TimeValuePtr: Pointer to time value destination data in RAM
* @pre            Gpt_Init must be called before.
* @implements     Gpt_GetPredefTimerValue_Activity
*/
Std_ReturnType Gpt_GetPredefTimerValue(Gpt_PredefTimerType PredefTimer, uint32* TimeValuePtr)
{
    /* Dummy Function*/
    return E_OK;
}
#endif

/**
* @brief   Gpt common handler to implements generic part of the ISR.
* @details Generic function used by all interrupt service routines to call notification
*          functions  and wakeup the EcuM
*
* @param[in]     u8MapTableIndex      generic index used to access the map table
* @param[out]   None
*
* @return       None
*
* @implements   Gpt_ProcessCommonInterrupt_Activity
*/
void Gpt_ProcessCommonInterrupt(uint8 u8MapTableIndex)
{
    Gpt_ChannelType channel;

    if (NULL_PTR != Gpt_pConfig)
    {
        /* Extract the logical channel from the hardware to logic map table */
        channel = Gpt_pConfig->Gpt_aHw2LogicChannelMap[u8MapTableIndex];

        /*Stop the timer for one-shot mode*/
        if (GPT_CH_MODE_ONESHOT == (*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_eChannelMode)
        {
            /*Stop channel*/
            Gpt_Ipw_StopTimer(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig));

            SchM_Enter_Gpt_GPT_EXCLUSIVE_AREA_04();
            {
                /* Change the channel status to expired */
                Gpt_aChannelInfo[channel].eChannelStatus = GPT_STATUS_EXPIRED;
            }
            SchM_Exit_Gpt_GPT_EXCLUSIVE_AREA_04();
        }
        else
        {
            /* The count register clears when interrupt happened */
            if (Gpt_aTimeStartTick[channel] > 0U) {
                Gpt_aTimeStartTick[channel] = 0U;
                Gpt_Ipw_StartTimer(&((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_HwChannelConfig),Gpt_aTimeOutValue[channel]);
            }
        }

#if (GPT_ENABLE_DISABLE_NOTIFICATION_API == STD_ON)
        if ((GPT_MODE_NORMAL == Gpt_eMode) && ((boolean)TRUE == Gpt_aChannelInfo[channel].bNotificationEnabled) && ((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_pfNotification != NULL_PTR))
        {
            (*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_pfNotification();
        }
#endif

#if (GPT_WAKEUP_FUNCTIONALITY_API == STD_ON)
#if (GPT_REPORT_WAKEUP_SOURCE == STD_ON)
        if ((GPT_MODE_SLEEP == Gpt_eMode) && ((boolean)TRUE == Gpt_aChannelInfo[channel].bWakeupEnabled))
        {
            Gpt_aChannelInfo[channel].bWakeupGenerated =(boolean)TRUE;
            EcuM_CheckWakeup((*(Gpt_pConfig->Gpt_pChannelConfig))[channel].Gpt_uWakeupSource);
        }
#endif
#endif
    }

    return;
}


#define GPT_STOP_SEC_CODE
/** @violates @ref GPT_C_REF_1 Only preprocessor statements and comments before "#include" */
/** @violates @ref GPT_C_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"

#ifdef __cplusplus
}
#endif

