/**
*	@file	 Icu_Ecap_Types.h
*	@version 1.0.0
*
*	@brief	 AUTOSAR Icu - Brief file description (one line).
*	@details Detailed file description (can be multiple lines).
*
*	@addtogroup ECAP_DRIVER
*	@{
*/
/*==================================================================================================
*	Project				 : AUTOSAR 4.4 MCAL
*	Platform			 : M57
*	Peripheral			 : Ecap
*	Dependencies		 : none
*
*
*   (c) Copyright 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*	All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef ICU_ECAP_TYPES_H
#define ICU_ECAP_TYPES_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Icu_Ecap_Types_h_1
* Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to prevent the
* contents of a header file being included twice
* This is not a violation since all header files are protected against multiple inclusions
*
* @section Icu_Ecap_Types_h_2
* Violates MISRA 2004 Advisory Rule 19.7, Function-like macro defined
* This violation is due to function like macros defined for register operations.
* Function like macros are used to reduce code complexity.
*
* @section Icu_Ecap_Types_h_3
* Violates MISRA 2004 Required Rule 20.2, The names of standard library macros,
* objects and functions shall not be reused
*
* @section [global]
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure 31 character
* significance and case sensitivity are supported for external identifiers.
* This is not a violation since all the compilers used interpret the identifiers correctly.
*
*@section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely on the
* significance of more than 31 characters.
*/


/*==================================================================================================
										 INCLUDE FILES
 1) system and project includes
 2) needed interfaces from external units
 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
							   SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ICU_ECAP_TYPES_VENDOR_ID			          212
#define ICU_ECAP_TYPES_MODULE_ID			          122
#define ICU_ECAP_TYPES_AR_RELEASE_MAJOR_VERSION		  4
#define ICU_ECAP_TYPES_AR_RELEASE_MINOR_VERSION		  4
#define ICU_ECAP_TYPES_AR_RELEASE_REVISION_VERSION	  0
#define ICU_ECAP_TYPES_SW_MAJOR_VERSION				  1
#define ICU_ECAP_TYPES_SW_MINOR_VERSION				  0
#define ICU_ECAP_TYPES_SW_PATCH_VERSION				  3

/*==================================================================================================
									  FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
										   CONSTANTS
==================================================================================================*/

/*==================================================================================================
									   DEFINES AND MACROS
==================================================================================================*/

/**
 * @brief		   This gives the numeric ID (hardware channel number) of an ICU channel
 * @implements Icu_ChannelType_typedef
 * */
typedef uint8	Icu_Ecap_ChannelType;

enum Icu_AxeraEcap_Status {
	E_ECAP_STATUS_RUN_STOP = 0x0000U,
	E_ECAP_STATUS_RUN_START = 0x0001U,
	E_ECAP_STATUS_RUN_START_DATA = 0x0002U,
	E_ECAP_STATUS_RUN_START_STATUS = 0x0004U,
	E_ECAP_STATUS_PAD_SIGNAL = 0x0008U,			/* one io used for tx/rx */
	E_ECAP_STATUS_PAD_DOUBLE = 0x0010U,			/* two io used for tx and rx */
	E_ECAP_STATUS_POLARITY_LOW = 0x0020U,		/* default polarity low */
	E_ECAP_STATUS_POLARITY_HIGH = 0x0040U,		/* default polarity high */
	E_ECAP_STATUS_CAP_SWITCH_SW = 0x0080U,		/* capture mode switch by SW */
	E_ECAP_STATUS_CAP_SWITCH_HW = 0x0100U,		/* capture mode switch by HW */
	E_ECAP_STATUS_CAP_SWITCH_NEED = 0x0200U,	/* if capture mode need switch in pwm output irq */
	E_ECAP_STATUS_PWM_SIGNAL = 0x0400U,			/* signal pwm output mode */
	E_ECAP_STATUS_PWM_CONTINUES = 0x0800U,		/* continues pwm output mode */
	E_ECAP_STATUS_MAX,
};

enum Icu_AxeraEcap_ChnanelIdx {
	E_ECAP_CH_0 = 0,
	E_ECAP_CH_1,
	E_ECAP_CH_2,
	E_ECAP_CH_3,
	E_ECAP_CH_4,
	E_ECAP_CH_5,
	E_ECAP_CH_6,
	E_ECAP_CH_7,
	E_ECAP_CH_8,
	E_ECAP_CH_9,
	E_ECAP_CH_10,
	E_ECAP_CH_11,
	E_ECAP_CH_MAX,
};

enum Icu_AxeraEcap_PadMode {
	E_ECAP_PAD_MODE_SIGNAL = 0,			/* one pad used for TX/RX */
	E_ECAP_PAD_MODE_DOUBLE,				/* two pad used for TX/RX */
	E_ECAP_PAD_MODE_MAX,
};

enum Icu_AxeraEcap_CapMode {
	E_ECAP_CAP_MODE_SIGNAL_RISING = 0,	/* Capture at rising edge when receive pwm */
	E_ECAP_CAP_MODE_SIGNAL_FALLING,		/* Capture at falling edge when receive pwm */
	E_ECAP_CAP_MODE_DOUBLE_EDGE,		/* Capture at all edge when receive pwm */
	E_ECAP_CAP_MODE_PULSE_LOW,			/* Capture low level pulse time when receive pwm */
	E_ECAP_CAP_MODE_PULSE_HIGH,			/* Capture high level pulse time when receive pwm */
	E_ECAP_CAP_MODE_MAX,
};

enum Icu_AxeraEcap_PwmPolarity {
	E_ECAP_PWM_POLARITY_LOW = 0,		/* Low level idle */
	E_ECAP_PWM_POLARITY_HIGH,			/* High level idle*/
	E_ECAP_PWM_POLARITY_MAX,
};

enum Icu_AxeraEcap_CapSwitchMode {
	E_ECAP_CAP_SWITCH_MODE_SW =0,		/* capture mode switch by SW */
	E_ECAP_CAP_SWITCH_MODE_HW,			/* capture mode switch by HW */
	E_ECAP_CAP_SWITCH_MODE_MAX,
};

enum Icu_AxeraEcap_IrqMask {
	E_ECAP_IRQ_MASK_CAP = 0,
	E_ECAP_IRQ_MASK_PWM,
	E_ECAP_IRQ_MASK_TIMEOUT,
	E_ECAP_IRQ_MASK_MAX,
};

struct Icu_AxeraEcap_PwmPtr
{
	/**< @brief Number of pwm output
	* Numbers of pwm output[1~96], ecap pwm work in continues mode when this value greater than 8 */
	uint32 u32PwmCycleNum;
	/**< @brief Pwm period info buffer pointer, in us
	* pwm period time in us,support 8 parameter a group */
	uint32 *pPeriodUs;
	/**< @brief Pwm pulse info buffer pointer, in us
	* low level pulse time when polarity mode is high, high level time when polarity low */
	uint32 *pPulseUs;
};

struct Icu_AxeraEcap_CommonInfo {
	enum Icu_AxeraEcap_PadMode ePadMode;				/* pad mode */
	enum Icu_AxeraEcap_PwmPolarity ePwmPolarity;		/* polarity mode */
	enum Icu_AxeraEcap_CapSwitchMode eCapSwitchMode;	/* capture switch mode */
};

struct Icu_AxeraEcap_PwmInfo {
	uint32 u32TxChannels;				/* which channels need pwm output, except USS-Send-Node */
	uint32 u32TxMask;					/* mask tx irq */
	struct Icu_AxeraEcap_PwmPtr *pTxPtr;/* Pwm output parameters, Its sequence corresponds to the configured TX channels in EB in ascending order, such as ecap-ch0, ecap-ch6, ecap-ch11. */
};

struct Icu_AxeraEcap_RecvInfo {
	enum Icu_AxeraEcap_CapMode eCapMode;/* capture mode */
	uint32 u32RxChannels;				/* which channels used for capture */
	uint32 u32RxMask;					/* mask number of rx irq [0~ECAP_IRQ_MASK_MAX_CNT] */
	uint32 u32TimerIdx;									/* which timer used for timeout */
	uint32 u32DataTimeoutUs;							/* timeout time of data */
	uint32 u32StatusTimeoutUs;							/* timeout time of status */
	/* uint32 u32RxbufCnt;					count of rxbuf[] */
	uint32 u32Rxbuf0Size;				/* size of rxbuf[0][] */
	uint32 *pRxbufPtr;					/* data and status buf for USS */
};

typedef struct
{
	/** @brief Assigned Ecap channel id*/
	Icu_Ecap_ChannelType nHwChannel;
	/** @brief Measurement of ICU signal property without using interrupt */
	boolean bSignalMeasure_WithoutInterrupt;
	/** @brief Ecap channel PWM parameters */
	struct Icu_AxeraEcap_PwmInfo *pPwmInfo;
	/** @brief Ecap channel RECV parameters */
	struct Icu_AxeraEcap_RecvInfo *pRecvInfo;
	/** @brief bind Icu channel index */
	uint32 nIcuChannelIdx;
} Icu_Ecap_ChannelConfigType;

/**
* @brief	  eTimer IP specific configuration structure type
*/
typedef struct
{
	/** @brief Number of Ecap channels in the Icu configuration */
	Icu_Ecap_ChannelType nNumChannels;
	struct Icu_AxeraEcap_CommonInfo *pCommInfo;
	/** @brief Pointer to the configured channels for Ecap */
	Icu_Ecap_ChannelConfigType (*pChannelsConfig)[];
} Icu_Ecap_IpConfigType;
/*==================================================================================================
											 ENUMS
==================================================================================================*/

/*==================================================================================================
								 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
								 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
									 FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* ICU_ECAP_TYPES_H */

/** @} */
