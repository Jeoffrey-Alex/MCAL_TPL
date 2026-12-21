/**
*   @file    Dio_Reg_Gpio.h
*   @implements Dio_Reg_Gpio.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Dio high level header.
*   @details DIO driver header file, containing the Autosar API specification and other variables
*              and functions that are exported by the DIO driver.
*
*   @addtogroup DIO_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : GPIO
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifndef DIO_REG_GPIO_H
#define DIO_REG_GPIO_H

#ifdef __cplusplus
extern "C"{
#endif

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Reg_eSys_Common.h"


/*=================================================================================================
*                               DEFINES AND MACROS
=================================================================================================*/
/* Offset of GPIO registers from GPIOx base address */
#define  GPIO_PROTECT_ACCESS_OFFSET_U32                 ((uint32)0x00U)
#define  GPIO_PORTA0_FUNC_OFFSET_U32                    ((uint32)0x04U)
#define  GPIO_PORTA1_FUNC_OFFSET_U32                    ((uint32)0x08U)
#define  GPIO_PORTA2_FUNC_OFFSET_U32                    ((uint32)0x0CU)
#define  GPIO_PORTA3_FUNC_OFFSET_U32                    ((uint32)0x10U)
#define  GPIO_PORTA4_FUNC_OFFSET_U32                    ((uint32)0x14U)
#define  GPIO_PORTA5_FUNC_OFFSET_U32                    ((uint32)0x18U)
#define  GPIO_PORTA6_FUNC_OFFSET_U32                    ((uint32)0x1CU)
#define  GPIO_PORTA7_FUNC_OFFSET_U32                    ((uint32)0x20U)
#define  GPIO_PORTA8_FUNC_OFFSET_U32                    ((uint32)0x24U)
#define  GPIO_PORTA9_FUNC_OFFSET_U32                    ((uint32)0x28U)
#define  GPIO_PORTA10_FUNC_OFFSET_U32                   ((uint32)0x2CU)
#define  GPIO_PORTA11_FUNC_OFFSET_U32                   ((uint32)0x30U)
#define  GPIO_PORTA12_FUNC_OFFSET_U32                   ((uint32)0x34U)
#define  GPIO_PORTA13_FUNC_OFFSET_U32                   ((uint32)0x38U)
#define  GPIO_PORTA14_FUNC_OFFSET_U32                   ((uint32)0x3CU)
#define  GPIO_PORTA15_FUNC_OFFSET_U32                   ((uint32)0x40U)
#define  GPIO_PORTA16_FUNC_OFFSET_U32                   ((uint32)0x44U)
#define  GPIO_PORTA17_FUNC_OFFSET_U32                   ((uint32)0x48U)
#define  GPIO_PORTA18_FUNC_OFFSET_U32                   ((uint32)0x4CU)
#define  GPIO_PORTA19_FUNC_OFFSET_U32                   ((uint32)0x50U)
#define  GPIO_PORTA20_FUNC_OFFSET_U32                   ((uint32)0x54U)
#define  GPIO_PORTA21_FUNC_OFFSET_U32                   ((uint32)0x58U)
#define  GPIO_PORTA22_FUNC_OFFSET_U32                   ((uint32)0x5CU)
#define  GPIO_PORTA23_FUNC_OFFSET_U32                   ((uint32)0x60U)
#define  GPIO_PORTA24_FUNC_OFFSET_U32                   ((uint32)0x64U)
#define  GPIO_PORTA25_FUNC_OFFSET_U32                   ((uint32)0x68U)
#define  GPIO_PORTA26_FUNC_OFFSET_U32                   ((uint32)0x6CU)
#define  GPIO_PORTA27_FUNC_OFFSET_U32                   ((uint32)0x70U)
#define  GPIO_PORTA28_FUNC_OFFSET_U32                   ((uint32)0x74U)
#define  GPIO_PORTA29_FUNC_OFFSET_U32                   ((uint32)0x78U)
#define  GPIO_PORTA30_FUNC_OFFSET_U32                   ((uint32)0x7CU)
#define  GPIO_PORTA31_FUNC_OFFSET_U32                   ((uint32)0x80U)
#define  GPIO_INTSTATUS_S_OFFSET_U32                    ((uint32)0x84U)
#define  GPIO_RAW_INTSTATUS_S_OFFSET_U32                ((uint32)0x88U)
#define  GPIO_EXT_PORTA_OFFSET_U32                      ((uint32)0x8CU)
#define  GPIO_ID_CODE_OFFSET_U32                        ((uint32)0x90U)
#define  GPIO_LS_SYNC_OFFSET_U32                        ((uint32)0x94U)
#define  GPIO_VER_ID_CODE_OFFSET_U32                    ((uint32)0x98U)
#define  GPIO_CONFIG_REG2_OFFSET_U32                    ((uint32)0x9CU)
#define  GPIO_CONFIG_REG1_OFFSET_U32                    ((uint32)0xA0U)
#define  GPIO_INTSTATUS_NS_OFFSET_U32                   ((uint32)0xA4U)
#define  GPIO_RAW_INTSTATUS_NS_OFFSET_U32               ((uint32)0xA8U)

/* GPIOx base address info */
#define  AX_GPIO_1                                      (AXERA_GPIO_1_BASEADDR)
#define  AX_GPIO_2                                      (AXERA_GPIO_2_BASEADDR)
#define  AX_GPIO_3                                      (AXERA_GPIO_3_BASEADDR)


/*==================================================================================================
*                                             ENUMS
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

#endif

