/**
*   @file    Reg_eSys_tmr32.h
*   @version 1.0.2
*
*   @brief   AUTOSAR Gpt - tmr32 driver header file.
*   @details tmr32 module register description.
*
*   @addtogroup GPT_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : tmr32
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef REG_ESYS_TMR32_H
#define REG_ESYS_TMR32_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Reg_eSys_Common.h"
#include "Gpt_tmr32_Types.h"

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @brief Parameters that shall be published within the Gpt driver header file and also in the
*       module's description file
* @{
*/
#define REG_ESYS_TMR32_VENDOR_ID                       212
#define REG_ESYS_TMR32_AR_RELEASE_MAJOR_VERSION        4
#define REG_ESYS_TMR32_AR_RELEASE_MINOR_VERSION        4
#define REG_ESYS_TMR32_AR_RELEASE_REVISION_VERSION     0
#define REG_ESYS_TMR32_SW_MAJOR_VERSION                1
#define REG_ESYS_TMR32_SW_MINOR_VERSION                0
#define REG_ESYS_TMR32_SW_PATCH_VERSION                3

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if Reg_eSys_tmr32.h header file and Gpt_tmr32_Types.h header file are of the same vendor */
#if (REG_ESYS_TMR32_VENDOR_ID != GPT_TMR32_TYPES_VENDOR_ID)
    #error "Reg_eSys_tmr32.h and Gpt_tmr32_Types.h have different vendor ids"
#endif
/* Check if Reg_eSys_tmr32.h header file and Gpt_tmr32_Types.h header file are of the same Autosar version */
#if ((REG_ESYS_TMR32_AR_RELEASE_MAJOR_VERSION != GPT_TMR32_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (REG_ESYS_TMR32_AR_RELEASE_MINOR_VERSION != GPT_TMR32_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (REG_ESYS_TMR32_AR_RELEASE_REVISION_VERSION != GPT_TMR32_TYPES_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Reg_eSys_tmr32.h and Gpt_tmr32_Types.h are different"
#endif
/* Check if GReg_eSys_tmr32.h header file and Gpt_tmr32_Types.h header file are of the same Software version */
#if ((REG_ESYS_TMR32_SW_MAJOR_VERSION != GPT_TMR32_TYPES_SW_MAJOR_VERSION) || \
     (REG_ESYS_TMR32_SW_MINOR_VERSION != GPT_TMR32_TYPES_SW_MINOR_VERSION) || \
     (REG_ESYS_TMR32_SW_PATCH_VERSION != GPT_TMR32_TYPES_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Reg_eSys_tmr32.h and Gpt_tmr32_Types.h are different"
#endif
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/
#define GPT_START_SEC_CONST_32
/** @violates @ref REG_ESYS_TMR32_H_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"

/**
* @brief Maximum possible number of TMR32 modules
*/
#define TMR32_MODULE_NUM_MAX_U8          (8U)

/**
* @brief TMR32 base address array declaration
*/
extern const uint32 TMR32_BASE_ADDR32[TMR32_MODULE_NUM_MAX_U8];

#define GPT_STOP_SEC_CONST_32
/** @violates @ref REG_ESYS_TMR32_H_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"

/*==================================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/** @violates @ref REG_ESYS_TMR32_H_REF_1 Use of function like macro */
#define TMR32_MODULE_INDEX_U32(ch)                  (((ch) & TMR32_MOD_MASK_U8) >> TMR32_MOD_SHIFT)

/** @violates @ref REG_ESYS_TMR32_H_REF_1 Use of function like macro */
#define TMR32_CHANNEL_INDEX_U32(ch)                 ((ch) & TMR32_CH_MASK_U8)


/**
* @{
* @brief Tmr32 Timer Module (TMR32) Registers address
*/
/* Current counter value register address */
#define TMR32_CNT_VAL_REG_ADDR32(u8ModuleIdx)       (TMR32_BASE_ADDR32[(u8ModuleIdx)])

/* Config value register address */
#define TMR32_CFG_VAL_REG_ADDR32(u8ModuleIdx)       (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0004UL)
#define TMR32_CFG_VAL_SET_REG_ADDR32(u8ModuleIdx)   (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0008UL)
#define TMR32_CFG_VAL_CLR_REG_ADDR32(u8ModuleIdx)   (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x000CUL)

/* Update config value register address */
#define TMR32_CFG_UPDATE_REG_ADDR32(u8ModuleIdx)    (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0010UL)

/* Timer enable register address */
#define TMR32_TMR_EN_REG_ADDR32(u8ModuleIdx)        (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0014UL)
#define TMR32_TMR_EN_SET_REG_ADDR32(u8ModuleIdx)    (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0018UL)
#define TMR32_TMR_EN_CLR_REG_ADDR32(u8ModuleIdx)    (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x001CUL)

/* Timer interrupt enable register address */
#define TMR32_INT_EN_REG_ADDR32(u8ModuleIdx)        (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0020UL)
#define TMR32_INT_EN_SET_REG_ADDR32(u8ModuleIdx)    (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0024UL)
#define TMR32_INT_EN_CLR_REG_ADDR32(u8ModuleIdx)    (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0028UL)

/* Timer interrupt mask register address */
#define TMR32_INT_MASK_REG_ADDR32(u8ModuleIdx)      (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x002CUL)
#define TMR32_INT_MASK_SET_REG_ADDR32(u8ModuleIdx)  (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0030UL)
#define TMR32_INT_MASK_CLR_REG_ADDR32(u8ModuleIdx)  (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0034UL)

/* Timer interrupt clear register address */
#define TMR32_INT_CLR_REG_ADDR32(u8ModuleIdx)       (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0038UL)

/* Timer interrupt raw status register address */
#define TMR32_INT_RAW_REG_ADDR32(u8ModuleIdx)       (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x003CUL)
#define TMR32_INT_RAW_SET_REG_ADDR32(u8ModuleIdx)   (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0040UL)
#define TMR32_INT_RAW_CLR_REG_ADDR32(u8ModuleIdx)   (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0044UL)

/* Timer interrupt status with mask register address */
#define TMR32_INT_STS_REG_ADDR32(u8ModuleIdx)       (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0048UL)
#define TMR32_INT_STS_SET_REG_ADDR32(u8ModuleIdx)   (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x004CUL)
#define TMR32_INT_STS_CLR_REG_ADDR32(u8ModuleIdx)   (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0050UL)

/* Software timestamp lock0 register address */
#define TMR32_SW_TIMSTP_LK0_REG_ADDR32(u8ModuleIdx) (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0054UL)

/* Software timestamp lock1 register address */
#define TMR32_SW_TIMSTP_LK1_REG_ADDR32(u8ModuleIdx) (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0058UL)

/* Timestamp0 which software locked register address */
#define TMR32_TIMESTAMP0_REG_ADDR32(u8ModuleIdx)    (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x005CUL)

/* Timestamp1 which software locked register address */
#define TMR32_TIMESTAMP1_REG_ADDR32(u8ModuleIdx)    (TMR32_BASE_ADDR32[(u8ModuleIdx)] + (uint32)0x0060UL)


/**
* @brief TMR32 registers - bitfield mask and shift defines.
*/
/* Write 1 clear bit */
#define TMR32_CFG_UPDATE_MASK_U32                   ((uint32)0x00000001UL)

/* Read and Write bit */
#define TMR32_TMR_EN_MASK_U32                       ((uint32)0x00000001UL)

/* Read and Write bit */
#define TMR32_INT_EN_MASK_U32                       ((uint32)0x00000001UL)

/* Read and Write bit */
#define TMR32_INT_MASK_U32                          ((uint32)0x00000001UL)

/* Write 1 clear bit */
#define TMR32_INT_CLEAR_MASK_U32                    ((uint32)0x00000001UL)

/* Read only bit */
#define TMR32_INT_RAW_STS_MASK_U32                  ((uint32)0x00000001UL)

/* Read only bit */
#define TMR32_INT_STS_WITH_MASK_U32                 ((uint32)0x00000001UL)



/*==================================================================================================
                                             ENUMS
==================================================================================================*/

/*==================================================================================================
                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
                                     FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /*REG_ESYS_TMR32_H*/

/** @} */
