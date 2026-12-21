/**
*   @file    Fcu_Demo.c
*   @implements     Fcu_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup FCU_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : none
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"
#include "Ipc_cfg.h"
#include "Ipc.h"
#include "Fcu.h"
#include "Irq.h"
#include "McalLib.h"

/*==================================================================================================
*                                      GLOBAL FUNCTIONS PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANT PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

#define FCU_START_SEC_CONFIG_DATA_32
/*
* @violates @ref FCU_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref FCU_CFG_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"


#define FCU_STOP_SEC_CONFIG_DATA_32
/*
* @violates @ref FCU_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref FCU_CFG_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"

/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
#define FCU_START_SEC_CODE
/** @violates @ref Only preprocessor statements and comments before '#include' */
/** @violates @ref MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
#include "Fcu_MemMap.h"

static sint32 Fcu_InjectHandler(uint32 hw_code, void *pdata)
{
	sint32 *interrupt_flag = (sint32 *)pdata;
	*interrupt_flag = 1;
	printf("%s: %d\n", __func__, hw_code);
	return 0;
}

/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/

/**
 * @brief       This is Fcu demo function.
 * @details     This function is called user application.
 *
 * @param[in]   None.
 * @return      None.
 *
 * */
void Fcu_Demo(void)
{
    sint32 interrupt_flag = 0;

    printf("===== FCU inject interrupt Test =====\n");
    Fcu_RequestChannel(96, Fcu_InjectHandler, &interrupt_flag);
    Fcu_FaultInject(96);
    printf("M57TEST-SAFETY-FCU-00001 Test %s\n", interrupt_flag == 1 ? "Success" : "Fail");
}

#define FCU_STOP_SEC_CODE
/** @violates @ref Only preprocessor statements and comments before '#include' */
/** @violates @ref MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
#include "Fcu_MemMap.h"
