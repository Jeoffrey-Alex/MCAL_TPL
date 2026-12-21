//PRQA S 3332,3408 EOF
/**
 *   @file         Icu_PBCfg.c
 *   @implements   Icu_PBCfg.c_Artifact
 *   @version 1.0.0
 *
 *   @brief   AUTOSAR Icu - contains the data exported by the Icu module
 *   @details Contains the information that will be exported by the module, as requested by Autosar.
 *
 *   @addtogroup ICU_MODULE
 *   @{
 */
/*==================================================================================================
 *   Project              : AUTOSAR 4.4 MCAL
 *   Platform             : M57
 *   Peripheral           : Icu
 *   Dependencies         : none
 *
 *
 *   (c) Copyright 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
 *   All Rights Reserved.
 =================================================================================================*/
/*==================================================================================================
==================================================================================================*/
#ifdef __cplusplus
extern "C"{
#endif

 /*==================================================================================================
 *                                         INCLUDE FILES
 * 1) system and project includes
 * 2) needed interfaces from external units
 * 3) internal and external interfaces from this unit
 *================================================================================================*/
#include "Icu.h"
#include "Icu_Ipw.h"

#ifndef ICU_PRECOMPILE_SUPPORT
/*==================================================================================================
 *                              SOURCE FILE VERSION INFORMATION
 *================================================================================================*/

#define ICU_PBCFG_VENDOR_ID_C                   212
#define ICU_PBCFG_MODULE_ID_C                   122

#define ICU_PBCFG_AR_RELEASE_MAJOR_VERSION_C    4
#define ICU_PBCFG_AR_RELEASE_MINOR_VERSION_C    4
#define ICU_PBCFG_AR_RELEASE_REVISION_VERSION_C 0

#define ICU_PBCFG_SW_MAJOR_VERSION_C            1
#define ICU_PBCFG_SW_MINOR_VERSION_C            0
#define ICU_PBCFG_SW_PATCH_VERSION_C            3

/*==================================================================================================
 *                                      FILE VERSION CHECKS
 *================================================================================================*/

/* Check Icu_PBCfg.c against Icu.h file versions */
#if (ICU_PBCFG_VENDOR_ID_C != ICU_VENDOR_ID)
    #error "Icu_PBCfg.c and Icu.h have different vendor IDs"
#endif
#if (ICU_PBCFG_MODULE_ID_C != ICU_MODULE_ID)
    #error "Icu_PBCfg.c and Icu.h have different module IDs"
#endif

#if ((ICU_PBCFG_AR_RELEASE_MAJOR_VERSION_C != ICU_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_PBCFG_AR_RELEASE_MINOR_VERSION_C != ICU_AR_RELEASE_MINOR_VERSION) || \
     (ICU_PBCFG_AR_RELEASE_REVISION_VERSION_C != ICU_AR_RELEASE_REVISION_VERSION))
  #error "AutoSar Version Numbers of Icu_PBCfg.c and Icu.h are different"
#endif

#if ((ICU_PBCFG_SW_MAJOR_VERSION_C != ICU_SW_MAJOR_VERSION) || \
     (ICU_PBCFG_SW_MINOR_VERSION_C != ICU_SW_MINOR_VERSION) || \
     (ICU_PBCFG_SW_PATCH_VERSION_C != ICU_SW_PATCH_VERSION))
       #error "Software Version Numbers of Icu_PBCfg.c  and Icu.h are different"
#endif


/* Check Icu_PBCfg.c against Icu_Ipw.h file versions */
#if (ICU_PBCFG_VENDOR_ID_C != ICU_IPW_VENDOR_ID)
    #error "Icu_PBCfg.c and Icu_Ipw.h have different vendor IDs"
#endif
#if (ICU_PBCFG_MODULE_ID_C != ICU_IPW_MODULE_ID)
    #error "Icu_PBCfg.c and Icu_Ipw.h have different module IDs"
#endif

#if ((ICU_PBCFG_AR_RELEASE_MAJOR_VERSION_C != ICU_IPW_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_PBCFG_AR_RELEASE_MINOR_VERSION_C != ICU_IPW_AR_RELEASE_MINOR_VERSION) || \
     (ICU_PBCFG_AR_RELEASE_REVISION_VERSION_C != ICU_IPW_AR_RELEASE_REVISION_VERSION))
  #error "AutoSar Version Numbers of Icu_PBCfg.c and Icu_Ipw.h are different"
#endif

#if ((ICU_PBCFG_SW_MAJOR_VERSION_C != ICU_IPW_SW_MAJOR_VERSION) || \
     (ICU_PBCFG_SW_MINOR_VERSION_C != ICU_IPW_SW_MINOR_VERSION) || \
     (ICU_PBCFG_SW_PATCH_VERSION_C != ICU_IPW_SW_PATCH_VERSION))
       #error "Software Version Numbers of Icu_PBCfg.c  and Icu_Ipw.h are different"
#endif

/*==================================================================================================
 *                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
 *================================================================================================*/


/*==================================================================================================
 *                                       LOCAL MACROS
 *================================================================================================*/


/*==================================================================================================
 *                                      LOCAL CONSTANTS
 *================================================================================================*/


/*==================================================================================================
 *                                       LOCAL VARIABLES
 *================================================================================================*/


/*==================================================================================================
 *                                       GLOBAL CONSTANTS
 *================================================================================================*/

#define ICU_START_SEC_CODE
/*
 * @violates @ref Icu_PBCfg_c_1 Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements
 *           and comments before "#include"
 * @violates @ref Icu_PBCfg_c_2 precautions to prevent the contents of a header file being included
 *           twice
 */
#include "Icu_MemMap.h"


/**
 *   @brief External Notifications for Ecap Icu Channel0
 *   @violates @ref Icu_PBCfg_c_5 violates Misra 8.8 Maybe used in multiple configuration variants
 */
extern void myIcuEcapNotification0(void);



#define ICU_STOP_SEC_CODE
/*
 * @violates @ref Icu_PBCfg_c_1 Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements
 *           and comments before "#include"
 * @violates @ref Icu_PBCfg_c_2 precautions to prevent the contents of a header file being included
 *           twice
 */
#include "Icu_MemMap.h"

 #define ICU_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*
 * @violates @ref Icu_PBCfg_c_1 Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements
 *           and comments before "#include"
 * @violates @ref Icu_PBCfg_c_2 precautions to prevent the contents of a header file being included
 *           twice
 */
#include "Icu_MemMap.h"

/** @brief AXERA-ECAP PWM Tx-Buf info Icu Chanle-0 */
struct Icu_AxeraEcap_PwmPtr Icu_Ecap_PwmPtr_Channel_0;

/** @brief AXERA-ECAP Capture Rx-Buf info Icu Chanle-0 */
uint32 Icu_Ecap_pRxbufPtr_Channel_0[1];


 #define ICU_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*
 * @violates @ref Icu_PBCfg_c_1 Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements
 *           and comments before "#include"
 * @violates @ref Icu_PBCfg_c_2 precautions to prevent the contents of a header file being included
 *           twice
 */
#include "Icu_MemMap.h"

 #define ICU_START_SEC_VAR_INIT_UNSPECIFIED
/*
 * @violates @ref Icu_PBCfg_c_1 Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements
 *           and comments before "#include"
 * @violates @ref Icu_PBCfg_c_2 precautions to prevent the contents of a header file being included
 *           twice
 */
#include "Icu_MemMap.h"
/*
 *  @brief    ICU ECAP PWM Configuration Icu Chanle-0
 */
struct Icu_AxeraEcap_PwmInfo Icu_AxeraEcap_PwmInfoCfg[1] =
{
    {
        /** @brief AXERA-ECAP Which channel need pwm output */
        BIT6 | BIT1 | 0U,
        /** @brief AXERA-ECAP If mask tx IRQ */
        0U,
        /** @brief AXERA-ECAP Parameters of pwm */
        &Icu_Ecap_PwmPtr_Channel_0
    }
};
/*
 *  @brief    ICU ECAP Capture Configuration Icu Chanle-0
 */
struct Icu_AxeraEcap_RecvInfo Icu_AxeraEcap_RecvInfoCfg[1] =
{
    {
        /** @brief AXERA-ECAP capture mode */
        E_ECAP_CAP_MODE_SIGNAL_FALLING,
        /** @brief AXERA-ECAP which channels used for capture */
        BIT0 | BIT1 | 0U,
        /** @brief AXERA-ECAP Rx irq mask num */
        3U,
        /** @brief AXERA-ECAP time0 used as main */
        0U,
        /** @brief AXERA-ECAP data timeout time in us */
        14000U,
        /** @brief AXERA-ECAP status timeout time in us */
        10000U,
        /** @brief AXERA-ECAP size of Rxbuf[0][] */
        0U,
        /** @brief AXERA-ECAP Rxbuf pointer */
        Icu_Ecap_pRxbufPtr_Channel_0
    }
};
/*
 *  @brief    ICU ECAP Common Configuration
 */
struct Icu_AxeraEcap_CommonInfo Icu_AxeraEcap_CommInfoCfg =
{
    /** @brief AXERA-ECAP Pad mode */
    E_ECAP_PAD_MODE_DOUBLE,
    /** @brief AXERA-ECAP Pad polarity level */
    E_ECAP_PWM_POLARITY_LOW,
    /** @brief AXERA-ECAP Capture switch mode */
    E_ECAP_CAP_SWITCH_MODE_SW
};


/*
 *  @brief    PB Default Configuration
 *  @violates @ref Icu_PBCfg_c_3 violates Misra 8.10 external ... could be made static
 */
Icu_ChannelConfigType Icu_InitChannel_PB[1]=
{
    /* IcuChannel_0 */
    {
        ((Icu_ParamType)ICU_RISING_EDGE << ICU_EDGE_PARAM_SHIFT),
        /** @brief ICU channel MeasurementModeType */
        (Icu_MeasurementModeType)ICU_MODE_TIMESTAMP,
        /** @brief ICU channel MeasurementSubModeType */
        (Icu_MeasurementSubModeType)0U,
        /** @brief ICU channel notification */
        &myIcuEcapNotification0,
#if (ICU_OVERFLOW_NOTIFICATION_API == STD_ON)
        /** @brief ICU channel overflow notification */
        NULL_PTR,
#endif  /* ICU_OVERFLOW_NOTIFICATION_API */
#if (ICU_REPORT_WAKEUP_SOURCE == STD_ON)
        (Icu_WakeupValueType)0U
#endif /* ICU_REPORT_WAKEUP_SOURCE */
    }
};

/*
 *  @brief    PB Default Ecap Configuration
 *  @violates @ref Icu_PBCfg_c_3 violates Misra 8.10 external ... could be made static
 *  @violates @ref Icu_PBCfg_c_4 violates Misra 1.4 Identifier clash
 */
Icu_Ecap_ChannelConfigType Icu_Ecap_ChannelConfig_PB[1] =
{
    /** @brief IcuChannel_0 */
    {
        /** @brief Ecap Channel used by the Icu channel */
        0U,
        /** @brief Ecap channel without interrupt */
        (boolean)FALSE,
        /** @brief PWM info used for output */
        &Icu_AxeraEcap_PwmInfoCfg[0],
        /** @brief Recv info used for input */
        &Icu_AxeraEcap_RecvInfoCfg[0],
        /** @brief bind Icu channel index */
        0U
    }
};

/*
 *  @violates @ref Icu_PBCfg_c_3 violates Misra 8.10 external ... could be made static
 */
Icu_Ecap_IpConfigType Icu_EcapIcu_IpConfig_PB =
 {
    /** @brief Number of Ecap channels in the Icu configuration */
    (uint8)1,
    /** @brief Ecap common configuration */
    &Icu_AxeraEcap_CommInfoCfg,
    /** @brief Pointer to the array of Ecap channel configurations */
    &Icu_Ecap_ChannelConfig_PB
 };



/*
 * @brief   Icu channels IP related configuration array
 * @violates @ref Icu_PBCfg_c_3 violates Misra 8.10 external ... could be made static
 */
Icu_IpChannelConfigType Icu_IpChannelConfig_PB[1] =
{
    /** @brief IcuChannel_0 */
    {
        /** @brief IP type of this channel */
        ICU_ECAP_CHANNEL,
        /** @brief Index in the configuration table of the Ecap channels */
        (uint8)0,
    }
};

/*
 *   @brief Pre-Compile Default Configuration
 *   @violates @ref Icu_PBCfg_c_3 external ... could be made static
 */
Icu_ConfigType Icu_PBCfgVariantPredefined =
{
    /** @brief The number of channels configured */
    (Icu_ChannelType)1,
    /** @brief ICU channels configured */
    &Icu_InitChannel_PB,
    {
        /** @brief Pointer to the structure containing Ecap configuration */
        &Icu_EcapIcu_IpConfig_PB,
        /** @brief Pointer to the structure containing ExtIrq configuration */
        NULL_PTR,
        /** @brief Pointer to Array containing channel IP related information */
        &Icu_IpChannelConfig_PB
    }
 };
#define ICU_STOP_SEC_VAR_INIT_UNSPECIFIED
/*
 * @violates @ref Icu_PBCfg_c_1 Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements
 *           and comments before "#include"
 * @violates @ref Icu_PBCfg_c_2 precautions to prevent the contents of a header file being included
 *           twice
 */
#include "Icu_MemMap.h"
/*==================================================================================================
 *                                       GLOBAL VARIABLES
 *================================================================================================*/



/*==================================================================================================
 *                                   LOCAL FUNCTION PROTOTYPES
 *================================================================================================*/


/*==================================================================================================
 *                                       LOCAL FUNCTIONS
 *================================================================================================*/

/*==================================================================================================
 *                                       GLOBAL FUNCTIONS
 *================================================================================================*/
#endif /* ifndef ICU_PRECOMPILE_SUPPORT */
#ifdef __cplusplus
}
#endif
/** @} */
