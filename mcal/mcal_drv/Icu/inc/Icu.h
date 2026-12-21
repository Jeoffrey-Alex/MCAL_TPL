/**
*	  @file			   Icu.h
*	  @implements	   Icu.h_Artifact
*	  @version 1.0.0
*
*	  @brief   AUTOSAR Icu - ICU driver header file.
*	  @details ICU driver header file, containing the Autosar API specification and other variables
*			   and functions that are exported by the ICU driver.
*
*	  @addtogroup ICU_MODULE
*	  @{
*/
/*==================================================================================================
*	  Project			  : AUTOSAR 4.4 MCAL
*	  Platform			  : M57
*	  Peripheral		  : ECAP WKPU EXTIRQ
*	  Dependencies		  : none
*
*	  Autosar ConfVariant :
*	  SWVersion			  : 1.0.0
*
*    (c) Copyright 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*	  All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef ICU_H
#define ICU_H

#ifdef __cplusplus
extern "C"
{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Icu_h_REF_1
*		Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to prevent the
*		contents of a header file being included twice
*		This is not a violation since all header files are protected against multiple inclusions
*
* @section Icu_h_REF_2
*		Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure 31
*		character significance and case sensitivity are supported for external identifiers.
*		This is not a violation since all the compilers used interpret the identifiers correctly.
*
* @section [global]
*		Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
*		on the significance of more than 31 characters. The used compilers use more than 31 chars
*		for identifiers.
*/


/*==================================================================================================
*										   INCLUDE FILES
*  1) system and project includes
*  2) needed interfaces from external units
*  3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"
#include "Icu_Cfg.h"
#if (ICU_REPORT_WAKEUP_SOURCE == STD_ON)
#include "EcuM_Cbk.h"
#endif	/* ICU_REPORT_WAKEUP_SOURCE */

#include "Icu_Ipw_Types.h"
/*==================================================================================================
*								 SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ICU_VENDOR_ID						212
#define ICU_MODULE_ID						122
#define ICU_AR_RELEASE_MAJOR_VERSION		4
#define ICU_AR_RELEASE_MINOR_VERSION		4
#define ICU_AR_RELEASE_REVISION_VERSION		0
#define ICU_SW_MAJOR_VERSION				1
#define ICU_SW_MINOR_VERSION				0
#define ICU_SW_PATCH_VERSION				3

/*==================================================================================================
*										FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Std_Types.h file are of the same version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
#if (ICU_VENDOR_ID != STD_VENDOR_ID)
    #error "Icu.h and Std_Types.h have different vendor ids"
#endif
#if ((ICU_AR_RELEASE_MAJOR_VERSION    != STD_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_AR_RELEASE_MINOR_VERSION    != STD_AR_RELEASE_MINOR_VERSION) || \
     (ICU_AR_RELEASE_REVISION_VERSION != STD_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu.h and Std_Types.h are different"
#endif
#endif

/* Check if current file and Icu_Cfg.h file are of the same version */
#if (ICU_VENDOR_ID != ICU_VENDOR_ID_CFG)
    #error "Icu.h and Icu_Cfg.h have different vendor ids"
#endif
#if (ICU_MODULE_ID != ICU_MODULE_ID_CFG)
    #error "Icu.h and Icu_Cfg.h have different module ids"
#endif
#if ((ICU_AR_RELEASE_MAJOR_VERSION    != ICU_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (ICU_AR_RELEASE_MINOR_VERSION    != ICU_AR_RELEASE_MINOR_VERSION_CFG) || \
     (ICU_AR_RELEASE_REVISION_VERSION != ICU_AR_RELEASE_REVISION_VERSION_CFG))
    #error "AutoSar Version Numbers of Icu.h and Icu_Cfg.h are different"
#endif
#if ((ICU_SW_MAJOR_VERSION != ICU_SW_MAJOR_VERSION_CFG) || \
     (ICU_SW_MINOR_VERSION != ICU_SW_MINOR_VERSION_CFG) || \
     (ICU_SW_PATCH_VERSION != ICU_SW_PATCH_VERSION_CFG))
    #error "Software Version Numbers of Icu.h and Icu_Cfg.h are different"
#endif

/* Check if current file and Icu_Ipw_Types.h file are of the same version */
#if (ICU_VENDOR_ID != ICU_IPW_TYPES_VENDOR_ID)
    #error "Icu.h and Icu_Ipw_Types.h have different vendor ids"
#endif
#if (ICU_MODULE_ID != ICU_IPW_TYPES_MODULE_ID)
    #error "Icu.h and Icu_Ipw_Types.h have different module ids"
#endif
#if ((ICU_AR_RELEASE_MAJOR_VERSION    != ICU_IPW_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_AR_RELEASE_MINOR_VERSION    != ICU_IPW_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (ICU_AR_RELEASE_REVISION_VERSION != ICU_IPW_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu.h and Icu_Ipw_Types.h are different"
#endif
#if ((ICU_SW_MAJOR_VERSION != ICU_IPW_TYPES_SW_MAJOR_VERSION) || \
     (ICU_SW_MINOR_VERSION != ICU_IPW_TYPES_SW_MINOR_VERSION) || \
     (ICU_SW_PATCH_VERSION != ICU_IPW_TYPES_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu.h and Icu_Ipw_Types.h are different"
#endif

/*==================================================================================================
*											 CONSTANTS
==================================================================================================*/


/*==================================================================================================
*										 DEFINES AND MACROS
==================================================================================================*/
#define ICU_QM	 (STD_OFF)
#define ICU_FTE  (STD_ON)
#define ICU_GTE  (STD_OFF)
#define ICU_NTE  (STD_OFF)

#if (ICU_FTE == STD_ON)
 #define ICU_VALIDATE_GLOBAL_CALL		  (ICU_DEV_ERROR_DETECT)
 #define ICU_VALIDATE_CALL_AND_CHANNEL	  (ICU_DEV_ERROR_DETECT)
 #define ICU_VALIDATE_PARAMS			  (ICU_DEV_ERROR_DETECT)
#endif
/**
* @brief   API Icu_Init service called with wrong parameter
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_INIT_FAILED				((uint8)0x0D)

/**
* @brief   API service used with an invalid channel identifier or channel was not configured for
*		   the functionality of the calling API
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_PARAM_CHANNEL				((uint8)0x0B)

/**
* @brief   API service used with an invalid or not feasible activation
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_PARAM_ACTIVATION			((uint8)0x0C)

/**
* @brief   API service used with an invalid application-buffer pointer
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_PARAM_POINTER				((uint8)0x0A)

/**
* @brief   API service used with an invalid buffer size
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_PARAM_BUFFER_SIZE			((uint8)0x0E)

/**
* @brief   API service Icu_SetMode used with an invalid mode
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_PARAM_MODE				((uint8)0x0F)

/**
* @brief   API service used without module initialization
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_UNINIT					((uint8)0x14)

/**
* @brief   API service Icu_StopTimestamp called on a channel which was not
*		   started or already stopped
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_NOT_STARTED				((uint8)0x15)

/**
* @brief   API service Icu_SetMode is called while a running operation
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_BUSY_OPERATION			((uint8)0x16)

/**
* @brief   API Icu_Init service called when the ICU driver and the Hardware
*		   are already initialized
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_ALREADY_INITIALIZED		((uint8)0x17)

/**
* @brief   API Icu_StartTimeStamp is called and the parameter NotifyInterval is invalid (e.g. 0,
*			NotifyInterval < 1)
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_PARAM_NOTIFY_INTERVAL		((uint8)0x18)

/**
* @brief   API Icu_GetVersionInfo is called and the parameter versioninfo is is invalid
*		   ( e.g. NULL )
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_PARAM_VINFO				((uint8)0x19)

/**
* @brief   API Icu_GetEdgeNumbers service called when the Counter rolls over
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_EDGECOUNTING_OVERFLOW		((uint8)0xD0)

/**
* @brief   API Icu_GetTimestampIndex service called when the Time stamp count overflows
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_TIMESTAMP_OVERFLOW		((uint8)0xD1)

/**
* @brief   API Icu_GetTimeElapsed service called when the Time elapsed overflows
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_MEASUREMENT_OVERFLOW		((uint8)0xD2)

/**
* @brief   API Icu_EnableWakeup and Icu_DisableWakeup services called in ICU_SLEEP_MODE
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_INVALID_MODE				((uint8)0xD3)

/**
* @brief   API Check mode before set up feature for channel
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_FORBIDEN_MODE				((uint8)0xD4)

/**
* @brief   Can not set ECAP pwm continue when continues mode
* @implements Icu_ErrorCodes_define
* */
#define ICU_E_CONTINUE_MODE				((uint8)0xD5)
/**
* @brief API service ID for Icu_Init function
* @details Parameters used when raising an error/exception
* */
#define ICU_INIT_ID						((uint8)0x00)
/**
* @brief API service ID for Icu_DeInit function
* @details Parameters used when raising an error/exception
* */
#define ICU_DEINIT_ID					((uint8)0x01)

/**
* @brief API service ID for Icu_SetMode function
* @details Parameters used when raising an error/exception
* */
#define ICU_SETMODE_ID					((uint8)0x02)

/**
* @brief API service ID for Icu_DisableWakeup function
* @details Parameters used when raising an error/exception
* */
#define ICU_DISABLEWAKEUP_ID			((uint8)0x03)

/**
* @brief API service ID for Icu_EnableWakeup function
* @details Parameters used when raising an error/exception
* */
#define ICU_ENABLEWAKEUP_ID				((uint8)0x04)

/**
* @brief API service ID for Icu_SetActivationCondition function
* @details Parameters used when raising an error/exception
* */
#define ICU_SETACTIVATIONCONDITION_ID	((uint8)0x05)

/**
* @brief API service ID for Icu_DisableNotification function
* @details Parameters used when raising an error/exception
* */
#define ICU_DISABLENOTIFICATION_ID		((uint8)0x06)

/**
* @brief API service ID for Icu_EnableNotification function
* @details Parameters used when raising an error/exception
* */
#define ICU_ENABLENOTIFICATION_ID		((uint8)0x07)

/**
* @brief API service ID for Icu_GetInputState function
* @details Parameters used when raising an error/exception
* */
#define ICU_GETINPUTSTATE_ID			((uint8)0x08)

/**
* @brief API service ID for Icu_StartTimestamp function
* @details Parameters used when raising an error/exception
* */
#define ICU_STARTTIMESTAMP_ID			((uint8)0x09)

/**
* @brief API service ID for Icu_StopTimestamp function
* @details Parameters used when raising an error/exception
* */
#define ICU_STOPTIMESTAMP_ID			((uint8)0x0A)

/**
* @brief API service ID for Icu_GetTimestampIndex function
* @details Parameters used when raising an error/exception
* */
#define ICU_GETTIMESTAMPINDEX_ID		((uint8)0x0B)

/**
* @brief API service ID for Icu_ResetEdgeCount function
* @details Parameters used when raising an error/exception
* */
#define ICU_RESETEDGECOUNT_ID			((uint8)0x0C)

/**
* @brief API service ID for Icu_EnableEdgeCount function
* @details Parameters used when raising an error/exception
* */
#define ICU_ENABLEEDGECOUNT_ID			((uint8)0x0D)

/**
* @brief API service ID for Icu_DisableEdgeCount function
* @details Parameters used when raising an error/exception
* */
#define ICU_DISABLEEDGECOUNT_ID			((uint8)0x0E)

/**
* @brief API service ID for Icu_GetEdgeNumbers function
* @details Parameters used when raising an error/exception
* */
#define ICU_GETEDGENUMBERS_ID			((uint8)0x0F)

/**
* @brief API service ID for Icu_GetTimeElapsed function
* @details Parameters used when raising an error/exception
* */
#define ICU_GETTIMEELAPSED_ID			((uint8)0x10)

/**
* @brief API service ID for Icu_GetDutyCycleValues function
* @details Parameters used when raising an error/exception
* */
#define ICU_GETDUTYCYCLEVALUES_ID		((uint8)0x11)

/**
* @brief API service ID for Icu_GetVersionInfo function
* @details Parameters used when raising an error/exception
* */
#define ICU_GETVERSIONINFO_ID			((uint8)0x12)

/**
* @brief API service ID for Icu_StartSignalMeasurement function
* @details Parameters used when raising an error/exception
* */
#define ICU_STARTSIGNALMEASUREMENT_ID	((uint8)0x13)

/**
* @brief API service ID for Icu_StopSignalMeasurement function
* @details Parameters used when raising an error/exception
* */
#define ICU_STOPSIGNALMEASUREMENT_ID	((uint8)0x14)

/**
* @brief API service ID for Icu_CheckWakeup function
* @details Parameters used when raising an error/exception
* */
#define ICU_CHECKWAKEUP_ID				((uint8)0x15)
/**
* @brief API service ID for Icu_EnableEdgeDetection function
* @details Parameters used when raising an error/exception
* */
#define ICU_ENABLEEDGEDETECTION_ID		((uint8)0x16)

/**
* @brief API service ID for Icu_DisableEdgeDetection function
* @details Parameters used when raising an error/exception
* */
#define ICU_DISABLEEDGEDETECTION_ID		((uint8)0x17)

/**
* @brief API service ID for Icu_SetUserConfigInfo function
* @details Parameters used when raising an error/exception
* */
#define ICU_SETUSERCONFIGINFO_ID		((uint8)0x18)

/**
* @brief   API service ID for Icu_GetPulseWidth function
* @details Parameters used when raising an error/exception
*/
#define ICU_GET_PULSE_WIDTH_ID			((uint8)0x1AU)

/*================================================================================================*/



/*==================================================================================================
*											   ENUMS
==================================================================================================*/

/**
 * @brief Definition of the type of wake up capability of an ICU channel.
 *
 * */
typedef enum
{
	ICU_WAKEUP_NOTCAPABLE = 0x0U,	 /*< @brief Channel is not wakeup capable. */
	ICU_WAKEUP_CAPABLE	  = 0x1U	 /*< @brief TChannel is wakeup capable. */
} Icu_WakeupCapableType;


/*==================================================================================================
*								   STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/


/**
 * @brief	 Structure that contains ICU channel configuration.
 * @details  It contains the information like Icu Channel Mode, Channel Notification function,
 *			 overflow Notification function.
 * @implements Icu_ChannelConfigType_struct
 * */
typedef struct
{
	Icu_ParamType Icu_ParamValue;						 /*< @brief  Configuration parameters of
														 *			 hardware channel registers. */
	Icu_MeasurementModeType Icu_Channel_Mode;			 /*< @brief  EXTIRQ, ECAP, WKUP */
	Icu_MeasurementSubModeType Icu_Channel_Property;	 /*< @brief  CIRCULAR_BUFFER or
														 *			 LINEAR_BUFFER for TIME_STAMP,
														 *			 DUTY_CYCLE, HIGH_TIME, LOW_TIME
														 *			 or PERIOD_TIME for
														 *			 SIGNAL_MEASUREMENT and
														 *			 RISING_EDGE, FALLING_EDGE or
														 *			 BOTH_EDGES for EDGE_COUNTER. */
	Icu_NotifyType Icu_Channel_Notification;			 /*< @brief  Icu Channel Notification
														 *			 function for TIME_STAMP or
														 *			 EDGE_COUNTER mode. */
#if defined(ICU_OVERFLOW_NOTIFICATION_API) && (ICU_OVERFLOW_NOTIFICATION_API == STD_ON)
		/*< @brief	Icu Channel Overflow Notification function. */
	Icu_NotifyType Icu_Channel_OverflowNotification;
#endif	/* ICU_OVERFLOW_NOTIFICATION_API */
#if (ICU_REPORT_WAKEUP_SOURCE == STD_ON)
	Icu_WakeupValueType Icu_Channel_WakeupValue;		   /*< @brief EcuM wakeup source Id. */
#endif	/* ICU_REPORT_WAKEUP_SOURCE == STD_ON */

} Icu_ChannelConfigType;

/**
 * @brief This type contains initialization data.
 * @details he notification functions shall be configurable
 *		   as function pointers within the initialization data structure (Icu_ConfigType).
 *		   This type of the external data structure shall contain the
 *		   initialization data for the ICU driver. It shall contain:
 *		   - Wakeup Module Info (in case the wakeup-capability is true)
 *		   - ICU dependent properties for used HW units
 *		   - Clock source with optional prescaler (if provided by HW)
 * @implements Icu_ConfigType_struct
 * */
typedef struct
{
	/*< @brief The number of configured channels. */
	Icu_ChannelType nNumChannels;

	/** @brief Pointer to the list of Icu configured channels */
	Icu_ChannelConfigType (*Icu_ChannelConfigPtr)[];

	/** @brief Combined IP specific configuration structure */
	Icu_IpConfigType IpConfig;
} Icu_ConfigType;

/*==================================================================================================
*								   GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#define ICU_START_SEC_CONFIG_DATA_UNSPECIFIED
/*
* @violates @ref Icu_h_REF_1 precautions to prevent the contents
*		 of a header file being included twice
*/
#include "Icu_MemMap.h"

#ifdef ICU_PRECOMPILE_SUPPORT
extern Icu_ConfigType IcuConfigSet;
#else
extern Icu_ConfigType Icu_PBCfgVariantPredefined;
#endif /* #ifdef ICU_PRECOMPILE_SUPPORT */

#define ICU_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/*
* @violates @ref Icu_h_REF_1 precautions to prevent the contents
*		 of a header file being included twice
*/
#include "Icu_MemMap.h"

/*==================================================================================================
*									   FUNCTION PROTOTYPES
==================================================================================================*/

#define ICU_START_SEC_CODE
/*
* @violates @ref Icu_h_REF_1 precautions to prevent the contents
*		 of a header file being included twice
*/
#include "Icu_MemMap.h"


void Icu_Init(const Icu_ConfigType *ConfigPtr);


#if (ICU_DE_INIT_API == STD_ON)
void Icu_DeInit(void);
#endif /* ICU_DE_INIT_API */


#if (ICU_SET_MODE_API == STD_ON)
void Icu_SetMode(Icu_ModeType Mode);
#endif /* ICU_SET_MODE_API */


#if (ICU_DISABLE_WAKEUP_API == STD_ON)
void Icu_DisableWakeup(Icu_ChannelType Channel);
#endif /* ICU_DISABLE_WAKEUP_API */


#if (ICU_ENABLE_WAKEUP_API == STD_ON)
void Icu_EnableWakeup(Icu_ChannelType Channel);
#endif /* ICU_ENABLE_WAKEUP_API */


#if ((ICU_WAKEUP_FUNCTIONALITY_API == STD_ON) && (ICU_REPORT_WAKEUP_SOURCE == STD_ON) && \
 (ICU_ENABLE_WAKEUP_API == STD_ON))
void Icu_CheckWakeup(EcuM_WakeupSourceType WakeupSource);
#endif /* ICU_WAKEUP_FUNCTIONALITY_API && ICU_REPORT_WAKEUP_SOURCE	&&	ICU_ENABLE_WAKEUP_API */


void Icu_SetActivationCondition(Icu_ChannelType Channel, Icu_ActivationType Activation);


void Icu_DisableNotification(Icu_ChannelType Channel);


void Icu_EnableNotification(Icu_ChannelType Channel);


#if (ICU_GET_INPUT_STATE_API == STD_ON)
Icu_InputStateType Icu_GetInputState(Icu_ChannelType Channel);
#endif /* ICU_GET_INPUT_STATE_API */


#if (ICU_TIMESTAMP_API == STD_ON)
void Icu_StartTimestamp(Icu_ChannelType Channel, Icu_ValueType *BufferPtr,
		uint16 BufferSize, uint16 NotifyInterval);
#endif /* ICU_TIMESTAMP_API */


#if (ICU_TIMESTAMP_API == STD_ON)
void Icu_StopTimestamp(Icu_ChannelType Channel);
#endif /* ICU_TIMESTAMP_API */


#if (ICU_TIMESTAMP_API == STD_ON)
Icu_IndexType Icu_GetTimestampIndex(Icu_ChannelType Channel);
#endif /* ICU_TIMESTAMP_API */


#if (ICU_EDGE_COUNT_API == STD_ON)
void Icu_ResetEdgeCount(Icu_ChannelType Channel);
#endif /* ICU_EDGE_COUNT_API */


#if (ICU_EDGE_COUNT_API == STD_ON)
void Icu_EnableEdgeCount(Icu_ChannelType Channel);
#endif /* ICU_EDGE_COUNT_API */


#if (ICU_EDGE_COUNT_API == STD_ON)
void Icu_DisableEdgeCount(Icu_ChannelType Channel);
#endif /* ICU_EDGE_COUNT_API */


#if (ICU_EDGE_COUNT_API == STD_ON)
Icu_EdgeNumberType Icu_GetEdgeNumbers(Icu_ChannelType Channel);
#endif /* ICU_EDGE_COUNT_API */


#if (ICU_EDGE_DETECT_API == STD_ON)
void Icu_EnableEdgeDetection(Icu_ChannelType Channel);
#endif /* ICU_EDGE_DETECT_API */


#if (ICU_EDGE_DETECT_API == STD_ON)
void Icu_DisableEdgeDetection(Icu_ChannelType Channel);
#endif /* ICU_EDGE_DETECT_API */


#if (ICU_GET_TIME_ELAPSED_API== STD_ON)
Icu_ValueType Icu_GetTimeElapsed(Icu_ChannelType Channel);
#endif /* ICU_GET_TIME_ELAPSED_API */


#if (ICU_GET_DUTY_CYCLE_VALUES_API == STD_ON)
void Icu_GetDutyCycleValues(Icu_ChannelType Channel, Icu_DutyCycleType *DutyCycleValues);
#endif /* ICU_GET_DUTY_CYCLE_VALUES_API */


#if (ICU_SIGNAL_MEASUREMENT_API == STD_ON)
void Icu_StartSignalMeasurement(Icu_ChannelType Channel);
#endif /* ICU_SIGNAL_MEASUREMENT_API */


#if (ICU_SIGNAL_MEASUREMENT_API == STD_ON)
void Icu_StopSignalMeasurement(Icu_ChannelType Channel);
#endif /* ICU_SIGNAL_MEASUREMENT_API */


#if (ICU_GET_VERSION_INFO_API == STD_ON)
void Icu_GetVersionInfo(Std_VersionInfoType *versioninfo);
#endif	/* ICU_GET_VERSION_INFO_API == STD_ON */


#if (ICU_TIMESTAMP_API == STD_ON)
void Icu_SetUserConfigInfo(Icu_ChannelType nChannel, Icu_UserConfigType *pUserCfg);
#endif


#ifdef SUPPORT_TEST_CASE_MCAL_ICU
void Icu_ExtIrq_PortOutputTest(uint32 u32PortGroup, uint32 u32Index, boolean bHighLevel);
#endif
#define ICU_STOP_SEC_CODE
/*
* @violates @ref Icu_h_REF_1 precautions to prevent the contents
*		 of a header file being included twice
*/
#include "Icu_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif	/* ICU_H */
/** @} */

