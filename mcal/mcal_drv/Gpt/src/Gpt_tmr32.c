/**
*   @file    Gpt_tmr32.c
*   @implements    Gpt_tmr32.c_Artifact
*   @version 1.0.2
*
*   @brief   AUTOSAR Gpt - tmr32 driver source file.
*   @details Detailed file description (can be multiple lines).
*
*   @addtogroup GPT_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : tmr32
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
#include "Std_Types.h"
#include "Gpt_Ipw_Irq.h"
#include "Gpt_tmr32.h"
#include "Reg_eSys_tmr32.h"
#include "StdRegMacros.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define GPT_TMR32_VENDOR_ID_C                    212
/** @violates @ref GPT_TMR32_C_REF_4 MISRA 2004 Rule 1.4, Identifier clash */
#define GPT_TMR32_AR_RELEASE_MAJOR_VERSION_C     4
/** @violates @ref GPT_TMR32_C_REF_4 MISRA 2004 Rule 1.4, Identifier clash */
#define GPT_TMR32_AR_RELEASE_MINOR_VERSION_C     4
/** @violates @ref GPT_TMR32_C_REF_4 MISRA 2004 Rule 1.4, Identifier clash */
#define GPT_TMR32_AR_RELEASE_REVISION_VERSION_C  0
#define GPT_TMR32_SW_MAJOR_VERSION_C             1
#define GPT_TMR32_SW_MINOR_VERSION_C             0
#define GPT_TMR32_SW_PATCH_VERSION_C             3
/** @} */
/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
     /* Check if header file and Std_Types.h file are of the same Autosar version */
    #if ((GPT_TMR32_AR_RELEASE_MAJOR_VERSION_C != STD_AR_RELEASE_MAJOR_VERSION) || \
         (GPT_TMR32_AR_RELEASE_MINOR_VERSION_C != STD_AR_RELEASE_MINOR_VERSION) \
        )
        #error "AutoSar Version Numbers of Gpt_tmr32.c and Std_Types.h are different"
    #endif

    /* Check if source file and StdRegMacros.h are of the same Autosar version */
    #if ((GPT_TMR32_AR_RELEASE_MAJOR_VERSION_C    != STDREGMACROS_AR_RELEASE_MAJOR_VERSION) || \
         (GPT_TMR32_AR_RELEASE_MINOR_VERSION_C    != STDREGMACROS_AR_RELEASE_MINOR_VERSION) || \
         (GPT_TMR32_AR_RELEASE_REVISION_VERSION_C != STDREGMACROS_AR_RELEASE_REVISION_VERSION) \
        )
        #error "AutoSar Version Numbers of Gpt_tmr32.c and StdRegMacros.h are different"
    #endif
#endif

#if (GPT_TMR32_VENDOR_ID_C != GPT_IPW_IRQ_VENDOR_ID)
    #error "Gpt_tmr32.c and Gpt_Ipw_Irq.h have different vendor ids"
#endif
/* Check if header file and Gpt header file are of the same Autosar version */
#if ((GPT_TMR32_AR_RELEASE_MAJOR_VERSION_C != GPT_IPW_IRQ_AR_RELEASE_MAJOR_VERSION) || \
     (GPT_TMR32_AR_RELEASE_MINOR_VERSION_C != GPT_IPW_IRQ_AR_RELEASE_MINOR_VERSION) || \
     (GPT_TMR32_AR_RELEASE_REVISION_VERSION_C != GPT_IPW_IRQ_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Gpt_tmr32.c and Gpt_Ipw_Irq.h are different"
#endif
/* Check if source file and GPT header file are of the same Software version */
#if ((GPT_TMR32_SW_MAJOR_VERSION_C != GPT_IPW_IRQ_SW_MAJOR_VERSION) || \
     (GPT_TMR32_SW_MINOR_VERSION_C != GPT_IPW_IRQ_SW_MINOR_VERSION) || \
     (GPT_TMR32_SW_PATCH_VERSION_C != GPT_IPW_IRQ_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Gpt_tmr32.c and Gpt_Ipw_Irq.h are different"
#endif

#if (GPT_TMR32_VENDOR_ID_C != GPT_TMR32_VENDOR_ID)
    #error "Gpt_tmr32.c and Gpt_tmr32.h have different vendor ids"
#endif
/* Check if header file and Gpt header file are of the same Autosar version */
#if ((GPT_TMR32_AR_RELEASE_MAJOR_VERSION_C != GPT_TMR32_AR_RELEASE_MAJOR_VERSION) || \
     (GPT_TMR32_AR_RELEASE_MINOR_VERSION_C != GPT_TMR32_AR_RELEASE_MINOR_VERSION) || \
     (GPT_TMR32_AR_RELEASE_REVISION_VERSION_C != GPT_TMR32_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Gpt_tmr32.c and Gpt_tmr32.h are different"
#endif
/* Check if source file and GPT header file are of the same Software version */
#if ((GPT_TMR32_SW_MAJOR_VERSION_C != GPT_TMR32_SW_MAJOR_VERSION) || \
     (GPT_TMR32_SW_MINOR_VERSION_C != GPT_TMR32_SW_MINOR_VERSION) || \
     (GPT_TMR32_SW_PATCH_VERSION_C != GPT_TMR32_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Gpt_tmr32.c and Gpt_tmr32.h are different"
#endif


#if (GPT_TMR32_VENDOR_ID_C != REG_ESYS_TMR32_VENDOR_ID)
    #error "Gpt_tmr32.c and Reg_eSys_tmr32.h have different vendor ids"
#endif
/* Check if header file and Gpt header file are of the same Autosar version */
#if ((GPT_TMR32_AR_RELEASE_MAJOR_VERSION_C != REG_ESYS_TMR32_AR_RELEASE_MAJOR_VERSION) || \
     (GPT_TMR32_AR_RELEASE_MINOR_VERSION_C != REG_ESYS_TMR32_AR_RELEASE_MINOR_VERSION) || \
     (GPT_TMR32_AR_RELEASE_REVISION_VERSION_C != REG_ESYS_TMR32_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Gpt_tmr32.c and Reg_eSys_tmr32.h are different"
#endif
/* Check if source file and GPT header file are of the same Software version */
#if ((GPT_TMR32_SW_MAJOR_VERSION_C != REG_ESYS_TMR32_SW_MAJOR_VERSION) || \
     (GPT_TMR32_SW_MINOR_VERSION_C != REG_ESYS_TMR32_SW_MINOR_VERSION) || \
     (GPT_TMR32_SW_PATCH_VERSION_C != REG_ESYS_TMR32_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Gpt_tmr32.c and Reg_eSys_tmr32.h are different"
#endif



/*==================================================================================================
*                                          LOCAL DEFINIES
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/


/**
* @brief Number of timers for each tmr32 module
*/

#define GPT_START_SEC_CONST_32
#include "Gpt_MemMap.h"

const uint32 TMR32_BASE_ADDR32[TMR32_MODULE_NUM_MAX_U8] =
{
    AXERA_TIMER32_4_BASEADDR,
    AXERA_TIMER32_5_BASEADDR,
    AXERA_TIMER32_6_BASEADDR,
    AXERA_TIMER32_7_BASEADDR,
    AXERA_TIMER32_8_BASEADDR,
    AXERA_TIMER32_9_BASEADDR,
    AXERA_TIMER32_10_BASEADDR,
    AXERA_TIMER32_11_BASEADDR
};

#define GPT_STOP_SEC_CONST_32
#include "Gpt_MemMap.h"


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
*                                  LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#define GPT_START_SEC_CODE
/** @violates @ref GPT_IPW_C_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"


/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
static void Gpt_Tmr32_ProcessCommonInterrupt(uint8 u8HwChannel)
{
    uint32 u32Temp1;
    uint32 u32Temp2;
    uint32 u32Temp3;
    uint32 u32Temp4;
    uint8  u8ModuleIdx  = (uint8)TMR32_MODULE_INDEX_U32(u8HwChannel);
    uint8  u8ChannelIdx = (uint8)TMR32_CHANNEL_INDEX_U32(u8HwChannel);

    /* Get interrupt mask bit. 0: Unmask; 1: Mask */
    u32Temp1 = REG_BIT_GET32(TMR32_INT_MASK_REG_ADDR32(u8ModuleIdx), TMR32_INT_MASK_U32);
    /* Get interrupt raw status bit */
    u32Temp2 = REG_BIT_GET32(TMR32_INT_RAW_REG_ADDR32(u8ModuleIdx), TMR32_INT_RAW_STS_MASK_U32);
    /* Get interrupt status with mask bit */
    u32Temp3 = REG_BIT_GET32(TMR32_INT_STS_REG_ADDR32(u8ModuleIdx), TMR32_INT_STS_WITH_MASK_U32);
    /* Get interrupt enable bit */
    u32Temp4 = REG_BIT_GET32(TMR32_INT_EN_REG_ADDR32(u8ModuleIdx), TMR32_INT_EN_MASK_U32);

    if ((u32Temp3 == (u32Temp2 & ~u32Temp1)) && (u32Temp3 == TMR32_INT_STS_WITH_MASK_U32))
    {
        if (u32Temp4 == TMR32_INT_EN_MASK_U32)
        {
            Gpt_Ipw_ProcessCommonInterrupt(u8ModuleIdx, u8ChannelIdx);
        }
    }

    /*Clear interrupt flag*/
    REG_BIT_SET32(TMR32_INT_CLR_REG_ADDR32(u8ModuleIdx), TMR32_INT_CLEAR_MASK_U32);
}


/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/
#ifdef GPT_TMR32_4_CH_0_ISR_USED
/**
* @brief   Interrupt handler for tmr32_4.
* @details Interrupt Service Routine corresponding to Gpt_tmr32_4 hw channel.
*
* @isr
*/
ISR(TMR32_4_ISR)
{
    Gpt_Tmr32_ProcessCommonInterrupt((uint8)TMR32_4_CH_0);
}
#endif

#ifdef GPT_TMR32_5_CH_0_ISR_USED
/**
* @brief   Interrupt handler for tmr32_5.
* @details Interrupt Service Routine corresponding to Gpt_tmr32_5 hw channel.
*
* @isr
*/
ISR(TMR32_5_ISR)
{
    Gpt_Tmr32_ProcessCommonInterrupt((uint8)TMR32_5_CH_0);
}
#endif

#ifdef GPT_TMR32_6_CH_0_ISR_USED
/**
* @brief   Interrupt handler for tmr32_6.
* @details Interrupt Service Routine corresponding to Gpt_tmr32_6 hw channel.
*
* @isr
*/
ISR(TMR32_6_ISR)
{
    Gpt_Tmr32_ProcessCommonInterrupt((uint8)TMR32_6_CH_0);
}
#endif

#ifdef GPT_TMR32_7_CH_0_ISR_USED
/**
* @brief   Interrupt handler for tmr32_7.
* @details Interrupt Service Routine corresponding to Gpt_tmr32_7 hw channel.
*
* @isr
*/
ISR(TMR32_7_ISR)
{
    Gpt_Tmr32_ProcessCommonInterrupt((uint8)TMR32_7_CH_0);
}
#endif

#ifdef GPT_TMR32_8_CH_0_ISR_USED
/**
* @brief   Interrupt handler for tmr32_8.
* @details Interrupt Service Routine corresponding to Gpt_tmr32_8 hw channel.
*
* @isr
*/
ISR(TMR32_8_ISR)
{
    Gpt_Tmr32_ProcessCommonInterrupt((uint8)TMR32_8_CH_0);
}
#endif

#ifdef GPT_TMR32_9_CH_0_ISR_USED
/**
* @brief   Interrupt handler for tmr32_9.
* @details Interrupt Service Routine corresponding to Gpt_tmr32_9 hw channel.
*
* @isr
*/
ISR(TMR32_9_ISR)
{
    Gpt_Tmr32_ProcessCommonInterrupt((uint8)TMR32_9_CH_0);
}
#endif

#ifdef GPT_TMR32_10_CH_0_ISR_USED
/**
* @brief   Interrupt handler for tmr32_10.
* @details Interrupt Service Routine corresponding to Gpt_tmr32_10 hw channel.
*
* @isr
*/
ISR(TMR32_10_ISR)
{
    Gpt_Tmr32_ProcessCommonInterrupt((uint8)TMR32_10_CH_0);
}
#endif

#ifdef GPT_TMR32_11_CH_0_ISR_USED
/**
* @brief   Interrupt handler for tmr32_11.
* @details Interrupt Service Routine corresponding to Gpt_tmr32_11 hw channel.
*
* @isr
*/
ISR(TMR32_11_ISR)
{
    Gpt_Tmr32_ProcessCommonInterrupt((uint8)TMR32_11_CH_0);
}
#endif


/**
* @brief   Gpt driver initialization function for tmr32 module.
* @details This function is called separately for each tmr32 hw channel corresponding to the configured
*          timer channels, and:
*          - enables the tmr32 module
*          - configures the freeze mode (enabled or disabled)
*          - disables the IRQ correpsonding to the tmr32 channel
*          - clears the (pending) interrupt flag corresponding to tmr32 channel
*          - disables the tmr32 timer channel
*          - clears the Load Value register correponding to the tmr32 channel.
*
*
* @param[in]     u8HwChannel        tmr32 hw channel ID
* @param[in]     bFreezeEnable     indicates if the Freeze mode is enabled
*/
void Gpt_Tmr32_Init(uint8 u8HwChannel, boolean bFreezeEnable)
{
    uint8 u8ModuleIdx  = (uint8)TMR32_MODULE_INDEX_U32(u8HwChannel);

    switch(u8HwChannel)
    {
        case TMR32_4_CH_0:
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_2_CLR_ADDR32(), SW_RST_2_CLR_TMR32_4_SW_PRST_CLR_MASK_U32);
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_CLR_ADDR32(), SW_RST_3_CLR_TMR32_4_SW_TRST_CLR_MASK_U32);
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_SET_ADDR32(), CLK_G_EB_2_SET_PCLK_SAFE_TMR32_4_EB_SET_MASK_U32 | CLK_G_EB_2_SET_TCLK_SAFE_TMR32_4_EB_SET_MASK_U32);
        break;

        case TMR32_5_CH_0:
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_2_CLR_ADDR32(), SW_RST_2_CLR_TMR32_5_SW_PRST_CLR_MASK_U32);
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_CLR_ADDR32(), SW_RST_3_CLR_TMR32_5_SW_TRST_CLR_MASK_U32);
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_SET_ADDR32(), CLK_G_EB_2_SET_PCLK_SAFE_TMR32_5_EB_SET_MASK_U32 | CLK_G_EB_2_SET_TCLK_SAFE_TMR32_5_EB_SET_MASK_U32);
        break;

        case TMR32_6_CH_0:
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_CLR_ADDR32(), SW_RST_3_CLR_TMR32_6_SW_TRST_CLR_MASK_U32 | SW_RST_3_CLR_TMR32_6_SW_PRST_CLR_MASK_U32);
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_SET_ADDR32(), CLK_G_EB_2_SET_PCLK_SAFE_TMR32_6_EB_SET_MASK_U32 | CLK_G_EB_2_SET_TCLK_SAFE_TMR32_6_EB_SET_MASK_U32);
        break;

        case TMR32_7_CH_0:
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_CLR_ADDR32(), SW_RST_3_CLR_TMR32_7_SW_TRST_CLR_MASK_U32 | SW_RST_3_CLR_TMR32_7_SW_PRST_CLR_MASK_U32);
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_SET_ADDR32(), CLK_G_EB_2_SET_PCLK_SAFE_TMR32_7_EB_SET_MASK_U32 | CLK_G_EB_2_SET_TCLK_SAFE_TMR32_7_EB_SET_MASK_U32);
        break;

        case TMR32_8_CH_0:
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_CLR_ADDR32(), SW_RST_3_CLR_TMR32_8_SW_TRST_CLR_MASK_U32 | SW_RST_3_CLR_TMR32_8_SW_PRST_CLR_MASK_U32);
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_SET_ADDR32(), CLK_G_EB_2_SET_PCLK_SAFE_TMR32_8_EB_SET_MASK_U32 | CLK_G_EB_2_SET_TCLK_SAFE_TMR32_8_EB_SET_MASK_U32);
        break;

        case TMR32_9_CH_0:
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_CLR_ADDR32(), SW_RST_3_CLR_TMR32_9_SW_TRST_CLR_MASK_U32 | SW_RST_3_CLR_TMR32_9_SW_PRST_CLR_MASK_U32);
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_SET_ADDR32(), CLK_G_EB_2_SET_PCLK_SAFE_TMR32_9_EB_SET_MASK_U32 );
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_3_SET_ADDR32(), CLK_G_EB_3_SET_TCLK_SAFE_TMR32_9_EB_SET_MASK_U32 );
        break;

        case TMR32_10_CH_0:
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_CLR_ADDR32(), SW_RST_3_CLR_TMR32_10_SW_TRST_CLR_MASK_U32 | SW_RST_3_CLR_TMR32_10_SW_PRST_CLR_MASK_U32);
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_SET_ADDR32(), CLK_G_EB_2_SET_PCLK_SAFE_TMR32_10_EB_SET_MASK_U32 );
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_3_SET_ADDR32(), CLK_G_EB_3_SET_TCLK_SAFE_TMR32_10_EB_SET_MASK_U32 );
        break;

        case TMR32_11_CH_0:
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_CLR_ADDR32(), SW_RST_3_CLR_TMR32_11_SW_TRST_CLR_MASK_U32 | SW_RST_3_CLR_TMR32_11_SW_PRST_CLR_MASK_U32);
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_SET_ADDR32(), CLK_G_EB_2_SET_PCLK_SAFE_TMR32_11_EB_SET_MASK_U32 );
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_3_SET_ADDR32(), CLK_G_EB_3_SET_TCLK_SAFE_TMR32_11_EB_SET_MASK_U32 );
        break;

        default:
            (void)0; //for QAC 20166
        break;
    }

    /* Disable tmr32 timer module */
    REG_BIT_CLEAR32(TMR32_TMR_EN_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_TMR_EN_MASK_U32);

    /* Disable interrupts*/
    REG_BIT_CLEAR32(TMR32_INT_EN_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_INT_EN_MASK_U32);

    /* Clear pending interrupts */
    REG_BIT_SET32(TMR32_INT_CLR_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_INT_CLEAR_MASK_U32);

    /* Set Configure Value to 0xFFFFFFFF */
    REG_WRITE32(TMR32_CFG_VAL_REG_ADDR32(u8ModuleIdx), (uint32)0xFFFFFFFFUL);

    /* Set Update bit(write 1 clear) */
    REG_BIT_SET32(TMR32_CFG_UPDATE_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_CFG_UPDATE_MASK_U32);

    if ((boolean)FALSE == bFreezeEnable)
    {
        REG_BIT_SET32(TMR32_TMR_EN_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_TMR_EN_MASK_U32);
    }
    else
    {
        REG_BIT_CLEAR32(TMR32_TMR_EN_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_TMR_EN_MASK_U32);
    }

    return;
}

/**
* @brief   Gpt driver de-initialization function for Pit module.
* @details This function is called separately for each PIT hw channel corresponding to the configured
*          timer channels, and:
*          - disables the PIT channel
*          - disables the freeze mode
*          - disables IRQ corresponding to Pit channel
*          - clears the (pending) interrupt flag corresponding to Pit channel
*
* @param[in]     u8HwChannel        Pit hw channel ID
*
*/
void Gpt_Tmr32_DeInit(uint8 u8HwChannel)
{
    uint8 u8ModuleIdx  = (uint8)TMR32_MODULE_INDEX_U32(u8HwChannel);

    /* Disable tmr32 timer module */
    REG_BIT_CLEAR32(TMR32_TMR_EN_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_TMR_EN_MASK_U32);

    /* Disable interrupts*/
    REG_BIT_CLEAR32(TMR32_INT_EN_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_INT_EN_MASK_U32);

    /* Set Configure Value to 0 */
    REG_WRITE32(TMR32_CFG_VAL_REG_ADDR32(u8ModuleIdx), (uint32)0x0UL);

    /* Set Update bit(write 1 clear) */
    REG_BIT_SET32(TMR32_CFG_UPDATE_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_CFG_UPDATE_MASK_U32);

    /* Clear pending interrupts */
    REG_BIT_SET32(TMR32_INT_CLR_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_INT_CLEAR_MASK_U32);

    /* reset rst/clk */
    switch(u8HwChannel)
    {
        case TMR32_4_CH_0:
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_CLR_ADDR32(), 0x08080000UL);
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_2_SET_ADDR32(), 0x40000000UL);
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_SET_ADDR32(), 0x00000040UL);
        break;

        case TMR32_5_CH_0:
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_CLR_ADDR32(), 0x10100000UL);
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_2_SET_ADDR32(), 0x80000000UL);
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_SET_ADDR32(), 0x00000080UL);
        break;

        case TMR32_6_CH_0:
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_CLR_ADDR32(), 0x20200000UL);
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_SET_ADDR32(), 0x00000101UL);
        break;

        case TMR32_7_CH_0:
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_CLR_ADDR32(), 0x40400000UL);
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_SET_ADDR32(), 0x00000202UL);
        break;

        case TMR32_8_CH_0:
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_CLR_ADDR32(), 0x80800000UL);
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_SET_ADDR32(), 0x00000404UL);
        break;

        case TMR32_9_CH_0:
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_3_CLR_ADDR32(), 0x00000001UL);
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_CLR_ADDR32(), 0x01000000UL);
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_SET_ADDR32(), 0x00000808UL);
        break;

        case TMR32_10_CH_0:
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_CLR_ADDR32(), 0x02000000UL);
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_3_CLR_ADDR32(), 0x00000002UL);
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_SET_ADDR32(), 0x00001010UL);
        break;

        case TMR32_11_CH_0:
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_CLR_ADDR32(), 0x04000000UL);
            REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_3_CLR_ADDR32(), 0x00000004UL);
            REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_SET_ADDR32(), 0x00002020UL);
        break;

        default:
            (void)0; //for QAC 20166
        break;
    }
    return;
}

/**
* @brief   Gpt driver function for starting the Pit timer channel.
* @details This function:
*          - clears the (pending) interrupt flag corresponding to Pit channel
*          - disables the PIT timer channel
*          - sets the timeout value into the PIT timer channel register
*          - enables the PIT timer channel
*          - enables the IRQ corresponding to the PIT timer channel,if channel configured in One Shot mode.
*
* @param[in]     u8HwChannel        Pit hw channel ID
* @param[in]     u32Value          channel timeout value
* @param[in]     eChannelMode      One Shot or Continous
*
*
*/
void Gpt_Tmr32_StartTimer(uint8 u8HwChannel, uint32 u32Value)
{
    uint8 u8ModuleIdx  = (uint8)TMR32_MODULE_INDEX_U32(u8HwChannel);

    /* Disable tmr32 timer module */
    REG_BIT_CLEAR32(TMR32_TMR_EN_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_TMR_EN_MASK_U32);

    if (u32Value > 0U) {
        u32Value -= 1U;
    }
    /* Set Configure Value to u32Value */
    REG_WRITE32(TMR32_CFG_VAL_REG_ADDR32(u8ModuleIdx), (uint32)(u32Value));

    /* Set Update bit(write 1 clear) */
    REG_BIT_SET32(TMR32_CFG_UPDATE_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_CFG_UPDATE_MASK_U32);

    /* Clear interrupt flag */
    REG_BIT_SET32(TMR32_INT_CLR_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_INT_CLEAR_MASK_U32);

    /* Enable tmr32 timer module */
    REG_BIT_SET32(TMR32_TMR_EN_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_TMR_EN_MASK_U32);

    return;
}

/**
* @brief   Gpt driver function for stopping the Pit timer channel.
* @details This function disables the PIT channel
*
* @param[in]     u8HwChannel        Pit hw channel ID
*
*
*/
void Gpt_Tmr32_StopTimer(uint8 u8HwChannel)
{
    uint8 u8ModuleIdx  = (uint8)TMR32_MODULE_INDEX_U32(u8HwChannel);

    /* Disable tmr32 timer module */
    REG_BIT_CLEAR32(TMR32_TMR_EN_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_TMR_EN_MASK_U32);

    return;
}

/**
* @brief   Gpt driver function for getting the time elapsed for an Pit timer channel.
* @details This function:
*          - reads the PIT channel load register
*          - reads the PIT counter register
*          - depending on above it calculates and returns the elapsed time
*          - reads and return the interrupt status flag value
*          - reads and return the current target time value
*
* @param[in]     u8HwChannel                Pit hw channel ID
* @param[out]    pbReturnChannelRollover    Interrupt status flag value
* @param[out]    pu32TargetValue            current target time value
*
* @return        Elapsed time since the last roll-over or start time.
*
*/
uint32 Gpt_Tmr32_GetTimeElapsed(uint8 u8HwChannel, boolean *pbReturnChannelRollover, uint32 *pu32TargetValue)
{
    uint8 u8ModuleIdx  = (uint8)TMR32_MODULE_INDEX_U32(u8HwChannel);

    uint32 u32ReturnValue;
    uint32 u32Flag;

    /* Read config threshold value */
    *pu32TargetValue = REG_READ32(TMR32_CFG_VAL_REG_ADDR32(u8ModuleIdx));

    /* Current counter value */
    u32ReturnValue = REG_READ32(TMR32_CNT_VAL_REG_ADDR32(u8ModuleIdx));

    /*Check interrupt raw status flag*/
    u32Flag = (uint32)(REG_BIT_GET32(TMR32_INT_RAW_REG_ADDR32(u8ModuleIdx),TMR32_INT_RAW_STS_MASK_U32));

    if (0U != u32Flag)
    {
        /* Channel counter was roll-over */
        *pbReturnChannelRollover = (boolean)TRUE;
    }
    else
    {
        /* Channel counter was not roll-over */
        *pbReturnChannelRollover = (boolean)FALSE;
    }

    return (u32ReturnValue);
}

/**
* @brief   Gpt driver function for enabling the Pit timer channel IRQ.
* @details This function enables the IRQ corresponding to the Pit timer channel
*
* @param[in]     u8HwChannel        Pit hw channel ID
*
*
*/
void Gpt_Tmr32_EnableInterrupt(uint8 u8HwChannel)
{
    uint8 u8ModuleIdx  = (uint8)TMR32_MODULE_INDEX_U32(u8HwChannel);

    /* Clear pending interrupts */
    REG_BIT_SET32(TMR32_INT_CLR_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_INT_CLEAR_MASK_U32);

    /* Enable tmr32 timer interrupt */
    REG_BIT_SET32(TMR32_INT_EN_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_INT_EN_MASK_U32);

    return;
}

/**
* @brief   Gpt driver function for disabling the Pit timer channel IRQ.
* @details This function disables the IRQ corresponding to the Pit timer channel
*
* @param[in]     u8HwChannel        Pit hw channel ID
*
*
*/
void Gpt_Tmr32_DisableInterrupt(uint8 u8HwChannel)
{
    uint8 u8ModuleIdx  = (uint8)TMR32_MODULE_INDEX_U32(u8HwChannel);

    /* Disable tmr32 timer interrupt */
    REG_BIT_CLEAR32(TMR32_INT_EN_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_INT_EN_MASK_U32);

    /* Clear pending interrupts */
    REG_BIT_SET32(TMR32_INT_CLR_REG_ADDR32(u8ModuleIdx), (uint32)TMR32_INT_CLEAR_MASK_U32);

    return;
}


#define GPT_STOP_SEC_CODE
/** @violates @ref GPT_TMR32_C_REF_1 Only preprocessor statements and comments before "#include" */
/** @violates @ref GPT_TMR32_C_REF_2 Repeated include file MemMap.h */
#include "Gpt_MemMap.h"
#ifdef __cplusplus
}
#endif
