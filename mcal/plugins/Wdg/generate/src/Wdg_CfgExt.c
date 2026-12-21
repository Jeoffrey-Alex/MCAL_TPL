/**
* @file    Wdg_CfgExt.c
* @version 1.0.0
* @brief   AUTOSAR Wdg - contains the data exported by the watchodg module
* @details Contains the information that will be exported by the module, as requested by Autosar.
*
* @addtogroup  Wdg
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
* @file           Wdg_CfgExt.c
*/

#include "Wdg_Channel.h"

[!INCLUDE "Wdg.m"!][!//
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Wdg_CfgExt.c
*/
#define WDG_VENDOR_ID_CFG_C                    212
/** @violates @ref Wdg_Cfg_c_REF_3 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure
 *  that 31 character significance and case sensitivity are supported for external identifiers. */
#define WDG_AR_RELEASE_MAJOR_VERSION_CFG_C     4
/** @violates @ref Wdg_Cfg_c_REF_3 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure
 *  that 31 character significance and case sensitivity are supported for external identifiers. */
#define WDG_AR_RELEASE_MINOR_VERSION_CFG_C     4
/** @violates @ref Wdg_Cfg_c_REF_3 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure
*  that 31 character significance and case sensitivity are supported for external identifiers. */
#define WDG_AR_RELEASE_REVISION_VERSION_CFG_C  0
#define WDG_SW_MAJOR_VERSION_CFG_C             1
#define WDG_SW_MINOR_VERSION_CFG_C             0
#define WDG_SW_PATCH_VERSION_CFG_C             1

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Wdg header file are of the same vendor */
#if (WDG_VENDOR_ID_CFG_C != WDG_CHANNEL_VENDOR_ID)
    #error "Wdg_CfgExt.c and Wdg_Channel.h have different vendor ids"
#endif

/* Check if current file and Wdg header file are of the same Autosar version */
#if ((WDG_AR_RELEASE_MAJOR_VERSION_CFG_C    != WDG_CHANNEL_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_AR_RELEASE_MINOR_VERSION_CFG_C    != WDG_CHANNEL_AR_RELEASE_MINOR_VERSION) || \
     (WDG_AR_RELEASE_REVISION_VERSION_CFG_C != WDG_CHANNEL_AR_RELEASE_REVISION_VERSION))
     #error "AutoSar Version Numbers of Wdg_CfgExt.c and Wdg_Channel.h are different"
#endif
/* Check if current file and Wdg header file are of the same Software version */
#if ((WDG_SW_MAJOR_VERSION_CFG_C != WDG_CHANNEL_SW_MAJOR_VERSION) || \
     (WDG_SW_MINOR_VERSION_CFG_C != WDG_CHANNEL_SW_MINOR_VERSION) || \
     (WDG_SW_PATCH_VERSION_CFG_C != WDG_CHANNEL_SW_PATCH_VERSION))
    #error "Software Version Numbers of Wdg_CfgExt.c and Wdg_Channel.h are different"
#endif

/*==================================================================================================
*                                       GLOBAL CONSTANTS
==================================================================================================*/
#define WDG_START_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_Cfg_c_REF_1 MISRA 2004 Advisory Rule 19.1 , only preprocessor statements
*                and comments before '#include'
* @brief Include Memory mapping specification
* @violates @ref Wdg_Cfg_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"


[!INDENT "0"!][!//
[!IF "IMPLEMENTATION_CONFIG_VARIANT='VariantPreCompile' or IMPLEMENTATION_CONFIG_VARIANT='VariantLinkTime' "!]
  [!IF "variant:size()<=1"!]
      [!LOOP "WdgSettingsConfig/*"!][!//
          [!VAR "configName" = "@name"!][!//
          [!IF "var:defined('postBuildVariant')"!][!//
              [!VAR "variant_name" = "variant:name()"!]
              [!CODE!][!WS "0"!]extern const Wdg_ConfigType [!"$configName"!]_[!"$variant_name"!];[!CR!][!ENDCODE!]
          [!ELSE!][!//
              [!CODE!][!WS "0"!]extern const Wdg_ConfigType [!"$configName"!];[!CR!][!ENDCODE!]
          [!ENDIF!]
      [!ENDLOOP!][!//
      const Wdg_ConfigType* const Wdg_apPBCfgVariantPredefined[WDG_NO_OF_INSTANCES]={
          [!FOR "i" = "0" TO "num:i($WdgMaxNumberOfInstances)-1"!][!//
              [!VAR "found" = "'false'"!][!//
              [!LOOP "./WdgSettingsConfig/*"!][!//
                  [!IF "./WdgInstance=concat('WWDT',$i+4)"!][!//
                      [!VAR "found" = "'true'"!][!//
                      [!VAR "configName" = "@name"!][!//
                  [!ENDIF!][!//
              [!ENDLOOP!][!//
                  [!IF "$found"!]
                      [!IF "var:defined('postBuildVariant')"!][!//
                          &[!"$configName"!]_[!"$variant_name"!][!//
                      [!ELSE!][!//
                          &[!"$configName"!][!//
                      [!ENDIF!][!//
                  [!ELSE!][!//
                      NULL_PTR[!//
                  [!ENDIF!][!//
                  [!IF "$i < num:i($WdgMaxNumberOfInstances)-1"!],[!ENDIF!]
          [!ENDFOR!][!//
          };
  [!ENDIF!]
[!ENDIF!]
[!ENDINDENT!][!//

 #define WDG_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_Cfg_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before '#include'
* @violates @ref Wdg_Cfg_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"

#define WDG_START_SEC_CONST_UNSPECIFIED
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_Cfg_c_REF_1 MISRA 2004 Advisory Rule 19.1 , only preprocessor statements
*                and comments before '#include'
* @brief Include Memory mapping specification
* @violates @ref Wdg_Cfg_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice*/
#include "Wdg_MemMap.h"



[!IF "node:exists(WdgDemEventParameterRefs)"!][!//
/** @violates @ref Wdg_Cfg_c_REF_4 MISRA 2004 Required Rule 8.10 External Linkage */
const Mcal_DemErrorType Wdg_E_Disable_Rejected =
{
[!IF "node:exists(WdgDemEventParameterRefs/WDG_E_DISABLE_REJECTED)"!][!//
    (uint32)STD_ON,
[!ELSE!][!//
    (uint32)STD_OFF,
[!ENDIF!][!//
[!IF "node:exists(WdgDemEventParameterRefs/WDG_E_DISABLE_REJECTED)"!][!//
    (uint16)DemConf_DemEventParameter_[!"node:ref(WdgDemEventParameterRefs/WDG_E_DISABLE_REJECTED)/@name"!]
[!ELSE!][!//
    (uint16)0U
[!ENDIF!][!//
};
[!ENDIF!][!//

[!IF "node:exists(WdgDemEventParameterRefs)"!][!//
/** @violates @ref Wdg_Cfg_c_REF_4 MISRA 2004 Required Rule 8.10 External Linkage */
const Mcal_DemErrorType Wdg_E_Mode_Failed =
{
[!IF "node:exists(WdgDemEventParameterRefs/WDG_E_MODE_FAILED)"!][!//
    (uint32)STD_ON,
[!ELSE!][!//
    (uint32)STD_OFF,
[!ENDIF!][!//
[!IF "node:exists(WdgDemEventParameterRefs/WDG_E_MODE_FAILED)"!][!//
    (uint16)DemConf_DemEventParameter_[!"node:ref(WdgDemEventParameterRefs/WDG_E_MODE_FAILED)/@name"!]
[!ELSE!][!//
    (uint16)0U
[!ENDIF!][!//
};
[!ENDIF!][!//
#define WDG_STOP_SEC_CONST_UNSPECIFIED
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_Cfg_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before '#include'
* @violates @ref Wdg_Cfg_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"
#ifdef __cplusplus
}
#endif

/** @} */
