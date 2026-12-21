/**
*   @file   reset_hw.h
*   @implements reset_hw.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR reset - contains the data exported by the reset module
*   @details Contains the information that will be exported by the module, as requested by Autosar.
*
*   @addtogroup  reset
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : thermal
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef RESET_HW_H
#define RESET_HW_H


#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           reset_hw.h
*/
#include "Mcal.h"
#include "Reg_eSys.h"

/*Safety registers*/
#define SAFETY_CTRL_SET_ADDR                (AXERA_GLB_AON_BASEADDR + 0x4UL)
#define SAFETY_CTRL_CLR_ADDR                (AXERA_GLB_AON_BASEADDR + 0x8UL)
#define SAFETY_RST_CTRL_SET_ADDR            (AXERA_GLB_AON_BASEADDR + 0x10UL)
#define CHIP_RST_SW_MASK                    BIT(7)
#define MAIN_READY                          (AXERA_GLB_AON_BASEADDR + 0x1CUL)
#define BOND_OPT0                           (AXERA_GLB_AON_BASEADDR + 0xD0UL)
#define OPT1_LBIST_DISABLE_MASK             BIT(19)
#define MAIN_BIST_BYPASS_SET_ADDR           (AXERA_GLB_AON_BASEADDR + 0x16CUL)
#define MAIN_BIST_BYPASS_CLR_ADDR           (AXERA_GLB_AON_BASEADDR + 0x170UL)

#define  SAFETY_GLB_DUMMY1                  (AXERA_SAFETY_SYS_GLB_BASEADDR + 0x230UL)
#define  SAFETY_GLB_DUMMY1_SET              (AXERA_SAFETY_SYS_GLB_BASEADDR + 0x234UL)
#define  SAFETY_GLB_DUMMY1_CLR              (AXERA_SAFETY_SYS_GLB_BASEADDR + 0x238UL)
#define  RESET_JUMP_NOTIFY_ADDR             (SAFETY_GLB_DUMMY1)
#define  RESET_JUMP_NOTIFY_SET_ADDR         (SAFETY_GLB_DUMMY1_SET)
#define  RESET_JUMP_NOTIFY_CLR_ADDR         (SAFETY_GLB_DUMMY1_CLR)
#define SAFETY_SYS_BOND_OPT0                (AXERA_GLB_AON_BASEADDR + 0xD0UL)
#define OPT0_SPLIT_MODE_MASK                BIT(16)
#define SAFETY_PMU_MCU_WAKEUP_CPU_CLR       (AXERA_PMU_BASEADDR + 0xE8)

/* BIT31: 1 - reset jump scene, 0 - nothing */
#define  RESET_JUMP_NOTIFY_FLAG_MASK          (0x80000000U)
#define  RESET_JUMP_NOTIFY_FLAG_SHIFT         (31U)
/* BIT30~0: reset boot jump addr */
#define  RESET_JUMP_NOTIFY_ADDR_MASK          (0x7FFFFFFFU)   //0x14000000 0x200000  0x40000000
#define  RESET_JUMP_NOTIFY_ADDR_SHIFT         (0U)


/*Main domain registers*/
#define COMMON_SYS_PMU_BASE                 (0x6000000UL)
#define COMMON_SYS_PMU_GLB_BASE             (COMMON_SYS_PMU_BASE + 0x80000UL)
#define COMMON_SYS_PMU_PWR_STATE            (0x8UL)
#define COMMON_SYS_PMU_RST_FRC_EN_SET_DDR   (0xB4UL)
#define COMMON_SYS_PMU_RST_FRC_EN_CLR_DDR   (0xB8UL)

/*Top glb registers*/
#define RESTART_MAIN_SYS_FLAG_BASE          (AXERA_FCU_BASEADDR + 0x18UL)
#define RESTART_MAIN_SYS_START_FLAG         (0x55A55A5AUL)
#define RESTART_MAIN_SYS_READY_FLAG         (0x55A55A5BUL)

#ifdef __cplusplus
}
#endif

#endif /* RESET_HW_H*/
