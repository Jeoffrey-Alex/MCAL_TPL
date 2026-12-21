/**
*   @file    SchM_Diag.c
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
#include "SchM_Diag.h"

/*==================================================================================================
*                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/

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
* @brief   This function is called to allow DIAG to enter the specific critical region.
* @details This is a local function stub only.
*
* @param[in]     void     No input parameters
* @return        void     This function does not return anything
*
* @pre  None
* @post None
*
*/
void SchM_Enter_Diag_DIAG_EXCLUSIVE_AREA_00(void)
{
    if (reentry_guard_00 == 0UL)
    {
        SuspendAllInterrupts();
    }

    reentry_guard_00++;
}
void SchM_Enter_Diag_DIAG_EXCLUSIVE_AREA_01(void)
{
    if (reentry_guard_01 == 0UL)
    {
        SuspendAllInterrupts();
    }

    reentry_guard_01++;
}
void SchM_Enter_Diag_DIAG_EXCLUSIVE_AREA_02(void)
{
    if (reentry_guard_02 == 0UL)
    {
        SuspendAllInterrupts();
    }

    reentry_guard_02++;
}
void SchM_Enter_Diag_DIAG_EXCLUSIVE_AREA_03(void)
{
    if (reentry_guard_03 == 0UL)
    {
        SuspendAllInterrupts();
    }

    reentry_guard_03++;
}
void SchM_Enter_Diag_DIAG_EXCLUSIVE_AREA_04(void)
{
    if (reentry_guard_04 == 0UL)
    {
        SuspendAllInterrupts();
    }

    reentry_guard_04++;
}
void SchM_Enter_Diag_DIAG_EXCLUSIVE_AREA_05(void)
{
    if (reentry_guard_05 == 0UL)
    {
        SuspendAllInterrupts();
    }

    reentry_guard_05++;
}
void SchM_Enter_Diag_DIAG_EXCLUSIVE_AREA_06(void)
{
    if (reentry_guard_06 == 0UL)
    {
        SuspendAllInterrupts();
    }

    reentry_guard_06++;
}
void SchM_Enter_Diag_DIAG_EXCLUSIVE_AREA_07(void)
{
    if (reentry_guard_07 == 0UL)
    {
        SuspendAllInterrupts();
    }

    reentry_guard_07++;
}
void SchM_Enter_Diag_DIAG_EXCLUSIVE_AREA_08(void)
{
    if (reentry_guard_08 == 0UL)
    {
        SuspendAllInterrupts();
    }

    reentry_guard_08++;
}


/*================================================================================================*/
/**
* @brief   This function is called to allow DIAG to exit the specific critical region.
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
FUNC (void, RTE_CODE) SchM_Exit_Diag_DIAG_EXCLUSIVE_AREA_00(void)
{
    if (reentry_guard_00 > 0UL)
    {
        reentry_guard_00--;

        if (reentry_guard_00 == 0UL)
        {
            ResumeAllInterrupts();
        }
    }
}
FUNC (void, RTE_CODE) SchM_Exit_Diag_DIAG_EXCLUSIVE_AREA_01(void)
{
    if (reentry_guard_01 > 0UL)
    {
        reentry_guard_01--;

        if (reentry_guard_01 == 0UL)
        {
            ResumeAllInterrupts();
        }
    }
}
FUNC (void, RTE_CODE) SchM_Exit_Diag_DIAG_EXCLUSIVE_AREA_02(void)
{
    if (reentry_guard_02 > 0UL)
    {
        reentry_guard_02--;

        if (reentry_guard_02 == 0UL)
        {
            ResumeAllInterrupts();
        }
    }
}
FUNC (void, RTE_CODE) SchM_Exit_Diag_DIAG_EXCLUSIVE_AREA_03(void)
{
    if (reentry_guard_03 > 0UL)
    {
        reentry_guard_03--;

        if (reentry_guard_03 == 0UL)
        {
            ResumeAllInterrupts();
        }
    }
}
FUNC (void, RTE_CODE) SchM_Exit_Diag_DIAG_EXCLUSIVE_AREA_04(void)
{
    if (reentry_guard_04 > 0UL)
    {
        reentry_guard_04--;

        if (reentry_guard_04 == 0UL)
        {
            ResumeAllInterrupts();
        }
    }
}
FUNC (void, RTE_CODE) SchM_Exit_Diag_DIAG_EXCLUSIVE_AREA_05(void)
{
    if (reentry_guard_05 > 0UL)
    {
        reentry_guard_05--;

        if (reentry_guard_05 == 0UL)
        {
            ResumeAllInterrupts();
        }
    }
}
FUNC (void, RTE_CODE) SchM_Exit_Diag_DIAG_EXCLUSIVE_AREA_06(void)
{
    if (reentry_guard_06 > 0UL)
    {
        reentry_guard_06--;

        if (reentry_guard_06 == 0UL)
        {
            ResumeAllInterrupts();
        }
    }
}
FUNC (void, RTE_CODE) SchM_Exit_Diag_DIAG_EXCLUSIVE_AREA_07(void)
{
    if (reentry_guard_07 > 0UL)
    {
        reentry_guard_07--;

        if (reentry_guard_07 == 0UL)
        {
            ResumeAllInterrupts();
        }
    }
}
FUNC (void, RTE_CODE) SchM_Exit_Diag_DIAG_EXCLUSIVE_AREA_08(void)
{
    if (reentry_guard_08 > 0UL)
    {
        reentry_guard_08--;

        if (reentry_guard_08 == 0UL)
        {
            ResumeAllInterrupts();
        }
    }
}
#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"

#ifdef __cplusplus
}
#endif

/** @} */
