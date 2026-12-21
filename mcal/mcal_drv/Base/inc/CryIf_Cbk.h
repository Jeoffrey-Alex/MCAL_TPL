/**
*   @file    CryIf_Cbk.h
*
*   @version 1.0.1
*   @brief   AUTOSAR CryIf - Crypto interface
*   @details API header for CryIf callbacks interface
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

#ifndef CRYIF_CBK_H
#define CRYIF_CBK_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Csm_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           CryIf_Cbk.h
*/
#define CRYIF_CBK_VENDOR_ID                       212
#define CRYIF_CBK_MODULE_ID                       110
#define CRYIF_CBK_AR_RELEASE_MAJOR_VERSION        4
#define CRYIF_CBK_AR_RELEASE_MINOR_VERSION        4
#define CRYIF_CBK_AR_RELEASE_REVISION_VERSION     0
#define CRYIF_CBK_SW_MAJOR_VERSION                1
#define CRYIF_CBK_SW_MINOR_VERSION                0
#define CRYIF_CBK_SW_PATCH_VERSION                0

/*==================================================================================================
*                                    FILE VERSION CHECKS
==================================================================================================*/


/* Check if CryIf callback header file and Csm types header file are of the same vendor */
#if (CRYIF_CBK_VENDOR_ID != CSM_VENDOR_ID_TYPES)
#error "CryIf_Cbk.h and Csm_Types.h have different vendor ids"
#endif

/* Check if CryIf callbacks header file and Csm types header file are of the same Autosar version */
#if ((CRYIF_CBK_AR_RELEASE_MAJOR_VERSION != CSM_AR_RELEASE_MAJOR_VERSION_TYPES) || \
     (CRYIF_CBK_AR_RELEASE_MINOR_VERSION != CSM_AR_RELEASE_MINOR_VERSION_TYPES) || \
     (CRYIF_CBK_AR_RELEASE_REVISION_VERSION != CSM_AR_RELEASE_REVISION_VERSION_TYPES) \
    )
#error "AutoSar Version Numbers of CryIf_Cbk.h and Csm_Types.h are different"
#endif

/* Check if CryIf callback header file and Csm types header file are of the same Software version */
#if ((CRYIF_CBK_SW_MAJOR_VERSION != CSM_SW_MAJOR_VERSION_TYPES) || \
     (CRYIF_CBK_SW_MINOR_VERSION != CSM_SW_MINOR_VERSION_TYPES) || \
     (CRYIF_CBK_SW_PATCH_VERSION != CSM_SW_PATCH_VERSION_TYPES) \
    )
#error "Software Version Numbers of CryIf_Cbk.h and Csm_Types.h are different"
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
typedef struct {
    Crypto_JobType* job;
    boolean callbackFinished;
    Std_ReturnType callbackResult;
} CryIf_CallbackInfoType;
/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/

void CryIf_CallbackNotification (const Crypto_JobType* job, Std_ReturnType result);


#ifdef __cplusplus
}
#endif

#endif /* CRYIF_CBK_H */

/** @} */
