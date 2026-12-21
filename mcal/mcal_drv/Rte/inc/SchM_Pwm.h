/**
*   @file    SchM_Pwm.h
*   @version 1.0.5
*
*   @brief   AUTOSAR Rte - module interface
*   @details This file contains the functions prototypes and data types of the AUTOSAR Rte.
*            This file contains sample code only. It is not part of the production code deliverables.
*
*   @addtogroup RTE_MODULE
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

#ifndef SCHM_PWM_H
#define SCHM_PWM_H

#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                         INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/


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

/*==================================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"

extern void  SchM_Enter_Pwm_PWM_EXCLUSIVE_AREA_00(void);
extern void  SchM_Enter_Pwm_PWM_EXCLUSIVE_AREA_01(void);
extern void  SchM_Enter_Pwm_PWM_EXCLUSIVE_AREA_02(void);
extern void  SchM_Enter_Pwm_PWM_EXCLUSIVE_AREA_03(void);
extern void  SchM_Enter_Pwm_PWM_EXCLUSIVE_AREA_04(void);
extern void  SchM_Enter_Pwm_PWM_EXCLUSIVE_AREA_05(void);
extern void  SchM_Enter_Pwm_PWM_EXCLUSIVE_AREA_06(void);
extern void  SchM_Enter_Pwm_PWM_EXCLUSIVE_AREA_07(void);
extern void  SchM_Enter_Pwm_PWM_EXCLUSIVE_AREA_08(void);
extern void  SchM_Enter_Pwm_PWM_EXCLUSIVE_AREA_09(void);
extern void  SchM_Enter_Pwm_PWM_EXCLUSIVE_AREA_10(void);
extern void  SchM_Enter_Pwm_PWM_EXCLUSIVE_AREA_11(void);
extern void  SchM_Enter_Pwm_PWM_EXCLUSIVE_AREA_12(void);
extern void  SchM_Enter_Pwm_PWM_EXCLUSIVE_AREA_13(void);
extern void  SchM_Enter_Pwm_PWM_EXCLUSIVE_AREA_14(void);
extern void  SchM_Enter_Pwm_PWM_EXCLUSIVE_AREA_15(void);


extern void  SchM_Exit_Pwm_PWM_EXCLUSIVE_AREA_00(void);
extern void  SchM_Exit_Pwm_PWM_EXCLUSIVE_AREA_01(void);
extern void  SchM_Exit_Pwm_PWM_EXCLUSIVE_AREA_02(void);
extern void  SchM_Exit_Pwm_PWM_EXCLUSIVE_AREA_03(void);
extern void  SchM_Exit_Pwm_PWM_EXCLUSIVE_AREA_04(void);
extern void  SchM_Exit_Pwm_PWM_EXCLUSIVE_AREA_05(void);
extern void  SchM_Exit_Pwm_PWM_EXCLUSIVE_AREA_06(void);
extern void  SchM_Exit_Pwm_PWM_EXCLUSIVE_AREA_07(void);
extern void  SchM_Exit_Pwm_PWM_EXCLUSIVE_AREA_08(void);
extern void  SchM_Exit_Pwm_PWM_EXCLUSIVE_AREA_09(void);
extern void  SchM_Exit_Pwm_PWM_EXCLUSIVE_AREA_10(void);
extern void  SchM_Exit_Pwm_PWM_EXCLUSIVE_AREA_11(void);
extern void  SchM_Exit_Pwm_PWM_EXCLUSIVE_AREA_12(void);
extern void  SchM_Exit_Pwm_PWM_EXCLUSIVE_AREA_13(void);
extern void  SchM_Exit_Pwm_PWM_EXCLUSIVE_AREA_14(void);
extern void  SchM_Exit_Pwm_PWM_EXCLUSIVE_AREA_15(void);

#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* SCHM_PWM_H */

/** @} */
