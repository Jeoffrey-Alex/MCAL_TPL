/**
*     @file Icu_Ipw_Types.h
*     @version 1.0.0
*
*     @brief   AUTOSAR Icu - Brief description.
*     @details Detailed description.
*
*     @addtogroup ICU_MODULE
*     @{
*/
/*==================================================================================================
*     Project AUTOSAR 4.4 MCAL
*     Platform M57
*     Peripheral ECAP WKPU EXTIRQ
*     Dependencies none
*
*     Autosar ConfVariant
*     SWVersion 1.0.0
*	  BuildVersion M57_MCAL_1_0_0_RTM_ASR_REL_4_4_REV_0001_20240423
*
*     (c) Copyright 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*     All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef ICU_IPW_TYPES_H
#define ICU_IPW_TYPES_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Icu_Ipw_Types_h_REF_1
*          Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to prevent
*          the contents of a header file being included twice
*          This is not a violation since all header files are protected against multiple inclusions
* @section Icu_Ipw_Types_h_REF_2
*          Violates MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*          Middle layer between AUTOSAR and hardware needs a way to map HLD
*          functions to IP functions.
* @section [global]
*          Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
*          on the significance of more than 31 characters. The used compilers use more than 31 chars
*          for identifiers.
*/

/*==================================================================================================
*                                          INCLUDE FILES
*  1) system and project includes
*  2) needed interfaces from external units
*  3) internal and external interfaces from this unit
==================================================================================================*/
/*
* @violates @ref Icu_Ipw_Types_h_REF_1 MISRA 2004 Required Rule 19.15 precautions to prevent the
*            contents of a header file being included twice
*/
#include "StdRegMacros.h"
#include "Icu_Types.h"
#include "Icu_Ecap_Types.h"
#include "Icu_ExtIrq_Types.h"

/*==================================================================================================
*                                SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ICU_IPW_TYPES_VENDOR_ID                       212
#define ICU_IPW_TYPES_MODULE_ID                       122

#define ICU_IPW_TYPES_AR_RELEASE_MAJOR_VERSION        4
#define ICU_IPW_TYPES_AR_RELEASE_MINOR_VERSION        4
#define ICU_IPW_TYPES_AR_RELEASE_REVISION_VERSION     0
#define ICU_IPW_TYPES_SW_MAJOR_VERSION                1
#define ICU_IPW_TYPES_SW_MINOR_VERSION                0
#define ICU_IPW_TYPES_SW_PATCH_VERSION                3

/*==================================================================================================
*                                       FILE VERSION CHECKS
==================================================================================================*/
/* Check if this header file and StdRegMacros.h are of the same vendor */
#if (ICU_IPW_TYPES_VENDOR_ID != STDREGMACROS_VENDOR_ID)
	#error "Icu_Ipw_Types.h and StdRegMacros.h have different vendor ids"
#endif

#if (( ICU_IPW_TYPES_AR_RELEASE_MAJOR_VERSION    != STDREGMACROS_AR_RELEASE_MAJOR_VERSION) || \
	 ( ICU_IPW_TYPES_AR_RELEASE_MINOR_VERSION    != STDREGMACROS_AR_RELEASE_MINOR_VERSION) || \
	 ( ICU_IPW_TYPES_AR_RELEASE_REVISION_VERSION != STDREGMACROS_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Icu_Ipw_Types.h and StdRegMacros.h are different"
#endif

/* Check if current file and Icu_Types.h file are of the same version */
#if (ICU_IPW_TYPES_VENDOR_ID != ICU_TYPES_VENDOR_ID)
    #error "Icu_Ipw_Types.h and Icu_Types.h have different vendor ids"
#endif
#if (ICU_IPW_TYPES_MODULE_ID != ICU_TYPES_MODULE_ID)
    #error "Icu_Ipw_Types.h and Icu_Types.h have different module ids"
#endif
#if ((ICU_IPW_TYPES_AR_RELEASE_MAJOR_VERSION    != ICU_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_IPW_TYPES_AR_RELEASE_MINOR_VERSION    != ICU_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (ICU_IPW_TYPES_AR_RELEASE_REVISION_VERSION != ICU_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu_Ipw_Types.h and Icu_Types.h are different"
#endif
#if ((ICU_IPW_TYPES_SW_MAJOR_VERSION != ICU_TYPES_SW_MAJOR_VERSION) || \
     (ICU_IPW_TYPES_SW_MINOR_VERSION != ICU_TYPES_SW_MINOR_VERSION) || \
     (ICU_IPW_TYPES_SW_PATCH_VERSION != ICU_TYPES_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu_Ipw_Types.h and Icu_Types.h are different"
#endif

/* Check if current file and Icu_Ecap_Types.h file are of the same version */
#if (ICU_IPW_TYPES_VENDOR_ID != ICU_ECAP_TYPES_VENDOR_ID)
    #error "Icu_Ipw_Types.h and Icu_Ecap_Types.h have different vendor ids"
#endif
#if (ICU_IPW_TYPES_MODULE_ID != ICU_ECAP_TYPES_MODULE_ID)
    #error "Icu_Ipw_Types.h and Icu_Ecap_Types.h have different module ids"
#endif
#if ((ICU_IPW_TYPES_AR_RELEASE_MAJOR_VERSION    != ICU_ECAP_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_IPW_TYPES_AR_RELEASE_MINOR_VERSION    != ICU_ECAP_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (ICU_IPW_TYPES_AR_RELEASE_REVISION_VERSION != ICU_ECAP_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu_Ipw_Types.h and Icu_Ecap_Types.h are different"
#endif
#if ((ICU_IPW_TYPES_SW_MAJOR_VERSION != ICU_ECAP_TYPES_SW_MAJOR_VERSION) || \
     (ICU_IPW_TYPES_SW_MINOR_VERSION != ICU_ECAP_TYPES_SW_MINOR_VERSION) || \
     (ICU_IPW_TYPES_SW_PATCH_VERSION != ICU_ECAP_TYPES_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu_Ipw_Types.h and Icu_Ecap_Types.h are different"
#endif

/* Check if current file and Icu_ExtIrq_Types.h file are of the same version */
#if (ICU_IPW_TYPES_VENDOR_ID != ICU_EXTIRQ_TYPES_VENDOR_ID)
    #error "Icu_Ipw_Types.h and Icu_ExtIrq_Types.h have different vendor ids"
#endif
#if (ICU_IPW_TYPES_MODULE_ID != ICU_EXTIRQ_TYPES_MODULE_ID)
    #error "Icu_Ipw_Types.h and Icu_ExtIrq_Types.h have different module ids"
#endif
#if ((ICU_IPW_TYPES_AR_RELEASE_MAJOR_VERSION    != ICU_EXTIRQ_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_IPW_TYPES_AR_RELEASE_MINOR_VERSION    != ICU_EXTIRQ_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (ICU_IPW_TYPES_AR_RELEASE_REVISION_VERSION != ICU_EXTIRQ_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu_Ipw_Types.h and Icu_ExtIrq_Types.h are different"
#endif
#if ((ICU_IPW_TYPES_SW_MAJOR_VERSION != ICU_EXTIRQ_TYPES_SW_MAJOR_VERSION) || \
     (ICU_IPW_TYPES_SW_MINOR_VERSION != ICU_EXTIRQ_TYPES_SW_MINOR_VERSION) || \
     (ICU_IPW_TYPES_SW_PATCH_VERSION != ICU_EXTIRQ_TYPES_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu_Ipw_Types.h and Icu_ExtIrq_Types.h are different"
#endif

/*==================================================================================================
*                                            CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                        DEFINES AND MACROS
==================================================================================================*/
/** @brief Symbolic name for Ecap channels */
#define ICU_ECAP_CHANNEL         ((Icu_ChannelIpType)0)

/** @brief Symbolic name for ExtIrq channels */
#define ICU_EXTIRQ_CHANNEL         ((Icu_ChannelIpType)1)

/** @brief Symbolic name for Wkpu channels */
#define ICU_WKPU_CHANNEL          ((Icu_ChannelIpType)2)

/**
* @{
* @brief   Macros for handling the actual states of the ICU Channels
* @remarks These bitfields are used to set Icu_aChannelState array
*/

/**
* @{
* @brief Wakeup feature is currently enabled
*/
#define ICU_CHANNEL_STATE_WKUP                  ((Icu_ChannelStateType)BIT0)
#define ICU_CHANNEL_STATE_WKUP_SHIFT            (0U)
#define ICU_CHANNEL_STATE_WKUP_MASK             ((Icu_ChannelStateType)BIT0)
/**@}*/

/**
* @{
* @brief The current channel status - IDLE / ACTIVE
*/
#define ICU_CHANNEL_STATE_IDLE                  ((Icu_ChannelStateType)BIT1)
#define ICU_CHANNEL_STATE_IDLE_SHIFT            (1U)
#define ICU_CHANNEL_STATE_IDLE_MASK             ((Icu_ChannelStateType)BIT1)
/**@}*/

/**
* @{
* @brief Notification is enabled
*/
#define ICU_CHANNEL_STATE_NOTIFICATION          ((Icu_ChannelStateType)BIT2)
#define ICU_CHANNEL_STATE_NOTIF_SHIFT           (2U)
#define ICU_CHANNEL_STATE_NOTIF_MASK            ((Icu_ChannelStateType)BIT2)
/**@}*/

/**
* @{
* @brief The current channel state
*/
#define ICU_CHANNEL_STATE_RUNNING               ((Icu_ChannelStateType)BIT3)
#define ICU_CHANNEL_STATE_RUNNING_SHIFT         (3U)
#define ICU_CHANNEL_STATE_RUNNING_MASK          ((Icu_ChannelStateType)BIT3)
/**@}*/

/**
* @{
* @brief Overflow flag
*/
#define ICU_CHANNEL_STATE_OVERFLOW              ((Icu_ChannelStateType)BIT4)
#define ICU_CHANNEL_STATE_OVERFLOW_SHIFT        (4U)
#define ICU_CHANNEL_STATE_OVERFLOW_MASK         ((Icu_ChannelStateType)BIT4)
/**@}*/

/**
* @{
* @brief Rising edge
*/
#define ICU_CHANNEL_STATE_RISING                ((Icu_ChannelStateType)BIT5)
#define ICU_CHANNEL_STATE_RISING_SHIFT          (5U)
#define ICU_CHANNEL_STATE_RISING_MASK           ((Icu_ChannelStateType)BIT5)
/**@}*/

/**
* @{
* @brief Falling edge
*/
#define ICU_CHANNEL_STATE_FALLING               ((Icu_ChannelStateType)BIT6)
#define ICU_CHANNEL_STATE_FALLING_SHIFT         (6U)
#define ICU_CHANNEL_STATE_FALLING_MASK          ((Icu_ChannelStateType)BIT6)
/**@}*/

/**
* @{
* @brief Both edges
*/
#define ICU_CHANNEL_STATE_BOTH_EDGES            ((Icu_ChannelStateType)(BIT6|BIT5))
#define ICU_CHANNEL_STATE_BOTH_EDGES_SHIFT      (5U)
#define ICU_CHANNEL_STATE_BOTH_EDGES_MASK       ((Icu_ChannelStateType)(BIT6|BIT5))
/**@}*/

/**
* @{
* @brief Wakeup source
*/
#define ICU_CHANNEL_IS_WAKEUP_SOURCE            ((Icu_ChannelStateType)BIT7)
#define ICU_CHANNEL_IS_WAKEUP_SOURCE_SHIFT      (7U)
#define ICU_CHANNEL_IS_WAKEUP_SOURCE_MASK       ((Icu_ChannelStateType)BIT7)
/**@}*/

/**
 * @brief  Definition of bit mask to isolate the wake up capability  bitfield
 */
#define ICU_WAKEUP_MASK         ((uint32)BIT31)
/**
 * @brief  Definition wake up capability bitfield position
 */
#define ICU_WAKEUP_SHIFT        ((uint32)31U)

/**
 * @brief  Definition of bit mask to isolate the configured edge activation type
 */
#define ICU_EDGE_PARAM_MASK     ((uint32)(BIT30|BIT29))
/**
 * @brief  Definition edge activation type bitfield position
 */
#define ICU_EDGE_PARAM_SHIFT    ((uint32)29U)

/**@}*/
/*==================================================================================================
*                                              ENUMS
==================================================================================================*/

/*==================================================================================================
*                                  STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
* @brief   ICU Channel state type
*
*/
typedef uint8 Icu_ChannelStateType;

typedef uint8 Icu_Ipw_ChannelType;

/**
* @brief      IP type used to implement a Icu channel
*/
typedef uint8 Icu_ChannelIpType;


/**
* @brief      Icu channel high level configuration structure
*/
typedef struct
{
    /** @brief The IP used to implement this specific Icu channel */
    Icu_ChannelIpType nChannelIp;
    /** @brief Index in the IP specific configuration table */
    uint8 u8IdxChannelConfig;
} Icu_IpChannelConfigType;


/**
* @brief      Combined IP specific configuration structure
*/
typedef struct
{
    /** @brief Pointer to the structure containing Ecap configuration */
    Icu_Ecap_IpConfigType *pEcapIpConfig;
    /** @brief Pointer to the structure containing ExtIrq configuration */
    Icu_ExtIrq_IpConfigType *pExtIrqIpConfig;
    /** @brief Pointer to Array containing IP type and index in the IP configuration table
    for each Icu channel */
    Icu_IpChannelConfigType (*pIpChannelsConfig)[];
} Icu_IpConfigType;

/*==================================================================================================
*                                  GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                      FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif  /* ICU_IPW_TYPES_H */
/** @} */

