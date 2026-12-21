/**
*   @file    Mcu_IPW.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Mcu - Middle layer implementation.
*   @details Layer that implements the wrapper for routing data from/to external interface
*            to IP layer.
*
*   @addtogroup MCU
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           :
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#include "Platform_Types.h"
#ifdef __cplusplus
extern "C"
{
#endif
/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/* Header file with prototype functions defines in this layer. */
#include "Mcu_Ipw.h"
#include "Reg_eSys_Mcu.h"
#include "StdRegMacros.h"
#include "SchM_Mcu.h"
#include "McalLib.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define MCU_IPW_VENDOR_ID_C                     212
#define MCU_IPW_AR_RELEASE_MAJOR_VERSION_C      4
#define MCU_IPW_AR_RELEASE_MINOR_VERSION_C      4
#define MCU_IPW_AR_RELEASE_REVISION_VERSION_C   0
#define MCU_IPW_SW_MAJOR_VERSION_C              1
#define MCU_IPW_SW_MINOR_VERSION_C              0
#define MCU_IPW_SW_PATCH_VERSION_C              3


/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/
/**
* @brief            The MCU module's implementer shall avoid the integration of incompatible files.
*/
/* Check if current file and Mcu_Ipw header file are of the same vendor */
#if (MCU_IPW_VENDOR_ID_C != MCU_IPW_VENDOR_ID)
    #error "Mcu_Ipw.c and Mcu_Ipw.h have different vendor ids"
#endif
/* Check if current file and Mcu_Ipw header file are of the same Autosar version */
#if ((MCU_IPW_AR_RELEASE_MAJOR_VERSION_C    != MCU_IPW_AR_RELEASE_MAJOR_VERSION) || \
     (MCU_IPW_AR_RELEASE_MINOR_VERSION_C    != MCU_IPW_AR_RELEASE_MINOR_VERSION) || \
     (MCU_IPW_AR_RELEASE_REVISION_VERSION_C != MCU_IPW_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Mcu_Ipw.c and Mcu_Ipw.h are different"
#endif
/* Check if current file and Mcu_Ipw header file are of the same Software version */
#if ((MCU_IPW_SW_MAJOR_VERSION_C != MCU_IPW_SW_MAJOR_VERSION) || \
     (MCU_IPW_SW_MINOR_VERSION_C != MCU_IPW_SW_MINOR_VERSION) || \
     (MCU_IPW_SW_PATCH_VERSION_C != MCU_IPW_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Mcu_Ipw.c and Mcu_Ipw.h are different"
#endif

/* Check if current file and Reg_eSys_Mcu header file are of the same vendor */
#if (MCU_IPW_VENDOR_ID_C != REG_ESYS_MCU_VENDOR_ID)
    #error "Mcu_Ipw.c and Reg_eSys_Mcu.h have different vendor ids"
#endif
/* Check if current file and Reg_eSys_Mcu header file are of the same Autosar version */
#if ((MCU_IPW_AR_RELEASE_MAJOR_VERSION_C    != REG_ESYS_MCU_AR_RELEASE_MAJOR_VERSION) || \
     (MCU_IPW_AR_RELEASE_MINOR_VERSION_C    != REG_ESYS_MCU_AR_RELEASE_MINOR_VERSION) || \
     (MCU_IPW_AR_RELEASE_REVISION_VERSION_C != REG_ESYS_MCU_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Mcu_Ipw.c and Reg_eSys_Mcu.h are different"
#endif
/* Check if current file and Reg_eSys_Mcu header file are of the same Software version */
#if ((MCU_IPW_SW_MAJOR_VERSION_C != REG_ESYS_MCU_SW_MAJOR_VERSION) || \
     (MCU_IPW_SW_MINOR_VERSION_C != REG_ESYS_MCU_SW_MINOR_VERSION) || \
     (MCU_IPW_SW_PATCH_VERSION_C != REG_ESYS_MCU_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Mcu_Ipw.c and Reg_eSys_Mcu.h are different"
#endif

/* Check if current file and StdRegMacros header file are of the same vendor */
#if (MCU_IPW_VENDOR_ID_C != STDREGMACROS_VENDOR_ID)
    #error "Mcu_Ipw.c and StdRegMacros.h have different vendor ids"
#endif
/* Check if current file and StdRegMacros header file are of the same Autosar version */
#if ((MCU_IPW_AR_RELEASE_MAJOR_VERSION_C    != STDREGMACROS_AR_RELEASE_MAJOR_VERSION) || \
     (MCU_IPW_AR_RELEASE_MINOR_VERSION_C    != STDREGMACROS_AR_RELEASE_MINOR_VERSION) || \
     (MCU_IPW_AR_RELEASE_REVISION_VERSION_C != STDREGMACROS_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Mcu_Ipw.c and StdRegMacros.h are different"
#endif

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
                                       GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/


/*==================================================================================================
                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define MCU_START_SEC_CODE
/**
* @violates @ref Mcu_IPW_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
* @violates @ref Mcu_IPW_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor
*                            statements and comments before '#include'
*/
#include "Mcu_MemMap.h"

/**
* @brief            This function initializes the MCU module.
* @details          All the required initilisation for the MCU driver and hardware is performed in this function
*                   Called by:
*                       - Mcu_Init() .
*
* @param[in]        Mcu_pHwIPsConfigPtr   Pointer to IPW configuration structure.
*
* @return           void
*
*/
void Mcu_Ipw_Init(const Mcu_HwIPsConfigType *Mcu_pHwIPsConfigPtr)
{
    /* Notify the main domain that the safety domain is successfully started */
    REG_WRITE32(FCU_CFG_SW_DATA0_SET(), FCU_CFG_SW_DATA0_SET_R5F_SUCCESS_MASK_U32);
    return ;
}


#if (MCU_INIT_CLOCK == STD_ON)
/**
* @brief            This function initializes the clock structure.
* @details          This function intializes the clock structure and enable peripherals.
*                   Called by:
*                       - Mcu_InitClock() .
*
* @param[in]        Mcu_pClockConfigPtr   Pointer to clock configuration structure
*                   (member of 'Mcu_ConfigType' struct).
*
* @return           void
*
*/
void Mcu_Ipw_InitClock(const Mcu_ClockConfigType *Mcu_pClockConfigPtr)
{
    uint32 u32GlbClkMuxRegVal; /* clk_mux_0 */
    uint32 u32TopGlbClkMuxRegVal; /* top clk_mux_0 */

    if((REG_READ32(TOP_CK_RST_SW_RST_0_ADDR32()) & TOP_SW_RST_0_CLR_SAFE_PINREG_SW_PRST_CLR_MASK_U32) != 0U)
    {
        REG_BIT_SET32(TOP_CK_RST_SW_RST_0_CLR_ADDR32(),TOP_SW_RST_0_CLR_SAFE_PINREG_SW_PRST_CLR_MASK_U32);
    }

    if((REG_READ32(TOP_CK_RST_CLK_G_EB_0_ADDR32()) & TOP_CLK_G_EB_0_SET_PCLK_SAFE_PINREG_EB_SET_MASK_U32) == 0U)
    {
        REG_BIT_SET32(TOP_CK_RST_CLK_G_EB_0_SET_ADDR32(),TOP_CLK_G_EB_0_SET_PCLK_SAFE_PINREG_EB_SET_MASK_U32);
    }

    if((REG_READ32(TOP_CK_RST_CLK_G_EB_0_ADDR32()) & TOP_CLK_G_EB_0_SET_CLK_SAFE_EFS_CTRL0_EB_SET_MASK_U32) == 0U)
    {
        REG_BIT_SET32(TOP_CK_RST_CLK_G_EB_0_SET_ADDR32(),TOP_CLK_G_EB_0_SET_CLK_SAFE_EFS_CTRL0_EB_SET_MASK_U32);
    }

    if((REG_READ32(TOP_CK_RST_CLK_G_EB_0_ADDR32()) & TOP_CLK_G_EB_0_SET_CLK_SAFE_EFS_CTRL1_EB_SET_MASK_U32) == 0U)
    {
        REG_BIT_SET32(TOP_CK_RST_CLK_G_EB_0_SET_ADDR32(),TOP_CLK_G_EB_0_SET_CLK_SAFE_EFS_CTRL1_EB_SET_MASK_U32);
    }

    SchM_Enter_Mcu_MCU_EXCLUSIVE_AREA_00();
    u32GlbClkMuxRegVal = REG_READ32(WRAP_CK_RST_CLK_MUX_0_ADDR32());
    u32TopGlbClkMuxRegVal = REG_READ32(TOP_CK_RST_CLK_MUX_0_ADDR32());

    /*  safe_24m clock config */
    if(Mcu_pClockConfigPtr->ClkSafe24m.ClockEnable == (uint8)TRUE)
    {
        /* Default clock mux select safe_xtal_24m */
    }

    /* safe_8m clock config */
    if(Mcu_pClockConfigPtr->ClkSafe8m.ClockEnable == (uint8)TRUE)
    {
        /* Default clock mux select safe_fab_pll_8m */
        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_SET_ADDR32(),CLK_M_EB_0_SET_SAFE_8M_EB_SET_MASK_U32);
    }
    else
    {
        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_CLR_ADDR32(),CLK_M_EB_0_CLR_SAFE_8M_EB_CLR_MASK_U32);
    }

    /* safe_r5f clock config */
    if(Mcu_pClockConfigPtr->ClkSafeR5f.ClockEnable == (uint8)TRUE)
    {
        /* clk_safe_r5f mux select:
        2'b00 : safe_fab_pll_24m
        2'b01 : safe_fab_pll_600m
        2'b10 : safe_fab_pll_800m
        2'b11 : safe_rpll_996m
        default : safe_fab_pll_24m (2'b00)  */
        u32GlbClkMuxRegVal &= ~CLK_MUX_0_CLK_SAFE_R5F_SEL_MASK_U32;
        u32GlbClkMuxRegVal |= ((uint32)Mcu_pClockConfigPtr->ClkSafeR5f.ClockMux);

        /* Default enable, 2 div */
    }

    /* safe_qspi clock config */
    if(Mcu_pClockConfigPtr->ClkSafeQspi.ClockEnable == (uint8)TRUE)
    {
        /* clk_safe_qspi mux select:
        2'b00 : safe_fab_pll_24m
        2'b01 : safe_fab_pll_200m
        2'b10 : safe_fab_pll_300m
        2'b11 : safe_fab_pll_400m
        default : safe_fab_pll_24m (2'b00) */
        u32GlbClkMuxRegVal &= ~CLK_MUX_0_CLK_SAFE_QSPI_SEL_MASK_U32;
        u32GlbClkMuxRegVal |= ((uint32)Mcu_pClockConfigPtr->ClkSafeQspi.ClockMux << 2U);

        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_SET_ADDR32(),CLK_M_EB_0_SET_SAFE_QSPI_EB_SET_MASK_U32);
    }
    else
    {
        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_CLR_ADDR32(),CLK_M_EB_0_CLR_SAFE_QSPI_EB_CLR_MASK_U32);
    }

    /* safe_gpio clock config */
    if(Mcu_pClockConfigPtr->ClkSafeGpio.ClockEnable == (uint8)TRUE)
    {
        /* clk_safe_gpio mux select:
        1'b0 : safe_fake_32k
        1'b1 : safe_xtal_24m
        default : safe_xtal_24m (1'b1) */
        u32GlbClkMuxRegVal &= ~CLK_MUX_0_CLK_SAFE_GPIO_SEL_MASK_U32;
        u32GlbClkMuxRegVal |= ((uint32)Mcu_pClockConfigPtr->ClkSafeGpio.ClockMux << 6U);

        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_SET_ADDR32(),CLK_M_EB_0_SET_SAFE_GPIO_EB_SET_MASK_U32);
    }
    else
    {
        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_CLR_ADDR32(),CLK_M_EB_0_CLR_SAFE_GPIO_EB_CLR_MASK_U32);
    }

    /* safe_tmr0 clock config */
    if(Mcu_pClockConfigPtr->ClkSafeTmr0.ClockEnable == (uint8)TRUE)
    {
        /* clk_safe_tmr0 mux select:
        1'b0 : safe_fake_32k
        1'b1 : safe_xtal_24m
        default : safe_xtal_24m (1'b1) */
        u32GlbClkMuxRegVal &= ~CLK_MUX_0_CLK_SAFE_TMR0_SEL_MASK_U32;
        u32GlbClkMuxRegVal |= ((uint32)Mcu_pClockConfigPtr->ClkSafeTmr0.ClockMux << 7U);

        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_SET_ADDR32(),CLK_M_EB_0_SET_SAFE_TMR0_EB_SET_MASK_U32);
    }
    else
    {
        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_CLR_ADDR32(),CLK_M_EB_0_CLR_SAFE_TMR0_EB_CLR_MASK_U32);
    }


    /* safe_tmr1 clock config */
    if(Mcu_pClockConfigPtr->ClkSafeTmr1.ClockEnable == (uint8)TRUE)
    {
        /* clk_safe_tmr1 mux select:
        1'b0 : safe_fake_32k
        1'b1 : safe_xtal_24m
        default : safe_xtal_24m (1'b1) */
        u32GlbClkMuxRegVal &= ~CLK_MUX_0_CLK_SAFE_TMR1_SEL_MASK_U32;
        u32GlbClkMuxRegVal |= ((uint32)Mcu_pClockConfigPtr->ClkSafeTmr1.ClockMux << 8U);

        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_SET_ADDR32(),CLK_M_EB_0_SET_SAFE_TMR1_EB_SET_MASK_U32);
    }
    else
    {
        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_CLR_ADDR32(),CLK_M_EB_0_CLR_SAFE_TMR1_EB_CLR_MASK_U32);
    }

    /* safe_wdt clock config */
    if(Mcu_pClockConfigPtr->ClkSafeWdt.ClockEnable == (uint8)TRUE)
    {
        /* clk_safe_wdt mux select:
        1'b0 : safe_fake_32k
        1'b1 : safe_xtal_24m
        default : safe_xtal_24m (1'b1) */
        u32GlbClkMuxRegVal &= ~CLK_MUX_0_CLK_SAFE_WDT_SEL_MASK_U32;
        u32GlbClkMuxRegVal |= ((uint32)Mcu_pClockConfigPtr->ClkSafeWdt.ClockMux << 9U);

        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_SET_ADDR32(),CLK_M_EB_0_SET_SAFE_WDT_EB_SET_MASK_U32);
    }
    else
    {
        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_CLR_ADDR32(),CLK_M_EB_0_CLR_SAFE_WDT_EB_CLR_MASK_U32);
    }

    /* safe_ser clock config */
    if(Mcu_pClockConfigPtr->ClkSafeSer.ClockEnable == (uint8)TRUE)
    {
        /* clk_safe_ser mux select:
        2'b00 : safe_fab_pll_24m
        2'b01 : safe_fab_pll_100m
        2'b10 : safe_fab_pll_200m
        default : safe_fab_pll_24m (2'b00) */
        u32GlbClkMuxRegVal &= ~CLK_MUX_0_CLK_SAFE_SER_SEL_MASK_U32;
        u32GlbClkMuxRegVal |= ((uint32)Mcu_pClockConfigPtr->ClkSafeSer.ClockMux << 10U);

        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_SET_ADDR32(),CLK_M_EB_0_SET_SAFE_SER_EB_SET_MASK_U32);
    }
    else
    {
        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_CLR_ADDR32(),CLK_M_EB_0_CLR_SAFE_SER_EB_CLR_MASK_U32);
    }

    /* safe_can_pe clock config */
    if(Mcu_pClockConfigPtr->ClkSafeCanPe.ClockEnable == (uint8)TRUE)
    {
        /* clk_safe_can_pe mux select:
        2'b00 : safe_fab_pll_20m
        2'b01 : safe_fab_pll_40m
        2'b10 : safe_fab_pll_80m
        default : safe_fab_pll_20m (2'b00) */
        u32GlbClkMuxRegVal &= ~CLK_MUX_0_CLK_SAFE_CAN_PE_SEL_MASK_U32;
        u32GlbClkMuxRegVal |= ((uint32)Mcu_pClockConfigPtr->ClkSafeCanPe.ClockMux << 14U);

        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_SET_ADDR32(),CLK_M_EB_0_SET_SAFE_CAN_PE_EB_SET_MASK_U32);
    }
    else
    {
        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_CLR_ADDR32(),CLK_M_EB_0_CLR_SAFE_CAN_PE_EB_CLR_MASK_U32);
    }

    /* safe_ephy_ref clock config */
    if(Mcu_pClockConfigPtr->ClkSafeEphyRef.ClockEnable == (uint8)TRUE)
    {
        /* clk_safe_ephy_ref mux select:
        2'b00 : safe_xtal_24m
        2'b01 : safe_epll_25m
        2'b10 : safe_epll_50m
        2'b11 : safe_epll_125m
        default : safe_xtal_24m (2'b00) */
        u32GlbClkMuxRegVal &= ~CLK_MUX_0_CLK_SAFE_EPHY_REF_SEL_MASK_U32;
        u32GlbClkMuxRegVal |= ((uint32)Mcu_pClockConfigPtr->ClkSafeEphyRef.ClockMux << 16U);

        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_SET_ADDR32(),CLK_M_EB_0_SET_SAFE_EPHY_REF_EB_SET_MASK_U32);
    }
    else
    {
        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_CLR_ADDR32(),CLK_M_EB_0_CLR_SAFE_EPHY_REF_EB_CLR_MASK_U32);
    }

    /*safe_emac_ptp clock config */
    if(Mcu_pClockConfigPtr->ClkSafeEmacPtp.ClockEnable == (uint8)TRUE)
    {
        /* default safe_fab_pll_100m, 2 div */
        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_SET_ADDR32(),CLK_M_EB_0_SET_SAFE_EMAC_PTP_EB_SET_MASK_U32);
    }
    else
    {
        REG_BIT_SET32(WRAP_CK_RST_CLK_M_EB_0_CLR_ADDR32(),CLK_M_EB_0_CLR_SAFE_EMAC_PTP_EB_CLR_MASK_U32);
    }

    /* safe_fosu clock config */
    if(Mcu_pClockConfigPtr->ClkSafeFosu.ClockEnable == (uint8)TRUE)
    {
        /* clk_safe_fosu mux select:
        1'b0 : rosc_clk
        1'b1 : main_xtal_24m
        default : main_xtal_24m (1'b1) */
        u32TopGlbClkMuxRegVal &= ~TOP_CLK_MUX_0_CLK_SAFE_FOSU_SEL_MASK_U32;
        u32TopGlbClkMuxRegVal |= (uint32)Mcu_pClockConfigPtr->ClkSafeFosu.ClockMux;

        REG_BIT_SET32(TOP_CK_RST_CLK_M_EB_0_SET_ADDR32(),TOP_CLK_M_EB_0_SET_SAFE_FOSU_EB_SET_MASK_U32);
    }
    else
    {
        REG_BIT_SET32(TOP_CK_RST_CLK_M_EB_0_CLR_ADDR32(),TOP_CLK_M_EB_0_CLR_SAFE_FOSU_EB_CLR_MASK_U32);
    }

    REG_WRITE32(WRAP_CK_RST_CLK_MUX_0_ADDR32(), u32GlbClkMuxRegVal);
    REG_WRITE32(TOP_CK_RST_CLK_MUX_0_ADDR32(), u32TopGlbClkMuxRegVal);
    SchM_Exit_Mcu_MCU_EXCLUSIVE_AREA_00();
}
#endif /* (MCU_INIT_CLOCK == STD_ON) */

#if (MCU_INIT_CLOCK == STD_ON)
/**
* @brief              This function activates the main PLL as the system clock source.
* @details            This function sets the PLL as the system clock and also enables monitoring.
*                     Called by:
*                       - Mcu_DistributePllClock().
*
* @return           void
*
*/
void Mcu_Ipw_DistributePllClock(void)
{
    /* No actions pereformed. */
    return ;
}
#endif /* (MCU_INIT_CLOCK == STD_ON) */

/**
* @brief            This function returns the lock status of the PLL.
* @details          The user takes care that the PLL is locked by executing Mcu_GetPllStatus.
*                   If the MCU_NO_PLL is TRUE the MCU_GetPllStatus has to return
*                   MCU_PLL_STATUS_UNDEFINED.
*                   Called by:
*                       - Mcu_GetPllStatus() .
*
* @return           Provides the lock status of the PLL.
* @retval           MCU_PLL_STATUS_UNDEFINED   PLL Status is unknown.
* @retval           MCU_PLL_LOCKED   PLL is locked.
* @retval           MCU_PLL_UNLOCKED    PLL is unlocked.
*
*/
Mcu_PllStatusType Mcu_Ipw_GetPllStatus(void)
{
    /* No actions performed.The default PLL status is locked. */
    return MCU_PLL_LOCKED;
}


#if (MCU_PERFORM_RESET_API == STD_ON)
/**
* @brief            This function performs a microcontroller reset.
* @details          This function performs a microcontroller reset by using the hardware feature of
*                   the microcontroller.
*                   Called by:
*                       - Mcu_PerformReset() .
*
* @param[in]        void.
*
* @return           void
*
*/
void Mcu_Ipw_PerformReset(void)
{
    /* sw reset chip */
    REG_BIT_SET32(GLB_AON_SAFETY_RST_CTRL_ADDR32(), SAFETY_RST_CTRL_CHIP_RST_SW_MASK_U32);
}
#endif /* (MCU_PERFORM_RESET_API == STD_ON) */

/**
* @brief            This function returns the reset reason.
* @details          This routine returns the Reset reason that is read from the hardware.
*                   Called by:
*                       - Mcu_GetResetReason().
*
* @param[in]        None
*
* @return           bit0:swrst alarm
*                   bit1:fosu alarm
*                   bit2:fcu alarm
*                   bit3:wdt4 alarm
*                   bit4:wdt5 alarm
*                   bit5:thm alarm
*                   bit6:lbist alarm
*/
Mcu_RawResetType Mcu_Ipw_GetResetRawValue(void)
{
    uint32 ResetRawValue = 0 ;
    static uint8 ReadFlg = 0u;

    /* read reset flags */
    //ResetRawValue = REG_READ32(GLB_AON_SAFETY_RST_ALARM_ADDR32());
    if(ReadFlg == 0u)
    {
        ResetRawValue = pBootParams->safety_abort_alarm; //PRQA S 0660,0662
        ReadFlg = 1;
    }

    /* the reset reason is cleared once it has been read out to avoid multiple reset reasons. */
    // u32RegValue = REG_READ32(GLB_AON_SAFETY_RST_CTRL_ADDR32());
    // u32RegValue |= SAFETY_RST_CTRL_ABORT_CLR_MASK_U32;
    // REG_WRITE32(GLB_AON_SAFETY_RST_CTRL_ADDR32(), u32RegValue);

    return (Mcu_RawResetType) ResetRawValue;
}

/**
* @brief            This function returns the reset reason.
* @details          This routine returns the Reset reason that is read from the hardware.
*                   Called by:
*                       - Mcu_GetResetReason().
*
* @param[in]        None
*
* @return           void
*
*/
Mcu_ResetType Mcu_Ipw_GetResetReason(void)
{
    Mcu_ResetType eResetReason = MCU_POWER_ON_RESET;
    Mcu_RawResetType RawResetReason = 0U;
    uint32 u32NumberOfFlags = 0U;
    uint8 u8Idx;

    RawResetReason = Mcu_Ipw_GetResetRawValue();
    if(RawResetReason != 0U)
    {
        for (u8Idx = 0U; u8Idx < MCU_RESET_STATUS_NUMBER; u8Idx++)
        {
            if ((RawResetReason & Mcu_ResetStatusMapTbl[u8Idx].Mcu_RawResetValMask) != 0U)
            {
                eResetReason = Mcu_ResetStatusMapTbl[u8Idx].Mcu_ResetReason;
                u32NumberOfFlags++;
            }

            /*
                MCU_MULTIPLE_RESET_REASON returned if more than one reset reason
                in this case use function Mcu_GetRawValue to determine.
            */
            if (u32NumberOfFlags >= (uint32)2)
            {
                eResetReason = MCU_MULTIPLE_RESET_REASON;
                break;
            }
        }
    }
    else
    {

        eResetReason = MCU_POWER_ON_RESET;
    }

    return (Mcu_ResetType) eResetReason;
}



#if (MCU_GET_RAM_STATE_API == STD_ON)
/**
* @brief            This function returns the RAM status.
* @details          This function check ECC status of RAM area.
*                   Called by:
*                       - Mcu_GetRamState().
*
* @param[in]        None
*
* @return           void
*
*/
Mcu_RamStateType Mcu_Ipw_GetRamState(void)
{
    Mcu_RamStateType eRamState;
    uint32 u32RegValue = 0U;

    /* check OCM status */
    u32RegValue = REG_READ32(GLB_OCM_ADDR32());

    if((u32RegValue & OCM_RAM_INIT_MASK_U32) != 0U)
    {
        eRamState = MCU_RAMSTATE_VALID;
    }
    else
    {
        eRamState = MCU_RAMSTATE_INVALID;
    }
    return (Mcu_RamStateType) eRamState;
}
#endif /* (MCU_GET_RAM_STATE_API == STD_ON) */

#define MCU_STOP_SEC_CODE
/**
* @violates @ref Mcu_IPW_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
* @violates @ref Mcu_IPW_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor
*                            statements and comments before '#include'
*/
#include "Mcu_MemMap.h"


#ifdef __cplusplus
}
#endif

/** @} */
