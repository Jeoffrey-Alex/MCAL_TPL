/**
*   @file    SchM_I2c.h
*   @version 1.0.0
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
*   Peripheral           : I2C_DW
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef SCHM_I2C_H
#define SCHM_I2C_H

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
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define SCHM_I2C_AR_RELEASE_MAJOR_VERSION     4
#define SCHM_I2C_AR_RELEASE_MINOR_VERSION     4
#define SCHM_I2C_AR_RELEASE_REVISION_VERSION  1
#define SCHM_I2C_SW_MAJOR_VERSION             0
#define SCHM_I2C_SW_MINOR_VERSION             0
#define SCHM_I2C_SW_PATCH_VERSION             5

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

extern void  SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_00(void);
extern void  SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_01(void);
extern void  SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_02(void);
extern void  SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_03(void);
extern void  SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_04(void);
extern void  SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_05(void);
extern void  SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_06(void);
extern void  SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_07(void);
extern void  SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_08(void);
extern void  SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_09(void);
extern void  SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_10(void);
extern void  SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_11(void);
extern void  SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_12(void);
extern void  SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_13(void);
extern void  SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_14(void);
extern void  SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_15(void);
extern void  SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_16(void);


extern void  SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_00(void);
extern void  SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_01(void);
extern void  SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_02(void);
extern void  SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_03(void);
extern void  SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_04(void);
extern void  SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_05(void);
extern void  SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_06(void);
extern void  SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_07(void);
extern void  SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_08(void);
extern void  SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_09(void);
extern void  SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_10(void);
extern void  SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_11(void);
extern void  SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_12(void);
extern void  SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_13(void);
extern void  SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_14(void);
extern void  SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_15(void);
extern void  SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_16(void);

#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* SCHM_I2C_H */

/** @} */
