/**
*   @file    Mcu_Demo.c
*   @implements     Mcu_Demo.c_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup MCU_MODULE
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
#include "Mcu.h"
#include "Mcu_Demo.h"
#include "McalLib.h"

/*==================================================================================================
*                                      GLOBAL FUNCTIONS PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANT PROTOTYPES
==================================================================================================*/
#define MCU_START_SEC_CONFIG_DATA_UNSPECIFIED
/** @violates @ref MCU_PBCFG_C_REF_1 Only preprocessor statements and comments before '#include' */
/** @violates @ref MCU_PBCFG_C_REF_2 Precautions to prevent the contents of a header file being included twice.*/
#include "Mcu_MemMap.h"

//extern const Gpt_ConfigType GptChannelConfigSet_0;

#define MCU_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/** @violates @ref MCU_PBCFG_C_REF_1 Only preprocessor statements and comments before '#include' */
/** @violates @ref MCU_PBCFG_C_REF_2 Precautions to prevent the contents of a header file being included twice.*/
#include "Mcu_MemMap.h"

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/
#define MCU_START_SEC_CODE
/** @violates @ref MCU_PBCFG_C_REF_1 Only preprocessor statements and comments before '#include' */
/** @violates @ref MCU_PBCFG_C_REF_2 MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
#include "Mcu_MemMap.h"


/**
 * @brief       This is Mcu demo function.
 * @details     This function is called user application.
 *
 * @param[in]   None.
 * @return      None.
 *
 * */
void Mcu_Demo(void)
{
    Mcu_ResetType eMcuRstReason;
    uint8 testPassed = E_OK;

    eMcuRstReason = Mcu_GetResetReason();

    printf("Mcu reset reason %d \r\n",eMcuRstReason);

    if(E_OK == Mcu_InitRamSection(McuRamSectorSettingConf_0))
    {
        testPassed = E_OK;
    }
    else
    {
        testPassed = E_NOT_OK;
    }
    printf("M57TEST-SAFETY-MCU-0001 Test %s\n", E_OK == testPassed ? "Success" : "Fail");

    if(MCU_RAMSTATE_VALID == Mcu_GetRamState())
    {
        testPassed = E_OK;
    }
    else
    {
        testPassed = E_NOT_OK;
    }
    printf("M57TEST-SAFETY-MCU-0002 Test %s\n", E_OK == testPassed ? "Success" : "Fail");

}


#define MCU_STOP_SEC_CODE
/** @violates @ref MCU_PBCFG_C_REF_1 Only preprocessor statements and comments before '#include' */
/** @violates @ref MCU_PBCFG_C_REF_2 MISRA 2004 Required Rule 19.15, precautions to prevent the
*   contents of a header file being included twice.*/
#include "Mcu_MemMap.h"
