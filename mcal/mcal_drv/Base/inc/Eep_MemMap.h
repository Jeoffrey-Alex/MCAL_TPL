/**
*   @file           Eep_MemMap.h
*   @implements     MemMap.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Base - Memory mapping specification.
*   @details This document specifies mechanisms for the mapping of code and data to specific
*            memory sections via memory mapping file. For many ECUs and microcontroller platforms
*            it is of utmost necessity to be able to map code, variables and constants module
*            wise to specific memory sections.
*            This file contains sample code only. It is not part of the production code deliverables
*   @addtogroup BASE_COMPONENT
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           :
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
#include "CompilerDefinition.h"

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @{
* @brief Parameters that shall be published within the memory map header file and also in the
*       module's description file
*/
#define EEP_MEMMAP_VENDOR_ID                    212
#define EEP_MEMMAP_AR_RELEASE_MAJOR_VERSION     4
#define EEP_MEMMAP_AR_RELEASE_MINOR_VERSION     4
#define EEP_MEMMAP_AR_RELEASE_REVISION_VERSION  0
#define EEP_MEMMAP_SW_MAJOR_VERSION             4
#define EEP_MEMMAP_SW_MINOR_VERSION             0
#define EEP_MEMMAP_SW_PATCH_VERSION             0
/**@}*/
/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       DEFINES AND MACROS
==================================================================================================*/


/**
* @brief Symbol used for checking correctness of the includes
*/
#define MEMMAP_ERROR

#ifndef AUTOSAR_OS_NOT_USED
        #include "Os_MemMap.h"
#endif


/**************************************************************************************************/
/********************************************* Linaro *********************************************/
/**************************************************************************************************/
#if defined(_LINARO_C_M57_)
/**************************************** EEP *******************************/
#ifdef EEP_START_SEC_CONFIG_DATA_8
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_CONFIG_DATA_8
    #define ENTERED_EEP_START_SEC_CONFIG_DATA_8
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONFIG_DATA_8
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_CONFIG_DATA_8
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_CONFIG_DATA_8
        #undef ENTERED_EEP_START_SEC_CONFIG_DATA_8
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONFIG_DATA_8
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONFIG_DATA_16
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_CONFIG_DATA_16
    #define ENTERED_EEP_START_SEC_CONFIG_DATA_16
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONFIG_DATA_16
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_CONFIG_DATA_16
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_CONFIG_DATA_16
        #undef ENTERED_EEP_START_SEC_CONFIG_DATA_16
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONFIG_DATA_16
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONFIG_DATA_32
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_CONFIG_DATA_32
    #define ENTERED_EEP_START_SEC_CONFIG_DATA_32
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONFIG_DATA_32
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_CONFIG_DATA_32
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_CONFIG_DATA_32
        #undef ENTERED_EEP_START_SEC_CONFIG_DATA_32
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONFIG_DATA_32
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONFIG_DATA_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_CONFIG_DATA_UNSPECIFIED
    #define ENTERED_EEP_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef ENTERED_EEP_START_SEC_CONFIG_DATA_UNSPECIFIED
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONFIG_DATA_8_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_CONFIG_DATA_8_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_CONFIG_DATA_8_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONFIG_DATA_8_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_CONFIG_DATA_8_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_CONFIG_DATA_8_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_CONFIG_DATA_8_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONFIG_DATA_8_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONFIG_DATA_16_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_CONFIG_DATA_16_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_CONFIG_DATA_16_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONFIG_DATA_16_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_CONFIG_DATA_16_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_CONFIG_DATA_16_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_CONFIG_DATA_16_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONFIG_DATA_16_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONFIG_DATA_32_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_CONFIG_DATA_32_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_CONFIG_DATA_32_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONFIG_DATA_32_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_CONFIG_DATA_32_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_CONFIG_DATA_32_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_CONFIG_DATA_32_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONFIG_DATA_32_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONFIG_DATA_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_CONFIG_DATA_UNSPECIFIED_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_CONFIG_DATA_UNSPECIFIED_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONFIG_DATA_UNSPECIFIED_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_CONFIG_DATA_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_CONFIG_DATA_UNSPECIFIED_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_CONFIG_DATA_UNSPECIFIED_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONFIG_DATA_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONST_BOOLEAN
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_CONST_BOOLEAN
    #define ENTERED_EEP_START_SEC_CONST_BOOLEAN
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONST_BOOLEAN
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_CONST_BOOLEAN
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_CONST_BOOLEAN
        #undef ENTERED_EEP_START_SEC_CONST_BOOLEAN
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONST_BOOLEAN
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONST_8
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_CONST_8
    #define ENTERED_EEP_START_SEC_CONST_8
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONST_8
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_CONST_8
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_CONST_8
        #undef ENTERED_EEP_START_SEC_CONST_8
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONST_8
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONST_16
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_CONST_16
    #define ENTERED_EEP_START_SEC_CONST_16
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONST_16
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_CONST_16
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_CONST_16
        #undef ENTERED_EEP_START_SEC_CONST_16
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONST_16
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONST_32
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_CONST_32
    #define ENTERED_EEP_START_SEC_CONST_32
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONST_32
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_CONST_32
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_CONST_32
        #undef ENTERED_EEP_START_SEC_CONST_32
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONST_32
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONST_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_CONST_UNSPECIFIED
    #define ENTERED_EEP_START_SEC_CONST_UNSPECIFIED
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONST_UNSPECIFIED
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_CONST_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_CONST_UNSPECIFIED
        #undef ENTERED_EEP_START_SEC_CONST_UNSPECIFIED
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONST_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CODE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_CODE
    #define ENTERED_EEP_START_SEC_CODE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CODE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_CODE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_CODE
        #undef ENTERED_EEP_START_SEC_CODE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CODE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_RAMCODE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_RAMCODE
    #define ENTERED_EEP_START_SEC_RAMCODE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_RAMCODE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
    /* no definition -> default compiler settings are used */
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_RAMCODE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_RAMCODE
        #undef ENTERED_EEP_START_SEC_RAMCODE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_RAMCODE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
    /* no definition -> default compiler settings are used */
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CODE_AC
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_CODE_AC
    #define ENTERED_EEP_START_SEC_CODE_AC
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CODE_AC
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_CODE_AC
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_CODE_AC
        #undef ENTERED_EEP_START_SEC_CODE_AC
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CODE_AC
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_CLEARED_BOOLEAN
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_CLEARED_BOOLEAN
    #define ENTERED_EEP_START_SEC_VAR_CLEARED_BOOLEAN
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_CLEARED_BOOLEAN
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_CLEARED_BOOLEAN
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_CLEARED_BOOLEAN
        #undef ENTERED_EEP_START_SEC_VAR_CLEARED_BOOLEAN
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_CLEARED_BOOLEAN
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_CLEARED_8
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_CLEARED_8
    #define ENTERED_EEP_START_SEC_VAR_CLEARED_8
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_CLEARED_8
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_CLEARED_8
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_CLEARED_8
        #undef ENTERED_EEP_START_SEC_VAR_CLEARED_8
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_CLEARED_8
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_CLEARED_16
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_CLEARED_16
    #define ENTERED_EEP_START_SEC_VAR_CLEARED_16
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_CLEARED_16
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_CLEARED_16
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_CLEARED_16
        #undef ENTERED_EEP_START_SEC_VAR_CLEARED_16
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_CLEARED_16
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_CLEARED_32
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_CLEARED_32
    #define ENTERED_EEP_START_SEC_VAR_CLEARED_32
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_CLEARED_32
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_CLEARED_32
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_CLEARED_32
        #undef ENTERED_EEP_START_SEC_VAR_CLEARED_32
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_CLEARED_32
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_CLEARED_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_CLEARED_UNSPECIFIED
    #define ENTERED_EEP_START_SEC_VAR_CLEARED_UNSPECIFIED
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_CLEARED_UNSPECIFIED
        #undef ENTERED_EEP_START_SEC_VAR_CLEARED_UNSPECIFIED
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_BOOLEAN
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_INIT_BOOLEAN
    #define ENTERED_EEP_START_SEC_VAR_INIT_BOOLEAN
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_BOOLEAN
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_BOOLEAN
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_BOOLEAN
        #undef ENTERED_EEP_START_SEC_VAR_INIT_BOOLEAN
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_BOOLEAN
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_8
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_INIT_8
    #define ENTERED_EEP_START_SEC_VAR_INIT_8
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_8
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_8
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_8
        #undef ENTERED_EEP_START_SEC_VAR_INIT_8
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_8
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_16
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_INIT_16
    #define ENTERED_EEP_START_SEC_VAR_INIT_16
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_16
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_16
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_16
        #undef ENTERED_EEP_START_SEC_VAR_INIT_16
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_16
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_32
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_INIT_32
    #define ENTERED_EEP_START_SEC_VAR_INIT_32
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_32
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_32
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_32
        #undef ENTERED_EEP_START_SEC_VAR_INIT_32
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_32
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_INIT_UNSPECIFIED
    #define ENTERED_EEP_START_SEC_VAR_INIT_UNSPECIFIED
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_UNSPECIFIED
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_UNSPECIFIED
        #undef ENTERED_EEP_START_SEC_VAR_INIT_UNSPECIFIED
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_CLEARED_BOOLEAN_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_CLEARED_BOOLEAN_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_CLEARED_BOOLEAN_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_CLEARED_BOOLEAN_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_CLEARED_BOOLEAN_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_CLEARED_BOOLEAN_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_CLEARED_BOOLEAN_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_CLEARED_BOOLEAN_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_CLEARED_8_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_CLEARED_8_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_CLEARED_8_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_CLEARED_8_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_CLEARED_8_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_CLEARED_8_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_CLEARED_8_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_CLEARED_8_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_CLEARED_16_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_CLEARED_16_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_CLEARED_16_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_CLEARED_16_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_CLEARED_16_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_CLEARED_16_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_CLEARED_16_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_CLEARED_16_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_CLEARED_32_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_CLEARED_32_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_CLEARED_32_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_CLEARED_32_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_CLEARED_32_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_CLEARED_32_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_CLEARED_32_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_CLEARED_32_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_8_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_INIT_8_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_INIT_8_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_8_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_8_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_8_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_INIT_8_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_8_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_16_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_INIT_16_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_INIT_16_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_16_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_16_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_16_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_INIT_16_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_16_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_32_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_INIT_32_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_INIT_32_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_32_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_32_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_32_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_INIT_32_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_32_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_CLEARED_UNSPECIFIED_AE_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_CLEARED_UNSPECIFIED_AE_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_CLEARED_UNSPECIFIED_AE_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_CLEARED_UNSPECIFIED_AE_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_CLEARED_UNSPECIFIED_AE_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_CLEARED_UNSPECIFIED_AE_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_CLEARED_UNSPECIFIED_AE_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_CLEARED_UNSPECIFIED_AE_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_UNSPECIFIED_AE_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_INIT_UNSPECIFIED_AE_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_INIT_UNSPECIFIED_AE_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_UNSPECIFIED_AE_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_UNSPECIFIED_AE_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_UNSPECIFIED_AE_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_INIT_UNSPECIFIED_AE_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_UNSPECIFIED_AE_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_SHARED_INIT_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_SHARED_INIT_UNSPECIFIED_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_SHARED_INIT_UNSPECIFIED_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_SHARED_INIT_UNSPECIFIED_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_SHARED_INIT_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_SHARED_INIT_UNSPECIFIED_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_SHARED_INIT_UNSPECIFIED_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_SHARED_INIT_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_SHARED_CLEARED_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef EEP_START_SEC_VAR_SHARED_CLEARED_UNSPECIFIED_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_SHARED_CLEARED_UNSPECIFIED_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_SHARED_CLEARED_UNSPECIFIED_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_SHARED_CLEARED_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_SHARED_CLEARED_UNSPECIFIED_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_SHARED_CLEARED_UNSPECIFIED_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_SHARED_CLEARED_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    */
    #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif
/**************************************************************************************************/
/********************************************* DS6 ************************************************/
/**************************************************************************************************/
#elif defined(_ARM_DS6_C_M57_)
/**************************************** EEP *******************************/
#ifdef EEP_START_SEC_CONFIG_DATA_8
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_CONFIG_DATA_8
    #define ENTERED_EEP_START_SEC_CONFIG_DATA_8
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONFIG_DATA_8
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section rodata=".mcal_const_cfg"
#endif

#ifdef EEP_STOP_SEC_CONFIG_DATA_8
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_CONFIG_DATA_8
        #undef ENTERED_EEP_START_SEC_CONFIG_DATA_8
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONFIG_DATA_8
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONFIG_DATA_16
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_CONFIG_DATA_16
    #define ENTERED_EEP_START_SEC_CONFIG_DATA_16
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONFIG_DATA_16
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section rodata=".mcal_const_cfg"
#endif

#ifdef EEP_STOP_SEC_CONFIG_DATA_16
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_CONFIG_DATA_16
        #undef ENTERED_EEP_START_SEC_CONFIG_DATA_16
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONFIG_DATA_16
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONFIG_DATA_32
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_CONFIG_DATA_32
    #define ENTERED_EEP_START_SEC_CONFIG_DATA_32
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONFIG_DATA_32
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section rodata=".mcal_const_cfg"
#endif

#ifdef EEP_STOP_SEC_CONFIG_DATA_32
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_CONFIG_DATA_32
        #undef ENTERED_EEP_START_SEC_CONFIG_DATA_32
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONFIG_DATA_32
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONFIG_DATA_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_CONFIG_DATA_UNSPECIFIED
    #define ENTERED_EEP_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section rodata=".mcal_const_cfg"
#endif

#ifdef EEP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef ENTERED_EEP_START_SEC_CONFIG_DATA_UNSPECIFIED
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONST_BOOLEAN
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_CONST_BOOLEAN
    #define ENTERED_EEP_START_SEC_CONST_BOOLEAN
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONST_BOOLEAN
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section rodata=".mcal_const"
#endif

#ifdef EEP_STOP_SEC_CONST_BOOLEAN
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_CONST_BOOLEAN
        #undef ENTERED_EEP_START_SEC_CONST_BOOLEAN
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONST_BOOLEAN
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONST_8
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_CONST_8
    #define ENTERED_EEP_START_SEC_CONST_8
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONST_8
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section rodata=".mcal_const"
#endif

#ifdef EEP_STOP_SEC_CONST_8
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_CONST_8
        #undef ENTERED_EEP_START_SEC_CONST_8
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONST_8
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONST_16
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_CONST_16
    #define ENTERED_EEP_START_SEC_CONST_16
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONST_16
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section rodata=".mcal_const"
#endif

#ifdef EEP_STOP_SEC_CONST_16
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_CONST_16
        #undef ENTERED_EEP_START_SEC_CONST_16
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONST_16
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONST_32
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_CONST_32
    #define ENTERED_EEP_START_SEC_CONST_32
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONST_32
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section rodata=".mcal_const"
#endif

#ifdef EEP_STOP_SEC_CONST_32
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_CONST_32
        #undef ENTERED_EEP_START_SEC_CONST_32
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONST_32
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CONST_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_CONST_UNSPECIFIED
    #define ENTERED_EEP_START_SEC_CONST_UNSPECIFIED
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CONST_UNSPECIFIED
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section rodata=".mcal_const"
#endif

#ifdef EEP_STOP_SEC_CONST_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_CONST_UNSPECIFIED
        #undef ENTERED_EEP_START_SEC_CONST_UNSPECIFIED
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CONST_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CODE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_CODE
    #define ENTERED_EEP_START_SEC_CODE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CODE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section text=".mcal_text"
#endif

#ifdef EEP_STOP_SEC_CODE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_CODE
        #undef ENTERED_EEP_START_SEC_CODE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CODE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_RAMCODE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_RAMCODE
    #define ENTERED_EEP_START_SEC_RAMCODE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_RAMCODE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section text=".mcal_text"
#endif

#ifdef EEP_STOP_SEC_RAMCODE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_RAMCODE
        #undef ENTERED_EEP_START_SEC_RAMCODE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_RAMCODE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_CODE_AC
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_CODE_AC
    #define ENTERED_EEP_START_SEC_CODE_AC
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_CODE_AC
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section text=".aceep_code_rom"
#endif

#ifdef EEP_STOP_SEC_CODE_AC
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_CODE_AC
        #undef ENTERED_EEP_START_SEC_CODE_AC
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_CODE_AC
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_NO_INIT_BOOLEAN
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_NO_INIT_BOOLEAN
    #define ENTERED_EEP_START_SEC_VAR_NO_INIT_BOOLEAN
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_NO_INIT_BOOLEAN
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section bss=".mcal_bss"
#endif

#ifdef EEP_STOP_SEC_VAR_NO_INIT_BOOLEAN
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_NO_INIT_BOOLEAN
        #undef ENTERED_EEP_START_SEC_VAR_NO_INIT_BOOLEAN
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_NO_INIT_BOOLEAN
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_NO_INIT_8
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_NO_INIT_8
    #define ENTERED_EEP_START_SEC_VAR_NO_INIT_8
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_NO_INIT_8
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section bss=".mcal_bss"
#endif

#ifdef EEP_STOP_SEC_VAR_NO_INIT_8
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_NO_INIT_8
        #undef ENTERED_EEP_START_SEC_VAR_NO_INIT_8
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_NO_INIT_8
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif


#ifdef EEP_START_SEC_VAR_NO_INIT_16
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_NO_INIT_16
    #define ENTERED_EEP_START_SEC_VAR_NO_INIT_16
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_NO_INIT_16
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section bss=".mcal_bss"
#endif

#ifdef EEP_STOP_SEC_VAR_NO_INIT_16
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_NO_INIT_16
        #undef ENTERED_EEP_START_SEC_VAR_NO_INIT_16
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_NO_INIT_16
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_NO_INIT_32
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_NO_INIT_32
    #define ENTERED_EEP_START_SEC_VAR_NO_INIT_32
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_NO_INIT_32
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section bss=".mcal_bss"
#endif

#ifdef EEP_STOP_SEC_VAR_NO_INIT_32
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_NO_INIT_32
        #undef ENTERED_EEP_START_SEC_VAR_NO_INIT_32
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_NO_INIT_32
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_NO_INIT_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_NO_INIT_UNSPECIFIED
    #define ENTERED_EEP_START_SEC_VAR_NO_INIT_UNSPECIFIED
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section bss=".mcal_bss"
#endif

#ifdef EEP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_NO_INIT_UNSPECIFIED
        #undef ENTERED_EEP_START_SEC_VAR_NO_INIT_UNSPECIFIED
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_BOOLEAN
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_INIT_BOOLEAN
    #define ENTERED_EEP_START_SEC_VAR_INIT_BOOLEAN
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_BOOLEAN
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section data=".mcal_data"
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_BOOLEAN
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_BOOLEAN
        #undef ENTERED_EEP_START_SEC_VAR_INIT_BOOLEAN
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_BOOLEAN
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_8
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_INIT_8
    #define ENTERED_EEP_START_SEC_VAR_INIT_8
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_8
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section data=".mcal_data"
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_8
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_8
        #undef ENTERED_EEP_START_SEC_VAR_INIT_8
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_8
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_16
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_INIT_16
    #define ENTERED_EEP_START_SEC_VAR_INIT_16
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_16
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section data=".mcal_data"
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_16
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_16
        #undef ENTERED_EEP_START_SEC_VAR_INIT_16
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_16
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_32
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_INIT_32
    #define ENTERED_EEP_START_SEC_VAR_INIT_32
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_32
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section data=".mcal_data"
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_32
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_32
        #undef ENTERED_EEP_START_SEC_VAR_INIT_32
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_32
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_INIT_UNSPECIFIED
    #define ENTERED_EEP_START_SEC_VAR_INIT_UNSPECIFIED
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_UNSPECIFIED
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    #pragma clang section data=".mcal_data"
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_UNSPECIFIED
        #undef ENTERED_EEP_START_SEC_VAR_INIT_UNSPECIFIED
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_UNSPECIFIED
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif


#ifdef EEP_START_SEC_VAR_NO_INIT_BOOLEAN_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_NO_INIT_BOOLEAN_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_NO_INIT_BOOLEAN_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_NO_INIT_BOOLEAN_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_NO_INIT_BOOLEAN_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_NO_INIT_BOOLEAN_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_NO_INIT_BOOLEAN_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_NO_INIT_BOOLEAN_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_NO_INIT_8_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_NO_INIT_8_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_NO_INIT_8_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_NO_INIT_8_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_NO_INIT_8_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_NO_INIT_8_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_NO_INIT_8_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_NO_INIT_8_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_NO_INIT_16_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_NO_INIT_16_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_NO_INIT_16_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_NO_INIT_16_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_NO_INIT_16_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_NO_INIT_16_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_NO_INIT_16_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_NO_INIT_16_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_NO_INIT_32_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_NO_INIT_32_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_NO_INIT_32_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_NO_INIT_32_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_NO_INIT_32_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_NO_INIT_32_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_NO_INIT_32_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_NO_INIT_32_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_8_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_INIT_8_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_INIT_8_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_8_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_8_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_8_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_INIT_8_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_8_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_16_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_INIT_16_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_INIT_16_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_16_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_16_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_16_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_INIT_16_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_16_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_32_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_INIT_32_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_INIT_32_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_32_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_32_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_32_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_INIT_32_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_32_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #undef EEP_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    #define ENTERED_EEP_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef EEP_STOP_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif

#ifdef EEP_STOP_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
    #ifdef ENTERED_EEP_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
        #undef ENTERED_EEP_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef EEP_STOP_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    /**
    * @file Eep_MemMap.h
    * @violates @ref Eep_MemMap_h_REF_1 MISRA 2004 Required Rule 19.6, use of '#undef' is discouraged
    */
     #undef MEMMAP_ERROR
    /* no definition -> default compiler settings are used */
#endif
#endif
/**************************************************************************************************/
/****************************************** Report error ******************************************/
/**************************************************************************************************/
#ifdef MEMMAP_ERROR
    #error "MemMap.h, no valid memory mapping symbol defined."
#endif

/*==================================================================================================
*                                            ENUMS
==================================================================================================*/

/*==================================================================================================
*                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */
