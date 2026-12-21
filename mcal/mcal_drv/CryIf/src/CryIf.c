//PRQA S 0380, 0311, 3408 EOF
/**
*   @file    CryIf.c
*
*   @version 1.0.1
*   @brief   AUTOSAR CryIf - Crypto Interface (CRYIF) functions
*   @details Contains functions for accessing CRYIF from the C driver perspective
*
*   @addtogroup  CryIf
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
extern "C"{
#endif


/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/**
* @file           CryIf.c
*/
#include "CryIf_Cbk.h"

/*==================================================================================================
*                                       SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           CryIf.c
*/
#define CRYIF_VENDOR_ID_C                     212
#define CRYIF_AR_RELEASE_MAJOR_VERSION_C      4
#define CRYIF_AR_RELEASE_MINOR_VERSION_C      4
#define CRYIF_AR_RELEASE_REVISION_VERSION_C   0
#define CRYIF_SW_MAJOR_VERSION_C              1
#define CRYIF_SW_MINOR_VERSION_C              0
#define CRYIF_SW_PATCH_VERSION_C              0
/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/

/* Check if CryIf source file and CryIf callback header file are of the same vendor */
#if (CRYIF_VENDOR_ID_C != CRYIF_CBK_VENDOR_ID)
#error "CryIf.c and CryIf_Cbk.h have different vendor ids"
#endif

/* Check if CryIf source file and CryIf callback header file are of the same Autosar version */
#if ((CRYIF_AR_RELEASE_MAJOR_VERSION_C != CRYIF_CBK_AR_RELEASE_MAJOR_VERSION) || \
     (CRYIF_AR_RELEASE_MINOR_VERSION_C != CRYIF_CBK_AR_RELEASE_MINOR_VERSION) || \
     (CRYIF_AR_RELEASE_REVISION_VERSION_C != CRYIF_CBK_AR_RELEASE_REVISION_VERSION) \
    )
#error "AutoSar Version Numbers of CryIf.c and CryIf_Cbk.h are different"
#endif

/* Check if CryIf source file and CryIf callback header file are of the same Software version */
#if ((CRYIF_SW_MAJOR_VERSION_C != CRYIF_CBK_SW_MAJOR_VERSION) || \
     (CRYIF_SW_MINOR_VERSION_C != CRYIF_CBK_SW_MINOR_VERSION) || \
     (CRYIF_SW_PATCH_VERSION_C != CRYIF_CBK_SW_PATCH_VERSION) \
    )
#error "Software Version Numbers of CryIf.c and CryIf_Cbk.h are different"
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
CryIf_CallbackInfoType CryIf_CallbackInfo[12];

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

void CryIf_CallbackNotification(const Crypto_JobType* job, Std_ReturnType result)
{
    uint32 index = job->jobPrimitiveInfo->callbackId;
    CryIf_CallbackInfo[index].job = (Crypto_JobType*)job;
    CryIf_CallbackInfo[index].callbackFinished = TRUE;
    CryIf_CallbackInfo[index].callbackResult = result;
}

#ifdef __cplusplus
}
#endif

/** @} */
