/**
*   @file    Can_PBcfg.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Can - module interface
*   @details Configuration Structures for PostBuild.
*
*   @addtogroup CAN_DRIVER
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : FLEXCAN
*   Dependencies         :
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifdef __cplusplus
extern "C"{
#endif

/**
*
* @page misra_violations MISRA-C:2004 violations
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and
* external) shall not rely
* on the significance of more than 31 characters. The used compilers use more than 31 chars for
* identifiers.
*
* @section [global]
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
* signifiance and case sensitivity are supported for external identifiers.
* The used compilers use more than 31 chars for identifiers.
*
* @section Can_PBcfg_c_REF_1
* Violates MISRA 2004 Advisory Rule 19.1,#include preceded by non preproc directives.
* This violation is not fixed since the inclusion of MemMap.h is as per Autosar requirement MEMMAP003.
*
* @section Can_PBcfg_c_REF_2
* Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
* There are different kinds of execution code sections.
*
* @section Can_PBcfg_c_REF_5
* Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer.
* This macro compute the address of any register by using the hardware ofsset of the controller. The address calculated as an unsigned int
* is passed to  a macro for initializing the pointer with that address. (ex: see REG_WRITE32 macro).
*
* @section Can_PBcfg_c_REF_4
* Violates MISRA 2004 Required Rule 8.10, external ... could be made static
* The respective code could not be made static because of layers architecture design of the driver.
*
* @section Can_PBcfg_c_REF_6
* Violates MISRA 2004 Required Rule 8.8, external object should be declared in one and only one file
*
*/

/*
   (CAN078) The code file structure shall not be defined within this specification completely.
            At this point it shall be pointed out that the code-file structure shall include the following file named: Can_PBcfg.c.
            This file shall contain all post-build time configurable parameters.
   (CAN221) VariantPB: (Mix of precompile and Post Build multiple selectable configurable configurations.
*/
/**
* @file           Can_PBcfg.c
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Can.h"
#include "Can_IPW.h"


/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/*
* @file           Can_PBcfg.c
*/
#define CAN_VENDOR_ID_PBCFG_C                    212
#define CAN_MODULE_ID_PBCFG_C                    80
#define CAN_AR_RELEASE_MAJOR_VERSION_PBCFG_C     4
#define CAN_AR_RELEASE_MINOR_VERSION_PBCFG_C     4
#define CAN_AR_RELEASE_REVISION_VERSION_PBCFG_C  0
#define CAN_SW_MAJOR_VERSION_PBCFG_C             1
#define CAN_SW_MINOR_VERSION_PBCFG_C             1
#define CAN_SW_PATCH_VERSION_PBCFG_C             15

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/* Check if current file and Can.h header file are of the same vendor */
#if (CAN_VENDOR_ID_PBCFG_C != CAN_VENDOR_ID)
#error "Can_PBcfg.c and Can.h have different vendor ids"
#endif
/* Check if current file and Can.h header file are of the same module */
#if (CAN_MODULE_ID_PBCFG_C != CAN_MODULE_ID)
#error "Can_PBcfg.c and Can.h have different module ids"
#endif
/* Check if current file and Can.h header file are of the same Autosar version */
#if ((CAN_AR_RELEASE_MAJOR_VERSION_PBCFG_C != CAN_AR_RELEASE_MAJOR_VERSION) || \
     (CAN_AR_RELEASE_MINOR_VERSION_PBCFG_C != CAN_AR_RELEASE_MINOR_VERSION) || \
     (CAN_AR_RELEASE_REVISION_VERSION_PBCFG_C != CAN_AR_RELEASE_REVISION_VERSION))
  #error "AutoSar Version Numbers of Can_PBcfg.c and Can.h are different"
#endif
/* Check if current file and Can.h header file are of the same Software version */
#if ((CAN_SW_MAJOR_VERSION_PBCFG_C != CAN_SW_MAJOR_VERSION) || \
     (CAN_SW_MINOR_VERSION_PBCFG_C != CAN_SW_MINOR_VERSION) || \
     (CAN_SW_PATCH_VERSION_PBCFG_C != CAN_SW_PATCH_VERSION))
       #error "Software Version Numbers of Can_PBcfg.c and Can.h are different"
#endif

/* Check if current file and Can_IPW header file are of the same vendor */
#if (CAN_VENDOR_ID_PBCFG_C  != CAN_IPW_VENDOR_ID_H)
#error "Can_IPW.h and Can_PBcfg.c have different vendor ids"
#endif
/* Check if current file and Can_IPW.h header file are of the same module */
#if (CAN_MODULE_ID_PBCFG_C != CAN_IPW_MODULE_ID_H)
#error "Can_IPW.h and Can_PBcfg.c have different module ids"
#endif
/* Check if current file and CAN_IPW header file are of the same Autosar version */
#if ((CAN_AR_RELEASE_MAJOR_VERSION_PBCFG_C != CAN_IPW_AR_RELEASE_MAJOR_VERSION_H) || \
     (CAN_AR_RELEASE_MINOR_VERSION_PBCFG_C != CAN_IPW_AR_RELEASE_MINOR_VERSION_H) || \
     (CAN_AR_RELEASE_REVISION_VERSION_PBCFG_C != CAN_IPW_AR_RELEASE_REVISION_VERSION_H))
  #error "AutoSar Version Numbers of Can_PBcfg.c and Can_IPW.h are different"
#endif
/* Check if current file and CAN_IPW header file are of the same Software version */
#if ((CAN_SW_MAJOR_VERSION_PBCFG_C != CAN_IPW_SW_MAJOR_VERSION_H) || \
     (CAN_SW_MINOR_VERSION_PBCFG_C != CAN_IPW_SW_MINOR_VERSION_H) || \
     (CAN_SW_PATCH_VERSION_PBCFG_C != CAN_IPW_SW_PATCH_VERSION_H))
       #error "Software Version Numbers of Can_PBcfg.c and Can_IPW.h are different"
#endif

/*==================================================================================================
*                                   GLOBAL FUNCTION PROTOTYPES
==================================================================================================*/
#define CAN_START_SEC_CONFIG_DATA_UNSPECIFIED
/* @violates @ref Can_PBcfg_c_REF_2 MISRA 2004 Rule 19.15, Repeated include file MemMap.h  */
#include "Can_MemMap.h"
/* Check if current file and Can_MemMap.h header file are of the same version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if ((CAN_AR_RELEASE_MAJOR_VERSION_PBCFG_C != CAN_MEMMAP_AR_RELEASE_MAJOR_VERSION) || \
         (CAN_AR_RELEASE_MINOR_VERSION_PBCFG_C != CAN_MEMMAP_AR_RELEASE_MINOR_VERSION))
        #error "AutoSar Version Numbers of Can_PBcfg.c and Can_MemMap.h are different"
    #endif
#endif
/**
@brief    Prototype of User Notifications
*/


extern void Can6_Err_Indi(uint8 can_index, uint32 can_err_sta);
extern void Can6_FD_Err_Indi(uint8 can_index, uint32 can_err_sta);
extern void CAN5_Err_Indi(uint8 can_index, uint32 can_err_sta);
extern void CAN5_FD_Err_Indi(uint8 can_index, uint32 can_err_sta);

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/


/* This macro defines the total of HOH configured */
#define CAN_MAXMBCOUNT_PB   18U

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/* golbal RX MB mask config when BCC is enable*/
#if CAN_BCC_SUPPORT_ENABLE == STD_ON
static const Can_IdType Can_FilterMasks0_PB[CAN_MAXFILTERCOUNT_0] =
{
};
#endif

#define NULL_VAL (uint16)0U



/**
*   @brief  Hardware Buffer Address of CanController_2
*/
    #define CAN_U32HWBUFFERADDR_0_0 (uint16)0x0480U
    #define CAN_U32HWBUFFERADDR_0_1 (uint16)0x0280U
    #define CAN_U32HWBUFFERADDR_0_2 (uint16)0x02c8U




/**
*   @brief  Hardware Buffer Address of CanController_6
*/


    #define CAN_U32HWBUFFERADDR_1_0 (uint16)0x0080U




/**
*   @brief  Hardware Buffer Address of CanController_3
*/


    #define CAN_U32HWBUFFERADDR_2_0 (uint16)0x0080U


    #define CAN_U32HWBUFFERADDR_2_1 (uint16)0x0090U

    #define CAN_U32HWBUFFERADDR_2_2 (uint16)0x00a0U

    #define CAN_U32HWBUFFERADDR_2_3 (uint16)0x00b0U




/**
*   @brief  Hardware Buffer Address of CanController_4
*/


    #define CAN_U32HWBUFFERADDR_3_0 (uint16)0x0080U



    #define CAN_U32HWBUFFERADDR_3_1 (uint16)0x0100U

    #define CAN_U32HWBUFFERADDR_3_2 (uint16)0x0110U

    #define CAN_U32HWBUFFERADDR_3_3 (uint16)0x0120U

    #define CAN_U32HWBUFFERADDR_3_4 (uint16)0x0130U




/**
*   @brief  Hardware Buffer Address of CanController_5
*/


    #define CAN_U32HWBUFFERADDR_4_0 (uint16)0x0080U

    #define CAN_U32HWBUFFERADDR_4_1 (uint16)0x00c8U

    #define CAN_U32HWBUFFERADDR_4_2 (uint16)0x0110U


/**
*   @brief  Hardware Filter of CanHardwareObject_0
*/
/*Mail Box individual mask*/
static const Can_HwFilterType Can_aHwFilter_Object0=
{
    (uint32)0x00000300U,
    (uint32)0x1e000000U
};
/**
*   @brief  Hardware Filter of CanHardwareObject_1
*/
/* Enhance FIFO */
static const Can_HwFilterType Can_aHwFilter_Object1[2U]=
{

    /* CanHardwareObject: STANDARD filter for FLEXCAN_E with scheme type MASK_FILTER_SCHEME*/
    {
        (uint32)0x00000610U,
        (uint32)0x000007ffU
    },
    /* CanHardwareObject: STANDARD filter for FLEXCAN_E with scheme type MASK_FILTER_SCHEME*/
    {
        (uint32)0x00000620U,
        (uint32)0x000007ffU
    },
};
/**
*   @brief  Hardware Filter of CanHardwareObject_2
*/
/*Mail Box individual mask*/
static const Can_HwFilterType Can_aHwFilter_Object2=
{
    (uint32)0x00000138U,
    (uint32)0x1fe00000U
};
/**
*   @brief  Hardware Filter of CanHardwareObject_3
*/
/* Legacy FIFO indivial filter mask*/
static const Can_HwFilterType Can_aHwFilter_Object3[8U]=
{
    {
        (uint32)0x00000148U,
        (uint32)0x000007ffU
    },
    {
        (uint32)0x00000149U,
        (uint32)0x000007ffU
    },
    {
        (uint32)0x0000014aU,
        (uint32)0x000007ffU
    },
    {
        (uint32)0x0000014bU,
        (uint32)0x000007ffU
    },
    {
        (uint32)0x0000014cU,
        (uint32)0x000007ffU
    },
    {
        (uint32)0x0000014dU,
        (uint32)0x000007ffU
    },
    {
        (uint32)0x0000014eU,
        (uint32)0x000007ffU
    },
    {
        (uint32)0x00000140U,
        (uint32)0x000007ffU
    }
};
/**
*   @brief  Hardware Filter of CanHardwareObject_4
*/
/* Enhance FIFO */
static const Can_HwFilterType Can_aHwFilter_Object4[2U]=
{

    /* CanHardwareObject: STANDARD filter for FLEXCAN_D with scheme type RANGE_FILTER_SCHEME*/
    {
        (uint32)0x40000528U,
        (uint32)0x00000522U
    },
    /* CanHardwareObject: STANDARD filter for FLEXCAN_D with scheme type RANGE_FILTER_SCHEME*/
    {
        (uint32)0x40000000U,
        (uint32)0x00000000U
    },
};
/**
*   @brief  Hardware Filter of CanHardwareObject_10
*/
/*Mail Box individual mask*/
static const Can_HwFilterType Can_aHwFilter_Object5=
{
    (uint32)0x00000000U,
    (uint32)0x1ffc0000U
};



/**
*   @brief  Can Hardware Object Config
*/
/* @violates @ref Can_PBcfg_c_REF_5 MISRA 2012 Required Rule 8.4*/
static const Can_MBConfigObjectType MessageBufferConfigs0_PB[CAN_MAXMBCOUNT_PB] =
{

    /* CanHardwareObject_0 of CanController_2*/
    {
        (Can_HwHandleType)0x0U, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)0U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_RECEIVE,
        /* Hardware Object ID */
        (Can_HwHandleType)0U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        /* MessageId */
        (Can_IdType)0x300U,
        /* Hardware Filter Count */
        (uint8)1U,
        /* Hw individual Filter Config */
        &Can_aHwFilter_Object0,
        /* Message Buffer is Rx normal */
        CAN_RX_MB,
        /* Buffer Index in Message buffer ram */
        (uint8)28U,
        /* Data Payload length */
        (uint8)64U,
        /* MainFunction RW period reference */
        (uint8)0xFFU,
        /* Message buffer address */
        CAN_U32HWBUFFERADDR_0_0,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)FALSE, /* CanHardwareObject_0 uses Interrupt */
    },

    /* CanHardwareObject_1 of CanController_6*/
    {
        (Can_HwHandleType)0x1U, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)1U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_RECEIVE,
        /* Hardware Object ID */
        (Can_HwHandleType)1U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        /* MessageId */
        (Can_IdType)0x0U,
        /* Hardware Filter Count */
        (uint8)2U,
        /* Hw individual Filter Config */
        Can_aHwFilter_Object1,
        /* Message Buffer is Enhance FIFO */
        CAN_RX_ENHANCE_FIFO,
        /* Buffer Index in Message buffer ram */
        (uint8)0xFFU,
        /* Data Payload length */
        (uint8)64U,
        /* MainFunction RW period reference */
        (uint8)CanMainFunctionRWPeriods_0,
        /* Message buffer address */
        NULL_VAL,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)TRUE, /* CanHardwareObject_1 uses Polling */
    },

    /* CanHardwareObject_2 of CanController_3*/
    {
        (Can_HwHandleType)0x2U, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)2U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_RECEIVE,
        /* Hardware Object ID */
        (Can_HwHandleType)2U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        /* MessageId */
        (Can_IdType)0x138U,
        /* Hardware Filter Count */
        (uint8)1U,
        /* Hw individual Filter Config */
        &Can_aHwFilter_Object2,
        /* Message Buffer is Rx normal */
        CAN_RX_MB,
        /* Buffer Index in Message buffer ram */
        (uint8)0U,
        /* Data Payload length */
        (uint8)8U,
        /* MainFunction RW period reference */
        (uint8)0xFFU,
        /* Message buffer address */
        CAN_U32HWBUFFERADDR_2_0,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)FALSE, /* CanHardwareObject_2 uses Interrupt */
    },

    /* CanHardwareObject_3 of CanController_4*/
    {
        (Can_HwHandleType)0x3U, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)3U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_RECEIVE,
        /* Hardware Object ID */
        (Can_HwHandleType)3U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        (Can_IdType)0x0U,/* MessageId */
        /* Hardware Filter Count */
        (uint8)8U,
        /* Hw indivial Filter Config */
        Can_aHwFilter_Object3,
        /* Message Buffer is Legacy FIFO */
        CAN_RX_LEGACY_FIFO,
        /* Buffer Index in Message buffer ram */
        (uint8)0U,
        /* Data Payload length */
        (uint8)8U,
        /* MainFunction RW period reference */
        (uint8)CanMainFunctionRWPeriods_0,
        /* Message buffer address */
        CAN_U32HWBUFFERADDR_3_0,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)TRUE, /* CanHardwareObject_3 uses Polling */
    },

    /* CanHardwareObject_4 of CanController_5*/
    {
        (Can_HwHandleType)0x4U, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)4U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_RECEIVE,
        /* Hardware Object ID */
        (Can_HwHandleType)4U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        /* MessageId */
        (Can_IdType)0x0U,
        /* Hardware Filter Count */
        (uint8)2U,
        /* Hw individual Filter Config */
        Can_aHwFilter_Object4,
        /* Message Buffer is Enhance FIFO */
        CAN_RX_ENHANCE_FIFO,
        /* Buffer Index in Message buffer ram */
        (uint8)0xFFU,
        /* Data Payload length */
        (uint8)64U,
        /* MainFunction RW period reference */
        (uint8)0xFFU,
        /* Message buffer address */
        NULL_VAL,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)FALSE, /* CanHardwareObject_4 uses Interrupt */
    },

    /* CanHardwareObject_10 of CanController_5*/
    {
        (Can_HwHandleType)0x4U, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)4U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_RECEIVE,
        /* Hardware Object ID */
        (Can_HwHandleType)5U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        /* MessageId */
        (Can_IdType)0x0U,
        /* Hardware Filter Count */
        (uint8)1U,
        /* Hw individual Filter Config */
        &Can_aHwFilter_Object5,
        /* Message Buffer is Rx normal */
        CAN_RX_MB,
        /* Buffer Index in Message buffer ram */
        (uint8)0U,
        /* Data Payload length */
        (uint8)64U,
        /* MainFunction RW period reference */
        (uint8)0xFFU,
        /* Message buffer address */
        CAN_U32HWBUFFERADDR_4_0,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)FALSE, /* CanHardwareObject_10 uses Interrupt */
    },

    /* CanHardwareObject_5 TX_MB_Index_0 of CanController_2*/
    {
        (Can_HwHandleType)CAN_MAXMASKCOUNT, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)0U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_TRANSMIT,
        /* Hardware Object ID */
        (Can_HwHandleType)6U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        /* MessageId */
        (Can_IdType)0x0U,
        /* Hardware Filter Count */
        (uint8)0U,
        /* Hw Filter Config */
        NULL_PTR,
        /* Message Buffer is Tx normal */
        CAN_TX_MB,
        /* Buffer Index in Message buffer ram */
        (uint8)21U,
        /* Data Payload length */
        (uint8)64U,
        /* MainFunction RW period reference */
        (uint8)0xFFU,
        /* Message buffer address */
        CAN_U32HWBUFFERADDR_0_1,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)FALSE, /* CanHardwareObject_5 uses Interrupt */
    },
    /* CanHardwareObject_5 TX_MB_Index_1 of CanController_2*/
    {
        (Can_HwHandleType)CAN_MAXMASKCOUNT, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)0U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_TRANSMIT,
        /* Hardware Object ID */
        (Can_HwHandleType)6U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        /* MessageId */
        (Can_IdType)0x0U,
        /* Hardware Filter Count */
        (uint8)0U,
        /* Hw Filter Config */
        NULL_PTR,
        /* Message Buffer is Tx normal */
        CAN_TX_MB,
        /* Buffer Index in Message buffer ram */
        (uint8)22U,
        /* Data Payload length */
        (uint8)64U,
        /* MainFunction RW period reference */
        (uint8)0xFFU,
        /* Message buffer address */
        CAN_U32HWBUFFERADDR_0_2,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)FALSE, /* CanHardwareObject_5 uses Interrupt */
    },

    /* CanHardwareObject_6 TX_MB_Index_0 of CanController_6*/
    {
        (Can_HwHandleType)CAN_MAXMASKCOUNT, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)1U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_TRANSMIT,
        /* Hardware Object ID */
        (Can_HwHandleType)7U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        /* MessageId */
        (Can_IdType)0x0U,
        /* Hardware Filter Count */
        (uint8)0U,
        /* Hw Filter Config */
        NULL_PTR,
        /* Message Buffer is Tx normal */
        CAN_TX_MB,
        /* Buffer Index in Message buffer ram */
        (uint8)0U,
        /* Data Payload length */
        (uint8)64U,
        /* MainFunction RW period reference */
        (uint8)CanMainFunctionRWPeriods_0,
        /* Message buffer address */
        CAN_U32HWBUFFERADDR_1_0,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)TRUE, /* CanHardwareObject_6 uses Polling */
    },

    /* CanHardwareObject_7 TX_MB_Index_0 of CanController_3*/
    {
        (Can_HwHandleType)CAN_MAXMASKCOUNT, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)2U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_TRANSMIT,
        /* Hardware Object ID */
        (Can_HwHandleType)8U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        /* MessageId */
        (Can_IdType)0x0U,
        /* Hardware Filter Count */
        (uint8)0U,
        /* Hw Filter Config */
        NULL_PTR,
        /* Message Buffer is Tx normal */
        CAN_TX_MB,
        /* Buffer Index in Message buffer ram */
        (uint8)1U,
        /* Data Payload length */
        (uint8)8U,
        /* MainFunction RW period reference */
        (uint8)0xFFU,
        /* Message buffer address */
        CAN_U32HWBUFFERADDR_2_1,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)FALSE, /* CanHardwareObject_7 uses Interrupt */
    },
    /* CanHardwareObject_7 TX_MB_Index_1 of CanController_3*/
    {
        (Can_HwHandleType)CAN_MAXMASKCOUNT, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)2U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_TRANSMIT,
        /* Hardware Object ID */
        (Can_HwHandleType)8U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        /* MessageId */
        (Can_IdType)0x0U,
        /* Hardware Filter Count */
        (uint8)0U,
        /* Hw Filter Config */
        NULL_PTR,
        /* Message Buffer is Tx normal */
        CAN_TX_MB,
        /* Buffer Index in Message buffer ram */
        (uint8)2U,
        /* Data Payload length */
        (uint8)8U,
        /* MainFunction RW period reference */
        (uint8)0xFFU,
        /* Message buffer address */
        CAN_U32HWBUFFERADDR_2_2,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)FALSE, /* CanHardwareObject_7 uses Interrupt */
    },
    /* CanHardwareObject_7 TX_MB_Index_2 of CanController_3*/
    {
        (Can_HwHandleType)CAN_MAXMASKCOUNT, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)2U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_TRANSMIT,
        /* Hardware Object ID */
        (Can_HwHandleType)8U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        /* MessageId */
        (Can_IdType)0x0U,
        /* Hardware Filter Count */
        (uint8)0U,
        /* Hw Filter Config */
        NULL_PTR,
        /* Message Buffer is Tx normal */
        CAN_TX_MB,
        /* Buffer Index in Message buffer ram */
        (uint8)3U,
        /* Data Payload length */
        (uint8)8U,
        /* MainFunction RW period reference */
        (uint8)0xFFU,
        /* Message buffer address */
        CAN_U32HWBUFFERADDR_2_3,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)FALSE, /* CanHardwareObject_7 uses Interrupt */
    },

    /* CanHardwareObject_8 TX_MB_Index_0 of CanController_4*/
    {
        (Can_HwHandleType)CAN_MAXMASKCOUNT, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)3U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_TRANSMIT,
        /* Hardware Object ID */
        (Can_HwHandleType)9U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        /* MessageId */
        (Can_IdType)0x0U,
        /* Hardware Filter Count */
        (uint8)0U,
        /* Hw Filter Config */
        NULL_PTR,
        /* Message Buffer is Tx normal */
        CAN_TX_MB,
        /* Buffer Index in Message buffer ram */
        (uint8)8U,
        /* Data Payload length */
        (uint8)8U,
        /* MainFunction RW period reference */
        (uint8)CanMainFunctionRWPeriods_0,
        /* Message buffer address */
        CAN_U32HWBUFFERADDR_3_1,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)TRUE, /* CanHardwareObject_8 uses Polling */
    },
    /* CanHardwareObject_8 TX_MB_Index_1 of CanController_4*/
    {
        (Can_HwHandleType)CAN_MAXMASKCOUNT, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)3U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_TRANSMIT,
        /* Hardware Object ID */
        (Can_HwHandleType)9U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        /* MessageId */
        (Can_IdType)0x0U,
        /* Hardware Filter Count */
        (uint8)0U,
        /* Hw Filter Config */
        NULL_PTR,
        /* Message Buffer is Tx normal */
        CAN_TX_MB,
        /* Buffer Index in Message buffer ram */
        (uint8)9U,
        /* Data Payload length */
        (uint8)8U,
        /* MainFunction RW period reference */
        (uint8)CanMainFunctionRWPeriods_0,
        /* Message buffer address */
        CAN_U32HWBUFFERADDR_3_2,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)TRUE, /* CanHardwareObject_8 uses Polling */
    },
    /* CanHardwareObject_8 TX_MB_Index_2 of CanController_4*/
    {
        (Can_HwHandleType)CAN_MAXMASKCOUNT, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)3U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_TRANSMIT,
        /* Hardware Object ID */
        (Can_HwHandleType)9U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        /* MessageId */
        (Can_IdType)0x0U,
        /* Hardware Filter Count */
        (uint8)0U,
        /* Hw Filter Config */
        NULL_PTR,
        /* Message Buffer is Tx normal */
        CAN_TX_MB,
        /* Buffer Index in Message buffer ram */
        (uint8)10U,
        /* Data Payload length */
        (uint8)8U,
        /* MainFunction RW period reference */
        (uint8)CanMainFunctionRWPeriods_0,
        /* Message buffer address */
        CAN_U32HWBUFFERADDR_3_3,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)TRUE, /* CanHardwareObject_8 uses Polling */
    },
    /* CanHardwareObject_8 TX_MB_Index_3 of CanController_4*/
    {
        (Can_HwHandleType)CAN_MAXMASKCOUNT, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)3U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_TRANSMIT,
        /* Hardware Object ID */
        (Can_HwHandleType)9U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        /* MessageId */
        (Can_IdType)0x0U,
        /* Hardware Filter Count */
        (uint8)0U,
        /* Hw Filter Config */
        NULL_PTR,
        /* Message Buffer is Tx normal */
        CAN_TX_MB,
        /* Buffer Index in Message buffer ram */
        (uint8)11U,
        /* Data Payload length */
        (uint8)8U,
        /* MainFunction RW period reference */
        (uint8)CanMainFunctionRWPeriods_0,
        /* Message buffer address */
        CAN_U32HWBUFFERADDR_3_4,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)TRUE, /* CanHardwareObject_8 uses Polling */
    },

    /* CanHardwareObject_9 TX_MB_Index_0 of CanController_5*/
    {
        (Can_HwHandleType)CAN_MAXMASKCOUNT, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)4U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_TRANSMIT,
        /* Hardware Object ID */
        (Can_HwHandleType)10U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        /* MessageId */
        (Can_IdType)0x0U,
        /* Hardware Filter Count */
        (uint8)0U,
        /* Hw Filter Config */
        NULL_PTR,
        /* Message Buffer is Tx normal */
        CAN_TX_MB,
        /* Buffer Index in Message buffer ram */
        (uint8)1U,
        /* Data Payload length */
        (uint8)64U,
        /* MainFunction RW period reference */
        (uint8)0xFFU,
        /* Message buffer address */
        CAN_U32HWBUFFERADDR_4_1,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)FALSE, /* CanHardwareObject_9 uses Interrupt */
    },
    /* CanHardwareObject_9 TX_MB_Index_1 of CanController_5*/
    {
        (Can_HwHandleType)CAN_MAXMASKCOUNT, /* uIdMaskIndex */
        /* ControllerId  - based on the order from CanController list */
        (uint8)4U,
        /* ID Message type */
        CAN_STANDARD,
        /* Hardware Object handle type */
        CAN_TRANSMIT,
        /* Hardware Object ID */
        (Can_HwHandleType)10U,
        /* Padding value */
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        (uint8)0U,
        #endif
        /* MessageId */
        (Can_IdType)0x0U,
        /* Hardware Filter Count */
        (uint8)0U,
        /* Hw Filter Config */
        NULL_PTR,
        /* Message Buffer is Tx normal */
        CAN_TX_MB,
        /* Buffer Index in Message buffer ram */
        (uint8)2U,
        /* Data Payload length */
        (uint8)64U,
        /* MainFunction RW period reference */
        (uint8)0xFFU,
        /* Message buffer address */
        CAN_U32HWBUFFERADDR_4_2,
        #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
        /* The parameter is used to detect the MB which run with trigger transmit feature */
        (boolean)FALSE,
        #endif
        /* Object uses polling */
        /* The parameter is used to detect the MB which is use Polling or Interrupt */
        (boolean)FALSE, /* CanHardwareObject_9 uses Interrupt */
    },
};

/*==================================================================================================*/
/**
* @brief          Configuration of FlexCan controller
* @details        Configuration of FlexCan controller
*
*/
/**
*   @brief  Can Baudrate Config of CanController_2
*/

/*
=================================================
Clock Size = 8.0E7 Hz  - Clock from BUS.
=================================================
*/
/* Configuration for CanController_ID_0 == FLEXCAN_A */
static const Can_BaudrateConfigType Can_aBaudrateConfig_Ctrl0[1U]=
{
    {
        /*Can_bEnhanceCBTEnable*/
        (boolean)FALSE,
        /* Tx Bit Rate Switch */
        (boolean)TRUE,
        /* FD enable */
        (boolean)TRUE,
        /* Nominal bit rate */
        {
            (uint16)500U,     /*500.0kbps baud rate */
            (uint8)0U,       /*PropSeg-1*/
            (uint8)5U,       /*Seg1 -1*/
            (uint8)1U,       /*Seg2 -1*/
            (uint16)15U,      /*Prescaller -1*/
            (uint8)2U       /*SJWN-1*/
        },
        /* Tx Arbitration Start delay */
        (uint8)12U,
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        /* Data bit rate */
        {
            (uint16)2000U,      /*2000.0kbps baud rate */
            (uint8)1U,        /*PropSeg*/
            (uint8)5U,       /*Seg1 -1*/
            (uint8)1U,       /*Seg2 -1*/
            (uint16)3U,       /*Prescaller -1 */
            (uint8)2U       /*RJW-1 */
        },

        /* Tranceiver Delay Enable */
        (boolean)TRUE,
        /* Tranceiver Delay Compensation Offset */
        (uint8)16U

        , (uint32)(
        #if (CAN_CONTROLLER_FD_ISO_CANFD == STD_ON)
        (uint32)((uint32)1U<<FLEXCAN_FD_CTRL2_ISOCANFD_SHIFT_U32)
        #endif
        #if (CAN_CONTROLLER_FD_PREXCEN == STD_ON)
        | (uint32)((uint32)1U<<FLEXCAN_FD_CTRL2_PREXCEN_SHIFT_U32)
        #endif
        #if (CAN_CONTROLLER_FD_EDFLTDIS == STD_ON)
        | (uint32)((uint32)0U<<FLEXCAN_FD_CTRL2_EDFLTDIS_SHIFT_U32)
        #endif
        )
        #endif
    #if (CAN_SET_BAUDRATE_API == STD_ON)
    ,(uint16)0
    #endif
    }
};
/**
*   @brief  Can Baudrate Config of CanController_6
*/

/*
=================================================
Clock Size = 8.0E7 Hz  - Clock from BUS.
=================================================
*/
/* Configuration for CanController_ID_1 == FLEXCAN_E */
static const Can_BaudrateConfigType Can_aBaudrateConfig_Ctrl1[1U]=
{
    {
        /*Can_bEnhanceCBTEnable*/
        (boolean)FALSE,
        /* Tx Bit Rate Switch */
        (boolean)TRUE,
        /* FD enable */
        (boolean)TRUE,
        /* Nominal bit rate */
        {
            (uint16)500U,     /*500.0kbps baud rate */
            (uint8)0U,       /*PropSeg-1*/
            (uint8)5U,       /*Seg1 -1*/
            (uint8)1U,       /*Seg2 -1*/
            (uint16)15U,      /*Prescaller -1*/
            (uint8)2U       /*SJWN-1*/
        },
        /* Tx Arbitration Start delay */
        (uint8)12U,
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        /* Data bit rate */
        {
            (uint16)2000U,      /*2000.0kbps baud rate */
            (uint8)1U,        /*PropSeg*/
            (uint8)5U,       /*Seg1 -1*/
            (uint8)1U,       /*Seg2 -1*/
            (uint16)3U,       /*Prescaller -1 */
            (uint8)2U       /*RJW-1 */
        },

        /* Tranceiver Delay Enable */
        (boolean)TRUE,
        /* Tranceiver Delay Compensation Offset */
        (uint8)16U

        , (uint32)(
        #if (CAN_CONTROLLER_FD_ISO_CANFD == STD_ON)
        (uint32)((uint32)1U<<FLEXCAN_FD_CTRL2_ISOCANFD_SHIFT_U32)
        #endif
        #if (CAN_CONTROLLER_FD_PREXCEN == STD_ON)
        | (uint32)((uint32)1U<<FLEXCAN_FD_CTRL2_PREXCEN_SHIFT_U32)
        #endif
        #if (CAN_CONTROLLER_FD_EDFLTDIS == STD_ON)
        | (uint32)((uint32)0U<<FLEXCAN_FD_CTRL2_EDFLTDIS_SHIFT_U32)
        #endif
        )
        #endif
    #if (CAN_SET_BAUDRATE_API == STD_ON)
    ,(uint16)0
    #endif
    }
};
/**
*   @brief  Can Baudrate Config of CanController_3
*/

/*
=================================================
Clock Size = 8.0E7 Hz  - Clock from BUS.
=================================================
*/
/* Configuration for CanController_ID_2 == FLEXCAN_B */
static const Can_BaudrateConfigType Can_aBaudrateConfig_Ctrl2[1U]=
{
    {
        /*Can_bEnhanceCBTEnable*/
        (boolean)FALSE,
        /* Tx Bit Rate Switch */
        (boolean)FALSE,
        /* FD enable */
        (boolean)FALSE,
        /* Nominal bit rate */
        {
            (uint16)500U,     /*500.0kbps baud rate */
            (uint8)0U,       /*PropSeg-1*/
            (uint8)5U,       /*Seg1 -1*/
            (uint8)1U,       /*Seg2 -1*/
            (uint16)15U,      /*Prescaller -1*/
            (uint8)2U       /*SJWN-1*/
        },
        /* Tx Arbitration Start delay */
        (uint8)12U,
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        /* Data bit rate */
        {
        (uint16)0U,
        (uint8)0U,
        (uint8)0U,
        (uint8)0U,
        (uint16)0U,
        (uint8)0U
        },

        (boolean)FALSE,
        (uint8)0U

        , (uint32)0U
        #endif
    #if (CAN_SET_BAUDRATE_API == STD_ON)
    ,(uint16)0
    #endif
    }
};
/**
*   @brief  Can Baudrate Config of CanController_4
*/

/*
=================================================
Clock Size = 8.0E7 Hz  - Clock from BUS.
=================================================
*/
/* Configuration for CanController_ID_3 == FLEXCAN_C */
static const Can_BaudrateConfigType Can_aBaudrateConfig_Ctrl3[1U]=
{
    {
        /*Can_bEnhanceCBTEnable*/
        (boolean)FALSE,
        /* Tx Bit Rate Switch */
        (boolean)FALSE,
        /* FD enable */
        (boolean)FALSE,
        /* Nominal bit rate */
        {
            (uint16)500U,     /*500.0kbps baud rate */
            (uint8)0U,       /*PropSeg-1*/
            (uint8)5U,       /*Seg1 -1*/
            (uint8)1U,       /*Seg2 -1*/
            (uint16)15U,      /*Prescaller -1*/
            (uint8)2U       /*SJWN-1*/
        },
        /* Tx Arbitration Start delay */
        (uint8)12U,
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        /* Data bit rate */
        {
        (uint16)0U,
        (uint8)0U,
        (uint8)0U,
        (uint8)0U,
        (uint16)0U,
        (uint8)0U
        },

        (boolean)FALSE,
        (uint8)0U

        , (uint32)0U
        #endif
    #if (CAN_SET_BAUDRATE_API == STD_ON)
    ,(uint16)0
    #endif
    }
};
/**
*   @brief  Can Baudrate Config of CanController_5
*/

/*
=================================================
Clock Size = 8.0E7 Hz  - Clock from BUS.
=================================================
*/
/* Configuration for CanController_ID_4 == FLEXCAN_D */
static const Can_BaudrateConfigType Can_aBaudrateConfig_Ctrl4[2U]=
{
    {
        /*Can_bEnhanceCBTEnable*/
        (boolean)FALSE,
        /* Tx Bit Rate Switch */
        (boolean)TRUE,
        /* FD enable */
        (boolean)TRUE,
        /* Nominal bit rate */
        {
            (uint16)500U,     /*500.0kbps baud rate */
            (uint8)0U,       /*PropSeg-1*/
            (uint8)5U,       /*Seg1 -1*/
            (uint8)1U,       /*Seg2 -1*/
            (uint16)15U,      /*Prescaller -1*/
            (uint8)2U       /*SJWN-1*/
        },
        /* Tx Arbitration Start delay */
        (uint8)12U,
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        /* Data bit rate */
        {
            (uint16)2000U,      /*2000.0kbps baud rate */
            (uint8)1U,        /*PropSeg*/
            (uint8)5U,       /*Seg1 -1*/
            (uint8)1U,       /*Seg2 -1*/
            (uint16)3U,       /*Prescaller -1 */
            (uint8)2U       /*RJW-1 */
        },

        /* Tranceiver Delay Enable */
        (boolean)TRUE,
        /* Tranceiver Delay Compensation Offset */
        (uint8)16U

        , (uint32)(
        #if (CAN_CONTROLLER_FD_ISO_CANFD == STD_ON)
        (uint32)((uint32)1U<<FLEXCAN_FD_CTRL2_ISOCANFD_SHIFT_U32)
        #endif
        #if (CAN_CONTROLLER_FD_PREXCEN == STD_ON)
        | (uint32)((uint32)1U<<FLEXCAN_FD_CTRL2_PREXCEN_SHIFT_U32)
        #endif
        #if (CAN_CONTROLLER_FD_EDFLTDIS == STD_ON)
        | (uint32)((uint32)0U<<FLEXCAN_FD_CTRL2_EDFLTDIS_SHIFT_U32)
        #endif
        )
        #endif
    #if (CAN_SET_BAUDRATE_API == STD_ON)
    ,(uint16)0
    #endif
    },
    {
        /*Can_bEnhanceCBTEnable*/
        (boolean)TRUE,
        /* Tx Bit Rate Switch */
        (boolean)TRUE,
        /* FD enable */
        (boolean)TRUE,
        /* Nominal bit rate */
        {
            (uint16)500U,     /*500.0kbps baud rate */
            (uint8)62U,       /*PropSeg-1*/
            (uint8)63U,       /*Seg1 -1*/
            (uint8)31U,       /*Seg2 -1*/
            (uint16)0U,      /*Prescaller -1*/
            (uint8)31U       /*SJWN-1*/
        },
        /* Tx Arbitration Start delay */
        (uint8)12U,
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        /* Data bit rate */
        {
            (uint16)2000U,      /*2000.0kbps baud rate */
            (uint8)15U,        /*PropSeg*/
            (uint8)15U,       /*Seg1 -1*/
            (uint8)7U,       /*Seg2 -1*/
            (uint16)0U,       /*Prescaller -1 */
            (uint8)7U       /*RJW-1 */
        },

        /* Tranceiver Delay Enable */
        (boolean)TRUE,
        /* Tranceiver Delay Compensation Offset */
        (uint8)16U

        , (uint32)(
        #if (CAN_CONTROLLER_FD_ISO_CANFD == STD_ON)
        (uint32)((uint32)1U<<FLEXCAN_FD_CTRL2_ISOCANFD_SHIFT_U32)
        #endif
        #if (CAN_CONTROLLER_FD_PREXCEN == STD_ON)
        | (uint32)((uint32)1U<<FLEXCAN_FD_CTRL2_PREXCEN_SHIFT_U32)
        #endif
        #if (CAN_CONTROLLER_FD_EDFLTDIS == STD_ON)
        | (uint32)((uint32)0U<<FLEXCAN_FD_CTRL2_EDFLTDIS_SHIFT_U32)
        #endif
        )
        #endif
    #if (CAN_SET_BAUDRATE_API == STD_ON)
    ,(uint16)1
    #endif
    }
};
/*==================================================================================================*/
/**
* @brief          Description of individual FlexCan controllers on chip
* @details        Description of individual FlexCan controllers on chip
*
*/
static const Can_ControlerDescriptorType ControlerDescriptors0_PB[CAN_MAXCONTROLLERCOUNT_0] =
{
    /* ControlerDescriptor of CanController_ID_0 == FLEXCAN_A*/
    {
        /* No. of Message Buffers for current controller - u8MaxMBCount */
        (uint8)29U,
        /* No. of BaudRate configured for current controller - u8MaxBaudRateCount */
        (uint8)1U,
        /* Default BaudRate configured for current controller - u8DefaultBaudRateIndex */
        (uint8)0U,
        /* pControllerBaudrateConfigsPtr - pControllerBaudrateConfigsPtr*/
        Can_aBaudrateConfig_Ctrl0,
        #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
        /* --- Default values when Legacy FIFO is not available --- */
        /* Global mask of Legacy FIFO */
        (uint32)0xFFFFFFFFU,
        /* Number of MBs used by Rx Fifo  */
        (uint8)0U,
        /* ID Acceptance Mode */
        CAN_LEGACY_FIFO_FORMAT_A,
        /* Legacy FIFO Warning Notification */
        NULL_PTR,
        /* Legacy FIFO Overflow Notification */
        NULL_PTR,
        (uint16)0U, /* First HRH used for RX FIFO */
        #endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */
        #if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
        NULL_PTR,
        #endif
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        /* Message Buffer Data Size for three RAM regions */
        (uint32)(
                  /* Exist FD */
                  /* CanSpecifiedRAMBlockSize */
                  ((uint32)CAN_16_BYTES_PAYLOAD_U32 << (uint32)FLEXCAN_MBDSR0_OFFSET_U8) |
                  ((uint32)CAN_64_BYTES_PAYLOAD_U32 << (uint32)FLEXCAN_MBDSR1_OFFSET_U8) |
                  ((uint32)CAN_64_BYTES_PAYLOAD_U32 << (uint32)FLEXCAN_MBDSR2_OFFSET_U8)
                ),
        #endif
        /* ===== Controller Options ===== -  u32Options*/
        (uint32)(
                    /* RX  Legacy Fifo Disabled */
                    /* RX Enhance Rx Fifo Disabled */
                    /* Error Notification disable */
                    CAN_CONTROLLERCONFIG_RXINT_EN_U32 | /* There is At least one interrupt HRH */
                    CAN_CONTROLLERCONFIG_TXINT_EN_U32 | /* There is At least one interrupt HTH */
                    0U
                )
    }, /* ControlerDescriptors CanController_0 end */

    /* ControlerDescriptor of CanController_ID_1 == FLEXCAN_E*/
    {
        /* No. of Message Buffers for current controller - u8MaxMBCount */
        (uint8)1U,
        /* No. of BaudRate configured for current controller - u8MaxBaudRateCount */
        (uint8)1U,
        /* Default BaudRate configured for current controller - u8DefaultBaudRateIndex */
        (uint8)0U,
        /* pControllerBaudrateConfigsPtr - pControllerBaudrateConfigsPtr*/
        Can_aBaudrateConfig_Ctrl1,
        #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
        /* --- Default values when Legacy FIFO is not available --- */
        /* Global mask of Legacy FIFO */
        (uint32)0xFFFFFFFFU,
        /* Number of MBs used by Rx Fifo  */
        (uint8)0U,
        /* ID Acceptance Mode */
        CAN_LEGACY_FIFO_FORMAT_A,
        /* Legacy FIFO Warning Notification */
        NULL_PTR,
        /* Legacy FIFO Overflow Notification */
        NULL_PTR,
        (uint16)0U, /* First HRH used for RX FIFO */
        #endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */
        #if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
        NULL_PTR,
        #endif
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        /* Message Buffer Data Size for three RAM regions */
        (uint32)(
                  /* Exist FD */
                  /* CanUnifiedRAMBlockSize */
                  ((uint32)CAN_64_BYTES_PAYLOAD_U32 << (uint32)FLEXCAN_MBDSR0_OFFSET_U8) |
                  ((uint32)CAN_64_BYTES_PAYLOAD_U32 << (uint32)FLEXCAN_MBDSR1_OFFSET_U8) |
                  ((uint32)CAN_64_BYTES_PAYLOAD_U32 << (uint32)FLEXCAN_MBDSR2_OFFSET_U8)
                ),
        #endif
        /* ===== Controller Options ===== -  u32Options*/
        (uint32)(
                    /* RX  Legacy Fifo Disabled */
                    CAN_CONTROLLERCONFIG_ERFIFO_U32 | /* Enhance RX Fifo Enabled */
                    CAN_CONTROLLERCONFIG_ERR_EN_U32 | /* Error Notification enabled */
                    #if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
                    CAN_CONTROLLERCONFIG_ER_OVER_EN_U32 | /* Rx Fifo Overflow handling enabled */
                    #endif
                    /* Rx Interrupt was disabled */
                    /* Tx Interrupt was disabled */
                    0U
                )
    }, /* ControlerDescriptors CanController_1 end */

    /* ControlerDescriptor of CanController_ID_2 == FLEXCAN_B*/
    {
        /* No. of Message Buffers for current controller - u8MaxMBCount */
        (uint8)4U,
        /* No. of BaudRate configured for current controller - u8MaxBaudRateCount */
        (uint8)1U,
        /* Default BaudRate configured for current controller - u8DefaultBaudRateIndex */
        (uint8)0U,
        /* pControllerBaudrateConfigsPtr - pControllerBaudrateConfigsPtr*/
        Can_aBaudrateConfig_Ctrl2,
        #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
        /* --- Default values when Legacy FIFO is not available --- */
        /* Global mask of Legacy FIFO */
        (uint32)0xFFFFFFFFU,
        /* Number of MBs used by Rx Fifo  */
        (uint8)0U,
        /* ID Acceptance Mode */
        CAN_LEGACY_FIFO_FORMAT_A,
        /* Legacy FIFO Warning Notification */
        NULL_PTR,
        /* Legacy FIFO Overflow Notification */
        NULL_PTR,
        (uint16)0U, /* First HRH used for RX FIFO */
        #endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */
        #if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
        NULL_PTR,
        #endif
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        /* Message Buffer Data Size for three RAM regions */
        (uint32)(
                  0U
                ),
        #endif
        /* ===== Controller Options ===== -  u32Options*/
        (uint32)(
                    /* RX  Legacy Fifo Disabled */
                    /* RX Enhance Rx Fifo Disabled */
                    /* Error Notification disable */
                    CAN_CONTROLLERCONFIG_RXINT_EN_U32 | /* There is At least one interrupt HRH */
                    CAN_CONTROLLERCONFIG_TXINT_EN_U32 | /* There is At least one interrupt HTH */
                    0U
                )
    }, /* ControlerDescriptors CanController_2 end */

    /* ControlerDescriptor of CanController_ID_3 == FLEXCAN_C*/
    {
        /* No. of Message Buffers for current controller - u8MaxMBCount */
        (uint8)12U,
        /* No. of BaudRate configured for current controller - u8MaxBaudRateCount */
        (uint8)1U,
        /* Default BaudRate configured for current controller - u8DefaultBaudRateIndex */
        (uint8)0U,
        /* pControllerBaudrateConfigsPtr - pControllerBaudrateConfigsPtr*/
        Can_aBaudrateConfig_Ctrl3,
        #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)

        /* Global mask of Legacy FIFO */
        (uint32)0xc0000000U,
        /* Number of MBs used by Rx Fifo  */
        (uint8)8U,
        /* ID Acceptance Mode */
        CAN_LEGACY_FIFO_FORMAT_A,
        /* Legacy FIFO Warning Notification */
        NULL_PTR,
        /* Legacy FIFO Overflow Notification */
        NULL_PTR,
        (uint16)3U, /* First HRH used for RX FIFO */
        #endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */
        #if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
        NULL_PTR,
        #endif
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        /* Message Buffer Data Size for three RAM regions */
        (uint32)(
                  0U
                ),
        #endif
        /* ===== Controller Options ===== -  u32Options*/
        (uint32)(
                    CAN_CONTROLLERCONFIG_RXFIFO_U32 | /* Legacy RX Fifo Enabled */
                    /* RX Enhance Rx Fifo Disabled */
                    /* Error Notification disable */
                    #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
                    CAN_CONTROLLERCONFIG_OVER_EN_U32 | /* Rx Fifo Overflow handling enabled */
                    CAN_CONTROLLERCONFIG_WARN_EN_U32 | /* Rx Fifo Warning handling enabled */
                    #endif
                    /* Rx Interrupt was disabled */
                    /* Tx Interrupt was disabled */
                    0U
                )
    }, /* ControlerDescriptors CanController_3 end */

    /* ControlerDescriptor of CanController_ID_4 == FLEXCAN_D*/
    {
        /* No. of Message Buffers for current controller - u8MaxMBCount */
        (uint8)3U,
        /* No. of BaudRate configured for current controller - u8MaxBaudRateCount */
        (uint8)2U,
        /* Default BaudRate configured for current controller - u8DefaultBaudRateIndex */
        (uint8)0U,
        /* pControllerBaudrateConfigsPtr - pControllerBaudrateConfigsPtr*/
        Can_aBaudrateConfig_Ctrl4,
        #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
        /* --- Default values when Legacy FIFO is not available --- */
        /* Global mask of Legacy FIFO */
        (uint32)0xFFFFFFFFU,
        /* Number of MBs used by Rx Fifo  */
        (uint8)0U,
        /* ID Acceptance Mode */
        CAN_LEGACY_FIFO_FORMAT_A,
        /* Legacy FIFO Warning Notification */
        NULL_PTR,
        /* Legacy FIFO Overflow Notification */
        NULL_PTR,
        (uint16)0U, /* First HRH used for RX FIFO */
        #endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */
        #if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
        NULL_PTR,
        #endif
        #if (CAN_FD_MODE_ENABLE == STD_ON)
        /* Message Buffer Data Size for three RAM regions */
        (uint32)(
                  /* Exist FD */
                  /* CanUnifiedRAMBlockSize */
                  ((uint32)CAN_64_BYTES_PAYLOAD_U32 << (uint32)FLEXCAN_MBDSR0_OFFSET_U8) |
                  ((uint32)CAN_64_BYTES_PAYLOAD_U32 << (uint32)FLEXCAN_MBDSR1_OFFSET_U8) |
                  ((uint32)CAN_64_BYTES_PAYLOAD_U32 << (uint32)FLEXCAN_MBDSR2_OFFSET_U8)
                ),
        #endif
        /* ===== Controller Options ===== -  u32Options*/
        (uint32)(
                    /* RX  Legacy Fifo Disabled */
                    CAN_CONTROLLERCONFIG_ERFIFO_U32 | /* Enhance RX Fifo Enabled */
                    CAN_CONTROLLERCONFIG_ERR_EN_U32 | /* Error Notification enabled */
                    #if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
                    CAN_CONTROLLERCONFIG_ER_OVER_EN_U32 | /* Rx Fifo Overflow handling enabled */
                    #endif
                    CAN_CONTROLLERCONFIG_RXINT_EN_U32 | /* There is At least one interrupt HRH */
                    CAN_CONTROLLERCONFIG_TXINT_EN_U32 | /* There is At least one interrupt HTH */
                    0U
                )
    }
};

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
/*==================================================================================================*/
/**
* @brief          Top level structure containing all Can driver configurations
* @details        Top level structure containing all Can driver configurations
*
*/
/* @violates @ref Can_PBcfg_c_REF_4 Violates MISRA 2004 Required Rule 8.10*/
const Can_ConfigType Can_Config=
{
    #if CAN_BCC_SUPPORT_ENABLE == STD_ON
    Can_FilterMasks0_PB, /*  - pFilterMasks */
    #endif
    /* MessageBufferConfigContainer - MBConfigContainer */
    {
        MessageBufferConfigs0_PB, /* pMessageBufferConfigsPtr */
        (Can_HwHandleType)CAN_MAXMBCOUNT_PB, /* uMessageBufferConfigCount */
    },

    ControlerDescriptors0_PB, /* FlexCAN controller description - ControlerDescriptors*/

    /* The index of the first HTH configured */
    (Can_HwHandleType)6U
};
/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

#define CAN_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/* @violates @ref Can_PBcfg_c_REF_1 MISRA 2004  Rule 19.1, #include preceded by non preproc directives.*/
/* @violates @ref Can_PBcfg_c_REF_2 MISRA 2004 Rule 19.15, Repeated include file MemMap.h  */
#include "Can_MemMap.h"

#ifdef __cplusplus
}
#endif

/** @} */
