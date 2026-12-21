/**
*   @file    Wdg_Wdt.c
*
*   @version 1.0.0
*   @brief   AUTOSAR Wdg - Watchdog Timer (WDT) functions
*   @details Contains functions for accessing WDT from the WDG driver perspective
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
* @file           Wdg_Wdt.c
*/

#include "Wdg_Ipw_Types.h"
#include "Wdg_Wdt.h"
#include "Reg_eSys_wwdt.h"
#include "StdRegMacros.h"
#include "SchM_Wdg.h"

/*==================================================================================================
*                                       SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Wdg_Wdt.c
*/
#define WDG_WDT_VENDOR_ID_C                     212
/** @violates @ref Wdg_Wdt_c_REF_3 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure
 *  that 31 character significance and case sensitivity are supported for external identifiers. */
#define WDG_WDT_AR_RELEASE_MAJOR_VERSION_C      4
/** @violates @ref Wdg_Wdt_c_REF_3 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure
 *  that 31 character significance and case sensitivity are supported for external identifiers. */
#define WDG_WDT_AR_RELEASE_MINOR_VERSION_C      4
/** @violates @ref Wdg_Wdt_c_REF_3 MISRA 2004 Rule 1.4, The compiler/linker shall be checked to ensure
 *  that 31 character significance and case sensitivity are supported for external identifiers. */
#define WDG_WDT_AR_RELEASE_REVISION_VERSION_C   0
#define WDG_WDT_SW_MAJOR_VERSION_C              1
#define WDG_WDT_SW_MINOR_VERSION_C              0
#define WDG_WDT_SW_PATCH_VERSION_C              1
/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Wdg_Wdt header file are of the same vendor */
#if (WDG_WDT_VENDOR_ID_C != WDG_WDT_VENDOR_ID)
    #error "Wdg_Wdt.c and Wdg_Wdt.h have different vendor ids"
#endif
/* Check if current file and Wdg_Wdt header file are of the same Autosar version */
#if ((WDG_WDT_AR_RELEASE_MAJOR_VERSION_C    != WDG_WDT_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_WDT_AR_RELEASE_MINOR_VERSION_C    != WDG_WDT_AR_RELEASE_MINOR_VERSION) || \
     (WDG_WDT_AR_RELEASE_REVISION_VERSION_C != WDG_WDT_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Wdg_Wdt.c and Wdg_Wdt.h are different"
#endif
/* Check if current file and WDT header file are of the same Software version */
#if ((WDG_WDT_SW_MAJOR_VERSION_C != WDG_WDT_SW_MAJOR_VERSION) || \
     (WDG_WDT_SW_MINOR_VERSION_C != WDG_WDT_SW_MINOR_VERSION) || \
     (WDG_WDT_SW_PATCH_VERSION_C != WDG_WDT_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Wdg_Wdt.c and Wdg_Wdt.h are different"
#endif


/* Check if current file and WDT register header file are of the same vendor */
#if (WDG_WDT_VENDOR_ID_C != REG_ESYS_WWDT_VENDOR_ID)
    #error "Wdg_Wdt.c and Reg_eSys_wwdt.h have different vendor ids"
#endif

/* Check if source file and WDT register header file are of the same Autosar version */
#if ((WDG_WDT_AR_RELEASE_MAJOR_VERSION_C    != REG_ESYS_WWDT_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_WDT_AR_RELEASE_MINOR_VERSION_C    != REG_ESYS_WWDT_AR_RELEASE_MINOR_VERSION) || \
     (WDG_WDT_AR_RELEASE_REVISION_VERSION_C != REG_ESYS_WWDT_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Wdg_Wdt.c and Reg_eSys_wwdt.h are different"
#endif

/* Check if source file and WDT register header file are of the same Software version */
#if ((WDG_WDT_SW_MAJOR_VERSION_C != REG_ESYS_WWDT_SW_MAJOR_VERSION) || \
     (WDG_WDT_SW_MINOR_VERSION_C != REG_ESYS_WWDT_SW_MINOR_VERSION) || \
     (WDG_WDT_SW_PATCH_VERSION_C != REG_ESYS_WWDT_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Wdg_Wdt.c and Reg_eSys_wwdt.h are different"
#endif

/* Check if current file and Wdg_IPW_Types header file are of the same vendor */
#if (WDG_WDT_VENDOR_ID_C != WDG_IPW_TYPES_VENDOR_ID)
    #error "Wdg_Wdt.c and Wdg_IPW_Types.h have different vendor ids"
#endif

/* Check if source file and Wdg_IPW_Types header file are of the same Autosar version */
#if ((WDG_WDT_AR_RELEASE_MAJOR_VERSION_C    != WDG_IPW_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_WDT_AR_RELEASE_MINOR_VERSION_C    != WDG_IPW_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (WDG_WDT_AR_RELEASE_REVISION_VERSION_C != WDG_IPW_TYPES_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Wdg_Wdt.c and Wdg_IPW_Types.h are different"
#endif

/* Check if source file and Wdg_IPW_Types header file are of the same Software version */
#if ((WDG_WDT_SW_MAJOR_VERSION_C != WDG_IPW_TYPES_SW_MAJOR_VERSION) || \
     (WDG_WDT_SW_MINOR_VERSION_C != WDG_IPW_TYPES_SW_MINOR_VERSION) || \
     (WDG_WDT_SW_PATCH_VERSION_C != WDG_IPW_TYPES_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Wdg_Wdt.c and Wdg_IPW_Types.h are different"
#endif

/* Check if current file and StdRegMacros header file are of the same Autosar version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if ((WDG_WDT_AR_RELEASE_MAJOR_VERSION_C != STDREGMACROS_AR_RELEASE_MAJOR_VERSION) || \
         (WDG_WDT_AR_RELEASE_MINOR_VERSION_C != STDREGMACROS_AR_RELEASE_MINOR_VERSION)    \
        )
        #error "AutoSar Version Numbers of Wdg_Wdt.c and StdRegMacros.h are different"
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
#define WDG_START_SEC_CONST_32
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_Wdt_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before '#include'
* @violates @ref Wdg_Wdt_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"

const uint32 WWDT_BASE_ADDR32[WDG_NO_OF_INSTANCES] =
{
    AXERA_WWDT_4_BASEADDR,
    AXERA_WWDT_5_BASEADDR
};

#define WDG_STOP_SEC_CONST_32
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_Wdt_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before '#include'
* @violates @ref Wdg_Wdt_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"



/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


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
* @violates @ref Wdg_Wdt_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before '#include'
* @violates @ref Wdg_Wdt_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
/**
*   @brief   This function enable the clock of WDG module.
*
*   @param[in]      Wdg_Instance        Harwdware SWT instance.
*
*/
void Wdg_Wdt_ClockEnable(const Wdg_IPW_InstanceType Wdg_Instance)
{
    if(Wdg_Instance == WDG_IPW_INSTANCE0)
    {
        /* wwdt4 clk enable*/
        REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_CLR_ADDR32(), SW_RST_3_CLR_WWDT4_SW_PRST_CLR_MASK_U32 | SW_RST_3_CLR_WWDT4_SW_TRST_CLR_MASK_U32);
        REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_3_SET_ADDR32(), CLK_G_EB_3_SET_PCLK_SAFE_WWDT4_EB_SET_MASK_U32 | CLK_G_EB_3_SET_TCLK_SAFE_WWDT4_EB_SET_MASK_U32);
    }
    else if(Wdg_Instance == WDG_IPW_INSTANCE1)
    {
        /*  wwdt5 clk enable*/
        REG_BIT_SET32(WRAP_CK_RST_SW_RST_3_CLR_ADDR32(), SW_RST_3_CLR_WWDT5_SW_PRST_CLR_MASK_U32 | SW_RST_3_CLR_WWDT5_SW_TRST_CLR_MASK_U32);
        REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_3_SET_ADDR32(), CLK_G_EB_3_SET_PCLK_SAFE_WWDT5_EB_SET_MASK_U32 | CLK_G_EB_3_SET_TCLK_SAFE_WWDT5_EB_SET_MASK_U32);
    }
}

/**
*   @brief   This function initializes the hardware of WDG module.
*   @details Sets up the values such as timeout value
*
*   @param[in]      Swt_pConfigPtr      Pointer to configuration set.
*   @param[in]      Wdg_Instance        Harwdware SWT instance.
*
*   @return uint32      The value in ticks that need to be set up for the timer
*
*/
uint32 Wdg_Wdt_Init(const Wdg_Wdt_ConfigType *Wdt_pConfigPtr, const Wdg_IPW_InstanceType Wdg_Instance)
{
    uint32 RetVal = 0;

    if((uint8)Wdg_Instance < WDG_NO_OF_INSTANCES)
    {
        SchM_Enter_Wdg_WDG_EXCLUSIVE_AREA_06();
        /* Disable watchdog */
        REG_BIT_CLEAR32(WWDT_EN_ADDR32(Wdg_Instance), WWDT_WDG_ENABLED_U32);

        SchM_Exit_Wdg_WDG_EXCLUSIVE_AREA_06();

        /* Set Timer-out register */
        REG_WRITE16(WWDT_TORR_ADDR32(Wdg_Instance), (uint16)(Wdt_pConfigPtr->Wdt_u32Timeout >> 16U));
        /* Write 1 to TORR Start register. */
        REG_BIT_SET32(WWDT_TORR_START_ADDR32(Wdg_Instance), WWDT_WDG_TOR_START_SET_U32);
        /* Following write 0 to TORR Start register. */
        REG_BIT_CLEAR32(WWDT_TORR_START_ADDR32(Wdg_Instance), WWDT_WDG_TOR_START_SET_U32);

        /* Set Window register */
        REG_WRITE32(WWDT_WINDOW_MIN_ADDR32(Wdg_Instance), 0UL);
        REG_WRITE32(WWDT_WINDOW_MAX_ADDR32(Wdg_Instance), Wdt_pConfigPtr->Wdt_u32Window);

        /* Wdg window enabled */
        if ((Wdt_pConfigPtr->Wdt_u32Config & WDG_TRIGGER_MODE_WINDOW_U32) != 0UL)
        {
            REG_BIT_SET32(WWDT_WINDOW_EN_ADDR32(Wdg_Instance), WWDT_WDG_WINDOW_ENABLED_U32);
            RetVal = (uint32)((Wdt_pConfigPtr->Wdt_u32Timeout | 0x0000ffffUL) - ((Wdt_pConfigPtr->Wdt_u32Window)>>1));
        }
        else
        {
            REG_BIT_CLEAR32(WWDT_WINDOW_EN_ADDR32(Wdg_Instance), WWDT_WDG_WINDOW_ENABLED_U32);
            RetVal = (uint32)((Wdt_pConfigPtr->Wdt_u32Timeout | 0x0000ffffUL)>>1);
        }

        /* Wdg interrupt enabled */
        if ((Wdt_pConfigPtr->Wdt_u32Config & WDG_INTERRUPT_ENABLE_U32) != 0UL)
        {
            REG_BIT_SET32(WWDT_INT_EN_ADDR32(Wdg_Instance), WWDT_WDG_ENABLE_INTERRUPT_U32);
        }
        else
        {
            REG_BIT_CLEAR32(WWDT_INT_EN_ADDR32(Wdg_Instance), WWDT_WDG_ENABLE_INTERRUPT_U32);
        }

        /* Wdg enabled */
        if ((Wdt_pConfigPtr->Wdt_u32Config & WDG_ENABLED_U32) != 0UL)
        {
            REG_BIT_SET32(WWDT_EN_SET_ADDR32(Wdg_Instance), WWDT_WDG_ENABLED_U32);
        }
        else
        {
            REG_BIT_SET32(WWDT_EN_CLR_ADDR32(Wdg_Instance), WWDT_WDG_ENABLED_U32);
        }

        /* abort enable  */
        if(WDG_IPW_INSTANCE0 == Wdg_Instance)
        {
            REG_BIT_SET32((AXERA_GLB_AON_BASEADDR + (uint32)0x10UL), BIT10);
        }
        else
        {
            REG_BIT_SET32((AXERA_GLB_AON_BASEADDR + (uint32)0x10UL), BIT11);
        }
    }
    return RetVal;
}

/**
*   @brief   This function triggers the watchdog hardware.
*   @details Writes the trigger sequence on the hardware
*
*   @param[in]      Wdg_Instance   Harwdware SWT instance.
*
*
*   @return void
*
*   @pre The Wdg module's environment shall make sure that the Wdg module has
*      been initialized before the Wdg_Trigger routine is called (Req: WDG104)
*
*/
void Wdg_Wdt_Trigger(const Wdg_IPW_InstanceType Wdg_Instance)
{
    if((uint8)Wdg_Instance < WDG_NO_OF_INSTANCES)
    {
        SchM_Enter_Wdg_WDG_EXCLUSIVE_AREA_07();

        REG_WRITE32(WWDT_KICK_ADDR32(Wdg_Instance), WWDT_FIXED_SERVICE_SEQ1_U32);

        REG_WRITE32(WWDT_KICK_ADDR32(Wdg_Instance), WWDT_FIXED_SERVICE_SEQ2_U32);

        SchM_Exit_Wdg_WDG_EXCLUSIVE_AREA_07();
    }
}

/**
*   @brief   The function checks the consistence between the configuration and the hardware.
*   @details Verifies if the given configuration set is within hardware limits
*
*   @param[in]          Swt_pConfigPtr      Pointer to configuration set.
*   @param[in]          Wdg_Instance        Harwdware SWT instance.
*
*   @return             Std_ReturnType
*   @retval E_OK        The mode switch has been executed completely and successfully
*   @retval E_NOT_OK    The mode switch has encounter errors
*
*/
Std_ReturnType Wdg_Wdt_CheckHwSettings(const Wdg_Wdt_ConfigType *Wdt_pConfigPtr, const Wdg_IPW_InstanceType Wdg_Instance)
{
    Std_ReturnType response = (Std_ReturnType)E_OK;

    if (NULL_PTR == Wdt_pConfigPtr)
    {
        response = (Std_ReturnType)E_NOT_OK;
    }
    else
    {
        if (Wdt_pConfigPtr->Wdt_u32Timeout < WWDT_MIN_VALUE_TIMEOUT_U32)
        {
            response = (Std_ReturnType)E_NOT_OK;
        }
        else
        {
            if (Wdt_pConfigPtr->Wdt_u32Timeout < Wdt_pConfigPtr->Wdt_u32Window)
            {
                response = (Std_ReturnType)E_NOT_OK;
            }
        }
    }

    return (response);
}


#ifdef WDG_ROM
#define WDG_STOP_SEC_CODE
#else
#define WDG_STOP_SEC_RAMCODE
#endif
/**
* @brief Include Memory mapping specification
* @violates @ref Wdg_Wdt_c_REF_1 MISRA 2004 Required Rule 19.1 , only preprocessor statements
*                and comments before '#include'
* @violates @ref Wdg_Wdt_c_REF_2 MISRA 2004 Required Rule 19.15 precautions to prevent the contents
*                of a header file being included twice
*/
#include "Wdg_MemMap.h"

#ifdef __cplusplus
}
#endif
