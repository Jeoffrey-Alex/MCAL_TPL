/**
*	  @file			   Icu_Ipw.c
*	  @version 1.0.0
*
*	  @brief   AUTOSAR Icu - ICU Driver LLD source file.
*	  @details ICU driver source file, containing the LLD variables and functions that are used by
*			   the ICU driver.
*
*	  @addtogroup ICU_MODULE
*	  @{
*/
/*==================================================================================================
*	  Project AUTOSAR 4.4 MCAL
*	  Platform M57
*	  Peripheral ECAP WKPU EXTIRQ
*	  Dependencies none
*
*	  Autosar ConfVariant
*	  SWVersion 1.0.0
*	  BuildVersion M57_MCAL_1_0_0_RTM_ASR_REL_4_4_REV_0001_20240423
*
*     (c) Copyright 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*	  All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Icu_Ipw_c_REF_1
*		   Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements and comments
*		   before "#include". This violation  is not  fixed since  the inclusion  of MemMap.h
*		   is as  per Autosar  requirement MEMMAP003.
*
* @section Icu_Ipw_c_REF_2
*		   Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to prevent
*		   the contents of a header file being included twice
*		   This is not a violation since all header files are protected against multiple inclusions
*
* @section Icu_Ipw_c_REF_3
*		   Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure 31
*		   character significance and case sensitivity are supported for external identifiers.
*		   This is not a violation since all the compilers used interpret the identifiers correctly.
*
* @section Icu_Ipw_c_REF_4
*		   Violates MISRA 2004 Required Rule 8.10, could be made static
*		   The respective code could not be made static because of layers architecture design of
*		   the driver.
*
* @section [global]
*		   Violates MISRA 2004 Required Rule 5.1,Identifiers (internal and external) shall not rely
*		   on the significance of more than 31 characters.The used compilers use more than 31 chars
*		   for identifiers.
*/


/*==================================================================================================
*										   INCLUDE FILES
*  1) system and project includes
*  2) needed interfaces from external units
*  3) internal and external interfaces from this unit
==================================================================================================*/
#include "Mcal.h"
#include "Icu_Cfg.h"
#include "Icu_Ipw.h"
#if (ICU_ECAP_EN == STD_ON)
#include "Icu_Ecap.h"
#endif
#if (ICU_EDGE_DETECT_API == STD_ON)
#include "Icu_ExtIrq.h"
#endif
/*==================================================================================================
*										  LOCAL MACROS
==================================================================================================*/

#define ICU_IPW_VENDOR_ID_C						212
#define ICU_IPW_MODULE_ID_C						122
#define ICU_IPW_AR_RELEASE_MAJOR_VERSION_C		4
#define ICU_IPW_AR_RELEASE_MINOR_VERSION_C		4
#define ICU_IPW_AR_RELEASE_REVISION_VERSION_C	0
#define ICU_IPW_SW_MAJOR_VERSION_C				1
#define ICU_IPW_SW_MINOR_VERSION_C				0
#define ICU_IPW_SW_PATCH_VERSION_C				3
/*==================================================================================================
*										FILE VERSION CHECKS
==================================================================================================*/
/* Check if this header file and Mcal.h are of the same vendor */
#if (ICU_IPW_VENDOR_ID_C != MCAL_VENDOR_ID)
	#error "Icu_Ipw.c and Mcal.h have different vendor ids"
#endif

#if (( ICU_IPW_AR_RELEASE_MAJOR_VERSION_C    != MCAL_AR_RELEASE_MAJOR_VERSION) || \
	 ( ICU_IPW_AR_RELEASE_MINOR_VERSION_C    != MCAL_AR_RELEASE_MINOR_VERSION) || \
	 ( ICU_IPW_AR_RELEASE_REVISION_VERSION_C != MCAL_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Icu_Ipw.c and Mcal.h are different"
#endif

/* Check if current file and Icu_Cfg.h file are of the same version */
#if (ICU_IPW_VENDOR_ID_C != ICU_VENDOR_ID_CFG)
    #error "Icu_Ipw.c and Icu_Cfg.h have different vendor ids"
#endif
#if (ICU_IPW_MODULE_ID_C != ICU_MODULE_ID_CFG)
    #error "Icu_Ipw.c and Icu_Cfg.h have different module ids"
#endif
#if ((ICU_IPW_AR_RELEASE_MAJOR_VERSION_C    != ICU_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (ICU_IPW_AR_RELEASE_MINOR_VERSION_C    != ICU_AR_RELEASE_MINOR_VERSION_CFG) || \
     (ICU_IPW_AR_RELEASE_REVISION_VERSION_C != ICU_AR_RELEASE_REVISION_VERSION_CFG))
    #error "AutoSar Version Numbers of Icu_Ipw.c and Icu_Cfg.h are different"
#endif
#if ((ICU_IPW_SW_MAJOR_VERSION_C != ICU_SW_MAJOR_VERSION_CFG) || \
     (ICU_IPW_SW_MINOR_VERSION_C != ICU_SW_MINOR_VERSION_CFG) || \
     (ICU_IPW_SW_PATCH_VERSION_C != ICU_SW_PATCH_VERSION_CFG))
    #error "Software Version Numbers of Icu_Ipw.c and Icu_Cfg.h are different"
#endif

/* Check if current file and Icu_Ipw.h file are of the same version */
#if (ICU_IPW_VENDOR_ID_C != ICU_IPW_VENDOR_ID)
    #error "Icu_Ipw.c and Icu_Ipw.h have different vendor ids"
#endif
#if (ICU_IPW_MODULE_ID_C != ICU_IPW_MODULE_ID)
    #error "Icu_Ipw.c and Icu_Ipw.h have different module ids"
#endif
#if ((ICU_IPW_AR_RELEASE_MAJOR_VERSION_C    != ICU_IPW_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_IPW_AR_RELEASE_MINOR_VERSION_C    != ICU_IPW_AR_RELEASE_MINOR_VERSION) || \
     (ICU_IPW_AR_RELEASE_REVISION_VERSION_C != ICU_IPW_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu_Ipw.c and Icu_Ipw.h are different"
#endif
#if ((ICU_IPW_SW_MAJOR_VERSION_C != ICU_IPW_SW_MAJOR_VERSION) || \
     (ICU_IPW_SW_MINOR_VERSION_C != ICU_IPW_SW_MINOR_VERSION) || \
     (ICU_IPW_SW_PATCH_VERSION_C != ICU_IPW_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu_Ipw.c and Icu_Ipw.h are different"
#endif

#if (ICU_ECAP_EN == STD_ON)
/* Check if current file and Icu_Ecap.h file are of the same version */
#if (ICU_IPW_VENDOR_ID_C != ICU_ECAP_VENDOR_ID)
    #error "Icu_Ipw.c and Icu_Ecap.h have different vendor ids"
#endif
#if (ICU_IPW_MODULE_ID_C != ICU_ECAP_MODULE_ID)
    #error "Icu_Ipw.c and Icu_Ecap.h have different module ids"
#endif
#if ((ICU_IPW_AR_RELEASE_MAJOR_VERSION_C    != ICU_ECAP_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_IPW_AR_RELEASE_MINOR_VERSION_C    != ICU_ECAP_AR_RELEASE_MINOR_VERSION) || \
     (ICU_IPW_AR_RELEASE_REVISION_VERSION_C != ICU_ECAP_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu_Ipw.c and Icu_Ecap.h are different"
#endif
#if ((ICU_IPW_SW_MAJOR_VERSION_C != ICU_ECAP_SW_MAJOR_VERSION) || \
     (ICU_IPW_SW_MINOR_VERSION_C != ICU_ECAP_SW_MINOR_VERSION) || \
     (ICU_IPW_SW_PATCH_VERSION_C != ICU_ECAP_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu_Ipw.c and Icu_Ecap.h are different"
#endif
#endif

#if (ICU_EDGE_DETECT_API == STD_ON)
/* Check if current file and Icu_ExtIrq.h file are of the same version */
#if (ICU_IPW_VENDOR_ID_C != ICU_EXTIRQ_VENDOR_ID)
    #error "Icu_Ipw.c and Icu_ExtIrq.h have different vendor ids"
#endif
#if (ICU_IPW_MODULE_ID_C != ICU_EXTIRQ_MODULE_ID)
    #error "Icu_Ipw.c and Icu_ExtIrq.h have different module ids"
#endif
#if ((ICU_IPW_AR_RELEASE_MAJOR_VERSION_C    != ICU_EXTIRQ_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_IPW_AR_RELEASE_MINOR_VERSION_C    != ICU_EXTIRQ_AR_RELEASE_MINOR_VERSION) || \
     (ICU_IPW_AR_RELEASE_REVISION_VERSION_C != ICU_EXTIRQ_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu_Ipw.c and Icu_ExtIrq.h are different"
#endif
#if ((ICU_IPW_SW_MAJOR_VERSION_C != ICU_EXTIRQ_SW_MAJOR_VERSION) || \
     (ICU_IPW_SW_MINOR_VERSION_C != ICU_EXTIRQ_SW_MINOR_VERSION) || \
     (ICU_IPW_SW_PATCH_VERSION_C != ICU_EXTIRQ_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu_Ipw.c and Icu_ExtIrq.h are different"
#endif
#endif

/*==================================================================================================
*							LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*										 LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*										 LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*										 GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*										 GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*									 LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*										 LOCAL FUNCTIONS
==================================================================================================*/
#define ICU_START_SEC_CODE
/*
* @violates @ref Icu_Ipw_c_REF_1 only preprocessor statements and
*		 comments before "#include".
*/
/*
* @violates @ref Icu_Ipw_c_REF_2 precautions to prevent the contents
*		 of a header file being included twice
*/
#include "Icu_MemMap.h"
/*==================================================================================================
*										 GLOBAL FUNCTIONS
==================================================================================================*/

 /**
 * @brief	   Icu_Ipw_Init
 * @details    Initialize a hardware ICU channel
 *
 * @param[in]	   hwChannel   - This index relates the Icu Channel number with the respective
 *								 global variable, depending on the measurement mode
 *								 Each kind of measurement mode has an array(s) in the ICU driver,
 *								 this index points to the corresponding variable within the ICU
 *								 channel
 * @param[in]	   ParamValue  - contains the parameters to initialize the hardware channel
 * @param[in]	   ChannelMode - The measurement mode of the channel
 *
 * @return void
 *
 * @pre		   Icu_DeInit must be called before.
 *
 */
void Icu_Ipw_Init(Icu_IpConfigType *pIpConfig)
{
#if (ICU_ECAP_EN == STD_ON)
	/* ECAP Channel Configuration */
	if (NULL_PTR != pIpConfig->pEcapIpConfig)
	{
		Icu_Ecap_Init(pIpConfig->pEcapIpConfig);
	}
#endif

#if (ICU_EDGE_DETECT_API == STD_ON)
	/* External Interrupt Channel Configuration */
	if (NULL_PTR != pIpConfig->pExtIrqIpConfig)
	{
		Icu_ExtIrq_Init(pIpConfig->pExtIrqIpConfig);
	}
#endif
}

 #if (ICU_DE_INIT_API == STD_ON)
/**
* @brief			  Icu_Ipw_DeInit
* @details			  De-initialize ICU hardware channel
*
* @param[in]		  hwChannel - This index relates the Icu Channel number
*
* @return void
*
* @pre				  Icu_Init must be called before.
*
*/
void Icu_Ipw_DeInit(Icu_IpConfigType *pIpConfig)
{
#if (ICU_ECAP_EN == STD_ON)
	/* ECAP Channel Configuration */
	if (NULL_PTR != pIpConfig->pEcapIpConfig)
	{
		Icu_Ecap_DeInit(pIpConfig->pEcapIpConfig);
	}
#endif
#if (ICU_EDGE_DETECT_API == STD_ON)
	/* External Interrupt Channel Configuration */
	if (NULL_PTR != pIpConfig->pExtIrqIpConfig)
	{
		Icu_ExtIrq_DeInit(pIpConfig->pExtIrqIpConfig);
	}
#endif
}
#endif /* ICU_DE_INIT_API == STD_ON */

#if (ICU_SET_MODE_API == STD_ON)
/**
* @brief	  Icu_Ipw_SetSleepMode
* @details	  Set sleep mode
*
* @param[in]	  hwChannel - The index of ICU channel for current configuration structure
* @param[in]	  active	 - ICU channel is active during SLEEP mode (wakeup was enabled)
*
* @return void
*
*/
void Icu_Ipw_SetSleepMode(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig)
{
#if (ICU_ECAP_EN == STD_ON) || (ICU_EDGE_DETECT_API == STD_ON)
	uint8 u8IdxChConfig;
#endif
#if (ICU_ECAP_EN == STD_ON)
	Icu_ChannelType nHardwareChannel;
	Icu_Ecap_IpConfigType *pEcapIpChConfig;
	Icu_Ecap_ChannelConfigType *pEcapChannelConfig;
#endif

#if (ICU_EDGE_DETECT_API == STD_ON)
	Icu_ExtIrq_IpConfigType *pExtIrqIpChConfig;
	Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig;
#endif

	if (ICU_ECAP_CHANNEL == (*pIpConfig->pIpChannelsConfig)[nChannelNumber].nChannelIp)
	{
#if (ICU_ECAP_EN == STD_ON)
		u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
		pEcapIpChConfig = pIpConfig->pEcapIpConfig;
		pEcapChannelConfig = &(*pEcapIpChConfig->pChannelsConfig)[u8IdxChConfig];
		nHardwareChannel = (Icu_ChannelType)pEcapChannelConfig->nHwChannel;

		Icu_Ecap_SetSleepMode((uint8)nHardwareChannel);
#endif
	}
	else if (ICU_EXTIRQ_CHANNEL == (*pIpConfig->pIpChannelsConfig)[nChannelNumber].nChannelIp)
	{
#if (ICU_EDGE_DETECT_API == STD_ON)
		u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
		pExtIrqIpChConfig = pIpConfig->pExtIrqIpConfig;
		pExtIrqChannelConfig = &(*pExtIrqIpChConfig->pChannelsConfig)[u8IdxChConfig];

		Icu_ExtIrq_SetSleepMode(pExtIrqChannelConfig);
#endif
	}
	else
	{
	}
}


/**
* @brief	  Icu_Ipw_SetNormalMode
* @details	  Set normal mode
*
* @param[in]	  hwChannel - The index of ICU channel for current configuration structure
*
* @return void
*
*/
void Icu_Ipw_SetNormalMode(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig)
{
#if (ICU_ECAP_EN == STD_ON) || (ICU_EDGE_DETECT_API == STD_ON)
	uint8 u8IdxChConfig;
#endif
#if (ICU_ECAP_EN == STD_ON)
	Icu_ChannelType nHardwareChannel;
	Icu_Ecap_IpConfigType *pEcapIpChConfig;
	Icu_Ecap_ChannelConfigType *pEcapChannelConfig;
#endif

#if (ICU_EDGE_DETECT_API == STD_ON)
	Icu_ExtIrq_IpConfigType *pExtIrqIpChConfig;
	Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig;
#endif

	if (ICU_ECAP_CHANNEL == (*pIpConfig->pIpChannelsConfig)[nChannelNumber].nChannelIp)
	{
#if (ICU_ECAP_EN == STD_ON)
		u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
		pEcapIpChConfig = pIpConfig->pEcapIpConfig;
		pEcapChannelConfig = &(*pEcapIpChConfig->pChannelsConfig)[u8IdxChConfig];
		nHardwareChannel = (Icu_ChannelType)pEcapChannelConfig->nHwChannel;

		Icu_Ecap_SetNormalMode((uint8)nHardwareChannel);
#endif
	}
	else if (ICU_EXTIRQ_CHANNEL == (*pIpConfig->pIpChannelsConfig)[nChannelNumber].nChannelIp)
	{
#if (ICU_EDGE_DETECT_API == STD_ON)
		u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
		pExtIrqIpChConfig = pIpConfig->pExtIrqIpConfig;
		pExtIrqChannelConfig = &(*pExtIrqIpChConfig->pChannelsConfig)[u8IdxChConfig];

		Icu_ExtIrq_SetNormalMode(pExtIrqChannelConfig);
#endif
	}

	else
	{
	}
}
#endif	/* ICU_SET_MODE_API */

/**
* @brief	  Icu_Ipw_SetActivationCondition
* @details
*
* @param[in]	  nChannelNumber	 - The index of ICU channel for current configuration structure
* @param[in]	  Activation		 - the type of Activation for the ICU channel.
* @param[in]	  Mode				 - the measurement mode of the channel
*
* @return void
*
*/
void Icu_Ipw_SetActivationCondition(
	Icu_ChannelType nChannelNumber,
	Icu_ActivationType Activation,
	Icu_MeasurementModeType Mode,
	Icu_IpConfigType *pIpConfig)
{
#if (ICU_ECAP_EN == STD_ON) || (ICU_EDGE_DETECT_API == STD_ON)
	uint8 u8IdxChConfig;
#endif

#if (ICU_ECAP_EN == STD_ON)
	Icu_ChannelType nHardwareChannel;
	Icu_Ecap_IpConfigType *pEcapIpChConfig;
	Icu_Ecap_ChannelConfigType *pEcapChannelConfig;
#endif

#if (ICU_EDGE_DETECT_API == STD_ON)
	Icu_ExtIrq_IpConfigType *pExtIrqIpChConfig;
	Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig;
#endif

	(void) Mode;

	/* ECAP Channel Configuration */
	if (ICU_ECAP_CHANNEL == (*pIpConfig->pIpChannelsConfig)[nChannelNumber].nChannelIp)
	{
#if (ICU_ECAP_EN == STD_ON)
		u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
		pEcapIpChConfig = pIpConfig->pEcapIpConfig;
		pEcapChannelConfig = &(*pEcapIpChConfig->pChannelsConfig)[u8IdxChConfig];
		nHardwareChannel = (Icu_ChannelType)pEcapChannelConfig->nHwChannel;

		Icu_Ecap_SetActivationCondition((uint8)nHardwareChannel, (Icu_Ecap_ActivationType)Activation);
#endif
	}
	/* External Interrupt Channel Configuration */
	else if (ICU_EXTIRQ_CHANNEL == (*pIpConfig->pIpChannelsConfig)[nChannelNumber].nChannelIp)
	{
#if (ICU_EDGE_DETECT_API == STD_ON)
		u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
		pExtIrqIpChConfig = pIpConfig->pExtIrqIpConfig;
		pExtIrqChannelConfig = &(*pExtIrqIpChConfig->pChannelsConfig)[u8IdxChConfig];

		Icu_ExtIrq_SetActivationCondition(pExtIrqChannelConfig, (Icu_ExtIrq_ActivationType)Activation);
#endif
	}
	else
	{
	}
}

#if (ICU_GET_INPUT_STATE_API == STD_ON)
/**
* @brief	  Icu_Ipw_GetInputState
* @details	  Service that returns the state of the ICU driver
*
* @param[in]	  nChannelNumber - The index of ICU channel for current configuration structure
*
* @return Icu_InputStateType
* @retval	ICU_ACTIVE			An active edge has been detected
* @retval	ICU_IDLE			No active edge has been detected since the cast call to
*								Icu_Ipw_InitChannel or Icu_Ipw_GetInputState
*
*/
Icu_InputStateType Icu_Ipw_GetInputState(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig)
{
#if (ICU_ECAP_EN == STD_ON) || (ICU_EDGE_DETECT_API == STD_ON)
	uint8 u8IdxChConfig;
#endif
#if (ICU_ECAP_EN == STD_ON)
	Icu_Ecap_IpConfigType *pEcapIpChConfig;
	Icu_Ecap_ChannelConfigType *pEcapChannelConfig;
#endif

#if (ICU_EDGE_DETECT_API == STD_ON)
	Icu_ExtIrq_IpConfigType *pExtIrqIpChConfig;
	Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig;
#endif

	Icu_InputStateType tempReturn = ICU_IDLE;

	if (ICU_ECAP_CHANNEL == (*pIpConfig->pIpChannelsConfig)[nChannelNumber].nChannelIp)
	{
#if (ICU_ECAP_EN == STD_ON)
		u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
		pEcapIpChConfig = pIpConfig->pEcapIpConfig;
		pEcapChannelConfig = &(*pEcapIpChConfig->pChannelsConfig)[u8IdxChConfig];

		if ((boolean)TRUE == Icu_Ecap_GetInputState(pEcapChannelConfig))
		{
			tempReturn = ICU_ACTIVE;
		}
#endif
	}

	else if (ICU_EXTIRQ_CHANNEL == (*pIpConfig->pIpChannelsConfig)[nChannelNumber].nChannelIp)
	{
#if (ICU_EDGE_DETECT_API == STD_ON)
		u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
		pExtIrqIpChConfig = pIpConfig->pExtIrqIpConfig;
		pExtIrqChannelConfig = &(*pExtIrqIpChConfig->pChannelsConfig)[u8IdxChConfig];

		if ((boolean)TRUE == Icu_ExtIrq_GetInputState(pExtIrqChannelConfig))
		{
			tempReturn = ICU_ACTIVE;
		}
#endif
	}
	else
	{
	}

	return (tempReturn);
}
#endif	/* ICU_GET_INPUT_STATE_API */

#if (ICU_EDGE_DETECT_API == STD_ON)
/**
* @brief		  Icu_Ipw_EnableEdgeDetection
* @details		  Retrieve the number of edges
*
* @param[in]	  hwChannel - The index of ICU channel for current configuration structure
* @return		  void
*
*/
void Icu_Ipw_EnableEdgeDetection(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig)
{
#if (ICU_ECAP_EN == STD_ON) || (ICU_EDGE_DETECT_API == STD_ON)
	uint8 u8IdxChConfig;
#endif
#if (ICU_ECAP_EN == STD_ON)
	Icu_ChannelType nHardwareChannel;
	Icu_Ecap_IpConfigType *pEcapIpChConfig;
	Icu_Ecap_ChannelConfigType *pEcapChannelConfig;
#endif

#if (ICU_EDGE_DETECT_API == STD_ON)
	Icu_ExtIrq_IpConfigType *pExtIrqIpChConfig;
	Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig;
#endif

	if (ICU_ECAP_CHANNEL == (*pIpConfig->pIpChannelsConfig)[nChannelNumber].nChannelIp)
	{
#if (ICU_ECAP_EN == STD_ON)
		u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
		pEcapIpChConfig = pIpConfig->pEcapIpConfig;
		pEcapChannelConfig = &(*pEcapIpChConfig->pChannelsConfig)[u8IdxChConfig];
		nHardwareChannel = (Icu_ChannelType)pEcapChannelConfig->nHwChannel;

		Icu_Ecap_EnableEdgeDetection((uint8)nHardwareChannel);
#endif
	}
	else if (ICU_EXTIRQ_CHANNEL == (*pIpConfig->pIpChannelsConfig)[nChannelNumber].nChannelIp)
	{
#if (ICU_EDGE_DETECT_API == STD_ON)
		u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
		pExtIrqIpChConfig = pIpConfig->pExtIrqIpConfig;
		pExtIrqChannelConfig = &(*pExtIrqIpChConfig->pChannelsConfig)[u8IdxChConfig];

		Icu_ExtIrq_EnableEdgeDetection(pExtIrqChannelConfig);
#endif
	}
	else
	{
	}
}
#endif /* ICU_EDGE_DETECT_API */


#if (ICU_EDGE_DETECT_API == STD_ON)
/**
* @brief	  Icu_Ipw_DisableEdgeDetection
* @details	  Retrieve the number of edges
*
* @param[in]	  hwChannel - The index of ICU channel for current configuration structure
*
* @return		  void
*
*/
void Icu_Ipw_DisableEdgeDetection(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig)
{
#if (ICU_ECAP_EN == STD_ON) || (ICU_EDGE_DETECT_API == STD_ON)
	uint8 u8IdxChConfig;
#endif
#if (ICU_ECAP_EN == STD_ON)
	Icu_ChannelType nHardwareChannel;
	Icu_Ecap_IpConfigType *pEcapIpChConfig;
	Icu_Ecap_ChannelConfigType *pEcapChannelConfig;
#endif

#if (ICU_EDGE_DETECT_API == STD_ON)
	Icu_ExtIrq_IpConfigType *pExtIrqIpChConfig;
	Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig;
#endif

	if (ICU_ECAP_CHANNEL == (*pIpConfig->pIpChannelsConfig)[nChannelNumber].nChannelIp)
	{
#if (ICU_ECAP_EN == STD_ON)
		u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
		pEcapIpChConfig = pIpConfig->pEcapIpConfig;
		pEcapChannelConfig = &(*pEcapIpChConfig->pChannelsConfig)[u8IdxChConfig];
		nHardwareChannel = (Icu_ChannelType)pEcapChannelConfig->nHwChannel;

		Icu_Ecap_DisableEdgeDetection((uint8)nHardwareChannel);
#endif
	}
	else if (ICU_EXTIRQ_CHANNEL == (*pIpConfig->pIpChannelsConfig)[nChannelNumber].nChannelIp)
	{
#if (ICU_EDGE_DETECT_API == STD_ON)
		u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
		pExtIrqIpChConfig = pIpConfig->pExtIrqIpConfig;
		pExtIrqChannelConfig = &(*pExtIrqIpChConfig->pChannelsConfig)[u8IdxChConfig];

		Icu_ExtIrq_DisableEdgeDetection(pExtIrqChannelConfig);
#endif
	}
	else
	{
	}
}
#endif /* ICU_EDGE_DETECT_API */

#if (ICU_SIGNAL_MEASUREMENT_API == STD_ON)
/**
* @brief	  Icu_Ipw_StartSignalMeasurement
* @details	  Starts the signal measurement service
*
*/
void Icu_Ipw_StartSignalMeasurement(
	Icu_ChannelType nChannelNumber,
	Icu_IpConfigType *pIpConfig,
	Icu_ActivationType StartEdge,
	Icu_SignalMeasurementPropertyType MeasProperty)
{
	Icu_Ecap_ActivationType Activation = ECAP_RISING_EDGE;
	Icu_ChannelType nHardwareChannel;
	uint8 u8IdxChConfig;
	Icu_Ecap_IpConfigType *pEcapIpChConfig;
	Icu_Ecap_ChannelConfigType *pEcapChannelConfig;
	boolean bWithoutInterrupt = (boolean)FALSE;

	u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
	pEcapIpChConfig = pIpConfig->pEcapIpConfig;
	pEcapChannelConfig = &(*pEcapIpChConfig->pChannelsConfig)[u8IdxChConfig];

	/*Get Ecap Hardware Channel */
	nHardwareChannel = (Icu_ChannelType)pEcapChannelConfig->nHwChannel;

	bWithoutInterrupt = (boolean)pEcapChannelConfig->bSignalMeasure_WithoutInterrupt;
	/* Set Default Start Edge, signal can be start measured either by falling edge or
	rising edge */

	if (ICU_FALLING_EDGE == StartEdge)
	{
		Activation = ECAP_FALLING_EDGE;
	}
	else if (ICU_RISING_EDGE == StartEdge)
	{
		Activation = ECAP_RISING_EDGE;
	}
	else
	{
		Activation = ECAP_BOTH_EDGES;
	}

	/* Start Signal Measurement */
	Icu_Ecap_StartSignalMeasurement
	(
		nHardwareChannel,
		(Icu_Ecap_ActivationType)Activation,
		(Icu_Ecap_SignalMeasurementPropertyType)MeasProperty,
		(boolean)bWithoutInterrupt
	);
}
#endif	/* ICU_SIGNAL_MEASUREMENT_API */

#if (ICU_SIGNAL_MEASUREMENT_API == STD_ON)
void Icu_Ipw_StopSignalMeasurement(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig)
{
	Icu_ChannelType nHardwareChannel;
	uint8 u8IdxChConfig;
	Icu_Ecap_IpConfigType *pEcapIpChConfig;
	Icu_Ecap_ChannelConfigType *pEcapChannelConfig;

	/*Get Ecap Hardware Channel */
	u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
	pEcapIpChConfig = pIpConfig->pEcapIpConfig;
	pEcapChannelConfig = &(*pEcapIpChConfig->pChannelsConfig)[u8IdxChConfig];
	nHardwareChannel = (Icu_ChannelType)pEcapChannelConfig->nHwChannel;

	Icu_Ecap_StopSignalMeasurement((Icu_Ecap_ChannelType)nHardwareChannel);
}
#endif	/* ICU_SIGNAL_MEASUREMENT_API */

#if (ICU_TIMESTAMP_API == STD_ON)
void Icu_Ipw_StartTimestamp(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig, Icu_ValueType *pBufferPtr, uint16 u16BufferSize)
{
	uint8 u8IdxChConfig;
	Icu_Ecap_IpConfigType *pEcapIpChConfig;
	Icu_Ecap_ChannelConfigType *pEcapChannelConfig;

	if (ICU_ECAP_CHANNEL != (*pIpConfig->pIpChannelsConfig)[nChannelNumber].nChannelIp) {
		return;
	}
	/*Get Ecap Hardware Channel */
	u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
	pEcapIpChConfig = pIpConfig->pEcapIpConfig;
	pEcapChannelConfig = &(*pEcapIpChConfig->pChannelsConfig)[u8IdxChConfig];
	pEcapChannelConfig->pRecvInfo->pRxbufPtr = pBufferPtr;
	pEcapChannelConfig->pRecvInfo->u32Rxbuf0Size = (uint32)u16BufferSize;

	Icu_Ecap_StartTimestamp(pEcapChannelConfig);
}

void Icu_Ipw_StopTimestamp(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig)
{
	Icu_ChannelType nHardwareChannel;
	uint8 u8IdxChConfig;
	Icu_Ecap_IpConfigType *pEcapIpChConfig;
	Icu_Ecap_ChannelConfigType *pEcapChannelConfig;

	/*Get Ecap Hardware Channel */
	u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
	pEcapIpChConfig = pIpConfig->pEcapIpConfig;
	pEcapChannelConfig = &(*pEcapIpChConfig->pChannelsConfig)[u8IdxChConfig];
	nHardwareChannel = (Icu_ChannelType)pEcapChannelConfig->nHwChannel;

	Icu_Ecap_StopTimestamp((Icu_Ecap_ChannelType)nHardwareChannel);
}
#endif	/* ICU_TIMESTAMP_API == STD_ON */

#if (ICU_EDGE_COUNT_API == STD_ON)
void Icu_Ipw_ResetEdgeCount(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig)
{
	Icu_ChannelType nHardwareChannel;
	uint8 u8IdxChConfig;
	Icu_Ecap_IpConfigType *pEcapIpChConfig;
	Icu_Ecap_ChannelConfigType *pEcapChannelConfig;

	/*Get Ecap Hardware Channel */
	u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
	pEcapIpChConfig = pIpConfig->pEcapIpConfig;
	pEcapChannelConfig = &(*pEcapIpChConfig->pChannelsConfig)[u8IdxChConfig];
	nHardwareChannel = (Icu_ChannelType)pEcapChannelConfig->nHwChannel;

	Icu_Ecap_ResetEdgeCount((Icu_Ecap_ChannelType)nHardwareChannel);
}

void Icu_Ipw_EnableEdgeCount(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig)
{
	Icu_ChannelType nHardwareChannel;
	uint8 u8IdxChConfig;
	Icu_Ecap_IpConfigType *pEcapIpChConfig;
	Icu_Ecap_ChannelConfigType *pEcapChannelConfig;

	/*Get Ecap Hardware Channel */
	u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
	pEcapIpChConfig = pIpConfig->pEcapIpConfig;
	pEcapChannelConfig = &(*pEcapIpChConfig->pChannelsConfig)[u8IdxChConfig];
	nHardwareChannel = (Icu_ChannelType)pEcapChannelConfig->nHwChannel;

	Icu_Ecap_EnableEdgeCount((Icu_Ecap_ChannelType)nHardwareChannel);
}

void Icu_Ipw_DisableEdgeCount(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig)
{
	Icu_ChannelType nHardwareChannel;
	uint8 u8IdxChConfig;
	Icu_Ecap_IpConfigType *pEcapIpChConfig;
	Icu_Ecap_ChannelConfigType *pEcapChannelConfig;

	/*Get Ecap Hardware Channel */
	u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
	pEcapIpChConfig = pIpConfig->pEcapIpConfig;
	pEcapChannelConfig = &(*pEcapIpChConfig->pChannelsConfig)[u8IdxChConfig];
	nHardwareChannel = (Icu_ChannelType)pEcapChannelConfig->nHwChannel;

	Icu_Ecap_DisableEdgeCount((Icu_Ecap_ChannelType)nHardwareChannel);
}

Icu_EdgeNumberType Icu_Ipw_GetEdgeNumbers(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig)
{
	Icu_EdgeNumberType EdgeNumber;
	Icu_ChannelType nHardwareChannel;
	uint8 u8IdxChConfig;
	Icu_Ecap_IpConfigType *pEcapIpChConfig;
	Icu_Ecap_ChannelConfigType *pEcapChannelConfig;

	/*Get Ecap Hardware Channel */
	u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
	pEcapIpChConfig = pIpConfig->pEcapIpConfig;
	pEcapChannelConfig = &(*pEcapIpChConfig->pChannelsConfig)[u8IdxChConfig];
	nHardwareChannel = (Icu_ChannelType)pEcapChannelConfig->nHwChannel;

	EdgeNumber = Icu_Ecap_GetEdgeNumbers((Icu_Ecap_ChannelType)nHardwareChannel);
	return (EdgeNumber);
}
#endif	/* ICU_EDGE_COUNT_API == STD_ON */

#if (ICU_ECAP_EN == STD_ON)
/*
 * @violates @ref Icu_Ipw_c_REF_4 Violates MISRA 2004 Required Rule 8.10 could be made static
 */
boolean Icu_Ipw_Get_Overflow(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig) /*PRQA S 3408 */
{
	boolean bGetOverflow;
	Icu_ChannelType nHardwareChannel;
	uint8 u8IdxChConfig;
	Icu_Ecap_IpConfigType *pEcapIpChConfig;
	Icu_Ecap_ChannelConfigType *pEcapChannelConfig;

	/*Get Ecap Hardware Channel */
	u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
	pEcapIpChConfig = pIpConfig->pEcapIpConfig;
	pEcapChannelConfig = &(*pEcapIpChConfig->pChannelsConfig)[u8IdxChConfig];
	nHardwareChannel = (Icu_ChannelType)pEcapChannelConfig->nHwChannel;

	bGetOverflow = (boolean)Icu_Ecap_GetOverflow((Icu_Ecap_ChannelType)nHardwareChannel);
	return bGetOverflow;
}
#endif

#if (ICU_TIMESTAMP_API == STD_ON)
int Icu_Ipw_SetUserConfigInfo(Icu_ChannelType nChannelNumber, Icu_IpConfigType *pIpConfig, Icu_UserConfigType *pUserCfg)
{
	int ret = -1;
	uint8 u8IdxChConfig;
	Icu_Ecap_IpConfigType *pEcapIpChConfig;
	Icu_Ecap_ChannelConfigType *pEcapChannelConfig;

	if (ICU_ECAP_CHANNEL == (*pIpConfig->pIpChannelsConfig)[nChannelNumber].nChannelIp) {
		if ((pUserCfg->pUserEcapPwmPtr == NULL_PTR)  ||
			(pUserCfg->pUserEcapPwmPtr->pPeriodUs == NULL_PTR) ||
			(pUserCfg->pUserEcapPwmPtr->pPulseUs == NULL_PTR) ||
			(pUserCfg->pUserEcapPwmPtr->u32PwmCycleNum == 0)) {
			return -1;
		}
		/* Get Ecap Hardware Channel */
		u8IdxChConfig = (*pIpConfig->pIpChannelsConfig)[nChannelNumber].u8IdxChannelConfig;
		pEcapIpChConfig = pIpConfig->pEcapIpConfig;
		pEcapChannelConfig = &(*pEcapIpChConfig->pChannelsConfig)[u8IdxChConfig];
		pEcapChannelConfig->pPwmInfo->pTxPtr = (struct Icu_AxeraEcap_PwmPtr*)pUserCfg->pUserEcapPwmPtr;
		/*pEcapChannelConfig->pPwmInfo->pTxPtr->pPeriodUs = pUserCfg->pUserEcapPwmPtr->pPeriodUs;
		pEcapChannelConfig->pPwmInfo->pTxPtr->pPulseUs = pUserCfg->pUserEcapPwmPtr->pPulseUs;
		pEcapChannelConfig->pPwmInfo->pTxPtr->u32PwmCycleNum = pUserCfg->pUserEcapPwmPtr->u32PwmCycleNum;*/
		ret = Icu_Ecap_SetPwmConfigration(pEcapChannelConfig);
	}

	return ret;
}
#endif

#define ICU_STOP_SEC_CODE
/*
* @violates @ref Icu_Ipw_c_REF_1 only preprocessor statements and
*		 comments before "#include".
*/
/*
* @violates @ref Icu_Ipw_c_REF_2 precautions to prevent the contents
*		 of a header file being included twice
*/
#include "Icu_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
