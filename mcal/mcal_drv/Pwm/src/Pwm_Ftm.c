/**
*   @file           Pwm_Ftm.c
*   @version        1.0.0
*
*   @brief          AUTOSAR Pwm - Pwm implementation using Ftm.
*   @details        Pwm implementation using Ftm.
*
*   @addtogroup     PWM_MODULE
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           :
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
extern "C" {
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Pwm_Ftm_C_REF_1
* Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements and comments
* before 'include'
* MemMap.h included after each section define in order to set the current memory section
*
* @section Pwm_Ftm_C_REF_2
* Violates MISRA 2004 Required Rule 11.1, cast from unsigned int to pointer
* This rule can not be avoided because it appears when addressing memory mapped registers or other hardware specific feature
*
* @section Pwm_Ftm_C_REF_3
* Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to prevent the
* contents of a header file being included twice
* This is not a violation since all header files are protected against multiple inclusions
*
* @section Pwm_Ftm_C_REF_4
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure
* that 31 character significance and case sensitivity are supported for external identifiers.
* This is not a violation since all the compilers used interpret the identifiers correctly.
*
* @section Pwm_Ftm_C_REF_6
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not
* rely on the significance of more than 31 characters.
* This is not a violation since all the compilers used interpret the identifiers correctly.
*
* @section Pwm_Ftm_C_REF_8
* Violates MISRA 2004 Required Rule 8.10, external ... could be made static
* The respective code could not be made static because of layers architecture design of the driver.
*
* @section Pwm_Ftm_C_REF_9
* Violates MISRA 2004 Advisory Rule 11.3, cast from unsigned int to pointer
* This rule can not be avoided because it appears when addressing memory mapped registers or other hardware specific feature
*
* @section Pwm_Ftm_C_REF_12
* Violates MISRA 2004 Required Rule 8.7, Objects shall be defined at block scope if they are only accessed from
* within a single function.
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*
* @file           Pwm_Ftm.c
*/

#include "Std_Types.h"

/*
* @violates @ref Pwm_Ftm_C_REF_3 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_Ftm.h"
#include "Pwm_Ftm_Types.h"
#include "StdRegMacros.h"
#include "Reg_eSys_Ftm.h"
#include "Reg_eSys_Common.h"

#include "Pwm_Cfg.h"
#include "McalLib.h"
#include "Diag_Cfg.h"
#if (CDD_PWM_STL == STD_ON)
#include "Pwm_Stl.h"
#include "Diag.h"
#endif
/*===============================================================================================
*                            SOURCE FILE VERSION INFORMATION
===============================================================================================*/
/**
* @{
* @file         Pwm_Ftm.c
*/
#define PWM_FTM_VENDOR_ID_C                     212
#define PWM_FTM_MODULE_ID_C                     121
#define PWM_FTM_AR_RELEASE_MAJOR_VERSION_C      4
#define PWM_FTM_AR_RELEASE_MINOR_VERSION_C      4
#define PWM_FTM_AR_RELEASE_REVISION_VERSION_C   0
#define PWM_FTM_SW_MAJOR_VERSION_C              1
#define PWM_FTM_SW_MINOR_VERSION_C              0
#define PWM_FTM_SW_PATCH_VERSION_C              7
/**@}*/

/*===============================================================================================
*                                      FILE VERSION CHECKS
===============================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    /* Check if source file and Std_Types.h are of the same Autosar version */
    #if ((PWM_FTM_AR_RELEASE_MAJOR_VERSION_C != STD_AR_RELEASE_MAJOR_VERSION) || \
         (PWM_FTM_AR_RELEASE_MINOR_VERSION_C != STD_AR_RELEASE_MINOR_VERSION))
        #error "AutoSar Version Numbers of Pwm_Ftm.c and Std_Types.h are different"
    #endif

    /* Check if source file and Reg_eSys_Ftm.h are of the same Autosar version */
    #if ((PWM_FTM_AR_RELEASE_MAJOR_VERSION_C != REG_ESYS_PWM_AR_RELEASE_MAJOR_VERSION) || \
         (PWM_FTM_AR_RELEASE_MINOR_VERSION_C != REG_ESYS_PWM_AR_RELEASE_MINOR_VERSION))
        #error "AutoSar Version Numbers of Pwm_Ftm.c and Reg_eSys_Ftm.h are different"
    #endif
    /* Check if source file and Pwm_Ftm.h header file are of the same vendor */
    #if (PWM_FTM_VENDOR_ID_C != PWM_FTM_VENDOR_ID)
        #error "Pwm_Ftm.c and Pwm_Ftm.h have different vendor ids"
    #endif
    /* Check if source file and Pwm_Ftm.h header file are of the same Autosar version */
    #if ((PWM_FTM_AR_RELEASE_MAJOR_VERSION_C != PWM_FTM_AR_RELEASE_MAJOR_VERSION) || \
        (PWM_FTM_AR_RELEASE_MINOR_VERSION_C != PWM_FTM_AR_RELEASE_MINOR_VERSION) || \
        (PWM_FTM_AR_RELEASE_REVISION_VERSION_C != PWM_FTM_AR_RELEASE_REVISION_VERSION))
        #error "AutoSar Version Numbers of Pwm_Ftm.c and Pwm_Ftm.h are different"
    #endif
    /* Check if source file and Pwm_Ftm.h header file are of the same software version */
    #if ((PWM_FTM_SW_MAJOR_VERSION_C != PWM_FTM_SW_MAJOR_VERSION) || \
        (PWM_FTM_SW_MINOR_VERSION_C != PWM_FTM_SW_MINOR_VERSION) || \
        (PWM_FTM_SW_PATCH_VERSION_C != PWM_FTM_SW_PATCH_VERSION))
        #error "Software Version Numbers of Pwm_Ftm.c and Pwm_Ftm.h are different"
    #endif
#endif



/*=================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
=================================================================================================*/

/*=================================================================================================
*                                       LOCAL MACROS
=================================================================================================*/

/*=================================================================================================
*                                      GLOBAL CONSTANTS
=================================================================================================*/
#define PWM_START_SEC_CONST_UNSPECIFIED
/* @violates @ref Can_Flexcan_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_Flexcan_c_REF_3 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h */
#include "Pwm_MemMap.h"

/**
* @brief          PWM base address array
* @details        PWM base address array
*
*/
const uint32 PWM_u32BaseAddress[] = {
#ifdef	AXERA_PWM_1_BASEADDR
		AXERA_PWM_1_BASEADDR,
#endif
#ifdef	AXERA_PWM_2_BASEADDR
		AXERA_PWM_2_BASEADDR,
#endif
};
#define PWM_STOP_SEC_CONST_UNSPECIFIED
/* @violates @ref Can_Flexcan_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_Flexcan_c_REF_3 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h */
#include "Pwm_MemMap.h"
/*=================================================================================================
*                                       LOCAL CONSTANTS
=================================================================================================*/

/*=================================================================================================
*                                       GLOBAL VARIABLES
=================================================================================================*/


#define PWM_START_SEC_VAR_NO_INIT_UNSPECIFIED

/*
* @violates @ref Pwm_Ftm_C_REF_1 Only preprocessor statements and comments before 'include'
*/
/*
* @violates @ref Pwm_Ftm_C_REF_3 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"

/**
* @brief Array of values for the period for each module
*/
static Pwm_PeriodType Pwm_Ftm_Period_ClkCnt[PWM_FTM_MODULE_CHANNELS_NO];

#define PWM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*
* @violates @ref Pwm_Ftm_C_REF_1 Only preprocessor statements and comments before 'include'
*/
/*
* @violates @ref Pwm_Ftm_C_REF_3 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"


#define PWM_START_SEC_VAR_INIT_8
/*
* @violates @ref Pwm_Ftm_C_REF_1 Only preprocessor statements and comments before 'include'
*/
/*
* @violates @ref Pwm_Ftm_C_REF_3 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"

#if ((PWM_ENABLE_PHASE_SHIFT == STD_ON)&&(PWM_INTERRUPT_SUPPORTED == STD_ON))
/**
* @brief Array stores kind of channels, phase shifted or not.
*/
static uint8 Pwm_Ftm_aIsPhaseShiftChannel[PWM_FTM_MODULE_NO] = {0U};

#endif
#if (PWM_ENABLE_LOOPBACK_CHECK == STD_ON)
int loopback_err_flag[PWM_FTM_MODULE_CHANNELS_NO] = {0}; //PRQA S 3116,3408
#endif

#define PWM_STOP_SEC_VAR_INIT_8
/*
* @violates @ref Pwm_Ftm_C_REF_1 Only preprocessor statements and comments before 'include'
*/
/*
* @violates @ref Pwm_Ftm_C_REF_3 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"

/*=================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
=================================================================================================*/
#define PWM_START_SEC_CODE
/*
* @violates @ref Pwm_Ftm_C_REF_1 Only preprocessor statements and comments before 'include'
*/
/*
* @violates @ref Pwm_Ftm_C_REF_3 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"
/* PRQA S 3415 ++ */
/*=================================================================================================
*                                       LOCAL FUNCTIONS
=================================================================================================*/
void Pwm_Ftm_DisableInterrupt(Pwm_Ftm_ChannelType u8HwChannel);
#if (CDD_PWM_STL == STD_ON)
static void PWM_STL_WRead_Check(Pwm_ChannelType u8HwChannel,uint32 set_addr, uint32 set_val,uint32 set_val_mask);
#if ((PWM_ENABLE_LOOPBACK_CHECK == STD_ON))
void PWM_Ftm_STL_Loopback_Set(Pwm_Ftm_ChannelType u8HwChannel, boolean enable);
void PWM_Ftm_STL_ERR_Inject(Pwm_Ftm_ChannelType u8HwChannel, boolean enable);
#endif
#endif
/*================================================================================================*/
/**
* @brief          CAN Clock Enable and reset of CAN controller.
*
* @param[in]      Based on configuration order list (CanControllerId).
*
*
*/
static void PWM_CLK_Enable(void)
{
#if (PWM_1_USED == STD_ON)
        REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_PCLK_SAFE_AXERA_PWM1_EB_MASK_U32  ));
        #ifdef PWM_1_CH_0_USED
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_CLK_SAFE_AXERA_PWM11_EB_MASK_U32  ));
        #endif
        #ifdef PWM_1_CH_1_USED
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_CLK_SAFE_AXERA_PWM12_EB_MASK_U32  ));
        #endif
        #ifdef PWM_1_CH_2_USED
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_CLK_SAFE_AXERA_PWM13_EB_MASK_U32  ));
        #endif
        #ifdef PWM_1_CH_3_USED
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_CLK_SAFE_AXERA_PWM14_EB_MASK_U32  ));
        #endif
        #ifdef PWM_1_CH_4_USED
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_CLK_SAFE_AXERA_PWM15_EB_MASK_U32  ));
        #endif
        #ifdef PWM_1_CH_5_USED
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_CLK_SAFE_AXERA_PWM16_EB_MASK_U32  ));
        #endif
        #ifdef PWM_1_CH_6_USED
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_CLK_SAFE_AXERA_PWM17_EB_MASK_U32  ));
        #endif
        #ifdef PWM_1_CH_7_USED
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_CLK_SAFE_AXERA_PWM18_EB_MASK_U32  ));
        #endif

        REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM1_SW_PRST_MASK_U32));
        #ifdef PWM_1_CH_0_USED
            REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM11_SW_RST_MASK_U32 ));
        #endif
        #ifdef PWM_1_CH_1_USED
            REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM12_SW_RST_MASK_U32 ));
        #endif
        #ifdef PWM_1_CH_2_USED
            REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM13_SW_RST_MASK_U32 ));
        #endif
        #ifdef PWM_1_CH_3_USED
            REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM14_SW_RST_MASK_U32 ));
        #endif
        #ifdef PWM_1_CH_4_USED
            REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM15_SW_RST_MASK_U32 ));
        #endif
        #ifdef PWM_1_CH_5_USED
            REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM16_SW_RST_MASK_U32 ));
        #endif
        #ifdef PWM_1_CH_6_USED
            REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM17_SW_RST_MASK_U32 ));
        #endif
        #ifdef PWM_1_CH_7_USED
            REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM18_SW_RST_MASK_U32 ));
        #endif
#endif

#if (PWM_2_USED == STD_ON)
        REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_PCLK_SAFE_AXERA_PWM2_EB_MASK_U32  ));
        #ifdef PWM_2_CH_0_USED
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_CLK_SAFE_AXERA_PWM21_EB_MASK_U32  ));
        #endif
        #ifdef PWM_2_CH_1_USED
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_CLK_SAFE_AXERA_PWM22_EB_MASK_U32  ));
        #endif
        #ifdef PWM_2_CH_2_USED
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_CLK_SAFE_AXERA_PWM23_EB_MASK_U32  ));
        #endif
        #ifdef PWM_2_CH_3_USED
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_CLK_SAFE_AXERA_PWM24_EB_MASK_U32  ));
        #endif
        #ifdef PWM_2_CH_4_USED
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_CLK_SAFE_AXERA_PWM25_EB_MASK_U32  ));
        #endif
        #ifdef PWM_2_CH_5_USED
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_CLK_SAFE_AXERA_PWM26_EB_MASK_U32  ));
        #endif
        #ifdef PWM_2_CH_6_USED
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_CLK_SAFE_AXERA_PWM27_EB_MASK_U32  ));
        #endif
        #ifdef PWM_2_CH_7_USED
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_CLK_SAFE_AXERA_PWM28_EB_MASK_U32  ));
        #endif

        REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM2_SW_PRST_MASK_U32));
        #ifdef PWM_2_CH_0_USED
            REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM21_SW_RST_MASK_U32 ));
        #endif
        #ifdef PWM_2_CH_1_USED
            REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM22_SW_RST_MASK_U32 ));
        #endif
        #ifdef PWM_2_CH_2_USED
            REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM23_SW_RST_MASK_U32 ));
        #endif
        #ifdef PWM_2_CH_3_USED
            REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM24_SW_RST_MASK_U32 ));
        #endif
        #ifdef PWM_2_CH_4_USED
            REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM25_SW_RST_MASK_U32 ));
        #endif
        #ifdef PWM_2_CH_5_USED
            REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM26_SW_RST_MASK_U32 ));
        #endif
        #ifdef PWM_2_CH_6_USED
            REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM27_SW_RST_MASK_U32 ));
        #endif
        #ifdef PWM_2_CH_7_USED
            REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_1_ADDR32(),(SW_RST_1_SAFE_AXERA_PWM28_SW_RST_MASK_U32 ));
        #endif
#endif
}

#if (PWM_DE_INIT_API == STD_ON)
static void PWM_CLK_Disable(void)
{
#if (PWM_1_USED == STD_ON)
        REG_BIT_CLEAR32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_PCLK_SAFE_AXERA_PWM1_EB_MASK_U32  |
                                                        CLK_G_EB_0_CLK_SAFE_AXERA_PWM11_EB_MASK_U32 |
                                                        CLK_G_EB_0_CLK_SAFE_AXERA_PWM12_EB_MASK_U32 |
                                                        CLK_G_EB_0_CLK_SAFE_AXERA_PWM13_EB_MASK_U32 |
                                                        CLK_G_EB_0_CLK_SAFE_AXERA_PWM14_EB_MASK_U32 |
                                                        CLK_G_EB_0_CLK_SAFE_AXERA_PWM15_EB_MASK_U32 |
                                                        CLK_G_EB_0_CLK_SAFE_AXERA_PWM16_EB_MASK_U32 |
                                                        CLK_G_EB_0_CLK_SAFE_AXERA_PWM17_EB_MASK_U32 |
                                                        CLK_G_EB_0_CLK_SAFE_AXERA_PWM18_EB_MASK_U32 ));

        REG_BIT_SET32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM1_SW_PRST_MASK_U32 |
                                                        SW_RST_0_SAFE_AXERA_PWM11_SW_RST_MASK_U32 |
                                                        SW_RST_0_SAFE_AXERA_PWM12_SW_RST_MASK_U32 |
                                                        SW_RST_0_SAFE_AXERA_PWM13_SW_RST_MASK_U32 |
                                                        SW_RST_0_SAFE_AXERA_PWM14_SW_RST_MASK_U32 |
                                                        SW_RST_0_SAFE_AXERA_PWM15_SW_RST_MASK_U32 |
                                                        SW_RST_0_SAFE_AXERA_PWM16_SW_RST_MASK_U32 |
                                                        SW_RST_0_SAFE_AXERA_PWM17_SW_RST_MASK_U32 |
                                                        SW_RST_0_SAFE_AXERA_PWM18_SW_RST_MASK_U32));
#endif

#if (PWM_2_USED == STD_ON)
        REG_BIT_CLEAR32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),(CLK_G_EB_0_PCLK_SAFE_AXERA_PWM2_EB_MASK_U32 |
                                                        CLK_G_EB_0_CLK_SAFE_AXERA_PWM21_EB_MASK_U32 |
                                                        CLK_G_EB_0_CLK_SAFE_AXERA_PWM22_EB_MASK_U32 |
                                                        CLK_G_EB_0_CLK_SAFE_AXERA_PWM23_EB_MASK_U32 |
                                                        CLK_G_EB_0_CLK_SAFE_AXERA_PWM24_EB_MASK_U32 |
                                                        CLK_G_EB_0_CLK_SAFE_AXERA_PWM25_EB_MASK_U32 |
                                                        CLK_G_EB_0_CLK_SAFE_AXERA_PWM26_EB_MASK_U32 |
                                                        CLK_G_EB_0_CLK_SAFE_AXERA_PWM27_EB_MASK_U32 |
                                                        CLK_G_EB_0_CLK_SAFE_AXERA_PWM28_EB_MASK_U32));

        REG_BIT_SET32(WRAP_CK_RST_SW_RST_0_ADDR32(),(SW_RST_0_SAFE_AXERA_PWM2_SW_PRST_MASK_U32 |
                                                        SW_RST_0_SAFE_AXERA_PWM21_SW_RST_MASK_U32 |
                                                        SW_RST_0_SAFE_AXERA_PWM22_SW_RST_MASK_U32 |
                                                        SW_RST_0_SAFE_AXERA_PWM23_SW_RST_MASK_U32 |
                                                        SW_RST_0_SAFE_AXERA_PWM24_SW_RST_MASK_U32 |
                                                        SW_RST_0_SAFE_AXERA_PWM25_SW_RST_MASK_U32 |
                                                        SW_RST_0_SAFE_AXERA_PWM26_SW_RST_MASK_U32 |
                                                        SW_RST_0_SAFE_AXERA_PWM27_SW_RST_MASK_U32));

        REG_BIT_SET32(WRAP_CK_RST_SW_RST_1_ADDR32(), SW_RST_1_SAFE_AXERA_PWM28_SW_RST_MASK_U32);
#endif
}
#endif

static Pwm_Ftm_ChannelType timerId2ChannelId (Pwm_Ftm_ModuleType moduleId,uint8 timerId)
{
    Pwm_Ftm_ChannelType ChannelId;
    ChannelId = (Pwm_Ftm_ChannelType)(((uint8)moduleId << 3) + timerId);
    return ChannelId;
}

static void ChannelId2timerId (Pwm_Ftm_ChannelType ChannelId,Pwm_Ftm_ModuleType* pmoduleId,uint8* ptimerId)
{
    if(ChannelId > 7U)
    {
        *pmoduleId = PWM_2;
        *ptimerId = ChannelId - 8U;
    }
    else
    {
        *pmoduleId = PWM_1;
        *ptimerId = ChannelId;
    }
}
/**
 * @brief Calculate the PWM duty cycle and load counts based on the given channel ID and duty cycle.
 *
 * This function calculates the load counts for the timer registers based on the specified duty cycle
 * and the period of the given PWM channel. The calculated values are stored in the provided
 * PWMLoadCountType structure.
 *
 * @param[in] ChannelId The ID of the PWM channel for which the duty cycle is being calculated.
 * @param[in] dutyCycle The desired duty cycle value, where 0 represents 0% and PWM_FTM_DUTY_100 represents 100%.
 * @param[out] pPwmLoadSet Pointer to a PWMLoadCountType structure where the calculated load counts will be stored.
 */
static void CalculatePWMDutyCycle(Pwm_Ftm_ChannelType ChannelId,uint16 dutyCycle,PWMLoadCountType* pPwmLoadSet)
{
    Pwm_PeriodType PeriodTemp;
    uint32 TimerNLoadCountTemp, TimerNLoadCount2Temp;

    PeriodTemp = Pwm_Ftm_Period_ClkCnt[ChannelId];

    // Calculate the HIGH period (TimerNLoadCount2) based on the duty cycle and the period
    TimerNLoadCount2Temp = (uint32)(((float)dutyCycle * (float)PeriodTemp) / (float)PWM_FTM_DUTY_100);

    // Calculate the LOW period (TimerNLoadCount) by subtracting the HIGH period from the total period
    TimerNLoadCountTemp = PeriodTemp - TimerNLoadCount2Temp;
    #ifdef PWM_DEBUG
    printf("DEBUG Channel ID :%d PeriodCLKcntTemp:%x HIGH TimerNLoadCount2 :%x LOW TimerNLoadCount:%x\r\n",ChannelId,PeriodTemp,TimerNLoadCount2Temp,TimerNLoadCountTemp);
    #endif
    // Store the calculated load counts in the provided PWMLoadCountType structure
    pPwmLoadSet->TimerNLoadCount = TimerNLoadCountTemp;
    pPwmLoadSet->TimerNLoadCount2  = TimerNLoadCount2Temp;
}

/*===============================================================================================*/
/**
* @details  This function can be called from Pwm_Ftm_SetDutyCycle or Pwm_Ftm_SetPeriod and Duty or Init function.
*
* @param[in]    nFtmModule                Ftm module Id
* @param[in]    u16Duty                   Duty cycle value
* @param[in]    u16PhaseShiftValue        Phase shift value in ticks
*/
#if ((PWM_SET_DUTY_CYCLE_API == STD_ON))
static PWM_Err_StatusType Pwm_FtmInternal_SetDutyRegs
/* @violates @ref Pwm_Ftm_C_REF_6 Identifier exceeds 31 chars. */
(
    Pwm_Ftm_ModuleType      nModuleId,
    uint8                   nTimerId,
    uint16                  u16Duty
)
{
    PWM_Err_StatusType ret =PWM_E_OK;
    PWMLoadCountType PWMLoadSetVal;
    Pwm_Ftm_ChannelType ChannelId = timerId2ChannelId(nModuleId,nTimerId);

    /*step 1: disable enable bit*/
    REG_RMW32(TIMERN_CTRL_REG_ADDR32(nModuleId,nTimerId),TIMER_N_CTL_TIMER_ENABLE_RW_MASK,0U);

    /*step 2: TimerN load count / TimerN load count2*/
    if(((uint16)0U) == u16Duty)
    {
        REG_WRITE32(TIMERN_LOAD_CNT2_ADDR32(nModuleId,nTimerId),0);// PRQA S 2985
        #if (CDD_PWM_STL == STD_ON)
        /*init pwm_stl_reg_cycle_read value_set*/
        for (uint8 i = 0; i< pwm_stl_reg_cycle_read_size; i++)
        {
            if(ChannelId == pwm_stl_reg_cycle_read[i].timer_channel)
            {
                for (uint8 j = 0; j < pwm_stl_reg_cycle_read[i].reg_info_num; j++)
                {
                    if(pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].reg_offset == TIMER_N_LOAD_CNT2_REG_OFFSET_U32)
                    {
                        pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].value_set = 0U;
                    }
                }
            }
        }
        #endif
    }
    else if((uint16)PWM_FTM_DUTY_100 == u16Duty)
    {
        REG_WRITE32(TIMERN_LOAD_CNT_ADDR32(nModuleId,nTimerId),0);// PRQA S 2985
        #if (CDD_PWM_STL == STD_ON)
        /*init pwm_stl_reg_cycle_read value_set*/
        for (uint8 i = 0; i< pwm_stl_reg_cycle_read_size; i++)
        {
            if(ChannelId == pwm_stl_reg_cycle_read[i].timer_channel)
            {
                for (uint8 j = 0; j < pwm_stl_reg_cycle_read[i].reg_info_num; j++)
                {
                    if(pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].reg_offset == TIMER_N_LOAD_CNT_REG_OFFSET_U32)
                    {
                        pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].value_set = 0U;
                    }
                }
            }
        }
        #endif
    }
    else
    {
        CalculatePWMDutyCycle(ChannelId,u16Duty,&PWMLoadSetVal);
        REG_WRITE32(TIMERN_LOAD_CNT2_ADDR32(nModuleId,nTimerId),PWMLoadSetVal.TimerNLoadCount2);
        REG_WRITE32(TIMERN_LOAD_CNT_ADDR32(nModuleId,nTimerId),PWMLoadSetVal.TimerNLoadCount);// PRQA S 2985
        if (REG_READ32(TIMERN_LOAD_CNT_ADDR32(nModuleId,nTimerId)) != PWMLoadSetVal.TimerNLoadCount)// PRQA S 2985
        {
            ret = PWM_E_NOK;
        }
        #if (CDD_PWM_STL == STD_ON)
        /*init pwm_stl_reg_cycle_read value_set*/
        for (uint8 i = 0; i< pwm_stl_reg_cycle_read_size; i++)
        {
            if(ChannelId == pwm_stl_reg_cycle_read[i].timer_channel)
            {
                for (uint8 j = 0; j < pwm_stl_reg_cycle_read[i].reg_info_num; j++)
                {
                    if(pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].reg_offset == TIMER_N_LOAD_CNT_REG_OFFSET_U32)
                    {
                        pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].value_set = PWMLoadSetVal.TimerNLoadCount;
                    }
                    if(pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].reg_offset == TIMER_N_LOAD_CNT2_REG_OFFSET_U32)
                    {
                        pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].value_set = PWMLoadSetVal.TimerNLoadCount2;
                    }
                }
            }
        }
        #endif
    }
    #if (CDD_PWM_STL == STD_OFF)
    REG_RMW32(TIMERN_CTRL_REG_ADDR32(nModuleId,nTimerId),TIMER_N_CTL_TIMER_0N100PWM_EN_RW_MASK,1U << TIMER_N_CTL_TIMER_0N100PWM_EN_SHIFT); //0% 100% mode enable
    if ((REG_READ32(TIMERN_CTRL_REG_ADDR32(nModuleId,nTimerId)) & TIMER_N_CTL_TIMER_0N100PWM_EN_RW_MASK) != (1U << TIMER_N_CTL_TIMER_0N100PWM_EN_SHIFT)) {
        ret = PWM_E_NOK;
    }
    #else
    PWM_STL_WRead_Check(ChannelId,TIMERN_CTRL_REG_ADDR32(nModuleId,nTimerId),TIMER_N_CTL_TIMER_0N100PWM_EN_RW_MASK,1U << TIMER_N_CTL_TIMER_0N100PWM_EN_SHIFT);
    #endif
    REG_RMW32(TIMERN_CTRL_REG_ADDR32(nModuleId,nTimerId),TIMER_N_CTL_TIMER_PWM_EN_RW_MASK,1U << TIMER_N_CTL_TIMER_PWM_EN_SHIFT);//PWM enable
    if ((REG_READ32(TIMERN_CTRL_REG_ADDR32(nModuleId,nTimerId)) & TIMER_N_CTL_TIMER_PWM_EN_RW_MASK) != (1U << TIMER_N_CTL_TIMER_PWM_EN_SHIFT)) {
        ret = PWM_E_NOK;
    }

    REG_RMW32(TIMERN_CTRL_REG_ADDR32(nModuleId,nTimerId),TIMER_N_CTL_TIMER_MODE_RW_MASK,1U << TIMER_N_CTL_TIMER_MODE_SHIFT); //user mode
    if ((REG_READ32(TIMERN_CTRL_REG_ADDR32(nModuleId,nTimerId)) & TIMER_N_CTL_TIMER_MODE_RW_MASK) != (1U << TIMER_N_CTL_TIMER_MODE_SHIFT)) {
        ret = PWM_E_NOK;
    }

    /*step 3: enable bit*/
    REG_RMW32(TIMERN_CTRL_REG_ADDR32(nModuleId,nTimerId),TIMER_N_CTL_TIMER_ENABLE_RW_MASK,1U);// timer enable
    if ((REG_READ32(TIMERN_CTRL_REG_ADDR32(nModuleId,nTimerId)) & TIMER_N_CTL_TIMER_ENABLE_RW_MASK) != (1U)) {
        ret = PWM_E_NOK;
    }

    return ret;
}
#endif
/*=================================================================================================
*                                       GLOBAL FUNCTIONS
=================================================================================================*/

/**
* @brief            This function initializes all internals variables of the driver.
* @details          This function will initialize with default values all Ftm submodule registers.
*                   Will loop through all Ftm channels in the configuration structure and will
*                   setup required submodules for each channel
*
* @param[in]        pFtmIpConfig     Pointer to Ftm channels configuration structure
*
* @return           void
*
*/
void  Pwm_Ftm_Init(const Pwm_Ftm_ConfigType* pFtmIpConfig)
{
    PWM_CLK_Enable();
    /* Id of Ftm Module this channel belongs to */
    Pwm_Ftm_ModuleType  u8HwModuleId;
    Pwm_Ftm_ChannelType u8HwaChannelId;

    /* Total number of used modules */
    uint8  u8NumModules;
    /* Total number of used channels */
    uint8  u8NumChannels;

    /* Default duty value */
    uint16  u16Duty;
    uint32  u32Peroid_ClkCnt;
    /* Pointer to Ftm Module configuration */
    const Pwm_Ftm_ModuleConfigType* pFtmModuleConfig = NULL_PTR;

    /* Pointer to Ftm channel configuration */
    const Pwm_Ftm_ChannelConfigType* pFtmChannelConfig = NULL_PTR;

    u8NumModules = pFtmIpConfig->nNumModules;
    u8NumChannels = pFtmIpConfig->nNumChannels;

    /* Initialize registry for all used modules */
    for (uint8 i = 0;  i < u8NumModules; i++)
    {
        /* Get pointer to configuration data of the Ftm module */
        pFtmModuleConfig = &(pFtmIpConfig->pModulesConfig[i]);

        /* Get FTM Hw module Index */
        u8HwModuleId = pFtmModuleConfig->u8FtmHwModuleId;

        #if (PWM_ENABLE_PHASE_SHIFT == STD_OFF)
        REG_WRITE32(TIMERS_SYNC_SEL_ADDR32(u8HwModuleId),(uint32)0);
        #elif
        #endif

    }

    for (uint8 j = 0; j < u8NumChannels; j++)
    {
        pFtmChannelConfig = &(pFtmIpConfig->pChannelsConfig[j]);
        u8HwaChannelId = pFtmChannelConfig->nHwChanellId;
        #if (PWM_1_USED == STD_ON)
        if(u8HwaChannelId < 8U)
        {
            u32Peroid_ClkCnt = (uint32)((pFtmChannelConfig->DefaultPeriod * (PWM1_CLK_SEL_HZ/ 1000000U)));//DefaultPeriod * 1000
            Pwm_Ftm_Period_ClkCnt[u8HwaChannelId]= u32Peroid_ClkCnt;
        }
        #endif
        #if (PWM_2_USED == STD_ON)
        if(u8HwaChannelId >= 8U)
        {
            u32Peroid_ClkCnt = (uint32)((pFtmChannelConfig->DefaultPeriod * (PWM2_CLK_SEL_HZ / 1000000U))); //DefaultPeriod * 1000
            Pwm_Ftm_Period_ClkCnt[u8HwaChannelId]=u32Peroid_ClkCnt;
        }
        #endif
        u16Duty = pFtmChannelConfig->u16PwmDefaultDutyCycle;
        #if (CDD_PWM_STL == STD_ON)
        #if ((PWM_ENABLE_LOOPBACK_CHECK == STD_ON))
        if(pFtmChannelConfig->LoopbackCheckEnable == (boolean)TRUE)
        {
            PWM_Ftm_STL_Loopback_Set(u8HwaChannelId,TRUE);
            Pwm_STL_Loopback_Check(u8HwaChannelId,&loopback_err_flag[u8HwaChannelId]);
        }
        #endif
        #endif
        #if ((PWM_FTM_MODULE_SINGLE_INTERRUPT == STD_ON))
        if(pFtmChannelConfig->isIntEnable == (boolean)FALSE)
        {
            Pwm_Ftm_DisableInterrupt(u8HwaChannelId);
        }
        else
        {
            Pwm_Ftm_EnableInterrupt(u8HwaChannelId);
        }
        #endif
        if(pFtmChannelConfig->InitOutSync == (boolean)TRUE)
        {
            (void)Pwm_Ftm_SetDutyCycle(u8HwaChannelId,u16Duty);
        }
    }

}

/*===============================================================================================*/
#if (PWM_DE_INIT_API == STD_ON)
/**
* @brief            This function deinitializes the driver.
* @details          This function will set to idle state all Ftm channels. Will stop all
*                   Ftm submodules.
*                   Disables all Ftm interrupts and CTU triggering.
*
* @param[in]        pFtmIpConfig  Pointer to Ftm channels configuration structure
*
* @return           void
*
*
*/
void Pwm_Ftm_DeInit
(
   const Pwm_Ftm_ConfigType* pFtmIpConfig
)
{
        /* Id of Ftm Module this channel belongs to */
    Pwm_Ftm_ModuleType  u8HwModuleId;
    Pwm_Ftm_ChannelType u8HwaChannelId;
    /* Total number of used channels */
    uint8  u8NumChannels;

    /* Id of  this channel belongs to */
    uint8  u8HwTimerId;

    /* Pointer to Ftm channel configuration */
    const Pwm_Ftm_ChannelConfigType* pFtmChannelConfig = NULL_PTR;

    u8NumChannels = pFtmIpConfig->nNumChannels;

    for (uint8 j = 0; j < u8NumChannels; j++)
    {
        pFtmChannelConfig = &(pFtmIpConfig->pChannelsConfig[j]);
        u8HwaChannelId = pFtmChannelConfig->nHwChanellId;
        ChannelId2timerId(u8HwaChannelId,&u8HwModuleId,&u8HwTimerId);
        REG_BIT_CLEAR32(TIMERN_CTRL_REG_ADDR32(u8HwModuleId,u8HwTimerId),TIMER_N_CTL_TIMER_MASK);// PRQA S 2985
        REG_BIT_CLEAR32(TIMERN_LOAD_CNT_ADDR32(u8HwModuleId,u8HwTimerId),TIMER_N_LOAD_CNT_MASK_U32);// PRQA S 2985
        REG_BIT_CLEAR32(TIMERN_LOAD_CNT2_ADDR32(u8HwModuleId,u8HwTimerId),TIMER_N_LOAD_CNT_MASK_U32);
    }
    PWM_CLK_Disable();
}
#endif /* PWM_DE_INIT_API */
/*===============================================================================================*/
#if ((PWM_SET_DUTY_CYCLE_API == STD_ON))

/**
* @brief            This function sets the dutycycle and period for the specified Pwm channel.
* @details          If the period is set to zero the setting of the u16Duty-cycle is not relevant.
*                   In this case the output shall be zero (zero percent u16Duty-cycle).
*
* @param[in]        u8IdxChannelConfig   Ftm channel id
* @param[in]        nPeriod              Pwm signal period value
* @param[in]        u16DutyCycle         Pwm dutycycle value 0x0000 for 0% ... 0x8000 for 100%
*
* @return           void
*
*/
PWM_Err_StatusType Pwm_Ftm_SetDutyCycle
(
    Pwm_Ftm_ChannelType             u8ChannelId,
    uint16                      u16DutyCycle
)
{
    uint8 timerId;
    PWM_Err_StatusType ret =PWM_E_OK;
    Pwm_Ftm_ModuleType moduleID;
    ChannelId2timerId(u8ChannelId,&moduleID,&timerId);
    ret = Pwm_FtmInternal_SetDutyRegs(moduleID,timerId,u16DutyCycle);
    return ret;
}
#endif

/*===============================================================================================*/
#if ((PWM_SET_PERIOD_AND_DUTY_API == STD_ON))

/**
* @brief            This function sets the dutycycle and period for the specified Pwm channel.
* @details          If the period is set to zero the setting of the u16Duty-cycle is not relevant.
*                   In this case the output shall be zero (zero percent u16Duty-cycle).
*
* @param[in]        u8IdxChannelConfig   Ftm channel id
* @param[in]        nPeriod              Pwm signal period value
* @param[in]        u16DutyCycle         Pwm dutycycle value 0x0000 for 0% ... 0x8000 for 100%
*
* @return           void
*
*/
PWM_Err_StatusType Pwm_Ftm_SetPeriodAndDuty
(
    Pwm_Ftm_ChannelType         u8ChannelId,
    Pwm_PeriodType              SetPeriod,
    uint16                      SetDutyCycle
)
{
    PWM_Err_StatusType ret =PWM_E_OK;
    uint32 u32Peroid_ClkCnt;
    #if (PWM_1_USED == STD_ON)
    if(u8ChannelId < 8U)
    {
        u32Peroid_ClkCnt = (uint32)((SetPeriod * (PWM1_CLK_SEL_HZ / 1000U)));
        Pwm_Ftm_Period_ClkCnt[u8ChannelId]= u32Peroid_ClkCnt;
    }
    #endif
    #if (PWM_2_USED == STD_ON)
    if(u8ChannelId >= 8U)
    {
        u32Peroid_ClkCnt = (uint32)((SetPeriod * (PWM2_CLK_SEL_HZ / 1000U)));
        Pwm_Ftm_Period_ClkCnt[u8ChannelId]=u32Peroid_ClkCnt;
    }
    #endif
    ret = Pwm_Ftm_SetDutyCycle(u8ChannelId,SetDutyCycle);
    return ret;
}
#endif /* (PWM_SET_PERIOD_AND_DUTY_API == STD_ON) || (PWM_SET_PERIOD_AND_DUTY_NO_UPDATE_API == STD_ON) */


/*===============================================================================================*/
#if (PWM_INTERRUPT_SUPPORTED == STD_ON)
/**
* @brief            This function disables the user notifications
* @details          This function disables the user notifications
*
* @param[in]        u8IdxChannelConfig   Ftm Channel Id in the configuration
* @param[in]        pFtmIpConfig         Pointer to Ftm channels configuration structure
*
* @return           void
*
*/

void Pwm_Ftm_EnableInterrupt
(
    Pwm_Ftm_ChannelType u8HwChannel
)
{
    /* Index value of the current Hw channel*/
    uint8 timerId;
    Pwm_Ftm_ModuleType moduleID;
    ChannelId2timerId(u8HwChannel,&moduleID,&timerId);

    REG_READ32(TIMERS_EOI_REG_ADDR32(moduleID));
    REG_RMW32(TIMERN_CTRL_REG_ADDR32(moduleID,timerId),TIMER_N_CTL_TIMER_ENABLE_RW_MASK,0U);
    /* Get pointer to configuration of Ftm channel */
    REG_BIT_CLEAR32(TIMERN_CTRL_REG_ADDR32(moduleID,timerId),TIMER_N_CTL_TIMER_INTERRUPT_RW_MASK);
    REG_RMW32(TIMERN_CTRL_REG_ADDR32(moduleID,timerId),TIMER_N_CTL_TIMER_ENABLE_RW_MASK,1U);
}
#endif /* (PWM_INTERRUPT_SUPPORTED == STD_ON) */
/*===============================================================================================*/
/**
* @brief            This function disables the user notifications
* @details          This function disables the user notifications
* @param[in]        pFtmChanConfig  Ftm Channel Id in the configuration
* @param[in]        ModuleId        Pointer to Ftm channels configuration structure
* @return           void
*
*
*/
void Pwm_Ftm_DisableInterrupt
(
    Pwm_Ftm_ChannelType u8HwChannel
)
{
        /* Index value of the current Hw channel*/
    uint8 timerId;
    Pwm_Ftm_ModuleType moduleID;
    ChannelId2timerId(u8HwChannel,&moduleID,&timerId);

    REG_READ32(TIMERS_EOI_REG_ADDR32(moduleID));
    /* Get pointer to configuration of Ftm channel */
    REG_RMW32(TIMERN_CTRL_REG_ADDR32(moduleID,timerId),TIMER_N_CTL_TIMER_ENABLE_RW_MASK,0U);
    REG_BIT_SET32(TIMERN_CTRL_REG_ADDR32(moduleID,timerId),TIMER_N_CTL_TIMER_INTERRUPT_RW_MASK);
    REG_RMW32(TIMERN_CTRL_REG_ADDR32(moduleID,timerId),TIMER_N_CTL_TIMER_ENABLE_RW_MASK,1U);
}



/*===============================================================================================*/
#if (PWM_INTERRUPT_SUPPORTED == STD_ON)
/**
* @brief            This function is a interrupt service routine used to proccess compare events for each Ftm module
* @details          This function will call notification functions configured. If a null pointer
*                   was configured, an error will be reported.
*
* @param[in]        u8FtmChannel - Ftm Channel
*
* @return           void
*
* @implements       Pwm_Ftm_ProcessCommonInterrupt_Activity
*/
/*@violates @ref Pwm_Ftm_C_REF_8 cast from unsigned int to pointer */
#if (PWM_FTM_MODULE_SINGLE_INTERRUPT == STD_OFF)
void Pwm_Ftm_ProcessCombineInterrupt
(
    Pwm_Ftm_ConfigType* pFtmIpConfig
)
{
    uint32 Timers_Int_Sta;
    for (uint8 i=0; i< pFtmIpConfig->nNumModules;i++)
    {
        Pwm_Ftm_ModuleType moduleId = pFtmIpConfig->pModulesConfig[i].u8FtmHwModuleId;
        Timers_Int_Sta = REG_READ32(TIMERS_INT_STA_ADDR32(moduleId));
        if(Timers_Int_Sta == 0)
        {
            return;
        }
        else
        {
            if(NULL_PTR != pFtmIpConfig->pModulesConfig[i].pCombineIntNotifyFunc)
            {
                pFtmIpConfig->pModulesConfig[i].pCombineIntNotifyFunc();
            }
        }
        REG_READ32(TIMERS_EOI_REG_ADDR32(moduleId));
    }
}
#endif

#if (PWM_FTM_MODULE_SINGLE_INTERRUPT == STD_ON)
void Pwm_Ftm_ProcessSingleInterrupt
(
    Pwm_Ftm_ConfigType* pFtmIpConfig
)
{
    uint32 Timers_Int_Sta;
    uint32 TimeN_Int_Sta;
    uint8 nTimerId;

    for (uint8 i=0; i< pFtmIpConfig->nNumModules;i++)
    {
        Pwm_Ftm_ModuleType moduleId = pFtmIpConfig->pModulesConfig[i].u8FtmHwModuleId;
        Timers_Int_Sta = REG_READ32(TIMERS_INT_STA_ADDR32(moduleId));
        if(Timers_Int_Sta == 0U)
        {
            return;
        }
        else
        {
            for (uint8 j=0; j<pFtmIpConfig->nNumChannels;j++)
            {
                Pwm_Ftm_ChannelType ChannelId = pFtmIpConfig->pChannelsConfig[j].nHwChanellId;
                ChannelId2timerId(ChannelId,&moduleId,&nTimerId);
                TimeN_Int_Sta = REG_READ32(TIMERN_INT_STA_ADDR32(moduleId,nTimerId));
                if ((NULL_PTR != pFtmIpConfig->pChannelsConfig[j].SingleIntNotifyFunc) && ((TimeN_Int_Sta & 0x01U) != 0U)) {
                    pFtmIpConfig->pChannelsConfig[j].SingleIntNotifyFunc();
                }
                REG_READ32(TIMERN_EOI_ADDR32(moduleId,nTimerId)); // clear interrupt
            }
        }
    }
}
#endif
#endif
#if (CDD_PWM_STL == STD_ON)

#define PWM_STL_READ_CHKERR_TRY_TIMES       ((uint8)3U)

static void Pwm1_STL_WRead_Check (uint32 set_addr, uint32 set_val,uint32 set_val_mask)
{
    uint32 rback_val = 0;
    uint8 err_times = 0;

    DIAG_ERROR(pwm1_write_rback_odds, DIAG_MID_PWM1, DIAG_EID_PWM1_WRITE_RBACK_CHECK_ODDS_ERROR, 0);
    DIAG_ERROR(pwm1_write_rback_err, DIAG_MID_PWM1, DIAG_EID_PWM1_WRITE_RBACK_CHECK_ERROR, 0);

    while(err_times < PWM_STL_READ_CHKERR_TRY_TIMES)
    {
        REG_RMW32(set_addr,set_val_mask,set_val);
        rback_val = REG_BIT_GET32(set_addr,set_val_mask);
        if (rback_val == set_val)
        {
            break;
        }
        err_times ++;
    }

    if((err_times == PWM_STL_READ_CHKERR_TRY_TIMES) || (Diag_ShouldInjection(&pwm1_write_rback_err) == (boolean)TRUE))
    {
        (void)Diag_SendError(&pwm1_write_rback_err);
    }
    else if((err_times > 0U ) || (Diag_ShouldInjection(&pwm1_write_rback_odds) == (boolean)TRUE))
    {
        (void)Diag_SendError(&pwm1_write_rback_odds);
    }
    else
    {
        //do nothing
    }
}

static void Pwm2_STL_WRead_Check (uint32 set_addr, uint32 set_val,uint32 set_val_mask)
{
    uint32 rback_val = 0;
    uint8 err_times = 0;

    DIAG_ERROR(pwm2_write_rback_odds, DIAG_MID_PWM2, DIAG_EID_PWM2_WRITE_RBACK_CHECK_ODDS_ERROR, 0);
    DIAG_ERROR(pwm2_write_rback_err, DIAG_MID_PWM2, DIAG_EID_PWM2_WRITE_RBACK_CHECK_ERROR, 0);

    while(err_times < PWM_STL_READ_CHKERR_TRY_TIMES)
    {
        REG_RMW32(set_addr,set_val_mask,set_val);
        rback_val = REG_BIT_GET32(set_addr,set_val_mask);
        if (rback_val == set_val)
        {
            break;
        }
        err_times ++;
    }

    if((err_times == PWM_STL_READ_CHKERR_TRY_TIMES) || (Diag_ShouldInjection(&pwm2_write_rback_err) == (boolean)TRUE))
    {
        (void)Diag_SendError(&pwm2_write_rback_err);
    }
    else if((err_times > 0U) || (Diag_ShouldInjection(&pwm2_write_rback_odds) == (boolean)TRUE))
    {
        (void)Diag_SendError(&pwm2_write_rback_odds);
    }
    else
    {
        //do nothing
    }
}

static void PWM_STL_WRead_Check(Pwm_ChannelType u8HwChannel,uint32 set_addr, uint32 set_val,uint32 set_val_mask)
{
    if (u8HwChannel < 8U)
    {
        Pwm1_STL_WRead_Check(set_addr,set_val,set_val_mask);
    }
    else
    {
        Pwm2_STL_WRead_Check(set_addr,set_val,set_val_mask);
    }
}

#if ((PWM_ENABLE_LOOPBACK_CHECK == STD_ON))
void PWM_Ftm_STL_Loopback_Set(Pwm_Ftm_ChannelType u8HwChannel, boolean enable)
{
    /* Index value of the current Hw channel*/
    uint8 timerId;
    Pwm_Ftm_ModuleType moduleID;
    ChannelId2timerId(u8HwChannel,&moduleID,&timerId);

    if (enable == (boolean)TRUE)
    {
        REG_BIT_SET32(TIMERN_LOOPBACK_RF_ADDR32(moduleID,timerId),TIMER_LOOPBACK_CHECK_ENBALE_MASK);
	}
    else
    {
        REG_BIT_CLEAR32(TIMERN_LOOPBACK_RF_ADDR32(moduleID,timerId),TIMER_LOOPBACK_CHECK_ENBALE_MASK);
	}
}

void PWM_Ftm_STL_ERR_Inject(Pwm_Ftm_ChannelType u8HwChannel, boolean enable)
{
    /* Index value of the current Hw channel*/
    uint8 timerId;
    Pwm_Ftm_ModuleType moduleID;
    ChannelId2timerId(u8HwChannel,&moduleID,&timerId);

    if (enable == (boolean)TRUE)
    {
        REG_BIT_SET32(TIMERN_LOOPBACK_RF_ADDR32(moduleID,timerId),TIMER_LOOPBACK_ERROR_INJECT_MASK);
	}
    else
    {
        REG_BIT_CLEAR32(TIMERN_LOOPBACK_RF_ADDR32(moduleID,timerId),TIMER_LOOPBACK_ERROR_INJECT_MASK);
	}
}

#endif
#endif

/*===============================================================================================*/
#if ((PWM_ENABLE_PHASE_SHIFT == STD_ON))
/**
* @brief        This function set phase shift value and also force duty cycle to 50%
*
* @details      In order to have Phase-Shifted Full-Bridge controller, Pwm_SetPhaseShift is introduced.
*               This function bases on FTM Combine mode with Cn and C(n+1) combine to generate leading
*               edge and trailing edge. Pwm_SetPhaseShift allows to set both phase shift value and period,
*               the duty value is fixed to 50%.
*
* @param[in]    u8IdxChannelConfig -    Ftm Channel Id in the configuration
* @param[in]    u16Period               Pwm signal period value
* @param[in]    u16PhaseShift           Phase shift value
* @param[in]    pFtmIpConfig            Pointer to Ftm channels configuration structure
* @param[in]    bLoad                   Buffer value be loaded or not, TRUE -> load.
*
* @return       void
*/
void Pwm_Ftm_SetPhaseShift
(
    uint8                       u8IdxChannelConfig,
    uint16                      u16Period,
    uint16                      u16PhaseShift,
    const Pwm_Ftm_ConfigType*  pFtmIpConfig
)
{

}
#endif /* PWM_ENABLE_PHASE_SHIFT  */

#if ((PWM_SET_OUTPUT_TO_IDLE_API == STD_ON))

void Pwm_Ftm_SetOutputIdle
(
    Pwm_Ftm_ChannelType u8HwChannel
)
{
    /* Index value of the current Hw channel*/
    uint8 timerId;
    Pwm_Ftm_ModuleType moduleID;
    ChannelId2timerId(u8HwChannel,&moduleID,&timerId);

    REG_BIT_CLEAR32(TIMERN_CTRL_REG_ADDR32(moduleID,timerId),TIMER_N_CTL_TIMER_ENABLE_RW_MASK);// timer disable
}
#endif /* PWM_SET_OUTPUT_TO_IDLE_API  */

#if ((PWM_GET_OUTPUT_STATE_API == STD_ON))

void Pwm_Ftm_getOutState
(
    Pwm_Ftm_ChannelType u8HwChannel
)
{
    (void)u8HwChannel;
}
#endif /* PWM_GET_OUTPUT_STATE_API  */
/* PRQA S 3415 -- */
#define PWM_STOP_SEC_CODE
/*
* @violates @ref Pwm_Ftm_C_REF_1 Only preprocessor statements and comments before 'include'
*/
/*
* @violates @ref Pwm_Ftm_C_REF_3 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"


#ifdef __cplusplus
}
#endif

/** @} */
