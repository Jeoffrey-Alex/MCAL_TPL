/**
*	@file	 Reg_eSys_sync_timer.h
*	@implements Reg_eSys_sync_timer.h_Artifact
*	@version 1.0.0
*
*	@brief	 AUTOSAR axera sync timer - axera sync timer driver header file.
*	@details AUTOSAR specific sync timer driver header file.

*	@addtogroup [SYNC_MODULE]
*	@{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : timesync
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef REG_ESYS_SYNC_TIMER_H
#define REG_ESYS_SYNC_TIMER_H

#ifdef __cplusplus
extern "C"
{
#endif

/*==================================================================================================
*										 INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Reg_eSys.h"
#include "hw_sync_timer.h"

/*==================================================================================================
*							   SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
*									  FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*										   CONSTANTS
==================================================================================================*/
extern const uint32 SYNC_TIMER_BASE_ADDR32;

/*==================================================================================================
*									   DEFINES AND MACROS
==================================================================================================*/
#define SYNC_CLOCK_HZ                                   (24000000U)
/* 24Mhz clock three division to 8Mhz */
#define SYNC_TICK_VAL                                   (125U)

#define COMMON_OFFSET                                   (0x0U)
#define PPS_IN_OFFSET(_x_)                              (0x200U + (_x_)*0x80U)
#define PPS_OUT_OFFSET(_x_)                             (0xA00U + (_x_)*0x100U)
#define TIMER_OFFSET(_x_)                               (0x1200U + (_x_)*0x100U)

#define SYNC_COMMON_ADDR32                              ((uint32)(SYNC_TIMER_BASE_ADDR32 + COMMON_OFFSET))
#define SYNC_PPSIN_ADDR32(_x_)                          ((uint32)(SYNC_TIMER_BASE_ADDR32 + PPS_IN_OFFSET(_x_)))
#define SYNC_PPSOUT_ADDR32(_x_)                         ((uint32)(SYNC_TIMER_BASE_ADDR32 + PPS_OUT_OFFSET(_x_)))
#define SYNC_TIMER_ADDR32(_x_)                          ((uint32)(SYNC_TIMER_BASE_ADDR32 + TIMER_OFFSET(_x_)))

/* common reg */
#define SYNC_COMMON_UPD_SNAP_SECOND_ADDR32              ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x00000000U)
#define SYNC_COMMON_UPD_SNAP_SUBSECOND_ADDR32           ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x00000004U)
#define SYNC_COMMON_UPD_CONTROL_ADDR32                  ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x00000008U)
#define SYNC_COMMON_UPD_CONTROL_SET_ADDR32              ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x0000000CU)
#define SYNC_COMMON_UPD_CONTROL_CLR_ADDR32              ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x00000010U)
#define SYNC_COMMON_CURRENT_SNAP_SEC_ADDR32             ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x00000014U)
#define SYNC_COMMON_CURRENT_SNAP_SUBSEC_ADDR32          ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x00000018U)
#define SYNC_COMMON_CURRENT_LTICK_ADDR32                ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x0000001CU)
#define SYNC_COMMON_CURRENT_HTICK_ADDR32                ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x00000020U)

#define SYNC_COMMON_IRQ_RAW_STAT0_ADDR32                ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x00000024U)
#define SYNC_COMMON_IRQ_RAW_STAT1_ADDR32                ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x00000028U)
#define SYNC_COMMON_IRQ_MASKED_STAT0_ADDR32             ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x0000002CU)
#define SYNC_COMMON_IRQ_MASKED_STAT1_ADDR32             ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x00000030U)

#define SYNC_COMMON_IRQ_MASK0_ADDR32                    ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x00000034U)
#define SYNC_COMMON_IRQ_MASK1_ADDR32                    ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x00000040U)

#define SYNC_COMMON_IRQ_CLR0_ADDR32                     ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x0000004cU)
#define SYNC_COMMON_IRQ_CLR1_ADDR32                     ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x00000054U)

#define SYNC_COMMON_INST_PARA_ADDR32                    ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x0000005CU)

#define SYNC_COMMON_FINE_CORRECT_CTRL_ADDR32            ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x00000060U)
#define SYNC_COMMON_FINE_ADD_VAL_ADDR32                 ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x0000006CU)
#define SYNC_COMMON_FINE_ACCURACY_ADDR32                ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x00000070U)

#define SYNC_COMMON_UPD_TICKH_ADDR32                    ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x00000074U)
#define SYNC_COMMON_UPD_TICKL_ADDR32                    ((uint32)SYNC_COMMON_ADDR32 + (uint32)0x00000078U)

/* pps in reg */
#define SYNC_PPSIN_SNAP_SECOND_ADDR32(_x_)              ((uint32)SYNC_PPSIN_ADDR32(_x_) + (uint32)0x00000010U)
#define SYNC_PPSIN_SNAP_SUBSECOND_ADDR32(_x_)           ((uint32)SYNC_PPSIN_ADDR32(_x_) + (uint32)0x00000014U)
#define SYNC_PPSIN_SNAP_TICKH_ADDR32(_x_)               ((uint32)SYNC_PPSIN_ADDR32(_x_) + (uint32)0x00000018U)
#define SYNC_PPSIN_SNAP_TICKL_ADDR32(_x_)               ((uint32)SYNC_PPSIN_ADDR32(_x_) + (uint32)0x0000001cU)
#define SYNC_PPSIN_CTRL_ADDR32(_x_)                     ((uint32)SYNC_PPSIN_ADDR32(_x_) + (uint32)0x0000002cU)

/* pps out reg */
#define SYNC_PPSOUT_PERIOD_ADDR32(_x_)                  ((uint32)SYNC_PPSOUT_ADDR32(_x_) + (uint32)0x00000000U)
#define SYNC_PPSOUT_WIDTH_ADDR32(_x_)                   ((uint32)SYNC_PPSOUT_ADDR32(_x_) + (uint32)0x0000000CU)
#define SYNC_PPSOUT_START_TIME_ADDR32(_x_)              ((uint32)SYNC_PPSOUT_ADDR32(_x_) + (uint32)0x00000010U)
#define SYNC_PPSOUT_SNAP_SECOND_ADDR32(_x_)             ((uint32)SYNC_PPSOUT_ADDR32(_x_) + (uint32)0x00000014U)
#define SYNC_PPSOUT_SNAP_SUBSECOND_ADDR32(_x_)          ((uint32)SYNC_PPSOUT_ADDR32(_x_) + (uint32)0x00000018U)
#define SYNC_PPSOUT_CTRL_ADDR32(_x_)                    ((uint32)SYNC_PPSOUT_ADDR32(_x_) + (uint32)0x0000001cU)

/* common reg offset */
#define SYNC_COMMON_UPD_SEC_MASK                        (0xFFFFFFFFU)
#define SYNC_COMMON_UPD_SUBSEC_MASK                     (0x3FFFFFFFU)

#define SYNC_COMMON_CTRL_UPD_CUR_TIME_POS               (4)
#define SYNC_COMMON_CTRL_UPD_CUR_TIME_MASK              ((uint32)0x00000010U)

#define SYNC_COMMON_CTRL_UPD_ADDSUB_POS                 (3)
#define SYNC_COMMON_CTRL_UPD_ADDSUB_MASK                ((uint32)0x00000008U)

#define SYNC_COMMON_CTRL_UPD_TICK_TRIG_POS              (2)
#define SYNC_COMMON_CTRL_UPD_TICK_TRIG_MASK             ((uint32)0x00000004U)

#define SYNC_COMMON_CTRL_UPD_MODE_POS                   (1)
#define SYNC_COMMON_CTRL_UPD_MODE_MASK                  ((uint32)0x00000002U)

#define SYNC_COMMON_CTRL_UPD_UTC_TRIG_POS               (0)
#define SYNC_COMMON_CTRL_UPD_UTC_TRIG_MASK              (0x00000001U)

#define SYNC_COMMON_CTRL_SET_UPD_CUR_TIME_POS               (4)
#define SYNC_COMMON_CTRL_SET_UPD_CUR_TIME_MASK              ((uint32)0x00000010U)

#define SYNC_COMMON_CTRL_SET_UPD_ADDSUB_POS                 (3)
#define SYNC_COMMON_CTRL_SET_UPD_ADDSUB_MASK                ((uint32)0x00000008U)

#define SYNC_COMMON_CTRL_SET_UPD_TICK_TRIG_POS              (2)
#define SYNC_COMMON_CTRL_SET_UPD_TICK_TRIG_MASK             ((uint32)0x00000004U)

#define SYNC_COMMON_CTRL_SET_UPD_MODE_POS                   (1)
#define SYNC_COMMON_CTRL_SET_UPD_MODE_MASK                  ((uint32)0x00000002U)

#define SYNC_COMMON_CTRL_SET_UPD_UTC_TRIG_POS               (0)
#define SYNC_COMMON_CTRL_SET_UPD_UTC_TRIG_MASK              ((uint32)0x00000001U)

#define SYNC_COMMON_CTRL_CLR_UPD_CUR_TIME_POS               (4)
#define SYNC_COMMON_CTRL_CLR_UPD_CUR_TIME_MASK              ((uint32)0x00000010U)

#define SYNC_COMMON_CTRL_CLR_UPD_ADDSUB_POS                 (3)
#define SYNC_COMMON_CTRL_CLR_UPD_ADDSUB_MASK                ((uint32)0x00000008U)

#define SYNC_COMMON_CTRL_CLR_UPD_TICK_TRIG_POS              (2)
#define SYNC_COMMON_CTRL_CLR_UPD_TICK_TRIG_MASK             ((uint32)0x00000004U)

#define SYNC_COMMON_CTRL_CLR_UPD_MODE_POS                   (1)
#define SYNC_COMMON_CTRL_CLR_UPD_MODE_MASK                  ((uint32)0x00000002U)

#define SYNC_COMMON_CTRL_CLR_UPD_UTC_TRIG_POS               (0)
#define SYNC_COMMON_CTRL_CLR_UPD_UTC_TRIG_MASK              (0x00000001U)

#define SYNC_COMMON_IRQ_MASK_STS0_OVERFLOW_POS          (24)
#define SYNC_COMMON_IRQ_MASK_STS0_OVERFLOW_MASK         (0x01000000U)

#define SYNC_COMMON_IRQ_MASK_STS0_ABPPSOUT_POS          (16)
#define SYNC_COMMON_IRQ_MASK_STS0_ABPPSOUT_MASK         (0x00FF0000U)

#define SYNC_COMMON_IRQ_MASK_STS0_PPSOUT_POS            (8)
#define SYNC_COMMON_IRQ_MASK_STS0_PPSOUT_MASK           (0x0000FF00U)

#define SYNC_COMMON_IRQ_MASK_STS0_TIMER_POS             (0)
#define SYNC_COMMON_IRQ_MASK_STS0_TIMER_MASK            (0x000000FFU)

#define SYNC_COMMON_IRQ_MASK_STS1_ABPPSIN_POS           (16)
#define SYNC_COMMON_IRQ_MASK_STS1_ABPPSIN_MASK          (0xFFFF0000U)

#define SYNC_COMMON_IRQ_MASK_STS1_PPSIN_POS             (0)
#define SYNC_COMMON_IRQ_MASK_STS1_PPSIN_MASK            (0x0000FFFFU)

#define SYNC_COMMON_IRQ_MASK0_OVERFLOW_POS              (24)
#define SYNC_COMMON_IRQ_MASK0_OVERFLOW_MASK             (0x01000000U)

#define SYNC_COMMON_IRQ_MASK0_PPSOUT_AB_POS             (16)
#define SYNC_COMMON_IRQ_MASK0_PPSOUT_AB_MASK            (0x00FF0000U)

#define SYNC_COMMON_IRQ_MASK0_PPSOUT_POS                (8)
#define SYNC_COMMON_IRQ_MASK0_PPSOUT_MASK               (0x0000FF00U)

#define SYNC_COMMON_IRQ_MASK0_TIMER_POS                 (0)
#define SYNC_COMMON_IRQ_MASK0_TIMER_MASK                (0x000000FFU)

#define SYNC_COMMON_IRQ_MASK1_ABPPSIN_POS               (16)
#define SYNC_COMMON_IRQ_MASK1_ABPPSIN_MASK              (0xFFFF0000U)

#define SYNC_COMMON_IRQ_MASK1_PPSIN_POS                 (0)
#define SYNC_COMMON_IRQ_MASK1_PPSIN_MASK                (0x0000FFFFU)

#define SYNC_COMMON_IRQ_CLR0_OVERFLOW_POS               (24)
#define SYNC_COMMON_IRQ_CLR0_OVERFLOW_MASK              (0x01000000U)

#define SYNC_COMMON_IRQ_CLR0_PPSOUT_AB_POS              (16)
#define SYNC_COMMON_IRQ_CLR0_PPSOUT_AB_MASK             (0x00FF0000U)

#define SYNC_COMMON_IRQ_CLR0_PPSOUT_POS                 (8)
#define SYNC_COMMON_IRQ_CLR0_PPSOUT_MASK                (0x0000FF00U)

#define SYNC_COMMON_IRQ_CLR0_TIMER_POS                  (0)
#define SYNC_COMMON_IRQ_CLR0_TIMER_MASK                 (0x000000FFU)

#define SYNC_COMMON_IRQ_CLR1_ABPPSIN_POS                (16)
#define SYNC_COMMON_IRQ_CLR1_ABPPSIN_MASK               (0xFFFF0000U)

#define SYNC_COMMON_IRQ_CLR1_PPSIN_POS                  (0)
#define SYNC_COMMON_IRQ_CLR1_PPSIN_MASK                 (0x0000FFFFU)

#define SYNC_COMMON_INST_PARA_NUM_PPSIN_POS             (8)
#define SYNC_COMMON_INST_PARA_NUM_PPSIN_MASK            (0x00001F00U)

#define SYNC_COMMON_INST_PARA_NUM_PPSOUT_POS            (4)
#define SYNC_COMMON_INST_PARA_NUM_PPSOUT_MASK           (0x000000F0U)

#define SYNC_COMMON_INST_PARA_NUM_TIMER_POS             (0)
#define SYNC_COMMON_INST_PARA_NUM_TIMER_MASK            (0x0000000FU)

#define SYNC_COMMON_FINE_CORRECT_ADD_UPD_POS            (1)
#define SYNC_COMMON_FINE_CORRECT_ADD_UPD_MASK           (0x00000002U)

#define SYNC_COMMON_FINE_CORRECT_ENABLE_POS             (0)
#define SYNC_COMMON_FINE_CORRECT_ENABLE_MASK            (0x00000001U)

/* pps in offset */
#define SYNC_PPSIN_CTRL_LEVEL_POS                       (1)
#define SYNC_PPSIN_CTRL_LEVEL_MASK                      (0x00000002U)
#define SYNC_PPSIN_CTRL_ENABLE_POS                      (0)
#define SYNC_PPSIN_CTRL_ENABLE_MASK                     (0x00000001U)

/* pps out offset */
#define SYNC_PPSOUT_PERIOD_FIXED_POS                    (31)
#define SYNC_PPSOUT_PERIOD_FIXED_MASK                   (0x80000000U)

#define SYNC_PPSOUT_PERIOD_POS                          (0)
#define SYNC_PPSOUT_PERIOD_MASK                         (0x3FFFFFFFU)

#define SYNC_PPSOUT_CTRL_LEVEL_POS                      (2)
#define SYNC_PPSOUT_CTRL_LEVEL_MASK                     (0x00000004U)

#define SYNC_PPSOUT_CTRL_LEVEL_POS                      (2)
#define SYNC_PPSOUT_CTRL_LEVEL_MASK                     (0x00000004U)

#define SYNC_PPSOUT_CTRL_MODE_POS                       (1)
#define SYNC_PPSOUT_CTRL_MODE_MASK                      (0x00000002U)

#define SYNC_PPSOUT_CTRL_ENABLE_POS                     (0)
#define SYNC_PPSOUT_CTRL_ENABLE_MASK                    (0x00000001U)

/*==================================================================================================
*								 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/


/*==================================================================================================
*								 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*									 FUNCTION PROTOTYPES
==================================================================================================*/


#ifdef __cplusplus
}
#endif

#endif /* REG_ESYS_SYNC_TIMER_H */

/** @} */