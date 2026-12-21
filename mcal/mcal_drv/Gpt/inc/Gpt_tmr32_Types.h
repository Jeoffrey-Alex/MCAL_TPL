/**
*   @file    Gpt_tmr32_Types.h
*   @version 1.0.2
*
*   @brief   AUTOSAR Gpt - Tmr32 driver header file.
*   @details Tmr32 driver defines which need to be exported to external application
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

#ifndef GPT_TMR32_TYPES_H
#define GPT_TMR32_TYPES_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @brief Parameters that shall be published within the Gpt driver header file and also in the
*       module's description file
* @{
*/
#define GPT_TMR32_TYPES_VENDOR_ID                       212
#define GPT_TMR32_TYPES_AR_RELEASE_MAJOR_VERSION        4
#define GPT_TMR32_TYPES_AR_RELEASE_MINOR_VERSION        4
#define GPT_TMR32_TYPES_AR_RELEASE_REVISION_VERSION     0
#define GPT_TMR32_TYPES_SW_MAJOR_VERSION                1
#define GPT_TMR32_TYPES_SW_MINOR_VERSION                0
#define GPT_TMR32_TYPES_SW_PATCH_VERSION                3

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/**
* @{
* @brief TMR32 modules and channels encoding and decoding defines
*/
#define TMR32_MOD_MASK_U8       ((uint8)0xF0U)
#define TMR32_MOD_SHIFT         ((uint8)4U)
#define TMR32_CH_MASK_U8        ((uint8)0x0FU)
#define TMR32_CH_SHIFT          ((uint8)0U)


/**
* @{
* @brief TMR32 Channels defines
*/
/* 0x00U */
#define TMR32_4_CH_0            ((uint8)(0U << TMR32_MOD_SHIFT) + (uint8)0U)

/* 0x10U */
#define TMR32_5_CH_0            ((uint8)(1U << TMR32_MOD_SHIFT) + (uint8)0U)

/* 0x20U */
#define TMR32_6_CH_0            ((uint8)(2U << TMR32_MOD_SHIFT) + (uint8)0U)

/* 0x30U */
#define TMR32_7_CH_0            ((uint8)(3U << TMR32_MOD_SHIFT) + (uint8)0U)

/* 0x40U */
#define TMR32_8_CH_0            ((uint8)(4U << TMR32_MOD_SHIFT) + (uint8)0U)

/* 0x50U */
#define TMR32_9_CH_0            ((uint8)(5U << TMR32_MOD_SHIFT) + (uint8)0U)

/* 0x60U */
#define TMR32_10_CH_0           ((uint8)(6U << TMR32_MOD_SHIFT) + (uint8)0U)

/* 0x70U */
#define TMR32_11_CH_0           ((uint8)(7U << TMR32_MOD_SHIFT) + (uint8)0U)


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

#ifdef __cplusplus
}
#endif

#endif /*GPT_TMR32_TYPES_H*/

/** @} */
