/**
*   @file    Axdma.h
*   @implements Axdma.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR AXDMA - module interface.
*   @details API header for AXDMA driver.
*
*   @addtogroup AXDMA_DRIVER
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/


#ifndef AXDMA_H
#define AXDMA_H

#ifdef __cplusplus
extern "C"{
#endif

/*
(AXDMA043) The file Axdma.h contains the declaration of the Axdma module API.
(AXDMA037) The file Axdma.h only contains 'extern' declarations of constants, global data, type definitions and services
            that are specified in the Axdma module SWS.
*/

/**
* @file           Axdma.h
*/


/**
* @page misra_violations MISRA-C:2004 violations
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters. The used compilers use more than 31 chars for
* identifiers.
*
* @section [global]
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
* signifiance and case sensitivity are supported for external identifiers.
* The used compilers use more than 31 chars for identifiers.
*
* @section Axdma_h_REF_1
* Violates MISRA 2004 Advisory Rule 19.7, Function-like macro defined
* This violation is due to the requirement that request to have empty APIs if polling is not used.
*
* @section Axdma_h_REF_2
* Violates MISRA 2004 Required Rule 8.7, Global variables containing the generated configuration
* shall be defined in a separate source file and can't be defined inside a function although it is accessed
* by a single function.
*
* @section Axdma_h_REF_4
* Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
* There are different kinds of execution code sections.
*
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/**
* @file           Axdma.h
*/
#include "ComStack_Types.h"


/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/*
    Internal micro-dependent versioning. Check of AUTOSAR & Vendor specification version.
*/
/**
* @{
* @file           Axdma.h
*/
#define AXDMA_VENDOR_ID                   212
#define AXDMA_MODULE_ID                   255
#define AXDMA_AR_RELEASE_MAJOR_VERSION    4
#define AXDMA_AR_RELEASE_MINOR_VERSION    4
#define AXDMA_AR_RELEASE_REVISION_VERSION 0
#define AXDMA_SW_MAJOR_VERSION            1
#define AXDMA_SW_MINOR_VERSION            0
#define AXDMA_SW_PATCH_VERSION            0
/**@}*/


/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      ENUMSDEFINES AND MACROS
==================================================================================================*/

/* Axdma Driver not initialized */
#define AXDMA_UNINITIALISED               0x0U
/* Axdma Driver is initialized */
#define AXDMA_INITIALISED                 0x1U

/* Control debug print information output */
//#define AXDMA_DEBUG_PRINT
#ifdef AXDMA_DEBUG_PRINT
#define axdma_debug(fmt, ...) Mcal_Printf("[DEBUG] %s() %d : " fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
#else
#define axdma_debug(fmt, ...) (void)0
#endif
#define axdma_error(fmt, ...) Mcal_Printf("[ERROR] %s() %d : " fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*typedef enum {
    AXDMA_TR_1B = 0,
    AXDMA_TR_2B,
    AXDMA_TR_4B,
    AXDMA_TR_8B
} Axdma_tr_size;

typedef enum {
    AXDMA_AXI_1B = 0,
    AXDMA_AXI_2B,
    AXDMA_AXI_4B,
} Axdma_ax_len;*/

typedef enum {
    AXDMA_MODE_1D = 0,
    AXDMA_MODE_2D = 1,
    AXDMA_MODE_3D = 2,
    AXDMA_MODE_4D = 3,
    AXDMA_MODE_MEMORY_INIT = 4,
    AXDMA_MODE_CHECKSUM = 5,
} Axdma_mode;

typedef enum {
    AXDMA_ENDIAN_DEF = 0,
    AXDMA_ENDIAN_32B,
    AXDMA_ENDIAN_16B,
    AXDMA_ENDIAN_MAX = AXDMA_ENDIAN_16B
} Axdma_endian;

/*==================================================================================================
*                                             STRUCT
==================================================================================================*/


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
* @brief          Initialize the AXDMA driver.
* @details        Initialize all the controllers.
*                 The AXDMA module shall be initialized by Axdma_Init(<&Axdma_Configuration>)
*                 service call during the start-up.
*
* @param[in]      void
*
* @return         void
*
*
* @pre            Axdma_Init shall be called at most once during runtime.
* @post           Axdma_Init shall initialize all the controllers and set the driver in AXDMA_INITIALISED state.
*
* @implements     Axdma_Init_Activity
* @violates @ref Axdma_c_REF_5 Violates MISRA 2004 Required Rule 8.10, external ... could be made static
* @api
*/
extern void Axdma_Init(void);


/**
* @brief          Deinitialize the AXDMA driver.
* @details        Deinitialize all the controllers.
*                 The AXDMA module shall be deinitialized by Axdma_DeInit(<&Axdma_Configuration>)
*                 service call during the shut-down.
*
* @return         void
*
*
* @pre            Axdma_DeInit shall be called at most once during runtime.
* @post           Axdma_DeInit shall reset all the controllers and set the driver in AXDMA_UNINITIALISED state.
*
* @implements     Axdma_DeInit_Activity
* @violates @ref Axdma_c_REF_5 Violates MISRA 2004 Required Rule 8.10, external ... could be made static
* @api
*/
extern void Axdma_DeInit(void);


/**
* @brief          Returns the version information of this module.
*
* @param[in]      versioninfo A pointer to location to store version info
*                             Must be omitted if the function does not have parameters.
*
* @return         void
*
*
* @pre            The AXDMA_VERSION_INFO_API define must be configured on.
* @post           The version information is return if the parameter versionInfo is not a null pointer.
*
* @implements     Axdma_GetVersionInfo_Activity
* @api
*
*/
extern void Axdma_GetVersionInfo(Std_VersionInfoType * VersionInfo);


/**
* @brief            Start AXDMA Checksum function.
* @details          Api to Start DMA Checksum.
*
* @param[in]        *out     checksum result out to caller.
*                   sar      data address, 64bits align..
*                   size     data size, unit bytes, 32bits align.
*
*
* @return           0       success.
*                   other   fail.
*/
extern int Axdma_Word_Checksum(uint32 *out, uint64 sar, uint32 size);

/**
* @brief            Start AXDMA 1D memory copy function.
* @details          Api to Start DMA 1D memory copy.
*
* @param[in]        dst     dst address.
*                   src     src address.
*                   size    data size.
*
*
* @return           0       success.
*                   other   fail.
*/
extern int Axdma_Memcpy(uint64 dst, uint64 src, uint32 size);


/**
* @brief            Start AXDMA memory set function.
* @details          Api to Start DMA memory set.
*
* @param[in]        dst     dst address.
*                   value   set value.
*                   size    memory size.
*
*
* @return           0       success.
*                   other   fail.
*/
extern int Axdma_Memset(uint64 dst, uint64 value, uint32 size);


#ifdef __cplusplus
}
#endif

#endif /*AXDMA_H*/

/** @} */
