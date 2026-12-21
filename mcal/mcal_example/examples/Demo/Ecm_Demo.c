/**
*   @file    Ecm_Demo.c
*   @implements     Ecm_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup ECM_MODULE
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
#include "Ecm.h"
#include "Ecm_Demo.h"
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

/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
#define ECM_START_SEC_CODE
/** @violates @ref Only preprocessor statements and comments before '#include' */
/** @violates @ref MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
#include "Ecm_MemMap.h"

static sint32 Ecm_ErrorCallback(uint32 hw_code, void *pdata)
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
 * @brief       This is Ecm demo function.
 * @details     This function is called user application.
 *
 * @param[in]   None.
 * @return      None.
 *
 * */
void Ecm_Demo(void)
{
    sint32 interrupt_flag = 0;
    printf("===== ECM inject interrupt Test =====\n");
    Ecm_RequestChannel(1, 0, Ecm_ErrorCallback, &interrupt_flag);
    Ecm_FaultInject(1);
    printf("M57TEST-SAFETY-ECM-00001 Test %s\n", interrupt_flag == 1 ? "Success" : "Fail");
}

#define ECM_STOP_SEC_CODE
/** @violates @ref Only preprocessor statements and comments before '#include' */
/** @violates @ref MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
#include "Ecm_MemMap.h"
