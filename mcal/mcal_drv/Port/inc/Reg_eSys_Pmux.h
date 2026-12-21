/**
*   @file Reg_eSys_Pmux.h
*   @version 1.0.1
*
*   @brief   AUTOSAR Port - Pmux low level driver register defines.
*   @details The description of the registers of the Pmux module.
*
*   @addtogroup Pmux
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Port PinMux
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifndef REG_ESYS_PMUX_H
#define REG_ESYS_PMUX_H

#ifdef __cplusplus
extern "C"{
#endif

#include "Reg_eSys_Common.h"

/*=================================================================================================
                               SOURCE FILE VERSION INFORMATION
=================================================================================================*/
/*
* @brief Parameters that shall be published within the driver header file and also in the
* module's description file
*/
#define REG_ESYS_PMUX_VENDOR_ID_H                     212
/* @violates @ref Port_Siul2_C_REF_3 Violates MISRA 2004 Required Rule 1.4 */
#define REG_ESYS_PMUX_AR_RELEASE_MAJOR_VERSION_H      4
/* @violates @ref Port_Siul2_C_REF_3 Violates MISRA 2004 Required Rule 1.4 */
#define REG_ESYS_PMUX_AR_RELEASE_MINOR_VERSION_H      4
/* @violates @ref Port_Siul2_C_REF_3 Violates MISRA 2004 Required Rule 1.4 */
#define REG_ESYS_PMUX_AR_RELEASE_REVISION_VERSION_H   0
#define REG_ESYS_PMUX_SW_MAJOR_VERSION_H              1
#define REG_ESYS_PMUX_SW_MINOR_VERSION_H              0
#define REG_ESYS_PMUX_SW_PATCH_VERSION_H              1

/*=================================================================================================
*                                      FILE VERSION CHECKS
=================================================================================================*/

/* Check if Reg_eSys_Pmux.h and Reg_eSys.h are of the same vendor */
#if (REG_ESYS_PMUX_VENDOR_ID_H != REG_ESYS_COMMON_VENDOR_ID)
    #error "Reg_eSys_Pmux.h and Reg_eSys.h have different vendor ids"
#endif
/* Check if Reg_eSys_Pmux.h and Reg_eSys.h are of the same Autosar version */
#if ((REG_ESYS_PMUX_AR_RELEASE_MAJOR_VERSION_H    != REG_ESYS_COMMON_AR_RELEASE_MAJOR_VERSION) || \
     (REG_ESYS_PMUX_AR_RELEASE_MINOR_VERSION_H    != REG_ESYS_COMMON_AR_RELEASE_MINOR_VERSION) || \
     (REG_ESYS_PMUX_AR_RELEASE_REVISION_VERSION_H != REG_ESYS_COMMON_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Reg_eSys_Pmux.h and Reg_eSys.h are different"
#endif


/* pin register data bit mask */
#define GPIO_PIN_DRIVE_STRENGTH_MASK_U32                ((uint32)0x0000000FU)
#define GPIO_PIN_SCHMIT_MASK_U32                        ((uint32)0x00000010U)
#define GPIO_PIN_PU_PD_MASK_U32                         ((uint32)0x000000C0U)
#define GPIO_PIN_FUNC_SEL_MASK_U32                      ((uint32)0x000F0000U)



#define PINPAD_CFG_VDET_G2_ADDR                         (AXERA_PIN_REG_G2_BASEADDR + 0x68U)
#define PINPAD_RO_VDET_G2_ADDR                          (AXERA_PIN_REG_G2_BASEADDR + 0x64U)
#define PINPAD_PIN_CTRL_G2_ADDR                         (AXERA_PIN_REG_G2_BASEADDR + 0x00U)

#define PINPAD_CFG_VDET_G3_ADDR                         (AXERA_PIN_REG_G3_BASEADDR + 0xB0U)
#define PINPAD_RO_VDET_G3_ADDR                          (AXERA_PIN_REG_G3_BASEADDR + 0xACU)
#define PINPAD_PIN_CTRL_G3_ADDR                         (AXERA_PIN_REG_G3_BASEADDR + 0x00U)

#define PINPAD_CFG_VDET_G5_ADDR                         (AXERA_PIN_REG_G5_BASEADDR + 0x128U)
#define PINPAD_RO_VDET_G5_ADDR                          (AXERA_PIN_REG_G5_BASEADDR + 0x124U)
#define PINPAD_PIN_CTRL_G5_ADDR                         (AXERA_PIN_REG_G5_BASEADDR + 0x00U)

#define PINPAD_CFG_VDET_G6_ADDR                         (AXERA_PIN_REG_G6_BASEADDR + 0xF8U)
#define PINPAD_RO_VDET_G6_ADDR                          (AXERA_PIN_REG_G6_BASEADDR + 0xF4U)
#define PINPAD_PIN_CTRL_G6_ADDR                         (AXERA_PIN_REG_G6_BASEADDR + 0x00U)

#define PINPAD_PIN_CTRL_MS12_MASK_U32                   ((uint32)0x00000180U)

#ifdef __cplusplus
}
#endif

#endif
/** @} */
