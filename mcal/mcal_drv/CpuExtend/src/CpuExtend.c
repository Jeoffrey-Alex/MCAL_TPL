/**
*   @file CpuExtend.c
*   @version 1.0.0
*
*   @brief    This file contains CpuExtend CDD driver
*   @details  Contains the CPU STL function(CORE, GIC) and other possible extended functions of the CPU in the future
*
*   @addtogroup CpuExtend
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : CpuExtend
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/


#ifdef __cplusplus
extern "C"{
#endif
/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */
#include "CpuExtend.h"
#include "Cpu_stl.h"
#include "McalLib.h"
#include "Diag.h"
#include "Diag_Cfg.h"

/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */

/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */

/* ========================================================================== */
/*                 Internal Function Declarations                             */
/* ========================================================================== */

/* ========================================================================== */
/*                            Global Variables                                */
/* ========================================================================== */

/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */

#define CPU_EXTEND_START_SEC_CODE
#include "CpuExtend_MemMap.h"


/**
 * @brief Cycle process for the CPU extension functionalities.
 *
 * This function serves as a placeholder for future CPU extension functionalities.
 * It now includes a safety check process for STL (Self-Test Library) if the 
 * configuration `CONFIG_SAFETY_CPU_AXERA_STL` is enabled.
 *
 * @note  This function should be placed in a 1ms periodic task by APP to ensure the CPU GIC STL check
 */
void CpuExtend_Process(void)
{
	/* cpu extend for future func */
	/* ... */

	/* cpu extend for STL */
#if (CONFIG_SAFETY_CPU_AXERA_STL == STD_ON)
	Cpu_Stl_CheckProcess();
#endif
	 return;
}

/**
 * @brief Initializes the CPU extension module.
 *
 * This function is responsible for initializing the CPU extension module.
 * It includes provisions for future functionality and Safety Test Library (STL)
 * initialization if enabled via configuration.
 *
 * @note If the Safety Test Library (STL) is enabled (CONFIG_SAFETY_CPU_AXERA_STL == STD_ON),
 *       the function attempts to initialize it
 *
 * @return None
 */
void CpuExtend_Init(void)
{
	/* cpu extend for future func */
	/* ... */

	/* cpu extend for STL */
#if (CONFIG_SAFETY_CPU_AXERA_STL == STD_ON)
	Std_ReturnType ret = E_OK;

	ret = Cpu_Stl_Init();
	if (ret != (Std_ReturnType)E_OK) {
		/* Report error */
	}
#endif

	return;
}

#define CPU_EXTEND_STOP_SEC_CODE
#include "CpuExtend_MemMap.h"


#ifdef __cplusplus
}
#endif
