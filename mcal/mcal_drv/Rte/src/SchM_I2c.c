/**
*   @file    SchM_I2c.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Rte - module implementation
*   @details his module implements stubs for the AUTOSAR Rte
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

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                         INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"
#include "Mcal.h"
#include "SchM_I2c.h"

/*==================================================================================================
*                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/
#define SCHM_I2C_AR_RELEASE_MAJOR_VERSION_C     4
#define SCHM_I2C_AR_RELEASE_MINOR_VERSION_C     4
#define SCHM_I2C_AR_RELEASE_REVISION_VERSION_C  0
#define SCHM_I2C_SW_MAJOR_VERSION_C             1
#define SCHM_I2C_SW_MINOR_VERSION_C             0
#define SCHM_I2C_SW_PATCH_VERSION_C             0
/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL VARIABLES
==================================================================================================*/
#define RTE_START_SEC_VAR_NO_INIT_32
#include "Rte_MemMap.h"

static volatile uint32 reentry_guard_00 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_01 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_02 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_03 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_04 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_05 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_06 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_07 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_08 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_09 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_10 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_11 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_12 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_13 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_14 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_15 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_16 = 0; /**< @brief guard for the msr variable against overwrite*/

#define RTE_STOP_SEC_VAR_NO_INIT_32
#include "Rte_MemMap.h"
/*==================================================================================================
*                                       GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                       GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"
/*================================================================================================*/
/**
* @brief   This function is called to allow I2C to enter the specific critical region.
* @details This is a local function stub only.
*
* @param[in]     void     No input parameters
* @return        void     This function does not return anything
*
* @pre  None
* @post None
*
*/
void SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_00(void)
{
    if(0UL == reentry_guard_00)
    {
         SuspendAllInterrupts();
    }
    reentry_guard_00++;
}

void SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_01(void)
{
    if(0UL == reentry_guard_01)
    {
         SuspendAllInterrupts();
    }
    reentry_guard_01++;
}

void SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_02(void)
{
    if(0UL == reentry_guard_02)
    {
         SuspendAllInterrupts();
    }
    reentry_guard_02++;
}

void SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_03(void)
{
    if(0UL == reentry_guard_03)
    {
         SuspendAllInterrupts();
    }
    reentry_guard_03++;
}
void SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_04(void)
{
    if(0UL == reentry_guard_04)
    {
         SuspendAllInterrupts();
    }
    reentry_guard_04++;
}
void SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_05(void)
{
    if(0UL == reentry_guard_05)
    {
         SuspendAllInterrupts();
    }
    reentry_guard_05++;
}
void SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_06(void)
{
    if(0UL == reentry_guard_06)
    {
         SuspendAllInterrupts();
    }
    reentry_guard_06++;
}
void SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_07(void)
{
    if(0UL == reentry_guard_07)
    {
         SuspendAllInterrupts();
    }
    reentry_guard_07++;
}
void SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_08(void)
{
    if(0UL == reentry_guard_08)
    {
         SuspendAllInterrupts();
    }
    reentry_guard_08++;
}
void SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_09(void)
{
    if(0UL == reentry_guard_09)
    {
         SuspendAllInterrupts();
    }
    reentry_guard_09++;
}
void SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_10(void)
{
    if(0UL == reentry_guard_10)
    {
         SuspendAllInterrupts();
    }
    reentry_guard_10++;
}
void SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_11(void)
{
    if(0UL == reentry_guard_11)
    {
         SuspendAllInterrupts();
    }
    reentry_guard_11++;
}
void SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_12(void)
{
    if(0UL == reentry_guard_12)
    {
         SuspendAllInterrupts();
    }
    reentry_guard_12++;
}
void SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_13(void)
{
    if(0UL == reentry_guard_13)
    {
         SuspendAllInterrupts();
    }
    reentry_guard_13++;
}
void SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_14(void)
{
    if(0UL == reentry_guard_14)
    {
         SuspendAllInterrupts();
    }
    reentry_guard_14++;
}
void SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_15(void)
{
    if(0UL == reentry_guard_15)
    {
         SuspendAllInterrupts();
    }
    reentry_guard_15++;
}

void SchM_Enter_I2c_I2C_EXCLUSIVE_AREA_16(void)
{
    if(0UL == reentry_guard_16)
    {
         SuspendAllInterrupts();
    }
    reentry_guard_16++;
}

/*================================================================================================*/
/**
* @brief   This function is called to allow I2C to exit the specific critical region.
* @details This is a local function stub only. It will resume interrupts if no other
*          critical area is still executing.
*
* @param[in]     void     No input parameters
* @return        void     This function does not return anything
*
* @pre  None
* @post None
*
*/
void SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_00(void)
{
    reentry_guard_00--;
    if ((0UL == reentry_guard_00))         /*if interrupts were enabled*/
    {
      ResumeAllInterrupts();
    }
}
void SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_01(void)
{
    reentry_guard_01--;
    if ((0UL == reentry_guard_01))         /*if interrupts were enabled*/
    {
      ResumeAllInterrupts();
    }
}
void SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_02(void)
{
    reentry_guard_02--;
    if ((0UL == reentry_guard_02))         /*if interrupts were enabled*/
    {
      ResumeAllInterrupts();
    }
}
void SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_03(void)
{
    reentry_guard_03--;
    if ((0UL == reentry_guard_03))         /*if interrupts were enabled*/
    {
      ResumeAllInterrupts();
    }
}
void SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_04(void)
{
    reentry_guard_04--;
    if ((0UL == reentry_guard_04))         /*if interrupts were enabled*/
    {
      ResumeAllInterrupts();
    }
}
void SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_05(void)
{
    reentry_guard_05--;
    if ((0UL == reentry_guard_05))         /*if interrupts were enabled*/
    {
      ResumeAllInterrupts();
    }
}
void SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_06(void)
{
    reentry_guard_06--;
    if ((0UL == reentry_guard_06))         /*if interrupts were enabled*/
    {
      ResumeAllInterrupts();
    }
}
void SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_07(void)
{
    reentry_guard_07--;
    if ((0UL == reentry_guard_07))         /*if interrupts were enabled*/
    {
      ResumeAllInterrupts();
    }
}
void SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_08(void)
{
    reentry_guard_08--;
    if ((0UL == reentry_guard_08))         /*if interrupts were enabled*/
    {
      ResumeAllInterrupts();
    }
}
void SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_09(void)
{
    reentry_guard_09--;
    if ((0UL == reentry_guard_09))         /*if interrupts were enabled*/
    {
      ResumeAllInterrupts();
    }
}
void SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_10(void)
{
    reentry_guard_10--;
    if ((0UL == reentry_guard_10))         /*if interrupts were enabled*/
    {
      ResumeAllInterrupts();
    }
}
void SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_11(void)
{
    reentry_guard_11--;
    if ((0UL == reentry_guard_11))         /*if interrupts were enabled*/
    {
      ResumeAllInterrupts();
    }
}
void SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_12(void)
{
    reentry_guard_12--;
    if ((0UL == reentry_guard_12))         /*if interrupts were enabled*/
    {
      ResumeAllInterrupts();
    }
}
void SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_13(void)
{
    reentry_guard_13--;
    if ((0UL == reentry_guard_13))         /*if interrupts were enabled*/
    {
      ResumeAllInterrupts();
    }
}
void SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_14(void)
{
    reentry_guard_14--;
    if ((0UL == reentry_guard_14))         /*if interrupts were enabled*/
    {
      ResumeAllInterrupts();
    }
}
void SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_15(void)
{
    reentry_guard_15--;
    if ((0UL == reentry_guard_15))         /*if interrupts were enabled*/
    {
      ResumeAllInterrupts();
    }
}
void SchM_Exit_I2c_I2C_EXCLUSIVE_AREA_16(void)
{
    reentry_guard_16--;
    if ((0UL == reentry_guard_16))         /*if interrupts were enabled*/
    {
      ResumeAllInterrupts();
    }
}

#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"

#ifdef __cplusplus
}
#endif

/** @} */
