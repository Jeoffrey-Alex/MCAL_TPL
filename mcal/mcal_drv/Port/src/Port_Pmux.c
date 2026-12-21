/**
*   @file    Port_Pmux.c
*
*   @version 1.0.1
*
*   @brief   AUTOSAR Port - PMUX Low level driver implementation.
*   @details Implementation of the PMUX low level driver.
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
#ifdef __cplusplus
extern "C" {
#endif


/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Reg_eSys_Pmux.h"
#include "Port_Pmux.h"
#include "StdRegMacros.h"
#include "SchM_Port.h"

/*=================================================================================================
                               SOURCE FILE VERSION INFORMATION
=================================================================================================*/
/*
* @brief Parameters that shall be published within the driver header file and also in the
* module's description file
*/
#define PORT_PMUX_VENDOR_ID_C                     212
/* @violates @ref Port_Siul2_C_REF_3 Violates MISRA 2004 Required Rule 1.4 */
#define PORT_PMUX_AR_RELEASE_MAJOR_VERSION_C      4
/* @violates @ref Port_Siul2_C_REF_3 Violates MISRA 2004 Required Rule 1.4 */
#define PORT_PMUX_AR_RELEASE_MINOR_VERSION_C      4
/* @violates @ref Port_Siul2_C_REF_3 Violates MISRA 2004 Required Rule 1.4 */
#define PORT_PMUX_AR_RELEASE_REVISION_VERSION_C   0
#define PORT_PMUX_SW_MAJOR_VERSION_C              1
#define PORT_PMUX_SW_MINOR_VERSION_C              0
#define PORT_PMUX_SW_PATCH_VERSION_C              1

/*=================================================================================================
*                                      FILE VERSION CHECKS
=================================================================================================*/

/* Check if Port_Pmux.c and Reg_eSys_Pmux.h are of the same vendor */
#if (PORT_PMUX_VENDOR_ID_C != REG_ESYS_PMUX_VENDOR_ID_H)
    #error "Port_Pmux.c and Reg_eSys_Pmux.h have different vendor ids"
#endif
/* Check if Port_Pmux.c and Reg_eSys_Pmux.h are of the same Autosar version */
#if ((PORT_PMUX_AR_RELEASE_MAJOR_VERSION_C    != REG_ESYS_PMUX_AR_RELEASE_MAJOR_VERSION_H) || \
     (PORT_PMUX_AR_RELEASE_MINOR_VERSION_C    != REG_ESYS_PMUX_AR_RELEASE_MINOR_VERSION_H) || \
     (PORT_PMUX_AR_RELEASE_REVISION_VERSION_C != REG_ESYS_PMUX_AR_RELEASE_REVISION_VERSION_H) \
    )
    #error "AutoSar Version Numbers of Port_Pmux.c and Reg_eSys_Pmux.h are different"
#endif
/* Check if Port_Pmux.c and Reg_eSys_Pmux.h are of the same software version */
#if ((PORT_PMUX_SW_MAJOR_VERSION_C != REG_ESYS_PMUX_SW_MAJOR_VERSION_H) || \
     (PORT_PMUX_SW_MINOR_VERSION_C != REG_ESYS_PMUX_SW_MINOR_VERSION_H) || \
     (PORT_PMUX_SW_PATCH_VERSION_C != REG_ESYS_PMUX_SW_PATCH_VERSION_H)    \
    )
    #error "Software Version Numbers of Port_Pmux.c and Reg_eSys_Pmux.h are different"
#endif
/* Check if Port_Pmux.c and Port_Pmux.h are of the same vendor */
#if (PORT_PMUX_VENDOR_ID_C != PORT_PMUX_VENDOR_ID_H)
    #error "Port_Pmux.c and Port_Pmux.h have different vendor ids"
#endif
/* Check if Port_Pmux.c and Port_Pmux.h are of the same Autosar version */
#if ((PORT_PMUX_AR_RELEASE_MAJOR_VERSION_C    != PORT_PMUX_AR_RELEASE_MAJOR_VERSION_H) || \
     (PORT_PMUX_AR_RELEASE_MINOR_VERSION_C    != PORT_PMUX_AR_RELEASE_MINOR_VERSION_H) || \
     (PORT_PMUX_AR_RELEASE_REVISION_VERSION_C != PORT_PMUX_AR_RELEASE_REVISION_VERSION_H) \
    )
    #error "AutoSar Version Numbers of Port_Pmux.c and Port_Pmux.h are different"
#endif
/* Check if Port_Pmux.c and Port_Pmux.h are of the same software version */
#if ((PORT_PMUX_SW_MAJOR_VERSION_C != PORT_PMUX_SW_MAJOR_VERSION_H) || \
     (PORT_PMUX_SW_MINOR_VERSION_C != PORT_PMUX_SW_MINOR_VERSION_H) || \
     (PORT_PMUX_SW_PATCH_VERSION_C != PORT_PMUX_SW_PATCH_VERSION_H)    \
    )
    #error "Software Version Numbers of Port_Pmux.c and Port_Pmux.h are different"
#endif

/* Check if Port_Pmux.c and StdRegMacros.h are of the same vendor */
#if (PORT_PMUX_VENDOR_ID_C != STDREGMACROS_VENDOR_ID)
    #error "Port_Pmux.c and StdRegMacros.h have different vendor ids"
#endif
/* Check if Port_Pmux.c and StdRegMacros.h are of the same Autosar version */
#if ((PORT_PMUX_AR_RELEASE_MAJOR_VERSION_C    != STDREGMACROS_AR_RELEASE_MAJOR_VERSION) || \
     (PORT_PMUX_AR_RELEASE_MINOR_VERSION_C    != STDREGMACROS_AR_RELEASE_MINOR_VERSION) || \
     (PORT_PMUX_AR_RELEASE_REVISION_VERSION_C != STDREGMACROS_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Port_Pmux.c and StdRegMacros.h are different"
#endif


/**
* @brief Port Pin description data
*       bit 0-7:    pin 0~31;
*       bit 8-15:   port 1~3;
*       bit 16-27:  pin register group offset;
*       bit 28-31:  pin register group 1~6
*
*/
#define PORT_PIN_DESC_PIN_MASK_U32                  (0x000000FFU)
#define PORT_PIN_DESC_PORT_MASK_U32                 (0x0000FF00U)
#define PORT_PIN_DESC_PIN_REG_OFFSET_MASK_U32       (0x0FFF0000U)
#define PORT_PIN_DESC_PIN_REG_GROUP_MASK_U32        (0xF0000000U)

/*=================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
=================================================================================================*/
typedef struct
{
	uint32 PadCfgVdetAddr;
	uint32 PadRoVdetAddr;
	uint32 PadPinCtrlAddr;
}Pad_PinVoltAddr;

/*=================================================================================================
*                                       LOCAL MACROS
=================================================================================================*/


/*=================================================================================================
*                                      LOCAL CONSTANTS
=================================================================================================*/
#define PORT_START_SEC_CONST_32
/*
* @violates @ref PORT_PMUX_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref PORT_PMUX_REF_2 Precautions shall be taken in order to prevent
*/
#include "Port_MemMap.h"

/**
* @brief        Gpio X base address
*/
static const uint32 Port_GpioBaseAddr[3] = {AXERA_GPIO_1_BASEADDR, AXERA_GPIO_2_BASEADDR, AXERA_GPIO_3_BASEADDR};

/**
* @brief        pin register group X base address
*/
static const uint32 Port_PinRegBaseAddr[6] = {AXERA_PIN_REG_G1_BASEADDR, AXERA_PIN_REG_G2_BASEADDR, AXERA_PIN_REG_G3_BASEADDR, \
                                                AXERA_PIN_REG_G4_BASEADDR, AXERA_PIN_REG_G5_BASEADDR, AXERA_PIN_REG_G6_BASEADDR};

/**
* @brief        pinpad voltage control register address
*/
static const Pad_PinVoltAddr PinVoltAddr[4] = {
    {PINPAD_CFG_VDET_G2_ADDR, PINPAD_RO_VDET_G2_ADDR, PINPAD_PIN_CTRL_G2_ADDR},
    {PINPAD_CFG_VDET_G3_ADDR, PINPAD_RO_VDET_G3_ADDR, PINPAD_PIN_CTRL_G3_ADDR},
    {PINPAD_CFG_VDET_G5_ADDR, PINPAD_RO_VDET_G5_ADDR, PINPAD_PIN_CTRL_G5_ADDR},
    {PINPAD_CFG_VDET_G6_ADDR, PINPAD_RO_VDET_G6_ADDR, PINPAD_PIN_CTRL_G6_ADDR}
};

#define PORT_STOP_SEC_CONST_32
/*
* @violates @ref PORT_PMUX_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref PORT_PMUX_REF_2 Precautions shall be taken in order to prevent
*/
#include "Port_MemMap.h"
/*=================================================================================================
*                                      LOCAL VARIABLES
=================================================================================================*/


/*=================================================================================================
*                                      GLOBAL CONSTANTS
=================================================================================================*/


/*=================================================================================================
                                       GLOBAL VARIABLES
=================================================================================================*/


/*=================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
=================================================================================================*/


/*=================================================================================================
                                       LOCAL FUNCTIONS
=================================================================================================*/
#define PORT_START_SEC_CODE
/**
* @violates @ref Port_PMUX_REF_1 Violates MISRA 2004 Advisory Rule 19.1
* @violates @ref Port_PMUX_REF_2 Violates MISRA 2004 Required Rule 19.15
*/
#include "Port_MemMap.h"

static inline uint32 Port_GetPortFuncRegAddr(const uint32* pPinDesc, Port_PinType PinId)
{
    uint8 PortIndex;
    uint8 PinIndex;
    uint32 PortFuncRegAddr;

    PortIndex = (uint8)((pPinDesc[PinId] & PORT_PIN_DESC_PORT_MASK_U32) >> 8);
    PinIndex = (uint8)(pPinDesc[PinId] & PORT_PIN_DESC_PIN_MASK_U32);
    PortFuncRegAddr = Port_GpioBaseAddr[PortIndex] + 0x04U + (0x04U * (uint32)PinIndex);

    return PortFuncRegAddr;
}

static inline uint32 Port_GetPinRegAddr(const uint32* pPinDesc, Port_PinType PinId)
{
    uint8 PinGrpIndex;
    uint32 PinGrpOffset;
    uint32 PinRegAddr;

    PinGrpIndex = (uint8)((pPinDesc[PinId] & PORT_PIN_DESC_PIN_REG_GROUP_MASK_U32) >> 28);
    PinGrpOffset = (uint32)((pPinDesc[PinId] & PORT_PIN_DESC_PIN_REG_OFFSET_MASK_U32) >> 16);
    PinRegAddr = Port_PinRegBaseAddr[PinGrpIndex] + PinGrpOffset;

    return PinRegAddr;
}

/**
* @brief        Initializes the Pmux IP Driver
* @details      The function Port_Pmux_Init will initialize ALL ports and port pins with the
*               configuration set pointed to by the parameter pConfigPtr.
*
* @param[in]    pConfigPtr  A pointer to the structure which contains initialization parameters
*
* @return none
*
* @pre    none
* @post   No function of the driver is executed without the initialisation of the module.
*
*
*/
void Port_Pmux_Init(const Port_ConfigType *pConfigPtr)
{
    uint8 i;
    const uint32* pPinDescription;
    const Pad_ConfigType* pPadCfg;
    uint32 PortFuncRegAddr;
    uint32 PinRegAddr;
    uint32 PortFuncReVal;
    uint32 PinRegVal;

    /* GPIO1/2/3 rst prst */
    //REG_BIT_SET32(WRAP_CK_RST_SW_RST_2_CLR_ADDR32(),(BIT13 | BIT14 | BIT15  | BIT16 | BIT17 | BIT18));
    /* Enable GPIO1/2/3 pclk clk */
    //REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_2_SET_ADDR32(),(BIT3 | BIT4 | BIT5  | BIT6 | BIT7 | BIT8));

    /* set group voltage mode */
	for (i = 0U; i < 4U; i++)
    {
		if (REG_READ32(PinVoltAddr[i].PadCfgVdetAddr) == 0U)
        {
            REG_WRITE32(PinVoltAddr[i].PadCfgVdetAddr,0x01U);
        }

		PortFuncReVal = REG_READ32(PinVoltAddr[i].PadPinCtrlAddr);
		if (REG_READ32(PinVoltAddr[i].PadRoVdetAddr) == 0U)  /* 1.8V */
        {
            PortFuncReVal |= PINPAD_PIN_CTRL_MS12_MASK_U32;
        }
        else
        {
            PortFuncReVal &= ~PINPAD_PIN_CTRL_MS12_MASK_U32;
        }
        REG_WRITE32(PinVoltAddr[i].PadPinCtrlAddr, PortFuncReVal);
    }

    pPinDescription = pConfigPtr->pPadDescr;
    pPadCfg = pConfigPtr->pPadConfig;
    for(i = 0; i < PORT_MAX_PADS; i++)
    {
        PortFuncRegAddr = Port_GetPortFuncRegAddr(pPinDescription, pPadCfg[i].PinId);
        PinRegAddr = Port_GetPinRegAddr(pPinDescription, pPadCfg[i].PinId);

        PortFuncReVal = REG_READ32(PortFuncRegAddr);
        PinRegVal = REG_READ32(PinRegAddr);
        /* set pin Direction */
        if(PORT_PIN_OUT == pPadCfg[i].PinDirection)
        {
            PortFuncReVal |= GPIO_PORTAn_FUNC_DDR_BIT_MASK;
        }
        else
        {
            PortFuncReVal &= (~GPIO_PORTAn_FUNC_DDR_BIT_MASK);
        }

        /* set pin initial outupt level */
        if(PORT_PIN_LEVEL_HIGH == pPadCfg[i].PinLevel)
        {
            PortFuncReVal |= GPIO_PORTAn_FUNC_DR_BIT_MASK;
        }
        else
        {
            PortFuncReVal &= ~GPIO_PORTAn_FUNC_DR_BIT_MASK;
        }

        /* set pin input pull state */
        PinRegVal &= ~GPIO_PIN_PU_PD_MASK_U32;
        if((pPinDescription[pPadCfg[i].PinId] & PORT_PIN_DESC_PIN_REG_GROUP_MASK_U32) != 0U)
        {
            if(PORT_PIN_IN_NO_PULL != pPadCfg[i].PinInputPull)
            {
                PinRegVal |=  (((uint32)pPadCfg[i].PinInputPull) << 6);
            }
        }
        else
        {
            if(PORT_PIN_IN_NO_PULL != pPadCfg[i].PinInputPull)
            {
                PinRegVal |= BIT6;

                if(PORT_PIN_IN_PULL_UP == pPadCfg[i].PinInputPull)
                {
                    PinRegVal |= BIT7;
                }
            }
        }

        /* set pin mode */
        PinRegVal &= ~GPIO_PIN_FUNC_SEL_MASK_U32;
        PinRegVal |=  (((uint32)pPadCfg[i].pinMode) << 16);

        /* set pin drive strength */
        PinRegVal &= ~GPIO_PIN_DRIVE_STRENGTH_MASK_U32;
        PinRegVal |=  ((uint32)pPadCfg[i].DriverStrength);

        /* set schmit filter state */
        if((boolean)TRUE == pPadCfg[i].SchmitEnable)
        {
            PinRegVal |= GPIO_PIN_SCHMIT_MASK_U32;
        }
        else
        {
            PinRegVal &= ~GPIO_PIN_SCHMIT_MASK_U32;
        }

        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        if((boolean)TRUE == pPadCfg[i].EnPinInt)
        {
            PortFuncReVal |= GPIO_PORTAn_FUNC_INT_EN_MASK;
            /* set pin interrupt type*/
            if(PORT_PIN_EDGE_INTERRUPT == pPadCfg[i].IntType)
            {
                PortFuncReVal |= GPIO_PORTAn_FUNC_INT_TYPE_MASK;

                /* set pin interrupt edge */
                if(PORT_PIN_BOTH_EDGE == pPadCfg[i].IntEdge)
                {
                    PortFuncReVal |= GPIO_PORTAn_FUNC_INT_BOTHEDGE_MASK;
                }
                else
                {
                    PortFuncReVal &= ~GPIO_PORTAn_FUNC_INT_BOTHEDGE_MASK;

                    /* set pin interrupt Polarity */
                    if(PORT_PIN_RISING_EDGE_OR_HIGH_LEVEL == pPadCfg[i].IntPolarity)
                    {
                        PortFuncReVal |= GPIO_PORTAn_FUNC_INT_POL_MASK;
                    }
                    else
                    {
                        PortFuncReVal &= ~GPIO_PORTAn_FUNC_INT_POL_MASK;
                    }
                }
            }
            else
            {
                PortFuncReVal &= ~GPIO_PORTAn_FUNC_INT_TYPE_MASK;

                /* set pin interrupt Polarity */
                if(PORT_PIN_RISING_EDGE_OR_HIGH_LEVEL == pPadCfg[i].IntPolarity)
                {
                    PortFuncReVal |= GPIO_PORTAn_FUNC_INT_POL_MASK;
                }
                else
                {
                    PortFuncReVal &= ~GPIO_PORTAn_FUNC_INT_POL_MASK;
                }
            }

            if((boolean)TRUE == pPadCfg[i].EnIntDbc)
            {
                PortFuncReVal |= GPIO_PORTAn_FUNC_INT_DEBOUNCE_MASK;
            }
            else
            {
                PortFuncReVal &= ~GPIO_PORTAn_FUNC_INT_DEBOUNCE_MASK;
            }
        }
        else
        {
            PortFuncReVal &= ~GPIO_PORTAn_FUNC_INT_EN_MASK;
        }
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */

        REG_WRITE32(PortFuncRegAddr, PortFuncReVal);
        REG_WRITE32(PinRegAddr, PinRegVal);

    }

    return;
}


#if (STD_ON == PORT_SET_PIN_DIRECTION_API) || (STD_ON == PORT_SET_PIN_MODE_API)
/**
* @brief   Sets the port pin direction
* @details Sets the pin direction at runtime, changing it only if the pin is configurated as
*          changeable.
*
* @param[in]     PinIndex      Pin ID number
* @param[in]     eDirection      Port Pin direction
* @param[in]     pConfigPtr      A pointer to the structure which contains initialization parameters
*
* @return Error code after execution
* @retval 0   No error occured
* @retval 1   Pin direction cannot be changed
*
* @pre Port_Init must have been called
* @post none
*
*
*/
Std_ReturnType Port_Pmux_SetPinDirection(Port_PinType PinIndex, Port_PinDirectionType eDirection, const Port_ConfigType *pConfigPtr)
{
    const uint32* pPinDescription;
    uint32 PortFuncRegAddr;
    uint32 PortFuncReVal;


    pPinDescription = pConfigPtr->pPadDescr;
    PortFuncRegAddr = Port_GetPortFuncRegAddr(pPinDescription, PinIndex);

    SchM_Enter_Port_PORT_EXCLUSIVE_AREA_00();
    PortFuncReVal = REG_READ32(PortFuncRegAddr);
    /* set pin Direction */
    if(PORT_PIN_OUT == eDirection)
    {
        PortFuncReVal |= GPIO_PORTAn_FUNC_DDR_BIT_MASK;
    }
    else
    {
        PortFuncReVal &= ~GPIO_PORTAn_FUNC_DDR_BIT_MASK;
    }
    REG_WRITE32(PortFuncRegAddr, PortFuncReVal);
    SchM_Exit_Port_PORT_EXCLUSIVE_AREA_00();

    return E_OK;
}
#endif


#if (STD_ON == PORT_SET_PIN_MODE_API)
/**
* @brief   Sets the port pin mode.
* @details The function will set the port pin mode of the referenced pin during runtime
*
* @param[in] PinIndex       Pin ID number.
* @param[in] PinMode        New Port Pin mode to be set on port pin.
* @param[in] pConfigPtr     Pointer to the initialization data structure
*
* @return Error code after execution
* @retval 0   No error occured
* @retval PORT_E_MODE_UNCHANGEABLE   Pin mode cannot be changed
* @retval PORT_E_PARAM_INVALID_MODE  Invalid mode
*
* @pre Port_Init must have been called
* @post none
*
*/
void Port_Pmux_SetPinMode(Port_PinType PinIndex, Port_PinModeType PinMode, const Port_ConfigType *pConfigPtr)
{
    const uint32* pPinDescription;
    uint32 PinRegAddr;
    uint32 PinRegVal;

    pPinDescription = pConfigPtr->pPadDescr;
    PinRegAddr = Port_GetPinRegAddr(pPinDescription, PinIndex);
    SchM_Enter_Port_PORT_EXCLUSIVE_AREA_01();
    PinRegVal = REG_READ32(PinRegAddr);

    PinRegVal &= ~GPIO_PIN_FUNC_SEL_MASK_U32;
    PinRegVal |=  (((uint32)PinMode) << 16);
    REG_WRITE32(PinRegAddr, PinRegVal);
    SchM_Exit_Port_PORT_EXCLUSIVE_AREA_01();

    return;
}
#endif /* (STD_ON == PORT_SET_PIN_MODE_API) */


/**
* @brief   Refreshes port direction.
* @details This service shall refresh the direction of all configured ports to the configured
*          direction. The PORT driver shall exclude from refreshing those port pins that are
*          configured as pin direction changeable during runtime.
*
* @param[in]     numPins    Number of pins to be refreshed
* @return none
*
* @pre Port_Init must have been called
* @post none
*
*/
void Port_Pmux_RefreshPortDirection(const Port_ConfigType *pConfigPtr)
{
     uint8 i;
    const uint32* pPinDescription;
    const Pad_ConfigType* pPadCfg;
    uint32 PortFuncRegAddr;
    uint32 PortFuncReVal;

    pPinDescription = pConfigPtr->pPadDescr;
    pPadCfg = pConfigPtr->pPadConfig;
    for(i = 0; i < PORT_MAX_PADS; i++)
    {
        PortFuncRegAddr = Port_GetPortFuncRegAddr(pPinDescription, pPadCfg[i].PinId);
        SchM_Enter_Port_PORT_EXCLUSIVE_AREA_00();
        PortFuncReVal = REG_READ32(PortFuncRegAddr);
        /* set pin Direction */
        if(PORT_PIN_OUT == pPadCfg[i].PinDirection)
        {
            PortFuncReVal |= GPIO_PORTAn_FUNC_DDR_BIT_MASK;
        }
        else
        {
            PortFuncReVal &= (~GPIO_PORTAn_FUNC_DDR_BIT_MASK);
        }

        REG_WRITE32(PortFuncRegAddr, PortFuncReVal);
        SchM_Exit_Port_PORT_EXCLUSIVE_AREA_00();

    }

    return;
}

#define PORT_STOP_SEC_CODE
/**
* @violates @ref Port_PMUX_REF_1 Violates MISRA 2004 Advisory Rule 19.1, only preprocessor
* statements and comments before '#include'
* @violates @ref Port_PMUX_REF_2 Violates MISRA 2004 Advisory Rule 19.15, Repeated include
* file MemMap.h
*/
#include "Port_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
