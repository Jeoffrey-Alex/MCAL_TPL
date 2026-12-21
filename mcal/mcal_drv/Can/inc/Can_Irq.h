/**
*   @file    Can_Irq.h
*   @version 1.0.0
*
*   @brief   AUTOSAR Can - module interface
*   @details Main header file - can include different IPV models.
*
*   @addtogroup CAN_DRIVER
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : FLEXCAN
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/
#ifndef CAN_IRQ_H
#define CAN_IRQ_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Can_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @{
* @file           Can_Irq.h
*/
#define Can_IRQ_VENDOR_ID_H                    212
#define Can_IRQ_MODULE_ID_H                    80
#define Can_IRQ_AR_RELEASE_MAJOR_VERSION_H     4
#define Can_IRQ_AR_RELEASE_MINOR_VERSION_H     4
#define Can_IRQ_AR_RELEASE_REVISION_VERSION_H  0
#define Can_IRQ_SW_MAJOR_VERSION_H             1
#define Can_IRQ_SW_MINOR_VERSION_H             1
#define Can_IRQ_SW_PATCH_VERSION_H             15
/**@}*/
/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
#define CAN_START_SEC_CODE
/* @violates @ref Can_Irq_c_REF_1 MISRA 2004 Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_Irq_c_REF_2 MISRA 2004 Rule 19.15, Repeated include file MemMap.h  */
#include "Can_MemMap.h"


#if ((CAN_ERROR_NOTIFICATION_ENABLE == STD_ON) || (CAN_BUSOFFINT_SUPPORTED == STD_ON) || (CAN_TX_RX_INTR_SUPPORTED == STD_ON) || (CAN_PUBLIC_ICOM_SUPPORT == STD_ON))

#ifdef CAN_FCA_INDEX
ISR(Can_Isr_A);
#endif
#ifdef CAN_FCB_INDEX
ISR(Can_Isr_B);
#endif
#ifdef CAN_FCC_INDEX
ISR(Can_Isr_C);
#endif
#ifdef CAN_FCD_INDEX
ISR(Can_Isr_D);
#endif
#ifdef CAN_FCE_INDEX
ISR(Can_Isr_E);
#endif

#endif

#define CAN_STOP_SEC_CODE
/* @violates @ref Can_Irq_c_REF_1 MISRA 2004 Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_Irq_c_REF_2 MISRA 2004 Rule 19.15, Repeated include file MemMap.h  */
#include "Can_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /*TEMPLATE_H*/
