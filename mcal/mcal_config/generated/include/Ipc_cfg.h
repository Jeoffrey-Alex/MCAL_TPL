/**
*   @file    Ipc_cfg.h
*   @implements Ipc_cfg.h_Artifact
*
*   @version 1.0.0
*
*   @brief   AUTOSAR IPC configuration header.
*   @details This file is the Autosar IPC driver configuration header. This
*            file is automatically generated, do not modify manually.
*
*   @addtogroup IPC_CFG
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : IPC
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/
#ifndef IPC_CFG_H
#define IPC_CFG_H

#ifdef __cplusplus
extern "C"{
#endif

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Std_Types.h"
/*=================================================================================================
*                              SOURCE FILE VERSION INFORMATION
=================================================================================================*/

/*=================================================================================================
*                                     FILE VERSION CHECKS
=================================================================================================*/

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define EPT_UPPER_LIMIT     		(20)
/* Timeout time = task period * IPC_LINK_CHECK_TIMEOUTS */
#define IPC_LINK_CHECK_TIMEOUTS 	(30000)

/* enable ipc multi phy channel support */
#define IPC_MULTI_PHY_CHANNEL_EN    (0)
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/* MaxEptNumber shouldn't large than 20, otherwise, ipc initial process will fail */
typedef enum {
    SampleEpt_R0Kernel_Test_ID = 0,	/* test for R0-Acore user space */
    SampleEpt_R0Kernel_Test_ID1,	/* test for R0-Acore kernel space */
#if 0
    SampleEpt_R0R1_Test_ID,			/* test for R0-R1 */
    SampleEpt_R1R0_Test_ID,			/* test for R1-R0 */
    SampleEpt_R1Kernel_Test_ID,		/* test for R1-Acore user space */
#endif
    SampleEpt_FCU_ID,
    SampleEpt_PMU_ID,
    SampleEpt_THM_ID,
    SampleEpt_LOG_ID,
    SampleEpt_DIAG_ID,
    SampleEpt_TimesyncID,
    SampleEpt_IPC_ZC_ID,
    SampleEpt_Axlookat_ID,
    SampleEpt_Tsync_DEMO2_ID,
    MaxEptNumber,
} IpcEptIdx;

typedef enum {
    ChanRcore0ToKernel_0 = 0,
    ChanRcore1ToKernel_0,
#if 0
    ChanRcore0ToRcore1_Slv0,
    ChanRcore1ToRcore0_Mst0,
#endif
    ChanMaxIndex,
} IpcChannelIdx;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* _IPC_CFG_H_ */
