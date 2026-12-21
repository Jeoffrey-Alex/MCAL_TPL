//PRQA S 0292,0816,1053,4423 EOF
/**
*   @file    Ipc_cfg.c
*   @implements Ipc_cfg.c_Artifact
*
*   @version 1.0.0
*
*   @brief   AUTOSAR IPC configuration header.
*
*   @details This file is the Autosar IPC driver configuration header.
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
#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Ipc_cfg.h"
#include "Ipc.h"
#include "ReservedMemory_cfg.h"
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
#define R0_KERNEL_TEST_EPT_NAME "axera_sample_rpmsg0"
#define FCU_EPT_NAME            "axera,fcu_rpmsg"
#define PMU_EPT_NAME            "axera,pmu_rpmsg"
#define THM_EPT_NAME            "axera,thermal_rpmsg"
#define DIAG_EPT_NAME           "axera,diag_rpmsg"
#define RCORE0_TIMESYNC_NAME    "axera_timesync_rpmsg"
#define RCORE0_IPCZC_NAME       "axera,rpzerocopy"

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
/* static buffer of EPT, user configure as needed
 * SINGLE_RB_SIZE: size of one rpmsg frame */
static sint8 Ept_R0Kernel_Test_ID_RbBuffer[SINGLE_RB_SIZE * 2U];
static sint8 Ept_R0Kernel_Test_ID1_RbBuffer[SINGLE_RB_SIZE * 2U];
//static sint8 Ept_R1Kernel_Test_ID_RbBuffer[SINGLE_RB_SIZE * 1U];
static sint8 Ept_FCU_ID_RbBuffer[SINGLE_RB_SIZE * 50U];
static sint8 Ept_PMU_ID_RbBuffer[SINGLE_RB_SIZE * 5U];
static sint8 Ept_THM_ID_RbBuffer[SINGLE_RB_SIZE * 5U];
static sint8 Ept_LOG_ID_RbBuffer[SINGLE_RB_SIZE * 3U];
static sint8 Ept_DIAG_ID_RbBuffer[SINGLE_RB_SIZE * 20U];
static sint8 Ept_TimesyncID_RbBuffer[SINGLE_RB_SIZE * 5U];
static sint8 Ept_IPC_ZC_ID_RbBuffer[SINGLE_RB_SIZE * 5U];
static sint8 Ept_Axlookat_ID_RbBuffer[SINGLE_RB_SIZE * 2U];
static sint8 Ept_Tsync_Demo2_RbBuffer[SINGLE_RB_SIZE * 3U];

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/
#define  IPC_START_SEC_VAR_INIT_UNSPECIFIED
#include "Ipc_MemMap.h"
/* rpmsg phy channel config */
struct IpcRpmsgDevType InstList[ChanMaxIndex] =
{
	/* rpmsg phy channel0 used for r0 <---> a-core */
    {
        .LinkId = ChanRcore0ToKernel_0,	/* rpmsg phy channel-0 */
        .ChannelType = SLAVE_CHAN,
        .LocalCore = R_CORE0,
        .RemoteCore = KERNEL_ACORE,
        .MboxTx = SLOT0,				/* which slot of mailbox is used */
        .MboxRx = SLOT1,
        .PhyAddr = AX_RESV_MEM_ADDR_RPMSG0,	/* shared mem addr */
    },
	/* rpmsg phy channel1 used for r1 <---> a-core */
    {
        .LinkId = ChanRcore1ToKernel_0,
        .ChannelType = SLAVE_CHAN,
        .LocalCore = R_CORE1,
        .RemoteCore = KERNEL_ACORE,
        .MboxTx = SLOT2,
        .MboxRx = SLOT3,
        .PhyAddr = AX_RESV_MEM_ADDR_RPMSG1,
    },
#if 0
	/* rpmsg phy channel2 master used for r0 <---> r1 */
    {
        .LinkId = ChanRcore0ToRcore1_Slv0,
        .ChannelType = SLAVE_CHAN,
        .LocalCore = R_CORE0,
        .RemoteCore = R_CORE1,
        .MboxTx = SLOT4,
        .MboxRx = SLOT5,
        .PhyAddr = 0x406000,
    },
	/* rpmsg phy channel3 slave used for r1 <---> r0 */
    {
        .LinkId = ChanRcore1ToRcore0_Mst0,
        .ChannelType = MASTER_CHAN,
        .LocalCore = R_CORE1,
        .RemoteCore = R_CORE0,
        .MboxTx = SLOT5,
        .MboxRx = SLOT4,
        .PhyAddr = 0x406000,
    },
#endif
};

/* user's rpmsg ept config */
struct IpcEptType EptList[MaxEptNumber] =
{
    {
        .UniqueId = SampleEpt_R0Kernel_Test_ID,	/* ept id */
        .LinkId = ChanRcore0ToKernel_0,			/* bind RPMSG PHY channel0 */
        .LocalAddr = 0x10,						/* ept channel addr under the same PHY cannot be the same */
        .RemoteAddr = 0x20,
        .NeedInform = NEED_NOT_NS,				/* if trigger rpmsg-kernel create end-point auto */
        .EptName = NULL_PTR,
        .RsvProcess = {
            .RxEnable = RX_ENABLE,
        },
        .RbBuffer = Ept_R0Kernel_Test_ID_RbBuffer,
        .RbSize = sizeof(Ept_R0Kernel_Test_ID_RbBuffer),
    },
    {
        .UniqueId = SampleEpt_R0Kernel_Test_ID1,
        .LinkId = ChanRcore0ToKernel_0,
        .LocalAddr = RL_ADDR_ANY,
        .RemoteAddr = RL_ADDR_ANY,
        .NeedInform = NEED_NS,
        .EptName = R0_KERNEL_TEST_EPT_NAME,
        .RsvProcess = {
            .RxEnable = RX_ENABLE,
        },
        .RbBuffer = Ept_R0Kernel_Test_ID1_RbBuffer,
        .RbSize = sizeof(Ept_R0Kernel_Test_ID1_RbBuffer),
    },
#if 0
    {
        .UniqueId = SampleEpt_R0R1_Test_ID,
        .LinkId = ChanRcore0ToRcore1_Slv0,		/* bind RPMSG PHY channel2 */
        .LocalAddr = 0x10,
        .RemoteAddr = 0x20,
        .NeedInform = NEED_NOT_NS,
        .EptName = NULL_PTR,
        .RsvProcess = {
            .RxEnable = RX_ENABLE,
        },
    },
    {
        .UniqueId = SampleEpt_R1R0_Test_ID,
        .LinkId = ChanRcore1ToRcore0_Mst0,		/* bind RPMSG PHY channel3 */
        .LocalAddr = 0x20,
        .RemoteAddr = 0x10,
        .NeedInform = NEED_NOT_NS,
        .EptName = NULL_PTR,
        .RsvProcess = {
            .RxEnable = RX_ENABLE,
        },
    },
    {
        .UniqueId = SampleEpt_R1Kernel_Test_ID,
        .LinkId = ChanRcore1ToKernel_0,			/* bind RPMSG PHY channel1 */
        .LocalAddr = 0x10,
        .RemoteAddr = 0x20,
        .NeedInform = NEED_NOT_NS,
        .EptName = NULL_PTR,
        .RsvProcess = {
            .RxEnable = RX_ENABLE,
        },
        .RbBuffer = Ept_R1Kernel_Test_ID_RbBuffer,
        .RbSize = sizeof(Ept_R1Kernel_Test_ID_RbBuffer),
    },
#endif
    {
        .UniqueId = SampleEpt_FCU_ID,
        .LinkId = ChanRcore0ToKernel_0,
        .LocalAddr = RL_ADDR_ANY,
        .RemoteAddr = RL_ADDR_ANY,
        .NeedInform = NEED_NS,
        .EptName = FCU_EPT_NAME,
        .RsvProcess = {
            .RxEnable = RX_ENABLE,
        },
        .RbBuffer = Ept_FCU_ID_RbBuffer,
        .RbSize = sizeof(Ept_FCU_ID_RbBuffer),
    },
    {
        .UniqueId = SampleEpt_PMU_ID,
        .LinkId = ChanRcore0ToKernel_0,
        .LocalAddr = RL_ADDR_ANY,
        .RemoteAddr = RL_ADDR_ANY,
        .NeedInform = NEED_NS,
        .EptName = PMU_EPT_NAME,
        .RsvProcess = {
            .RxEnable = RX_ENABLE,
        },
        .RbBuffer = Ept_PMU_ID_RbBuffer,
        .RbSize = sizeof(Ept_PMU_ID_RbBuffer),
    },
    {
        .UniqueId = SampleEpt_THM_ID,
        .LinkId = ChanRcore0ToKernel_0,
        .LocalAddr = RL_ADDR_ANY,
        .RemoteAddr = RL_ADDR_ANY,
        .NeedInform = NEED_NS,
        .EptName = THM_EPT_NAME,
        .RsvProcess = {
            .RxEnable = RX_ENABLE,
        },
        .RbBuffer = Ept_THM_ID_RbBuffer,
        .RbSize = sizeof(Ept_THM_ID_RbBuffer),
    },
    {
        .UniqueId = SampleEpt_LOG_ID,
        .LinkId = ChanRcore0ToKernel_0,
        .LocalAddr = 0x100,
        .RemoteAddr = 0x110,
        .NeedInform = NEED_NOT_NS,
        .EptName = NULL_PTR,
        .RsvProcess = {
            .RxEnable = RX_ENABLE,
        },
        .RbBuffer = Ept_LOG_ID_RbBuffer,
        .RbSize = sizeof(Ept_LOG_ID_RbBuffer),
    },
    {
        .UniqueId = SampleEpt_DIAG_ID,
        .LinkId = ChanRcore0ToKernel_0,
        .LocalAddr = RL_ADDR_ANY,
        .RemoteAddr = RL_ADDR_ANY,
        .NeedInform = NEED_NS,
        .EptName = DIAG_EPT_NAME,
        .RsvProcess = {
            .RxEnable = RX_ENABLE,
        },
        .RbBuffer = Ept_DIAG_ID_RbBuffer,
        .RbSize = sizeof(Ept_DIAG_ID_RbBuffer),
    },
    {
        .UniqueId = SampleEpt_TimesyncID,
        .LinkId = ChanRcore0ToKernel_0,
        .LocalAddr = RL_ADDR_ANY,
        .RemoteAddr = RL_ADDR_ANY,
        .NeedInform = NEED_NS,
        .EptName = RCORE0_TIMESYNC_NAME,
        .RsvProcess = {
            .RxEnable = RX_ENABLE,
        },
        .RbBuffer = Ept_TimesyncID_RbBuffer,
        .RbSize = sizeof(Ept_TimesyncID_RbBuffer),
    },
    {
        .UniqueId = SampleEpt_IPC_ZC_ID,
        .LinkId = ChanRcore0ToKernel_0,
        .LocalAddr = RL_ADDR_ANY,
        .RemoteAddr = RL_ADDR_ANY,
        .NeedInform = NEED_NS,
        .EptName = RCORE0_IPCZC_NAME,
        .RsvProcess = {
            .RxEnable = RX_ENABLE,
        },
        .RbBuffer = Ept_IPC_ZC_ID_RbBuffer,
        .RbSize = sizeof(Ept_IPC_ZC_ID_RbBuffer),
    },
    {
        .UniqueId = SampleEpt_Axlookat_ID,
        .LinkId = ChanRcore0ToKernel_0,
        .LocalAddr = 0x50,
        .RemoteAddr = 0x60,
        .NeedInform = NEED_NOT_NS,
        .EptName = NULL_PTR,
        .RsvProcess = {
            .RxEnable = RX_ENABLE,
        },
        .RbBuffer = Ept_Axlookat_ID_RbBuffer,
        .RbSize = sizeof(Ept_Axlookat_ID_RbBuffer),
    },
    {
        .UniqueId = SampleEpt_Tsync_DEMO2_ID,
        .LinkId = ChanRcore0ToKernel_0,
        .LocalAddr = 0X51,
        .RemoteAddr = 0X61,
        .NeedInform = NEED_NOT_NS,
        .EptName = NULL_PTR,
        .RsvProcess = {
            .RxEnable = RX_ENABLE,
        },
        .RbBuffer = Ept_Tsync_Demo2_RbBuffer,
        .RbSize = sizeof(Ept_Tsync_Demo2_RbBuffer),
    },
};
#define  IPC_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Ipc_MemMap.h"
/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/


#ifdef __cplusplus
}
#endif
