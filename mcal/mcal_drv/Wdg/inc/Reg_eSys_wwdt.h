/**
*   @file    Reg_eSys_wwdt.h
*
*   @version 1.0.0
*   @brief   AUTOSAR Wdg - Window Watchdog Timer (WWDT) Registers
*   @details Contains information about the WWDT's registers
*
*   @addtogroup  Wdg
*   @{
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

#ifndef REG_ESYS_WWDT_H
#define REG_ESYS_WWDT_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/**
* @brief Include Memory mapping specification
* @violates @ref Reg_eSys_wwdt_h_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice*/
#include "Reg_eSys_Common.h"
#include "Wdg_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @brief  Parameters that shall be published within the driver header file and also in the
* module's description file
*/
#define REG_ESYS_WWDT_VENDOR_ID                      212
#define REG_ESYS_WWDT_MODULE_ID                      102
/** @violates @ref Reg_eSys_wwdt_h_REF_1 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure
 *  that 31 character significance and case sensitivity are supported for external identifiers. */
#define REG_ESYS_WWDT_AR_RELEASE_MAJOR_VERSION       4
/** @violates @ref Reg_eSys_wwdt_h_REF_1 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure
 *  that 31 character significance and case sensitivity are supported for external identifiers. */
#define REG_ESYS_WWDT_AR_RELEASE_MINOR_VERSION       4
/** @violates @ref Reg_eSys_wwdt_h_REF_1 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure
 *  that 31 character significance and case sensitivity are supported for external identifiers. */
#define REG_ESYS_WWDT_AR_RELEASE_REVISION_VERSION    0
#define REG_ESYS_WWDT_SW_MAJOR_VERSION               1
#define REG_ESYS_WWDT_SW_MINOR_VERSION               0
#define REG_ESYS_WWDT_SW_PATCH_VERSION               1

/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Reg_eSys header file are of the same Autosar version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if ((REG_ESYS_WWDT_AR_RELEASE_MAJOR_VERSION != REG_ESYS_COMMON_AR_RELEASE_MAJOR_VERSION) || \
         (REG_ESYS_WWDT_AR_RELEASE_MINOR_VERSION != REG_ESYS_COMMON_AR_RELEASE_MINOR_VERSION)    \
        )
        #error "AutoSar Version Numbers of Reg_eSys_wwdt.h and Reg_eSys_Common.h are different"
    #endif
#endif

/* Check if current file and WDG configuration header file are of the same vendor */
#if (REG_ESYS_WWDT_VENDOR_ID != WDG_VENDOR_ID_CFG)
    #error "Reg_eSys_wwdt.h and Wdg_Cfg.h have different vendor ids"
#endif

/* Check if current file and WDG configuration header file are of the same Autosar version */
#if ((REG_ESYS_WWDT_AR_RELEASE_MAJOR_VERSION    != WDG_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (REG_ESYS_WWDT_AR_RELEASE_MINOR_VERSION    != WDG_AR_RELEASE_MINOR_VERSION_CFG) || \
     (REG_ESYS_WWDT_AR_RELEASE_REVISION_VERSION != WDG_AR_RELEASE_REVISION_VERSION_CFG) \
    )
    #error "AutoSar Version Numbers of Reg_eSys_wwdt.h and Wdg_Cfg.h are different"
#endif

/* Check if current file and WDG configuration header file are of the same software version */
#if ((REG_ESYS_WWDT_SW_MAJOR_VERSION != WDG_SW_MAJOR_VERSION_CFG) || \
     (REG_ESYS_WWDT_SW_MINOR_VERSION != WDG_SW_MINOR_VERSION_CFG) || \
     (REG_ESYS_WWDT_SW_PATCH_VERSION != WDG_SW_PATCH_VERSION_CFG)    \
    )
    #error "Software Version Numbers of Reg_eSys_wwdt.h and Wdg_Cfg.h are different"
#endif
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/
#define WDG_START_SEC_CONST_32
/**
* @brief Include Memory mapping specification
* @violates @ref Reg_eSys_wwdt_h_REF_5 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before '#include'
* @violates @ref Reg_eSys_wwdt_h_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"

extern const uint32 WWDT_BASE_ADDR32[WDG_NO_OF_INSTANCES];
#define WDG_STOP_SEC_CONST_32
/**
* @brief Include Memory mapping specification
* @violates @ref Reg_eSys_wwdt_h_REF_5 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before '#include'
* @violates @ref Reg_eSys_wwdt_h_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"


/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/

#define WWDT_EN_ADDR32(u8ModuleIdx)             (WWDT_BASE_ADDR32[u8ModuleIdx])

#define WWDT_EN_SET_ADDR32(u8ModuleIdx)         (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x04UL)

#define WWDT_EN_CLR_ADDR32(u8ModuleIdx)         (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x08UL)

#define WWDT_TORR_ADDR32(u8ModuleIdx)           (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x0CUL)

#define WWDT_TORR_SET_ADDR32(u8ModuleIdx)       (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x10UL)

#define WWDT_TORR_CLR_ADDR32(u8ModuleIdx)       (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x14UL)

#define WWDT_TORR_START_ADDR32(u8ModuleIdx)     (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x18UL)

#define WWDT_TORR_START_SET_ADDR32(u8ModuleIdx) (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x1CUL)

#define WWDT_TORR_START_CLR_ADDR32(u8ModuleIdx) (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x20UL)

#define WWDT_CCVR_ADDR32(u8ModuleIdx)           (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x24UL)

#define WWDT_KICK_ADDR32(u8ModuleIdx)           (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x28UL)

#define WWDT_WINDOW_EN_ADDR32(u8ModuleIdx)      (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x34UL)

#define WWDT_WINDOW_EN_SET_ADDR32(u8ModuleIdx)  (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x38UL)

#define WWDT_WINDOW_EN_CLR_ADDR32(u8ModuleIdx)  (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x3CUL)

#define WWDT_WINDOW_MAX_ADDR32(u8ModuleIdx)     (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x40UL)

#define WWDT_WINDOW_MAX_SET_ADDR32(u8ModuleIdx) (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x44UL)

#define WWDT_WINDOW_MAX_CLR_ADDR32(u8ModuleIdx) (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x48UL)

#define WWDT_WINDOW_MIN_ADDR32(u8ModuleIdx)     (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x4CUL)

#define WWDT_WINDOW_MIN_SET_ADDR32(u8ModuleIdx) (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x50UL)

#define WWDT_WINDOW_MIN_CLR_ADDR32(u8ModuleIdx) (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x54UL)

#define WWDT_INT_EOI_ADDR32(u8ModuleIdx)        (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x58UL)

#define WWDT_INT_MASK_ADDR32(u8ModuleIdx)       (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x5CUL)

#define WWDT_INT_MASK_SET_ADDR32(u8ModuleIdx)   (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x60UL)

#define WWDT_INT_MASK_CLR_ADDR32(u8ModuleIdx)   (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x64UL)

#define WWDT_INT_EN_ADDR32(u8ModuleIdx)         (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x68UL)

#define WWDT_INT_EN_SET_ADDR32(u8ModuleIdx)     (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x6CUL)

#define WWDT_INT_EN_CLR_ADDR32(u8ModuleIdx)     (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x70UL)

#define WWDT_INT_RAW_STAT_ADDR32(u8ModuleIdx)   (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x74UL)

#define WWDT_INT_STAT_ADDR32(u8ModuleIdx)       (WWDT_BASE_ADDR32[u8ModuleIdx] + (uint32)0x78UL)


#define WWDT_MIN_VALUE_TIMEOUT_U32              ((uint32)0xFFFFUL)


#define WWDT_FIXED_SERVICE_SEQ1_U32             (0x61696370UL)
#define WWDT_FIXED_SERVICE_SEQ2_U32             (0x00000000UL)


#define WWDT_WDG_ENABLED_U32                    (0x00000001UL)

#define WWDT_WDG_WINDOW_ENABLED_U32             (0x00000001UL)

#define WWDT_WDG_TOR_START_SET_U32              (0x00000001UL)

#define WWDT_WDG_CLR_INTERRUPT_U32              (0x00000001UL)

#define WWDT_WDG_MASK_INTERRUPT_U32             (0x00000001UL)

#define WWDT_WDG_ENABLE_INTERRUPT_U32           (0x00000001UL)

#define WWDT_WDG_INT_RAW_STATUS_U32             (0x00000001UL)

#define WWDT_WDG_INT_STATUS_U32                 (0x00000001UL)



#ifdef __cplusplus
}
#endif

#endif  /* REG_ESYS_WWDT_H */

/** @} */
