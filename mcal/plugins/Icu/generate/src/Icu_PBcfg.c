[!CODE!][!//
[!AUTOSPACING!][!//
[!IF "var:defined('postBuildVariant')"!][!//
[!VAR "Icu_VS_Number" = "concat('_', $postBuildVariant)"!][!//
[!ELSE!][!//
[!VAR "Icu_VS_Number" = "''"!][!//
[!ENDIF!][!//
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
[!IF "IMPLEMENTATION_CONFIG_VARIANT!='VariantPreCompile' and IMPLEMENTATION_CONFIG_VARIANT!='VariantLinkTime' "!][!//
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

#define ICU[!"$Icu_VS_Number"!]_PBCFG_VENDOR_ID_C                   212
#define ICU[!"$Icu_VS_Number"!]_PBCFG_MODULE_ID_C                   122

#define ICU[!"$Icu_VS_Number"!]_PBCFG_AR_RELEASE_MAJOR_VERSION_C    4
#define ICU[!"$Icu_VS_Number"!]_PBCFG_AR_RELEASE_MINOR_VERSION_C    4
#define ICU[!"$Icu_VS_Number"!]_PBCFG_AR_RELEASE_REVISION_VERSION_C 0

#define ICU[!"$Icu_VS_Number"!]_PBCFG_SW_MAJOR_VERSION_C            [!"IcuPublishInfo/IcuSwMajorVersion"!]
#define ICU[!"$Icu_VS_Number"!]_PBCFG_SW_MINOR_VERSION_C            [!"IcuPublishInfo/IcuSwMinorVersion"!]
#define ICU[!"$Icu_VS_Number"!]_PBCFG_SW_PATCH_VERSION_C            [!"IcuPublishInfo/IcuSwPatchVersion"!]

/*==================================================================================================
 *                                      FILE VERSION CHECKS
 *================================================================================================*/

/* Check Icu[!"$Icu_VS_Number"!]_PBCfg.c against Icu.h file versions */
#if (ICU[!"$Icu_VS_Number"!]_PBCFG_VENDOR_ID_C != ICU_VENDOR_ID)
    #error "Icu[!"$Icu_VS_Number"!]_PBCfg.c and Icu.h have different vendor IDs"
#endif
#if (ICU[!"$Icu_VS_Number"!]_PBCFG_MODULE_ID_C != ICU_MODULE_ID)
    #error "Icu[!"$Icu_VS_Number"!]_PBCfg.c and Icu.h have different module IDs"
#endif

#if ((ICU[!"$Icu_VS_Number"!]_PBCFG_AR_RELEASE_MAJOR_VERSION_C != ICU_AR_RELEASE_MAJOR_VERSION) || \
     (ICU[!"$Icu_VS_Number"!]_PBCFG_AR_RELEASE_MINOR_VERSION_C != ICU_AR_RELEASE_MINOR_VERSION) || \
     (ICU[!"$Icu_VS_Number"!]_PBCFG_AR_RELEASE_REVISION_VERSION_C != ICU_AR_RELEASE_REVISION_VERSION))
  #error "AutoSar Version Numbers of Icu[!"$Icu_VS_Number"!]_PBCfg.c and Icu.h are different"
#endif

#if ((ICU[!"$Icu_VS_Number"!]_PBCFG_SW_MAJOR_VERSION_C != ICU_SW_MAJOR_VERSION) || \
     (ICU[!"$Icu_VS_Number"!]_PBCFG_SW_MINOR_VERSION_C != ICU_SW_MINOR_VERSION) || \
     (ICU[!"$Icu_VS_Number"!]_PBCFG_SW_PATCH_VERSION_C != ICU_SW_PATCH_VERSION))
       #error "Software Version Numbers of Icu[!"$Icu_VS_Number"!]_PBCfg.c  and Icu.h are different"
#endif


/* Check Icu[!"$Icu_VS_Number"!]_PBCfg.c against Icu_Ipw.h file versions */
#if (ICU[!"$Icu_VS_Number"!]_PBCFG_VENDOR_ID_C != ICU_IPW_VENDOR_ID)
    #error "Icu[!"$Icu_VS_Number"!]_PBCfg.c and Icu_Ipw.h have different vendor IDs"
#endif
#if (ICU[!"$Icu_VS_Number"!]_PBCFG_MODULE_ID_C != ICU_IPW_MODULE_ID)
    #error "Icu[!"$Icu_VS_Number"!]_PBCfg.c and Icu_Ipw.h have different module IDs"
#endif

#if ((ICU[!"$Icu_VS_Number"!]_PBCFG_AR_RELEASE_MAJOR_VERSION_C != ICU_IPW_AR_RELEASE_MAJOR_VERSION) || \
     (ICU[!"$Icu_VS_Number"!]_PBCFG_AR_RELEASE_MINOR_VERSION_C != ICU_IPW_AR_RELEASE_MINOR_VERSION) || \
     (ICU[!"$Icu_VS_Number"!]_PBCFG_AR_RELEASE_REVISION_VERSION_C != ICU_IPW_AR_RELEASE_REVISION_VERSION))
  #error "AutoSar Version Numbers of Icu[!"$Icu_VS_Number"!]_PBCfg.c and Icu_Ipw.h are different"
#endif

#if ((ICU[!"$Icu_VS_Number"!]_PBCFG_SW_MAJOR_VERSION_C != ICU_IPW_SW_MAJOR_VERSION) || \
     (ICU[!"$Icu_VS_Number"!]_PBCFG_SW_MINOR_VERSION_C != ICU_IPW_SW_MINOR_VERSION) || \
     (ICU[!"$Icu_VS_Number"!]_PBCFG_SW_PATCH_VERSION_C != ICU_IPW_SW_PATCH_VERSION))
       #error "Software Version Numbers of Icu[!"$Icu_VS_Number"!]_PBCfg.c  and Icu_Ipw.h are different"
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
[!INCLUDE "Icu.m"!][!//
[!CALL "ICU_VARIABLES"!]

#define ICU_START_SEC_CODE
/*
 * @violates @ref Icu[!"$Icu_VS_Number"!]_PBCfg_c_1 Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements
 *           and comments before "#include"
 * @violates @ref Icu[!"$Icu_VS_Number"!]_PBCfg_c_2 precautions to prevent the contents of a header file being included
 *           twice
 */
#include "Icu_MemMap.h"

[!CALL "ICU_GENERATE_NOTIFICATION_FUNCTIONS_PROTOTYPE", "MISRA_REF"="concat('Icu',$Icu_VS_Number,'_PBCfg_c_5')"!]

#define ICU_STOP_SEC_CODE
/*
 * @violates @ref Icu[!"$Icu_VS_Number"!]_PBCfg_c_1 Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements
 *           and comments before "#include"
 * @violates @ref Icu[!"$Icu_VS_Number"!]_PBCfg_c_2 precautions to prevent the contents of a header file being included
 *           twice
 */
#include "Icu_MemMap.h"

 #define ICU_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*
 * @violates @ref Icu[!"$Icu_VS_Number"!]_PBCfg_c_1 Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements
 *           and comments before "#include"
 * @violates @ref Icu[!"$Icu_VS_Number"!]_PBCfg_c_2 precautions to prevent the contents of a header file being included
 *           twice
 */
#include "Icu_MemMap.h"

[!CALL "ICU_GENERATE_ECAP_BUFFER"!]

 #define ICU_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*
 * @violates @ref Icu[!"$Icu_VS_Number"!]_PBCfg_c_1 Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements
 *           and comments before "#include"
 * @violates @ref Icu[!"$Icu_VS_Number"!]_PBCfg_c_2 precautions to prevent the contents of a header file being included
 *           twice
 */
#include "Icu_MemMap.h"

 #define ICU_START_SEC_VAR_INIT_UNSPECIFIED
/*
 * @violates @ref Icu[!"$Icu_VS_Number"!]_PBCfg_c_1 Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements
 *           and comments before "#include"
 * @violates @ref Icu[!"$Icu_VS_Number"!]_PBCfg_c_2 precautions to prevent the contents of a header file being included
 *           twice
 */
#include "Icu_MemMap.h"
[!CALL "ICU_GENERATE_ECAP_CONFIGURATION"!]

[!NOCODE!][!//
[!IF "var:defined('postBuildVariant')"!][!//
[!VAR "PBCfg_Variant" = "concat('PB_', $postBuildVariant)"!][!//
[!ELSE!][!//
[!VAR "PBCfg_Variant" = "'PB'"!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!//

[!CALL "ICU_GENERATE_CONFIGURATION","VARIANT"="$PBCfg_Variant", "MISRA_REF"="concat('Icu',$Icu_VS_Number,'_PBCfg_c_3')"!]

[!CALL "ICU_GENERATE_IP_CONFIGURATION","VARIANT"="$PBCfg_Variant", "MISRA_REF"="concat('Icu',$Icu_VS_Number,'_PBCfg_c_3')", "MISRA_REF_1"="concat('Icu',$Icu_VS_Number,'_PBCfg_c_4')", "MISRA_REF_2"="concat('Icu',$Icu_VS_Number,'_PBCfg_c_6')"!]

[!SELECT "IcuConfigSet"!][!//
[!CALL "ICU_VARIABLES"!]
[!//
/*
 *   @brief Pre-Compile Default Configuration
 *   @violates @ref Icu[!"$Icu_VS_Number"!]_PBCfg_c_3 external ... could be made static
 */
[!IF "((../IMPLEMENTATION_CONFIG_VARIANT='VariantPreCompile') or (../IMPLEMENTATION_CONFIG_VARIANT='VariantLinkTime')) and variant:size()<=1"!][!//
#ifdef ICU_PRECOMPILE_SUPPORT
Icu_ConfigType [!"as:name(.)"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!] =
[!ELSE!][!//
Icu_ConfigType Icu_PBCfgVariantPredefined =
[!ENDIF!][!//
{
    /** @brief The number of channels configured */
    (Icu_ChannelType)[!"num:i(IcuMaxChannel)"!],
    /** @brief ICU channels configured */
    &Icu_InitChannel_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!],
    {
        /** @brief Pointer to the structure containing Ecap configuration */
[!IF "(num:i($OutNumIcuChannelsUsingEcap))>0"!][!//
        &Icu_EcapIcu_IpConfig_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!],
[!ELSE!][!//
        NULL_PTR,
[!ENDIF!][!//
        /** @brief Pointer to the structure containing ExtIrq configuration */
[!IF "(num:i($OutNumIcuChannelsUsingExtIrq))>0"!][!//
        &Icu_ExtIrqIcu_IpConfig_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!],
[!ELSE!][!//
        NULL_PTR,
[!ENDIF!][!//
[!/*        /** @brief Pointer to the structure containing Wkpu configuration */
[!IF "(num:i($OutNumIcuChannelsUsingWkpu))>0"!][!//
        &Icu_WkpuIcu_IpConfig_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!],
[!ELSE!][!//
        NULL_PTR,
[!ENDIF!]*/!][!//
        /** @brief Pointer to Array containing channel IP related information */
        &Icu_IpChannelConfig_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][!CR!]
    }
 };
 [!IF "((../IMPLEMENTATION_CONFIG_VARIANT='VariantPreCompile') or (../IMPLEMENTATION_CONFIG_VARIANT='VariantLinkTime')) and variant:size()<=1"!][!//
#endif /*ICU_PRECOMPILE_SUPPORT*/
[!ENDIF!][!//
[!ENDSELECT!][!//
#define ICU_STOP_SEC_VAR_INIT_UNSPECIFIED
/*
 * @violates @ref Icu[!"$Icu_VS_Number"!]_PBCfg_c_1 Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements
 *           and comments before "#include"
 * @violates @ref Icu[!"$Icu_VS_Number"!]_PBCfg_c_2 precautions to prevent the contents of a header file being included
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
[!ENDIF!][!//
/** @} */
[!ENDCODE!]
