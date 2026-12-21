/**
*   @file    Efuse_stl.c
*   @version 1.0.0
*
*   @brief   AUTOSAR IPC module implementation.
*   @details Low Level Driver implementation.
*
*   @addtogroup IPC_DRIVER
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Efuse
*   Dependencies         : IPC
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/
#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Efuse.h"
#include "Mcal.h"
#include "McalLib.h"

#include "Diag.h"
#include "Diag_Cfg.h"
#include "Fcu.h"
#include "Efuse.h"
#include "Efuse_stl.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
#define FCU_SAFETY_EFUSE_DUALBIT    (105)

#define EFUSE_BONDOPT0_BLK          (14)
#define EFUSE_BONDOPT1_BLK          (64)
#define EFUSE_DAUALBIT_MASK         (0xFFFF0000U)
/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
static sint32 Efuse_Fault_Handler(uint32 u32hwcode, void *pData)
{
    uint32 u32Data0 = 0, u32Data1 = 0;
    uint8 ret = 0;
    Std_ReturnType RetVal = E_OK;
    DIAG_ERROR(dualbit_check,     DIAG_MID_EFUSE, DIAG_EID_EFUSE_DUALBIT_CHECK_ERROR, 0);


    (void)Efuse_Read(EFUSE_BONDOPT0_BLK, &u32Data0);
    (void)Efuse_Read(EFUSE_BONDOPT1_BLK, &u32Data1);
    ret = Diag_ShouldInjection(&dualbit_check);
    if (((u32Data0 & EFUSE_DAUALBIT_MASK) != (u32Data1 & EFUSE_DAUALBIT_MASK)) || (ret != 0U)) {
        RetVal = Diag_SendError(&dualbit_check);
    }

    return (sint32)RetVal;
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define EFUSE_START_SEC_CODE
#include "Efuse_MemMap.h"

/**
 * @brief Initializes the EFUSE self-test library (STL).
 *
 * This function registers the Efuse FCU 
 *
 * @return null
 */
void Efuse_StlInit(void)
{
    Fcu_RequestChannel(FCU_SAFETY_EFUSE_DUALBIT, Efuse_Fault_Handler, NULL_PTR);
}

#define EFUSE_STOP_SEC_CODE
#include "Efuse_MemMap.h"


#ifdef __cplusplus
}
#endif
