/**
*	@file	 Icu_Ecap.c
*	@version 1.0.0
*
*	@brief	 AUTOSAR Icu - Brief file description (one line).
*	@details Detailed file description (can be multiple lines).
*
*	@addtogroup ICU_MODULE
*	@{
*/
/*==================================================================================================
*	Project				 : AUTOSAR 4.4 MCAL
*	Platform			 : M57
*	Peripheral			 : ECAP
*	Dependencies		 : none
*
*
*   (c) Copyright 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*	All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/
// PRQA MS "REG_READ32" ALL EOF
// PRQA MS "REG_WRITE32" ALL EOF
// PRQA S 0499,1840,3310,3332 EOF
#ifdef __cplusplus
extern "C"{
#endif

#if (ICU_ECAP_EN == STD_ON)
/*==================================================================================================
*										  INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

#include "McalLib.h"
#include "SchM_Icu.h"
#include "Icu_Cfg.h"
#include "Icu_Ipw_Types.h"
#include "Icu_Ipw_Irq.h"
#include "Icu_Ecap.h"
#include "Reg_eSys_Ecap.h"

/*==================================================================================================
*								   SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ICU_ECAP_VENDOR_ID_C					212
#define ICU_ECAP_MODULE_ID_C					122
#define ICU_ECAP_AR_RELEASE_MAJOR_VERSION_C		4
#define ICU_ECAP_AR_RELEASE_MINOR_VERSION_C		4
#define ICU_ECAP_AR_RELEASE_REVISION_VERSION_C	0
#define ICU_ECAP_SW_MAJOR_VERSION_C				1
#define ICU_ECAP_SW_MINOR_VERSION_C				0
#define ICU_ECAP_SW_PATCH_VERSION_C				3

/*==================================================================================================
*									   FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Icu_Cfg.h file are of the same version */
#if (ICU_ECAP_VENDOR_ID_C != ICU_VENDOR_ID_CFG)
    #error "Icu_Ecap.c and Icu_Cfg.h have different vendor ids"
#endif
#if (ICU_ECAP_MODULE_ID_C != ICU_MODULE_ID_CFG)
    #error "Icu_Ecap.c and Icu_Cfg.h have different module ids"
#endif
#if ((ICU_ECAP_AR_RELEASE_MAJOR_VERSION_C    != ICU_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (ICU_ECAP_AR_RELEASE_MINOR_VERSION_C    != ICU_AR_RELEASE_MINOR_VERSION_CFG) || \
     (ICU_ECAP_AR_RELEASE_REVISION_VERSION_C != ICU_AR_RELEASE_REVISION_VERSION_CFG))
    #error "AutoSar Version Numbers of Icu_Ecap.c and Icu_Cfg.h are different"
#endif
#if ((ICU_ECAP_SW_MAJOR_VERSION_C != ICU_SW_MAJOR_VERSION_CFG) || \
     (ICU_ECAP_SW_MINOR_VERSION_C != ICU_SW_MINOR_VERSION_CFG) || \
     (ICU_ECAP_SW_PATCH_VERSION_C != ICU_SW_PATCH_VERSION_CFG))
    #error "Software Version Numbers of Icu_Ecap.c and Icu_Cfg.h are different"
#endif

/* Check if current file and Icu_Ipw_Types.h file are of the same version */
#if (ICU_ECAP_VENDOR_ID_C != ICU_IPW_TYPES_VENDOR_ID)
    #error "Icu_Ecap.c and Icu_Ipw_Types.h have different vendor ids"
#endif
#if (ICU_ECAP_MODULE_ID_C != ICU_IPW_TYPES_MODULE_ID)
    #error "Icu_Ecap.c and Icu_Ipw_Types.h have different module ids"
#endif
#if ((ICU_ECAP_AR_RELEASE_MAJOR_VERSION_C    != ICU_IPW_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_ECAP_AR_RELEASE_MINOR_VERSION_C    != ICU_IPW_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (ICU_ECAP_AR_RELEASE_REVISION_VERSION_C != ICU_IPW_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu_Ecap.c and Icu_Ipw_Types.h are different"
#endif
#if ((ICU_ECAP_SW_MAJOR_VERSION_C != ICU_IPW_TYPES_SW_MAJOR_VERSION) || \
     (ICU_ECAP_SW_MINOR_VERSION_C != ICU_IPW_TYPES_SW_MINOR_VERSION) || \
     (ICU_ECAP_SW_PATCH_VERSION_C != ICU_IPW_TYPES_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu_Ecap.c and Icu_Ipw_Types.h are different"
#endif

/* Check if current file and Icu_Ipw_Irq.h file are of the same version */
#if (ICU_ECAP_VENDOR_ID_C != ICU_IPW_IRQ_VENDOR_ID)
    #error "Icu_Ecap.c and Icu_Ipw_Irq.h have different vendor ids"
#endif
#if (ICU_ECAP_MODULE_ID_C != ICU_IPW_IRQ_MODULE_ID)
    #error "Icu_Ecap.c and Icu_Ipw_Irq.h have different module ids"
#endif
#if ((ICU_ECAP_AR_RELEASE_MAJOR_VERSION_C    != ICU_IPW_IRQ_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_ECAP_AR_RELEASE_MINOR_VERSION_C    != ICU_IPW_IRQ_AR_RELEASE_MINOR_VERSION) || \
     (ICU_ECAP_AR_RELEASE_REVISION_VERSION_C != ICU_IPW_IRQ_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu_Ecap.c and Icu_Ipw_Irq.h are different"
#endif
#if ((ICU_ECAP_SW_MAJOR_VERSION_C != ICU_IPW_IRQ_SW_MAJOR_VERSION) || \
     (ICU_ECAP_SW_MINOR_VERSION_C != ICU_IPW_IRQ_SW_MINOR_VERSION) || \
     (ICU_ECAP_SW_PATCH_VERSION_C != ICU_IPW_IRQ_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu_Ecap.c and Icu_Ipw_Irq.h are different"
#endif

/* Check if current file and Icu_Ecap.h file are of the same version */
#if (ICU_ECAP_VENDOR_ID_C != ICU_ECAP_VENDOR_ID)
    #error "Icu_Ecap.c and Icu_Ecap.h have different vendor ids"
#endif
#if (ICU_ECAP_MODULE_ID_C != ICU_ECAP_MODULE_ID)
    #error "Icu_Ecap.c and Icu_Ecap.h have different module ids"
#endif
#if ((ICU_ECAP_AR_RELEASE_MAJOR_VERSION_C    != ICU_ECAP_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_ECAP_AR_RELEASE_MINOR_VERSION_C    != ICU_ECAP_AR_RELEASE_MINOR_VERSION) || \
     (ICU_ECAP_AR_RELEASE_REVISION_VERSION_C != ICU_ECAP_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu_Ecap.c and Icu_Ecap.h are different"
#endif
#if ((ICU_ECAP_SW_MAJOR_VERSION_C != ICU_ECAP_SW_MAJOR_VERSION) || \
     (ICU_ECAP_SW_MINOR_VERSION_C != ICU_ECAP_SW_MINOR_VERSION) || \
     (ICU_ECAP_SW_PATCH_VERSION_C != ICU_ECAP_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu_Ecap.c and Icu_Ecap.h are different"
#endif

/* Check if current file and Reg_eSys_Ecap.h file are of the same version */
#if (ICU_ECAP_VENDOR_ID_C != REG_ESYS_ECAP_VENDOR_ID)
    #error "Icu_Ecap.c and Reg_eSys_Ecap.h have different vendor ids"
#endif
#if (ICU_ECAP_MODULE_ID_C != REG_ESYS_ECAP_MODULE_ID)
    #error "Icu_Ecap.c and Reg_eSys_Ecap.h have different module ids"
#endif
#if ((ICU_ECAP_AR_RELEASE_MAJOR_VERSION_C    != REG_ESYS_ECAP_AR_RELEASE_MAJOR_VERSION) || \
     (ICU_ECAP_AR_RELEASE_MINOR_VERSION_C    != REG_ESYS_ECAP_AR_RELEASE_MINOR_VERSION) || \
     (ICU_ECAP_AR_RELEASE_REVISION_VERSION_C != REG_ESYS_ECAP_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Icu_Ecap.c and Reg_eSys_Ecap.h are different"
#endif
#if ((ICU_ECAP_SW_MAJOR_VERSION_C != REG_ESYS_ECAP_SW_MAJOR_VERSION) || \
     (ICU_ECAP_SW_MINOR_VERSION_C != REG_ESYS_ECAP_SW_MINOR_VERSION) || \
     (ICU_ECAP_SW_PATCH_VERSION_C != REG_ESYS_ECAP_SW_PATCH_VERSION))
    #error "Software Version Numbers of Icu_Ecap.c and Reg_eSys_Ecap.h are different"
#endif

/*==================================================================================================
*										 LOCAL MACROS
==================================================================================================*/
//#define CONFIG_ECAP_AXERA_FPGA_TEST				1
#ifdef CONFIG_ECAP_AXERA_FPGA_TEST
#define COUNT_PER_USEC							10U	/* core clk is 10M on haps */
#else
#define COUNT_PER_USEC							8U	/* core clk is 8M */
#endif
#define ECAP_IRQ_MASK_MAX_CNT 					7U
#define ECAP_PWM_CFG_MAX_CNT 					8U
#define ECAP_TIMEOUT_MAX_VAL 					0x1fffffU
#define ECAP_PULSE_H_MAX_VAL					0xffffU
#define ECAP_PULSE_L_MAX_VAL					0xffffU
#define AXERA_ECAP_CH_CNT						12U

/*==================================================================================================
*						   LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
typedef uint32 Icu_Ecap_ChConfigType;

/*==================================================================================================
*										LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*										LOCAL VARIABLES
==================================================================================================*/
#define ICU_START_SEC_VAR_NO_INIT_UNSPECIFIED
/** @violates @ref Icu_Ecap_c_2 Only preprocessor statements and comments before "#include"
 ** @violates @ref Icu_Ecap_c_1 only preprocessor statements and comments before "#include" */
#include "Icu_MemMap.h"
//static Icu_Ecap_ChConfigType Icu_Ecap_aChConfig[ICU_MAX_ECAP_CHANNELS];

#if (ICU_EDGE_COUNT_API == STD_ON)
/** @violates @ref Icu_Ecap_c_6 Objects shall be defined at block scope */
static uint32 Icu_aEdgeCurrent_Value[AXERA_ECAP_CH_CNT];
#endif /* ICU_EDGE_COUNT_API == STD_ON */

#if (ICU_SIGNAL_MEASUREMENT_API == STD_ON)
//static Icu_ValueType Icu_aInt_Counter[ICU_MAX_ECAP_CHANNELS];
//static Icu_ValueType Icu_CapturedActivePulseWidth[ICU_MAX_ECAP_CHANNELS];
//static Icu_ValueType Icu_TimeStart[ICU_MAX_ECAP_CHANNELS];
#endif /* ICU_SIGNAL_MEASUREMENT_API == STD_ON */

#if ((ICU_OVERFLOW_NOTIFICATION_API == STD_ON) && ((ICU_SIGNAL_MEASUREMENT_API == STD_ON) || (ICU_TIMESTAMP_API == STD_ON)))
/**
* @brief	  Icu_NumOverflowNotifyByMasterBus
* @details	  The number of active channels has the overflow notification function using masterbus.
*/
//static uint8 Icu_NumOverflowNotifyByMasterBus[ICU_MAX_ECAP_CHANNELS];
#endif /* ICU_OVERFLOW_NOTIFICATION_API == STD_ON */

static struct Icu_AxeraEcap_PwmInfo *Icu_pPwmInfoPtr = NULL_PTR;	/* used for long CMD,which greater than 8 bits */
static struct Icu_AxeraEcap_RecvInfo *Icu_pRecvInfoPtr = NULL_PTR;
static uint32 Icu_u32EcapBuf[AXERA_ECAP_CH_CNT][96] = {0};	/* save data and status */
static uint32 Icu_u32EcapBufIdx[AXERA_ECAP_CH_CNT] = {0};	/* save ecap buf index */
static uint8 Icu_u8EcapCapIdx[AXERA_ECAP_CH_CNT] = {0};		/* save ecap capture index */
static uint32 Icu_u32PwmChsUsed = 0;						/* channels used for output */
static uint32 Icu_u32EcapStatus = 0;						/* ecap run status */
static uint32 Icu_u32EcapIrqMask = 0;						/* ecap irq mask config */
static uint16 Icu_u16IcuChannelIdx = 0;						/* ICU Channel index */
static boolean Icu_bOverflow = (boolean)FALSE;				/* ecap fifo overflow */

#ifdef CONFIG_ECAP_AXERA_FPGA_TEST
static uint32 Icu_u32EcapTimeoutTest = 0;
static uint32 Icu_u32IrqTimeoutCnt = 0;
static uint32 Icu_u32IrqTxCnt = 0;
static uint32 Icu_u32IrqRxCnt = 0;
static uint32 Icu_u32IrqHandleTime[64] = {0};
static uint32 Icu_u32EcapIdxDebug[64] = {0};
#endif

#define ICU_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/** @violates @ref Icu_Ecap_c_2 Only preprocessor statements and comments before "#include"
 ** @violates @ref Icu_Ecap_c_1 only preprocessor statements and comments before "#include" */
#include "Icu_MemMap.h"

#define ICU_START_SEC_VAR_INIT_32
/** @violates @ref Icu_Ecap_c_2 Only preprocessor statements and comments before "#include"
 ** @violates @ref Icu_Ecap_c_1 only preprocessor statements and comments before "#include" */
#include "Icu_MemMap.h"

#ifdef CONFIG_ECAP_AXERA_FPGA_TEST
static int Icu_intIrqHandleCnt = -4;
#endif

#define ICU_STOP_SEC_VAR_INIT_32
/** @violates @ref Icu_Ecap_c_2 Only preprocessor statements and comments before "#include"
 ** @violates @ref Icu_Ecap_c_1 only preprocessor statements and comments before "#include" */
#include "Icu_MemMap.h"
/*==================================================================================================
									   GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*										GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*									LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*										LOCAL FUNCTIONS
==================================================================================================*/
#define ICU_START_SEC_CODE
/** @violates @ref Icu_Ecap_c_2 Only preprocessor statements and comments before "#include"
 ** @violates @ref Icu_Ecap_c_1 only preprocessor statements and comments before "#include" */
#include "Icu_MemMap.h"

static uint32 Icu_AxeraEcap_GetChx(uint32 u32ChxCheck, uint32 *pChx);

NO_OPT_FUNC
static void Icu_AxeraEcap_DelayKicks(uint32 u32Kicks)
{
	while (0U != u32Kicks--) {
	}
}
END_NO_OPT

static void Icu_AxeraEcap_ClearIrq(void)
{
	REG_WRITE32(ECAP_REG_ECAP_INT_MASK + ECAP_BASE_ADDR, 0x0fff0fff);	/* mask all capture and pwm irq */
	REG_WRITE32(ECAP_REG_ECAP_INT_CLR + ECAP_BASE_ADDR, 0x0fff0fff);		/* clear all capture and pwm irq */
	REG_WRITE32(ECAP_REG_ECAP_CAP_TIMEOUT_MASK + ECAP_BASE_ADDR, 0x03);	/* mask all timeout irq */
	REG_WRITE32(ECAP_REG_ECAP_CAP_TIMEOUT_CLR + ECAP_BASE_ADDR, 0x03);	/* clear all timeout irq */
}

static int Icu_AxeraEcap_SetupPwm(struct Icu_AxeraEcap_PwmInfo *pPwmInfo)
{
	uint32 u32TxChs;
	uint32 u32ChNums;
	uint32 u32PwmNums;
	uint32 u32PwmIdx;
	uint32 u32Reg;
	uint32 u32PulseH, u32PulseL;
	uint32 u32Channels[AXERA_ECAP_CH_CNT];
	uint32 u32IsSignal = 1;

	/* config pwm for tx channels */
	u32TxChs = pPwmInfo->u32TxChannels;
	u32ChNums = Icu_AxeraEcap_GetChx(u32TxChs, u32Channels); /* check which channels used */
	if (u32ChNums > 0U) {
		u32IsSignal = u32ChNums;
		while (u32ChNums > 0U) {
			u32ChNums--;

			if (pPwmInfo->pTxPtr[u32ChNums].pPeriodUs == NULL_PTR) {
				printf("%s parameter deficiency\n", __func__);
				return -1;
			}
			/* check nums */
			if (pPwmInfo->pTxPtr[u32ChNums].u32PwmCycleNum > ECAP_PWM_CFG_MAX_CNT) {
				u32PwmNums = ECAP_PWM_CFG_MAX_CNT;
			} else {
				u32PwmNums = pPwmInfo->pTxPtr[u32ChNums].u32PwmCycleNum;
			}
			if (0U == u32PwmNums) {
				//u32TxChs &= (~(BIT(u32Channels[u32ChNums])));	update tx channels used
				continue;
			}
			//printf("%s chnums:%d ch:%d pwm num:%d pwm config:\n", __func__, u32ChNums, u32Channels[u32ChNums], u32PwmNums);

			/* config pwm */
			for (u32PwmIdx = 0U; u32PwmIdx < u32PwmNums; u32PwmIdx++) {
				//printf("period:%d pulse:%d u32ChNums:%d, u32PwmIdx:%d\n", pPwmInfo->pTxPtr[u32ChNums].pPeriodUs[u32PwmIdx], pPwmInfo->pTxPtr[u32ChNums].pPulseUs[u32PwmIdx], u32ChNums,u32PwmIdx );
				/* check polarity default */
				if (0U != (Icu_u32EcapStatus & (uint32)E_ECAP_STATUS_POLARITY_HIGH)) {
					/* calculate counter value */
					u32PulseL = (uint32)(pPwmInfo->pTxPtr[u32ChNums].pPulseUs[u32PwmIdx] * COUNT_PER_USEC);
					u32PulseH = (uint32)((pPwmInfo->pTxPtr[u32ChNums].pPeriodUs[u32PwmIdx] - pPwmInfo->pTxPtr[u32ChNums].pPulseUs[u32PwmIdx]) * COUNT_PER_USEC);

					/* check value valid */
					if (u32PulseL > ECAP_PULSE_L_MAX_VAL) {
						u32PulseL = ECAP_PULSE_L_MAX_VAL;
					}
					if (u32PulseH > ECAP_PULSE_H_MAX_VAL) {
						u32PulseH = ECAP_PULSE_H_MAX_VAL;
					}

					REG_WRITE32(ECAP_REG_ECAPN_PWMX_HCNT(u32Channels[u32ChNums], u32PwmIdx) + ECAP_BASE_ADDR, u32PulseL - 1);
					REG_WRITE32(ECAP_REG_ECAPN_PWMX_LCNT(u32Channels[u32ChNums], u32PwmIdx) + ECAP_BASE_ADDR, u32PulseH - 1);
				} else {
					/* calculate counter value */
					u32PulseH = (uint32)(pPwmInfo->pTxPtr[u32ChNums].pPulseUs[u32PwmIdx] * COUNT_PER_USEC);
					u32PulseL = (uint32)((pPwmInfo->pTxPtr[u32ChNums].pPeriodUs[u32PwmIdx] - pPwmInfo->pTxPtr[u32ChNums].pPulseUs[u32PwmIdx]) * COUNT_PER_USEC);

					/* check value valid */
					if (u32PulseL > ECAP_PULSE_L_MAX_VAL) {
						u32PulseL = ECAP_PULSE_L_MAX_VAL;
					}
					if (u32PulseH > ECAP_PULSE_H_MAX_VAL) {
						u32PulseH = ECAP_PULSE_H_MAX_VAL;
					}

					REG_WRITE32(ECAP_REG_ECAPN_PWMX_LCNT(u32Channels[u32ChNums], u32PwmIdx) + ECAP_BASE_ADDR, u32PulseL - 1);
					REG_WRITE32(ECAP_REG_ECAPN_PWMX_HCNT(u32Channels[u32ChNums], u32PwmIdx) + ECAP_BASE_ADDR, u32PulseH - 1);
				}
			}
			if (u32PwmIdx == 0U) { /*PRQA S 2992, 2996 */
				return -1;
			}

			u32Reg = REG_READ32(ECAP_REG_ECAPN_PWM_CFG(u32Channels[u32ChNums]) + ECAP_BASE_ADDR);
			/* config valid pwm group */
			u32Reg &= (~BITF_ECAPN_PWM_CFG_VALID_MASK);	/* bit valid mask clear 0 */
			u32Reg |= (u32PwmIdx - 1U); //<< BITF_ECAPN_PWM_CFG_VALID_IDX);

			if (pPwmInfo->pTxPtr[u32ChNums].u32PwmCycleNum > ECAP_PWM_CFG_MAX_CNT) {
				u32Reg |= BITF_ECAPN_PWM_CFG_MODE_CONT;	/* continuous output pwm */
				u32IsSignal--;
				pPwmInfo->pTxPtr[u32ChNums].u32PwmCycleNum -= ECAP_PWM_CFG_MAX_CNT;
				pPwmInfo->pTxPtr[u32ChNums].pPulseUs += ECAP_PWM_CFG_MAX_CNT;
				pPwmInfo->pTxPtr[u32ChNums].pPeriodUs += ECAP_PWM_CFG_MAX_CNT;
			} else {
				u32Reg &= BITF_ECAPN_PWM_CFG_MODE_SING;	/* single output pwm */
				//pPwmInfo->pTxPtr[u32ChNums].u32PwmCycleNum = 0;
			}
			REG_WRITE32(ECAP_REG_ECAPN_PWM_CFG(u32Channels[u32ChNums]) + ECAP_BASE_ADDR, u32Reg);
		}

		Icu_u32PwmChsUsed = u32TxChs;	/* output channel */
		if (0U == u32IsSignal) {
			Icu_u32EcapStatus &= (~(uint32)E_ECAP_STATUS_PWM_SIGNAL);
			Icu_u32EcapStatus |= (uint32)E_ECAP_STATUS_PWM_CONTINUES;
		} else {
			Icu_u32EcapStatus &= (~(uint32)E_ECAP_STATUS_PWM_CONTINUES);
			Icu_u32EcapStatus |= (uint32)E_ECAP_STATUS_PWM_SIGNAL;
		}

		return 0;
	}
	return -1;
}

static int Icu_AxeraEcap_SetupPadMode(enum Icu_AxeraEcap_PadMode ePadMode)
{
	uint32 u32Reg;
	uint32 i;

	/* config pad mode for all CH */
	for (i = 0U; i < AXERA_ECAP_CH_CNT; i++) {
		u32Reg = REG_READ32(ECAP_REG_ECAPN_MODE(i) + ECAP_BASE_ADDR);
		if (E_ECAP_PAD_MODE_DOUBLE == ePadMode) {
			u32Reg &= BITF_ECAPN_MODE_DOUBLE;
			Icu_u32EcapStatus &= (~(uint32)E_ECAP_STATUS_PAD_SIGNAL);
			Icu_u32EcapStatus |= (uint32)E_ECAP_STATUS_PAD_DOUBLE;
		} else {
			u32Reg |= BITF_ECAPN_MODE_SINGLE;
			Icu_u32EcapStatus &= (~(uint32)E_ECAP_STATUS_PAD_DOUBLE);
			Icu_u32EcapStatus |= (uint32)E_ECAP_STATUS_PAD_SIGNAL;
		}

		REG_WRITE32(ECAP_REG_ECAPN_MODE(i) + ECAP_BASE_ADDR, u32Reg);
	}

	return 0;
}

static int Icu_AxeraEcap_SetupPolarity(enum Icu_AxeraEcap_PwmPolarity ePwmPolarity)
{
	uint32 i;
	uint32 u32Reg;

	/* config polarity mode for all CH */
	for (i = 0U; i < AXERA_ECAP_CH_CNT; i++) {
		u32Reg = REG_READ32(ECAP_REG_ECAPN_PWM_CFG(i) + ECAP_BASE_ADDR);
		if (E_ECAP_PWM_POLARITY_LOW == ePwmPolarity) {
			u32Reg &= BITF_ECAPN_PWM_CFG_POLAR_L;
			Icu_u32EcapStatus &= (~(uint32)E_ECAP_STATUS_POLARITY_HIGH);
			Icu_u32EcapStatus |= (uint32)E_ECAP_STATUS_POLARITY_LOW;
		} else {
			u32Reg |= BITF_ECAPN_PWM_CFG_POLAR_H;
			Icu_u32EcapStatus &= (~(uint32)E_ECAP_STATUS_POLARITY_LOW);
			Icu_u32EcapStatus |= (uint32)E_ECAP_STATUS_POLARITY_HIGH;
		}
		REG_WRITE32(ECAP_REG_ECAPN_PWM_CFG(i) + ECAP_BASE_ADDR, u32Reg);
	}
	/* enable OE, make the configuration effective */
	REG_WRITE32(ECAP_REG_PWM_OE_CTL + ECAP_BASE_ADDR, 0xfff);

	return 0;
}

static void Icu_AxeraEcap_SetupCapMode(enum Icu_AxeraEcap_CapMode eCapMode)
{
	uint32 i;
	uint32 u32Reg;
	/* config capture mode for all CH */
	for (i = 0U; i < AXERA_ECAP_CH_CNT; i++) {
		u32Reg = REG_READ32(ECAP_REG_ECAPN_CAP_CFG(i) + ECAP_BASE_ADDR);
		u32Reg &= (~BITF_ECAPN_CAP_CFG_EDGE_MASK);	/* bit capture mode mask clear 0 */

		switch (eCapMode) {
		case E_ECAP_CAP_MODE_SIGNAL_RISING:
			//u32Reg |= BITF_ECAPN_CAP_CFG_POSEDGE;
			break;
		case E_ECAP_CAP_MODE_SIGNAL_FALLING:
			u32Reg |= BITF_ECAPN_CAP_CFG_NEGEDGE;
			break;
		case E_ECAP_CAP_MODE_DOUBLE_EDGE:
			u32Reg |= BITF_ECAPN_CAP_CFG_DUALEDGE;
			break;
		case E_ECAP_CAP_MODE_PULSE_LOW:
			u32Reg |= BITF_ECAPN_CAP_CFG_LOWLEVEL;
			break;
		case E_ECAP_CAP_MODE_PULSE_HIGH:
			u32Reg |= BITF_ECAPN_CAP_CFG_HIGHLEVEL;
			break;
		default:
			u32Reg |= BITF_ECAPN_CAP_CFG_NEGEDGE;
			break;
		}
		REG_WRITE32(ECAP_REG_ECAPN_CAP_CFG(i) + ECAP_BASE_ADDR, u32Reg);
	}
}

#if (ICU_TIMESTAMP_API == STD_ON)
/* when do you update the shadow for capture, timeout0 irq or timeout1 irq.
 * when timeout irq, HW update capture REG auto. */
static void Icu_AxeraEcap_SetupCapUpdateSel(enum Icu_AxeraEcap_ChnanelIdx eChx, uint32 u32TimeoutIdx)
{
	uint32 u32Reg;

	u32Reg = REG_READ32(ECAP_REG_ECAPN_CAP_CFG(eChx) + ECAP_BASE_ADDR);
	if (0U == u32TimeoutIdx) {
		u32Reg &= BITF_ECAPN_CAP_CFG_UPDATE_SEL0;		/* sel timeout0 */
	} else {
		u32Reg |= BITF_ECAPN_CAP_CFG_UPDATE_SEL1;		/* sel timeout1 */
	}
	REG_WRITE32(ECAP_REG_ECAPN_CAP_CFG(eChx) + ECAP_BASE_ADDR, u32Reg);
}
#endif

/* when do you switch on capture mode, SW control enable or HW pwm end enable.
 * when select HW mode, select a pwm channel bind with capture channel,
 * when pwm channel pwn output done, HW switch on capture channel capture mode auto.
 * when select SW mode, SW switch on capture channel capture mode when pwm end IRQ. */
static int Icu_AxeraEcap_SetupCapSwitchSel(enum Icu_AxeraEcap_CapSwitchMode eSwitchMode)
{
	uint32 i,u32Reg;
	/* config pad mode for all CH */
	for (i = 0U; i < AXERA_ECAP_CH_CNT; i++) {
		u32Reg = REG_READ32(ECAP_REG_ECAPN_CAP_CFG(i) + ECAP_BASE_ADDR);

		u32Reg &= (~BITF_ECAPN_CAP_CFG_SYNC_MASK);				/* ecapn_cap_pwm_end_sel clear 0 */
		u32Reg |= (i << BITF_ECAPN_CAP_CFG_SYNC_OFFSET);		/* config bind self */

		if (E_ECAP_CAP_SWITCH_MODE_SW == eSwitchMode) {			/* capture mode switch by SW */
			u32Reg &= BITF_ECAPN_CAP_CFG_CAP_MODE_SW;
			Icu_u32EcapStatus &= (~(uint32)E_ECAP_STATUS_CAP_SWITCH_HW);
			Icu_u32EcapStatus |= (uint32)E_ECAP_STATUS_CAP_SWITCH_SW;
		} else {
			u32Reg |= BITF_ECAPN_CAP_CFG_CAP_MODE_HW;
			Icu_u32EcapStatus &= (~(uint32)E_ECAP_STATUS_CAP_SWITCH_SW);
			Icu_u32EcapStatus |= (uint32)E_ECAP_STATUS_CAP_SWITCH_HW;
		}
		REG_WRITE32(ECAP_REG_ECAPN_CAP_CFG(i) + ECAP_BASE_ADDR, u32Reg);
	}

	return 0;
}

static int Icu_AxeraEcap_SetupTimerout(uint32 u32TimeoutIdx, uint32 u32TimeoutUs)
{
	/* config timeout */
	if (u32TimeoutUs > 0U) {
		u32TimeoutUs = (uint32)(u32TimeoutUs * COUNT_PER_USEC);
		if (u32TimeoutUs > ECAP_TIMEOUT_MAX_VAL) {
			return -1;
		}

		if (0U == u32TimeoutIdx) {	/* setup timeout all channels */
			REG_WRITE32(ECAP_REG_ECAP_CAP_TIMEOUT1 + ECAP_BASE_ADDR, BITF_ECAP_REG_ECAP_TIMEOUT_DEF);
			REG_WRITE32(ECAP_REG_ECAP_CAP_TIMEOUT0 + ECAP_BASE_ADDR, u32TimeoutUs);
		} else {
			REG_WRITE32(ECAP_REG_ECAP_CAP_TIMEOUT0 + ECAP_BASE_ADDR, BITF_ECAP_REG_ECAP_TIMEOUT_DEF);
			REG_WRITE32(ECAP_REG_ECAP_CAP_TIMEOUT1 + ECAP_BASE_ADDR, u32TimeoutUs);
		}

		return 0;
	}

	return -1;
}

#if (ICU_TIMESTAMP_API == STD_ON)
static int Icu_AxeraEcap_SetupIrqnumMask(enum Icu_AxeraEcap_ChnanelIdx eChx, uint32 u32MsakType, uint32 u32MaskVal)
{
	uint32 u32Reg;

	if (u32MaskVal > ECAP_IRQ_MASK_MAX_CNT) {
		return -1;
	}
	if ((uint32)E_ECAP_IRQ_MASK_CAP == u32MsakType) { /* capture irq num mask */
		/* config rx mask */
		u32Reg = REG_READ32(ECAP_REG_ECAPN_CAP_CFG(eChx) + ECAP_BASE_ADDR);
		u32Reg &= (~BITF_ECAPN_CAP_CFG_RX_MASK);	/* bit rx mask clear 0 */
		if (u32MaskVal > 0U) {
			u32Reg |= u32MaskVal; // << BITF_ECAPN_CAP_CFG_RX_MASK_IDX);
		}
		REG_WRITE32(ECAP_REG_ECAPN_CAP_CFG(eChx) + ECAP_BASE_ADDR, u32Reg);
	} else {
		return -1;
	}

	return 0;
}
#endif

static int Icu_AxeraEcap_SetupShadow(uint32 u32Idx)
{
	if (0U == u32Idx) {	/* setup shadow first */
		/* update timeout */
		if (Icu_pRecvInfoPtr->u32StatusTimeoutUs > 0U) {
			if (0 != Icu_AxeraEcap_SetupTimerout(Icu_pRecvInfoPtr->u32TimerIdx, Icu_pRecvInfoPtr->u32StatusTimeoutUs)) {
				return -1;
			}
		}

		/* update capture mode
		if(0 != (Icu_u32EcapStatus & E_ECAP_STATUS_PAD_DOUBLE)) {
			if (0U != (Icu_u32EcapStatus & E_ECAP_STATUS_POLARITY_HIGH)) {
				Icu_AxeraEcap_SetupCapMode(E_ECAP_CAP_MODE_PULSE_LOW);
			} else {
				Icu_AxeraEcap_SetupCapMode(E_ECAP_CAP_MODE_PULSE_HIGH);
			}
		}*/

		if (0U != (Icu_u32EcapStatus & (uint32)E_ECAP_STATUS_PWM_CONTINUES)) {
			/* update pwm config, continuous mode */
			if (NULL_PTR != Icu_pPwmInfoPtr) {
				if (0 != Icu_AxeraEcap_SetupPwm(Icu_pPwmInfoPtr)) {
					return -1;
				}
			}
		}
	} else {
		/* update pwm config, continuous mode */
		if (0U != (Icu_u32EcapStatus & (uint32)E_ECAP_STATUS_PWM_CONTINUES)) {
			if (NULL_PTR != Icu_pPwmInfoPtr) {
				if (0 != Icu_AxeraEcap_SetupPwm(Icu_pPwmInfoPtr)) {
					return -1;
				}
			}
		}
	}
	return 0;
}

static int Icu_AxeraEcap_SetupRun(uint32 u32Enable)
{
	uint32 u32Reg;
	uint32 u32IrqUnmask;

	if (0U == u32Enable) {
		Icu_AxeraEcap_ClearIrq();
		/* REG_WRITE32(0x0fff0fff, ECAP_REG_ECAP_INT_MASK + ECAP_BASE_ADDR);	mask all capture and pwm irq
		REG_WRITE32(0x0fff0fff, ECAP_REG_ECAP_INT_CLR + ECAP_BASE_ADDR);		clear all capture and pwm irq
		REG_WRITE32(0x03, ECAP_REG_ECAP_CAP_TIMEOUT_MASK + ECAP_BASE_ADDR);	mask all timeout irq
		REG_WRITE32(0x03, ECAP_REG_ECAP_CAP_TIMEOUT_CLR + ECAP_BASE_ADDR);	clear all timeout irq */
		/* disable ecap */
		REG_WRITE32(ECAP_REG_PWM_OE_CTL + ECAP_BASE_ADDR, 0);
		REG_WRITE32(ECAP_REG_ECAP_ENABLE + ECAP_BASE_ADDR, 0);
		Icu_u32PwmChsUsed = 0U;
		Icu_u32EcapIrqMask = 0U;
		Icu_pPwmInfoPtr = NULL_PTR;
		Icu_u32EcapStatus &= 0xfffffff8U; /* clear bit[2:0] */

		return 0;
	}

#ifdef CONFIG_ECAP_AXERA_FPGA_TEST
	Icu_intIrqHandleCnt = -4;
	(void)memset(Icu_u32IrqHandleTime, 0, sizeof(Icu_u32IrqHandleTime));
	(void)memset(Icu_u32EcapIdxDebug, 0, sizeof(Icu_u32EcapIdxDebug));
	if (Icu_pRecvInfoPtr->u32TimerIdx == 1U) {
		Icu_u32EcapTimeoutTest = 0U;
	} else {
		Icu_u32EcapTimeoutTest = 1U;
	}
#endif
	(void)memset(Icu_u32EcapBufIdx, 0, sizeof(Icu_u32EcapBufIdx));
	(void)memset(Icu_u8EcapCapIdx, 0xf, sizeof(Icu_u8EcapCapIdx));
	(void)memset(Icu_u32EcapBuf, 0, sizeof(Icu_u32EcapBuf));

	Icu_bOverflow = (boolean)FALSE;				/* clear ecap fifo overflow flag */
	Icu_AxeraEcap_ClearIrq();
	/* enable pwm and cap ch
	 * bit[0:11]: ecap0~11 pwm enable
	 * bit[16:27]: ecap0~11 capture enable
	 * bit[28]: timer0 enable
	 * bit[29]: timer1 enable */
	if (0U != (Icu_u32EcapStatus & (uint32)E_ECAP_STATUS_PAD_DOUBLE)) {
		if (0U != (Icu_u32EcapStatus & (uint32)E_ECAP_STATUS_PWM_CONTINUES)) {
			/* first enable pwm channels in continues mode  */
			u32Reg = (Icu_pRecvInfoPtr->u32RxChannels & (~Icu_u32PwmChsUsed)) << 16;
			u32Reg |= Icu_u32PwmChsUsed;
			Icu_u32EcapStatus |= (uint32)E_ECAP_STATUS_CAP_SWITCH_NEED;
		} else {
			/* enable pwm and capture channels at same time */
			u32Reg = Icu_u32PwmChsUsed | (Icu_pRecvInfoPtr->u32RxChannels << 16);
		}
	} else {
		/* first enable pwm mode when a pad used for TX and RX the same time */
		u32Reg = (Icu_pRecvInfoPtr->u32RxChannels & (~Icu_u32PwmChsUsed)) << 16;
		u32Reg |= Icu_u32PwmChsUsed;
		Icu_u32EcapStatus |= (uint32)E_ECAP_STATUS_CAP_SWITCH_NEED;
	}
	/* config irq mask */
	u32IrqUnmask = (Icu_u32PwmChsUsed | (Icu_pRecvInfoPtr->u32RxChannels << 16)) & (~Icu_u32EcapIrqMask);
	REG_WRITE32(ECAP_REG_ECAP_INT_MASK + ECAP_BASE_ADDR, ~u32IrqUnmask); /* enable capture and pwm irq */

	/* config timeout */
	if (0 == Icu_AxeraEcap_SetupTimerout(Icu_pRecvInfoPtr->u32TimerIdx, Icu_pRecvInfoPtr->u32DataTimeoutUs)) {
		REG_WRITE32(ECAP_REG_ECAP_CAP_TIMEOUT_MASK + ECAP_BASE_ADDR, 0);	/* enable timeout irq */
		u32Reg |= BITF_TMROUT1_EN_ON | BITF_TMROUT0_EN_ON;				/* enable timer */
	} else {
		return -1;
	}

	Icu_u32EcapStatus |= (uint32)E_ECAP_STATUS_RUN_START;

	//axera_ecap_dump_u32Reg();
	REG_WRITE32(ECAP_REG_PWM_OE_CTL + ECAP_BASE_ADDR, Icu_u32PwmChsUsed); /* enable pwm OE */
	Icu_AxeraEcap_DelayKicks(1000);
	REG_WRITE32(ECAP_REG_ECAP_ENABLE + ECAP_BASE_ADDR, u32Reg);	/* enable ecap */
	//udelay(100);
	Icu_AxeraEcap_DelayKicks(1000);
	if (0 != Icu_AxeraEcap_SetupShadow(0)) {	/* update shadow */
		return -1;
	}
	return 0;
}

/* check which channels valid. */
static uint32 Icu_AxeraEcap_GetChx(uint32 u32ChxCheck, uint32 *pChx)
{
	uint16 i = 0;
	uint16 u16Temp = 0;
	uint32 u32Num = 0;

	u16Temp = (uint16)u32ChxCheck;
	for (i = 0; i < AXERA_ECAP_CH_CNT; i++) {
		if ((u16Temp & (uint16)0x01) != 0U) {
			pChx[u32Num++] = i;
		}
		u16Temp >>= 1;
	}

	return u32Num;
}

static uint32 Icu_AxeraEcap_GetTimerValue(uint32 u32TimerIdx)
{
	if (0U == u32TimerIdx) {
		return (REG_READ32(ECAP_REG_TMROUT0_VALUE + ECAP_BASE_ADDR));
	} else {
		return (REG_READ32(ECAP_REG_TMROUT1_VALUE + ECAP_BASE_ADDR));
	}
}

LOCAL_INLINE void Icu_AxeraEcap_CaptureLast(uint32 u32CapChs, uint32 u32TimeoutUs)
{
	uint32 u32Value;
	uint32 times = 0;
	uint32 u32CapIdxNow = 0;
	uint32 u32CapValNow = 0;
	uint32 u32Channels[AXERA_ECAP_CH_CNT];

CAPTURE_LAST:
	u32Value = Icu_AxeraEcap_GetChx(u32CapChs, u32Channels); /* check which channels's capture */
	while (u32Value > 0U) {
		u32Value--;

		u32CapIdxNow = REG_READ32(ECAP_REG_ECAPN_CAP_INDEX(u32Channels[u32Value]) + ECAP_BASE_ADDR);
#if 0
		/* read the last index value and compare with the saved value
	 	* if not equal, an overflow has occurred */
		if (u32CapIdxNow >= Icu_u8EcapCapIdx[u32Channels[u32Value]]) {
			if (Icu_u32EcapBufIdx[u32Channels[u32Value]] > 0) {
				u32CapValNow = REG_READ32(ECAP_REG_ECAPN_CAP_TMRX(u32Channels[u32Value], Icu_u8EcapCapIdx[u32Channels[u32Value]]) + ECAP_BASE_ADDR);
				if (u32CapValNow != Icu_u32EcapBuf[u32Channels[u32Value]][Icu_u32EcapBufIdx[u32Channels[u32Value]]]) {
					Icu_u8EcapCapIdx[u32Channels[u32Value]] = u32CapIdxNow;	/* discard unread data */
					Icu_u32EcapBufIdx[u32Channels[u32Value]] = 0;			/* start at first again */
					Icu_bOverflow = (boolean)TRUE;				/* ecap fifo overflow */
					return;
				}
			}
		}
#endif

		/* read data */
		while (Icu_u8EcapCapIdx[u32Channels[u32Value]] != u32CapIdxNow ) {
			Icu_u8EcapCapIdx[u32Channels[u32Value]] = (uint8)((Icu_u8EcapCapIdx[u32Channels[u32Value]] + 1U) % 8U); /* index */

			u32CapValNow = REG_READ32(ECAP_REG_ECAPN_CAP_TMRX(u32Channels[u32Value], Icu_u8EcapCapIdx[u32Channels[u32Value]]) + ECAP_BASE_ADDR);
			/* save data */
			Icu_u32EcapBufIdx[u32Channels[u32Value]] += 1U;		/* index */
			Icu_u32EcapBuf[u32Channels[u32Value]][Icu_u32EcapBufIdx[u32Channels[u32Value]]] = u32CapValNow / COUNT_PER_USEC; //in us
			Icu_u32EcapBuf[u32Channels[u32Value]][0] += 1U;		/* length of data */
		}
	}
	if (u32TimeoutUs > 0U) {
		if (times * 200U > u32TimeoutUs) {
			return;
		}
		times++;
		//udelay(200);
		Icu_AxeraEcap_DelayKicks(1000);
		goto CAPTURE_LAST;
	}
}

static void Icu_AxeraEcap_MeasurementOver(void)
{
	uint32 i;
	/* read last data info */
	if (Icu_pRecvInfoPtr != NULL_PTR) {
		Icu_AxeraEcap_CaptureLast(Icu_pRecvInfoPtr->u32RxChannels, 0);
	}

	(void)Icu_AxeraEcap_SetupRun(0);	/* disable ecap */
	if (Icu_pRecvInfoPtr != NULL_PTR) {
		for (i = 0; i < AXERA_ECAP_CH_CNT; i++) {
			if (Icu_u32EcapBuf[i][0] > 0U) {
				(void)memcpy(&Icu_pRecvInfoPtr->pRxbufPtr[i * Icu_pRecvInfoPtr->u32Rxbuf0Size], &Icu_u32EcapBuf[i], sizeof(Icu_u32EcapBuf[i]));
				Icu_u32EcapBuf[i][0] = 0;			/* clear data buf length */
			}
		}

		Icu_Ipw_ReportEvents(Icu_u16IcuChannelIdx, (boolean)FALSE);
		Icu_pRecvInfoPtr = NULL_PTR;
	}
#ifdef CONFIG_ECAP_AXERA_FPGA_TEST
	Icu_u32IrqTimeoutCnt = 0;
	Icu_u32IrqTxCnt = 0;
	Icu_u32IrqRxCnt = 0;
#endif
}

LOCAL_INLINE void Icu_AxeraEcap_IrqHandleTimeout(void)
{
	uint32 u32Value;

#ifdef CONFIG_ECAP_AXERA_FPGA_TEST
	Icu_u32IrqTimeoutCnt++;
	Icu_u32IrqHandleTime[Icu_intIrqHandleCnt + 3] = Icu_AxeraEcap_GetTimerValue(Icu_u32EcapTimeoutTest);
#endif
	if (0U >= Icu_pRecvInfoPtr->u32StatusTimeoutUs) {
		/* Measurement is over */
		Icu_AxeraEcap_MeasurementOver();
	} else {
		if (Icu_pRecvInfoPtr->u32TimerIdx == 1U) {
			u32Value = Icu_AxeraEcap_GetTimerValue(0);
		} else {
			u32Value = Icu_AxeraEcap_GetTimerValue(1);
		}
		if ((u32Value / COUNT_PER_USEC) >= (Icu_pRecvInfoPtr->u32DataTimeoutUs + Icu_pRecvInfoPtr->u32StatusTimeoutUs)) {
			/* Measurement is over */
			Icu_AxeraEcap_MeasurementOver();
		}
	}
}

LOCAL_INLINE void Icu_AxeraEcap_IrqHandlePwm(uint32 u32PwmChs)
{
	uint32 u32Value;
	uint32 u32SwitchCh = 0;

	if (0U != (Icu_u32EcapStatus & (uint32)E_ECAP_STATUS_PWM_CONTINUES)) {
		(void)Icu_AxeraEcap_SetupShadow(1);											/* update shadow continuous mode */
	} else {
		/* switch mode to capture in SIGNAL-PAD SW-SWITCH mode */
		if (0U != (Icu_u32EcapStatus & (uint32)E_ECAP_STATUS_CAP_SWITCH_NEED)) {
			u32SwitchCh = u32PwmChs & 0xfffU;

			u32Value = REG_READ32(ECAP_REG_ECAP_ENABLE + ECAP_BASE_ADDR) & (~u32SwitchCh);/* diasble pwm mode */
			u32Value |= (u32SwitchCh << 16);
			REG_WRITE32(ECAP_REG_ECAP_ENABLE + ECAP_BASE_ADDR, u32Value);			/* switch to capture */
		}
		/* update capture mode for uss status info */
		if (0U != (Icu_u32EcapStatus & (uint32)E_ECAP_STATUS_POLARITY_HIGH)) {
			Icu_AxeraEcap_SetupCapMode(E_ECAP_CAP_MODE_PULSE_LOW);
		} else {
			Icu_AxeraEcap_SetupCapMode(E_ECAP_CAP_MODE_PULSE_HIGH);
		}
	}

#ifdef CONFIG_ECAP_AXERA_FPGA_TEST
	Icu_u32IrqHandleTime[Icu_intIrqHandleCnt + 1] = Icu_AxeraEcap_GetTimerValue(Icu_u32EcapTimeoutTest);
#endif
}

LOCAL_INLINE void Icu_AxeraEcap_IrqHandleCapture(uint32 u32CapChs)
{
	uint32 u32Value;
	uint32 u32CapIdxNow = 0;
	uint32 u32CapValNow = 0;
	uint32 u32Channels[AXERA_ECAP_CH_CNT];

	u32Value = Icu_AxeraEcap_GetChx((u32CapChs >> 16), u32Channels); /* check which channels's capture irq */

	while (u32Value > 0U) {
		u32Value--;
		u32CapIdxNow = REG_READ32(ECAP_REG_ECAPN_CAP_INDEX(u32Channels[u32Value]) + ECAP_BASE_ADDR);
#ifdef CONFIG_ECAP_AXERA_FPGA_TEST
		Icu_u32EcapIdxDebug[Icu_intIrqHandleCnt+2] = u32CapIdxNow;
#endif
		/* read the last index value and compare with the saved value
	 	* if not equal, an overflow has occurred */
#if 0
		if (u32CapIdxNow >= Icu_u8EcapCapIdx[u32Channels[u32Value]]) {
			if (Icu_u32EcapBufIdx[u32Channels[u32Value]] > 0) {
				u32CapValNow = REG_READ32(ECAP_REG_ECAPN_CAP_TMRX(u32Channels[u32Value], Icu_u8EcapCapIdx[u32Channels[u32Value]]) + ECAP_BASE_ADDR);
				if (u32CapValNow != Icu_u32EcapBuf[u32Channels[u32Value]][Icu_u32EcapBufIdx[u32Channels[u32Value]]]) {
					Icu_u8EcapCapIdx[u32Channels[u32Value]] = u32CapIdxNow;	/* discard unread data */
					Icu_u32EcapBufIdx[u32Channels[u32Value]] = 0;			/* start at first again */
					Icu_bOverflow = (boolean)TRUE;				/* ecap fifo overflow */
					return;
				}
			}
		}
#endif

		/* read data */
		while (Icu_u8EcapCapIdx[u32Channels[u32Value]] != u32CapIdxNow ) {
			Icu_u8EcapCapIdx[u32Channels[u32Value]] = (uint8)((Icu_u8EcapCapIdx[u32Channels[u32Value]] + 1U) % 8U); /* index */

			u32CapValNow = REG_READ32(ECAP_REG_ECAPN_CAP_TMRX(u32Channels[u32Value], Icu_u8EcapCapIdx[u32Channels[u32Value]]) + ECAP_BASE_ADDR);
			/* save data */
			Icu_u32EcapBufIdx[u32Channels[u32Value]] += 1U;		/* index */
			Icu_u32EcapBuf[u32Channels[u32Value]][Icu_u32EcapBufIdx[u32Channels[u32Value]]] = u32CapValNow / COUNT_PER_USEC; //in us
			Icu_u32EcapBuf[u32Channels[u32Value]][0] += 1U;		/* length of data */
		}
	}
#ifdef CONFIG_ECAP_AXERA_FPGA_TEST
	Icu_u32IrqHandleTime[Icu_intIrqHandleCnt + 2] = Icu_AxeraEcap_GetTimerValue(Icu_u32EcapTimeoutTest);
#endif
}

static int Icu_AxeraEcap_Init(struct Icu_AxeraEcap_CommonInfo *pCommInfoPtr)
{
	int ret = -1;

//#ifdef CONFIG_ECAP_AXERA_FPGA_TEST
	uint32 u32Reg;

	u32Reg = REG_READ32(ECAP_CLK_RST_BASE_ADDR + 0x124);
	u32Reg &= ~(BIT1 | BIT2);						//all rst release
	REG_WRITE32(ECAP_CLK_RST_BASE_ADDR + 0x124, u32Reg);

	u32Reg = REG_READ32(ECAP_CLK_RST_BASE_ADDR + 0x40);
	u32Reg |= (BIT23 | BIT24);						//pclk and core-clk enable
	REG_WRITE32(ECAP_CLK_RST_BASE_ADDR + 0x40, u32Reg);

	/*u32Reg = REG_READ32(ECAP_CLK_RST_BASE_ADDR + 0x20);
	u32Reg |= BIT11;								8M-clk enable
	REG_WRITE32(ECAP_CLK_RST_BASE_ADDR + 0x20, u32Reg);*/
/* #endif	CONFIG_ECAP_AXERA_FPGA_TEST */

	/* Config common */
	ret = Icu_AxeraEcap_SetupPadMode(pCommInfoPtr->ePadMode);
	if (ret != 0) {
		return ret;
	}

	ret = Icu_AxeraEcap_SetupPolarity(pCommInfoPtr->ePwmPolarity);
	if (ret != 0) {
		return ret;
	}

	(void)Icu_AxeraEcap_SetupCapSwitchSel(pCommInfoPtr->eCapSwitchMode);
/*
	if (pCommInfoPtr->u32TimerIdx == 1) {
		Icu_pRecvInfoPtr->u32TimerIdx = 1;
	} else {
		Icu_pRecvInfoPtr->u32TimerIdx = 0;
	}

	if (pCommInfoPtr->u32DataTimeoutUs > 0) {
		Icu_pRecvInfoPtr->u32DataTimeoutUs = pCommInfoPtr->u32DataTimeoutUs;
	}
	if (pCommInfoPtr->u32StatusTimeoutUs > 0) {
		Icu_pRecvInfoPtr->u32StatusTimeoutUs = pCommInfoPtr->u32StatusTimeoutUs;
	}

	request_irq(ECAP_IRQ_INDEX, Icu_AxeraEcap_IrqHandle);
	enable_irq(ECAP_IRQ_INDEX);
*/
	return ret;
}

#if (ICU_DE_INIT_API == STD_ON)
static void Icu_AxeraEcap_Deinit(void)
{
	uint32 u32Reg;
	//disable_irq(ECAP_IRQ_INDEX);
	(void)Icu_AxeraEcap_SetupRun(0);

	u32Reg = REG_READ32(ECAP_CLK_RST_BASE_ADDR + 0x124);
	u32Reg |= (BIT1 | BIT2);			//all rst
	REG_WRITE32(ECAP_CLK_RST_BASE_ADDR + 0x124, u32Reg);
}
#endif

/*==================================================================================================
*										GLOBAL FUNCTIONS
==================================================================================================*/
void Icu_AxeraEcap_IrqHandle(void)
{
	uint32 u32Reg;

#ifdef CONFIG_ECAP_AXERA_FPGA_TEST
	Icu_intIrqHandleCnt += 4;
	Icu_u32IrqHandleTime[Icu_intIrqHandleCnt + 0] = Icu_AxeraEcap_GetTimerValue(Icu_u32EcapTimeoutTest);
#endif

	/* pwm irq or capture irq */
	u32Reg = REG_READ32(ECAP_REG_ECAP_INT_STS + ECAP_BASE_ADDR);
	if (u32Reg != 0U) {
		REG_WRITE32(ECAP_REG_ECAP_INT_CLR + ECAP_BASE_ADDR, u32Reg);	/* clear irq */

#ifdef CONFIG_ECAP_AXERA_FPGA_TEST
		if ((u32Reg & 0xfffU) != 0U) {	/* pwm output irq */
			Icu_u32IrqTxCnt++;
		}
#endif
		/* pwm output irq */
		if ((u32Reg & 0xfffU) != 0U) {
			/* PWM output IRQ,switch to capture mode which user need, when sw single pad mode */
			Icu_AxeraEcap_IrqHandlePwm(u32Reg);
		}

		if (((u32Reg >> 16) & 0xfffU) != 0U) {	/* pwm capture irq */
#ifdef CONFIG_ECAP_AXERA_FPGA_TEST
			Icu_u32IrqRxCnt++;
#endif
			Icu_AxeraEcap_IrqHandleCapture(u32Reg);
		}
	}

	/* timeout irq */
	u32Reg = REG_READ32(ECAP_REG_ECAP_CAP_TIMEOUT_STS + ECAP_BASE_ADDR);
	if (u32Reg != 0U) {
		REG_WRITE32(ECAP_REG_ECAP_CAP_TIMEOUT_CLR + ECAP_BASE_ADDR, u32Reg);	/* clear irq */
		Icu_AxeraEcap_IrqHandleTimeout();
	}

	return;
}

/*================================================================================================*/
/**
* @brief	  Icu_Ecap_Init
* @details	  This function is called separately for each ECAP hw channel corresponding to
*			  the configured Icu channels, and:
*			  - Disables the interrupt corresponding to ECAP channel
*			  - Initializes prescaler value, channel filter, freeze enable, and bus select fields
*			  - Defines on which edge the period starts
*			  - Clears the (pending) interrupt flag corresponding to ECAP channel
*			  - Resets the UC A register.
*			  - Enables the SAIC mode for ECAP channels.
* @param[in]  pEcapIpConfig  - pointer to Ecap configuration structure
* @api
*/

void Icu_Ecap_Init(Icu_Ecap_IpConfigType *pEcapIpConfig)
{
	(void)Icu_AxeraEcap_Init(pEcapIpConfig->pCommInfo);
}

#if (ICU_DE_INIT_API == STD_ON)
/*================================================================================================*/
/**
* @brief	  Icu_Ecap_DeInit
* @details	  This function is called separately for each ECAP hw channel corresponding to the
*			  configured Icu channels, and:
*			  - Resets the ECAP channel control register
*			  - Resets the UC A register.
*			  - Clears the (pending) interrupt flag corresponding to ECAP channel
* @param[in]  pEcapIpConfig   - pointer to Ecap configuration structure
*
* @api
* @violates @ref Icu_Ecap_c_5 external ... could be made static
*/
void Icu_Ecap_DeInit(Icu_Ecap_IpConfigType *pEcapIpConfig)
{
#if 0
	Icu_Ecap_ChannelType nCounter;

	for (nCounter=0U; nCounter < pEcapIpConfig->nNumChannels; nCounter++)
	{
	/* Clear all aEdgeCurrent_Value */
		Icu_aEdgeCurrent_Value[pEcapChannelConfig->nHwChannel] = (uint32)(0x0U);
	}
#endif
	Icu_AxeraEcap_Deinit();
}
#endif

/*================================================================================================*/
#if (ICU_SET_MODE_API == STD_ON)
/**
* @brief	  Icu_Ecap_SetSleepMode
* @details	  This function is called separately for each ECAP hw channel corresponding to the
*			  configured Icu channels, and:
*			  - Enables the interrupt for the ECAP channel,
*				  if the wake up functionality is enabled
*			  - Disables the interrupt for the ECAP channel,
*				  if the wake up functionality is disabled
* @param[in]  nHwChannel	 - ECAP encoded hardware channel
* @api
*/

void Icu_Ecap_SetSleepMode(Icu_Ecap_ChannelType nHwChannel)
{
	/* Stop ECAP channel */
	(void)Icu_AxeraEcap_SetupRun(0);
}


/*================================================================================================*/
/**
* @brief	  Icu_Ecap_SetNormalMode
* @details	  This function: Set normal mode
* @param[in]  nHwChannel		  - ECAP encoded hardware channel
* @api
*/

void Icu_Ecap_SetNormalMode(Icu_Ecap_ChannelType nHwChannel)
{
#if 0
	/* if interrupt is not enabled*/
	if(0U == u32Value_CCR_FEN)
	{
		Icu_Ecap_EnableInterrupt(u8ModuleIdx, u8ChannelIdx);
	}
#endif
}
#endif	/* ICU_SET_MODE_API */

/*================================================================================================*/
/**
* @brief	  Icu driver function that sets activation condition of ECAP channel
* @details	  This function enables the requested activation condition(rising, falling or both
*			  edges) for corresponding ECAP channels.
* @param[in]  nHwChannel   - ECAP encoded hardware channel
* @param[in]  channelMode - Chanel mode
* @param[in]  Activation  - edge activation type
* @api
*/
void Icu_Ecap_SetActivationCondition(Icu_Ecap_ChannelType nHwChannel, Icu_Ecap_ActivationType Activation
)
{
	SchM_Enter_Icu_ICU_EXCLUSIVE_AREA_19();
	switch (Activation)
	{
		case ECAP_BOTH_EDGES:
			Icu_AxeraEcap_SetupCapMode(E_ECAP_CAP_MODE_DOUBLE_EDGE);
		break;

		case ECAP_RISING_EDGE:
			Icu_AxeraEcap_SetupCapMode(E_ECAP_CAP_MODE_SIGNAL_RISING);
		break;

		default:
			/* ECAP_FALLING_EDGE */
			Icu_AxeraEcap_SetupCapMode(E_ECAP_CAP_MODE_SIGNAL_FALLING);
		break;
	}
	SchM_Exit_Icu_ICU_EXCLUSIVE_AREA_19();
}

#if (ICU_EDGE_DETECT_API == STD_ON)
/*================================================================================================*/
/**
* @brief	  Icu_Ecap_EnableEdgeDetection
* @details	  ECAP IP function that starts the edge detection service for an ECAP channel
*
* @param[in]	  nHwChannel   - ECAP encoded hardware channel
*
* @return void
*/
/*================================================================================================*/
void Icu_Ecap_EnableEdgeDetection(Icu_Ecap_ChannelType nHwChannel)
{
}

/*================================================================================================*/
/**
* @brief	  Icu_Ecap_DisableEdgeDetection
* @details	  ECAP IP function that stops the edge detection service for an ECAP channel
*
* @param[in]	  nHwChannel   - ECAP encoded hardware channel
*
* @return void
*/
/*================================================================================================*/
void Icu_Ecap_DisableEdgeDetection(Icu_Ecap_ChannelType nHwChannel)
{
}
#endif /* ICU_EDGE_DETECT_API */


#if (ICU_TIMESTAMP_API == STD_ON)
/**
* @brief	  Icu driver function that starts time stamp measurement of ECAP channel.
* @details	  This function:
*			  - Puts the ECAP channel into GPIO mode
*			  - Clears the pending interrupts
*			  - Enables SAIC mode for the channel
*			  - Enbales the interrupt for the channel
*
* @param[in]  nHwChannel	 - ECAP encoded hardware channel
* @api
*/

void Icu_Ecap_StartTimestamp(Icu_Ecap_ChannelConfigType *pEcapChannelConfig)
{
	int ret = -1;
	uint32 u32Val;
	uint32 u32Channels[AXERA_ECAP_CH_CNT];

#if 0
	/* set PWM */
	if (0 != (Icu_u32EcapStatus & E_ECAP_STATUS_PWM_CONTINUES)) {
		return;
	}
	Icu_pPwmInfoPtr = pEcapChannelConfig->pPwmInfo;
	ret = Icu_AxeraEcap_SetupPwm(Icu_pPwmInfoPtr);
	if (ret != 0) {
		return;
	}
	if (Icu_pPwmInfoPtr->u32TxMask == 1) { /* mask tx irq about this CHs */
		Icu_u32EcapIrqMask |= Icu_pPwmInfoPtr->u32TxChannels;
	}

	if (0 != (Icu_u32EcapStatus & E_ECAP_STATUS_PWM_SIGNAL)) { /* signal mode */
		Icu_pPwmInfoPtr = NULL_PTR;
	}
	/* set PWM end */
#endif
	/* set recv */
	Icu_pRecvInfoPtr = pEcapChannelConfig->pRecvInfo;
	if (Icu_pRecvInfoPtr == NULL_PTR) {
		return;
	}

	Icu_AxeraEcap_SetupCapMode(Icu_pRecvInfoPtr->eCapMode);

	if ((Icu_pRecvInfoPtr->u32DataTimeoutUs == 0U) || (Icu_pRecvInfoPtr->u32DataTimeoutUs > 100000U)) {
		Icu_pRecvInfoPtr->u32DataTimeoutUs = 15000U;
	}
	/* Mask rx irq, if need */
	if (Icu_pRecvInfoPtr->u32RxMask > ECAP_IRQ_MASK_MAX_CNT) {
		/* bit[0:11]: ch0~11*/
		Icu_u32EcapIrqMask |= (Icu_pRecvInfoPtr->u32RxChannels << 16);
		Icu_pRecvInfoPtr->u32RxMask = 0;
	}
	/* config rx irq num mask */
	u32Val = Icu_AxeraEcap_GetChx(Icu_pRecvInfoPtr->u32RxChannels, u32Channels); /* check which channels used,and config irq num mask */
	if (u32Val > 0U) {
		while (u32Val > 0U) {
			u32Val--;
			/* config rx irq num mask */
			ret = Icu_AxeraEcap_SetupIrqnumMask((enum Icu_AxeraEcap_ChnanelIdx)u32Channels[u32Val], (uint32)E_ECAP_IRQ_MASK_CAP, Icu_pRecvInfoPtr->u32RxMask);
			if (ret != 0) {
				return;
			}
			/* config capture update point */
			Icu_AxeraEcap_SetupCapUpdateSel((enum Icu_AxeraEcap_ChnanelIdx)u32Channels[u32Val], Icu_pRecvInfoPtr->u32TimerIdx);
		}
	}
	/* set recv end */
	Icu_u16IcuChannelIdx = (uint16)pEcapChannelConfig->nIcuChannelIdx; // used for trigger callback
	(void)Icu_AxeraEcap_SetupRun(1);
}


/*================================================================================================*/
/**
* @brief	  Icu driver function that stops time stamp measurement of ECAP channel.
* @details	  This function:
*			  - Puts the ECAP channel into GPIO mode
*			  - Disables the interrupt for the channel
*
* @param[in]  nHwChannel   - ECAP encoded hardware channel
* @api
*/

void Icu_Ecap_StopTimestamp(Icu_Ecap_ChannelType nHwChannel)
{
	(void)Icu_AxeraEcap_SetupRun(0);
}
#endif	/* ICU_TIMESTAMP_API */

#if (ICU_EDGE_COUNT_API == STD_ON)
/**
* @brief	  Icu driver function that resets the edge counter measurement of ECAP channel.
* @details	  The function:
*			  - Puts the ECAP channel into GPIO mode
*			  - Resets the counter to initial value
*			  - Loads the initial value to the RegisterA
*			  - Clears the pending interrupts
*			  - Restores the previous mode
*
* @param[in]  nHwChannel   - ECAP encoded hardware channel
*
* @api
*/

void Icu_Ecap_ResetEdgeCount(Icu_Ecap_ChannelType nHwChannel)
{
	/* Cleare Current Value*/
	Icu_aEdgeCurrent_Value[nHwChannel] = (uint32)0U;
}

/**
* @brief	  Icu driver function that enables the edge counter measurement of ECAP channel.
* @details	  The function:
*			  - Puts the ECAP channel into GPIO mode
*			  - Counter register is loaded with startValue
*			  - Loads initial value to RegisterA
*			  - Clears the pending interrupts
*			  - Sets the mode to Modulus counter mode
*			  - Enables the interrupt for ECAP channel
*
* @param[in]  nHwChannel   - ECAP encoded hardware channel
*/
void Icu_Ecap_EnableEdgeCount(Icu_Ecap_ChannelType nHwChannel)
{
}

/**
* @brief	  Icu driver function that disables the edge counter measurement of ECAP channel.
* @details	  The function:
*			  - Disables the ECAP channel interrupt
*			  - Clears the pending interrupts
*			  - Save the current counter value before entering into GPIO mode
*			  - Puts the channel into GPIO mode
*			  - Disables MCB mode for the channel
*
* @param[in]  nHwChannel	- ECAP encoded hardware channel
* @param[out] currentValue - the current value of the channel's counter
*
* @api
*/
void Icu_Ecap_DisableEdgeCount(Icu_Ecap_ChannelType nHwChannel)
{
}

/**
* @brief	  Icu driver function that gets edge counter measurement of ECAP channel.
* @details	  This function returns counter value (the number of counter edges) of ECAP channel
*
* @param[in]  nHwChannel   - ECAP encoded hardware channel
*
* @return	  uint32 - Counted edges number
*
* @api
*/
/*================================================================================================*/
uint32 Icu_Ecap_GetEdgeNumbers(Icu_Ecap_ChannelType nHwChannel)
{
	uint32 u32Result = (uint32)0;
	u32Result = Icu_aEdgeCurrent_Value[nHwChannel];
	return u32Result;
}
#endif	/* ICU_EDGE_COUNT_API */

#if (ICU_SIGNAL_MEASUREMENT_API == STD_ON)
/**
* @brief	  Icu driver function that starts the signal measurement of ECAP channel.
* @details	  This function:
*			  - Disables the interrupt of ECAP channel
*			  - Puts the ECAP channel into GPIO mode
*			  - Sets activation condition (Rising, Falling or Both edges)
*			  - Puts the ECAP channel into requested mode (IPWM, IPM or SAIC)
*			  - Clears pending interrupts
*			  - Enables the interrupt for ECAP channel
*
* @param[in]  nHwChannel  - ECAP encoded hardware channel
* @param[in]  Activation - edge activation type
* @param[in]  mode		 - Unified Chanel mode of operation
*
* @api
*/
void Icu_Ecap_StartSignalMeasurement(
	Icu_Ecap_ChannelType nHwChannel,
	Icu_Ecap_ActivationType Activation,
	Icu_Ecap_SignalMeasurementPropertyType nMeasProperty,
	boolean bWithoutInterrupt)
{
}

/**
* @brief	  Icu driver function that stops the signal measurement of ECAP channel.
* @details	  This function:
*			  - Puts the ECAP channel into GPIO mode
*			  - Disables the interrupt for requsted ECAP channel
*			  - Clears pending interrupts
*
* @param[in]  nHwChannel  - ECAP encoded hardware channel
*
* @api
*/
void Icu_Ecap_StopSignalMeasurement(Icu_Ecap_ChannelType nHwChannel)
{
#if 0
	uint8 u8ModuleIdx  = (uint8)(ECAP_MODULE_INDEX_U8(nHwChannel));
	uint8 u8ChannelIdx = (uint8)(ECAP_CHANNEL_INDEX_U8(nHwChannel));

	/* Disable interrupt */
	Icu_Ecap_DisableInterrupt(u8ModuleIdx, u8ChannelIdx);

#if (ICU_OVERFLOW_NOTIFICATION_API == STD_ON)
#endif
#endif
}
#endif	/* ICU_SIGNAL_MEASUREMENT_API */

/*================================================================================================*/
#if (ICU_GET_INPUT_STATE_API == STD_ON)
/**
* @brief	  Icu driver function that gets the input state of ECAP channel.
* @details	  This function:
*			 - Checks if interrupt flags for corresponding ECAP channel is set then
*			 it clears the interrupt flag and returns the value as true.
*
* @param[in]  nHwChannel - ECAP encoded hardware channel
*
* @return		boolean
* @retval		true - if channel is active
* @retval		false - if channel is idle
*
* @api
*/

boolean Icu_Ecap_GetInputState(Icu_Ecap_ChannelConfigType *pEcapChannelConfig)
{
	uint32 u32Reg;
	boolean bResult = (boolean)FALSE;

	/* read irq status */
	u32Reg = REG_READ32(ECAP_REG_ECAP_INT_STS + ECAP_BASE_ADDR);
	if (u32Reg != 0U) {
		REG_WRITE32(ECAP_REG_ECAP_INT_CLR + ECAP_BASE_ADDR, u32Reg);	/* clear irq */

		if (((u32Reg >> 16) & pEcapChannelConfig->pRecvInfo->u32RxChannels) != 0U) {	/* check irq */
			bResult = (boolean)TRUE;
		}
	}

	return bResult;
}
#endif	/* ICU_GET_INPUT_STATE_API */


/*================================================================================================*/

/*================================================================================================*/
/**
* @brief	  Icu_Ecap_GetOverflow
* @details	  ECAP IP function that get the state of the overflow flag
*
* @param[in]   nHwChannel	- ECAP  encoded hardware channel
*
* @return	   boolean		the state of the overflow flag
* @retval	   true			the overflow flag is set
* @retval	   false		the overflow flag is not set
*
* @return void
* @violates @ref Icu_Ecap_c_5 external ... could be made static
*/
/*================================================================================================*/
boolean Icu_Ecap_GetOverflow(Icu_Ecap_ChannelType nHwChannel)
{
	return Icu_bOverflow;
}

#if (ICU_TIMESTAMP_API == STD_ON)
int Icu_Ecap_SetPwmConfigration(Icu_Ecap_ChannelConfigType *pEcapChannelConfig)
{
	int ret = -1;

	/* set PWM */
	if (0U != (Icu_u32EcapStatus & (uint32)E_ECAP_STATUS_PWM_CONTINUES)) {
		return ret;
	}
	Icu_pPwmInfoPtr = pEcapChannelConfig->pPwmInfo;
	ret = Icu_AxeraEcap_SetupPwm(Icu_pPwmInfoPtr);
	if (Icu_pPwmInfoPtr->u32TxMask == 1U) { /* mask tx irq about this CHs */
		Icu_u32EcapIrqMask |= Icu_pPwmInfoPtr->u32TxChannels;
	}
	if (ret != 0) {
		return ret;
	}

	if (0U != (Icu_u32EcapStatus & (uint32)E_ECAP_STATUS_PWM_SIGNAL)) { /* signal mode */
		Icu_pPwmInfoPtr = NULL_PTR;
	}
	/* set PWM end */
	return ret;
}
#endif

#define ICU_STOP_SEC_CODE
/** @violates @ref Icu_Ecap_c_1 only preprocessor statements and comments before "#include" */
/** @violates @ref Icu_Ecap_c_2 precautions to prevent the contents of a header file being included
twice */
#include "Icu_MemMap.h"

#endif //ICU_ECAP_EN == STD_ON

#ifdef __cplusplus
}
#endif

/** @} */
