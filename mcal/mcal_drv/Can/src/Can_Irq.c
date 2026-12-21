/**
*   @file    Can_Irq.c
*   @implements Can_Irq.c_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Can - module interface
*   @details Interrupt routines for Can driver.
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


#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters. The used compilers use more than 31 chars for
* identifiers.
*
* @section [global]
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
* signifiance and case sensitivity are supported for external identifiers.
* The used compilers use more than 31 chars for identifiers.
*
* @section Can_Irq_c_REF_1
* Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* This violation is not fixed since the inclusion of MemMap.h is as per Autosar requirement MEMMAP003.
*
* @section Can_Irq_c_REF_2
* Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
* There are different kinds of execution code sections.
*
* @section Can_Irq_c_REF_4
* Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used
* This violation is due to the structure of the types used.
*
* @section Can_Irq_c_REF_5
* Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer.
* This macro compute the address of any register by using the hardware ofsset of the controller. The address calculated as an unsigned int
* is passed to  a macro for initializing the pointer with that address. (ex: see REG_WRITE32 macro).
*
* @section Can_Irq_c_REF_6
* Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed between a pointer type and an integral type.
*
* @section Can_Irq_c_REF_9
* Violates MISRA 2004 Advisory Rule 12.1, Use of mixed mode arithmetic
* This violation is due to the macro CAN_BIT_ASSIGN and no explicit cast operation used for the parameters passed
* to the macro. The care is taken for the parameters sent as inputs to the macro and hence unintended truncation of values
* would not result.
*
* @section Can_Irq_c_REF_10
* Violates MISRA 2004 Required Rule 8.10, external ... could be made static
* The respective code could not be made static because of layers architecture design of the driver.
*
* @section Can_Irq_c_REF_11
* Violates MISRA 2004 Required Rule 10.1 , The value of an expression of integer type shall not be implicitly
* converted to a different underlying type if:
*    a) it is not aconversion to a wider integer type of the same signedness,
*    b) the expression is complex,
*    c) the expression is not constant and is a function argument,
*    d) the expression is not constant and is a return expression.
*
*
*/

/*
(CAN035) The module Can_Irq.c contains the implementation of interrupt frames.The implementation of the interrupt service routine shall be in Can.c
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/**
* @file           Can_Irq.c
*/
#include "Can.h"
#include "Can_IPW.h"
#include "CanIf_Cbk.h"
#include "Mcal.h"
#include "Can_Irq.h"
#include "Can_Cfg.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/* The integration of incompatible files shall be avoided. */
#define CAN_VENDOR_ID_IRQ_C                      212
#define CAN_MODULE_ID_IRQ_C                      80
#define CAN_AR_RELEASE_MAJOR_VERSION_IRQ_C       4
#define CAN_AR_RELEASE_MINOR_VERSION_IRQ_C       4
#define CAN_AR_RELEASE_REVISION_VERSION_IRQ_C    0
#define CAN_SW_MAJOR_VERSION_IRQ_C               1
#define CAN_SW_MINOR_VERSION_IRQ_C               1
#define CAN_SW_PATCH_VERSION_IRQ_C               15


/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and CAN header file are of the same vendor */
#if (CAN_VENDOR_ID_IRQ_C != CAN_VENDOR_ID)
    #error "Can_Irq.c and Can.h have different vendor ids"
#endif
/* Check if current file and CAN header file are of the same module */
#if (CAN_MODULE_ID_IRQ_C != CAN_MODULE_ID)
    #error "Can_Irq.c and Can.h have different module ids"
#endif
/* Check if current file and CAN header file are of the same Autosar version */
#if ((CAN_AR_RELEASE_MAJOR_VERSION_IRQ_C    != CAN_AR_RELEASE_MAJOR_VERSION) || \
     (CAN_AR_RELEASE_MINOR_VERSION_IRQ_C    != CAN_AR_RELEASE_MINOR_VERSION) || \
     (CAN_AR_RELEASE_REVISION_VERSION_IRQ_C != CAN_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Can_Irq.c and Can.h are different"
#endif
/* Check if current file and CAN header file are of the same Software version */
#if ((CAN_SW_MAJOR_VERSION_IRQ_C != CAN_SW_MAJOR_VERSION) || \
     (CAN_SW_MINOR_VERSION_IRQ_C != CAN_SW_MINOR_VERSION) || \
     (CAN_SW_PATCH_VERSION_IRQ_C != CAN_SW_PATCH_VERSION))
    #error "Software Version Numbers of Can_Irq.c and Can.h are different"
#endif


/* Check if current file and CAN_IPW header file are of the same vendor */
#if (CAN_VENDOR_ID_IRQ_C != CAN_IPW_VENDOR_ID_H)
    #error "Can_Irq.c and Can_IPW.h have different vendor ids"
#endif
/* Check if current file and CAN header file are of the same module */
#if (CAN_MODULE_ID_IRQ_C != CAN_IPW_MODULE_ID_H)
    #error "Can_Irq.c and Can_IPW.h have different module ids"
#endif
/* Check if current file and CAN_IPW header file are of the same Autosar version */
#if ((CAN_AR_RELEASE_MAJOR_VERSION_IRQ_C    != CAN_IPW_AR_RELEASE_MAJOR_VERSION_H) || \
     (CAN_AR_RELEASE_MINOR_VERSION_IRQ_C    != CAN_IPW_AR_RELEASE_MINOR_VERSION_H) || \
     (CAN_AR_RELEASE_REVISION_VERSION_IRQ_C != CAN_IPW_AR_RELEASE_REVISION_VERSION_H))
    #error "AutoSar Version Numbers of Can_Irq.c and Can_IPW.h are different"
#endif
/* Check if current file and CAN_IPW header file are of the same Software version */
#if ((CAN_SW_MAJOR_VERSION_IRQ_C != CAN_IPW_SW_MAJOR_VERSION_H) || \
     (CAN_SW_MINOR_VERSION_IRQ_C != CAN_IPW_SW_MINOR_VERSION_H) || \
     (CAN_SW_PATCH_VERSION_IRQ_C != CAN_IPW_SW_PATCH_VERSION_H))
    #error "Software Version Numbers of Can_Irq.c and Can_IPW.h are different"
#endif

#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    /* Check if current file and CANIF_CBK header file are of the same version */
    #if ((CAN_AR_RELEASE_MAJOR_VERSION_IRQ_C != CANIF_CBK_AR_RELEASE_MAJOR_VERSION) || \
         (CAN_AR_RELEASE_MINOR_VERSION_IRQ_C != CANIF_CBK_AR_RELEASE_MINOR_VERSION))
        #error "AutoSar Version Numbers of Can_Irq.c and CanIf_Cbk.h are different"
    #endif
    /* Check if current file and Mcal.h header file are of the same version */
    #if ((CAN_AR_RELEASE_MAJOR_VERSION_IRQ_C != MCAL_AR_RELEASE_MAJOR_VERSION) || \
         (CAN_AR_RELEASE_MINOR_VERSION_IRQ_C != MCAL_AR_RELEASE_MINOR_VERSION))
        #error "AutoSar Version Numbers of Can_Irq.c and Mcal.h are different"
    #endif
#endif


/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/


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
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#define CAN_START_SEC_CODE
/* @violates @ref Can_Irq_c_REF_1 MISRA 2004 Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_Irq_c_REF_2 MISRA 2004 Rule 19.15, Repeated include file MemMap.h  */
#include "Can_MemMap.h"


#if ((CAN_ERROR_NOTIFICATION_ENABLE == STD_ON) || (CAN_BUSOFFINT_SUPPORTED == STD_ON) || (CAN_TX_RX_INTR_SUPPORTED == STD_ON) || (CAN_PUBLIC_ICOM_SUPPORT == STD_ON))

#ifdef CAN_FCA_INDEX
ISR(Can_Isr_A)
{
    uint32 can_status = 0U;
    #if ((CAN_A_BUSOFFINT_SUPPORTED == STD_ON) || (CAN_A_ERROR_NOTIFICATION_ENABLE == STD_ON))
    uint32 can_esr1 = 0U;
    uint32 can_temp = 0U;
    #if (CAN_A_BUSOFFINT_SUPPORTED == STD_ON)
    uint32 can_busoff_mask = 0U;
    #endif
    #if (CAN_A_ERROR_NOTIFICATION_ENABLE == STD_ON)
    uint32 can_err_mask= 0U;
    #if (CAN_FD_MODE_ENABLE == STD_ON)
    uint32 can_err_fast_mask = 0U;
    #endif
    #endif
    #endif
    uint8  u8RegCount = 0U;
    if ( CAN_CS_STARTED != Can_ControllerStatuses[CAN_FCA_INDEX].ControllerState )
        {
            REG_WRITE32( FLEXCAN_ESR(FLEXCAN_A_OFFSET), (FLEXCAN_ESR_BOFFINT_U32 & FLEXCAN_ESR_CONFIG_MASK_U32));
            REG_WRITE32( FLEXCAN_ESR(FLEXCAN_A_OFFSET), (FLEXCAN_ESR_ERRINT_U32 & FLEXCAN_ESR_CONFIG_MASK_U32));
            #if (CAN_FD_MODE_ENABLE == STD_ON)
            if ((((uint32)REG_READ32(FLEXCAN_MCR(FLEXCAN_A_OFFSET)) & FLEXCAN_MCR_FDEN_U32) >> FLEXCAN_MCR_FDEN_SHIFT) != 0U)
            {
                REG_WRITE32( FLEXCAN_ESR(FLEXCAN_A_OFFSET), (FLEXCAN_ESR_ERRINT_FAST_U32 & FLEXCAN_ESR_CONFIG_MASK_U32));
            }
            #endif
            for (u8RegCount=(uint8)0; u8RegCount < (uint8)((uint8)CAN_MAXMB_SUPPORTED >> FLEXCAN_MB_SHIFT5BIT_U8); u8RegCount++)
            {
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                can_status = REG_READ32(Can_IflagImask[u8RegCount][FLEXCAN_A_OFFSET].u32CanIflag);
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_WRITE32(Can_IflagImask[u8RegCount][FLEXCAN_A_OFFSET].u32CanIflag,can_status);
            }
        }
        else
        {
            #if (CAN_A_BUSOFFINT_SUPPORTED == STD_ON) || (CAN_A_ERROR_NOTIFICATION_ENABLE == STD_ON)
            can_esr1 = REG_READ32( FLEXCAN_ESR(FLEXCAN_A_OFFSET));
            #endif
            /*Check for bus-off interrupt*/
            #if (CAN_A_BUSOFFINT_SUPPORTED == STD_ON)
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_busoff_mask = (uint32)(REG_READ32( FLEXCAN_CTRL(FLEXCAN_A_OFFSET))) & FLEXCAN_CTRL_BOFFMSK_U32;
            can_busoff_mask = can_busoff_mask >> FLEXCAN_CTRL_BOFFMSK_SHIFT_U8;
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_status = (can_esr1 & FLEXCAN_ESR_BOFFINT_U32) >> FLEXCAN_ESR_BOFFINT_SHIFT;
            can_temp =(can_busoff_mask & can_status);
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
            if ( (uint32)CAN_CONTROLLERCONFIG_BOPOL_EN_U32 != (CAN_CONTROLLERCONFIG_BOPOL_EN_U32 & (CanStatic_pControlerDescriptors[CAN_FCA_INDEX].u32Options)) )
            {
                if ( (uint32)0U != can_temp )
                {
                    /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                    if ( E_OK == (Std_ReturnType)Can_IPW_SetControllerMode( CAN_FCA_INDEX,  &(Can_pCurrentConfig->ControlerDescriptors[CAN_FCA_INDEX]), CAN_CS_STOPPED,(boolean)FALSE) )
                    {
                        /* Process BusOff condition for controller ID of FlexCAN FC */
                        Can_IPW_ProcessBusOff( CAN_FCA_INDEX);
                        CanIf_ControllerBusOff(CAN_FCA_INDEX);
                    }
                }
                /* Clear the ESR[BOFF_INT] bus off interrupt flag (w1c). */
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                REG_WRITE32( FLEXCAN_ESR(FLEXCAN_A_OFFSET), FLEXCAN_ESR_BOFFINT_U32) ;
            }
            #endif
            /*Check for error interrupt*/
            #if (CAN_A_ERROR_NOTIFICATION_ENABLE == STD_ON)
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_err_mask = (uint32)REG_READ32(((uint32)( FLEXCAN_CTRL(FLEXCAN_A_OFFSET)))) & FLEXCAN_CTRL_ERRMSK_U32;
            can_err_mask = can_err_mask >> FLEXCAN_CTRL_ERRMSK_SHIFT_U8;
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_status  = (can_esr1 & FLEXCAN_ESR_ERRINT_U32) >> FLEXCAN_ESR_ERRINT_SHIFT;
            can_temp=(can_err_mask &  can_status);
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
            if ( (uint32)CAN_CONTROLLERCONFIG_ERR_EN_U32 == (CAN_CONTROLLERCONFIG_ERR_EN_U32 & (Can_pControlerDescriptors[CAN_FCA_INDEX].u32Options)) )
            {
                if ( (uint32)0U != can_temp )
                {
                    /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                    if ( NULL_PTR != CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCA_INDEX].Can_ErrorNotification)
                    {
                        /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                        CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCA_INDEX].Can_ErrorNotification(CAN_FCA_INDEX,can_esr1);
                    }
                }
                /* Clear the ESR[ERR_INT] bus off interrupt flag (w1c). */
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                REG_WRITE32( FLEXCAN_ESR(FLEXCAN_A_OFFSET), FLEXCAN_ESR_ERRINT_U32) ;
                #if (CAN_FD_MODE_ENABLE == STD_ON)
                can_err_fast_mask = (uint32)REG_READ32(FLEXCAN_CTRL2(FLEXCAN_A_OFFSET)) & FLEXCAN_FD_CTRL2_ERRMSK_FAST_U32;
                can_err_fast_mask = can_err_fast_mask >> FLEXCAN_CTRL2_ERRMASK_FAST_SHIFT;
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                can_status  = (can_esr1 & FLEXCAN_ESR_ERRINT_FAST_U32) >> FLEXCAN_ESR_ERRINT_FAST_SHIFT;
                can_temp = can_status & can_err_fast_mask;
                if ((((uint32)REG_READ32(FLEXCAN_MCR(FLEXCAN_A_OFFSET)) & FLEXCAN_MCR_FDEN_U32) >> FLEXCAN_MCR_FDEN_SHIFT) != 0U)
                {
                    if ( (uint32)0U != can_temp )
                    {
                        /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                        if ( NULL_PTR != CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCA_INDEX].Can_ErrorFDNotification)
                        {
                            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                            CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCA_INDEX].Can_ErrorFDNotification(CAN_FCA_INDEX,can_esr1);
                        }
                    }
                    /* Clear the ESR[ERR_FAST_INT] bus off interrupt flag (w1c). */
                    REG_WRITE32( FLEXCAN_ESR(FLEXCAN_A_OFFSET), FLEXCAN_ESR_ERRINT_FAST_U32) ;
                }
                #endif
            }
            #endif
            /*Check for interrupts generated by MB or Rxfifo*/
            #if ((CAN_A_RXINT_SUPPORTED == STD_ON) || (CAN_A_TXINT_SUPPORTED == STD_ON))
            /* Tx: process from FirstTx to (MaxMB-1) */
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                Can_IPW_ProcessTx( CAN_FCA_INDEX, (uint8)0U, (uint8)(Can_pCurrentConfig->ControlerDescriptors[CAN_FCA_INDEX].u8MaxMBCount - (uint8)1U) );
            /* Rx: process from 0 to (FirstTx-1) */
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                Can_IPW_ProcessRx( CAN_FCA_INDEX, (uint8)0U, (uint8)(Can_pCurrentConfig->ControlerDescriptors[CAN_FCA_INDEX].u8MaxMBCount - (uint8)1U) );
            #if (CAN_A_ENHANCE_FIFO_EN == STD_ON)
            FlexCAN_ProcessIRQHandlerEnhancedRxFIFO((uint8)CAN_FCA_INDEX);
            #endif
            #endif

            #if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
            if ((boolean)TRUE == CanStatic_pControlerDescriptors[CAN_FCA_INDEX].bPnWakeUpSupported)
            {
                Can_IPW_ProcessWakeupPN(CAN_FCA_INDEX);
            }
            #endif
        }
        EXIT_INTERRUPT();
}
#endif

#ifdef CAN_FCB_INDEX
ISR(Can_Isr_B)
{
    uint32 can_status = 0U;
    #if ((CAN_B_BUSOFFINT_SUPPORTED == STD_ON) || (CAN_B_ERROR_NOTIFICATION_ENABLE == STD_ON))
    uint32 can_esr1 = 0U;
    uint32 can_temp = 0U;
    #if (CAN_B_BUSOFFINT_SUPPORTED == STD_ON)
    uint32 can_busoff_mask = 0U;
    #endif
    #if (CAN_B_ERROR_NOTIFICATION_ENABLE == STD_ON)
    uint32 can_err_mask= 0U;
    #if (CAN_FD_MODE_ENABLE == STD_ON)
    uint32 can_err_fast_mask = 0U;
    #endif
    #endif
    #endif
    uint8  u8RegCount = 0U;
        if ( CAN_CS_STARTED != Can_ControllerStatuses[CAN_FCB_INDEX].ControllerState )
        {
            REG_WRITE32( FLEXCAN_ESR(FLEXCAN_B_OFFSET), (FLEXCAN_ESR_BOFFINT_U32 & FLEXCAN_ESR_CONFIG_MASK_U32));
            REG_WRITE32( FLEXCAN_ESR(FLEXCAN_B_OFFSET), (FLEXCAN_ESR_ERRINT_U32 & FLEXCAN_ESR_CONFIG_MASK_U32));
            #if (CAN_FD_MODE_ENABLE == STD_ON)
            if ((((uint32)REG_READ32(FLEXCAN_MCR(FLEXCAN_B_OFFSET)) & FLEXCAN_MCR_FDEN_U32) >> FLEXCAN_MCR_FDEN_SHIFT) != 0U)
            {
                REG_WRITE32( FLEXCAN_ESR(FLEXCAN_B_OFFSET), (FLEXCAN_ESR_ERRINT_FAST_U32 & FLEXCAN_ESR_CONFIG_MASK_U32));
            }
            #endif
            for (u8RegCount=(uint8)0; u8RegCount < (uint8)((uint8)CAN_MAXMB_SUPPORTED >> FLEXCAN_MB_SHIFT5BIT_U8); u8RegCount++)
            {
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                can_status = REG_READ32(Can_IflagImask[u8RegCount][FLEXCAN_B_OFFSET].u32CanIflag);
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_WRITE32(Can_IflagImask[u8RegCount][FLEXCAN_B_OFFSET].u32CanIflag,can_status);
            }
        }
        else
        {
            #if (CAN_B_BUSOFFINT_SUPPORTED == STD_ON) || (CAN_B_ERROR_NOTIFICATION_ENABLE == STD_ON)
            can_esr1 = REG_READ32( FLEXCAN_ESR(FLEXCAN_B_OFFSET));
            #endif
            /*Check for bus-off interrupt*/
            #if (CAN_B_BUSOFFINT_SUPPORTED == STD_ON)
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_busoff_mask = (uint32)(REG_READ32( FLEXCAN_CTRL(FLEXCAN_B_OFFSET))) & FLEXCAN_CTRL_BOFFMSK_U32;
            can_busoff_mask = can_busoff_mask >> FLEXCAN_CTRL_BOFFMSK_SHIFT_U8;
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_status = (can_esr1 & FLEXCAN_ESR_BOFFINT_U32) >> FLEXCAN_ESR_BOFFINT_SHIFT;
            can_temp =(can_busoff_mask & can_status);
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
            if ( (uint32)CAN_CONTROLLERCONFIG_BOPOL_EN_U32 != (CAN_CONTROLLERCONFIG_BOPOL_EN_U32 & (CanStatic_pControlerDescriptors[CAN_FCB_INDEX].u32Options)) )
            {
                if ( (uint32)0U != can_temp )
                {
                    /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                    if ( E_OK == (Std_ReturnType)Can_IPW_SetControllerMode( CAN_FCB_INDEX,  &(Can_pCurrentConfig->ControlerDescriptors[CAN_FCB_INDEX]), CAN_CS_STOPPED,(boolean)FALSE) )
                    {
                        /* Process BusOff condition for controller ID of FlexCAN FC */
                        Can_IPW_ProcessBusOff( CAN_FCB_INDEX);
                        CanIf_ControllerBusOff(CAN_FCB_INDEX);
                    }
                }
                /* Clear the ESR[BOFF_INT] bus off interrupt flag (w1c). */
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                REG_WRITE32( FLEXCAN_ESR(FLEXCAN_B_OFFSET), FLEXCAN_ESR_BOFFINT_U32) ;
            }
            #endif
            /*Check for error interrupt*/
            #if (CAN_B_ERROR_NOTIFICATION_ENABLE == STD_ON)
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_err_mask = (uint32)REG_READ32(((uint32)( FLEXCAN_CTRL(FLEXCAN_B_OFFSET)))) & FLEXCAN_CTRL_ERRMSK_U32;
            can_err_mask = can_err_mask >> FLEXCAN_CTRL_ERRMSK_SHIFT_U8;
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_status  = (can_esr1 & FLEXCAN_ESR_ERRINT_U32) >> FLEXCAN_ESR_ERRINT_SHIFT;
            can_temp=(can_err_mask &  can_status);
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
            if ( (uint32)CAN_CONTROLLERCONFIG_ERR_EN_U32 == (CAN_CONTROLLERCONFIG_ERR_EN_U32 & (Can_pControlerDescriptors[CAN_FCB_INDEX].u32Options)) )
            {
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                if ( (uint32)0U != can_temp )
                {
                    /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                    if ( NULL_PTR != CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCB_INDEX].Can_ErrorNotification)
                    {
                        /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                        CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCB_INDEX].Can_ErrorNotification(CAN_FCB_INDEX,can_esr1);
                    }
                }
                 /* Clear the ESR[ERR_INT] bus off interrupt flag (w1c). */
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                REG_WRITE32(FLEXCAN_ESR(FLEXCAN_B_OFFSET), FLEXCAN_ESR_ERRINT_U32) ;
                #if (CAN_FD_MODE_ENABLE == STD_ON)
                can_err_fast_mask = (uint32)REG_READ32(FLEXCAN_CTRL2(FLEXCAN_B_OFFSET)) & FLEXCAN_FD_CTRL2_ERRMSK_FAST_U32;
                can_err_fast_mask = can_err_fast_mask >> FLEXCAN_CTRL2_ERRMASK_FAST_SHIFT;
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                can_status  = (can_esr1 & FLEXCAN_ESR_ERRINT_FAST_U32) >> FLEXCAN_ESR_ERRINT_FAST_SHIFT;
                can_temp = can_status & can_err_fast_mask;
                if ((((uint32)REG_READ32(FLEXCAN_MCR(FLEXCAN_B_OFFSET)) & FLEXCAN_MCR_FDEN_U32) >> FLEXCAN_MCR_FDEN_SHIFT) != 0U)
                {
                    if ( (uint32)0U != can_temp )
                    {
                        /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                        if ( NULL_PTR != CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCB_INDEX].Can_ErrorFDNotification)
                        {
                            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                            CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCB_INDEX].Can_ErrorFDNotification(CAN_FCB_INDEX,can_esr1);
                        }
                    }
                    /* Clear the ESR[ERR_FAST_INT] bus off interrupt flag (w1c). */
                    REG_WRITE32( FLEXCAN_ESR(FLEXCAN_B_OFFSET), FLEXCAN_ESR_ERRINT_FAST_U32) ;
                }
                #endif
            }
            #endif
            /*Check for interrupts generated by MB or Rxfifo*/
            #if ((CAN_B_RXINT_SUPPORTED == STD_ON) || (CAN_B_TXINT_SUPPORTED == STD_ON))
            /* Tx: process from FirstTx to (MaxMB-1) */
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                Can_IPW_ProcessTx( CAN_FCB_INDEX, (uint8)0U, (uint8)(Can_pCurrentConfig->ControlerDescriptors[CAN_FCB_INDEX].u8MaxMBCount - (uint8)1U) );
            /* Rx: process from 0 to (FirstTx-1) */
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                Can_IPW_ProcessRx( CAN_FCB_INDEX, (uint8)0U, (uint8)(Can_pCurrentConfig->ControlerDescriptors[CAN_FCB_INDEX].u8MaxMBCount - (uint8)1U) );

            #if (CAN_B_ENHANCE_FIFO_EN == STD_ON)
            FlexCAN_ProcessIRQHandlerEnhancedRxFIFO((uint8)CAN_FCB_INDEX);
            #endif
            #endif
            #if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
            if ((boolean)TRUE == CanStatic_pControlerDescriptors[CAN_FCB_INDEX].bPnWakeUpSupported)
            {
                Can_IPW_ProcessWakeupPN(CAN_FCB_INDEX);
            }
            #endif

        }
        EXIT_INTERRUPT();
}
#endif

#ifdef CAN_FCC_INDEX
ISR(Can_Isr_C)
{
    uint32 can_status = 0U;
    #if ((CAN_C_BUSOFFINT_SUPPORTED == STD_ON) || (CAN_C_ERROR_NOTIFICATION_ENABLE == STD_ON))
    uint32 can_esr1 = 0U;
    uint32 can_temp = 0U;
    #if (CAN_C_BUSOFFINT_SUPPORTED == STD_ON)
    uint32 can_busoff_mask = 0U;
    #endif
    #if (CAN_C_ERROR_NOTIFICATION_ENABLE == STD_ON)
    uint32 can_err_mask= 0U;
    #if (CAN_FD_MODE_ENABLE == STD_ON)
    uint32 can_err_fast_mask = 0U;
    #endif
    #endif
    #endif
    uint8  u8RegCount = 0U;
        if ( CAN_CS_STARTED != Can_ControllerStatuses[CAN_FCC_INDEX].ControllerState )
        {
            REG_WRITE32( FLEXCAN_ESR(FLEXCAN_C_OFFSET), (FLEXCAN_ESR_BOFFINT_U32 & FLEXCAN_ESR_CONFIG_MASK_U32));
            REG_WRITE32( FLEXCAN_ESR(FLEXCAN_C_OFFSET), (FLEXCAN_ESR_ERRINT_U32 & FLEXCAN_ESR_CONFIG_MASK_U32));
            #if (CAN_FD_MODE_ENABLE == STD_ON)
            if ((((uint32)REG_READ32(FLEXCAN_MCR(FLEXCAN_C_OFFSET)) & FLEXCAN_MCR_FDEN_U32) >> FLEXCAN_MCR_FDEN_SHIFT) != 0U)
            {
                REG_WRITE32( FLEXCAN_ESR(FLEXCAN_C_OFFSET), (FLEXCAN_ESR_ERRINT_FAST_U32 & FLEXCAN_ESR_CONFIG_MASK_U32));
            }
            #endif
            for (u8RegCount=(uint8)0; u8RegCount < (uint8)((uint8)CAN_MAXMB_SUPPORTED >> FLEXCAN_MB_SHIFT5BIT_U8); u8RegCount++)
            {
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                can_status = REG_READ32(Can_IflagImask[u8RegCount][FLEXCAN_C_OFFSET].u32CanIflag);
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_WRITE32(Can_IflagImask[u8RegCount][FLEXCAN_C_OFFSET].u32CanIflag,can_status);
            }
        }
        else
        {
            #if (CAN_C_BUSOFFINT_SUPPORTED == STD_ON) || (CAN_C_ERROR_NOTIFICATION_ENABLE == STD_ON)
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            can_esr1 = REG_READ32( FLEXCAN_ESR(FLEXCAN_C_OFFSET));
            #endif
            /*Check for bus-off interrupt*/
            #if (CAN_C_BUSOFFINT_SUPPORTED == STD_ON)
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_busoff_mask = (uint32)(REG_READ32( FLEXCAN_CTRL(FLEXCAN_C_OFFSET))) & FLEXCAN_CTRL_BOFFMSK_U32;
            can_busoff_mask = can_busoff_mask >> FLEXCAN_CTRL_BOFFMSK_SHIFT_U8;
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_status = (can_esr1 & FLEXCAN_ESR_BOFFINT_U32) >> FLEXCAN_ESR_BOFFINT_SHIFT;
            can_temp =(can_busoff_mask & can_status);
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
            if ( (uint32)CAN_CONTROLLERCONFIG_BOPOL_EN_U32 != (CAN_CONTROLLERCONFIG_BOPOL_EN_U32 & (CanStatic_pControlerDescriptors[CAN_FCC_INDEX].u32Options)) )
            {
                if ( (uint32)0U != can_temp )
                {
                    /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                    if ( E_OK == (Std_ReturnType)Can_IPW_SetControllerMode( CAN_FCC_INDEX,  &(Can_pCurrentConfig->ControlerDescriptors[CAN_FCC_INDEX]), CAN_CS_STOPPED,(boolean)FALSE) )
                    {
                        /* Process BusOff condition for controller ID of FlexCAN FC */
                        Can_IPW_ProcessBusOff( CAN_FCC_INDEX);
                        CanIf_ControllerBusOff(CAN_FCC_INDEX);
                    }
                }
                /* Clear the ESR[BOFF_INT] bus off interrupt flag (w1c). */
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                REG_WRITE32( FLEXCAN_ESR(FLEXCAN_C_OFFSET), FLEXCAN_ESR_BOFFINT_U32) ;
            }
            #endif
            /*Check for error interrupt*/
            #if (CAN_C_ERROR_NOTIFICATION_ENABLE == STD_ON)
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_err_mask = (uint32)REG_READ32(((uint32)( FLEXCAN_CTRL(FLEXCAN_C_OFFSET)))) & FLEXCAN_CTRL_ERRMSK_U32;
            can_err_mask = can_err_mask >> FLEXCAN_CTRL_ERRMSK_SHIFT_U8;
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_status = (can_esr1 & FLEXCAN_ESR_ERRINT_U32) >> FLEXCAN_ESR_ERRINT_SHIFT;
            can_temp=(can_err_mask &  can_status);
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
            if ( (uint32)CAN_CONTROLLERCONFIG_ERR_EN_U32 == (CAN_CONTROLLERCONFIG_ERR_EN_U32 & (Can_pControlerDescriptors[CAN_FCC_INDEX].u32Options)) )
            {
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                if ( (uint32)0U != can_temp )
                {
                    /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                    if ( NULL_PTR != CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCC_INDEX].Can_ErrorNotification)
                    {
                        /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                        CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCC_INDEX].Can_ErrorNotification(CAN_FCC_INDEX,can_esr1);
                    }
                }
                 /* Clear the ESR[ERR_INT] bus off interrupt flag (w1c). */
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                REG_WRITE32(FLEXCAN_ESR(FLEXCAN_C_OFFSET), FLEXCAN_ESR_ERRINT_U32) ;
                #if (CAN_FD_MODE_ENABLE == STD_ON)
                can_err_fast_mask = (uint32)REG_READ32(FLEXCAN_CTRL2(FLEXCAN_C_OFFSET)) & FLEXCAN_FD_CTRL2_ERRMSK_FAST_U32;
                can_err_fast_mask = can_err_fast_mask >> FLEXCAN_CTRL2_ERRMASK_FAST_SHIFT;
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                can_status  = (can_esr1 & FLEXCAN_ESR_ERRINT_FAST_U32) >> FLEXCAN_ESR_ERRINT_FAST_SHIFT;
                can_temp = can_status & can_err_fast_mask;
                if ((((uint32)REG_READ32(FLEXCAN_MCR(FLEXCAN_C_OFFSET)) & FLEXCAN_MCR_FDEN_U32) >> FLEXCAN_MCR_FDEN_SHIFT) != 0U)
                {
                    if ( (uint32)0U != can_temp )
                    {
                        /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                        if ( NULL_PTR != CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCC_INDEX].Can_ErrorFDNotification)
                        {
                            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                            CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCC_INDEX].Can_ErrorFDNotification(CAN_FCC_INDEX,can_esr1);
                        }
                    }
                    /* Clear the ESR[ERR_FAST_INT] bus off interrupt flag (w1c). */
                    REG_WRITE32( FLEXCAN_ESR(FLEXCAN_C_OFFSET), FLEXCAN_ESR_ERRINT_FAST_U32) ;
                }
                #endif
            }
            #endif
            /*Check for interrupts generated by MB or Rxfifo*/
            #if ((CAN_C_RXINT_SUPPORTED == STD_ON) || (CAN_C_TXINT_SUPPORTED == STD_ON))
            /* Tx: process from FirstTx to (MaxMB-1) */
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                Can_IPW_ProcessTx( CAN_FCC_INDEX, (uint8)0U, (uint8)(Can_pCurrentConfig->ControlerDescriptors[CAN_FCC_INDEX].u8MaxMBCount - (uint8)1U) );
            /* Rx: process from 0 to (FirstTx-1) */
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                Can_IPW_ProcessRx( CAN_FCC_INDEX, (uint8)0U, (uint8)(Can_pCurrentConfig->ControlerDescriptors[CAN_FCC_INDEX].u8MaxMBCount - (uint8)1U) );

            #if (CAN_C_ENHANCE_FIFO_EN == STD_ON)
            FlexCAN_ProcessIRQHandlerEnhancedRxFIFO((uint8)CAN_FCC_INDEX);
            #endif
            #endif
            #if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
            if ((boolean)TRUE == CanStatic_pControlerDescriptors[CAN_FCC_INDEX].bPnWakeUpSupported)
            {
                Can_IPW_ProcessWakeupPN(CAN_FCC_INDEX);
            }
            #endif

        }
        EXIT_INTERRUPT();
}
#endif

#ifdef CAN_FCD_INDEX
ISR(Can_Isr_D)
{
    uint32 can_status = 0U;
    #if ((CAN_D_BUSOFFINT_SUPPORTED == STD_ON) || (CAN_D_ERROR_NOTIFICATION_ENABLE == STD_ON))
    uint32 can_esr1 = 0U;
    uint32 can_temp = 0U;
    #if (CAN_D_BUSOFFINT_SUPPORTED == STD_ON)
    uint32 can_busoff_mask = 0U;
    #endif
    #if (CAN_D_ERROR_NOTIFICATION_ENABLE == STD_ON)
    uint32 can_err_mask= 0U;
    #if (CAN_FD_MODE_ENABLE == STD_ON)
    uint32 can_err_fast_mask = 0U;
    #endif
    #endif
    #endif
    uint8  u8RegCount = 0U;
        if ( CAN_CS_STARTED != Can_ControllerStatuses[CAN_FCD_INDEX].ControllerState )
        {
            REG_WRITE32( FLEXCAN_ESR(FLEXCAN_D_OFFSET), (FLEXCAN_ESR_BOFFINT_U32 & FLEXCAN_ESR_CONFIG_MASK_U32));
            REG_WRITE32( FLEXCAN_ESR(FLEXCAN_D_OFFSET), (FLEXCAN_ESR_ERRINT_U32 & FLEXCAN_ESR_CONFIG_MASK_U32));
            #if (CAN_FD_MODE_ENABLE == STD_ON)
            if ((((uint32)REG_READ32(FLEXCAN_MCR(FLEXCAN_D_OFFSET)) & FLEXCAN_MCR_FDEN_U32) >> FLEXCAN_MCR_FDEN_SHIFT) != 0U)
            {
                REG_WRITE32( FLEXCAN_ESR(FLEXCAN_D_OFFSET), (FLEXCAN_ESR_ERRINT_FAST_U32 & FLEXCAN_ESR_CONFIG_MASK_U32));
            }
            #endif
            for (u8RegCount=(uint8)0; u8RegCount < (uint8)((uint8)CAN_MAXMB_SUPPORTED >> FLEXCAN_MB_SHIFT5BIT_U8); u8RegCount++)
            {
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                can_status = REG_READ32(Can_IflagImask[u8RegCount][FLEXCAN_D_OFFSET].u32CanIflag);
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_WRITE32(Can_IflagImask[u8RegCount][FLEXCAN_D_OFFSET].u32CanIflag,can_status);
            }
        }
        else
        {
            #if (CAN_D_BUSOFFINT_SUPPORTED == STD_ON) || (CAN_D_ERROR_NOTIFICATION_ENABLE == STD_ON)
            can_esr1 = REG_READ32( FLEXCAN_ESR(FLEXCAN_D_OFFSET));
            #endif
            /*Check for bus-off interrupt*/
            #if (CAN_D_BUSOFFINT_SUPPORTED == STD_ON)
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_busoff_mask = (uint32)(REG_READ32( FLEXCAN_CTRL(FLEXCAN_D_OFFSET))) & FLEXCAN_CTRL_BOFFMSK_U32;
            can_busoff_mask = can_busoff_mask >> FLEXCAN_CTRL_BOFFMSK_SHIFT_U8;
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_status = (can_esr1 & FLEXCAN_ESR_BOFFINT_U32) >> FLEXCAN_ESR_BOFFINT_SHIFT;
            can_temp =(can_busoff_mask & can_status);
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
            if ( (uint32)CAN_CONTROLLERCONFIG_BOPOL_EN_U32 != (CAN_CONTROLLERCONFIG_BOPOL_EN_U32 & (CanStatic_pControlerDescriptors[CAN_FCD_INDEX].u32Options)) )
            {
                if ( (uint32)0U != can_temp )
                {
                    /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                    if ( E_OK == (Std_ReturnType)Can_IPW_SetControllerMode( CAN_FCD_INDEX,  &(Can_pCurrentConfig->ControlerDescriptors[CAN_FCD_INDEX]), CAN_CS_STOPPED,(boolean)FALSE) )
                    {
                        /* Process BusOff condition for controller ID of FlexCAN FC */
                        Can_IPW_ProcessBusOff( CAN_FCD_INDEX);
                        CanIf_ControllerBusOff(CAN_FCD_INDEX);
                    }
                }
                /* Clear the ESR[BOFF_INT] bus off interrupt flag (w1c). */
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                REG_WRITE32( FLEXCAN_ESR(FLEXCAN_D_OFFSET), FLEXCAN_ESR_BOFFINT_U32) ;
            }
            #endif
            /*Check for error interrupt*/
            #if (CAN_D_ERROR_NOTIFICATION_ENABLE == STD_ON)
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_err_mask = (uint32)REG_READ32(((uint32)( FLEXCAN_CTRL(FLEXCAN_D_OFFSET)))) & FLEXCAN_CTRL_ERRMSK_U32;
            can_err_mask = can_err_mask >> FLEXCAN_CTRL_ERRMSK_SHIFT_U8;
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_status  = (can_esr1 & FLEXCAN_ESR_ERRINT_U32) >> FLEXCAN_ESR_ERRINT_SHIFT;
            can_temp=(can_err_mask &  can_status);
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
            if ( (uint32)CAN_CONTROLLERCONFIG_ERR_EN_U32 == (CAN_CONTROLLERCONFIG_ERR_EN_U32 & (Can_pControlerDescriptors[CAN_FCD_INDEX].u32Options)) )
            {
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                if ( (uint32)0U != can_temp )
                {
                    /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                    if ( NULL_PTR != CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCD_INDEX].Can_ErrorNotification)
                    {
                        /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                        CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCD_INDEX].Can_ErrorNotification(CAN_FCD_INDEX,can_esr1);
                    }
                }
                 /* Clear the ESR[ERR_INT] bus off interrupt flag (w1c). */
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                REG_WRITE32(FLEXCAN_ESR(FLEXCAN_D_OFFSET), FLEXCAN_ESR_ERRINT_U32) ;
                #if (CAN_FD_MODE_ENABLE == STD_ON)
                can_err_fast_mask = (uint32)REG_READ32(FLEXCAN_CTRL2(FLEXCAN_D_OFFSET)) & FLEXCAN_FD_CTRL2_ERRMSK_FAST_U32;
                can_err_fast_mask = can_err_fast_mask >> FLEXCAN_CTRL2_ERRMASK_FAST_SHIFT;
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                can_status  = (can_esr1 & FLEXCAN_ESR_ERRINT_FAST_U32) >> FLEXCAN_ESR_ERRINT_FAST_SHIFT;
                can_temp = can_status & can_err_fast_mask;
                if ((((uint32)REG_READ32(FLEXCAN_MCR(FLEXCAN_D_OFFSET)) & FLEXCAN_MCR_FDEN_U32) >> FLEXCAN_MCR_FDEN_SHIFT) != 0U)
                {
                    if ( (uint32)0U != can_temp )
                    {
                        /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                        if ( NULL_PTR != CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCD_INDEX].Can_ErrorFDNotification)
                        {
                            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                            CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCD_INDEX].Can_ErrorFDNotification(CAN_FCD_INDEX,can_esr1);
                        }
                    }
                    /* Clear the ESR[ERR_FAST_INT] bus off interrupt flag (w1c). */
                    REG_WRITE32( FLEXCAN_ESR(FLEXCAN_D_OFFSET), FLEXCAN_ESR_ERRINT_FAST_U32) ;
                }
                #endif
            }
            #endif
            /*Check for interrupts generated by MB or Rxfifo*/
            #if ((CAN_D_RXINT_SUPPORTED == STD_ON) || (CAN_D_TXINT_SUPPORTED == STD_ON))
            /* Tx: process from FirstTx to (MaxMB-1) */
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                Can_IPW_ProcessTx( CAN_FCD_INDEX, (uint8)0U, (uint8)(Can_pCurrentConfig->ControlerDescriptors[CAN_FCD_INDEX].u8MaxMBCount - (uint8)1U) );
            /* Rx: process from 0 to (FirstTx-1) */
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                Can_IPW_ProcessRx( CAN_FCD_INDEX, (uint8)0U, (uint8)(Can_pCurrentConfig->ControlerDescriptors[CAN_FCD_INDEX].u8MaxMBCount - (uint8)1U) );

            #if (CAN_D_ENHANCE_FIFO_EN == STD_ON)
            FlexCAN_ProcessIRQHandlerEnhancedRxFIFO((uint8)CAN_FCD_INDEX);
            #endif
            #endif
            #if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
            if ((boolean)TRUE == CanStatic_pControlerDescriptors[CAN_FCD_INDEX].bPnWakeUpSupported)
            {
                Can_IPW_ProcessWakeupPN(CAN_FCD_INDEX);
            }
            #endif

        }
        EXIT_INTERRUPT();
}
#endif

#ifdef CAN_FCE_INDEX
ISR(Can_Isr_E)
{
    uint32 can_status = 0U;
    #if ((CAN_E_BUSOFFINT_SUPPORTED == STD_ON) || (CAN_E_ERROR_NOTIFICATION_ENABLE == STD_ON))
    uint32 can_esr1 = 0U;
    uint32 can_temp = 0U;
    #if (CAN_E_BUSOFFINT_SUPPORTED == STD_ON)
    uint32 can_busoff_mask = 0U;
    #endif
    #if (CAN_E_ERROR_NOTIFICATION_ENABLE == STD_ON)
    uint32 can_err_mask= 0U;
    #if (CAN_FD_MODE_ENABLE == STD_ON)
    uint32 can_err_fast_mask = 0U;
    #endif
    #endif
    #endif
    uint8  u8RegCount = 0U;
        if ( CAN_CS_STARTED != Can_ControllerStatuses[CAN_FCE_INDEX].ControllerState )
        {
            REG_WRITE32( FLEXCAN_ESR(FLEXCAN_E_OFFSET), (FLEXCAN_ESR_BOFFINT_U32 & FLEXCAN_ESR_CONFIG_MASK_U32));
            REG_WRITE32( FLEXCAN_ESR(FLEXCAN_E_OFFSET), (FLEXCAN_ESR_ERRINT_U32 & FLEXCAN_ESR_CONFIG_MASK_U32));
            #if (CAN_FD_MODE_ENABLE == STD_ON)
            if ((((uint32)REG_READ32(FLEXCAN_MCR(FLEXCAN_E_OFFSET)) & FLEXCAN_MCR_FDEN_U32) >> FLEXCAN_MCR_FDEN_SHIFT) != 0U)
            {
                REG_WRITE32( FLEXCAN_ESR(FLEXCAN_E_OFFSET), (FLEXCAN_ESR_ERRINT_FAST_U32 & FLEXCAN_ESR_CONFIG_MASK_U32));
            }
            #endif
            for (u8RegCount=(uint8)0; u8RegCount < (uint8)((uint8)CAN_MAXMB_SUPPORTED >> FLEXCAN_MB_SHIFT5BIT_U8); u8RegCount++)
            {
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                can_status = REG_READ32(Can_IflagImask[u8RegCount][FLEXCAN_E_OFFSET].u32CanIflag);
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                REG_WRITE32(Can_IflagImask[u8RegCount][FLEXCAN_E_OFFSET].u32CanIflag,can_status);
            }
        }
        else
        {
            #if (CAN_E_BUSOFFINT_SUPPORTED == STD_ON) || (CAN_E_ERROR_NOTIFICATION_ENABLE == STD_ON)
            can_esr1 = REG_READ32( FLEXCAN_ESR(FLEXCAN_E_OFFSET));
            #endif
            /*Check for bus-off interrupt*/
            #if (CAN_E_BUSOFFINT_SUPPORTED == STD_ON)
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_busoff_mask = (uint32)(REG_READ32( FLEXCAN_CTRL(FLEXCAN_E_OFFSET))) & FLEXCAN_CTRL_BOFFMSK_U32;
            can_busoff_mask = can_busoff_mask >> FLEXCAN_CTRL_BOFFMSK_SHIFT_U8;
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_status = (can_esr1 & FLEXCAN_ESR_BOFFINT_U32) >> FLEXCAN_ESR_BOFFINT_SHIFT;
            can_temp =(can_busoff_mask & can_status);
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
            if ( (uint32)CAN_CONTROLLERCONFIG_BOPOL_EN_U32 != (CAN_CONTROLLERCONFIG_BOPOL_EN_U32 & (CanStatic_pControlerDescriptors[CAN_FCE_INDEX].u32Options)) )
            {
                if ( (uint32)0U != can_temp )
                {
                    /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                    if ( E_OK == (Std_ReturnType)Can_IPW_SetControllerMode( CAN_FCE_INDEX,  &(Can_pCurrentConfig->ControlerDescriptors[CAN_FCE_INDEX]), CAN_CS_STOPPED,(boolean)FALSE) )
                    {
                        /* Process BusOff condition for controller ID of FlexCAN FC */
                        Can_IPW_ProcessBusOff( CAN_FCE_INDEX);
                        CanIf_ControllerBusOff(CAN_FCE_INDEX);
                    }
                }
                /* Clear the ESR[BOFF_INT] bus off interrupt flag (w1c). */
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                REG_WRITE32( FLEXCAN_ESR(FLEXCAN_E_OFFSET), FLEXCAN_ESR_BOFFINT_U32) ;
            }
            #endif
            /*Check for error interrupt*/
            #if (CAN_E_ERROR_NOTIFICATION_ENABLE == STD_ON)
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_err_mask = (uint32)REG_READ32(((uint32)( FLEXCAN_CTRL(FLEXCAN_E_OFFSET)))) & FLEXCAN_CTRL_ERRMSK_U32;
            can_err_mask = can_err_mask >> FLEXCAN_CTRL_ERRMSK_SHIFT_U8;
            /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
            /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
            can_status  = (can_esr1 & FLEXCAN_ESR_ERRINT_U32) >> FLEXCAN_ESR_ERRINT_SHIFT;
            can_temp=(can_err_mask &  can_status);
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
            if ( (uint32)CAN_CONTROLLERCONFIG_ERR_EN_U32 == (CAN_CONTROLLERCONFIG_ERR_EN_U32 & (Can_pControlerDescriptors[CAN_FCE_INDEX].u32Options)) )
            {
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                if ( (uint32)0U != can_temp )
                {
                    /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                    if ( NULL_PTR != CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCE_INDEX].Can_ErrorNotification)
                    {
                        /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                        CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCE_INDEX].Can_ErrorNotification(CAN_FCE_INDEX,can_esr1);
                    }
                }
                 /* Clear the ESR[ERR_INT] bus off interrupt flag (w1c). */
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                REG_WRITE32(FLEXCAN_ESR(FLEXCAN_E_OFFSET), FLEXCAN_ESR_ERRINT_U32) ;
                #if (CAN_FD_MODE_ENABLE == STD_ON)
                can_err_fast_mask = (uint32)REG_READ32(FLEXCAN_CTRL2(FLEXCAN_E_OFFSET)) & FLEXCAN_FD_CTRL2_ERRMSK_FAST_U32;
                can_err_fast_mask = can_err_fast_mask >> FLEXCAN_CTRL2_ERRMASK_FAST_SHIFT;
                /* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer. */
                /* @violates @ref Can_Flexcan_c_REF_9 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed */
                can_status  = (can_esr1 & FLEXCAN_ESR_ERRINT_FAST_U32) >> FLEXCAN_ESR_ERRINT_FAST_SHIFT;
                can_temp = can_status & can_err_fast_mask;
                if ((((uint32)REG_READ32(FLEXCAN_MCR(FLEXCAN_E_OFFSET)) & FLEXCAN_MCR_FDEN_U32) >> FLEXCAN_MCR_FDEN_SHIFT) != 0U)
                {
                    if ( (uint32)0U != can_temp )
                    {
                        /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                        if ( NULL_PTR != CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCE_INDEX].Can_ErrorFDNotification)
                        {
                            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                            CanStatic_pCurrentConfig->StaticControlerDescriptors[CAN_FCE_INDEX].Can_ErrorFDNotification(CAN_FCE_INDEX,can_esr1);
                        }
                    }
                    /* Clear the ESR[ERR_FAST_INT] bus off interrupt flag (w1c). */
                    REG_WRITE32( FLEXCAN_ESR(FLEXCAN_E_OFFSET), FLEXCAN_ESR_ERRINT_FAST_U32) ;
                }
                #endif
            }
            #endif
            /*Check for interrupts generated by MB or Rxfifo*/
            #if ((CAN_E_RXINT_SUPPORTED == STD_ON) || (CAN_E_TXINT_SUPPORTED == STD_ON))
            /* Tx: process from FirstTx to (MaxMB-1) */
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                Can_IPW_ProcessTx( CAN_FCE_INDEX, (uint8)0U, (uint8)(Can_pCurrentConfig->ControlerDescriptors[CAN_FCE_INDEX].u8MaxMBCount - (uint8)1U) );
            /* Rx: process from 0 to (FirstTx-1) */
            /* @violates @ref Can_Flexcan_h_REF_1 Violates MISRA 2004 Advisory Rule 17.4, pointer arithmetic other than array indexing used */
                Can_IPW_ProcessRx( CAN_FCE_INDEX, (uint8)0U, (uint8)(Can_pCurrentConfig->ControlerDescriptors[CAN_FCE_INDEX].u8MaxMBCount - (uint8)1U) );

            #if (CAN_E_ENHANCE_FIFO_EN == STD_ON)
            FlexCAN_ProcessIRQHandlerEnhancedRxFIFO((uint8)CAN_FCE_INDEX);
            #endif
            #endif
            #if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
            if ((boolean)TRUE == CanStatic_pControlerDescriptors[CAN_FCE_INDEX].bPnWakeUpSupported)
            {
                Can_IPW_ProcessWakeupPN(CAN_FCE_INDEX);
            }
            #endif

        }
        EXIT_INTERRUPT();
}
#endif

#endif

#define CAN_STOP_SEC_CODE
/* @violates @ref Can_Irq_c_REF_1 MISRA 2004 Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_Irq_c_REF_2 MISRA 2004 Rule 19.15, Repeated include file MemMap.h  */
#include "Can_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
