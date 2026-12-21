/**
*   @file     Wdg_Channel.c
*   @implements Wdg_Channel.c_Artifact
*   @version  1.0.0
*
*   @brief    AUTOSAR Wdg - Contains the implementation of the Watchdog API
*   @details  It contains the layer requested by autosar. The functions are independent of
*             hardware settings.
*
*   @addtogroup  Wdg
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
* @file           Wdg.c
*/
#include "Wdg_Channel.h"
#include "Wdg_Ipw.h"
#include "SchM_Wdg.h"
#if (WDG_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif
#if (WDG_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
    #include "Dem.h"
#endif
#include "Mcal.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define WDG_CHANNEL_VENDOR_ID_C                      212
/** @violates @ref Wdg_c_REF_3 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
*   significance and case sensitivity are supported for external identifiers. */
#define WDG_CHANNEL_AR_RELEASE_MAJOR_VERSION_C       4
/** @violates @ref Wdg_c_REF_3 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
*   significance and case sensitivity are supported for external identifiers. */
#define WDG_CHANNEL_AR_RELEASE_MINOR_VERSION_C       4
/** @violates @ref Wdg_c_REF_3 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
*   significance and case sensitivity are supported for external identifiers. */
#define WDG_CHANNEL_AR_RELEASE_REVISION_VERSION_C    0
#define WDG_CHANNEL_SW_MAJOR_VERSION_C               1
#define WDG_CHANNEL_SW_MINOR_VERSION_C               0
#define WDG_CHANNEL_SW_PATCH_VERSION_C               1

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Wdg_Channel header file are of the same vendor */
#if (WDG_CHANNEL_VENDOR_ID_C != WDG_CHANNEL_VENDOR_ID)
    #error "Wdg_Channel.c and Wdg_Channel.h have different vendor ids"
#endif
/* Check if current file and Wdg_Channel header file are of the same Autosar version */
#if ((WDG_CHANNEL_AR_RELEASE_MAJOR_VERSION_C    != WDG_CHANNEL_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_CHANNEL_AR_RELEASE_MINOR_VERSION_C    != WDG_CHANNEL_AR_RELEASE_MINOR_VERSION) || \
     (WDG_CHANNEL_AR_RELEASE_REVISION_VERSION_C != WDG_CHANNEL_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Wdg_Channel.c and Wdg_Channel.h are different"
#endif
/* Check if current file and Wdg_Channel header file are of the same Software version */
#if ((WDG_CHANNEL_SW_MAJOR_VERSION_C != WDG_CHANNEL_SW_MAJOR_VERSION) || \
     (WDG_CHANNEL_SW_MINOR_VERSION_C != WDG_CHANNEL_SW_MINOR_VERSION) || \
     (WDG_CHANNEL_SW_PATCH_VERSION_C != WDG_CHANNEL_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Wdg_Channel.c and Wdg_Channel.h are different"
#endif

/* Check if current file and Wdg_Irq header file are of the same vendor */
#if (WDG_CHANNEL_VENDOR_ID_C != WDG_IRQ_VENDOR_ID)
    #error "Wdg_Channel.c and Wdg_Irq.h have different vendor ids"
#endif
/* Check if current file and Wdg_Irq header file are of the same Autosar version */
#if ((WDG_CHANNEL_AR_RELEASE_MAJOR_VERSION_C    != WDG_IRQ_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_CHANNEL_AR_RELEASE_MINOR_VERSION_C    != WDG_IRQ_AR_RELEASE_MINOR_VERSION) || \
     (WDG_CHANNEL_AR_RELEASE_REVISION_VERSION_C != WDG_IRQ_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Wdg_Channel.c and Wdg_Irq.h are different"
#endif
/* Check if current file and Wdg_Irq header file are of the same Software version */
#if ((WDG_CHANNEL_SW_MAJOR_VERSION_C != WDG_IRQ_SW_MAJOR_VERSION) || \
     (WDG_CHANNEL_SW_MINOR_VERSION_C != WDG_IRQ_SW_MINOR_VERSION) || \
     (WDG_CHANNEL_SW_PATCH_VERSION_C != WDG_IRQ_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Wdg_Channel.c and Wdg_Irq.h are different"
#endif

/* Check if current file and DET header file are of the same version */

#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if (WDG_DEV_ERROR_DETECT == STD_ON)
        #if ((WDG_CHANNEL_AR_RELEASE_MAJOR_VERSION_C != DET_AR_RELEASE_MAJOR_VERSION) || \
             (WDG_CHANNEL_AR_RELEASE_MINOR_VERSION_C != DET_AR_RELEASE_MINOR_VERSION)    \
            )
            #error "AutoSar Version Numbers of Wdg_Channel.c and Det.h are different"
        #endif
    #endif
#endif

#if (WDG_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
 #ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
     /* Check if source file and Dem header file are of the same Autosar version */
     #if (( WDG_CHANNEL_AR_RELEASE_MAJOR_VERSION_C != DEM_AR_RELEASE_MAJOR_VERSION) || \
          ( WDG_CHANNEL_AR_RELEASE_MINOR_VERSION_C != DEM_AR_RELEASE_MINOR_VERSION)    \
         )
         #error "AutoSar Version Numbers of Wdg_Channel.c and Dem.h are different"
     #endif
 #endif
#endif

/* Check if current file and Mcal header file are of the same version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if ((WDG_CHANNEL_AR_RELEASE_MAJOR_VERSION_C != MCAL_AR_RELEASE_MAJOR_VERSION) || \
         (WDG_CHANNEL_AR_RELEASE_MINOR_VERSION_C != MCAL_AR_RELEASE_MINOR_VERSION)    \
        )
        #error "AutoSar Version Numbers of Wdg_Channel.c and Mcal.h are different"
    #endif
#endif

/* Check if current file and WDG_IPW header file are of the same vendor */
#if (WDG_CHANNEL_VENDOR_ID_C != WDG_IPW_VENDOR_ID)
    #error "Wdg_Channel.c and Wdg_IPW.h have different vendor ids"
#endif

/* Check if current file and WDG_IPW header file are of the same Autosar version */
#if ((WDG_CHANNEL_AR_RELEASE_MAJOR_VERSION_C    != WDG_IPW_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_CHANNEL_AR_RELEASE_MINOR_VERSION_C    != WDG_IPW_AR_RELEASE_MINOR_VERSION) || \
     (WDG_CHANNEL_AR_RELEASE_REVISION_VERSION_C != WDG_IPW_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Wdg_Channel.c and Wdg_IPW.h are different"
#endif

/* Check if current file and WDG_IPW header file are of the same Software version */
#if ((WDG_CHANNEL_SW_MAJOR_VERSION_C != WDG_IPW_SW_MAJOR_VERSION) || \
     (WDG_CHANNEL_SW_MINOR_VERSION_C != WDG_IPW_SW_MINOR_VERSION) || \
     (WDG_CHANNEL_SW_PATCH_VERSION_C != WDG_IPW_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Wdg_Channel.c and Wdg_IPW.h are different"
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
/**
* @brief  This enumerated type will contain the watchdog driver's possible states
*
*
*/
typedef enum
{
    WDG_UNINIT         = 0x00,  /**< @brief The watchdog driver is not uninitialized */
    WDG_IDLE           = 0x01,  /**< @brief = 0x01 The watchdog driver is currently idle,
                                                   i.e not being triggered or mode changed */
    WDG_BUSY           = 0x02,   /**< @brief = 0x02 The watchdog driver is currently busy,
                                                   i.e triggered or switched between modes */
    WDG_INITIALIZING   = 0x03   /**< @brief = 0x03 The watchdog driver is currently initializing */

} Wdg_StatusType;


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL CONSTANTS
==================================================================================================*/

#define WDG_START_SEC_VAR_NO_INIT_UNSPECIFIED
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before #include
* @violates @ref Wdg_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"

/**
*  @brief Variable that indicate the current configuration set
*/
static const Wdg_ConfigType *Wdg_apConfigPtr[WDG_NO_OF_INSTANCES];

#define WDG_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before #include
* @violates @ref Wdg_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"


/*==================================================================================================
*                                       LOCAL VARIABLES
==================================================================================================*/

#define WDG_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before #include
* @violates @ref Wdg_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"

#if (WDG_DEV_ERROR_DETECT == STD_ON)
/**
*  @brief Variable that indicated the state of the driver
*/
static Wdg_StatusType Wdg_aeStatus[WDG_NO_OF_INSTANCES]  = {WDG_UNINIT}; //PRQA S 0686
#endif

#define WDG_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before #include
* @violates @ref Wdg_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"


#define WDG_START_SEC_VAR_INIT_16
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before #include
* @violates @ref Wdg_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"

/**
*  @brief Variable that indicate the watchdog timeout in milliseconds
*/
static uint32 Wdg_au32Timeout[WDG_NO_OF_INSTANCES] = {(uint32)0x0}; //PRQA S 0686

/**
*  @brief Variable that indicated the trigger timer period value in milliseconds
*/
static uint32 Wdg_au32GptPeriod[WDG_NO_OF_INSTANCES] = {(uint32)0x0}; //PRQA S 0686

#define WDG_STOP_SEC_VAR_INIT_16
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before #include
* @violates @ref Wdg_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"


/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/
#define WDG_START_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before #include
* @violates @ref Wdg_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"


#if (WDG_PRECOMPILE_SUPPORT == STD_ON)
/*@violates @ref Wdg_c_REF_6 MISRa Rule 8.7 Objects shall be defined at block scope ..*/
extern const Wdg_ConfigType* const Wdg_apPBCfgVariantPredefined[WDG_NO_OF_INSTANCES];
#endif

#define WDG_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before #include
* @violates @ref Wdg_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"


/*==================================================================================================
*                                  LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#ifdef WDG_ROM
#define WDG_START_SEC_CODE
#else
#define WDG_START_SEC_RAMCODE
#endif
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before #include
* @violates @ref Wdg_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"

LOCAL_INLINE void Wdg_ChannelTrigger(const Wdg_IPW_InstanceType Wdg_Instance);

#ifdef WDG_ROM
#define WDG_STOP_SEC_CODE
#else
#define WDG_STOP_SEC_RAMCODE
#endif
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before #include
* @violates @ref Wdg_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"


/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
#ifdef WDG_ROM
#define WDG_START_SEC_CODE
#else
#define WDG_START_SEC_RAMCODE
#endif

/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before #include
* @violates @ref Wdg_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"
#ifdef WDG_INSTANCE0
#if (WDG_INSTANCE0 == STD_ON)
/** @violates @ref Wdg_c_REF_5 MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
*   functions at file scope shall have internal linkage unless external linkage is required.
* @implements  Wdg_Cbk_GptNotificationInstanceNo_Activity
*
**/
void Wdg_Cbk_GptNotification0(void)
{
    Wdg_ChannelTrigger(WDG_IPW_INSTANCE0);
}
#endif
#endif

#ifdef WDG_INSTANCE1
#if (WDG_INSTANCE1 == STD_ON)
/** @violates @ref Wdg_c_REF_5 MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
 *   functions at file scope shall have internal linkage unless external linkage is required.
 *   @implements  Wdg_Cbk_GptNotificationInstanceNo_Activity
 *
**/
void Wdg_Cbk_GptNotification1(void)
{
    Wdg_ChannelTrigger(WDG_IPW_INSTANCE1);
}
#endif
#endif



#if (WDG_DEV_ERROR_DETECT == STD_ON)
/**
 * @brief      This function validates the global call
 * @details    This service is a non reentrant function used for validating the calls for functions
 *             that uses all the channels - Wdg_Init, Wdg_SetTriggerCondition, Wdg_SetMode.
 *
 * @param[in]   uServiceId      The service id of the caller function
 * @param[in]   Wdg_Instance    Harwdware WWDT instance
 *
 * @return      The validity of the function call
 * @retval      E_OK      The function call is valid
 * @retval      E_NOT_OK The function call is invalid
 * @implements  Wdg_ChannelValidateGlobalCall_Activity
 *
 * */
LOCAL_INLINE Std_ReturnType Wdg_ChannelValidateGlobalCall(const Wdg_ServiceIdType uServiceId, const Wdg_IPW_InstanceType Wdg_Instance)
{
    Std_ReturnType valid = (Std_ReturnType)E_OK;

    SchM_Enter_Wdg_WDG_EXCLUSIVE_AREA_04();

    if ( ((WDG_UNINIT == Wdg_aeStatus[Wdg_Instance]) && (WDG_INIT_ID != uServiceId)) || \
         (WDG_INITIALIZING == Wdg_aeStatus[Wdg_Instance]) || \
         (WDG_BUSY == Wdg_aeStatus[Wdg_Instance]) \
       )
    {
        SchM_Exit_Wdg_WDG_EXCLUSIVE_AREA_04();

        (void)Det_ReportError((uint16)WDG_CHANNEL_MODULE_ID, (uint8)Wdg_Instance, (uint8)uServiceId, (uint8)WDG_E_DRIVER_STATE);

        valid = (Std_ReturnType)E_NOT_OK;
    }
    else
    {
        if (WDG_INIT_ID == uServiceId)
        {
            Wdg_aeStatus[Wdg_Instance] = WDG_INITIALIZING;
        }
        else
        {
            Wdg_aeStatus[Wdg_Instance] = WDG_BUSY;
        }

        SchM_Exit_Wdg_WDG_EXCLUSIVE_AREA_04();
    }

    return (valid);
}
#endif

#if (WDG_DEV_ERROR_DETECT == STD_ON)
/**
 * @brief      This function ends the validation of the global call.
 * @details    This service is a non reentrant function used for end the validation the calls for
 *             functions that uses all the channels - Wdg_Init, Wdg_SetTriggerCondition, Wdg_SetMode.
 *
 * @param[in]   validation      The function call was previously validated
 * @param[in]   Wdg_Instance    Harwdware SWT instance.
 * @return void
 *
 * @implements  Wdg_ChannelEndValidateGlobalCall_Activity
 * */
LOCAL_INLINE void Wdg_ChannelEndValidateGlobalCall(Std_ReturnType validation, const Wdg_IPW_InstanceType Wdg_Instance)
{
    SchM_Enter_Wdg_WDG_EXCLUSIVE_AREA_05();

    if ((Std_ReturnType)E_OK == validation)
    {
        Wdg_aeStatus[Wdg_Instance] = WDG_IDLE;
    }
    else
    {
        if (WDG_BUSY == Wdg_aeStatus[Wdg_Instance])
        {
            Wdg_aeStatus[Wdg_Instance] = WDG_IDLE;
        }
        else
        {
            if (NULL_PTR == Wdg_apConfigPtr[Wdg_Instance])
            {
                Wdg_aeStatus[Wdg_Instance] = WDG_UNINIT;
            }
            else
            {
                Wdg_aeStatus[Wdg_Instance] = WDG_IDLE;
            }
        }
    }

    SchM_Exit_Wdg_WDG_EXCLUSIVE_AREA_05();
}
#endif

#if (WDG_DEV_ERROR_DETECT == STD_ON)
/**
 * @brief       This function validate the initialization pointer.
 *
 * @param[in]   ConfigPtr        Pointer to a selected configuration structure
 * @param[in]   Wdg_Instance     Harwdware WWDT instance
 *
 * @return      The validity of the function call
 * @retval      E_OK      The function call is valid
 * @retval      E_NOT_OK The function call is invalid
 *
 * @implements  Wdg_ValidatePtrInit_Activity
 *
 * */
LOCAL_INLINE Std_ReturnType Wdg_ValidatePtrInit(const Wdg_ConfigType *pConfigPtr, const Wdg_IPW_InstanceType Wdg_Inst)
{
    Std_ReturnType valid = (Std_ReturnType)E_OK;

#if (WDG_PRECOMPILE_SUPPORT == STD_ON)
    if (NULL_PTR != pConfigPtr)
#else
    if (NULL_PTR == pConfigPtr)
#endif /*#if (WDG_PRECOMPILE_SUPPORT == STD_ON)*/
    {
        (void)Det_ReportError((uint16)WDG_CHANNEL_MODULE_ID, (uint8)Wdg_Inst, (uint8)WDG_INIT_ID, (uint8)WDG_E_PARAM_POINTER);
        valid = (Std_ReturnType)E_NOT_OK;
    }
#if (WDG_PRECOMPILE_SUPPORT == STD_OFF)
    else
    {
        if (Wdg_Inst != pConfigPtr->Wdg_Instance)
        {
            (void)Det_ReportError((uint16)WDG_CHANNEL_MODULE_ID, (uint8)Wdg_Inst, (uint8)WDG_INIT_ID, (uint8)WDG_E_PARAM_POINTER);
            valid = (Std_ReturnType)E_NOT_OK;
        }
        else
        {
            /* do nothing */
        }
    }
#endif /*WDG_PRECOMPILE_SUPPORT == STD_OFF*/

    return (valid);
}
#endif

#if (WDG_DEV_ERROR_DETECT == STD_ON)
/**
 * @brief      This function validates the call of Wdg_ChannelSetTriggerCondition function
 * @details    This service is a function used for validating the calls for
               Wdg_ChannelSetTriggerCondition.
 *
 * @param[in]   Wdg_Instance    Harwdware SWT instance
 *
 * @return      The validity of the function call
 * @retval      E_OK      The function call is valid
 * @retval      E_NOT_OK The function call is invalid
 * @implements  Wdg_ChannelSetTriggerCondition_Activity
 *
 * */
LOCAL_INLINE Std_ReturnType Wdg_ChannelValidateTriggerCondition(const Wdg_IPW_InstanceType Wdg_Instance)
{
    Std_ReturnType valid = (Std_ReturnType)E_OK;

    if ( (WDG_UNINIT == Wdg_aeStatus[Wdg_Instance]) || (WDG_INITIALIZING == Wdg_aeStatus[Wdg_Instance]) )
    {
        (void)Det_ReportError((uint16)WDG_CHANNEL_MODULE_ID, (uint8)Wdg_Instance, (uint8)WDG_SETTRIGGERCONDITION_ID, (uint8)WDG_E_DRIVER_STATE);
        valid = (Std_ReturnType)E_NOT_OK;
    }

    return (valid);
}
#endif

#if ((WDG_DEV_ERROR_DETECT == STD_ON) && (WDG_VERSION_INFO_API == STD_ON))
/**
 * @brief       This function validate the initialization pointer.
 *
 * @param[in]   pVersioninfo        Pointer to a selected configuration structure.
 *
 * @return      The validity of the function call
 * @retval      E_OK      The function call is valid
 * @retval      E_NOT_OK The function call is invalid
 *
 * @implements  Wdg_ValidatePtrVersion_Activity
 *
 * */
LOCAL_INLINE Std_ReturnType Wdg_ValidatePtrVersion(const Std_VersionInfoType *pVersioninfo, const Wdg_IPW_InstanceType Wdg_Instance)
{
    Std_ReturnType valid = (Std_ReturnType)E_OK;

    if (NULL_PTR == pVersioninfo)
    {
        (void)Det_ReportError((uint16)WDG_CHANNEL_MODULE_ID, (uint8)Wdg_Instance,(uint8)WDG_GETVERSION_ID,(uint8)WDG_E_PARAM_POINTER);
        valid = (Std_ReturnType)E_NOT_OK;
    }

    return (valid);
}
#endif

/**
 * @brief       This function validate the mode that will be set up.
 *
 * @param[in]   Wdg_Mode      The watchdog mode that will be set up.
 * @param[in]   uServiceId    The service id of the caller function
 * @param[in]   uErrorId      The function call was previously validated
 * @param[in]   Wdg_Instance  Harwdware WWDT instance.
 *
 * @return      The validity of the function call
 * @retval      E_OK      The function call is valid
 * @retval      E_NOT_OK The function call is invalid
 *
 * @implements  Wdg_ChannelValidateMode_Activity
 *
 * */
LOCAL_INLINE Std_ReturnType Wdg_ChannelValidateMode(WdgIf_ModeType Wdg_Mode, Wdg_ServiceIdType uServiceId, Wdg_ErrorIdType uErrorId, const Wdg_IPW_InstanceType Wdg_Instance)
{
    Std_ReturnType valid = (Std_ReturnType)E_OK;

#if (WDG_DISABLE_ALLOWED == STD_OFF)
    if (WDGIF_OFF_MODE == Wdg_Mode)
    {
#if (WDG_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
        if ((uint32)STD_ON == Wdg_E_Disable_Rejected.state)
        {
            /* Report production error */
            Dem_ReportErrorStatus((Dem_EventIdType)Wdg_E_Disable_Rejected.id, DEM_EVENT_STATUS_FAILED);
        }
#endif  /* (WDG_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF) */
        valid = (Std_ReturnType)E_NOT_OK;
    }
#endif  /* WDG_DISABLE_ALLOWED == STD_OFF */

    if ((WDGIF_OFF_MODE != Wdg_Mode) && (WDGIF_SLOW_MODE != Wdg_Mode) && (WDGIF_FAST_MODE != Wdg_Mode))
    {
#if (WDG_DEV_ERROR_DETECT == STD_ON)

        (void)Det_ReportError((uint16)WDG_CHANNEL_MODULE_ID, (uint8)Wdg_Instance, (uint8)uServiceId, (uint8)uErrorId);
#else
        (void)uServiceId;
        (void)uErrorId;
#endif

#if (WDG_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
        if((uint32)STD_ON == Wdg_E_Mode_Failed.state)
        {
            /* Report production error */
            Dem_ReportErrorStatus((Dem_EventIdType)Wdg_E_Mode_Failed.id, DEM_EVENT_STATUS_FAILED);
        }
#endif /* (WDG_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF) */

        valid = (Std_ReturnType)E_NOT_OK;
    }
    else
    {
        if ((Std_ReturnType)E_NOT_OK == Wdg_IPW_CheckHwSettings(Wdg_apConfigPtr[Wdg_Instance]->Wdg_ModeSettings[Wdg_Mode], Wdg_Instance))
        {
#if (WDG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError((uint16)WDG_CHANNEL_MODULE_ID, (uint8)Wdg_Instance, (uint8)uServiceId, (uint8)uErrorId);
#endif

#if (WDG_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
            if((uint32)STD_ON == Wdg_E_Mode_Failed.state)
            {
                /* Report production error */
                Dem_ReportErrorStatus((Dem_EventIdType)Wdg_E_Mode_Failed.id, DEM_EVENT_STATUS_FAILED);
            }
#endif /* (WDG_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF) */
            valid = (Std_ReturnType)E_NOT_OK;
        }
    }

    return (valid);
}

#if (WDG_DEV_ERROR_DETECT == STD_ON)
/**
 * @brief       This function validate the initialization pointer.
 *
 * @param[in]   u16Timeout    timeout window
 * @param[in]   Wdg_Instance  Harwdware SWT instance.

 * @return      The validity of the function call
 * @retval      E_OK      The function call is valid
 * @retval      E_NOT_OK The function call is invalid
 *
 * @implements  Wdg_ValidateTimeout_Activity
 *
 * */
LOCAL_INLINE Std_ReturnType Wdg_ValidateTimeout(uint16 u16Timeout, const Wdg_IPW_InstanceType Wdg_Instance)
{
    Std_ReturnType valid = (Std_ReturnType)E_OK;

    if (u16Timeout > WDG_MAX_TIMEOUT_U16)
    {
        (void)Det_ReportError((uint16)WDG_CHANNEL_MODULE_ID, (uint8)Wdg_Instance, (uint8)WDG_SETTRIGGERCONDITION_ID,(uint8)WDG_E_PARAM_TIMEOUT);
        valid = (Std_ReturnType)E_NOT_OK;
    }

    return (valid);
}
#endif

/**
* @brief   Triggers the Watchdog.
* @details The Wdg_Cbk_GptNotification shall trigger the hardware. It is set up
*          as notification function for the Gpt timer that controls the trigger of
*          the watchdog
*
* @pre    This API has to be set up as notification for the Gpt channels that is set up
*         for Wdg
*
* @param[in]   Wdg_Instance  Harwdware SWT instance.
*
*
* @implements      Wdg_ChannelTrigger_Activity
*
*/
/** @violates @ref Wdg_c_REF_5 MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
 *   functions at file scope shall have internal linkage unless external linkage is required. */
LOCAL_INLINE void Wdg_ChannelTrigger(const Wdg_IPW_InstanceType Wdg_Instance)
{
#if (WDG_DEV_ERROR_DETECT == STD_ON)
    Std_ReturnType  valid;

    valid = Wdg_ChannelValidateGlobalCall(WDG_TRIGGER_ID, Wdg_Instance);

    if ((Std_ReturnType)E_OK == valid)
    {
#endif  /* (WDG_DEV_ERROR_DETECT == STD_ON */
        SchM_Enter_Wdg_WDG_EXCLUSIVE_AREA_00();

        /* Compare watch dog timeout value with trigger timer interrupt cycle time value.
           If watch dog timeout value is less than interrupt cycle time value, it means that user did not kicking watch dog periodically */
        if (Wdg_au32Timeout[Wdg_Instance] < Wdg_au32GptPeriod[Wdg_Instance])
        {
            SchM_Exit_Wdg_WDG_EXCLUSIVE_AREA_00();

            /* Stop trigger timer */
            Gpt_StopTimer(Wdg_apConfigPtr[Wdg_Instance]->Wdg_TimerChannel);
        }
        else
        {
            /* Trigger timer interrupt event had occurred,calculate and update the remained watch dog timeout value */
            Wdg_au32Timeout[Wdg_Instance] = Wdg_au32Timeout[Wdg_Instance] - Wdg_au32GptPeriod[Wdg_Instance];


            SchM_Exit_Wdg_WDG_EXCLUSIVE_AREA_00();

            /* Kicking watch dog by writting a fixed sequence data to wwdt register */
            Wdg_IPW_Trigger(Wdg_Instance);
        }
#if (WDG_DEV_ERROR_DETECT == STD_ON)
    }
    Wdg_ChannelEndValidateGlobalCall(valid, Wdg_Instance);
#endif
}

/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/
/**
* @brief   Detects missed trigger of the hardware
* @details The Wdg_Isr is used to detect missed trigger of the hardware
*
* @param[in]   Wdg_Instance  Harwdware SWT instance.
* *
* @implements      Wdg_ProcessInterrupt_Activity
*
* @violates @ref Wdg_c_REF_5 MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
*          functions at file scope shall have internal linkage unless external linkage is required. **/
void Wdg_ProcessInterrupt(const Wdg_IPW_InstanceType Wdg_Instance)
{
    if (NULL_PTR != Wdg_apConfigPtr[Wdg_Instance])
    {
        if  (NULL_PTR != Wdg_apConfigPtr[Wdg_Instance]->Wdg_CallbackPtr)
        {
            Wdg_apConfigPtr[Wdg_Instance]->Wdg_CallbackPtr();
        }
    }
}

/**
* @brief   This function initializes the WDG module.
* @details The @p Wdg_Init function shall initialize the Wdg module and the
*          watchdog hardware, i.e. it shall set the default watchdog mode and
*          timeout period as provided in the configuration set.
*
* @param[in]   pConfigPtr     Pointer to configuration set.
* @param[in]   Wdg_Instance  Harwdware SWT instance.
*
* @implements      Wdg_ChannelInit_Activity
*
*
*/
/** @violates @ref Wdg_c_REF_5 MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
 *   functions at file scope shall have internal linkage unless external linkage is required. */
void Wdg_ChannelInit(const Wdg_ConfigType *pConfigPtr, const Wdg_IPW_InstanceType Wdg_Instance)
{
    uint32          u32TimerValue;
    Std_ReturnType  valid;

#if (WDG_DEV_ERROR_DETECT == STD_ON)
    /* Validate global call that checking WDG status */
    valid = Wdg_ChannelValidateGlobalCall(WDG_INIT_ID, Wdg_Instance);

    if ((Std_ReturnType)E_OK == valid)
    {
#endif  /* WDG_DEV_ERROR_DETECT == STD_ON */

#if (WDG_DEV_ERROR_DETECT == STD_ON)
        /* Validate the initialization pointer */
        valid = Wdg_ValidatePtrInit(pConfigPtr, Wdg_Instance);

        if ((Std_ReturnType)E_OK == valid)
        {
#endif

#if (WDG_PRECOMPILE_SUPPORT == STD_ON)
            Wdg_apConfigPtr[Wdg_Instance] = Wdg_apPBCfgVariantPredefined[Wdg_Instance];
            (void)pConfigPtr;
#else
            Wdg_apConfigPtr[Wdg_Instance] = pConfigPtr;
#endif  /* WDG_PRECOMPILE_SUPPORT == STD_ON */

            valid = Wdg_ChannelValidateMode(Wdg_apConfigPtr[Wdg_Instance]->Wdg_DefaultMode, WDG_INIT_ID, WDG_E_PARAM_CONFIG, Wdg_Instance);

            Wdg_IPW_ClockEnable(Wdg_Instance);

            if ((Std_ReturnType)E_OK == valid)
            {
                /* First, stop the trigger timer */
                Gpt_StopTimer(Wdg_apConfigPtr[Wdg_Instance]->Wdg_TimerChannel);

                /* Initialize the hardware of WDG module(WWDT) regitsers according with the configured parameters
                   and returned the trigger timer interrupt cycle tick time. */
                u32TimerValue = Wdg_IPW_Init(Wdg_apConfigPtr[Wdg_Instance]->Wdg_ModeSettings[Wdg_apConfigPtr[Wdg_Instance]->Wdg_DefaultMode], Wdg_Instance);

                /* Converts the interrupt cycle tick time to milliseconds */
                Wdg_au32GptPeriod[Wdg_Instance] = ( u32TimerValue / ((Wdg_apConfigPtr[Wdg_Instance]->Wdg_ModeSettings[Wdg_apConfigPtr[Wdg_Instance]->Wdg_DefaultMode])->Wdt_u32InternalTimerClock) );

                /* Enable Gpt trigger timer interrupt and notification */
                Gpt_EnableNotification(Wdg_apConfigPtr[Wdg_Instance]->Wdg_TimerChannel);

                /* Start the trigger timer channel only if the mode is not off mode */
                if (WDGIF_OFF_MODE != Wdg_apConfigPtr[Wdg_Instance]->Wdg_DefaultMode)
                {
                    /* Start the trigger timer with the converted interrupt cycle tick time */
                    Gpt_StartTimer( Wdg_apConfigPtr[Wdg_Instance]->Wdg_TimerChannel, \
                                   (Wdg_au32GptPeriod[Wdg_Instance] * Wdg_apConfigPtr[Wdg_Instance]->Wdg_u32TriggerTimerSourceClock) );
                }

                SchM_Enter_Wdg_WDG_EXCLUSIVE_AREA_01();

                /* Assign watch dog timeout value with initial value */
                Wdg_au32Timeout[Wdg_Instance] = WDG_INITIAL_TIMEOUT_U16;

                SchM_Exit_Wdg_WDG_EXCLUSIVE_AREA_01();
            }
            else
            {
                Wdg_apConfigPtr[Wdg_Instance] = NULL_PTR;
            }
#if (WDG_DEV_ERROR_DETECT == STD_ON)
        }
#endif
#if (WDG_DEV_ERROR_DETECT == STD_ON)
    }

    Wdg_ChannelEndValidateGlobalCall(valid, Wdg_Instance);
#endif
}

/**
* @brief   Switches the watchdog into the mode Mode.
* @details By choosing one of a limited number of statically configured
*          settings (e.g. toggle or window watchdog, different timeout periods)
*          the Wdg module and the watchdog hardware can be switched between the
*          following three different watchdog modes using the @p Wdg_SetMode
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
*
* @param[in]   Wdg_Instance  Harwdware SWT instance.
*
* @return              Std_ReturnType.
* @retval  E_OK        Mode switch executed completely and successfully.
* @retval  E_NOT_OK    The mode switch encountered errors.
*
* @implements      Wdg_ChannelSetMode_Activity
*
*
*/
/** @violates @ref Wdg_c_REF_5 MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
 *   functions at file scope shall have internal linkage unless external linkage is required. */
Std_ReturnType Wdg_ChannelSetMode(WdgIf_ModeType Mode, const Wdg_IPW_InstanceType Wdg_Instance)
{
    Std_ReturnType  retVal = (Std_ReturnType)E_NOT_OK;
    Std_ReturnType  valid;
    uint32          u32TimerValue;
    Gpt_ValueType   uElapsedTime;
    uint32          u32Temp;

#if (WDG_DEV_ERROR_DETECT == STD_ON)
    valid = Wdg_ChannelValidateGlobalCall(WDG_SETMODE_ID, Wdg_Instance);

    if ((Std_ReturnType)E_OK == valid)
    {
#endif  /* WDG_DEV_ERROR_DETECT == STD_ON */

        /* Validate the mode that will be set up */
        valid = Wdg_ChannelValidateMode(Mode, WDG_SETMODE_ID, WDG_E_PARAM_MODE, Wdg_Instance);

        if ((Std_ReturnType)E_OK == valid)
        {
            /* Configure the hardware of WDG module(WWDT) regitsers according with the configured parameters
               and returned the trigger timer interrupt cycle tick time. */
            u32TimerValue = Wdg_IPW_SetMode(Wdg_apConfigPtr[Wdg_Instance]->Wdg_ModeSettings[Mode], Wdg_Instance);

            /* Then stop trigger timer and get current elapsed tick time value */
            Gpt_StopTimer(Wdg_apConfigPtr[Wdg_Instance]->Wdg_TimerChannel);
            uElapsedTime = Gpt_GetTimeElapsed(Wdg_apConfigPtr[Wdg_Instance]->Wdg_TimerChannel);

            /* Update watch dog timer timeout value in milliseconds */
            SchM_Enter_Wdg_WDG_EXCLUSIVE_AREA_02();
            u32Temp = (uElapsedTime / Wdg_apConfigPtr[Wdg_Instance]->Wdg_u32TriggerTimerSourceClock);
            if(Wdg_au32Timeout[Wdg_Instance] < u32Temp)
            {
                u32Temp = (uint32)0;
            }
            else
            {
                u32Temp = Wdg_au32Timeout[Wdg_Instance] - u32Temp;
            }
			Wdg_au32Timeout[Wdg_Instance] = u32Temp;
            SchM_Exit_Wdg_WDG_EXCLUSIVE_AREA_02();

            /* Converts the interrupt cycle tick time to milliseconds */
            Wdg_au32GptPeriod[Wdg_Instance] = (u32TimerValue / (Wdg_apConfigPtr[Wdg_Instance]->Wdg_ModeSettings[Mode])->Wdt_u32InternalTimerClock);

            /* Start the trigger timer only if the mode is not off mode*/
            if (WDGIF_OFF_MODE != Mode)
            {
                Gpt_StartTimer(Wdg_apConfigPtr[Wdg_Instance]->Wdg_TimerChannel, (Wdg_apConfigPtr[Wdg_Instance]->Wdg_u32TriggerTimerSourceClock / (Wdg_apConfigPtr[Wdg_Instance]->Wdg_ModeSettings[Mode])->Wdt_u32InternalTimerClock) * u32TimerValue);
            }

            retVal = (Std_ReturnType)E_OK;
        }
#if (WDG_DEV_ERROR_DETECT == STD_ON)
    }
    Wdg_ChannelEndValidateGlobalCall(valid, Wdg_Instance);
#endif

    return (retVal);
}

/**
 * @brief   Reset the watchdog timeout counter according to the timeout value passed.
 * @details
 *
 * @param[in]   u16Timeout value (milliseconds) for setting the trigger counter.
 * @param[in]   Wdg_Instance  Harwdware SWT instance.
 *
 * @implements      Wdg_ChannelSetTriggerCondition_Activity
 *
 *
 */
/** @violates @ref Wdg_c_REF_5 MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
 *   functions at file scope shall have internal linkage unless external linkage is required. */
void Wdg_ChannelSetTriggerCondition(uint16 u16Timeout, const Wdg_IPW_InstanceType Wdg_Instance)
{
    Gpt_ValueType  uElapsedTime = 0UL;

#if (WDG_DEV_ERROR_DETECT == STD_ON)
    Std_ReturnType valid = (Std_ReturnType)E_NOT_OK;
    valid = Wdg_ChannelValidateTriggerCondition(Wdg_Instance);

    if ((Std_ReturnType)E_OK == valid)
    {
#endif
#if (WDG_DEV_ERROR_DETECT == STD_ON)
        valid = Wdg_ValidateTimeout(u16Timeout, Wdg_Instance);

        if ((Std_ReturnType)E_OK == valid)
        {
#endif
            SchM_Enter_Wdg_WDG_EXCLUSIVE_AREA_03();
            /* First, get Gpt trigger timer current elapsed tick time */
            uElapsedTime = Gpt_GetTimeElapsed(Wdg_apConfigPtr[Wdg_Instance]->Wdg_TimerChannel);

            /* Convert current elapsed tick time to millisecond and compare with watch dog timeout value. And also check input u16Timeout value */
            if ( ((uElapsedTime / Wdg_apConfigPtr[Wdg_Instance]->Wdg_u32TriggerTimerSourceClock) > Wdg_au32Timeout[Wdg_Instance]) || ((uint16)0U == u16Timeout) )
            {

                Wdg_au32Timeout[Wdg_Instance] = (uint32)0U;

                SchM_Exit_Wdg_WDG_EXCLUSIVE_AREA_03();

                /* If current elapsed time value is greater than watch dog timeout value.It should stop trigger timer kicking the watch dog */
                Gpt_StopTimer(Wdg_apConfigPtr[Wdg_Instance]->Wdg_TimerChannel);
            }
            else
            {
                /* Update the watch dog timeout value in millisecond with input u16Timeout and current elapsed time value */
                Wdg_au32Timeout[Wdg_Instance] = u16Timeout + (uElapsedTime / Wdg_apConfigPtr[Wdg_Instance]->Wdg_u32TriggerTimerSourceClock);

                SchM_Exit_Wdg_WDG_EXCLUSIVE_AREA_03();
            }
#if (WDG_DEV_ERROR_DETECT == STD_ON)
        }
#endif
#if (WDG_DEV_ERROR_DETECT == STD_ON)
    }
#endif
}

#if (WDG_VERSION_INFO_API == STD_ON)
/**
* @brief   Returns the version information of the module.
* @details The  Wdg_ChannelGetVersionInfo function shall return the version
*          information of this module. The version information includes:
*          - Module Id,
*          - Vendor Id,
*          - Vendor specific version numbers.
*          .
*
* @pre    This ISR is only required if the WDG_VERSION_INFO_API has to be
*         equal STD_ON.
*
* @param[in,out] pVersioninfo   Pointer to where to store the version
*                              information of this module.
*
*
*
* @implements      Wdg_ChannelGetVersionInfo_Activity
*
*/
/** @violates @ref Wdg_c_REF_5 MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or
 *   functions at file scope shall have internal linkage unless external linkage is required. */
void Wdg_ChannelGetVersionInfo(Std_VersionInfoType *pVersioninfo, const Wdg_IPW_InstanceType Wdg_Instance)
{
#if (WDG_DEV_ERROR_DETECT == STD_ON)
    Std_ReturnType valid = (Std_ReturnType)E_NOT_OK;
#endif
    (void)Wdg_Instance;
#if (WDG_DEV_ERROR_DETECT == STD_ON)
    valid = Wdg_ValidatePtrVersion(pVersioninfo, Wdg_Instance);
    if ((Std_ReturnType)E_OK == valid)
    {
#endif
        (pVersioninfo)->vendorID         = (uint16)WDG_CHANNEL_VENDOR_ID;
        (pVersioninfo)->moduleID         = (uint8)WDG_CHANNEL_MODULE_ID;
        (pVersioninfo)->sw_major_version = (uint8)WDG_CHANNEL_SW_MAJOR_VERSION;
        (pVersioninfo)->sw_minor_version = (uint8)WDG_CHANNEL_SW_MINOR_VERSION;
        (pVersioninfo)->sw_patch_version = (uint8)WDG_CHANNEL_SW_PATCH_VERSION;
#if (WDG_DEV_ERROR_DETECT == STD_ON)
    }
#endif
}
#endif /* WDG_VERSION_INFO_API == STD_ON */


#ifdef WDG_ROM
#define WDG_STOP_SEC_CODE
#else
#define WDG_STOP_SEC_RAMCODE
#endif
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before #include
* @violates @ref Wdg_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"

#ifdef __cplusplus
}
#endif
