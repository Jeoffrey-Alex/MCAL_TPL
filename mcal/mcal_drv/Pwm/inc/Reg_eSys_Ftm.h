/**
*   @file           Reg_eSys_PWM.h
*   @version        1.0.0
*
*   @brief          AUTOSAR Mcl - PWM register and bitfield defines.
*   @details        PWM register and bitfield defines, used by driver that access the PWM resources.
*
*   @addtogroup     PWM_MODULE
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           :
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef REG_ESYS_PWM_H
#define REG_ESYS_PWM_H

#ifdef __cplusplus
extern "C" {
#endif
/**
* @page misra_violations MISRA-C:2004 violations
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters. The used compilers use more than 31 chars for
* identifiers.
*
* @section [global]
* Violates MISRA 2004 Advisory Rule 19.7, Use of function like macro.
* This violation is due to function like macro defined for register operations.
* Function like macro are used to reduce code complexity.
*
* @section Reg_eSys_PWM_H_REF_1
* Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to prevent the
* contents of a header file being included twice
* This is not a violation since all header files are protected against multiple inclusions
*
*/

/*===============================================================================================
*                                         INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
===============================================================================================*/

#include "Reg_eSys.h"

/*===============================================================================================
*                               SOURCE FILE VERSION INFORMATION
===============================================================================================*/
/**
* @{
* @file         Reg_eSys_PWM.h
*/
#define REG_ESYS_PWM_VENDOR_ID                    212
#define REG_ESYS_PWM_MODULE_ID                    121
#define REG_ESYS_PWM_AR_RELEASE_MAJOR_VERSION     4
#define REG_ESYS_PWM_AR_RELEASE_MINOR_VERSION     4
#define REG_ESYS_PWM_AR_RELEASE_REVISION_VERSION  0
#define REG_ESYS_PWM_SW_MAJOR_VERSION             1
#define REG_ESYS_PWM_SW_MINOR_VERSION             0
#define REG_ESYS_PWM_SW_PATCH_VERSION             7
/**@}*/

/*===============================================================================================
*                                      FILE VERSION CHECKS
===============================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    /* Check if Reg_eSys_PWM.h file and Reg_eSys.h are of the same Autosar version */
    #if ((REG_ESYS_PWM_AR_RELEASE_MAJOR_VERSION != REG_ESYS_AR_RELEASE_MAJOR_VERSION) || \
         (REG_ESYS_PWM_AR_RELEASE_MINOR_VERSION != REG_ESYS_AR_RELEASE_MINOR_VERSION) \
        )
        #error "AutoSar Version Numbers of Reg_eSys_PWM.h and Reg_eSys.h are different"
    #endif
#endif

/*===============================================================================================
*                                           CONSTANTS
===============================================================================================*/

/*===============================================================================================
*                                       DEFINES AND MACROS
===============================================================================================*/
#define TIMER_WIDTH_CONFIG 32

#if (TIMER_WIDTH_CONFIG == 8)
#define TIMER_WIDTH_N_U8
#elif (TIMER_WIDTH_CONFIG == 16)
#define TIMER_WIDTH_N_U16
#elif (TIMER_WIDTH_CONFIG == 32)
#define TIMER_WIDTH_N_U32
#endif

/*==================================================================================================
*                                GLOBAL DEFINES & DECLARATIONS
==================================================================================================*/

extern const uint32 PWM_u32BaseAddress[];

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define PWM_GET_BASE_ADDRESS(ModuleIdx)     ((uint32)(PWM_u32BaseAddress[ModuleIdx]))

/**
* @{
* @brief PWM Module Registers - Configuration registers.
*/
#define TIMERN_LOAD_CNT_ADDR32(ModuleIdx,nTimerId)                             (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0x0UL + (nTimerId)*0x14UL) /*Low peroid*/
#define TIMER_N_LOAD_CNT_REG_OFFSET_U32                                        ((uint32)0x00000000UL)
#define TIMERN_CURRENT_VALUE_ADDR32(ModuleIdx,nTimerId)                        (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0x4UL + (nTimerId)*0x14UL)
#define TIMERN_CTRL_REG_ADDR32(ModuleIdx,nTimerId)                             (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0x8UL + (nTimerId)*0x14UL)
#define TIMERN_EOI_ADDR32(ModuleIdx,nTimerId)                                  (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0x0CUL+ (nTimerId)*0x14UL)
#define TIMERN_INT_STA_ADDR32(ModuleIdx,nTimerId)                              (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0x10UL+ (nTimerId)*0x14UL)
#define TIMERS_INT_STA_ADDR32(ModuleIdx)                                       (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0xA0UL)
#define TIMERS_EOI_REG_ADDR32(ModuleIdx)                                       (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0xA4UL)
#define TIMERS_RAW_INT_STA_ADDR32(ModuleIdx)                                   (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0xA8UL)
#define TIMERS_COMP_VER(ModuleIdx)                                             (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0xACUL)
#define TIMERN_LOAD_CNT2_ADDR32(ModuleIdx,nTimerId)                            (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0xB0UL+ (nTimerId)*0x04UL) /*High peroid*/
#define TIMER_N_LOAD_CNT2_REG_OFFSET_U32                                       ((uint32)0x000000B0UL)
#define TIMERN_PROT_LEVEL_ADDR32(ModuleIdx,nTimerId)                           (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0xD0UL+ (nTimerId)*0x04UL)

#define TIMERS_SYNC_SEL_ADDR32(ModuleIdx)                                      (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0xD0UL)
#define TIMERN_PHASE_ADJH_ADDR32(ModuleIdx,nTimerId)                           (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0xD4UL+ (nTimerId)*0x08UL)
#define TIMERN_PHASE_ADJL_ADDR32(ModuleIdx,nTimerId)                           (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0xD8UL+ (nTimerId)*0x08UL)
#define TIMERS_SYNC_LOAD_CNT_ADDR32(ModuleIdx)                                 (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0x114UL)
#define TIMERS_SYNC_CTRL_REG_ADDR32(ModuleIdx)                                 (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0x118UL)
#define TIMERS_SYNC_LOAD_CNT2_ADDR32(ModuleIdx)                                (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0x11CUL)

#define TIMERN_LOOPBACK_RF_ADDR32(ModuleIdx,nTimerId)                          (PWM_GET_BASE_ADDRESS(ModuleIdx) + 0x13CUL+ (nTimerId)*0x04UL)

/**
@{
* @brief Timer N load Count
*/
#ifdef TIMER_WIDTH_N_U32
#define TIMER_N_LOAD_CNT_MASK_U32                ((uint32)(0xFFFFFFFFU))
#elif define TIMER_WIDTH_N_U16
#define TIMER_N_LOAD_CNT_MASK_U32                ((uint32)(0xFFFFU))
#elif define TIMER_WIDTH_N_U8
#define TIMER_N_LOAD_CNT_MASK_U32                ((uint32)(0xFFU))
#endif

/**
@{
* @brief Timer N Counter Value - bitfield mask and shift defines.
*/

#ifdef TIMER_WIDTH_N_U32
#define TIMER_N_CURRENT_VAL_MASK_U32                    ((uint32)(0xFFFFFFFFU))
#elif define TIMER_WIDTH_N_U16
#define TIMER_N_CURRENT_VAL_MASK_U32                    ((uint32)(0xFFFFU))
#elif define TIMER_WIDTH_N_U8
#define TIMER_N_CURRENT_VAL_MASK_U32                    ((uint32)(0xFFU))
#endif

/**
@{
* @brief    Timer Control Reg
*/
#define TIMER_N_CTL_TIMER_MASK                              ((uint32)(0x001FU))
#define TIMER_N_CTL_TIMER_0N100PWM_EN_RW_MASK               ((uint32)(0x0010U)) /*BIT4 0% 100% mode set, high vaild*/
#define TIMER_N_CTL_TIMER_0N100PWM_EN_SHIFT                 ((uint8)4U)

#define TIMER_N_CTL_TIMER_PWM_EN_RW_MASK                    ((uint32)(0x0008U))/*bit 3 PWM Enable, high vaild*/
#define TIMER_N_CTL_TIMER_PWM_EN_SHIFT                      ((uint8)3U)

#define TIMER_N_CTL_TIMER_INTERRUPT_RW_MASK                 ((uint32)(0x0004U))/*bit 2 interrupt mask, high vaild*/
#define TIMER_N_CTL_TIMER_INTERRUPT_SHIFT                   ((uint8)2U)

#define TIMER_N_CTL_TIMER_MODE_RW_MASK                      ((uint32)(0x0002U))/*bit 1: 0x1: user mode ,0x0: free mode*/
#define TIMER_N_CTL_TIMER_MODE_SHIFT                        ((uint8)1U)

#define TIMER_N_CTL_TIMER_ENABLE_RW_MASK                    ((uint32)(0x0001U))/*bit 0 timer enable,high vaild*/

/**
@{
* @brief    Timer n EOI read clear interrupt
*/
#define TIMER_N_EOI_INT_R_CLEAR_MASK                        ((uint32)(0x0001U))

/**
@{
* @brief    Timer Int Status Read 0X1: timmer n interrupt active / 0x0 timmer n interrupt inactive
*/
#define TIMER_N_INTSTA_R_MASK                               ((uint32)(0x0001U))

/**
@{
* @brief    Timers Int Status Read 0X1: all timmer interrupt active / 0x0 all timmer interrupt inactive
*/
#define TIMERS_INTSTA_R_MASK                                ((uint32)(0X00FF))

/**
@{
* @brief    Timers EOI read clear interrupt
*/
#define TIMERS_EOI_INT_R_CLEAR_MASK                         ((uint32)(0X00FF))
/**
@{
* @brief Timer N load Count2
*/
#ifdef TIMER_WIDTH_N_U32
#define TIMER_N_LOAD_CNT2_MASK_U32                ((uint32)(0xFFFFFFFFU))
#elif define TIMER_WIDTH_N_U16
#define TIMER_N_LOAD_CNT2_MASK_U32                ((uint32)(0xFFFFU))
#elif define TIMER_WIDTH_N_U8
#define TIMER_N_LOAD_CNT2_MASK_U32                ((uint32)(0xFFU))
#endif

/**
@{
* @brief PWMx_SYNC - Synchronization Register - bitfield mask and shift defines.
*/

#define TIMER_8_SYNC_SEL_MASK_U32           ((uint32)(1U<<7))
#ifndef TIMER_8_SYNC_SEL_SHIFT
#define TIMER_8_SYNC_SEL_SHIFT              ((uint32)(7U))
#endif

#define TIMER_7_SYNC_SEL_MASK_U32           ((uint32)(1U<<6))
#ifndef TIMER_7_SYNC_SEL_SHIFT
#define TIMER_7_SYNC_SEL_SHIFT              ((uint32)(6U))
#endif

#define TIMER_6_SYNC_SEL_MASK_U32           ((uint32)(1U<<5))
#ifndef TIMER_6_SYNC_SEL_SHIFT
#define TIMER_6_SYNC_SEL_SHIFT              ((uint32)(5U))
#endif

#define TIMER_5_SYNC_SEL_MASK_U32           ((uint32)(1U<<4))
#ifndef TIMER_5_SYNC_SEL_SHIFT
#define TIMER_5_SYNC_SEL_SHIFT              ((uint32)(4U))
#endif

#define TIMER_4_SYNC_SEL_MASK_U32           ((uint32)(1U<<3))
#ifndef TIMER_4_SYNC_SEL_SHIFT
#define TIMER_4_SYNC_SEL_SHIFT              ((uint32)(3U))
#endif

#define TIMER_3_SYNC_SEL_MASK_U32           ((uint32)(1U<<2))
#ifndef TIMER_3_SYNC_SEL_SHIFT
#define TIMER_3_SYNC_SEL_SHIFT              ((uint32)(2U))
#endif

#define TIMER_2_SYNC_SEL_MASK_U32           ((uint32)(1U<<1))
#ifndef TIMER_2_SYNC_SEL_SHIFT
#define TIMER_2_SYNC_SEL_SHIFT              ((uint32)(1U))
#endif

#define TIMER_1_SYNC_SEL_MASK_U32           ((uint32)(0U))

/**
@{
* @brief PWMx_loopback check
*/
#define TIMER_LOOPBACK_CHECK_ENBALE_MASK    ((uint32)(1U))
#define TIMER_LOOPBACK_ERROR_INJECT_MASK    ((uint32)(1U << 1))
/*==================================================================================================
*                                            ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/*===============================================================================================
*                                             ENUMS
===============================================================================================*/

/*===============================================================================================
*                            STRUCTURES AND OTHER TYPEDEFS
===============================================================================================*/

/*===============================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
===============================================================================================*/

/*===============================================================================================
                                     FUNCTION PROTOTYPES
===============================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* REG_ESYS_PWM_H */

/** @} */
