/**
*	@file	 SchM_Icu.c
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
*	Peripheral			 : ECAP WKUP EXTIRQ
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
#include "SchM_Icu.h"

/*==================================================================================================
*										LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*										LOCAL MACROS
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
static volatile uint32 reentry_guard_17 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_18 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_19 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_20 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_21 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_22 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_23 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_24 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_25 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_26 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_27 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_28 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_29 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_30 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_31 = 0; /**< @brief guard for the msr variable against overwrite*/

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
*										LOCAL FUNCTIONS
==================================================================================================*/
#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"

/*================================================================================================*/
/**
* @brief   This function is called to allow ICU to enter the specific critical region.
* @details This is a local function stub only.
*
* @param[in]	 void	  No input parameters
* @return		 void	  This function does not return anything
*
* @pre	None
* @post None
*
*/
void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_00(void)
{
	if(0UL == reentry_guard_00)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_00++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_01(void)
{
	if(0UL == reentry_guard_01)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_01++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_02(void)
{
	if(0UL == reentry_guard_02)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_02++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_03(void)
{
	if(0UL == reentry_guard_03)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_03++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_04(void)
{
	if(0UL == reentry_guard_04)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_04++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_05(void)
{
	if(0UL == reentry_guard_05)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_05++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_06(void)
{
	if(0UL == reentry_guard_06)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_06++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_07(void)
{
	if(0UL == reentry_guard_07)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_07++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_08(void)
{
	if(0UL == reentry_guard_08)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_08++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_09(void)
{
	if(0UL == reentry_guard_09)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_09++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_10(void)
{
	if(0UL == reentry_guard_10)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_10++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_11(void)
{
	if(0UL == reentry_guard_11)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_11++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_12(void)
{
	if(0UL == reentry_guard_12)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_12++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_13(void)
{
	if(0UL == reentry_guard_13)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_13++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_14(void)
{
	if(0UL == reentry_guard_14)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_14++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_15(void)
{
	if(0UL == reentry_guard_15)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_15++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_16(void)
{
	if(0UL == reentry_guard_16)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_16++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_17(void)
{
	if(0UL == reentry_guard_17)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_17++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_18(void)
{
	if(0UL == reentry_guard_18)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_18++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_19(void)
{
	if(0UL == reentry_guard_19)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_19++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_20(void)
{
	if(0UL == reentry_guard_20)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_20++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_21(void)
{
	if(0UL == reentry_guard_21)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_21++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_22(void)
{
	if(0UL == reentry_guard_22)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_22++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_23(void)
{
	if(0UL == reentry_guard_23)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_23++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_24(void)
{
	if(0UL == reentry_guard_24)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_24++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_25(void)
{
	if(0UL == reentry_guard_25)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_25++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_26(void)
{
	if(0UL == reentry_guard_26)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_26++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_27(void)
{
	if(0UL == reentry_guard_27)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_27++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_28(void)
{
	if(0UL == reentry_guard_28)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_28++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_29(void)
{
	if(0UL == reentry_guard_29)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_29++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_30(void)
{
	if(0UL == reentry_guard_30)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_30++;
}

void SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_31(void)
{
	if(0UL == reentry_guard_31)
	{
		SuspendAllInterrupts();
	}
	reentry_guard_31++;
}

/*================================================================================================*/
/**
* @brief   This function is called to allow ICU to exit the specific critical region.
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
void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_00(void)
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

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_01(void)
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

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_02(void)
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

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_03(void)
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

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_04(void)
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

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_05(void)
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

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_06(void)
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

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_07(void)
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

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_08(void)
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

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_09(void)
{
	if (reentry_guard_09 > 0UL)
	{
		reentry_guard_09--;

		if (reentry_guard_09 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_10(void)
{
	if (reentry_guard_10 > 0UL)
	{
		reentry_guard_10--;

		if (reentry_guard_10 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_11(void)
{
	if (reentry_guard_11 > 0UL)
	{
		reentry_guard_11--;

		if (reentry_guard_11 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_12(void)
{
	if (reentry_guard_12 > 0UL)
	{
		reentry_guard_12--;

		if (reentry_guard_12 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_13(void)
{
	if (reentry_guard_13 > 0UL)
	{
		reentry_guard_13--;

		if (reentry_guard_13 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_14(void)
{
	if (reentry_guard_14 > 0UL)
	{
		reentry_guard_14--;

		if (reentry_guard_14 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_15(void)
{
	if (reentry_guard_15 > 0UL)
	{
		reentry_guard_15--;

		if (reentry_guard_15 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_16(void)
{
	if (reentry_guard_16 > 0UL)
	{
		reentry_guard_16--;

		if (reentry_guard_16 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_17(void)
{
	if (reentry_guard_17 > 0UL)
	{
		reentry_guard_17--;

		if (reentry_guard_17 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_18(void)
{
	if (reentry_guard_18 > 0UL)
	{
		reentry_guard_18--;

		if (reentry_guard_18 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_19(void)
{
	if (reentry_guard_19 > 0UL)
	{
		reentry_guard_19--;

		if (reentry_guard_19 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_20(void)
{
	if (reentry_guard_20 > 0UL)
	{
		reentry_guard_20--;

		if (reentry_guard_20 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_21(void)
{
	if (reentry_guard_21 > 0UL)
	{
		reentry_guard_21--;

		if (reentry_guard_21 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_22(void)
{
	if (reentry_guard_22 > 0UL)
	{
		reentry_guard_22--;

		if (reentry_guard_22 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_23(void)
{
	if (reentry_guard_23 > 0UL)
	{
		reentry_guard_23--;

		if (reentry_guard_23 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_24(void)
{
	if (reentry_guard_24 > 0UL)
	{
		reentry_guard_24--;

		if (reentry_guard_24 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_25(void)
{
	if (reentry_guard_25 > 0UL)
	{
		reentry_guard_25--;

		if (reentry_guard_25 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_26(void)
{
	if (reentry_guard_26 > 0UL)
	{
		reentry_guard_26--;

		if (reentry_guard_26 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_27(void)
{
	if (reentry_guard_27 > 0UL)
	{
		reentry_guard_27--;

		if (reentry_guard_27 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_28(void)
{
	if (reentry_guard_28 > 0UL)
	{
		reentry_guard_28--;

		if (reentry_guard_28 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_29(void)
{
	if (reentry_guard_29 > 0UL)
	{
		reentry_guard_29--;

		if (reentry_guard_29 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_30(void)
{
	if (reentry_guard_30 > 0UL)
	{
		reentry_guard_30--;

		if (reentry_guard_30 == 0UL)
		{
			ResumeAllInterrupts();
		}
	}
}

void SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_31(void)
{
	if (reentry_guard_31 > 0UL)
	{
		reentry_guard_31--;

		if (reentry_guard_31 == 0UL)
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
