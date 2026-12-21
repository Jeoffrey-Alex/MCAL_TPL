/**
*   @file    Icu_Reg_Gpio.h
*   @implements Icu_Reg_Gpio.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Icu high level header.
*   @details Icu driver header file, containing the Autosar API specification and other variables
*              and functions that are exported by the Icu driver.
*
*   @addtogroup Icu_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : GPIO
*   Dependencies         : none
*
*
*   (c) Copyright 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifndef DIO_REG_GPIO_H_
#define DIO_REG_GPIO_H_

#ifdef __cplusplus
extern "C"{
#endif

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Reg_eSys.h"

/*=================================================================================================
*                               DEFINES AND MACROS
=================================================================================================*/
/* 0x700000 */
#define GPIO_GROUP1_BASE_ADDR							AXERA_GPIO_1_BASEADDR
#define GPIO_GROUPn_BASE_ADDR(n)						(GPIO_GROUP1_BASE_ADDR + (uint32)0x1000U * (n-1))

/* Offset of GPIO registers from GPIOx base address */
#define  GPIO_PROTECT_ACCESS_OFFSET_U32                 ((uint32)0x00U)
#define  GPIO_PORTAn_FUNC_OFFSET_U32(n)                 ((uint32)(0x04U + (0x04U * (uint32)(n))))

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

