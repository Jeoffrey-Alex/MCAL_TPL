/**
*	@file	 SchM_Fls.c
*	@version 1.0.0
*
*	@brief	 AUTOSAR Rte - module implementation
*	@details his module implements stubs for the AUTOSAR Rte
*			 This file contains sample code only. It is not part of the production code deliverables.
*
*	@addtogroup RTE_MODULE
*	@{
*/
/*==================================================================================================
*	Project				 : AUTOSAR 4.4 MCAL
*	Platform			 : M57
*	Peripheral			 : FLS
*	Dependencies		 : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*	All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*										  INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"
#include "Mcal.h"
#include "SchM_Fls.h"

/*==================================================================================================
*										LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*									   FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*						   LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*										LOCAL VARIABLES
==================================================================================================*/
#define RTE_START_SEC_VAR_NO_INIT_32
#include "Rte_MemMap.h"
static volatile uint32 reentry_guard_000 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_001 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_002 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_003 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_004 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_005 = 0; /**< @brief guard for the msr variable against overwrite*/

#define RTE_STOP_SEC_VAR_NO_INIT_32
#include "Rte_MemMap.h"
/*==================================================================================================
*										GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*										GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*									LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*									GLOBAL FUNCTION PROTOTYPES
==================================================================================================*/
#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"
/*================================================================================================*/
/**
* @brief   This function is called to allow FLS to enter the specific critical region.
* @details This is a local function stub only.
*
* @param[in]	 void	  No input parameters
* @return		 void	  This function does not return anything
*
* @pre	None
* @post None
*
*/
void SchM_Enter_Fls_FLS_EXCLUSIVE_AREA_000(void)
{
    if(0UL == reentry_guard_000)
    {
        SuspendAllInterrupts();
    }
    reentry_guard_000++;
}

void SchM_Enter_Fls_FLS_EXCLUSIVE_AREA_001(void)
{
    if(0UL == reentry_guard_001)
    {
        SuspendAllInterrupts();
    }
    reentry_guard_001++;
}

void SchM_Enter_Fls_FLS_EXCLUSIVE_AREA_002(void)
{
    if(0UL == reentry_guard_002)
    {
        SuspendAllInterrupts();
    }
    reentry_guard_002++;
}

void SchM_Enter_Fls_FLS_EXCLUSIVE_AREA_003(void)
{
    if(0UL == reentry_guard_003)
    {
        SuspendAllInterrupts();
    }
    reentry_guard_003++;
}

void SchM_Enter_Fls_FLS_EXCLUSIVE_AREA_004(void)
{
    if(0UL == reentry_guard_004)
    {
        SuspendAllInterrupts();
    }
    reentry_guard_004++;
}

void SchM_Enter_Fls_FLS_EXCLUSIVE_AREA_005(void)
{
    if(0UL == reentry_guard_005)
    {
        SuspendAllInterrupts();
    }
    reentry_guard_005++;
}

/*================================================================================================*/
/**
* @brief   This function is called to allow FLS to exit the specific critical region.
* @details This is a local function stub only. It will resume interrupts if no other
*		   critical area is still executing.
*
* @param[in]	 void	  No input parameters
* @return		 void	  This function does not return anything
*
* @pre	None
* @post None
*
*/
void SchM_Exit_Fls_FLS_EXCLUSIVE_AREA_000(void)
{
    if (reentry_guard_000 > 0UL)
    {
        reentry_guard_000--;

        if (reentry_guard_000 == 0UL)
        {
            ResumeAllInterrupts();
        }
    }
}

void SchM_Exit_Fls_FLS_EXCLUSIVE_AREA_001(void)
{
    if (reentry_guard_001 > 0UL)
    {
        reentry_guard_001--;

        if (reentry_guard_001 == 0UL)
        {
            ResumeAllInterrupts();
        }
    }
}

void SchM_Exit_Fls_FLS_EXCLUSIVE_AREA_002(void)
{
    if (reentry_guard_002 > 0UL)
    {
        reentry_guard_002--;

        if (reentry_guard_002 == 0UL)
        {
            ResumeAllInterrupts();
        }
    }
}

void SchM_Exit_Fls_FLS_EXCLUSIVE_AREA_003(void)
{
    if (reentry_guard_003 > 0UL)
    {
        reentry_guard_003--;

        if (reentry_guard_003 == 0UL)
        {
            ResumeAllInterrupts();
        }
    }
}

void SchM_Exit_Fls_FLS_EXCLUSIVE_AREA_004(void)
{
    if (reentry_guard_004 > 0UL)
    {
        reentry_guard_004--;

        if (reentry_guard_004 == 0UL)
        {
            ResumeAllInterrupts();
        }
    }
}

void SchM_Exit_Fls_FLS_EXCLUSIVE_AREA_005(void)
{
    if (reentry_guard_005 > 0UL)
    {
        reentry_guard_005--;

        if (reentry_guard_005 == 0UL)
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
