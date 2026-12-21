/**
*   @file    Wdg_Wdt_Irq.c
*
*   @version 1.0.0
*   @brief   AUTOSAR Wdg - Watchdog Timer (WDT) functions
*   @details Contains functions for accessing SWT from the WDG driver perspective
*
*   @addtogroup  Wdg
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : wdt
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/
#ifdef __cplusplus
extern "C"{
#endif
/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/**
* @file           Wdg_Wdt_Irq.c
*/
#include "Wdg_Ipw_Types.h"
#include "Wdg_Irq.h"
#include "Reg_eSys_wwdt.h"
#include "StdRegMacros.h"

/*==================================================================================================
*                                       SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Wdg_Wdt_Irq.c
*/
#define WDG_WDT_IRQ_VENDOR_ID_C                     212
#define WDG_WDT_IRQ_AR_RELEASE_MAJOR_VERSION_C      4
#define WDG_WDT_IRQ_AR_RELEASE_MINOR_VERSION_C      4
#define WDG_WDT_IRQ_AR_RELEASE_REVISION_VERSION_C   0
#define WDG_WDT_IRQ_SW_MAJOR_VERSION_C              1
#define WDG_WDT_IRQ_SW_MINOR_VERSION_C              0
#define WDG_WDT_IRQ_SW_PATCH_VERSION_C              1
/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Wdg_IPW_Types header file are of the same vendor */
#if (WDG_WDT_IRQ_VENDOR_ID_C != WDG_IPW_TYPES_VENDOR_ID)
    #error "Wdg_Wdt_Irq.c and Wdg_IPW_Types.h have different vendor ids"
#endif
/* Check if current file and Wdg_IPW_Types header file are of the same Autosar version */
#if ((WDG_WDT_IRQ_AR_RELEASE_MAJOR_VERSION_C    != WDG_IPW_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_WDT_IRQ_AR_RELEASE_MINOR_VERSION_C    != WDG_IPW_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (WDG_WDT_IRQ_AR_RELEASE_REVISION_VERSION_C != WDG_IPW_TYPES_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Wdg_Wdt_Irq.c and Wdg_IPW_Types.h are different"
#endif
/* Check if current file and Wdg_IPW_Types header file are of the same Software version */
#if ((WDG_WDT_IRQ_SW_MAJOR_VERSION_C != WDG_IPW_TYPES_SW_MAJOR_VERSION) || \
     (WDG_WDT_IRQ_SW_MINOR_VERSION_C != WDG_IPW_TYPES_SW_MINOR_VERSION) || \
     (WDG_WDT_IRQ_SW_PATCH_VERSION_C != WDG_IPW_TYPES_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Wdg_Wdt_Irq.c and Wdg_IPW_Types.h are different"
#endif

/* Check if current file and Mcal header file are of the same Autosar version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if ((WDG_WDT_IRQ_AR_RELEASE_MAJOR_VERSION_C != MCAL_AR_RELEASE_MAJOR_VERSION) || \
         (WDG_WDT_IRQ_AR_RELEASE_MINOR_VERSION_C != MCAL_AR_RELEASE_MINOR_VERSION)    \
        )
        #error "AutoSar Version Numbers of Wdg_Wdt_Irq.c and Mcal.h are different"
    #endif
#endif

/* Check if current file and Wdg_Irq header file are of the same vendor */
#if (WDG_WDT_IRQ_VENDOR_ID_C != WDG_IRQ_VENDOR_ID)
    #error "Wdg_Wdt_Irq.c and Wdg_Irq.h have different vendor ids"
#endif
/* Check if current file and Wdg_Irq header file are of the same Autosar version */
#if ((WDG_WDT_IRQ_AR_RELEASE_MAJOR_VERSION_C    != WDG_IRQ_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_WDT_IRQ_AR_RELEASE_MINOR_VERSION_C    != WDG_IRQ_AR_RELEASE_MINOR_VERSION) || \
     (WDG_WDT_IRQ_AR_RELEASE_REVISION_VERSION_C != WDG_IRQ_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Wdg_Wdt_Irq.c and Wdg_Irq.h are different"
#endif
/* Check if current file and Wdg_Irq header file are of the same Software version */
#if ((WDG_WDT_IRQ_SW_MAJOR_VERSION_C != WDG_IRQ_SW_MAJOR_VERSION) || \
     (WDG_WDT_IRQ_SW_MINOR_VERSION_C != WDG_IRQ_SW_MINOR_VERSION) || \
     (WDG_WDT_IRQ_SW_PATCH_VERSION_C != WDG_IRQ_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Wdg_Wdt_Irq.c and Wdg_Irq.h are different"
#endif

/* Check if current file and WWDT register header file are of the same vendor */
#if (WDG_WDT_IRQ_VENDOR_ID_C != REG_ESYS_WWDT_VENDOR_ID)
    #error "Wdg_Wdt_Irq.c and Reg_eSys_wwdt.h have different vendor ids"
#endif

/* Check if source file and SWT register header file are of the same Autosar version */
#if ((WDG_WDT_IRQ_AR_RELEASE_MAJOR_VERSION_C    != REG_ESYS_WWDT_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_WDT_IRQ_AR_RELEASE_MINOR_VERSION_C    != REG_ESYS_WWDT_AR_RELEASE_MINOR_VERSION) || \
     (WDG_WDT_IRQ_AR_RELEASE_REVISION_VERSION_C != REG_ESYS_WWDT_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Wdg_Wdt_Irq.c and Reg_eSys_wwdt.h are different"
#endif

/* Check if source file and WWDT register header file are of the same Software version */
#if ((WDG_WDT_IRQ_SW_MAJOR_VERSION_C != REG_ESYS_WWDT_SW_MAJOR_VERSION) || \
     (WDG_WDT_IRQ_SW_MINOR_VERSION_C != REG_ESYS_WWDT_SW_MINOR_VERSION) || \
     (WDG_WDT_IRQ_SW_PATCH_VERSION_C != REG_ESYS_WWDT_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Wdg_Wdt_Irq.c and Reg_eSys_wwdt.h are different"
#endif

/* Check if current file and StdRegMacros header file are of the same Autosar version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if ((WDG_WDT_IRQ_AR_RELEASE_MAJOR_VERSION_C != STDREGMACROS_AR_RELEASE_MAJOR_VERSION) || \
         (WDG_WDT_IRQ_AR_RELEASE_MINOR_VERSION_C != STDREGMACROS_AR_RELEASE_MINOR_VERSION)    \
        )
        #error "AutoSar Version Numbers of Wdg_Wdt_Irq.c and StdRegMacros.h are different"
    #endif
#endif
/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
#ifdef WDG_ROM
#define WDG_START_SEC_CODE
#else
#define WDG_START_SEC_RAMCODE
#endif
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_Swt_Isr_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before '#include'
* @violates @ref Wdg_Swt_Isr_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"

/**
*   @brief   This function process the interrupt.
*   @details This function process the SWT interrup
*
*   @param[in]          Wdg_Instance        Harwdware SWT instance.
*
*
*/
#if ((defined WDG_WWDT4_ISR_USED) || (defined WDG_WWDT5_ISR_USED))
LOCAL_INLINE void Wdg_Wwdt_ProcessInterrupt(const Wdg_IPW_InstanceType Wdg_Instance)
{
    /* @violates @ref Wdg_Swt_Isr_c_REF_3 Violates MISRA 2004 Rule 11.1, Cast from unsigned long to pointer.*/
    /* @violates @ref Wdg_Swt_Isr_c_REF_5 Violates MISRA 2004 Rule 11.3, Cast from unsigned long to pointer.*/
    uint32 wwdt_u32IntEnableFlag = REG_READ32(WWDT_INT_EN_ADDR32(Wdg_Instance)) & WWDT_WDG_ENABLE_INTERRUPT_U32;
    /* @violates @ref Wdg_Swt_Isr_c_REF_3 Violates MISRA 2004 Rule 11.1, Cast from unsigned long to pointer.*/
    /* @violates @ref Wdg_Swt_Isr_c_REF_5 Violates MISRA 2004 Rule 11.3, Cast from unsigned long to pointer.*/
    uint32 wwdt_u32IntRawStatusFlag = REG_READ32(WWDT_INT_RAW_STAT_ADDR32(Wdg_Instance)) & WWDT_WDG_INT_RAW_STATUS_U32;

    /* Clear the interrupt flag  */
    /* @violates @ref Wdg_Swt_Isr_c_REF_3 Violates MISRA 2004 Rule 11.1, Cast from unsigned long to pointer.*/
    /* @violates @ref Wdg_Swt_Isr_c_REF_5 Violates MISRA 2004 Rule 11.3, Cast from unsigned long to pointer.*/
    REG_WRITE32(WWDT_INT_EOI_ADDR32(Wdg_Instance), WWDT_WDG_CLR_INTERRUPT_U32);

    /* Check for spurious interrupt */
    if((WWDT_WDG_ENABLE_INTERRUPT_U32 == wwdt_u32IntEnableFlag) && (WWDT_WDG_INT_RAW_STATUS_U32 == wwdt_u32IntRawStatusFlag))
    {
        Wdg_ProcessInterrupt(Wdg_Instance);
    }
}
#endif


#ifdef WDG_WWDT4_ISR_USED
/**
*   @brief   This function process the interrupt SWT0.
*   @details This function process the SWT0 interrup
*   @isr
    @implements  Wdg_SwtInterfaceNo_Isr_Activity
*   @violates @ref Wdg_Swt_Isr_c_REF_4 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
ISR(Wdg_WWDT_4_Isr)
{
    Wdg_Wwdt_ProcessInterrupt(WDG_IPW_INSTANCE0);
}
#endif /* WDG_WWDT4_ISR_USED */

#ifdef WDG_WWDT5_ISR_USED
/**
*   @brief   This function process the interrupt SWT1.
*   @details This function process the SWT1 interrup
*   @implements  Wdg_SwtInterfaceNo_Isr_Activity
*   @isr
*   @violates @ref Wdg_Swt_Isr_c_REF_4 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
ISR(Wdg_WWDT_5_Isr)
{
    Wdg_Wwdt_ProcessInterrupt(WDG_IPW_INSTANCE1);
}
#endif /* WDG_WWDT5_ISR_USED */


#ifdef WDG_ROM
#define WDG_STOP_SEC_CODE
#else
#define WDG_STOP_SEC_RAMCODE
#endif
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_Swt_Isr_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before '#include'
* @violates @ref Wdg_Swt_Isr_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"

#ifdef __cplusplus
}
#endif
