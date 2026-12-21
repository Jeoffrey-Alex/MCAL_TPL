/**
 *	   @file			  Icu.c
 *	   @implements		  Icu_HLD_unit
 *	   @version 1.0.0
 *
 *	   @brief	AUTOSAR Icu - ICU Driver source file.
 *	   @details ICU driver source file, containing the Autosar API specification and other variables
 *				and functions that are exported by the ICU driver.
 *
 *	   @addtogroup ICU_MODULE
 *	   @{
 */
/*==================================================================================================
 *	   Project			   : AUTOSAR 4.4 MCAL
 *	   Platform			   : M57
 *	   Peripheral		   : ECAP Wakeup EXTIRQ
 *	   Dependencies		   : none
 *
 *	   Autosar ConfVariant :
 *	   SWVersion		   : 1.0.0
 *
 *     (c) Copyright 2019-2024 Axera Semiconductor, Inc.
 *       Copyright 2019-2024 AXERA.
 *	   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

// PRQA S 3332 EOF
#ifdef __cplusplus
extern "C"
{
#endif
/**
 * @page misra_violations MISRA-C:2004 violations
 *
 * @section Icu_c_REF_1
 *			Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements and comments
 *			before "#include". This violation  is not  fixed since	the inclusion  of MemMap.h
 *			is as  per Autosar	requirement MEMMAP003.
 *
 * @section Icu_c_REF_2
 *			Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to prevent
 *			the contents of a header file being included twice
 *			This is not a violation since all header files are protected against multiple inclusions
 *
 * @section Icu_c_REF_4
 *			Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form
 *			of pointer arithmetic.
 *			The violation occurs because the variables are defined as per Autosar API specifications
 *
 * @section Icu_c_REF_5
 *			Violates MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
 *			Middle layer between AUTOSAR and hardware needs a way to map HLD
 *			functions to IP functions.
 *
 * @section Icu_c_REF_6
 *			Violates MISRA 2004 Required Rule 8.10, could be made static
 *			The respective code could not be made static because of layers architecture design of
 *			the driver.
 *
 * @section Icu_c_REF_7
 *			Violates MISRA 2004 Required Rule 11.1, Conversions shall not be performed between a
 *			pointer to a function and a type other than an integral type. This violation is due to
 *			the pointer arithmetic used to write/ read the data to/from the buffers
 *
 *@section Icu_c_REF_8
 *			Violates MISRA 2004 Required Rule 8.7, Objects shall be defined at block scope if they
 *			are only accessed from within a single function.
 *			These objects are used in various parts of the code
 *
 *@section Icu_c_REF_9
 *			Violates MISRA 2004 Required Rule 10.1, The value of an expression of integer
 *			type shall not be implicitly converted to a different underlying type.
 *
 *@section Icu_c_REF_10
 *			Violates MISRA 2004 Required Rule 16.10, Ignore value is ignored as return value
 *			is always the same and the value itself is not needed.
 *
 * @section Icu_c_REF_11
 *			Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed between a pointer type
 *			and an integral type.
 *
 * @section [global]
 *			Violates MISRA 2004 Required Rule 5.1,Identifiers (internal and external) shall not rely
 *			on the significance of more than 31 characters.The used compilers use more than 31 chars
 *			for identifiers.
 *
 * @section [global]
 *			Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure 31
 *			character significance and case sensitivity are supported for external identifiers.
 *			This is not a violation since all the compilers used interpret the identifiers correctly
 *
 */

/*==================================================================================================
 *											INCLUDE FILES
 *	1) system and project includes
 *	2) needed interfaces from external units
 *	3) internal and external interfaces from this unit
==================================================================================================*/

#include "Mcal.h"
#include "Icu.h"
#include "Icu_Ipw.h"
#include "SchM_Icu.h"
#if (ICU_DEV_ERROR_DETECT == STD_ON)
	#include "Det.h"
#endif
#include "Icu_Irq.h"

/*==================================================================================================
*								   SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ICU_VENDOR_ID_C						212
#define ICU_MODULE_ID_C						122
#define ICU_AR_RELEASE_MAJOR_VERSION_C		4
#define ICU_AR_RELEASE_MINOR_VERSION_C		4
#define ICU_AR_RELEASE_REVISION_VERSION_C	0
#define ICU_SW_MAJOR_VERSION_C				1
#define ICU_SW_MINOR_VERSION_C				0
#define ICU_SW_PATCH_VERSION_C				3

/*==================================================================================================
 *										 FILE VERSION CHECKS
==================================================================================================*/
/* Check if this header file and Mcal.h are of the same vendor */
#if (ICU_VENDOR_ID_C != MCAL_VENDOR_ID)
	#error "Icu.c and Mcal.h have different vendor ids"
#endif

#if (( ICU_AR_RELEASE_MAJOR_VERSION_C    != MCAL_AR_RELEASE_MAJOR_VERSION) || \
	 ( ICU_AR_RELEASE_MINOR_VERSION_C    != MCAL_AR_RELEASE_MINOR_VERSION) || \
	 ( ICU_AR_RELEASE_REVISION_VERSION_C != MCAL_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Icu.c and Mcal.h are different"
#endif

/* Check if current file and Icu.h file are of the same version */
#if (ICU_VENDOR_ID_C != ICU_VENDOR_ID)
    #error "Icu.c and Icu.h have different vendor ids"
#endif
#if (ICU_MODULE_ID_C != ICU_MODULE_ID)
    #error "Icu.c and Icu.h have different module ids"
#endif
#if ((ICU_AR_RELEASE_MAJOR_VERSION_C    != ICU_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_AR_RELEASE_MINOR_VERSION_C    != ICU_AR_RELEASE_MINOR_VERSION) || \
     (ICU_AR_RELEASE_REVISION_VERSION_C != ICU_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu.c and Icu.h are different"
#endif
#if ((ICU_SW_MAJOR_VERSION_C != ICU_SW_MAJOR_VERSION) || \
     (ICU_SW_MINOR_VERSION_C != ICU_SW_MINOR_VERSION) || \
     (ICU_SW_PATCH_VERSION_C != ICU_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu.c and Icu.h are different"
#endif

/* Check if current file and Icu_Ipw.h file are of the same version */
#if (ICU_VENDOR_ID_C != ICU_IPW_VENDOR_ID)
    #error "Icu.c and Icu_Ipw.h have different vendor ids"
#endif
#if (ICU_MODULE_ID_C != ICU_IPW_MODULE_ID)
    #error "Icu.c and Icu_Ipw.h have different module ids"
#endif
#if ((ICU_AR_RELEASE_MAJOR_VERSION_C    != ICU_IPW_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_AR_RELEASE_MINOR_VERSION_C    != ICU_IPW_AR_RELEASE_MINOR_VERSION) || \
     (ICU_AR_RELEASE_REVISION_VERSION_C != ICU_IPW_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu.c and Icu_Ipw.h are different"
#endif
#if ((ICU_SW_MAJOR_VERSION_C != ICU_IPW_SW_MAJOR_VERSION) || \
     (ICU_SW_MINOR_VERSION_C != ICU_IPW_SW_MINOR_VERSION) || \
     (ICU_SW_PATCH_VERSION_C != ICU_IPW_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu.c and Icu_Ipw.h are different"
#endif

#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
#if (ICU_DEV_ERROR_DETECT == STD_ON)
/* Check if this header file and Det.h are of the same vendor */
#if (ICU_VENDOR_ID_C != DET_VENDOR_ID)
	#error "Icu.c and Det.h have different vendor ids"
#endif

#if (( ICU_AR_RELEASE_MAJOR_VERSION_C    != DET_AR_RELEASE_MAJOR_VERSION) || \
	 ( ICU_AR_RELEASE_MINOR_VERSION_C    != DET_AR_RELEASE_MINOR_VERSION) || \
	 ( ICU_AR_RELEASE_REVISION_VERSION_C != DET_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Icu.c and Det.h are different"
#endif
#endif
#endif

/* Check if current file and Icu_Irq.h file are of the same version */
#if (ICU_VENDOR_ID_C != ICU_IRQ_VENDOR_ID)
    #error "Icu.c and Icu_Irq.h have different vendor ids"
#endif
#if (ICU_MODULE_ID_C != ICU_IRQ_MODULE_ID)
    #error "Icu.c and Icu_Irq.h have different module ids"
#endif
#if ((ICU_AR_RELEASE_MAJOR_VERSION_C    != ICU_IRQ_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_AR_RELEASE_MINOR_VERSION_C    != ICU_IRQ_AR_RELEASE_MINOR_VERSION) || \
     (ICU_AR_RELEASE_REVISION_VERSION_C != ICU_IRQ_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu.c and Icu_Irq.h are different"
#endif
#if ((ICU_SW_MAJOR_VERSION_C != ICU_IRQ_SW_MAJOR_VERSION) || \
     (ICU_SW_MINOR_VERSION_C != ICU_IRQ_SW_MINOR_VERSION) || \
     (ICU_SW_PATCH_VERSION_C != ICU_IRQ_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu.c and Icu_Irq.h are different"
#endif

/*==================================================================================================
 *							 LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

#if ((ICU_VALIDATE_GLOBAL_CALL == STD_ON) || (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON))

typedef enum
{
	ICU_STATE_UNINIT = 0x00,
	ICU_STATE_IDLE
} Icu_eGlobalStateType;

#endif /* ((ICU_VALIDATE_GLOBAL_CALL == STD_ON) || (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)) */

/*==================================================================================================
*										   LOCAL MACROS
==================================================================================================*/

#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
/**
 * @brief	   This function ends the validation of calling a function on a channel
 * @details    This service is a non reentrant function on channel used for ending the validation
 *				  for the calls for functions that use one channel
 *
 * @param[in]	validation The function call was previously validated
 *
 * @return void
 *
 * @violates @ref Icu_c_REF_5  MISRA 2004 Advisory Rule 19.7, Function-like macro defined
 **/
#define Icu_EndValidateCallAndChannel(validation)

#endif /* (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)*/

/*==================================================================================================
 *										  LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
 *										  LOCAL VARIABLES
==================================================================================================*/
#define ICU_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Icu_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*				 and comments before '#include'
* @violates @ref Icu_c_REF_2 MISRA 2004 Advisory Rule 19.15, precautions to prevent the contents of
*				 a header file being included twice.
*/
#include "Icu_MemMap.h"

#if ((ICU_VALIDATE_GLOBAL_CALL == STD_ON) || (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON))

static Icu_eGlobalStateType Icu_GlobalState = ICU_STATE_UNINIT;

#endif /* ((ICU_VALIDATE_GLOBAL_CALL == STD_ON) || (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)) */

#define ICU_STOP_SEC_VAR_INIT_UNSPECIFIED
/*
 * @violates @ref Icu_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements
 * and comments before "#include"
 *
 * @violates @ref Icu_c_REF_2 precautions to prevent the contents
 *		  of a header file being included twice
 */
#include "Icu_MemMap.h"

/*==================================================================================================
 *										  GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
 *										  GLOBAL VARIABLES
==================================================================================================*/

#define ICU_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Icu_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*				 and comments before '#include'
* @violates @ref Icu_c_REF_2 MISRA 2004 Advisory Rule 19.15, precautions to prevent the contents of
*				 a header file being included twice.
*/
#include "Icu_MemMap.h"

/**
 * @brief Pointer initialized during init with the address of the received configuration structure.
 * @details Will be used by all functions to access the configuration data.
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 *
 * */
static Icu_ConfigType *Icu_pCfgPtr = NULL_PTR;

#define ICU_STOP_SEC_VAR_INIT_UNSPECIFIED
/*
 * @violates @ref Icu_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements
 * and comments before "#include"
 *
 * @violates @ref Icu_c_REF_2 precautions to prevent the contents
 *		  of a header file being included twice
 */
#include "Icu_MemMap.h"

#define ICU_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*
 * @violates @ref Icu_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements
 * and comments before "#include"
 *
 * @violates @ref Icu_c_REF_2 precautions to prevent the contents
 *		  of a header file being included twice
 */
#include "Icu_MemMap.h"

/**
 * @brief Saves the current Icu mode
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 *
 * @violates @ref Icu_c_REF_8 MISRA 2004 Required Rule 8.7, objects shall be
 *			 defined at block scope
 */
static Icu_ModeType Icu_CurrentMode;


/**
 * @brief	Stores actual state and configuration of ICU Channels
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
volatile static Icu_ChannelStateType Icu_aChannelState[ICU_MAX_CHANNEL];


#if (ICU_SIGNAL_MEASUREMENT_API == STD_ON)
/**
* @brief Array for saving the period
* @violates @ref Icu_c_REF_8 MISRA 2004 Required Rule 8.7, objects shall be
*			defined at block scope
*/
static volatile Icu_ValueType Icu_aPeriod[ICU_MAX_CHANNEL];


/**
* @brief Array for saving the pulse width of active time
* @violates @ref Icu_c_REF_8 MISRA 2004 Required Rule 8.7, objects shall be
*			defined at block scope
*/
static volatile Icu_ValueType Icu_aActivePulseWidth[ICU_MAX_CHANNEL];

#endif /* ICU_SIGNAL_MEASUREMENT_API */


#define ICU_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*
 * @violates @ref Icu_c_REF_1 only preprocessor statements and
 *		  comments before "#include".
 */
/*
 * @violates @ref Icu_c_REF_2 precautions to prevent the contents
 *		  of a header file being included twice
 */
#include "Icu_MemMap.h"
/*
 *
 */
#define ICU_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
/*
 * @violates @ref Icu_c_REF_1 only preprocessor statements and
 *		  comments before "#include".
 */
/*
 * @violates @ref Icu_c_REF_2 precautions to prevent the contents
 *		  of a header file being included twice
 */
#include "Icu_MemMap.h"

/*
 *
 */
#define ICU_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
/*
 * @violates @ref Icu_c_REF_1 only preprocessor statements and
 *		  comments before "#include".
 */
/*
 * @violates @ref Icu_c_REF_2 precautions to prevent the contents
 *		  of a header file being included twice
 */
#include "Icu_MemMap.h"
/*==================================================================================================
 *									  LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#define ICU_START_SEC_CODE
/*
 * @violates @ref Icu_c_REF_1 MISRA 2004 Advisory Rule 19.1, only preprocessor statements and
 *		  comments before "#include"
 */
/*
 * @violates @ref Icu_c_REF_2 precautions to prevent the contents
 *		  of a header file being included twice
 */
#include "Icu_MemMap.h"

LOCAL_INLINE void Icu_SetBitChState(Icu_ChannelType Channel, Icu_ChannelStateType mask);

LOCAL_INLINE Icu_ChannelStateType Icu_GetBitChState(Icu_ChannelType Channel, Icu_ChannelStateType mask);
LOCAL_INLINE void Icu_ClearBitChState(Icu_ChannelType Channel, Icu_ChannelStateType mask);
#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
LOCAL_INLINE Std_ReturnType Icu_ValidateGlobalCall(uint8 u8ServiceId);
#endif /* ICU_VALIDATE_GLOBAL_CALL == STD_ON */

#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
LOCAL_INLINE void Icu_EndValidateGlobalCall(Std_ReturnType validation,uint8 u8ServiceId);
#endif /* ICU_VALIDATE_GLOBAL_CALL == STD_ON*/

#if ((ICU_VALIDATE_GLOBAL_CALL == STD_ON) && (ICU_SET_MODE_API == STD_ON))
LOCAL_INLINE Std_ReturnType Icu_ValidateCallSetMode(Icu_ModeType Mode);
#endif /*((ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON) && #if (ICU_SET_MODE_API == STD_ON))*/

#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
LOCAL_INLINE Std_ReturnType Icu_ValidateCallAndChannel(Icu_ChannelType Channel, uint8 u8ModeMask, uint8 u8ServiceId);
#endif

#if ((ICU_OVERFLOW_NOTIFICATION_API == STD_OFF) && (ICU_VALIDATE_PARAMS == STD_ON))
#if ((ICU_EDGE_COUNT_API == STD_ON) || (ICU_TIMESTAMP_API == STD_ON) || \
	 (ICU_GET_TIME_ELAPSED_API == STD_ON) || (ICU_GET_DUTY_CYCLE_VALUES_API == STD_ON) )
LOCAL_INLINE boolean Icu_GetOverflow(Icu_ChannelType Channel, uint8 u8ServiceId, uint8 u8Error);
#endif
#endif	/* ((ICU_OVERFLOW_NOTIFICATION_API == STD_OFF) && (ICU_VALIDATE_PARAMS == STD_ON) */

#if (ICU_VALIDATE_PARAMS == STD_ON)
LOCAL_INLINE Std_ReturnType Icu_ValidatePtrInit(const Icu_ConfigType *ConfigPtr);
#endif /* (ICU_VALIDATE_PARAMS == STD_ON)*/

#if ((ICU_VALIDATE_PARAMS == STD_ON) && (ICU_SET_MODE_API == STD_ON))
LOCAL_INLINE Std_ReturnType Icu_ValidateMode(Icu_ModeType Mode);
#endif /*(ICU_VALIDATE_PARAMS == STD_ON) && (ICU_SET_MODE_API == STD_ON*/

#if((ICU_VALIDATE_PARAMS == STD_ON) && \
	((ICU_WAKEUP_FUNCTIONALITY_API == STD_ON) || (ICU_ENABLE_WAKEUP_API == STD_ON)|| \
	 (ICU_DISABLE_WAKEUP_API == STD_ON)))

LOCAL_INLINE Std_ReturnType Icu_ValidateWakeupChannel(Icu_ChannelType Channel, uint8 u8ServiceId);
#endif /* ICU_VALIDATE_PARAMS == STD_ON */

#if (ICU_VALIDATE_PARAMS == STD_ON)
LOCAL_INLINE Std_ReturnType Icu_ValidateActivation(Icu_ActivationType Activation);
#endif /* ICU_VALIDATE_PARAMS == STD_ON) */

#if ((ICU_VALIDATE_PARAMS == STD_ON) && (ICU_TIMESTAMP_API == STD_ON))
LOCAL_INLINE Std_ReturnType Icu_ValidateTimestamp(Icu_ChannelType Channel, Icu_ValueType *pBufferPtr,
		uint16 u16BufferSize, uint16 u16NotifyInterval);
#endif /* (ICU_VALIDATE_PARAMS == STD_ON) && (ICU_TIMESTAMP_API == STD_ON) */


#if ((ICU_VALIDATE_PARAMS == STD_ON) &&(ICU_TIMESTAMP_API == STD_ON))
LOCAL_INLINE Std_ReturnType Icu_ValidateChannelStartState(Icu_ChannelType Channel);
#endif /* (ICU_VALIDATE_PARAMS == STD_ON) &&(ICU_TIMESTAMP_API == STD_ON) */

#if ((ICU_VALIDATE_PARAMS == STD_ON) && \
		((ICU_GET_TIME_ELAPSED_API == STD_ON) || (ICU_GET_DUTY_CYCLE_VALUES_API == STD_ON)))
LOCAL_INLINE Std_ReturnType Icu_ValidateSignalMeasurementProperty(Icu_ChannelType Channel, uint16 u16ModePropertyMask, uint8 u8ServiceId);
#endif /* (ICU_VALIDATE_PARAMS == STD_ON) && (...) */

#if ((ICU_VALIDATE_PARAMS == STD_ON) && (ICU_GET_DUTY_CYCLE_VALUES_API == STD_ON))
LOCAL_INLINE Std_ReturnType Icu_ValidatePtrDutyCycle(Icu_DutyCycleType *DutyCycleValues);
#endif /* ((ICU_VALIDATE_PARAMS == STD_ON) && (ICU_GET_DUTY_CYCLE_VALUES_API == STD_ON))*/

#if ((ICU_VALIDATE_PARAMS == STD_ON) && (ICU_GET_VERSION_INFO_API == STD_ON))
LOCAL_INLINE Std_ReturnType Icu_ValidateVersionInfoCall(Std_VersionInfoType *versioninfo);
#endif /* (ICU_VALIDATE_PARAMS == STD_ON) && (ICU_GET_VERSION_INFO_API == STD_ON */

#if (ICU_ENABLE_WAKEUP_API == STD_ON) || (ICU_TIMESTAMP_API == STD_ON) || \
	(ICU_EDGE_COUNT_API == STD_ON) || (ICU_EDGE_DETECT_API == STD_ON) || \
	(ICU_SIGNAL_MEASUREMENT_API == STD_ON)
#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
LOCAL_INLINE Std_ReturnType Icu_ValidateModeForSetUpFeature(uint8 u8ApiId);
#endif /* ICU_VALIDATE_GLOBAL_CALL == STD_ON */
#endif

LOCAL_INLINE void Icu_CallNotification(Icu_ChannelType Channel);

/*==================================================================================================
 *										  LOCAL FUNCTIONS
==================================================================================================*/



/**
* @brief	  Icu_SetBitChState
* @details	  Set the Icu_aChannelState bitfield specified by mask parameter in an atomic way.
*
* @param[in]	  Channel  - The index of ICU channel for current configuration structure
* @param[in]	  mask	  - bitfield mask
*
* @return void
*
*/
LOCAL_INLINE void Icu_SetBitChState(Icu_ChannelType Channel, Icu_ChannelStateType mask)
{
	SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_00();
	{
		Icu_aChannelState[Channel] |= mask;
	}
	SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_00();
}


/**
 * @brief	   Icu_GetBitChState
 * @details    Return the Icu_aChannelState bitfield specified by mask parameter in an atomic way.
 *
 * @param[in]	   Channel	- The index of ICU channel for current configuration structure
 * @param[in]	   mask    - bitfield mask
 * @return		   Bitfield specified by mask parameter
 * @retval		   ICU_CHANNEL_STATE_WKUP Wakeup feature is currently enabled
 * @retval		   ICU_CHANNEL_STATE_IDLE The current channel status is idle
 * @retval		   ICU_CHANNEL_STATE_NOTIFICATION Notification is enabled
 * @retval		   ICU_CHANNEL_STATE_RUNNING The current channel state is Running
 *
 */
LOCAL_INLINE Icu_ChannelStateType Icu_GetBitChState(Icu_ChannelType Channel, Icu_ChannelStateType mask)
{
	Icu_ChannelStateType value;

	value = Icu_aChannelState[Channel] & mask;

	return value;
}


/**
* @brief	  Icu_ClearBitChState
* @details	  Clear the Icu_aChannelState bitfield specified by mask parameter in an atomic way.
*
* @param[in]	  Channel  - The index of ICU channel for current configuration structure
* @param[in]	  mask	  - bitfield mask
*
* @return void
*
*/
LOCAL_INLINE void Icu_ClearBitChState(Icu_ChannelType Channel, Icu_ChannelStateType mask)
{
	SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_01();
	{
		Icu_aChannelState[Channel] &= ((Icu_ChannelStateType)(~mask));
	}
	SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_01();
}

#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
/**
 * @brief	   This function validates the global call
 * @details    This service is a non reentrant function used for validating the calls for functions
 *				  that uses all the channels - Icu_Init, Icu_DeInit, Icu_SetMode.
 *
 * @param[in]  u8ServiceId The service id of the caller function
 *
 * @return		   The validity of the function call
 * @retval		E_OK	  The function call is valid
 * @retval		E_NOT_OK The function call is invalid
 * @implements	Icu_ValidateGlobalCall_Activity
 *
 * */
LOCAL_INLINE Std_ReturnType Icu_ValidateGlobalCall(uint8 u8ServiceId)
{
	Std_ReturnType valid = (Std_ReturnType)E_OK;

	if (ICU_STATE_UNINIT == Icu_GlobalState)
	{
		if (ICU_INIT_ID != u8ServiceId)
		{
			/*
			* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value
			* is always the same and the value itself is not needed.
			*/
#if (ICU_DEV_ERROR_DETECT == STD_ON)
			(void)Det_ReportError((uint16)ICU_MODULE_ID, 0U, u8ServiceId, ICU_E_UNINIT);
#endif
			valid = (Std_ReturnType)E_NOT_OK;
		}
	}
	else
	{
		if (ICU_INIT_ID == u8ServiceId)
		{
			/*
			* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value
			* is always the same and the value itself is not needed.
			*/
#if (ICU_DEV_ERROR_DETECT == STD_ON)
			(void)Det_ReportError((uint16)ICU_MODULE_ID, 0U, u8ServiceId, ICU_E_ALREADY_INITIALIZED);
#endif
			valid = (Std_ReturnType)E_NOT_OK;
		}
	}
	return valid;
}
#endif /* ICU_VALIDATE_GLOBAL_CALL == STD_ON */

#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
/**
 * @brief	   This function ends the validation of the global call.
 * @details    This service is a non reentrant function used for end the validation the calls for
 *			   functions that uses all the channels - Icu_Init, Icu_DeInit, Icu_SetMode.
 *
 * @param[in]	u8ServiceId  The service id of the caller function
 * @param[in]	validation The function call was previously validated
 * @return void
 *
 * */
LOCAL_INLINE void Icu_EndValidateGlobalCall(Std_ReturnType validation, uint8 u8ServiceId)
{
	if ((Std_ReturnType)E_OK == validation)
	{
		if (ICU_DEINIT_ID == u8ServiceId)
		{
			Icu_GlobalState = ICU_STATE_UNINIT;
		}
		else
		{
			Icu_GlobalState = ICU_STATE_IDLE;
		}
	}
}
#endif /* ICU_VALIDATE_GLOBAL_CALL == STD_ON*/

#if ((ICU_VALIDATE_GLOBAL_CALL == STD_ON) && (ICU_SET_MODE_API == STD_ON))
/**
 * @brief	   This function checks if running operations are performed while changing the Icu mode
 *
 * @return		   The validity of the function call
 * @retval		E_OK	  The function call is valid
 * @retval		E_NOT_OK The function call is invalid
 * @implements Icu_ValidateCallSetMode_Activity
 */
LOCAL_INLINE Std_ReturnType Icu_ValidateCallSetMode(Icu_ModeType Mode)
{
	Icu_ChannelType numChl;
	Std_ReturnType valid = (Std_ReturnType)E_OK;

	/*Check that there is no channel that is running and is not wake-up capable*/
	if (Mode != Icu_CurrentMode)
	{
		boolean bChRunning	= (boolean)FALSE;

		for (numChl = 0U; numChl < Icu_pCfgPtr->nNumChannels; numChl++)
		{	/*Call low level function*/

			if((ICU_CHANNEL_STATE_RUNNING == Icu_GetBitChState(numChl, ICU_CHANNEL_STATE_RUNNING|ICU_CHANNEL_STATE_WKUP)))
			{
				bChRunning	= (boolean)TRUE;
				/*
				* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value is always the same and the value itself is not needed.
				*/
#if (ICU_DEV_ERROR_DETECT == STD_ON)
				(void)Det_ReportError((uint16)ICU_MODULE_ID, 0U, ICU_SETMODE_ID, ICU_E_BUSY_OPERATION);
#endif
				break;
			}

		}
		valid = ((boolean)TRUE == bChRunning)? (Std_ReturnType)E_NOT_OK : (Std_ReturnType)E_OK;
	}

	return valid;

}
#endif /*((ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON) && #if (ICU_SET_MODE_API == STD_ON))*/

#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
/**
 * @brief		This function validates the call for a specific channel
 * @details		This service is a non reentrant function on channel used for validating the calls
 *				for functions that use one channel
 *
 * @param[in]	Channel			 Numeric identifier of the ICU channel
 * @param[in]	ModeMask		 The modes that are valid for the specific channel
 * @param[in]	u8ServiceId		   The service id of the caller function
 * @return		   The validity of the function call
 * @retval		E_OK	  The function call is valid
 * @retval		E_NOT_OK The function call is invalid
 *
 * @implements Icu_ValidateCallAndChannel_Activity
 *
 * */
LOCAL_INLINE Std_ReturnType Icu_ValidateCallAndChannel(Icu_ChannelType Channel, uint8 u8ModeMask, uint8 u8ServiceId)
{
	Std_ReturnType valid = (Std_ReturnType)E_NOT_OK;

	if (ICU_STATE_UNINIT == Icu_GlobalState)
	{
		/*
		* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value is always the same and the value itself is not needed.
		*/
#if (ICU_DEV_ERROR_DETECT == STD_ON)
		(void)Det_ReportError((uint16)ICU_MODULE_ID, 0U, u8ServiceId, ICU_E_UNINIT);
#endif
	}
	else
	{
		Icu_MeasurementModeType tempMode = (*(Icu_pCfgPtr->Icu_ChannelConfigPtr))[Channel].Icu_Channel_Mode;

		if ((Channel > Icu_pCfgPtr->nNumChannels) || (tempMode != (Icu_MeasurementModeType)( u8ModeMask & (uint8)tempMode)))
		{
			/*
			* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value is always the same and the value itself is not needed.
			*/
#if (ICU_DEV_ERROR_DETECT == STD_ON)
			(void)Det_ReportError((uint16)ICU_MODULE_ID, 0U, u8ServiceId, ICU_E_PARAM_CHANNEL);
#endif
		}
		else
		{
			valid = (Std_ReturnType)E_OK;
		}
	}

	return valid;
}
#endif

#if ((ICU_OVERFLOW_NOTIFICATION_API == STD_OFF) && (ICU_VALIDATE_PARAMS == STD_ON))
#if ((ICU_EDGE_COUNT_API == STD_ON) || (ICU_TIMESTAMP_API == STD_ON) || \
	 (ICU_GET_TIME_ELAPSED_API == STD_ON) || (ICU_GET_DUTY_CYCLE_VALUES_API == STD_ON) )
/**
 * @brief	   This indicates the overflow status for a specific channel
 * @details    In case the overflow notification is not activated, this service reports the overflow
 *				  status on a specific channel
 *
 * @param[in]	Channel			 Numeric identifier of the ICU channel
 * @param[in]	u8ServiceId			 The service id of the caller function
 * @param[in]	u8Error			   The error id that is reported in case of overflow
 *
 * @return		Status of the overflow flag
 * @retval		true		  an overflow event occurred for the given channel
 * @retval		false		  an overflow event has not occurred for a given channel
 *
 *
 * */
LOCAL_INLINE boolean Icu_GetOverflow(Icu_ChannelType Channel, uint8 u8ServiceId, uint8 u8Error)
{
	boolean bOverflow = (boolean)FALSE;
	boolean bChOverflowState = (boolean)FALSE;

	if (ICU_CHANNEL_STATE_OVERFLOW == Icu_GetBitChState(Channel,ICU_CHANNEL_STATE_OVERFLOW))
	{
		bChOverflowState = (boolean)TRUE;
	}

	if (((boolean)TRUE == Icu_Ipw_Get_Overflow(Channel, &Icu_pCfgPtr->IpConfig)) || \
		((boolean)TRUE == bChOverflowState)
	   )
	{
		/*
		* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value is always the same and the value itself is not needed.
		*/
#if (ICU_DEV_ERROR_DETECT == STD_ON)
		(void)Det_ReportError((uint16)ICU_MODULE_ID, (uint8)0U, u8ServiceId, u8Error);
#endif
		bOverflow = (boolean)TRUE;
	}

	return bOverflow;
}
#endif
#endif	/* ((ICU_OVERFLOW_NOTIFICATION_API == STD_OFF) && (ICU_VALIDATE_PARAMS == STD_ON) */

#if (ICU_VALIDATE_PARAMS == STD_ON)

/**
 * @brief			   This function validate the initialization pointer.
 *
 * @param[in]		  ConfigPtr		   Pointer to a selected configuration structure.
 *
 * @return		   The validity of the function call
 * @retval		E_OK	  The function call is valid
 * @retval		E_NOT_OK The function call is invalid
 *
 * */
LOCAL_INLINE Std_ReturnType Icu_ValidatePtrInit(const Icu_ConfigType *ConfigPtr)
{
	Std_ReturnType valid = (Std_ReturnType)E_OK;

#ifdef ICU_PRECOMPILE_SUPPORT
	if (NULL_PTR != ConfigPtr)
	{
#else
	if (NULL_PTR == ConfigPtr)
	{
#endif /*ICU_PRECOMPILE_SUPPORT*/
	   /*
		* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value is always the same and the value itself is not needed.
		*/
#if (ICU_DEV_ERROR_DETECT == STD_ON)
		(void)Det_ReportError((uint16)ICU_MODULE_ID, 0U, ICU_INIT_ID, ICU_E_INIT_FAILED);
#endif
		valid = (Std_ReturnType)E_NOT_OK;
	}
	return valid;
}
#endif /* (ICU_VALIDATE_PARAMS == STD_ON)*/

#if ((ICU_VALIDATE_PARAMS == STD_ON) && (ICU_SET_MODE_API == STD_ON))
/**
 * @brief			  This function validate the mode that will be set in the driver.
 *
 * @param[in]		   Mode		   Specifies the operation mode
 *
 * @return			   The validity of the function call
 * @retval			E_OK	  The function call is valid
 * @retval			E_NOT_OK The function call is invalid
 *
 * @implements		   Icu_ValidateMode_Activity
 *
 * */
LOCAL_INLINE Std_ReturnType Icu_ValidateMode(Icu_ModeType Mode)
{
	Std_ReturnType valid =	(Std_ReturnType)E_NOT_OK;

	if ((ICU_MODE_SLEEP != Mode) && (ICU_MODE_NORMAL != Mode))
	{
		/*
		* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value is always the same and the value itself is not needed.
		*/
#if (ICU_DEV_ERROR_DETECT == STD_ON)
		(void)Det_ReportError((uint16)ICU_MODULE_ID, 0U, ICU_SETMODE_ID, ICU_E_PARAM_MODE);
#endif
	}
	else
	{
		valid = (Std_ReturnType)E_OK;
	}
	return valid;
}
#endif /*(ICU_VALIDATE_PARAMS == STD_ON) && (ICU_SET_MODE_API == STD_ON*/

#if((ICU_VALIDATE_PARAMS == STD_ON) && \
	((ICU_WAKEUP_FUNCTIONALITY_API == STD_ON) || (ICU_ENABLE_WAKEUP_API == STD_ON)|| \
	 (ICU_DISABLE_WAKEUP_API == STD_ON)))
/**
 * @brief		   This function validates a wakeup channel
 *
 * @param[in]	Channel			 Numeric identifier of the ICU channel
 * @param[in]	u8ServiceId		   The service id of the caller function
 *
 * @return		   The validity of the function call
 * @retval		E_OK	  The function call is valid
 * @retval		E_NOT_OK The function call is invalid
 *
 * @implements Icu_ValidateWkupChannel_Activity
 * */
LOCAL_INLINE Std_ReturnType Icu_ValidateWakeupChannel(Icu_ChannelType Channel, uint8 u8ServiceId)
{
	Std_ReturnType valid =	(Std_ReturnType)E_OK;
	Icu_ParamType tempParamValue = \
									(*(Icu_pCfgPtr->Icu_ChannelConfigPtr))[Channel].Icu_ParamValue;

	if ((Icu_ParamType)ICU_WAKEUP_MASK != (tempParamValue& (Icu_ParamType)ICU_WAKEUP_MASK))
	{
		/*
		* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value is always the same and the value itself is not needed.
		*/
#if (ICU_DEV_ERROR_DETECT == STD_ON)
		(void)Det_ReportError((uint16)ICU_MODULE_ID, 0U, u8ServiceId, ICU_E_PARAM_CHANNEL);
#endif
		valid =  (Std_ReturnType)E_NOT_OK;
	}
	return valid;
}
#endif /* ICU_VALIDATE_PARAMS == STD_ON */

#if (ICU_VALIDATE_PARAMS == STD_ON)
/**
 * @brief	   This service validates the activation condition.
 *
 * @param[in]	Activation		 Type of activation.
 *
 * @return		The validity of the function call
 * @retval		E_OK	  The function call is valid
 * @retval		E_NOT_OK The function call is invalid
 *
 * @implements Icu_ValidateActivation_Activity
 *
 * */
LOCAL_INLINE Std_ReturnType Icu_ValidateActivation(Icu_ActivationType Activation)
{
	Std_ReturnType valid = (Std_ReturnType)E_OK;

	if ((ICU_RISING_EDGE != Activation) && (ICU_FALLING_EDGE != Activation) && \
		(ICU_BOTH_EDGES != Activation)
	   )
	{
		/*
		* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value is always the same and the value itself is not needed.
		*/
#if (ICU_DEV_ERROR_DETECT == STD_ON)
		(void)Det_ReportError((uint16)ICU_MODULE_ID, 0U, ICU_SETACTIVATIONCONDITION_ID, ICU_E_PARAM_ACTIVATION);
#endif
		valid = (Std_ReturnType)E_NOT_OK;
	}
	return valid;
}
#endif /* ICU_VALIDATE_PARAMS == STD_ON) */

#if ((ICU_VALIDATE_PARAMS == STD_ON) && (ICU_TIMESTAMP_API == STD_ON))
/**
 * @brief		   This function validate of the timestamp parameters.
 * @details		   This service validates the timestamp parameters passed to Icu_StartTimestamp.
 *
 * @param[in]	Channel			 Numeric identifier of the ICU channel
 * @param[in]	pBufferPtr		  Pointer to the buffer-array where the timestamp values shall be
 *								   placed.
 * @param[in]	u16BufferSize		Size of the external buffer (number of entries)
 * @param[in]	u16NotifyInterval	Notification interval (number of events).
 *
 * @return		   The validity of the function call
 * @retval		E_OK	  The function call is valid
 * @retval		E_NOT_OK The function call is invalid
 *
 * @implements	Icu_ValidateTimestamp_Activity
 *
 * */
LOCAL_INLINE Std_ReturnType Icu_ValidateTimestamp(Icu_ChannelType Channel, Icu_ValueType *pBufferPtr, uint16 u16BufferSize, uint16 u16NotifyInterval)
{
	Std_ReturnType valid = (Std_ReturnType)E_NOT_OK;

	if (NULL_PTR == pBufferPtr)
	{
		/*
		* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value is always the same and the value itself is not needed.
		*/
#if (ICU_DEV_ERROR_DETECT == STD_ON)
		(void)Det_ReportError((uint16)ICU_MODULE_ID, 0U, ICU_STARTTIMESTAMP_ID, ICU_E_PARAM_POINTER);
#endif
	}
	else if ((uint16)0U == u16BufferSize)
	{
		/*
		* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value is always the same and the value itself is not needed.
		*/
#if (ICU_DEV_ERROR_DETECT == STD_ON)
		(void)Det_ReportError((uint16)ICU_MODULE_ID, 0U, ICU_STARTTIMESTAMP_ID, ICU_E_PARAM_BUFFER_SIZE);
#endif
	}
	else if ((ICU_CHANNEL_STATE_NOTIFICATION == Icu_GetBitChState(Channel,ICU_CHANNEL_STATE_NOTIFICATION)) && (NULL_PTR != (*(Icu_pCfgPtr->Icu_ChannelConfigPtr))[Channel].Icu_Channel_Notification) && ((uint16)0U == u16NotifyInterval))
	{
		/*
		* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value is always the same and the value itself is not needed.
		*/
#if (ICU_DEV_ERROR_DETECT == STD_ON)
		(void)Det_ReportError((uint16)ICU_MODULE_ID, 0U, ICU_STARTTIMESTAMP_ID, ICU_E_PARAM_NOTIFY_INTERVAL);
#endif
	}
	else
	{
		valid = (Std_ReturnType)E_OK;
	}
	return valid;
}
#endif /* (ICU_VALIDATE_PARAMS == STD_ON) && (ICU_TIMESTAMP_API == STD_ON) */


#if ((ICU_VALIDATE_PARAMS == STD_ON) &&(ICU_TIMESTAMP_API == STD_ON))
/**
 * @brief	   This function validates the state of timestamp channel
 *
 * @param[in]	Channel			 Numeric identifier of the ICU channel
 *
 * @return		   The validity of the function call
 * @retval		E_OK	  The function call is valid
 * @retval		E_NOT_OK The function call is invalid
 * @implements	Icu_ValidateChannelStartState_Activity
 *
 * */
LOCAL_INLINE Std_ReturnType Icu_ValidateChannelStartState(Icu_ChannelType Channel)
{
	Std_ReturnType valid = (Std_ReturnType)E_OK;

	if(ICU_CHANNEL_STATE_RUNNING != Icu_GetBitChState(Channel, ICU_CHANNEL_STATE_RUNNING))
	{
		 /*
		* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value is always the same and the value itself is not needed.
		*/
		(void)Det_ReportRuntimeError((uint16)ICU_MODULE_ID, 0U, ICU_STOPTIMESTAMP_ID, ICU_E_NOT_STARTED);
		 valid = (Std_ReturnType)E_NOT_OK;
	}
	return valid;
}
#endif /* (ICU_VALIDATE_PARAMS == STD_ON) &&(ICU_TIMESTAMP_API == STD_ON) */

#if ((ICU_VALIDATE_PARAMS == STD_ON) && \
		((ICU_GET_TIME_ELAPSED_API == STD_ON) || (ICU_GET_DUTY_CYCLE_VALUES_API == STD_ON)))
/**
 * @brief		This function validates the signal measurement property
 *
 * @param[in]	Channel					Numeric identifier of the ICU channel
 * @param[in]	u16ModePropertyMask		The mode property valid
 * @param[in]	u8ServiceId				The service id of the caller function
 *
 * @return		   The validity of the function call
 * @retval		E_OK	  The function call is valid
 * @retval		E_NOT_OK The function call is invalid
 *
 * @implements Icu_ValidateSignalMeasurementProperty_Activity
 * */
LOCAL_INLINE Std_ReturnType Icu_ValidateSignalMeasurementProperty(Icu_ChannelType Channel, uint16 u16ModePropertyMask, uint8 u8ServiceId)
{
	Std_ReturnType valid = (Std_ReturnType)E_OK;
	Icu_MeasurementSubModeType tempProperty = \
							   (*(Icu_pCfgPtr->Icu_ChannelConfigPtr))[Channel].Icu_Channel_Property;

	if((tempProperty) != (u16ModePropertyMask & tempProperty))
	{
		/*
		* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value is always the same and the value itself is not needed.
		*/
#if (ICU_DEV_ERROR_DETECT == STD_ON)
		(void)Det_ReportError((uint16)ICU_MODULE_ID, 0U, u8ServiceId, ICU_E_PARAM_CHANNEL);
#endif
		valid = (Std_ReturnType)E_NOT_OK;
	}
	return valid;
}
#endif /* (ICU_VALIDATE_PARAMS == STD_ON) && (...) */

#if ((ICU_VALIDATE_PARAMS == STD_ON) && (ICU_GET_DUTY_CYCLE_VALUES_API == STD_ON))
/**
 * @brief		This function validates the duty cycle parameter
 *
 * @param[in]	DutyCycleValues  Pointer to a buffer where the results (high time and period time)
 *								   shall be placed.
 *
 *
 * @return		The validity of the function call
 * @retval		E_OK	  The function call is valid
 * @retval		E_NOT_OK The function call is invalid
 *
 * @implements Icu_ValidatePtrDutyCycle_Activity
 *
 * */
LOCAL_INLINE Std_ReturnType Icu_ValidatePtrDutyCycle(Icu_DutyCycleType *DutyCycleValues)
{
	Std_ReturnType valid = (Std_ReturnType)E_OK;

	if (NULL_PTR == DutyCycleValues)
	{
		/*
		* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value is always the same and the value itself is not needed.
		*/
#if (ICU_DEV_ERROR_DETECT == STD_ON)
		(void)Det_ReportError((uint16)ICU_MODULE_ID, 0U, ICU_GETDUTYCYCLEVALUES_ID, ICU_E_PARAM_POINTER);
#endif
		valid = (Std_ReturnType)E_NOT_OK;
	}
	return valid;
}
#endif /* ((ICU_VALIDATE_PARAMS == STD_ON) && (ICU_GET_DUTY_CYCLE_VALUES_API == STD_ON))*/

#if ((ICU_VALIDATE_PARAMS == STD_ON) && (ICU_GET_VERSION_INFO_API == STD_ON))
/**
 * @brief		This function validates the versionInfo parameter
 *
 * @param[in]	versioninfo  Pointer to a buffer where the results for version shall be saved
 *
 *
 * @return		The validity of the function call
 * @retval		E_OK	  The function call is valid
 * @retval		E_NOT_OK The function call is invalid
 *
 * */
LOCAL_INLINE Std_ReturnType Icu_ValidateVersionInfoCall(Std_VersionInfoType *versioninfo)
{
	Std_ReturnType valid = (Std_ReturnType)E_OK;

	if (NULL_PTR == versioninfo)
	{
		/*
		* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value is always the same and the value itself is not needed.
		*/
#if (ICU_DEV_ERROR_DETECT == STD_ON)
		(void)Det_ReportError((uint16)ICU_MODULE_ID, 0U, ICU_GETVERSIONINFO_ID, ICU_E_PARAM_VINFO);
#endif
		valid = (Std_ReturnType)E_NOT_OK;
	}
	return valid;
}
#endif /* (ICU_VALIDATE_PARAMS == STD_ON) && (ICU_GET_VERSION_INFO_API == STD_ON */

#if (ICU_ENABLE_WAKEUP_API == STD_ON) || (ICU_TIMESTAMP_API == STD_ON) || \
	(ICU_EDGE_COUNT_API == STD_ON) || (ICU_EDGE_DETECT_API == STD_ON) || \
	(ICU_SIGNAL_MEASUREMENT_API == STD_ON)
#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
/**
 * @brief		This function validates mode when Enable feature
 *
 * @param[in]	u8ApiId - the id of function
 *
 *
 * @return		The validity of the channel type
 * @retval		E_OK	  The function call is valid
 * @retval		E_NOT_OK The function call is invalid
 * @implements	Icu_ValidateModeForSetUpFeature_Activity
 *
 **/
LOCAL_INLINE Std_ReturnType Icu_ValidateModeForSetUpFeature(uint8 u8ApiId)
{
	Std_ReturnType valid = (Std_ReturnType)E_NOT_OK;

	if (ICU_MODE_SLEEP == Icu_CurrentMode)
	{
		/*
		* @violates @ref Icu_c_REF_10 Ignore value is ignored as return value is always the same and the value itself is not needed.
		*/
#if (ICU_DEV_ERROR_DETECT == STD_ON)
		(void)Det_ReportError((uint16)ICU_MODULE_ID, 0U, u8ApiId, ICU_E_FORBIDEN_MODE);
#endif
	}
	else
	{
		valid = (Std_ReturnType)E_OK;
	}
	return valid;
}
#endif /* ICU_VALIDATE_GLOBAL_CALL == STD_ON */
#endif

/**
 * @brief		This function calls the notification, if available for specific channels
 *
 * @param[in]	Channel			 Numeric identifier of the ICU channel
 *
 * @return		void
 * @pre		   Icu_Init must be called before.
 *
 *
 * */
LOCAL_INLINE void Icu_CallNotification(Icu_ChannelType Channel)
{
	if ((ICU_CHANNEL_STATE_NOTIFICATION == Icu_GetBitChState(Channel, ICU_CHANNEL_STATE_NOTIFICATION)) && (NULL_PTR != (*(Icu_pCfgPtr->Icu_ChannelConfigPtr))[Channel].Icu_Channel_Notification))
	{
		(*(Icu_pCfgPtr->Icu_ChannelConfigPtr))[Channel].Icu_Channel_Notification();
	}
}

/*==================================================================================================
 *										  GLOBAL FUNCTIONS
==================================================================================================*/

/**
 * @brief		   This function initializes the driver.
 * @details		   This service is a non reentrant function used for driver initialization.
 *		  The  Initialization function	shall initialize  all relevant	registers of  the configured
 *		  hardware with the  values of the	structure referenced by  the parameter ConfigPtr.
 *		  If  the  hardware  allows  for   only  one  usage   of  the  register,   the	driver
 *		  module implementing that functionality is responsible for initializing the register.
 *		  The initialization function of this module shall always have a pointer as a parameter,
 *		  even though for Variant PC no configuration set shall be given.
 *		  Instead a NULL pointer shall be passed to the initialization function.
 *		  The Icu  module environment  shall not  call Icu_Init  during a  running operation (e. g.
 *		  timestamp measurement or edge counting).
 *
 * @param[in]		  ConfigPtr		   Pointer to a selected configuration structure.
 *
 * @return			   void
 * @implements		   Icu_Init_Activity
 *
 * @api
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_Init(const Icu_ConfigType *ConfigPtr)
{
	Icu_ChannelType numChl;

#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON) || (ICU_VALIDATE_PARAMS == STD_ON)
	Std_ReturnType valid;
#endif

#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
	valid = Icu_ValidateGlobalCall(ICU_INIT_ID);
	if ((Std_ReturnType)E_OK == valid)
	{
#endif /* (ICU_VALIDATE_GLOBAL_CALL == STD_ON */

#if (ICU_VALIDATE_PARAMS == STD_ON)
		valid = Icu_ValidatePtrInit(ConfigPtr);
		if ((Std_ReturnType)E_OK == valid)
		{
#endif /* (ICU_VALIDATE_PARAMS == STD_ON) */

#ifdef ICU_PRECOMPILE_SUPPORT
			Icu_pCfgPtr = &IcuConfigSet;
			(void)ConfigPtr;
#else
			Icu_pCfgPtr = (Icu_ConfigType *)ConfigPtr; /*PRQA S 0311 */
#endif /* ICU_PRECOMPILE_SUPPORT */

			Icu_Ipw_Init(&(Icu_pCfgPtr->IpConfig));

			for (numChl = 0U; numChl < Icu_pCfgPtr->nNumChannels; numChl++)
			{
				/* Clear channel internal state */
				Icu_aChannelState[numChl] =  0x00U;
			}

			Icu_CurrentMode = ICU_MODE_NORMAL;
#if (ICU_VALIDATE_PARAMS == STD_ON)
		}
#endif

#if (STD_ON == ICU_VALIDATE_GLOBAL_CALL)
	}
	Icu_EndValidateGlobalCall(valid, ICU_INIT_ID);
#endif
}

#if (ICU_DE_INIT_API == STD_ON)
/**
* @brief   This function de-initializes the ICU module.
* @details This service is a Non reentrant function used for ICU De-Initialization
*		 After the call of this service, the state of the peripherals used by configuration shall be
*		 the  same as  after power	on reset.  Values of  registers which  are not	writable  are
*		 excluded.
*		 This service shall disable all used interrupts and notifications.
*		 The Icu module environment shall not  call Icu_DeInit during a running  operation	(e. g.
*		 timestamp measurement or edge counting)
*
* @return void
*
* @api
*
* @pre Icu_Init must be called before.
* @implements Icu_DeInit_Activity
* @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
* */
void Icu_DeInit(void)
{
	Icu_ChannelType numChl;

#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
	Std_ReturnType valid = Icu_ValidateGlobalCall(ICU_DEINIT_ID);

	if ((Std_ReturnType)E_OK == valid)
	{
#endif /* ICU_VALIDATE_GLOBAL_CALL == STD_ON*/

		Icu_Ipw_DeInit(&Icu_pCfgPtr->IpConfig);

		for (numChl = 0U; numChl < Icu_pCfgPtr->nNumChannels; numChl++)
		{
			/* Clear channel internal state */
			Icu_aChannelState[numChl] =  0x00U;
		}

		Icu_pCfgPtr = NULL_PTR;
		Icu_CurrentMode = ICU_MODE_NORMAL;
#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
	}
	Icu_EndValidateGlobalCall(valid, ICU_DEINIT_ID);
#endif /* ICU_VALIDATE_GLOBAL_CALL == STD_ON*/
}
#endif /* ICU_DE_INIT_API */


#if (ICU_SET_MODE_API == STD_ON)
/**
 * @brief			This function sets the ICU mode.
 * @details		This service is a non reentrant function used for ICU mode	selection.
 *		 This service shall  set the  operation mode  to the given mode parameter.
 *		 This service  can be  called during  running operations.  If so,  an ongoing operation that
 *		 generates interrupts on a wakeup capable  channel like e.g. time stamping or  edge counting
 *		 might lead to the	ICU module not being  able to properly enter sleep	mode. This is then a
 *		 system or ECU configuration issue not a problem of this specification.
 *
 * @param[in]	Mode		Specifies the operation mode
 * @return		   void
 *
 * @pre			Icu_Init must be called before.
 * @implements	   Icu_SetMode_Activity
 *
 * @api
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_SetMode(Icu_ModeType Mode)
{
#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON) || (ICU_VALIDATE_PARAMS == STD_ON)
	Std_ReturnType valid;

#endif

#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
	valid = Icu_ValidateGlobalCall(ICU_SETMODE_ID);
	if ((Std_ReturnType)E_OK == valid)
	{
		valid = Icu_ValidateCallSetMode(Mode);
		if ((Std_ReturnType)E_OK == valid)
		{
#endif /* ICU_VALIDATE_GLOBAL_CALL == STD_ON */

#if (ICU_VALIDATE_PARAMS == STD_ON)
			valid = Icu_ValidateMode(Mode);
			if ((Std_ReturnType)E_OK == valid)
			{
#endif /* ICU_VALIDATE_PARAMS == STD_ON */

				if (Icu_CurrentMode != Mode)
				{
					Icu_ChannelType numChl;

					for (numChl = 0U; numChl < Icu_pCfgPtr->nNumChannels; numChl++)
					{
						boolean bActive;

						if (ICU_MODE_SLEEP == Mode)
						{
							bActive = (boolean)((Icu_GetBitChState(numChl,ICU_CHANNEL_STATE_WKUP) == ICU_CHANNEL_STATE_WKUP)? TRUE : FALSE);

							if ((boolean)FALSE == bActive)
							{
								Icu_Ipw_SetSleepMode(numChl, &Icu_pCfgPtr->IpConfig);
							}
						}
						else
						{
							bActive = (boolean) ((Icu_GetBitChState(numChl,ICU_CHANNEL_STATE_RUNNING) == ICU_CHANNEL_STATE_RUNNING) ? TRUE : FALSE);
							if ((boolean)TRUE == bActive)
							{
								Icu_Ipw_SetNormalMode(numChl, &Icu_pCfgPtr->IpConfig);
							}
						}
					}
					Icu_CurrentMode = Mode;
				}
#if (ICU_VALIDATE_PARAMS == STD_ON)
			}
#endif /* (ICU_VALIDATE_PARAMS == STD_ON) */

#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
		}
	}
	Icu_EndValidateGlobalCall(valid, ICU_SETMODE_ID);
#endif /* (ICU_VALIDATE_GLOBAL_CALL == STD_ON)*/
}
#endif /* ICU_SET_MODE_API */

#if (ICU_DISABLE_WAKEUP_API == STD_ON)
/**
 * @brief	This function disables the wakeup capability of a single ICU channel.
 * @details This service is reentrant function and shall disable  the wakeup capability of
 *			a single ICU channel.This  service is only feasible for ICU channels configured
 *			statically as wakeup capable true.
 *			The  function  Icu_DisableWakeup shall	be	pre compile  time  configurable On,Off by
 *			the configuration parameter IcuDisableWakeupApi.
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 *
 * @return void
 *
 * @api
 *
 * @pre Icu_Init must be called before.
 * @implements Icu_DisableWakeup_Activity
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_DisableWakeup(Icu_ChannelType Channel)
{
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel,
			((uint8)ICU_MODE_EDGE_COUNTER | (uint8)ICU_MODE_SIGNAL_EDGE_DETECT |
			 (uint8)ICU_MODE_SIGNAL_MEASUREMENT | (uint8)ICU_MODE_TIMESTAMP), ICU_DISABLEWAKEUP_ID);

	if ((Std_ReturnType)E_OK == valid)
	{
#endif /* (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON) */

#if (ICU_VALIDATE_PARAMS == STD_ON)
		if ((Std_ReturnType)E_OK == Icu_ValidateWakeupChannel(Channel, ICU_DISABLEWAKEUP_ID))
		{
#endif /* (ICU_VALIDATE_PARAMS == STD_ON) */

			Icu_ClearBitChState(Channel, ICU_CHANNEL_STATE_WKUP);
#if (ICU_VALIDATE_PARAMS == STD_ON)
		}
#endif /*(ICU_VALIDATE_PARAMS == STD_ON)*/

#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	}
	Icu_EndValidateCallAndChannel(valid);
#endif /* (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON) */
}
#endif /* ICU_DISABLE_WAKEUP_API */

#if (ICU_ENABLE_WAKEUP_API == STD_ON)
/**
 * @brief	This function (re-)enables the wakeup capability of the given ICU channel.
 * @details The function is reentrant and re-enable the wake-up capability of a single ICU channel.
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 *
 * @return void
 *
 * @api
 *
 * @pre Icu_Init must be called before. The channel must be configured as wakeup capable.
 * @implements Icu_EnableWakeup_Activity
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_EnableWakeup(Icu_ChannelType Channel)
{
#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
	if((Std_ReturnType)E_OK == Icu_ValidateModeForSetUpFeature(ICU_ENABLEWAKEUP_ID))
	{
#endif

#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel,
			(uint8)ICU_MODE_EDGE_COUNTER | (uint8)ICU_MODE_SIGNAL_EDGE_DETECT |
			(uint8)ICU_MODE_SIGNAL_MEASUREMENT | (uint8)ICU_MODE_TIMESTAMP, ICU_ENABLEWAKEUP_ID);

	if((Std_ReturnType)E_OK == valid)
	{
#endif

#if (ICU_VALIDATE_PARAMS == STD_ON)
		if((Std_ReturnType)E_OK == Icu_ValidateWakeupChannel(Channel, ICU_ENABLEWAKEUP_ID))
		{
#endif
			Icu_SetBitChState(Channel, ICU_CHANNEL_STATE_WKUP);
#if (ICU_VALIDATE_PARAMS == STD_ON)
		}
#endif

#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	}
	Icu_EndValidateCallAndChannel(valid);
#endif

#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
	}
#endif
}
#endif /* ICU_ENABLE_WAKEUP_API */


#if ((ICU_WAKEUP_FUNCTIONALITY_API == STD_ON) && (ICU_REPORT_WAKEUP_SOURCE == STD_ON) && \
	(ICU_ENABLE_WAKEUP_API == STD_ON))
/**
 * @brief  Checks if a wakeup capable ICU channel is the source for a wakeup event.
 * @details The function calls the ECU state manager service EcuM_SetWakeupEvent
 * in case of a valid ICU channel wakeup event.
 *
 * @param[in]	  WakeupSource			Information on wakeup source to be checked.
 *
 * @return void
 *
 * @api
 *
 * @pre Icu_Init must be called before. The channel must be configured as wakeup capable.
 *
 * @implements Icu_CheckWakeup_Activity
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_CheckWakeup(EcuM_WakeupSourceType WakeupSource)
{
#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
	Std_ReturnType valid = Icu_ValidateGlobalCall(ICU_CHECKWAKEUP_ID);

	if ((Std_ReturnType)E_OK == valid)
	{
#endif /* ICU_VALIDATE_GLOBAL_CALL == STD_ON*/
		Icu_ChannelType numChl;
		Icu_ChannelConfigType  *pTempPtr;

		for (numChl = 0U; numChl < Icu_pCfgPtr->nNumChannels; numChl++)
		{
			pTempPtr = &(*(Icu_pCfgPtr->Icu_ChannelConfigPtr))[numChl];
			if (((ICU_CHANNEL_IS_WAKEUP_SOURCE | ICU_CHANNEL_STATE_WKUP) ==
					Icu_GetBitChState(numChl, ICU_CHANNEL_IS_WAKEUP_SOURCE | ICU_CHANNEL_STATE_WKUP)) &&
					(WakeupSource == (EcuM_WakeupSourceType)pTempPtr->Icu_Channel_WakeupValue))
			{
				EcuM_SetWakeupEvent(WakeupSource);
				Icu_ClearBitChState(numChl, ICU_CHANNEL_IS_WAKEUP_SOURCE);
				break;
			}
		}
#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
	}
	Icu_EndValidateGlobalCall(valid, ICU_CHECKWAKEUP_ID);
#endif /* ICU_VALIDATE_GLOBAL_CALL == STD_ON*/
}
#endif /* ICU_WAKEUP_FUNCTIONALITY_API && ICU_REPORT_WAKEUP_SOURCE	&&	ICU_ENABLE_WAKEUP_API */


/**
 * @brief	This function sets the activation-edge for the given channel.
 * @details This service  is reentrant and shall set  the  activation-edge according to Activation
 *			parameter for the given channel.
 *			This service shall support channels which are configured
 *			for  the following Icu_MeasurementMode:
 *			- ICU_MODE_SIGNAL_EDGE_DETECT
 *			- ICU_MODE_TIMESTAMP
 *			- ICU_MODE_EDGE_COUNTER
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 * @param[in]	  Activation	   Type of activation.
 *
 * @return void
 *
 * @api
 *
 * @pre Icu_Init must be called before. The channel must be properly configured
 *		(ICU_MODE_SIGNAL_EDGE_DETECT, ICU_MODE_TIMESTAMP, ICU_MODE_EDGE_COUNTER).
 *
 * @implements Icu_SetActivationCondition_Activity
 *
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_SetActivationCondition(Icu_ChannelType Channel, Icu_ActivationType Activation)
{
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel, (uint8)ICU_MODE_EDGE_COUNTER |
			(uint8)ICU_MODE_SIGNAL_EDGE_DETECT | (uint8)ICU_MODE_TIMESTAMP, ICU_SETACTIVATIONCONDITION_ID);

	if ((Std_ReturnType)E_OK == valid)
	{
#endif

#if (ICU_VALIDATE_PARAMS == STD_ON)
		if ((Std_ReturnType)E_OK == Icu_ValidateActivation(Activation))
		{
#endif
			/* Clear IDLE status */
			Icu_ClearBitChState(Channel, ICU_CHANNEL_STATE_IDLE);

			Icu_Ipw_SetActivationCondition(Channel, Activation,
										   (*(Icu_pCfgPtr->Icu_ChannelConfigPtr))[Channel].Icu_Channel_Mode,
										   &Icu_pCfgPtr->IpConfig);
#if (ICU_VALIDATE_PARAMS == STD_ON)
		}
#endif
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	}
	Icu_EndValidateCallAndChannel(valid);
#endif
}


/**
 * @brief	This function disables the notification of a channel.
 *
 * @details This function is reentrant and disables the notification of a channel.
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 *
 * @return void
 *
 * @api
 *
 * @pre Icu_Init must be called before.
 *
 * @implements Icu_DisableNotification_Activity
 *
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_DisableNotification(Icu_ChannelType Channel)
{
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel,
			(uint8)ICU_MODE_SIGNAL_EDGE_DETECT | (uint8)ICU_MODE_TIMESTAMP, ICU_DISABLENOTIFICATION_ID);

	if ((Std_ReturnType)E_OK == valid)
	{
#endif
		/* Clear notification enable status */
		Icu_ClearBitChState(Channel, ICU_CHANNEL_STATE_NOTIFICATION);

#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	}
	Icu_EndValidateGlobalCall(valid, ICU_DISABLENOTIFICATION_ID);
#endif
}


/**
 * @brief	This function enables the notification on the given channel.
 * @details This function is reentrant and enables the notification on the given channel. The
 *			notification  will be reported only when the channel measurement property is enabled or
 *			started
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 *
 * @return void
 *
 * @api
 *
 * @pre Icu_Init must be called before.
 *
 * @implements Icu_EnableNotification_Activity
 *
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_EnableNotification(Icu_ChannelType Channel)
{
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel,
			(uint8)ICU_MODE_SIGNAL_EDGE_DETECT |(uint8)ICU_MODE_TIMESTAMP, ICU_ENABLENOTIFICATION_ID);

	if ((Std_ReturnType)E_OK == valid)
	{
#endif
		/* Set notification enable status */
		Icu_SetBitChState(Channel, ICU_CHANNEL_STATE_NOTIFICATION);

#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	}
	Icu_EndValidateGlobalCall(valid, ICU_ENABLENOTIFICATION_ID);
#endif
}


#if (ICU_GET_INPUT_STATE_API == STD_ON)
/**
 * @brief	This function returns the status of the ICU input.
 * @details This service is reentrant shall return the status of  the ICU input.
 *			Only channels which are configured for the following Icu_MeasurementMode shall be
 *			supported:
 *			- ICU_MODE_SIGNAL_EDGE_DETECT,
 *			- ICU_MODE_SIGNAL_MEASUREMENT.
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 *
 * @return Icu_InputStateType
 * @retval	ICU_ACTIVE	   An activation edge has been detected
 * @retval	ICU_IDLE	   No activation edge has been detected since the last call of
 * Icu_GetInputState() or Icu_Init().
 *
 * @api
 *
 * @pre Icu_Init must be called before.
 *
 * @implements Icu_GetInputState_Activity
 *
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
Icu_InputStateType Icu_GetInputState(Icu_ChannelType Channel)
{
	Icu_InputStateType tempState = ICU_IDLE;
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel,
						(uint8)ICU_MODE_SIGNAL_EDGE_DETECT | (uint8)ICU_MODE_SIGNAL_MEASUREMENT, ICU_GETINPUTSTATE_ID);

	if ((Std_ReturnType)E_OK == valid)
	{
#endif
		if (ICU_CHANNEL_STATE_IDLE == Icu_GetBitChState(Channel, ICU_CHANNEL_STATE_IDLE))
		{
			tempState = ICU_ACTIVE;

			/* Clear IDLE status */
			Icu_ClearBitChState(Channel, ICU_CHANNEL_STATE_IDLE);
		}
		else if (ICU_MODE_SIGNAL_EDGE_DETECT == (*(Icu_pCfgPtr->Icu_ChannelConfigPtr))[Channel].Icu_Channel_Mode)
		{
			tempState = Icu_Ipw_GetInputState(Channel, &Icu_pCfgPtr->IpConfig);
		}
		else
		{
			/* does nothing*/
		}

#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	}
	Icu_EndValidateGlobalCall(valid, ICU_GETINPUTSTATE_ID);
#endif
	return (tempState);
}
#endif /* ICU_GET_INPUT_STATE_API */


#if (ICU_TIMESTAMP_API == STD_ON)
/**
 * @brief	This function starts the capturing of timer values on the edges, used for uss.
 * @details This function is reentrant and starts the capturing of timer values on the edges
 *			activated by the service Icu_SetActivationCondition() to an external buffer.
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 * @param[out]	   BufferPtr		Pointer to the buffer-array where the timestamp values shall be
 *								   placed.
 * @param[in]	  BufferSize	   Size of the external buffer (number of entries)
 * @param[in]	  NotifyInterval   Notification interval (number of events).
 *
 * @return void
 *
 * @api
 *
 * @pre Icu_Init must be called before.
 *
 * @implements Icu_StartTimestamp_Activity
 *
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_StartTimestamp(Icu_ChannelType Channel, Icu_ValueType *BufferPtr, uint16 BufferSize, uint16 NotifyInterval)
{
#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
	if((Std_ReturnType)E_OK == Icu_ValidateModeForSetUpFeature(ICU_STARTTIMESTAMP_ID))
	{
#endif

#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
		Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel, (uint8)ICU_MODE_TIMESTAMP, ICU_STARTTIMESTAMP_ID);

		if ((Std_ReturnType)E_OK == valid)
		{
#endif
#if (ICU_VALIDATE_PARAMS == STD_ON)
			if ((Std_ReturnType)E_OK == Icu_ValidateTimestamp(Channel, BufferPtr, BufferSize, NotifyInterval))
			{
#endif
				SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_02();
				{
					/* Time stamp is running */
					Icu_SetBitChState(Channel, ICU_CHANNEL_STATE_RUNNING);
				}
				SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_02();

				/*Clear the previous overflow status flag (if was the case) */
				Icu_ClearBitChState(Channel, ICU_CHANNEL_STATE_OVERFLOW);

				Icu_Ipw_StartTimestamp(Channel, &Icu_pCfgPtr->IpConfig, BufferPtr, BufferSize);
#if (ICU_VALIDATE_PARAMS == STD_ON)
			}
#endif
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
		}
	Icu_EndValidateGlobalCall(valid, ICU_STARTTIMESTAMP_ID);
#endif
#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
	}
#endif
}
#endif /* ICU_TIMESTAMP_API == STD_ON*/

#if (ICU_TIMESTAMP_API == STD_ON)
/**
 * @brief	This function stops the timestamp measurement of the given channel.
 * @details This function is reentrant and stops the timestamp measurement of the given channel.
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 *
 * @return void
 *
 * @api
 *
 * @pre Icu_Init must be called before.
 *
 * @implements Icu_StopTimestamp_Activity
 *
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_StopTimestamp(Icu_ChannelType Channel)
{
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel,(uint8)ICU_MODE_TIMESTAMP, ICU_STOPTIMESTAMP_ID);

	if ((Std_ReturnType)E_OK == valid)
	{
		if ((Std_ReturnType)E_OK == Icu_ValidateChannelStartState(Channel))
		{
#endif
			Icu_Ipw_StopTimestamp(Channel, &Icu_pCfgPtr->IpConfig);
			Icu_ClearBitChState(Channel, ICU_CHANNEL_STATE_RUNNING);

#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
		}
	}
	Icu_EndValidateCallAndChannel(valid);
#endif
}
#endif /* ICU_TIMESTAMP_API == STD_ON*/

#if (ICU_TIMESTAMP_API == STD_ON)
/**
 * @brief	This function reads the timestamp index of the given channel.
 * @details This function reentrant and reads the timestamp index of the given channel,
 *			which is next to be written.
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 *
 * @return Icu_IndexType - Timestamp index of the given channel
 *
 * @api
 *
 * @pre Icu_Init must be called before. Icu_StartTimestamp must be called before.
 *
 * @implements Icu_GetTimestampIndex_Activity
 *
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
Icu_IndexType Icu_GetTimestampIndex(Icu_ChannelType Channel)
{
	Icu_IndexType timestampIndex = 0U;

#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel, (uint8)ICU_MODE_TIMESTAMP, ICU_GETTIMESTAMPINDEX_ID);

	if ((Std_ReturnType)E_OK == valid)
	{

#endif

#if (ICU_VALIDATE_PARAMS == STD_ON)
#if (ICU_OVERFLOW_NOTIFICATION_API == STD_OFF)
		if ((boolean)FALSE == Icu_GetOverflow(Channel, ICU_GETTIMESTAMPINDEX_ID, ICU_E_TIMESTAMP_OVERFLOW))
		{
			timestampIndex = 0U;
		}
#endif
#endif
#if ( ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	}
	Icu_EndValidateCallAndChannel(valid);
#endif
	return timestampIndex;
}
#endif /* ICU_TIMESTAMP_API */


#if (ICU_EDGE_COUNT_API == STD_ON)
/**
 * @brief	This function resets the value of the counted edges to zero.
 * @details This function is reentrant and resets the value of the counted edges to zero.
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel.
 *
 * @return void
 *
 * @api
 *
 * @pre Icu_Init must be called before.
 *
 * @implements Icu_ResetEdgeCount_Activity
 *
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_ResetEdgeCount(Icu_ChannelType Channel)
{
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel, (uint8)ICU_MODE_EDGE_COUNTER, ICU_RESETEDGECOUNT_ID);

	if ((Std_ReturnType)E_OK == valid)
	{
#endif
		/* Clear overflow flag */
		Icu_ClearBitChState(Channel, ICU_CHANNEL_STATE_OVERFLOW);
		Icu_Ipw_ResetEdgeCount(Channel, &Icu_pCfgPtr->IpConfig);

#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	Icu_EndValidateCallAndChannel(valid);
	}
#endif
}
#endif /* ICU_EDGE_COUNT_API == STD_ON */

#if (ICU_EDGE_COUNT_API == STD_ON)
/**
 * @brief	This function enables the counting of edges of the given channel.
 * @details This service is reentrant and shall enable the counting of	edges of the given channel.
 *			Note: This	service doesnot do the real counting itself. This is done by the hardware
 *			(capture unit). Only the configured edges shall be counted (rising edge, falling edge or
 *			 both edges).
 *
 *			Configuration  of  the	edge  is  done	in	Icu_Init  or  Icu_SetActivationCondition.The
 *			configured edge can be	changed during runtime using  Icu_SetActivationCondition.
 *			Interrupts are not required for edge counting.If interrupts are enabled, the interrupt
 *			service routine
 *			will set the overflow flag if more than 0xFFFFFF edges are measured.
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 *
 * @return void
 *
 * @api
 *
 * @pre Icu_Init must be called before. The given channel must be configured in Measurement Mode
 *		Edge Counter.
 * @implements Icu_EnableEdgeCount_Activity
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_EnableEdgeCount(Icu_ChannelType Channel)
{
#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
	if((Std_ReturnType)E_OK == Icu_ValidateModeForSetUpFeature(ICU_ENABLEEDGECOUNT_ID))
	{
#endif
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
		Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel,(uint8)ICU_MODE_EDGE_COUNTER, ICU_ENABLEEDGECOUNT_ID);

		if ((Std_ReturnType)E_OK == valid)
		{
#endif
			/*Clear the previous overflow status flag (if was the case) */
			Icu_ClearBitChState(Channel, ICU_CHANNEL_STATE_OVERFLOW);
			/* Clear overflow flag */
			Icu_SetBitChState(Channel, ICU_CHANNEL_STATE_RUNNING);
			Icu_Ipw_EnableEdgeCount(Channel, &Icu_pCfgPtr->IpConfig);
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
		}
	Icu_EndValidateCallAndChannel(valid);
#endif
#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
	}
#endif
}
#endif /* ICU_EDGE_COUNT_API */

#if (ICU_EDGE_COUNT_API == STD_ON)
/**
 * @brief	This function disables the counting of edges of the given channel.
 * @details This function is reentrant and disables the counting of edges of the given channel.
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 *
 * @return void
 *
 * @api
 *
 * @pre Icu_Init must be called before.The given channel must be configured in Measurement
 *		Mode Edge Counter.
 *
 * @implements Icu_DisableEdgeCount_Activity
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_DisableEdgeCount(Icu_ChannelType Channel)
{
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel,(uint8)ICU_MODE_EDGE_COUNTER, ICU_DISABLEEDGECOUNT_ID);

	if ((Std_ReturnType)E_OK == valid)
	{
#endif
		Icu_Ipw_DisableEdgeCount(Channel, &Icu_pCfgPtr->IpConfig);
		Icu_ClearBitChState(Channel, ICU_CHANNEL_STATE_RUNNING);
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	}
	Icu_EndValidateCallAndChannel(valid);
#endif
}
#endif /* ICU_EDGE_COUNT_API */


#if (ICU_EDGE_COUNT_API == STD_ON)
/**
 * @brief	This function reads the number of counted edges.
 * @details This function is reentrant reads the number of counted edges after the last call
 *			of Icu_ResetEdgeCount().
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 *
 * @return Icu_EdgeNumberType - Number of the counted edges.
 *
 * @api
 *
 * @pre Icu_Init must be called before. The given channel must be configured in Measurement
 *		Mode Edge Counter.
 *
 * @implements Icu_GetEdgeNumbers_Activity
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
Icu_EdgeNumberType Icu_GetEdgeNumbers(Icu_ChannelType Channel)
{
	Icu_EdgeNumberType edgeNumbers = 0U;
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel,(uint8)ICU_MODE_EDGE_COUNTER, ICU_GETEDGENUMBERS_ID);

	if ((Std_ReturnType)E_OK == valid)
	{
#endif

#if (ICU_VALIDATE_PARAMS == STD_ON)
#if (ICU_OVERFLOW_NOTIFICATION_API == STD_OFF)
		if ((boolean)FALSE == Icu_GetOverflow(Channel, ICU_GETEDGENUMBERS_ID, ICU_E_EDGECOUNTING_OVERFLOW))
		{
#endif
#endif
			edgeNumbers = Icu_Ipw_GetEdgeNumbers(Channel, &Icu_pCfgPtr->IpConfig);
#if (ICU_VALIDATE_PARAMS == STD_ON)
#if (ICU_OVERFLOW_NOTIFICATION_API == STD_OFF)
		}
#endif
#endif
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	}
	Icu_EndValidateCallAndChannel(valid);
#endif
	return edgeNumbers;
}
#endif /* ICU_EDGE_COUNT_API */

#if (ICU_EDGE_DETECT_API == STD_ON)
/**
 * @brief	This function enables or re-enables the detection of edges of the given channel.
 * @details This function is reentrant enables or re-enables the detection of edges of the given
 *			channel.
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 *
 * @return void
 *
 * @api
 *
 * @pre Icu_Init must be called before. The channel must be configured in Measurement Mode Edge
 *		Counter
 *
 * @implements Icu_EnableEdgeDetection_Activity
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_EnableEdgeDetection(Icu_ChannelType Channel)
{
#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
	if((Std_ReturnType)E_OK == Icu_ValidateModeForSetUpFeature(ICU_ENABLEEDGEDETECTION_ID))
	{
#endif
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
		Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel,(uint8)ICU_MODE_SIGNAL_EDGE_DETECT, ICU_ENABLEEDGEDETECTION_ID);

		if ((Std_ReturnType)E_OK == valid)
		{
#endif
			Icu_SetBitChState(Channel, ICU_CHANNEL_STATE_RUNNING);
			Icu_Ipw_EnableEdgeDetection(Channel, &Icu_pCfgPtr->IpConfig);
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
		}
		Icu_EndValidateCallAndChannel(valid);
#endif
#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
	}
#endif
}
#endif /* ICU_EDGE_DETECT_API */


#if (ICU_EDGE_DETECT_API == STD_ON)
/**
 * @brief	This function disables the detection of edges of the given channel.
 * @details This function is reentrant and disables the detection of edges of the given channel.
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 *
 * @return void
 *
 * @api
 *
 * @pre Icu_Init must be called before. The channel must be configured in Measurement Mode Edge
 *		Detection.
 *
 * @implements Icu_DisableEdgeDetection_Activity
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_DisableEdgeDetection(Icu_ChannelType Channel)
{
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel,(uint8)ICU_MODE_SIGNAL_EDGE_DETECT, ICU_DISABLEEDGEDETECTION_ID);

	if ((Std_ReturnType)E_OK == valid)
	{
#endif
		Icu_Ipw_DisableEdgeDetection(Channel, &Icu_pCfgPtr->IpConfig);
		Icu_ClearBitChState(Channel, ICU_CHANNEL_STATE_RUNNING);
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	}
	Icu_EndValidateCallAndChannel(valid);
#endif
}
#endif /* ICU_EDGE_DETECT_API */


#if (ICU_SIGNAL_MEASUREMENT_API == STD_ON)
/**
 * @brief	This function starts the measurement of signals, used for uss.
 * @details This service is reentrant and starts the measurement of signals beginning with the
 *			configured default start edge which occurs first after the call of this service.
 *			This service shall only be available in Measurement Mode ICU_MODE_SIGNAL_MEASUREMENT.
 *			This service shall reset the state for the given channel to ICU_IDLE.
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 *
 * @return void
 *
 * @api
 *
 * @pre Icu_Init must be called before. The channel must be configured in Measurement Mode Signal
 *		Measurement.
 *
 * @implements Icu_StartSignalMeasurement_Activity
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_StartSignalMeasurement(Icu_ChannelType Channel)
{
#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
	if((Std_ReturnType)E_OK == Icu_ValidateModeForSetUpFeature(ICU_STARTSIGNALMEASUREMENT_ID))
	{
#endif
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
		Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel,(uint8)ICU_MODE_SIGNAL_MEASUREMENT, ICU_STARTSIGNALMEASUREMENT_ID);

		if ((Std_ReturnType)E_OK == valid)
		{
#endif
			Icu_ChannelConfigType  *Icu_pTempPtr = &(*(Icu_pCfgPtr->Icu_ChannelConfigPtr))[Channel];
			Icu_ActivationType Activation = (Icu_ActivationType)((Icu_pTempPtr->Icu_ParamValue) >> ICU_EDGE_PARAM_SHIFT);
			SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_08();
			{
				Icu_SetBitChState(Channel, ICU_CHANNEL_STATE_RUNNING);
				/*Clear the previous overflow status flag (if was the case) */
				Icu_ClearBitChState(Channel, ICU_CHANNEL_STATE_OVERFLOW);

#if ((ICU_GET_TIME_ELAPSED_API == STD_ON) || (ICU_GET_DUTY_CYCLE_VALUES_API == STD_ON))
				Icu_aActivePulseWidth[Channel] = 0U;
				Icu_aPeriod[Channel] = 0U;
#endif	/* ICU_GET_TIME_ELAPSED_API || ICU_GET_DUTY_CYCLE_VALUES_API */
			}
			SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_08();
			Icu_Ipw_StartSignalMeasurement(Channel,
										   &Icu_pCfgPtr->IpConfig,
										   (Icu_ActivationType)Activation,
										   (Icu_SignalMeasurementPropertyType)Icu_pTempPtr->Icu_Channel_Property);
			Icu_ClearBitChState(Channel, ICU_CHANNEL_STATE_IDLE);
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
		}
	Icu_EndValidateCallAndChannel(valid);
#endif
#if (ICU_VALIDATE_GLOBAL_CALL == STD_ON)
	}
#endif
}
#endif /*ICU_SIGNAL_MEASUREMENT_API == STD_ON*/

#if (ICU_SIGNAL_MEASUREMENT_API == STD_ON)
/**
 * @brief	This function stops the measurement of signals of the given channel.
 * @details This function is reentrant and stops the measurement of signals of the given channel.
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 *
 * @return void
 *
 * @api
 *
 * @pre Icu_Init must be called before. The channel must be configured in Measurement Mode Signal
 *		 Measurement.
 *
 * @implements Icu_StopSignalMeasurement_Activity
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_StopSignalMeasurement(Icu_ChannelType Channel)
{
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel, (uint8)ICU_MODE_SIGNAL_MEASUREMENT, ICU_STOPSIGNALMEASUREMENT_ID);

	if ((Std_ReturnType)E_OK == valid)
	{
#endif
		Icu_Ipw_StopSignalMeasurement(Channel, &Icu_pCfgPtr->IpConfig);
		Icu_ClearBitChState(Channel, ICU_CHANNEL_STATE_RUNNING);

#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	}
	Icu_EndValidateCallAndChannel(valid);
#endif
}
#endif /* ICU_SIGNAL_MEASUREMENT_API */

#if (ICU_GET_TIME_ELAPSED_API== STD_ON)
/**
 * @brief	This function reads the elapsed Signal Low, High or Period Time for the given channel.
 * @details This service is reentrant and reads the elapsed Signal Low Time for the given channel
 *			that is configured	in Measurement Mode Signal Measurement, Signal Low Time.
 *			The elapsed time is measured between a falling edge and the consecutive rising edge of
 *			the channel.
 *			This service reads the elapsed Signal High Time for the given channel that is configured
 *			in Measurement Mode Signal Measurement,Signal High Time.The elapsed time is measured
 *			between a rising edge and the consecutive falling edge of the channel.
 *			This service reads the elapsed Signal Period Time for the given channel that is
 *			configured in Measurement Mode Signal Measurement,	Signal Period Time.The elapsed time
 *			is measured between consecutive  rising (or falling) edges	of the	channel. The  period
 *			start edge is
 *
 *			configurable.
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 *
 * @return Icu_ValueType -	the elapsed Signal Low Time for the given channel that is configured in
 *			Measurement Mode Signal Measurement, Signal Low Time
 *
 * @api
 *
 * @pre Icu_Init must be called before. The channel must be configured in Measurement Mode Signal
 *		Measurement.
 *
 * @implements Icu_GetTimeElapsed_Activity
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
Icu_ValueType Icu_GetTimeElapsed(Icu_ChannelType Channel)
{
	Icu_ValueType timeElapsed = (Icu_ValueType)0U;
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel, (uint8)ICU_MODE_SIGNAL_MEASUREMENT, ICU_GETTIMEELAPSED_ID);

	if ((Std_ReturnType)E_OK == valid)
	{

#endif
#if (ICU_VALIDATE_PARAMS == STD_ON)
#if (ICU_OVERFLOW_NOTIFICATION_API == STD_OFF)
		if ((boolean)FALSE == Icu_GetOverflow(Channel, ICU_GETTIMEELAPSED_ID, ICU_E_MEASUREMENT_OVERFLOW))
		{
#endif
			if ((Std_ReturnType)E_OK == Icu_ValidateSignalMeasurementProperty(Channel,
						(uint16)ICU_LOW_TIME | (uint16)ICU_HIGH_TIME | (uint16)ICU_PERIOD_TIME, ICU_GETTIMEELAPSED_ID))
			{
#endif
				SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_05();
				{
					Icu_ChannelConfigType  *Icu_TempPtr = &(*(Icu_pCfgPtr->Icu_ChannelConfigPtr))[Channel];

					if (ICU_PERIOD_TIME == (Icu_SignalMeasurementPropertyType)(Icu_TempPtr->Icu_Channel_Property))
					{
						timeElapsed = Icu_aPeriod[Channel];
						Icu_aPeriod[Channel] = (Icu_ValueType)0U;
						Icu_ClearBitChState(Channel,ICU_CHANNEL_STATE_IDLE);
					}
					else
					{
						timeElapsed = Icu_aActivePulseWidth[Channel];
						Icu_aActivePulseWidth[Channel] = (Icu_ValueType)0U;
						Icu_ClearBitChState(Channel,ICU_CHANNEL_STATE_IDLE);
					}
				}
				SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_05();

#if (ICU_VALIDATE_PARAMS == STD_ON)
			}
#if (ICU_OVERFLOW_NOTIFICATION_API == STD_OFF)
		}
#endif
#endif
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	}
	Icu_EndValidateCallAndChannel(valid);
#endif
	return timeElapsed;

}
#endif /* ICU_GET_TIME_ELAPSED_API */

#if (ICU_GET_DUTY_CYCLE_VALUES_API== STD_ON)
/**
 * @brief	This function reads the coherent active time and period time for the given ICU Channel.
 * @details The function is reentrant and reads the coherent active time and period time for
 *			the given ICU Channel, if it is configured in Measurement Mode Signal Measurement, Duty
 *			Cycle Values.
 *
 * @param[in]	  Channel		   Numeric identifier of the ICU channel
 * @param[out]	  DutyCycleValues  Pointer to a buffer where the results (high time and period time)
 *								   shall be placed.
 *
 * @return void
 *
 * @api
 *
 * @pre Icu_Init must be called before. The given channel must be configured in Measurement Mode
 *		Signal Measurement, Duty Cycle Values.
 *
 * @ implements Icu_GetDutyCycleValues_Activity
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
void Icu_GetDutyCycleValues(Icu_ChannelType Channel, Icu_DutyCycleType *DutyCycleValues)
{
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	Std_ReturnType valid = Icu_ValidateCallAndChannel(Channel, (uint8)ICU_MODE_SIGNAL_MEASUREMENT, ICU_GETDUTYCYCLEVALUES_ID);

	if ((Std_ReturnType)E_OK == valid)
	{
#endif
#if (ICU_VALIDATE_PARAMS == STD_ON)
#if (ICU_OVERFLOW_NOTIFICATION_API == STD_OFF)
		if ((boolean)FALSE == Icu_GetOverflow(Channel, ICU_GETDUTYCYCLEVALUES_ID, ICU_E_MEASUREMENT_OVERFLOW))
		{
#endif
			if ((Std_ReturnType)E_OK == Icu_ValidateSignalMeasurementProperty(Channel, (uint16)ICU_DUTY_CYCLE , ICU_GETDUTYCYCLEVALUES_ID))
			{

				if ((Std_ReturnType)E_OK == Icu_ValidatePtrDutyCycle(DutyCycleValues))
				{
#endif
					SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_06();
					{
						if ((Icu_ValueType)0U != Icu_aPeriod[Channel])
						{
							DutyCycleValues->ActiveTime = (Icu_ValueType)Icu_aActivePulseWidth[Channel];
							DutyCycleValues->PeriodTime = (Icu_ValueType)Icu_aPeriod[Channel];
							Icu_aActivePulseWidth[Channel] = (Icu_ValueType)0U;
							Icu_aPeriod[Channel] = (Icu_ValueType)0U;
						}
						else
						{
							DutyCycleValues->ActiveTime = (Icu_ValueType)0U;
							DutyCycleValues->PeriodTime = (Icu_ValueType)0U;
						}
					}
					SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_06();

#if (ICU_VALIDATE_PARAMS == STD_ON)
				}
			}
#if (ICU_OVERFLOW_NOTIFICATION_API == STD_OFF)
		}
#endif
#endif
#if (ICU_VALIDATE_CALL_AND_CHANNEL == STD_ON)
	}
	Icu_EndValidateCallAndChannel(valid);
#endif
}
#endif /* ICU_GET_DUTY_CYCLE_VALUES_API */

#if (ICU_GET_VERSION_INFO_API == STD_ON)
/**
 * @brief	This service returns the version information of this module.
 * @details This  service is Non reentrant and returns the version information of this module.
 *			The version information includes:
 *			- Module Id
 *			- Vendor Id
 *			- Vendor specific version numbers
 *			If source code for caller and callee of this function is available this function should
 *			be realized as a macro. The macro should be defined in the modules header file.
 *
 * @param[out]	  versioninfo	   Pointer to location to store version info
 *
 * @return void
 *
 * @api
 *
 * @implements Icu_GetVersionInfo_Activity
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 *
 * */
void Icu_GetVersionInfo(Std_VersionInfoType *versioninfo)
{
#if (ICU_VALIDATE_PARAMS == STD_ON)
	if ((Std_ReturnType)E_OK == Icu_ValidateVersionInfoCall(versioninfo))
	{
#endif
		versioninfo->vendorID = (uint16)ICU_VENDOR_ID;
		versioninfo->moduleID = (uint8)ICU_MODULE_ID;
		versioninfo->sw_major_version = (uint8)ICU_SW_MAJOR_VERSION;
		versioninfo->sw_minor_version = (uint8)ICU_SW_MINOR_VERSION;
		versioninfo->sw_patch_version = (uint8)ICU_SW_PATCH_VERSION;
#if (ICU_VALIDATE_PARAMS == STD_ON)
	}
#endif
}
#endif	/* ICU_GET_VERSION_INFO_API == STD_ON */

/**
 * @brief	   This function reports the wakeup and overflow events, if available.
 *
 * @param[in]  Channel			Numeric identifier of the ICU channel
 * @param[in]  bOverflow		Parameter that indicates the source of report is an overflow
 *
 * @return	   void
 * @implements Icu_ReportWakeupAndOverflow_Activity
 * @pre		   Icu_Init must be called before.
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
//void Icu_ReportWakeupAndOverflow(Icu_ChannelType hwChannel, boolean bOverflow)
void Icu_ReportWakeupAndOverflow(Icu_ChannelType Channel, boolean bOverflow)
{
	//Icu_ChannelType Channel = (*(Icu_pCfgPtr->Icu_HwMap))[hwChannel];
#if (ICU_REPORT_WAKEUP_SOURCE == STD_ON)
	boolean bChWakeupCapable;
	boolean bCrtModeSleep;

	bChWakeupCapable = (ICU_CHANNEL_STATE_WKUP == Icu_GetBitChState (Channel, ICU_CHANNEL_STATE_WKUP)) ? \
					   (boolean)TRUE : (boolean)FALSE ;
	bCrtModeSleep	 = (ICU_MODE_SLEEP == Icu_CurrentMode)? (boolean)TRUE : (boolean)FALSE ;

	if (((boolean)TRUE == bChWakeupCapable) && ((boolean)TRUE == bCrtModeSleep))
	{
		Icu_SetBitChState(Channel, ICU_CHANNEL_IS_WAKEUP_SOURCE);
		EcuM_CheckWakeup((EcuM_WakeupSourceType)(*(Icu_pCfgPtr->Icu_ChannelConfigPtr))[Channel].Icu_Channel_WakeupValue);
	}
#endif /* ICU_REPORT_WAKEUP_SOURCE == STD_ON */
	if ((boolean)TRUE == bOverflow)
	{
		Icu_SetBitChState(Channel, ICU_CHANNEL_STATE_OVERFLOW);
#if defined(ICU_OVERFLOW_NOTIFICATION_API) && (ICU_OVERFLOW_NOTIFICATION_API == STD_ON)
		if (NULL_PTR != (*(Icu_pCfgPtr->Icu_ChannelConfigPtr))[Channel].Icu_Channel_OverflowNotification)
		{
			(*(Icu_pCfgPtr->Icu_ChannelConfigPtr))[Channel].Icu_Channel_OverflowNotification();
		}
#endif	/* ICU_OVERFLOW_NOTIFICATION_API */
	}
}

/**
 * @brief	  This function reports the wakeup event, overflow event and notification, if available
 *
 * @param[in]	Channel			 Numeric identifier of the ICU channel
 * @param[in]	   overflow			  Parameter that indicates the source of report is an overflow
 *
 * @return		void
 * @implements Icu_ReportEvents_Activity
 * @pre		   Icu_Init must be called before.
 *
 *
 * @violates @ref Icu_c_REF_6 Violates MISRA 2004 Required Rule 8.10 could be made static
 * */
//void Icu_ReportEvents(Icu_ChannelType hwChannel, boolean bOverflow)
void Icu_ReportEvents(Icu_ChannelType Channel, boolean bOverflow)
{
	//Icu_ChannelType Channel = (*(Icu_pCfgPtr->Icu_HwMap))[hwChannel];

	Icu_SetBitChState(Channel, ICU_CHANNEL_STATE_IDLE);
	//Icu_ReportWakeupAndOverflow(hwChannel, bOverflow);
	Icu_ReportWakeupAndOverflow(Channel, bOverflow);
	Icu_CallNotification(Channel);
}

#if (ICU_TIMESTAMP_API == STD_ON)
void Icu_SetUserConfigInfo(Icu_ChannelType nChannel, Icu_UserConfigType *pUserCfg)
{
	if (-1 == Icu_Ipw_SetUserConfigInfo(nChannel, &Icu_pCfgPtr->IpConfig, pUserCfg)) {
#if (ICU_DEV_ERROR_DETECT == STD_ON)
		(void)Det_ReportError((uint16)ICU_MODULE_ID, 0U, ICU_SETUSERCONFIGINFO_ID, ICU_E_CONTINUE_MODE);
#endif
	}
}
#endif

#define ICU_STOP_SEC_CODE
/*
 * @violates @ref Icu_c_REF_1 MISRA 2004 Advisory Rule 19.1, only preprocessor statements
 * and comments before	"#include".
 */
/*
 * @violates @ref Icu_c_REF_2 precautions to prevent the contents
 *		  of a header file being included twice
 */
#include "Icu_MemMap.h"


#ifdef __cplusplus
}
#endif
/* End of file */
/** @} */
