/**
*   @file    Crypto_Private.h
*
*   @version 1.0.0
*   @brief   AUTOSAR Crypto - Crypto interface
*   @details API header for Crypto external declarations driver.
*
*   @addtogroup  Crypto
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Crypto
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2025 Axera Semiconductor, Inc.
*       Copyright 2019-2025 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef CRYPTO_PRIVATE_H
#define CRYPTO_PRIVATE_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section [global]
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked
* to ensure that 31 character significance
* and case sensitivity are supported for external identifiers.
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters. All compilers used support more than 31 chars for
* identifiers.
* @section [global]
* Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
* of a header file being included more than once. This comes from the order of includes in the .c file
* and from include dependencies. As a safe approach, any file must include all its dependencies.
* Header files are already protected against double inclusions. The inclusion of Crypto_MemMap.h is as
* per AUTOSAR requirement [SWS_MemMap_00003].
* @section Crypto_Private_h_REF_1
* Violates MISRA 2004 Required Rule 8.7, could define variable at block scope.
*
* @section Crypto_Private_h_REF_2
* Violates MISRA 2004 Required Rule 8.8, Normally this will mean declaring an external identifier in a header file,
* that will be included in any file where the identifier is defined or used
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

#include "Crypto_Types.h"
#include "Crypto_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Crypto_Types.h
*/
#define CRYPTO_VENDOR_ID_PRIVATE                       212
#define CRYPTO_AR_RELEASE_MAJOR_VERSION_PRIVATE        4
#define CRYPTO_AR_RELEASE_MINOR_VERSION_PRIVATE        4
#define CRYPTO_AR_RELEASE_REVISION_VERSION_PRIVATE     0
#define CRYPTO_SW_MAJOR_VERSION_PRIVATE                1
#define CRYPTO_SW_MINOR_VERSION_PRIVATE                0
#define CRYPTO_SW_PATCH_VERSION_PRIVATE                6

/*==================================================================================================
*                                    FILE VERSION CHECKS
==================================================================================================*/

/* Check if Crypto private header file and Crypto types header file are of the same vendor */
#if (CRYPTO_VENDOR_ID_PRIVATE != CRYPTO_VENDOR_ID_TYPES)
#error "Crypto_Private.h and Crypto_Types.h have different vendor ids"
#endif

/* Check if Crypto private header file and Crypto types header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_PRIVATE != CRYPTO_AR_RELEASE_MAJOR_VERSION_TYPES) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_PRIVATE != CRYPTO_AR_RELEASE_MINOR_VERSION_TYPES) || \
     (CRYPTO_AR_RELEASE_REVISION_VERSION_PRIVATE != CRYPTO_AR_RELEASE_REVISION_VERSION_TYPES) \
    )
#error "AutoSar Version Numbers of Crypto_Private.h and Crypto_Types.h are different"
#endif

/* Check if Crypto private header file and Crypto types header file are of the same Software version */
#if ((CRYPTO_SW_MAJOR_VERSION_PRIVATE != CRYPTO_SW_MAJOR_VERSION_TYPES) || \
     (CRYPTO_SW_MINOR_VERSION_PRIVATE != CRYPTO_SW_MINOR_VERSION_TYPES) || \
     (CRYPTO_SW_PATCH_VERSION_PRIVATE != CRYPTO_SW_PATCH_VERSION_TYPES) \
    )
#error "Software Version Numbers of Crypto_Private.h and Crypto_Types.h are different"
#endif

/* Check if Crypto private header file and Crypto Cfg header file are of the same vendor */
#if (CRYPTO_VENDOR_ID_PRIVATE != CRYPTO_VENDOR_ID_CFG)
#error "Crypto_Private.h and Crypto_Cfg.h have different vendor ids"
#endif

/* Check if Crypto private header file and Crypto Cfg header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_PRIVATE != CRYPTO_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_PRIVATE != CRYPTO_AR_RELEASE_MINOR_VERSION_CFG) || \
     (CRYPTO_AR_RELEASE_REVISION_VERSION_PRIVATE != CRYPTO_AR_RELEASE_REVISION_VERSION_CFG) \
    )
#error "AutoSar Version Numbers of Crypto_Private.h and Crypto_Cfg.h are different"
#endif

/* Check if Crypto private header file and Crypto Cfg header file are of the same Software version */
#if ((CRYPTO_SW_MAJOR_VERSION_PRIVATE != CRYPTO_SW_MAJOR_VERSION_CFG) || \
     (CRYPTO_SW_MINOR_VERSION_PRIVATE != CRYPTO_SW_MINOR_VERSION_CFG) || \
     (CRYPTO_SW_PATCH_VERSION_PRIVATE != CRYPTO_SW_PATCH_VERSION_CFG) \
    )
#error "Software Version Numbers of Crypto_Private.h and Crypto_Cfg.h are different"
#endif

/*==================================================================================================
*                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#define CRYPTO_START_SEC_VAR_INIT_UNSPECIFIED
#include "Crypto_MemMap.h"

extern Crypto_ObjectType* Crypto_aObjectList[CRYPTO_NUMBER_OF_DRIVER_OBJECTS];
/**
*@violates @ref Crypto_Private_h_REF_2 Violates MISRA 2004 Required Rule 8.8 An external object or function shall be declared in one and only one file
*@violates @ref Crypto_Private_h_REF_1 Violates MISRA 2004 Required Rule 8.7, Objects shall be defined at block scope
*/
extern Crypto_InitStateType Crypto_eDriverStatus;
#define CRYPTO_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Crypto_MemMap.h"

#if (CRYPTO_KEYS_EXIST == 1U)

#define CRYPTO_START_SEC_VAR_INIT_UNSPECIFIED
#include "Crypto_MemMap.h"

extern Crypto_KeyType* Crypto_aKeyList[CRYPTO_NUMBER_OF_KEYS];

extern Crypto_KeyElementType* Crypto_aKeyElementList[CRYPTO_NUMBER_OF_KEY_ELEMENTS];

#if (CRYPTO_KEY_GEN_EXIST == 1U)
extern Hsm_Host_RandomKeyParams* Crypto_aKeyGenerateList[CRYPTO_NUMBER_OF_KEY_GEN_ELEMENTS];
#endif

#if (CRYPTO_KEY_DERIVE_EXIST == 1U)
extern Hsm_Host_DeriveKeyParams* Crypto_aKeyDeriveList[CRYPTO_NUMBER_OF_KEY_DERIVE_ELEMENTS];
#endif

#define CRYPTO_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Crypto_MemMap.h"

#endif

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_PRIVATE_H */

/** @} */
