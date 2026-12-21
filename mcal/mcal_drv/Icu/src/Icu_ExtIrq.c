/**
*	  @file			   Icu_ExtIrq.c
*	  @version 1.0.0
*
*	  @brief   AUTOSAR Icu - ExtIrq source file support for ICU driver.
*	  @details ExtIrq source file, containing the variables and functions that are exported by the ExtIrq driver.
*
*	  *		@addtogroup ICU_MODULE
*	  @{
*/
/*==================================================================================================
*	  Project			  : AUTOSAR 4.4 MCAL
*	  Platform			  : M57
*	  Peripheral		  : External Irq
*	  Dependencies		  : none
*
*	  Autosar ConfVariant :
*	  SWVersion			  : 1.0.0
*
*     (c) Copyright 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*	  All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*										   INCLUDE FILES
*  1) system and project includes
*  2) needed interfaces from external units
*  3) internal and external interfaces from this unit
==================================================================================================*/
#include "Icu.h"
#include "Icu_Ipw_Irq.h"
#include "Icu_ExtIrq.h"
#include "Reg_eSys_Common.h"
#include "Reg_eSys_IcuGpio.h"
#include "SchM_Icu.h"


/*==================================================================================================
 *									SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define ICU_EXTIRQ_VENDOR_ID_C					 212
#define ICU_EXTIRQ_MODULE_ID_C					 122
#define ICU_EXTIRQ_AR_RELEASE_MAJOR_VERSION_C	 4
#define ICU_EXTIRQ_AR_RELEASE_MINOR_VERSION_C	 4
#define ICU_EXTIRQ_AR_RELEASE_REVISION_VERSION_C 0
#define ICU_EXTIRQ_SW_MAJOR_VERSION_C			 1
#define ICU_EXTIRQ_SW_MINOR_VERSION_C			 0
#define ICU_EXTIRQ_SW_PATCH_VERSION_C			 3


/*==================================================================================================
*										FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Icu.h file are of the same version */
#if (ICU_EXTIRQ_VENDOR_ID_C != ICU_VENDOR_ID)
    #error "Icu_ExtIrq.c and Icu.h have different vendor ids"
#endif
#if (ICU_EXTIRQ_MODULE_ID_C != ICU_MODULE_ID)
    #error "Icu_ExtIrq.c and Icu.h have different module ids"
#endif
#if ((ICU_EXTIRQ_AR_RELEASE_MAJOR_VERSION_C    != ICU_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_EXTIRQ_AR_RELEASE_MINOR_VERSION_C    != ICU_AR_RELEASE_MINOR_VERSION) || \
     (ICU_EXTIRQ_AR_RELEASE_REVISION_VERSION_C != ICU_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu_ExtIrq.c and Icu.h are different"
#endif
#if ((ICU_EXTIRQ_SW_MAJOR_VERSION_C != ICU_SW_MAJOR_VERSION) || \
     (ICU_EXTIRQ_SW_MINOR_VERSION_C != ICU_SW_MINOR_VERSION) || \
     (ICU_EXTIRQ_SW_PATCH_VERSION_C != ICU_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu_ExtIrq.c and Icu.h are different"
#endif

/* Check if current file and Icu_Ipw_Irq.h file are of the same version */
#if (ICU_EXTIRQ_VENDOR_ID_C != ICU_IPW_IRQ_VENDOR_ID)
    #error "Icu_ExtIrq.c and Icu_Ipw_Irq.h have different vendor ids"
#endif
#if (ICU_EXTIRQ_MODULE_ID_C != ICU_IPW_IRQ_MODULE_ID)
    #error "Icu_ExtIrq.c and Icu_Ipw_Irq.h have different module ids"
#endif
#if ((ICU_EXTIRQ_AR_RELEASE_MAJOR_VERSION_C    != ICU_IPW_IRQ_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_EXTIRQ_AR_RELEASE_MINOR_VERSION_C    != ICU_IPW_IRQ_AR_RELEASE_MINOR_VERSION) || \
     (ICU_EXTIRQ_AR_RELEASE_REVISION_VERSION_C != ICU_IPW_IRQ_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu_ExtIrq.c and Icu_Ipw_Irq.h are different"
#endif
#if ((ICU_EXTIRQ_SW_MAJOR_VERSION_C != ICU_IPW_IRQ_SW_MAJOR_VERSION) || \
     (ICU_EXTIRQ_SW_MINOR_VERSION_C != ICU_IPW_IRQ_SW_MINOR_VERSION) || \
     (ICU_EXTIRQ_SW_PATCH_VERSION_C != ICU_IPW_IRQ_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu_ExtIrq.c and Icu_Ipw_Irq.h are different"
#endif

/* Check if current file and Icu_ExtIrq.h file are of the same version */
#if (ICU_EXTIRQ_VENDOR_ID_C != ICU_EXTIRQ_VENDOR_ID)
    #error "Icu_ExtIrq.c and Icu_ExtIrq.h have different vendor ids"
#endif
#if (ICU_EXTIRQ_MODULE_ID_C != ICU_EXTIRQ_MODULE_ID)
    #error "Icu_ExtIrq.c and Icu_ExtIrq.h have different module ids"
#endif
#if ((ICU_EXTIRQ_AR_RELEASE_MAJOR_VERSION_C    != ICU_EXTIRQ_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_EXTIRQ_AR_RELEASE_MINOR_VERSION_C    != ICU_EXTIRQ_AR_RELEASE_MINOR_VERSION) || \
     (ICU_EXTIRQ_AR_RELEASE_REVISION_VERSION_C != ICU_EXTIRQ_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu_ExtIrq.c and Icu_ExtIrq.h are different"
#endif
#if ((ICU_EXTIRQ_SW_MAJOR_VERSION_C != ICU_EXTIRQ_SW_MAJOR_VERSION) || \
     (ICU_EXTIRQ_SW_MINOR_VERSION_C != ICU_EXTIRQ_SW_MINOR_VERSION) || \
     (ICU_EXTIRQ_SW_PATCH_VERSION_C != ICU_EXTIRQ_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu_ExtIrq.c and Icu_ExtIrq.h are different"
#endif
/*==================================================================================================
*							LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*=================================================================================================
*										LOCAL MACROS
=================================================================================================*/

/*==================================================================================================
*										 LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*										 LOCAL VARIABLES
==================================================================================================*/
#define ICU_START_SEC_VAR_INIT_32
#include "Icu_MemMap.h"

#define ICU_STOP_SEC_VAR_INIT_32
#include "Icu_MemMap.h"

/*==================================================================================================
*										 GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*										 GLOBAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*									 LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*										 LOCAL FUNCTIONS
==================================================================================================*/
#define ICU_START_SEC_CODE
#include "Icu_MemMap.h"

#ifdef SUPPORT_TEST_CASE_MCAL_ICU
LOCAL_INLINE void Icu_ExtIrq_PortOutput(uint32 u32PortGroup, uint32 u32Index, boolean bHighLevel)
{
	uint32 u32RegVal;

	u32RegVal = REG_READ32(GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Index));

	u32RegVal |= GPIO_PORTAn_FUNC_DDR_BIT_MASK;
	if ((boolean)TRUE == bHighLevel) {
		u32RegVal |= GPIO_PORTAn_FUNC_DR_BIT_MASK;
	} else {
		u32RegVal &= (~GPIO_PORTAn_FUNC_DR_BIT_MASK);
	}
	REG_WRITE32((GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Index)), u32RegVal);
}
#endif

LOCAL_INLINE void Icu_ExtIrq_ConfigInterrupt(uint32 u32PortGroup, uint32 u32Index, Icu_ExtIrq_IrqType eType)
{
	uint32 u32RegVal = 0U;

	switch (eType)
	{
	case E_EXTIRQ_TYPE_EDGE_FALLING:
		u32RegVal |= GPIO_PORTAn_FUNC_INT_TYPE_MASK | GPIO_PORTAn_FUNC_INT_DEBOUNCE_MASK;
		break;
	case E_EXTIRQ_TYPE_EDGE_RISING:
		u32RegVal |= GPIO_PORTAn_FUNC_INT_TYPE_MASK | GPIO_PORTAn_FUNC_INT_POL_MASK | GPIO_PORTAn_FUNC_INT_DEBOUNCE_MASK;
		break;
	case E_EXTIRQ_TYPE_EDGE_DOUBLE:
		u32RegVal |= GPIO_PORTAn_FUNC_INT_TYPE_MASK | GPIO_PORTAn_FUNC_INT_DEBOUNCE_MASK | GPIO_PORTAn_FUNC_INT_BOTHEDGE_MASK;
		break;
	case E_EXTIRQ_TYPE_LEVEL_HIGH:
		u32RegVal |= GPIO_PORTAn_FUNC_INT_POL_MASK | GPIO_PORTAn_FUNC_INT_DEBOUNCE_MASK;
		break;
	default:
		u32RegVal |= GPIO_PORTAn_FUNC_INT_DEBOUNCE_MASK;
		break;
	}
	REG_WRITE32((GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Index)), u32RegVal);
}

#if (ICU_EDGE_DETECT_API == STD_ON) || (ICU_SET_MODE_API == STD_ON)
/*================================================================================================*/
/**
* @brief	  Icu driver function that enables the interrupt of External IRQ channel
* @details	  This function enables External IRQ Channel Interrupt
*
* @param[in]  u32ChannelMask - Channel's Bit Mask
*
* @return void
*
* */
/*================================================================================================*/
LOCAL_INLINE void Icu_ExtIrq_EnableInterrupt(uint32 u32PortGroup, uint32 u32Index)
{
	uint32 u32RegVal;

	SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_25();
	u32RegVal = REG_READ32(GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Index));

	if (0U != (GPIO_PORTAn_FUNC_INT_EN_MASK & u32RegVal)) {
		if (0U != (GPIO_PORTAn_FUNC_INT_MASK & u32RegVal)) {
			u32RegVal &= (~(GPIO_PORTAn_FUNC_INT_MASK));
		} else {
			return;
		}
	} else {
		u32RegVal &= (~(GPIO_PORTAn_FUNC_INT_MASK));
		u32RegVal |= GPIO_PORTAn_FUNC_INT_EN_MASK;
	}
	REG_WRITE32((GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Index)), u32RegVal);
	SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_25();
}
#endif

#if (ICU_EDGE_DETECT_API == STD_ON) || (ICU_SET_MODE_API == STD_ON) || (ICU_DE_INIT_API == STD_ON)
/*================================================================================================*/
/**
* @brief	  Icu driver function that disables the interrupt of External IRQ channel
* @details	  This function disables External IRQ Channel Interrupt
*
* @param[in]  u32ChannelMask - Channel's Bit Mask
*
* @return void
*
* */
/*================================================================================================*/
LOCAL_INLINE void Icu_ExtIrq_DisableInterrupt(uint32 u32PortGroup, uint32 u32Index)
{
	uint32 u32RegVal;
	SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_26();
	u32RegVal = REG_READ32(GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Index));

	if (0U != (GPIO_PORTAn_FUNC_INT_EN_MASK & u32RegVal)) {
		u32RegVal &= (~(GPIO_PORTAn_FUNC_INT_EN_MASK));
	} else {
		return;
	}
	REG_WRITE32((GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Index)), u32RegVal);

	SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_26();
}
#endif

LOCAL_INLINE void Icu_ExtIrq_MaskPortIrq(uint32 u32PortGroup, uint32 u32PortVal)
{
	uint32 u32Val;
	uint32 u32RegVal;

	if (0x10000U > u32PortVal) {		/* 0~0xffff */

		if (0x100U > u32PortVal) {		/* 0~0xff */
			for (u32Val = 0U; u32Val < 8U; u32Val++) {
				if (0U != ((u32PortVal >> u32Val) & 0x01U)) {
					u32RegVal = REG_READ32(GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Val));
					/* mask and clear irq */
					u32RegVal |= GPIO_PORTAn_FUNC_INT_MASK | GPIO_PORTAn_FUNC_EOI_MASK;
					REG_WRITE32((GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Val)), u32RegVal);
				}
			}
		} else {						/* 0x100~0xff00 */
			for (u32Val = 8U; u32Val < 16U; u32Val++) {
				if (0U != ((u32PortVal >> u32Val) & 0x01U)) {
					u32RegVal = REG_READ32(GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Val));
					/* mask and clear irq */
					u32RegVal |= GPIO_PORTAn_FUNC_INT_MASK | GPIO_PORTAn_FUNC_EOI_MASK;
					REG_WRITE32((GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Val)), u32RegVal);
				}
			}
		}
	} else {							/* 0x10000~0xffff0000 */

		if (0x1000000U > u32PortVal) {	/* 0x10000~0xff0000 */
			for (u32Val = 16U; u32Val < 24U; u32Val++) {
				if (0U != ((u32PortVal >> u32Val) & 0x01U)) {
					u32RegVal = REG_READ32(GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Val));
					/* mask and clear irq */
					u32RegVal |= GPIO_PORTAn_FUNC_INT_MASK | GPIO_PORTAn_FUNC_EOI_MASK;
					REG_WRITE32((GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Val)), u32RegVal);
				}
			}
		} else {						/* 0x1000000~0xffff0000 */
			for (u32Val = 24U; u32Val < 32U; u32Val++) {
				if (0U != ((u32PortVal >> u32Val) & 0x01U)) {
					u32RegVal = REG_READ32(GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Val));
					/* mask and clear irq */
					u32RegVal |= GPIO_PORTAn_FUNC_INT_MASK | GPIO_PORTAn_FUNC_EOI_MASK;
					REG_WRITE32((GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Val)), u32RegVal);
				}
			}
		}
	}
}

LOCAL_INLINE void Icu_ExtIrq_UnmaskPortIrq(uint32 u32PortGroup, uint32 u32PortVal)
{
	uint32 u32Val;
	uint32 u32RegVal;

	if (0x10000U > u32PortVal) {		/* 0~0xffff */

		if (0x100U > u32PortVal) {		/* 0~0xff */
			for (u32Val = 0U; u32Val < 8U; u32Val++) {
				if (0U != ((u32PortVal >> u32Val) & 0x01U)) {
					u32RegVal = REG_READ32(GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Val));
					/* clear eoi and unmask irq */
					u32RegVal &= (~(GPIO_PORTAn_FUNC_INT_MASK | GPIO_PORTAn_FUNC_EOI_MASK));
					REG_WRITE32((GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Val)), u32RegVal);
				}
			}
		} else {						/* 0x100~0xff00 */
			for (u32Val = 8U; u32Val < 16U; u32Val++) {
				if (0U != ((u32PortVal >> u32Val) & 0x01U)) {
					u32RegVal = REG_READ32(GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Val));
					/* clear eoi and unmask irq */
					u32RegVal &= (~(GPIO_PORTAn_FUNC_INT_MASK | GPIO_PORTAn_FUNC_EOI_MASK));
					REG_WRITE32((GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Val)), u32RegVal);
				}
			}
		}
	} else {							/* 0x10000~0xffff0000 */

		if (0x1000000U > u32PortVal) {	/* 0x10000~0xff0000 */
			for (u32Val = 16U; u32Val < 24U; u32Val++) {
				if (0U != ((u32PortVal >> u32Val) & 0x01U)) {
					u32RegVal = REG_READ32(GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Val));
					/* clear eoi and unmask irq */
					u32RegVal &= (~(GPIO_PORTAn_FUNC_INT_MASK | GPIO_PORTAn_FUNC_EOI_MASK));
					REG_WRITE32((GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Val)), u32RegVal);
				}
			}
		} else {						/* 0x1000000~0xffff0000 */
			for (u32Val = 24U; u32Val < 32U; u32Val++) {
				if (0U != ((u32PortVal >> u32Val) & 0x01U)) {
					u32RegVal = REG_READ32(GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Val));
					/* clear eoi and unmask irq */
					u32RegVal &= (~(GPIO_PORTAn_FUNC_INT_MASK | GPIO_PORTAn_FUNC_EOI_MASK));
					REG_WRITE32((GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Val)), u32RegVal);
				}
			}
		}
	}
}

/*==================================================================================================
*										 GLOBAL FUNCTIONS
==================================================================================================*/
/**
* @brief	  Driver function that initializes channel.
* @details	  This function:
*			   - Request interrupt.
*
* @param[in]  pExtIrqChannelConfig - IRQ Channel Config
*
* @return void
*
* */
/*================================================================================================*/
void Icu_ExtIrq_Init(Icu_ExtIrq_IpConfigType *pExtIrqIpConfig)
{
	/* @brief Pointer to ExtIrq channel specific configuration */
	Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig;

	/* logical channel */
	Icu_ExtIrq_ChannelType nCounter;
	uint32 u32PortGroup;
	uint32 u32Index;

	for (nCounter=0U; nCounter < pExtIrqIpConfig->nNumChannels; nCounter++)
	{
		pExtIrqChannelConfig = &(*pExtIrqIpConfig->pChannelsConfig)[nCounter];
		u32PortGroup = pExtIrqChannelConfig->nIcuPortIdx / 32U;
		u32Index = pExtIrqChannelConfig->nIcuPortIdx % 32U;
		/* Config port IRQ, disable irq */
		Icu_ExtIrq_ConfigInterrupt(u32PortGroup, u32Index, E_EXTIRQ_TYPE_EDGE_RISING);
	}
}

#if (ICU_DE_INIT_API == STD_ON)
/*================================================================================================*/
/**
* @brief	  Driver function that de-initializes channel.
* @details	  This function:
*			   - Disables interrupt.
*
* @param[in]  pExtIrqChannelConfig - IRQ Channel Config
*
* @return void
*
*
* */
/*================================================================================================*/
void Icu_ExtIrq_DeInit(Icu_ExtIrq_IpConfigType *pExtIrqIpConfig)
{
	/* @brief Pointer to ExtIrq channel specific configuration */
	Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig;

	/* logical channel */
	Icu_ExtIrq_ChannelType nCounter;
	uint32 u32PortGroup;
	uint32 u32Index;

	for (nCounter=0U; nCounter < pExtIrqIpConfig->nNumChannels; nCounter++)
	{
		/* only handle ExtIrq channels */

		pExtIrqChannelConfig = &(*pExtIrqIpConfig->pChannelsConfig)[nCounter];
		u32PortGroup = pExtIrqChannelConfig->nIcuPortIdx / 32U;
		u32Index = pExtIrqChannelConfig->nIcuPortIdx % 32U;
		/* Disable IRQ Interrupt */
		Icu_ExtIrq_DisableInterrupt(u32PortGroup, u32Index);
	}
}
#endif


#if (ICU_SET_MODE_API == STD_ON)
/*================================================================================================*/
/**
* @brief	  Driver function that sets SIUL hardware channel into SLEEP mode.
* @details	  This function enables the interrupt if wakeup is enabled for corresponding SIUL channel
*
* @param[in]  pExtIrqChannelConfig - IRQ Channel Config
*
* @return void
*
* */
/*================================================================================================*/
void Icu_ExtIrq_SetSleepMode(Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig)
{
	uint32 u32PortGroup;
	uint32 u32Index;

	u32PortGroup = pExtIrqChannelConfig->nIcuPortIdx / 32U;
	u32Index = pExtIrqChannelConfig->nIcuPortIdx % 32U;
	/* Disable IRQ Interrupt */
	Icu_ExtIrq_DisableInterrupt(u32PortGroup, u32Index);
}

/*================================================================================================*/
/**
* @brief	  Driver function that sets SIUL hardware channel into NORMAL mode.
* @details	  This function enables the interrupt if Notification is enabled for corresponding
*			  SIUL channel
*
* @param[in]  pExtIrqChannelConfig - IRQ Channel Config
*
* @return void
*
* */
/*================================================================================================*/
void Icu_ExtIrq_SetNormalMode(Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig)
{
	uint32 u32PortGroup;
	uint32 u32Index;

	u32PortGroup = pExtIrqChannelConfig->nIcuPortIdx / 32U;
	u32Index = pExtIrqChannelConfig->nIcuPortIdx % 32U;
	/* Enable IRQ Interrupt */
	Icu_ExtIrq_EnableInterrupt(u32PortGroup, u32Index);
}
#endif	/* ICU_SET_MODE_API */

#if (ICU_EDGE_DETECT_API == STD_ON)
/*================================================================================================*/
/**
* @brief	  Driver function that sets activation condition of channel
* @details	  This function enables the requested activation condition(rising, falling or both
*			  edges) for corresponding SIUL channels.
*
* @param[in]  HwChannel -  Hardware channel
* @param[in]  Activation - Activation condition
*
* @return void
*
* */
/*================================================================================================*/
void Icu_ExtIrq_SetActivationCondition(Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig, Icu_ExtIrq_ActivationType Activation)
{
	/* logical channel */
	uint32 u32PortGroup;
	uint32 u32Index;

	u32PortGroup = pExtIrqChannelConfig->nIcuPortIdx / 32U;
	u32Index = pExtIrqChannelConfig->nIcuPortIdx % 32U;
	/* Config port IRQ, disable irq */
	Icu_ExtIrq_ConfigInterrupt(u32PortGroup, u32Index, (Icu_ExtIrq_IrqType)Activation);
}

/*================================================================================================*/
/**
* @brief	  Icu_ExtIrq_EnableEdgeDetection
* @details	  This function enables the interrupt corresponding to the SIUL channel.
*
* @param[in]  pExtIrqChannelConfig - IRQ Channel Config
*
* @return void
*
* */
/*================================================================================================*/
void Icu_ExtIrq_EnableEdgeDetection(Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig)
{
	uint32 u32PortGroup;
	uint32 u32Index;

	u32PortGroup = pExtIrqChannelConfig->nIcuPortIdx / 32U;
	u32Index = pExtIrqChannelConfig->nIcuPortIdx % 32U;
	/* Enable IRQ Interrupt */
	Icu_ExtIrq_EnableInterrupt(u32PortGroup, u32Index);
}
#endif /* ICU_EDGE_DETECT_API */


#if (ICU_EDGE_DETECT_API == STD_ON)
/*================================================================================================*/
/**
* @brief	  Icu_ExtIrq_DisableEdgeDetection
* @details	  This function disables the interrupt corresponding to the SIUL channel.
*
* @param[in]  pExtIrqChannelConfig - IRQ Channel Config
*
* @return void
*
* */
/*================================================================================================*/
void Icu_ExtIrq_DisableEdgeDetection(Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig)
{
	uint32 u32PortGroup;
	uint32 u32Index;

	u32PortGroup = pExtIrqChannelConfig->nIcuPortIdx / 32U;
	u32Index = pExtIrqChannelConfig->nIcuPortIdx % 32U;
	/* Disable IRQ Interrupt */
	Icu_ExtIrq_DisableInterrupt(u32PortGroup, u32Index);
}
#endif /* ICU_EDGE_DETECT_API */

void Icu_ExtIrq_ProcessInterrupt(uint32 u32PortGroup)
{
	uint16 numChl;
	uint32 u32RegVal;
	Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig;
#ifdef ICU_PRECOMPILE_SUPPORT
	Icu_ExtIrq_IpConfigType *pExtIrqIpChConfig = IcuConfigSet.IpConfig.pExtIrqIpConfig;
#else
	Icu_ExtIrq_IpConfigType *pExtIrqIpChConfig = Icu_PBCfgVariantPredefined.IpConfig.pExtIrqIpConfig;
#endif

	/* Read irq status */
	u32RegVal = REG_READ32(GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_INTSTATUS_NS_OFFSET_U32);
	/* Clear interrupt, index of port group is 0 */
	Icu_ExtIrq_MaskPortIrq(u32PortGroup, u32RegVal);

	for (numChl = 0U; numChl < pExtIrqIpChConfig->nNumChannels; numChl++) {
		pExtIrqChannelConfig = &(*pExtIrqIpChConfig->pChannelsConfig)[numChl];
		/* Check gpio group */
		if (u32PortGroup != (pExtIrqChannelConfig->nIcuPortIdx / 32U)) {
			continue;
		}
		/* Check index */
		if (0U != (u32RegVal & ((uint32)0x01 << (pExtIrqChannelConfig->nIcuPortIdx % 32U)))) {
			if ((boolean)TRUE == pExtIrqChannelConfig->bIcuWakeupEn) {
				Icu_Ipw_ReportEvents(pExtIrqChannelConfig->nIcuChannelIdx, (boolean)TRUE);
			} else {
				Icu_Ipw_ReportEvents(pExtIrqChannelConfig->nIcuChannelIdx, (boolean)FALSE);
			}
		}
	}

	Icu_ExtIrq_UnmaskPortIrq(u32PortGroup, u32RegVal);
}

#if (ICU_GET_INPUT_STATE_API == STD_ON)
boolean Icu_ExtIrq_GetInputState(Icu_ExtIrq_ChannelConfigType *pExtIrqChannelConfig)
{
	boolean bStatus = (boolean)FALSE;
	uint32 u32PortGroup;
	uint32 u32Index;
	uint32 u32RegVal;

	u32PortGroup = pExtIrqChannelConfig->nIcuPortIdx / 32U;
	u32Index = pExtIrqChannelConfig->nIcuPortIdx % 32U;

	/* Read irq status */
	u32RegVal = REG_READ32(GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_INTSTATUS_NS_OFFSET_U32);
	/* Clear interrupt, index of port group is 0 */
	Icu_ExtIrq_MaskPortIrq(u32PortGroup, u32RegVal);

	/* Check index */
	if (0U != (u32RegVal & ((uint32)0x01U << u32Index))) {
		bStatus = (boolean)TRUE;
	}

	return bStatus;
}
#endif	/* ICU_GET_INPUT_STATE_API */

#ifdef SUPPORT_TEST_CASE_MCAL_ICU
void Icu_ExtIrq_PortOutputTest(uint32 u32PortGroup, uint32 u32Index, boolean bHighLevel)
{
	Icu_ExtIrq_PortOutput(u32PortGroup, u32Index, bHighLevel);
}
#endif

#define ICU_STOP_SEC_CODE
#include "Icu_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
