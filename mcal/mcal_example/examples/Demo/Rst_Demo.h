//PRQA S 0292 EOF

/**
*   @file    Rst_Demo.h
*   @implements     Rst_Demo.h_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup ETH_MODULE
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

#ifndef RST_DEMO_H
#define RST_DEMO_H

#ifdef __cplusplus
extern "C"{
#endif

enum main_rst_state {
	MAIN_RUNNING = 0,
	MAIN_RESET_START,
	MAIN_RESET_FAIL,
	MAIN_STATE_MAX,
};

#define CHIP_SW_RESET_MASK                BIT(3)
#define MAIN_BOOT_TIMEOUT				  (0x6U)

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"

void Main_Reset_CheckProcess(void);
void Reset_DeInit(void);

#ifdef __cplusplus
}
#endif

#endif
