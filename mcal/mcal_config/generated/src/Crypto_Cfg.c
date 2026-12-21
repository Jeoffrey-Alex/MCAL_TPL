/**
*   @file    Crypto_Cfg.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Crypto - Brief file description (one line).
*   @details This is the CRYPTO driver configuration source file.
*
*   @addtogroup CRYPTO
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

#ifdef __cplusplus
extern "C"
{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Crypto_Cfg_c_REF_1
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked
* to ensure that 31 character significance
* and case sensitivity are supported for external identifiers.
*
* @section Crypto_Cfg_c_REF_2
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters. All compilers used support more than 31 chars for
* identifiers.
*
* @section Crypto_Cfg_c_REF_3
* Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
* of a header file being included more than once. This comes from the order of includes in the .c file
* and from include dependencies. As a safe approach, any file must include all its dependencies.
* Header files are already protected against double inclusions. The inclusion of Crypto_MemMap.h is as
* per AUTOSAR requirement [SWS_MemMap_00003].
*
* @section Crypto_Cfg_c_REF_4
* Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* This violation is not fixed since the inclusion of MemMap.h is as per Autosar requirement MEMMAP003.
*
* @section Crypto_Cfg_c_REF_5
* Violates MISRA 2004 Required Rule 1.2, place reliance on undefined or unspecified behaviour
* This is used for the code complexity.
*
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

#include "Crypto_Cfg.h"
#include "Crypto_Private.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define CRYPTO_VENDOR_ID_CFG_C                      212
/**
* @violates @ref Crypto_Cfg_c_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.
*
* @violates @ref Crypto_Cfg_c_REF_2 Violates MISRA 2004 Required Rule 5.1 Identifiers (internal and external).
*/
#define CRYPTO_AR_RELEASE_MAJOR_VERSION_CFG_C       4
/**
* @violates @ref Crypto_Cfg_c_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.
*
* @violates @ref Crypto_Cfg_c_REF_2 Violates MISRA 2004 Required Rule 5.1 Identifiers (internal and external).
*/
#define CRYPTO_AR_RELEASE_MINOR_VERSION_CFG_C       4
/**
* @violates @ref Crypto_Cfg_c_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.
*
* @violates @ref Crypto_Cfg_c_REF_2 Violates MISRA 2004 Required Rule 5.1 Identifiers (internal and external).
*/
#define CRYPTO_AR_RELEASE_REVISION_VERSION_CFG_C    0
#define CRYPTO_SW_MAJOR_VERSION_CFG_C               1
#define CRYPTO_SW_MINOR_VERSION_CFG_C               0
#define CRYPTO_SW_PATCH_VERSION_CFG_C               6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/* Check if Crypto configuration source file and Crypto configuration header file are of the same vendor */
#if (CRYPTO_VENDOR_ID_CFG_C != CRYPTO_VENDOR_ID_CFG)
#error "Crypto_Cfg.c and Crypto_Cfg.h have different vendor ids"
#endif

/* Check if Crypto configuration source file and Crypto configuration header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_CFG_C != CRYPTO_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_CFG_C != CRYPTO_AR_RELEASE_MINOR_VERSION_CFG) || \
     (CRYPTO_AR_RELEASE_REVISION_VERSION_CFG_C != CRYPTO_AR_RELEASE_REVISION_VERSION_CFG) \
    )
#error "AutoSar Version Numbers of Crypto_Cfg.c and Crypto_Cfg.h are different"
#endif

/* Check if Crypto configuration source file and Crypto configuration header file are of the same Software version */
#if ((CRYPTO_SW_MAJOR_VERSION_CFG_C != CRYPTO_SW_MAJOR_VERSION_CFG) || \
     (CRYPTO_SW_MINOR_VERSION_CFG_C != CRYPTO_SW_MINOR_VERSION_CFG) || \
     (CRYPTO_SW_PATCH_VERSION_CFG_C != CRYPTO_SW_PATCH_VERSION_CFG) \
    )
#error "Software Version Numbers of Crypto_Cfg.c and Crypto_Cfg.h are different"
#endif

/* Check if Crypto configuration source file and Crypto_Private header file are of the same vendor */
#if (CRYPTO_VENDOR_ID_CFG_C != CRYPTO_VENDOR_ID_PRIVATE)
    #error "Crypto_Cfg.c and Crypto_Private.h have different vendor ids"
#endif

/* Check if Crypto configuration source file and Crypto_Private header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_CFG_C    != CRYPTO_AR_RELEASE_MAJOR_VERSION_PRIVATE) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_CFG_C    != CRYPTO_AR_RELEASE_MINOR_VERSION_PRIVATE) || \
     (CRYPTO_AR_RELEASE_REVISION_VERSION_CFG_C != CRYPTO_AR_RELEASE_REVISION_VERSION_PRIVATE) \
    )
    #error "AutoSar Version Numbers of Crypto_Cfg.c and Crypto_Private.h are different"
#endif

/* Check if Crypto configuration source file and Crypto_Private header file are of the same Software version */
#if ((CRYPTO_SW_MAJOR_VERSION_CFG_C != CRYPTO_SW_MAJOR_VERSION_PRIVATE) || \
     (CRYPTO_SW_MINOR_VERSION_CFG_C != CRYPTO_SW_MINOR_VERSION_PRIVATE) || \
     (CRYPTO_SW_PATCH_VERSION_CFG_C != CRYPTO_SW_PATCH_VERSION_PRIVATE)    \
    )
    #error "Software Version Numbers of Crypto_Cfg.c and Crypto_Private.h are different"
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/


#define CRYPTO_START_SEC_VAR_INIT_8
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

/* Create an array for each key element that is different from key material */
static uint8 Crypto_aValueCryptoKeyElement_0[32]=
{
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U
};

static uint8 Crypto_aValueCryptoKeyElement_1[64]=
{
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U
};

static uint8 Crypto_aValueCryptoKeyElement_2[16]=
{
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U
};

static uint8 Crypto_aValueCryptoKeyElement_3[16]=
{
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U
};

static uint8 Crypto_aValueCryptoKeyElement_4[32]=
{
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U
};

static uint8 Crypto_aValueCryptoKeyElement_7[16]=
{
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U
};

static uint8 Crypto_aValueCryptoKeyElement_8[16]=
{
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U
};

static uint8 Crypto_aValueCryptoKeyElement_9[16]=
{
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U
};

static uint8 Crypto_aValueCryptoKeyElement_10[16]=
{
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U,
    0x00U
};



#define CRYPTO_STOP_SEC_VAR_INIT_8
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

#define CRYPTO_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

/* Create an info structure for each crypto key element */
static Crypto_KeyElementType Crypto_sCryptoKeyElement_0 =
{
    1U,
    0U,
    0U,
    1U,
    CRYPTO_KE_FORMAT_BIN_OCTET,
    0U,
    0U,
    CRYPTO_RA_ALLOWED,
    32U,
    0U,
    0U,
    CRYPTO_WA_ALLOWED,
    Crypto_aValueCryptoKeyElement_0,
};

static Crypto_KeyElementType Crypto_sCryptoKeyElement_1 =
{
    1U,
    1U,
    0U,
    1U,
    CRYPTO_KE_FORMAT_BIN_OCTET,
    1U,
    0U,
    CRYPTO_RA_ALLOWED,
    64U,
    0U,
    0U,
    CRYPTO_WA_ALLOWED,
    Crypto_aValueCryptoKeyElement_1,
};

static Crypto_KeyElementType Crypto_sCryptoKeyElement_2 =
{
    5U,
    2U,
    0U,
    0U,
    CRYPTO_KE_FORMAT_BIN_OCTET,
    0U,
    0U,
    CRYPTO_RA_ALLOWED,
    16U,
    0U,
    0U,
    CRYPTO_WA_ALLOWED,
    Crypto_aValueCryptoKeyElement_2,
};

static Crypto_KeyElementType Crypto_sCryptoKeyElement_3 =
{
    5U,
    3U,
    0U,
    1U,
    CRYPTO_KE_FORMAT_BIN_OCTET,
    0U,
    0U,
    CRYPTO_RA_ALLOWED,
    16U,
    0U,
    0U,
    CRYPTO_WA_ALLOWED,
    Crypto_aValueCryptoKeyElement_3,
};

static Crypto_KeyElementType Crypto_sCryptoKeyElement_4 =
{
    13U,
    4U,
    0U,
    1U,
    CRYPTO_KE_FORMAT_BIN_OCTET,
    0U,
    0U,
    CRYPTO_RA_ALLOWED,
    32U,
    0U,
    0U,
    CRYPTO_WA_ALLOWED,
    Crypto_aValueCryptoKeyElement_4,
};

static Crypto_KeyElementType Crypto_sCryptoKeyElement_5 =
{
    1U,
    5U,
    0U,
    0U,
    CRYPTO_KE_FORMAT_BIN_OCTET,
    0U,
    1U,
    CRYPTO_RA_DENIED,
    0U,
    0U,
    0U,
    CRYPTO_WA_DENIED,
    NULL_PTR,
};

static Crypto_KeyElementType Crypto_sCryptoKeyElement_6 =
{
    1U,
    6U,
    0U,
    0U,
    CRYPTO_KE_FORMAT_BIN_OCTET,
    0U,
    1U,
    CRYPTO_RA_DENIED,
    0U,
    0U,
    0U,
    CRYPTO_WA_DENIED,
    NULL_PTR,
};

static Crypto_KeyElementType Crypto_sCryptoKeyElement_7 =
{
    1U,
    7U,
    0U,
    0U,
    CRYPTO_KE_FORMAT_BIN_OCTET,
    0U,
    0U,
    CRYPTO_RA_ALLOWED,
    16U,
    0U,
    0U,
    CRYPTO_WA_ALLOWED,
    Crypto_aValueCryptoKeyElement_7,
};

static Crypto_KeyElementType Crypto_sCryptoKeyElement_8 =
{
    1U,
    8U,
    0U,
    0U,
    CRYPTO_KE_FORMAT_BIN_OCTET,
    0U,
    0U,
    CRYPTO_RA_ALLOWED,
    16U,
    0U,
    0U,
    CRYPTO_WA_ALLOWED,
    Crypto_aValueCryptoKeyElement_8,
};

static Crypto_KeyElementType Crypto_sCryptoKeyElement_9 =
{
    1U,
    9U,
    0U,
    0U,
    CRYPTO_KE_FORMAT_BIN_OCTET,
    0U,
    0U,
    CRYPTO_RA_ALLOWED,
    16U,
    0U,
    0U,
    CRYPTO_WA_ALLOWED,
    Crypto_aValueCryptoKeyElement_9,
};

static Crypto_KeyElementType Crypto_sCryptoKeyElement_10 =
{
    1U,
    10U,
    0U,
    0U,
    CRYPTO_KE_FORMAT_BIN_OCTET,
    0U,
    0U,
    CRYPTO_RA_ALLOWED,
    16U,
    0U,
    0U,
    CRYPTO_WA_ALLOWED,
    Crypto_aValueCryptoKeyElement_10,
};

#define CRYPTO_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"


#define CRYPTO_START_SEC_CONST_32
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

/* Create a array of elements for each crypto key type, containing the unique indexes of each crypto key element included inside this key type */
static const uint32 Crypto_aListCryptoKeyType_0[2] =
{
    0U,
    3U
};

static const uint32 Crypto_aListCryptoKeyType_1[2] =
{
    1U,
    2U
};

static const uint32 Crypto_aListCryptoKeyType_2[2] =
{
    0U,
    4U
};

static const uint32 Crypto_aListCryptoKeyType_3[3] =
{
    3U,
    4U,
    5U
};

static const uint32 Crypto_aListCryptoKeyType_4[3] =
{
    3U,
    4U,
    6U
};

static const uint32 Crypto_aListCryptoKeyType_5[2] =
{
    3U,
    7U
};

static const uint32 Crypto_aListCryptoKeyType_6[2] =
{
    3U,
    8U
};

static const uint32 Crypto_aListCryptoKeyType_7[2] =
{
    3U,
    9U
};

static const uint32 Crypto_aListCryptoKeyType_8[2] =
{
    10U,
    3U
};

#define CRYPTO_STOP_SEC_CONST_32
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

#define CRYPTO_START_SEC_CONST_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

/* Create an info structure for each crypto key type, containing the number of key elements of this key type and also the array of the elements */
static const Crypto_KeyElementsType Crypto_aCryptoKeyType_0 =
{
    2U,
    Crypto_aListCryptoKeyType_0
};

static const Crypto_KeyElementsType Crypto_aCryptoKeyType_1 =
{
    2U,
    Crypto_aListCryptoKeyType_1
};

static const Crypto_KeyElementsType Crypto_aCryptoKeyType_2 =
{
    2U,
    Crypto_aListCryptoKeyType_2
};

static const Crypto_KeyElementsType Crypto_aCryptoKeyType_3 =
{
    3U,
    Crypto_aListCryptoKeyType_3
};

static const Crypto_KeyElementsType Crypto_aCryptoKeyType_4 =
{
    3U,
    Crypto_aListCryptoKeyType_4
};

static const Crypto_KeyElementsType Crypto_aCryptoKeyType_5 =
{
    2U,
    Crypto_aListCryptoKeyType_5
};

static const Crypto_KeyElementsType Crypto_aCryptoKeyType_6 =
{
    2U,
    Crypto_aListCryptoKeyType_6
};

static const Crypto_KeyElementsType Crypto_aCryptoKeyType_7 =
{
    2U,
    Crypto_aListCryptoKeyType_7
};

static const Crypto_KeyElementsType Crypto_aCryptoKeyType_8 =
{
    2U,
    Crypto_aListCryptoKeyType_8
};

#define CRYPTO_STOP_SEC_CONST_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"


#define CRYPTO_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

/* Crypto driver key elements */
Crypto_KeyElementType* Crypto_aKeyElementList[11] =
{
    &Crypto_sCryptoKeyElement_0,
    &Crypto_sCryptoKeyElement_1,
    &Crypto_sCryptoKeyElement_2,
    &Crypto_sCryptoKeyElement_3,
    &Crypto_sCryptoKeyElement_4,
    &Crypto_sCryptoKeyElement_5,
    &Crypto_sCryptoKeyElement_6,
    &Crypto_sCryptoKeyElement_7,
    &Crypto_sCryptoKeyElement_8,
    &Crypto_sCryptoKeyElement_9,
    &Crypto_sCryptoKeyElement_10
};


/* Create an info structure for each crypto key */
static Crypto_KeyType Crypto_sCryptoKey_0 =
{
    65536U,
    0U,
    &Crypto_aCryptoKeyType_0
};

static Crypto_KeyType Crypto_sCryptoKey_1 =
{
    65537U,
    0U,
    &Crypto_aCryptoKeyType_1
};

static Crypto_KeyType Crypto_sCryptoKey_2 =
{
    65538U,
    0U,
    &Crypto_aCryptoKeyType_2
};

static Crypto_KeyType Crypto_sCryptoKey_3 =
{
    65539U,
    0U,
    &Crypto_aCryptoKeyType_3
};

static Crypto_KeyType Crypto_sCryptoKey_4 =
{
    65540U,
    0U,
    &Crypto_aCryptoKeyType_4
};

static Crypto_KeyType Crypto_sCryptoKey_5 =
{
    65541U,
    0U,
    &Crypto_aCryptoKeyType_5
};

static Crypto_KeyType Crypto_sCryptoKey_6 =
{
    65542U,
    0U,
    &Crypto_aCryptoKeyType_6
};

static Crypto_KeyType Crypto_sCryptoKey_7 =
{
    65543U,
    0U,
    &Crypto_aCryptoKeyType_7
};

static Crypto_KeyType Crypto_sCryptoKey_8 =
{
    65544U,
    0U,
    &Crypto_aCryptoKeyType_8
};

/* Crypto keys */
Crypto_KeyType* Crypto_aKeyList[9] =
{
    &Crypto_sCryptoKey_0,
    &Crypto_sCryptoKey_1,
    &Crypto_sCryptoKey_2,
    &Crypto_sCryptoKey_3,
    &Crypto_sCryptoKey_4,
    &Crypto_sCryptoKey_5,
    &Crypto_sCryptoKey_6,
    &Crypto_sCryptoKey_7,
    &Crypto_sCryptoKey_8
};
#define CRYPTO_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"




#define CRYPTO_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"
/* Create an info structure for Key generates */
static Hsm_Host_RandomKeyParams Crypto_sCryptoKeyGenerate_0 =
{
    16U,
    &Crypto_sCryptoKey_0
};

#define CRYPTO_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

#define CRYPTO_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"
/* Crypto Key Generate */
Hsm_Host_RandomKeyParams* Crypto_aKeyGenerateList[1] =
{
    &Crypto_sCryptoKeyGenerate_0
};
#define CRYPTO_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"
#define CRYPTO_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"
/* Create an info structure for Key Derives */
static Hsm_Host_DeriveKeyParams Crypto_sCryptoKeyDerive_0 =
{
    ENCRYPT,
    DECRYPT,
    CRYPTO_ALGOFAM_AES,
    CRYPTO_ALGOMODE_CBC,
    32U,
    &Crypto_sCryptoKey_3
};

static Hsm_Host_DeriveKeyParams Crypto_sCryptoKeyDerive_1 =
{
    MAC_GENERATE,
    MAC_VERIFY,
    CRYPTO_ALGOFAM_AES,
    CRYPTO_ALGOMODE_CMAC,
    16U,
    &Crypto_sCryptoKey_4
};

#define CRYPTO_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

#define CRYPTO_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"
/* Crypto Key Derives */
Hsm_Host_DeriveKeyParams* Crypto_aKeyDeriveList[2] =
{
    &Crypto_sCryptoKeyDerive_0,
    &Crypto_sCryptoKeyDerive_1
};
#define CRYPTO_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

#define CRYPTO_START_SEC_VAR_NO_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

/* Create an array for queued jobs for each crypto driver object */
static Crypto_QueueType Crypto_aQueuedJobsCryptoDriverObject_0[12U];

#define CRYPTO_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"


#define CRYPTO_START_SEC_CONST_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

/* Create an array for all the primitives belonging to one crypto driver object */
static const Crypto_PrimitiveType Crypto_aPrimitiveCryptoDriverObject_0[34] =
{
    {
        MAC_GENERATE,
        CRYPTO_ALGOFAM_SHA1,
        CRYPTO_ALGOMODE_HMAC,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        MAC_VERIFY,
        CRYPTO_ALGOFAM_SHA2_512,
        CRYPTO_ALGOMODE_HMAC,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        MAC_GENERATE,
        CRYPTO_ALGOFAM_AES,
        CRYPTO_ALGOMODE_CMAC,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        MAC_VERIFY,
        CRYPTO_ALGOFAM_AES,
        CRYPTO_ALGOMODE_CMAC,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        ENCRYPT,
        CRYPTO_ALGOFAM_AES,
        CRYPTO_ALGOMODE_ECB,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        DECRYPT,
        CRYPTO_ALGOFAM_AES,
        CRYPTO_ALGOMODE_ECB,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        ENCRYPT,
        CRYPTO_ALGOFAM_AES,
        CRYPTO_ALGOMODE_CBC,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        DECRYPT,
        CRYPTO_ALGOFAM_AES,
        CRYPTO_ALGOMODE_CBC,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        ENCRYPT,
        CRYPTO_ALGOFAM_AES,
        CRYPTO_ALGOMODE_CTR,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        DECRYPT,
        CRYPTO_ALGOFAM_AES,
        CRYPTO_ALGOMODE_CTR,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        ENCRYPT,
        CRYPTO_ALGOFAM_AES,
        CRYPTO_ALGOMODE_XTS,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        MAC_VERIFY,
        CRYPTO_ALGOFAM_SHA1,
        CRYPTO_ALGOMODE_HMAC,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        DECRYPT,
        CRYPTO_ALGOFAM_AES,
        CRYPTO_ALGOMODE_XTS,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        AEAD_DECRYPT,
        CRYPTO_ALGOFAM_AES,
        CRYPTO_ALGOMODE_GCM,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        AEAD_ENCRYPT,
        CRYPTO_ALGOFAM_AES,
        CRYPTO_ALGOMODE_GCM,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        AEAD_DECRYPT,
        CRYPTO_ALGOFAM_AES,
        CRYPTO_ALGOMODE_CCM,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        AEAD_ENCRYPT,
        CRYPTO_ALGOFAM_AES,
        CRYPTO_ALGOMODE_CCM,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        HASH,
        CRYPTO_ALGOFAM_SHA1,
        CRYPTO_ALGOMODE_NOT_SET,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        HASH,
        CRYPTO_ALGOFAM_SHA2_224,
        CRYPTO_ALGOMODE_NOT_SET,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        HASH,
        CRYPTO_ALGOFAM_SHA2_256,
        CRYPTO_ALGOMODE_NOT_SET,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        HASH,
        CRYPTO_ALGOFAM_SHA2_384,
        CRYPTO_ALGOMODE_NOT_SET,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        HASH,
        CRYPTO_ALGOFAM_SHA2_512,
        CRYPTO_ALGOMODE_NOT_SET,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        MAC_GENERATE,
        CRYPTO_ALGOFAM_SHA2_224,
        CRYPTO_ALGOMODE_HMAC,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        SIGNATURE_GENERATE,
        CRYPTO_ALGOFAM_RSA,
        CRYPTO_ALGOMODE_RSASSA_PKCS1_v1_5,
        CRYPTO_ALGOFAM_SHA2_256
    },
    {
        SIGNATURE_VERIFY,
        CRYPTO_ALGOFAM_RSA,
        CRYPTO_ALGOMODE_RSASSA_PKCS1_v1_5,
        CRYPTO_ALGOFAM_SHA2_256
    },
    {
        SIGNATURE_GENERATE,
        CRYPTO_ALGOFAM_RSA,
        CRYPTO_ALGOMODE_RSASSA_PSS,
        CRYPTO_ALGOFAM_SHA2_256
    },
    {
        SIGNATURE_VERIFY,
        CRYPTO_ALGOFAM_RSA,
        CRYPTO_ALGOMODE_RSASSA_PSS,
        CRYPTO_ALGOFAM_SHA2_256
    },
    {
        RANDOM,
        CRYPTO_ALGOFAM_RNG,
        CRYPTO_ALGOMODE_NOT_SET,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        MAC_VERIFY,
        CRYPTO_ALGOFAM_SHA2_224,
        CRYPTO_ALGOMODE_HMAC,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        MAC_GENERATE,
        CRYPTO_ALGOFAM_SHA2_256,
        CRYPTO_ALGOMODE_HMAC,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        MAC_VERIFY,
        CRYPTO_ALGOFAM_SHA2_256,
        CRYPTO_ALGOMODE_HMAC,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        MAC_GENERATE,
        CRYPTO_ALGOFAM_SHA2_384,
        CRYPTO_ALGOMODE_HMAC,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        MAC_VERIFY,
        CRYPTO_ALGOFAM_SHA2_384,
        CRYPTO_ALGOMODE_HMAC,
        CRYPTO_ALGOFAM_NOT_SET
    },
    {
        MAC_GENERATE,
        CRYPTO_ALGOFAM_SHA2_512,
        CRYPTO_ALGOMODE_HMAC,
        CRYPTO_ALGOFAM_NOT_SET
    }
};

#define CRYPTO_STOP_SEC_CONST_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"


#define CRYPTO_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

/* Create an info structure for each crypto driver object */
static Crypto_ObjectType Crypto_sCryptoDriverObject_0 =
{
    1U,
    Crypto_aQueuedJobsCryptoDriverObject_0,
    12U,
    0U,
    0U,
    Crypto_aPrimitiveCryptoDriverObject_0,
    34U
};


/* Crypto driver object description */
Crypto_ObjectType* Crypto_aObjectList[1] =
{
    &Crypto_sCryptoDriverObject_0
};

#define CRYPTO_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_Cfg_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_Cfg_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"


/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */
