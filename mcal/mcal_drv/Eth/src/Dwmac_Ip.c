//PRQA S 0292, 0380, 1006, 1503, 2985, 3332 EOF

/*==================================================================================================
*   Project              : AUTOSAR 4.4
*   Platform             : M57
*   Peripheral           : DWMAC
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/

/**
*   @file
*
*   @addtogroup DWMAC_DRIVER DWMAC Driver
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Dwmac_Ip.h"
#include "Dwmac_Ip_Hw_Access.h"
#include "McalLib.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define DWMAC_IP_VENDOR_ID_C                      212
#define DWMAC_IP_AR_RELEASE_MAJOR_VERSION_C       4
#define DWMAC_IP_AR_RELEASE_MINOR_VERSION_C       4
#define DWMAC_IP_AR_RELEASE_REVISION_VERSION_C    0
#define DWMAC_IP_SW_MAJOR_VERSION_C               1
#define DWMAC_IP_SW_MINOR_VERSION_C               0
#define DWMAC_IP_SW_PATCH_VERSION_C               5

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Checks against Dwmac_Ip.h */
#if (DWMAC_IP_VENDOR_ID_C !=  DWMAC_IP_VENDOR_ID)
	#error "Dwmac_Ip.c and Dwmac_Ip.h have different vendor ids"
#endif
#if (( DWMAC_IP_AR_RELEASE_MAJOR_VERSION_C    !=  DWMAC_IP_AR_RELEASE_MAJOR_VERSION) || \
	( DWMAC_IP_AR_RELEASE_MINOR_VERSION_C    !=  DWMAC_IP_AR_RELEASE_MINOR_VERSION) || \
	( DWMAC_IP_AR_RELEASE_REVISION_VERSION_C !=  DWMAC_IP_AR_RELEASE_REVISION_VERSION))
	#error "AUTOSAR Version Numbers of Dwmac_Ip.c and Dwmac_Ip.h are different"
#endif
#if (( DWMAC_IP_SW_MAJOR_VERSION_C !=  DWMAC_IP_SW_MAJOR_VERSION) || \
	( DWMAC_IP_SW_MINOR_VERSION_C !=  DWMAC_IP_SW_MINOR_VERSION) || \
	( DWMAC_IP_SW_PATCH_VERSION_C !=  DWMAC_IP_SW_PATCH_VERSION))
	#error "Software Version Numbers of Dwmac_Ip.c and Dwmac_Ip.h are different"
#endif

/*******************************************************************************
 * Definitions
 ******************************************************************************/

#define DWMAC_TX_STAT_ERR_MASK    (0x00007F0DU)
#define DWMAC_TX_STAT_TTSS_MASK   (0x00020000U)
#define DWMAC_RX_STAT_ERR_MASK    (0x01F80000U)

#define DWMAC_TDES3_CPC(x)       (((uint32)(((uint32)(x)) << 26U)) & 0x0C000000U)
#define DWMAC_TDES3_CIC(x)       (((uint32)(((uint32)(x)) << 16U)) & 0x00030000U)
#define DWMAC_TDES3_OWN_MASK     (0x80000000U)
#define DWMAC_TDES3_FD_MASK      (0x20000000U)
#define DWMAC_TDES3_LD_MASK      (0x10000000U)

#define DWMAC_TDES2_IOC_MASK     (0x80000000U)
#define DWMAC_TDES2_TTSE_MASK    (0x40000000U)

#define DWMAC_RDES0_IVT_MASK     (0xFFFF0000U)
#define DWMAC_RDES0_IVT_SHIFT    (16U)
#define DWMAC_RDES0_OVT_MASK     (0x0000FFFFU)

#define DWMAC_RDES1_TSA_MASK     (0x00004000U)
#define DWMAC_RDES1_IPCE_MASK    (0x00000080U)
#define DWMAC_RDES1_IPV6_MASK    (0x00000020U)
#define DWMAC_RDES1_IPV4_MASK    (0x00000010U)
#define DWMAC_RDES1_IPHE_MASK    (0x00000008U)
#define DWMAC_RDES1_PT_MASK      (0x00000007U)

#define DWMAC_RDES3_PL_MASK      (0x00007FFFU)
#define DWMAC_RDES3_OWN_MASK     (0x80000000U)
#define DWMAC_RDES3_LD_MASK      (0x10000000U)
#define DWMAC_RDES3_INTE_MASK    (0x40000000U)
#define DWMAC_RDES3_BUF1V_MASK   (0x01000000U)
#define DWMAC_RDES3_RS1V_MASK    (0x04000000U)
#define DWMAC_RDES3_RS0V_MASK    (0x02000000U)

#define DWMAC_RDES3_CTXT_MASK    (0x40000000U)

#define DWMAC_INFO1_CONSUMED_MASK  (0x01000000U)
#define DWMAC_INFO1_LOCKED_MASK    (0x10000000U)
#define DWMAC_INFO1_LENGTH_MASK    (0x00003FFFU)

#define DWMAC_BYTE_5_IN_ADDR_SHIFT   (8U)
#define DWMAC_BYTE_4_IN_ADDR_SHIFT   (0U)
#define DWMAC_BYTE_3_IN_ADDR_SHIFT   (24U)
#define DWMAC_BYTE_2_IN_ADDR_SHIFT   (16U)
#define DWMAC_BYTE_1_IN_ADDR_SHIFT   (8U)
#define DWMAC_BYTE_0_IN_ADDR_SHIFT   (0U)

#define DWMAC_GCRA_LOWER_BTR         ((uint16)0U)
#define DWMAC_GCRA_UPPER_BTR         ((uint16)1U)
#define DWMAC_GCRA_LOWER_CTR         ((uint16)2U)
#define DWMAC_GCRA_UPPER_CTR         ((uint16)3U)
#define DWMAC_GCRA_TER               ((uint16)4U)
#define DWMAC_GCRA_LLR               ((uint16)5U)

#define DWMAC_MAC_HW_ADDRESS1_HIGH_RESET_MASK    (0x0000FFFFU)
#define DWMAC_MAC_HW_ADDRESS1_LOW_RESET_MASK     (0xFFFFFFFFU)

#define DWMAC_SYS_TIME_SEC_MAX_VALUE      (0x100000000U)
#define DWMAC_SYS_TIME_NANOSEC_MAX_VALUE  (0x03B9ACA00U)

#define DWMAC_MAX_WEIGHT_VALUE            (0x64U)

#define DWMAC_BYTE_MASK                   (0xFFU)

#define DWMAC_MDIO_CSR_NO                 (9U)

#define DWMAC_BUFFDESCR_IS_ALIGNED(x)         (((uint32)(x) & (FEATURE_DWMAC_BUFFDESCR_ALIGNMENT_BYTES - 1UL)) == 0UL)
#define DWMAC_BUFF_IS_ALIGNED(x)              (((uint32)(x) & (FEATURE_DWMAC_BUFF_ALIGNMENT_BYTES - 1UL)) == 0UL)
#define DWMAC_BUFFLEN_IS_ALIGNED(x)           (((uint32)(x) & (FEATURE_DWMAC_BUFFLEN_ALIGNMENT_BYTES - 1UL)) == 0UL)
#define DWMAC_TXRINGLEN_IS_BLOCK_ALIGNED(x)   (((uint32)(x) & (FEATURE_DWMAC_TXRINGLEN_ALIGNMENT_BYTES - 1UL)) == 0UL)
#define DWMAC_RXRINGLEN_IS_BLOCK_ALIGNED(x)   (((uint32)(x) & (FEATURE_DWMAC_RXRINGLEN_ALIGNMENT_BYTES - 1UL)) == 0UL)

#define DWMAC_CH_NORMAL_INTERRUPTS   ((uint32)DWMAC_DMA_CH0_STATUS_TI_MASK | (uint32)DWMAC_DMA_CH0_STATUS_TBU_MASK | (uint32)DWMAC_DMA_CH0_STATUS_RI_MASK | \
		(uint32)DWMAC_DMA_CH0_STATUS_ERI_MASK)
#define DWMAC_CH_ABNORMAL_INTERRUPTS ((uint32)DWMAC_DMA_CH0_STATUS_TPS_MASK | (uint32)DWMAC_DMA_CH0_STATUS_RBU_MASK | (uint32)DWMAC_DMA_CH0_STATUS_RPS_MASK | \
		(uint32)DWMAC_DMA_CH0_STATUS_ETI_MASK | (uint32)DWMAC_DMA_CH0_STATUS_FBE_MASK | (uint32)DWMAC_DMA_CH0_STATUS_CDE_MASK)

#if (DWMAC_IP_DEV_ERROR_DETECT == STD_ON)
	#define DWMAC_DEV_ASSERT(x)      DevAssert(x)
#else
	#define DWMAC_DEV_ASSERT(x)
#endif

#define FEATURE_DWMAC_NUM_COUNTER_REG                (uint32)(DWMAC_CTR_NUMBER_OF_COUNTERS)
/*******************************************************************************
 * Variables
 ******************************************************************************/
#define ETH_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Eth_MemMap.h"

/*! @brief Pointers to DWMAC internal driver state for each Instance. */
Dwmac_Ip_StateType *Dwmac_apxState[FEATURE_DWMAC_NUM_INSTANCES] = {NULL_PTR};


#define ETH_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Eth_MemMap.h"

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
#define ETH_START_SEC_CODE
#include "Eth_MemMap.h"

#if (STD_ON == ETH_UPDATE_PHYS_ADDR_FILTER_API)
static uint32 Dwmac_Ip_ComputeCRC32(const uint8 *Mac, uint8 Size);
#endif /* (STD_ON == ETH_UPDATE_PHYS_ADDR_FILTER_API) */

static Dwmac_Ip_StatusType Dwmac_Ip_InitDMA(uint8 Instance,
										  const Dwmac_CtrlConfigType *Config);
static void Dwmac_Ip_InitStateStructure(uint8 Instance,
									   const Dwmac_CtrlConfigType *Config);
static void Dwmac_Ip_InitTxBD(uint8 Instance,
							const Dwmac_Ip_ConfigType *Config,
							const Dwmac_Ip_TxRingConfigType TxRingConfig[]
							);
static void Dwmac_Ip_InitRxBD(uint8 Instance,
							const Dwmac_Ip_ConfigType *Config,
							const Dwmac_Ip_RxRingConfigType RxRingConfig[]
							);

static uint8 Dwmac_Ip_WriteGateControlList(
									uint8 Instance,
									uint16 AddrGateList,
									uint32 Data,
									boolean IsGCLA
										);

static void Dwmac_Ip_InitMTL(uint8 Instance, const Dwmac_CtrlConfigType *Config);

static void Dwmac_Ip_InitMAC(DWMAC_Type *Base,
							const Dwmac_CtrlConfigType *Config);

static void Dwmac_Ip_GetTimestamp(const DWMAC_Type *Base,
								 const Dwmac_Ip_BufferDescriptorType * Bd,
								 Dwmac_Ip_TimestampType * Timestamp);

static boolean Dwmac_Ip_RestoreRxCtxtDescr(Dwmac_Ip_BufferDescriptorType *Bd);

static void Dwmac_Ip_RestoreTxDescr(uint8 Instance);

static void Dwmac_Ip_RestoreRxDescr(uint8 Instance);

static Dwmac_Ip_StatusType Dwmac_Ip_CheckMTLEmpty(
											uint8 Instance,
											uint16 NumQueues,
											boolean IsTransmit
											);

static Dwmac_Ip_PayloadType Dwmac_Ip_GetPayloadType(uint32 PayloadTypeVal);

static void Dwmac_Ip_ReadTimeStampInfo(uint8 Instance,
									  uint8 Ring,
									  Dwmac_Ip_RxInfoType * Info
									  );

/*******************************************************************************
 * Private functions
 ******************************************************************************/

#if (STD_ON == ETH_UPDATE_PHYS_ADDR_FILTER_API)
/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_ComputeCRC32
 * Description   : Computes the CRC32 of a given MAC address.
 *
 *END**************************************************************************/
static uint32 Dwmac_Ip_ComputeCRC32(const uint8 *Mac, uint8 Size)
{
	uint32 Crc = (uint32)0xFFFFFFFFUL;
	uint32 i, j;

	for (i = 0; i < Size; i++)
	{
		Crc = Crc ^ Mac[i];
		for (j = 0; j < 8U; j++)
		{
			if ((Crc & 0x1U) != 0U)
			{
				Crc = (Crc >> 1U) ^ 0xEDB88320U;
			}
			else
			{
				Crc = (Crc >> 1U);
			}
		}
	}

	return ~Crc;
}
#endif /* (STD_ON == ETH_UPDATE_PHYS_ADDR_FILTER_API) */

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_ReadTimeStampInfo
 * Description   : Read timestamp value
 *
 *END**************************************************************************/
static void Dwmac_Ip_ReadTimeStampInfo(uint8 Instance,
									  uint8 Ring,
									  Dwmac_Ip_RxInfoType * Info
									  )
{
	const DWMAC_Type *Base;
	const Dwmac_Ip_ChannelType *ChBase;
	const Dwmac_Ip_BufferDescriptorType *Bd;
	Dwmac_Ip_BufferDescriptorType *ListBd;
	uint16 CurrTimeSecHi;
	uint32 CurrTimeSec;
	uint32 BdSec;

	Base = Dwmac_apxBases[Instance];
	ChBase = Dwmac_apxChBases[Instance][Ring];

	ListBd = (Dwmac_Ip_BufferDescriptorType *)ChBase->DMA_RXDESC_LIST_ADDRESS;
	Bd = Dwmac_apxState[Instance]->RxCurrentDesc[Ring];

	if (((Bd->Des1 & DWMAC_RDES1_TSA_MASK) != 0U) && ((Bd->Des3 & DWMAC_RDES3_LD_MASK) != 0U))
	{
		Bd++;
		Dwmac_apxState[Instance]->RxCurrentDesc[Ring]++;

		/* In case the current BD is the last one, we should look at the first BD for timestamp */
		if ((uint32)Dwmac_apxState[Instance]->RxCurrentDesc[Ring] >= (uint32)&ListBd[ChBase->DMA_RXDESC_RING_LENGTH + 1UL])
		{
			Dwmac_apxState[Instance]->RxCurrentDesc[Ring] = ListBd;
			Bd = ListBd;
		}

		CurrTimeSec = (uint32)(Base->MAC_SYSTEM_TIME_SECONDS);
		CurrTimeSecHi = (uint16)(Base->MAC_SYSTEM_TIME_HIGHER_WORD_SECONDS);
		BdSec = (uint32)(Bd->Des1);

		if (BdSec <= CurrTimeSec)
		{
			Info->Timestamp.secondsHi = CurrTimeSecHi;
		}
		else
		{
			Info->Timestamp.secondsHi = (uint16)(CurrTimeSecHi - 1U);
		}
		Info->Timestamp.seconds = BdSec;
		Info->Timestamp.nanoseconds = (uint32)(Bd->Des0);
	}
	else
	{
		Info->Timestamp.secondsHi = 0U;
		Info->Timestamp.seconds = 0U;
		Info->Timestamp.nanoseconds = 0U;
	}
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_InitDMA
 * Description   : Initializes the DMA subsystem
 *
 * Warning       : DMA_CHx_CONTROL_DSL will fail miserably on platforms with
 *                 128-bit Data bus width. If such a platform is encountered,
 *                 Dwmac_Ip_BufferDescriptorType will have to use four Info
 *                 fields instead of just two.
 *
 *END**************************************************************************/
static Dwmac_Ip_StatusType Dwmac_Ip_InitDMA(uint8 Instance,
										  const Dwmac_CtrlConfigType *Config)
{
	DWMAC_Type *Base;
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_TIMEOUT;
	uint32 TimeoutTicks;

	Base = Dwmac_apxBases[Instance];
	/* Provide a software reset. */
	Base->DMA_MODE |= DWMAC_DMA_MODE_SWR_MASK;

	TimeoutTicks = DWMAC_TIMEOUT_VALUE_US;
	while(1) {
		if ((Base->DMA_MODE & DWMAC_DMA_MODE_SWR_MASK) == 0U)
		{
			Status = DWMAC_STATUS_SUCCESS;
			break;
		}
		if (TimeoutTicks-- == 0U) {
			break;
		}
		Mcal_DelayUs(100);
	}

	if (Status == DWMAC_STATUS_SUCCESS)
	{
		/* Initialize the global DMA registers. */
	#if FEATURE_DWMAC_DATA_BUS_AXI
		Base->DMA_MODE = DWMAC_DMA_MODE_INTM(1) | DWMAC_DMA_MODE_DSPW(1);

		/* Workaround for Errata ERR050614 */
		#if defined(ERR_IPV_DWMAC_E050614)
			#if (STD_ON == ERR_IPV_DWMAC_E050614)
				Base->DMA_MODE &= ~DWMAC_DMA_MODE_DSPW(1);
			#endif
		#endif

	#else
		Base->DMA_MODE = DWMAC_DMA_MODE_INTM(1);
	#endif

	#if FEATURE_DWMAC_DATA_BUS_AXI
		/* Each Tx DMA channel can have 2 outstanding read requests per channel */
		/* All Rx DMA channels can have 1 oustanding write request to avoid loss of bandwidth in early burst termination scenarios */
		Base->DMA_SYSBUS_MODE = DWMAC_DMA_SYSBUS_MODE_RD_OSR_LMT(((uint32)Config->Dwmac_pCtrlConfig->TxRingCount * 2U) - 1U) |
								DWMAC_DMA_SYSBUS_MODE_WR_OSR_LMT(0U) |
								DWMAC_DMA_SYSBUS_MODE_AAL(1U) |
								DWMAC_DMA_SYSBUS_MODE_BLEN32(1U);
	#else
		Base->DMA_SYSBUS_MODE = DWMAC_DMA_SYSBUS_MODE_AAL(1U);
	#endif

		Dwmac_Ip_InitTxBD(Instance, Config->Dwmac_pCtrlConfig, Config->Dwmac_paCtrlTxRingConfig);
		Dwmac_Ip_InitRxBD(Instance, Config->Dwmac_pCtrlConfig, Config->Dwmac_paCtrlRxRingConfig);
	}

	return Status;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_WriteGateControlList
 * Description   : Initializes value to Gate Control List.
 *
 *END**************************************************************************/
static uint8 Dwmac_Ip_WriteGateControlList(
									uint8 Instance,
									uint16 AddrGateList,
									uint32 Data,
									boolean IsGCLA
										)
{
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_TIMEOUT;
	uint32 TimeoutTicks;
	uint8 u8ErrorNum = 0U;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Dwmac_apxBases[Instance]->MTL_EST_GCL_DATA = DWMAC_MTL_EST_GCL_DATA_GCD(Data);

	Dwmac_apxBases[Instance]->MTL_EST_GCL_CONTROL = DWMAC_MTL_EST_GCL_CONTROL_ADDR(AddrGateList);

	if ((boolean)FALSE == IsGCLA)
	{
		Dwmac_apxBases[Instance]->MTL_EST_GCL_CONTROL |= DWMAC_MTL_EST_GCL_CONTROL_GCRR_MASK;
	}
	else
	{
		Dwmac_apxBases[Instance]->MTL_EST_GCL_CONTROL &= ~DWMAC_MTL_EST_GCL_CONTROL_GCRR_MASK;
	}

	Dwmac_apxBases[Instance]->MTL_EST_GCL_CONTROL |= DWMAC_MTL_EST_GCL_CONTROL_R1W0(0U);

	Dwmac_apxBases[Instance]->MTL_EST_GCL_CONTROL |= DWMAC_MTL_EST_GCL_CONTROL_SRWO_MASK;

	/* Add fault label for testing */
	#ifdef MCAL_ENABLE_FAULT_INJECTION
		MCAL_FAULT_INJECTION_POINT(ETH_WRITE_GATE_CONTROLIST_TIMEOUT);
	#endif

	TimeoutTicks = DWMAC_TIMEOUT_VALUE_US;
	while(1) {
		if ((Dwmac_apxBases[Instance]->MTL_EST_GCL_CONTROL & DWMAC_MTL_EST_GCL_CONTROL_SRWO_MASK) == 0U)
		{
			Status = DWMAC_STATUS_SUCCESS;
			break;
		}
		if (TimeoutTicks-- == 0U) {
			break;
		}
		Mcal_DelayUs(100);
	}

	u8ErrorNum = ((DWMAC_STATUS_TIMEOUT == Status) ? ((uint8)1U) : ((uint8)0U));

	return u8ErrorNum;
}
/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_InitMTL
 * Description   : Initializes the MTL subsystem
 *
 *END**************************************************************************/
static void Dwmac_Ip_InitMTL(uint8 Instance,
							const Dwmac_CtrlConfigType *Config)
{
	uint32 FifoSize;
	uint8 i;

	/* Set the global Tx Scheduling Algorithm affecting all Tx Queues */
	Dwmac_apxBases[Instance]->MTL_OPERATION_MODE = DWMAC_MTL_OPERATION_MODE_SCHALG((uint32)(Config->Dwmac_pCtrlConfig->TxSchedAlgo));

	/* Configure MTL Tx Queues */
	for (i = 0U; i < Config->Dwmac_pCtrlConfig->TxRingCount; ++i)
	{
		FifoSize = (uint32)Config->Dwmac_paCtrlTxRingConfig[i].RingSize * Config->Dwmac_paCtrlTxRingConfig[i].BufferLen;

		if (DWMAC_OP_MODE_DCB_GEN == Config->Dwmac_paCtrlTxRingConfig[i].QueueOpMode)
		{
			DWMAC_SetTxQueueQuantumWeight(Dwmac_apxQueueBases[Instance][i], Config->Dwmac_paCtrlTxRingConfig[i].Weight);
		}
		else if ((DWMAC_OP_MODE_AVB == Config->Dwmac_paCtrlTxRingConfig[i].QueueOpMode) && (i > 0U))
		{
			DWMAC_SetTxQueueQuantumWeight(Dwmac_apxQueueBases[Instance][i], Config->Dwmac_paCtrlTxRingConfig[i].IdleSlopeCredit);
			DWMAC_SetTxQueueCreditBasedShaper(Dwmac_apxQueueBases[Instance][i],
											 Config->Dwmac_paCtrlTxRingConfig[i].SendSlopeCredit,
											 Config->Dwmac_paCtrlTxRingConfig[i].HiCredit,
											 Config->Dwmac_paCtrlTxRingConfig[i].LoCredit);
		}
		else
		{
			/* do nothing */
		}

		/* Enable the Tx Queue in the given mode and set its size  */
		DWMAC_SetTxQueueOperationMode(Dwmac_apxQueueBases[Instance][i], Config->Dwmac_paCtrlTxRingConfig[i].QueueOpMode, FifoSize);
	}


	/* Set default scheduling algorithm for Rx as Strict priority. */
	Dwmac_apxBases[Instance]->MTL_OPERATION_MODE &= ~DWMAC_MTL_OPERATION_MODE_RAA_MASK;

	/* Set 1:1 mapping between Rx Queues and Rx DMA Channels */
	DWMAC_SetRxQueuesDmaChMap(Dwmac_apxBases[Instance], Config->Dwmac_pCtrlConfig->RxRingCount);

	/* Configure MTL Rx Queues */
	for (i = 0U; i < Config->Dwmac_pCtrlConfig->RxRingCount; ++i)
	{
		FifoSize = (uint32)Config->Dwmac_paCtrlRxRingConfig[i].RingSize * Config->Dwmac_paCtrlRxRingConfig[i].BufferLen;

		/* Set the size of the Rx Queue */
		DWMAC_SetRxQueueOperationMode(Dwmac_apxQueueBases[Instance][i], FifoSize);

		/* Enable the Rx Queue for generic traffic with the given VLAN priorities */
		DWMAC_EnableRxQueue(Dwmac_apxBases[Instance], Config->Dwmac_paCtrlRxRingConfig[i].PriorityMask, i);
	}

}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_InitMAC
 * Description   : Initializes the MAC subsystem
 *
 *END**************************************************************************/
static void Dwmac_Ip_InitMAC(DWMAC_Type *Base,
							const Dwmac_CtrlConfigType *Config)
{
	Base->MAC_Q0_TX_FLOW_CTRL = 0U;

	Base->MAC_INTERRUPT_ENABLE = Config->Dwmac_pCtrlConfig->Interrupts;

	Base->MAC_CONFIGURATION = Config->Dwmac_pCtrlConfig->MacConfig;
	Base->MAC_CONFIGURATION |= (uint32)(((uint32)Config->Dwmac_pCtrlConfig->Speed) << DWMAC_MAC_CONFIGURATION_FES_SHIFT);
	Base->MAC_CONFIGURATION |= DWMAC_MAC_CONFIGURATION_DM(Config->Dwmac_pCtrlConfig->Duplex);
	if ((boolean)TRUE == Config->Dwmac_pCtrlConfig->EnableCtrl)
	{
		Base->MAC_CONFIGURATION |= DWMAC_MAC_CONFIGURATION_TE_MASK | DWMAC_MAC_CONFIGURATION_RE_MASK;
	}

	/* Set MAC packet filter. */
	Base->MAC_PACKET_FILTER = Config->Dwmac_pCtrlConfig->MacPktFilterConfig;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_InitStateStructure
 * Description   : Initializes State Structure
 *
 *END**************************************************************************/
static void Dwmac_Ip_InitStateStructure(uint8 Instance,
									   const Dwmac_CtrlConfigType *Config)
{
	uint8 i;

	/* Initialize state structure. */
	Config->Dwmac_pCtrlState->Callback    = Config->Dwmac_pCtrlConfig->Callback;
	Config->Dwmac_pCtrlState->RxRingCount = Config->Dwmac_pCtrlConfig->RxRingCount;
	Config->Dwmac_pCtrlState->TxRingCount = Config->Dwmac_pCtrlConfig->TxRingCount;
	Config->Dwmac_pCtrlState->EnableMDIO = FALSE;
	Config->Dwmac_pCtrlState->PPSinCallback = Config->Dwmac_pCtrlConfig->PPSinCallbackFunc;
	Config->Dwmac_pCtrlState->PPSoutCallback = Config->Dwmac_pCtrlConfig->PPSoutCallbackFunc;
	for (i = 0; i < Config->Dwmac_pCtrlConfig->RxRingCount; i++)
	{
		Config->Dwmac_pCtrlState->RxChCallback[i]  = Config->Dwmac_paCtrlRxRingConfig[i].Callback;
		Config->Dwmac_pCtrlState->RxCurrentDesc[i] = Config->Dwmac_paCtrlRxRingConfig[i].RingDesc;
		Config->Dwmac_pCtrlState->RxAllocDesc[i]   = Config->Dwmac_paCtrlRxRingConfig[i].RingDesc;
	}
	for (i = 0; i < Config->Dwmac_pCtrlConfig->TxRingCount; i++)
	{
		Config->Dwmac_pCtrlState->TxChCallback[i]  = Config->Dwmac_paCtrlTxRingConfig[i].Callback;
		Config->Dwmac_pCtrlState->TxCurrentDesc[i] = Config->Dwmac_paCtrlTxRingConfig[i].RingDesc;
	}

	Dwmac_apxState[Instance] = Config->Dwmac_pCtrlState;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_InitTxBD
 * Description   : Initializes Tx Buffer Descriptor
 *
 *END**************************************************************************/
static void Dwmac_Ip_InitTxBD(uint8 Instance,
							const Dwmac_Ip_ConfigType *Config,
							const Dwmac_Ip_TxRingConfigType TxRingConfig[]
							)
{
	uint8 i;
	uint16 j;

	/* Configure Transmit Ring */
	for (i = 0U; i < Config->TxRingCount; i++)
	{
		for (j = 0U; j < TxRingConfig[i].RingSize; j++)
		{
			TxRingConfig[i].RingDesc[j].Des0  = (TxRingConfig[i].Buffer != NULL_PTR)? (uint32)(&TxRingConfig[i].Buffer[TxRingConfig[i].BufferLen * j]) : 0U;
			TxRingConfig[i].RingDesc[j].Des1  = 0U;
			TxRingConfig[i].RingDesc[j].Des2  = 0U;
			TxRingConfig[i].RingDesc[j].Des3  = 0U;
			TxRingConfig[i].RingDesc[j].Info0 = 0U;
			TxRingConfig[i].RingDesc[j].Info1 = (uint32)((uint32)TxRingConfig[i].BufferLen & DWMAC_INFO1_LENGTH_MASK);
		}

		/* Initialize transmit descriptor list address and tail pointer */
		Dwmac_apxChBases[Instance][i]->DMA_TXDESC_TAIL_POINTER = (uint32)TxRingConfig[i].RingDesc;
		Dwmac_apxChBases[Instance][i]->DMA_TXDESC_LIST_ADDRESS = (uint32)TxRingConfig[i].RingDesc;

		/* Program the Transmit Ring length register */
		Dwmac_apxChBases[Instance][i]->DMA_TXDESC_RING_LENGTH = ((uint32)TxRingConfig[i].RingSize) - 1UL;

		/* Program the settings of the following registers for the parameters like maximum burst-length (PBL)
			initiated by DMA, descriptor skip lengths, OSP, and so on */
		if (32U < TxRingConfig[i].DmaBurstLength)
		{
			Dwmac_apxChBases[Instance][i]->DMA_CONTROL = DWMAC_DMA_CH0_CONTROL_DSL(8U / FEATURE_DWMAC_DATA_BUS_WIDTH_BYTES) | DWMAC_DMA_CH0_CONTROL_PBLx8(1);
			Dwmac_apxChBases[Instance][i]->DMA_TX_CONTROL = DWMAC_DMA_CH0_TX_CONTROL_TxPBL((uint32)TxRingConfig[i].DmaBurstLength / 8U) | DWMAC_DMA_CH0_TX_CONTROL_OSF(1);
		}
		else
		{
			Dwmac_apxChBases[Instance][i]->DMA_CONTROL = DWMAC_DMA_CH0_CONTROL_DSL(8U / FEATURE_DWMAC_DATA_BUS_WIDTH_BYTES);
			Dwmac_apxChBases[Instance][i]->DMA_TX_CONTROL = DWMAC_DMA_CH0_TX_CONTROL_TxPBL(TxRingConfig[i].DmaBurstLength) | DWMAC_DMA_CH0_TX_CONTROL_OSF(1);
		}

		/* Enable the interrupts */
		Dwmac_apxChBases[Instance][i]->DMA_INTERRUPT_ENABLE = TxRingConfig[i].Interrupts |
				(((TxRingConfig[i].Interrupts & DWMAC_CH_NORMAL_INTERRUPTS) != 0U) ? (uint32)DWMAC_DMA_CH0_INTERRUPT_ENABLE_NIE_MASK : 0U) |
				(((TxRingConfig[i].Interrupts & DWMAC_CH_ABNORMAL_INTERRUPTS) != 0U) ? (uint32)DWMAC_DMA_CH0_INTERRUPT_ENABLE_AIE_MASK : 0U);

		if ((boolean)TRUE == Config->EnableCtrl)
		{
			/* Start the Transmit DMA */
			Dwmac_apxChBases[Instance][i]->DMA_TX_CONTROL |= DWMAC_DMA_CH0_TX_CONTROL_ST_MASK;
		}
	}
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_InitRxBD
 * Description   : Initializes Rx Buffer Descriptor
 *
 *END**************************************************************************/
static void Dwmac_Ip_InitRxBD(uint8 Instance,
							const Dwmac_Ip_ConfigType *Config,
							const Dwmac_Ip_RxRingConfigType RxRingConfig[]
							)
{
	uint8 i;
	uint16 j;

	/* Configure Receive Ring */
	for (i = 0U; i < Config->RxRingCount; i++)
	{
		for (j = 0U; j < RxRingConfig[i].RingSize; j++)
		{
			if (RxRingConfig[i].Buffer != NULL_PTR)
			{
				RxRingConfig[i].RingDesc[j].Des0  = (uint32)(&RxRingConfig[i].Buffer[RxRingConfig[i].BufferLen * j]);
				RxRingConfig[i].RingDesc[j].Des1  = 0U;
				RxRingConfig[i].RingDesc[j].Des2  = 0U;
				RxRingConfig[i].RingDesc[j].Info0 = RxRingConfig[i].RingDesc[j].Des0;
				RxRingConfig[i].RingDesc[j].Info1 = (uint32)((uint32)RxRingConfig[i].BufferLen & DWMAC_INFO1_LENGTH_MASK);
				RxRingConfig[i].RingDesc[j].Des3  = DWMAC_RDES3_OWN_MASK | DWMAC_RDES3_INTE_MASK | DWMAC_RDES3_BUF1V_MASK;
			}
			else
			{
				RxRingConfig[i].RingDesc[j].Des0  = 0U;
				RxRingConfig[i].RingDesc[j].Des1  = 0U;
				RxRingConfig[i].RingDesc[j].Des2  = 0U;
				RxRingConfig[i].RingDesc[j].Info0 = 0U;
				RxRingConfig[i].RingDesc[j].Info1 = (uint32)((uint32)RxRingConfig[i].BufferLen & DWMAC_INFO1_LENGTH_MASK);
				RxRingConfig[i].RingDesc[j].Des3  = DWMAC_RDES3_INTE_MASK | DWMAC_RDES3_BUF1V_MASK;
			}
		}

		/* Initialize transmit descriptor list address and tail pointer */
		Dwmac_apxChBases[Instance][i]->DMA_RXDESC_TAIL_POINTER = (uint32)(&RxRingConfig[i].RingDesc[RxRingConfig[i].RingSize]);
		Dwmac_apxChBases[Instance][i]->DMA_RXDESC_LIST_ADDRESS = (uint32)RxRingConfig[i].RingDesc;

		/* Program the Transmit Ring length register */
		Dwmac_apxChBases[Instance][i]->DMA_RXDESC_RING_LENGTH = ((uint32)RxRingConfig[i].RingSize) - 1UL;

		/* Program the settings of the following registers for the parameters like maximum burst-length (PBL)
			initiated by DMA, descriptor skip lengths, RBSZ, and so on */
		Dwmac_apxChBases[Instance][i]->DMA_CONTROL = DWMAC_DMA_CH0_CONTROL_DSL(8U / FEATURE_DWMAC_DATA_BUS_WIDTH_BYTES);

		if (32U < RxRingConfig[i].DmaBurstLength)
		{
			Dwmac_apxChBases[Instance][i]->DMA_CONTROL = DWMAC_DMA_CH0_CONTROL_DSL(8U / FEATURE_DWMAC_DATA_BUS_WIDTH_BYTES) | DWMAC_DMA_CH0_CONTROL_PBLx8(1);
			Dwmac_apxChBases[Instance][i]->DMA_RX_CONTROL = DWMAC_DMA_CH0_RX_CONTROL_RxPBL((uint32)RxRingConfig[i].DmaBurstLength / 8U) | DWMAC_DMA_CH0_RX_CONTROL_RBSZ_13_y(((uint32)RxRingConfig[i].BufferLen) >> FEATURE_DWMAC_LOG2_DATA_BUS_WIDTH_BYTES);
		}
		else
		{
			Dwmac_apxChBases[Instance][i]->DMA_CONTROL = DWMAC_DMA_CH0_CONTROL_DSL(8U / FEATURE_DWMAC_DATA_BUS_WIDTH_BYTES);
			Dwmac_apxChBases[Instance][i]->DMA_RX_CONTROL = DWMAC_DMA_CH0_RX_CONTROL_RxPBL(RxRingConfig[i].DmaBurstLength) | DWMAC_DMA_CH0_RX_CONTROL_RBSZ_13_y(((uint32)RxRingConfig[i].BufferLen) >> FEATURE_DWMAC_LOG2_DATA_BUS_WIDTH_BYTES);
		}

		/* Enable the interrupts */
		Dwmac_apxChBases[Instance][i]->DMA_INTERRUPT_ENABLE |= RxRingConfig[i].Interrupts |
				(((RxRingConfig[i].Interrupts & DWMAC_CH_NORMAL_INTERRUPTS) != 0U) ? (uint32)DWMAC_DMA_CH0_INTERRUPT_ENABLE_NIE_MASK : 0U) |
				(((RxRingConfig[i].Interrupts & DWMAC_CH_ABNORMAL_INTERRUPTS) != 0U) ? (uint32)DWMAC_DMA_CH0_INTERRUPT_ENABLE_AIE_MASK : 0U);

		if ((boolean)TRUE == Config->EnableCtrl)
		{
			/* Start the Receive DMA */
			Dwmac_apxChBases[Instance][i]->DMA_RX_CONTROL |= DWMAC_DMA_CH0_RX_CONTROL_SR_MASK;
		}
	}
}
/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_GetTimestamp
 * Description   : Gets the Timestamp from a buffer descriptor
 *
 *END**************************************************************************/
static void Dwmac_Ip_GetTimestamp(const DWMAC_Type *Base,
								 const Dwmac_Ip_BufferDescriptorType * Bd,
								 Dwmac_Ip_TimestampType * Timestamp)
{
	uint16 CurrTimeSecHi;
	uint32 CurrTimeSec;
	uint32 BdSec;

	if ((Bd->Des3 & DWMAC_TX_STAT_TTSS_MASK) != 0U)
	{
		CurrTimeSec = (uint32)(Base->MAC_SYSTEM_TIME_SECONDS);
		CurrTimeSecHi = (uint16)(Base->MAC_SYSTEM_TIME_HIGHER_WORD_SECONDS);
		BdSec = (uint32)(Bd->Des1);

		if (BdSec <= CurrTimeSec)
		{
			Timestamp->secondsHi = CurrTimeSecHi;
		}
		else
		{
			Timestamp->secondsHi = (uint16)(CurrTimeSecHi - 1U);
		}
		Timestamp->seconds = BdSec;
		Timestamp->nanoseconds = (uint32)(Bd->Des0);
	}
	else
	{
		Timestamp->secondsHi = 0U;
		Timestamp->seconds = 0U;
		Timestamp->nanoseconds = 0U;
	}
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_RestoreRxCtxtDescr
 * Description   : Restores an Rx descriptor to be used for reception.
 *
 *END**************************************************************************/
static boolean Dwmac_Ip_RestoreRxCtxtDescr(Dwmac_Ip_BufferDescriptorType *Bd)
{
	boolean restored = FALSE;

	DWMAC_DEV_ASSERT((Bd->Des3 & DWMAC_RDES3_OWN_MASK)  == 0U);
	DWMAC_DEV_ASSERT((Bd->Des3 & DWMAC_RDES3_CTXT_MASK) != 0U);

	if (Bd->Info0 != 0U)
	{
		Bd->Des0  = Bd->Info0;
		Bd->Des1  = 0U;
		Bd->Des2  = 0U;
		Bd->Info1 &= ~DWMAC_INFO1_CONSUMED_MASK;
		Bd->Des3  = DWMAC_RDES3_OWN_MASK | DWMAC_RDES3_INTE_MASK | DWMAC_RDES3_BUF1V_MASK;

		restored = TRUE;
	}

	return restored;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_RestoreTxDescr
 * Description   : Restores a Tx descriptor to be used for transmit.
 *
 *END**************************************************************************/
static void Dwmac_Ip_RestoreTxDescr(uint8 Instance)
{
	Dwmac_Ip_BufferDescriptorType *ListBd;
	uint32 i;
	uint32 j;

	for (i = 0U; i < Dwmac_apxState[Instance]->TxRingCount; i++)
	{
		ListBd = (Dwmac_Ip_BufferDescriptorType *)Dwmac_apxChBases[Instance][i]->DMA_TXDESC_LIST_ADDRESS;
		for (j = 0U; j <= Dwmac_apxChBases[Instance][i]->DMA_TXDESC_RING_LENGTH; ++j)
		{
			if (0U != ListBd[j].Info0)
			{
				ListBd[j].Des0  = ListBd[j].Info0;
				ListBd[j].Info0 = 0U;
			}

			ListBd[j].Des3  &= ~DWMAC_TDES3_OWN_MASK;
			ListBd[j].Info1 &= ~DWMAC_INFO1_LOCKED_MASK;
		}
	}
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_RestoreRxDescr
 * Description   : Restores an Rx descriptor to be used for reception.
 *
 *END**************************************************************************/
static void Dwmac_Ip_RestoreRxDescr(uint8 Instance)
{
	Dwmac_Ip_BufferDescriptorType *ListBd;
	uint32 i;
	uint32 j;

	for (i = 0U; i < Dwmac_apxState[Instance]->RxRingCount; i++)
	{
		ListBd = (Dwmac_Ip_BufferDescriptorType *)Dwmac_apxChBases[Instance][i]->DMA_RXDESC_LIST_ADDRESS;
		for (j = 0U; j <= Dwmac_apxChBases[Instance][i]->DMA_RXDESC_RING_LENGTH; ++j)
		{
			ListBd[j].Des0   = ListBd[j].Info0;
			ListBd[j].Info1 &= ~DWMAC_INFO1_CONSUMED_MASK;
			ListBd[j].Des3   = (ListBd[j].Info0 != 0U)?
							   (DWMAC_RDES3_OWN_MASK | DWMAC_RDES3_INTE_MASK | DWMAC_RDES3_BUF1V_MASK):
							   (                      DWMAC_RDES3_INTE_MASK | DWMAC_RDES3_BUF1V_MASK);
		}
	}
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_CheckMTLEmpty
 * Description   : Check MTL Tx/Rx empty or not.
 *
 *END**************************************************************************/
static Dwmac_Ip_StatusType Dwmac_Ip_CheckMTLEmpty(
												uint8 Instance,
												uint16 NumQueues,
												boolean IsTransmit
												)
{
	uint32 TimeoutTicks;
	boolean TimeoutOccurred;
	boolean QueueEmpty;
	uint16 i;

	TimeoutOccurred = FALSE;

	for (i = 0U; (i < NumQueues) && (boolean)TRUE != TimeoutOccurred; i++)
	{
		TimeoutTicks = DWMAC_TIMEOUT_VALUE_US;
		while(1) {
			/* Check MTL queue is empty */
			if ((boolean)TRUE == IsTransmit)
			{
				QueueEmpty      = (boolean)((Dwmac_apxQueueBases[Instance][i]->MTL_TXQ_DEBUG & DWMAC_MTL_TXQ0_DEBUG_TXQSTS_MASK) == 0U);
			}
			else
			{
				QueueEmpty      = (boolean)((Dwmac_apxQueueBases[Instance][i]->MTL_RXQ_DEBUG & DWMAC_MTL_RXQ0_DEBUG_RXQSTS_MASK) == 0U);
			}
			if((boolean)TRUE == QueueEmpty) {
				break;
			}
			if (TimeoutTicks-- == 0U) {
				TimeoutOccurred = TRUE;
				break;
			}
			Mcal_DelayUs(100);
		}
	}

	return ((TimeoutOccurred == (boolean)TRUE)? (DWMAC_STATUS_TIMEOUT) : (DWMAC_STATUS_SUCCESS));
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_GetPayloadType
 * Description   : Get payload type of Rx frame.
 *
 *END**************************************************************************/
static Dwmac_Ip_PayloadType Dwmac_Ip_GetPayloadType(uint32 PayloadTypeVal)
{
	Dwmac_Ip_PayloadType PayloadType;

	if (1U == PayloadTypeVal)
	{
		PayloadType = DWMAC_IP_PAYLOAD_TYPE_UDP;
	}
	else if (2U == PayloadTypeVal)
	{
		PayloadType = DWMAC_IP_PAYLOAD_TYPE_TCP;
	}
	else if (3U == PayloadTypeVal)
	{
		PayloadType = DWMAC_IP_PAYLOAD_TYPE_ICMP;
	}
	else
	{
		PayloadType = DWMAC_IP_PAYLOAD_TYPE_UNKNOWN;
	}

	return PayloadType;
}


/*******************************************************************************
 * Code
 ******************************************************************************/

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_Init
 * Description   : Initializes the DWMAC module
 * implements     Dwmac_Ip_Init_Activity
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_Init(uint8 Instance,
								const Dwmac_CtrlConfigType *Config)
{
	DWMAC_Type *Base;
	Dwmac_Ip_StatusType Status;
#if (DWMAC_IP_DEV_ERROR_DETECT == STD_ON)
	uint32 i;
#endif

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Config                          != NULL_PTR);
	DWMAC_DEV_ASSERT(Config->Dwmac_pCtrlState         != NULL_PTR);
	DWMAC_DEV_ASSERT(Config->Dwmac_pCtrlConfig        != NULL_PTR);
	DWMAC_DEV_ASSERT(Config->Dwmac_paCtrlRxRingConfig != NULL_PTR);
	DWMAC_DEV_ASSERT(Config->Dwmac_paCtrlTxRingConfig != NULL_PTR);
	DWMAC_DEV_ASSERT(Config->Dwmac_pau8CtrlPhysAddr   != NULL_PTR);
	DWMAC_DEV_ASSERT((Config->Dwmac_pCtrlConfig->RxRingCount > 0U) && (Config->Dwmac_pCtrlConfig->RxRingCount <= FEATURE_DWMAC_NUM_CHANNELS));
	DWMAC_DEV_ASSERT((Config->Dwmac_pCtrlConfig->TxRingCount > 0U) && (Config->Dwmac_pCtrlConfig->TxRingCount <= FEATURE_DWMAC_NUM_CHANNELS));

#if (DWMAC_IP_DEV_ERROR_DETECT == STD_ON)
	for (i = 0U; i < Config->Dwmac_pCtrlConfig->RxRingCount; ++i)
	{
		DWMAC_DEV_ASSERT(Config->Dwmac_paCtrlRxRingConfig[i].RingDesc != NULL_PTR);
		DWMAC_DEV_ASSERT(Config->Dwmac_paCtrlRxRingConfig[i].RingSize > 1U);
		DWMAC_DEV_ASSERT(DWMAC_BUFFDESCR_IS_ALIGNED(Config->Dwmac_paCtrlRxRingConfig[i].RingDesc));
		DWMAC_DEV_ASSERT((Config->Dwmac_paCtrlRxRingConfig[i].Buffer == NULL_PTR) || DWMAC_BUFF_IS_ALIGNED(Config->Dwmac_paCtrlRxRingConfig[i].Buffer));
		DWMAC_DEV_ASSERT(DWMAC_BUFFLEN_IS_ALIGNED(Config->Dwmac_paCtrlRxRingConfig[i].BufferLen));
		DWMAC_DEV_ASSERT(DWMAC_RXRINGLEN_IS_BLOCK_ALIGNED((uint32)Config->Dwmac_paCtrlRxRingConfig[i].RingSize * Config->Dwmac_paCtrlRxRingConfig[i].BufferLen));
	}


	for (i = 0U; i < Config->Dwmac_pCtrlConfig->TxRingCount; ++i)
	{
		DWMAC_DEV_ASSERT(Config->Dwmac_paCtrlTxRingConfig[i].RingDesc != NULL_PTR);
		DWMAC_DEV_ASSERT(Config->Dwmac_paCtrlTxRingConfig[i].RingSize > 1U);
		DWMAC_DEV_ASSERT(DWMAC_BUFFDESCR_IS_ALIGNED(Config->Dwmac_paCtrlTxRingConfig[i].RingDesc));
		DWMAC_DEV_ASSERT((Config->Dwmac_paCtrlTxRingConfig[i].Buffer == NULL_PTR) || DWMAC_BUFF_IS_ALIGNED(Config->Dwmac_paCtrlTxRingConfig[i].Buffer));
		DWMAC_DEV_ASSERT(DWMAC_BUFFLEN_IS_ALIGNED(Config->Dwmac_paCtrlTxRingConfig[i].BufferLen));
		DWMAC_DEV_ASSERT(DWMAC_TXRINGLEN_IS_BLOCK_ALIGNED((uint32)Config->Dwmac_paCtrlTxRingConfig[i].RingSize * Config->Dwmac_paCtrlTxRingConfig[i].BufferLen));
	}

#endif

	Base   = Dwmac_apxBases[Instance];

	/* Initialize hardware module. */
	Status = Dwmac_Ip_InitDMA(Instance, Config);
	if (Status == DWMAC_STATUS_SUCCESS)
	{
		Dwmac_Ip_InitMTL(Instance, Config);
		Dwmac_Ip_SetMacAddr(Instance, Config->Dwmac_pau8CtrlPhysAddr);
		Dwmac_Ip_InitMAC(Base, Config);
		Dwmac_Ip_InitStateStructure(Instance, Config);
	}
	return Status;
}
/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_TxTimeAwareShaperInit
 * Description   : Install duration time for transmit frame
 *
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_TxTimeAwareShaperInit(uint8 Instance,
								const Dwmac_CtrlConfigType *Config
								)
{
	uint8 ErrorCnt = 0U;
	uint16 GateListNum;
	uint32 WriteData;
	Dwmac_Ip_StatusType Status;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Config != NULL_PTR);
	DWMAC_DEV_ASSERT(Config->Dwmac_pCtrlTxTimeAwareShaper != NULL_PTR);

	/*Check Preemption supported or not*/
	if ((uint16)0U != Config->Dwmac_pCtrlTxTimeAwareShaper->ReleaseAdvanceTime)
	{
		Dwmac_apxBases[Instance]->MAC_FPE_CTRL_STS = DWMAC_MAC_FPE_CTRL_STS_EFPE_MASK;

		Dwmac_apxBases[Instance]->MTL_FPE_CTRL_STS = DWMAC_MTL_FPE_CTRL_STS_PEC(Config->Dwmac_pCtrlTxTimeAwareShaper->PreemptionClassic);

		Dwmac_apxBases[Instance]->MTL_FPE_ADVANCE = DWMAC_MTL_FPE_ADVANCE_HADV(Config->Dwmac_pCtrlTxTimeAwareShaper->HoldAdvanceTime) | DWMAC_MTL_FPE_ADVANCE_RADV(Config->Dwmac_pCtrlTxTimeAwareShaper->ReleaseAdvanceTime);
	}

	for (GateListNum = 0U; GateListNum < Config->Dwmac_pCtrlTxTimeAwareShaper->GateControlDepth; GateListNum++)
	{
		WriteData = ((uint32)Config->Dwmac_pCtrlTxTimeAwareShaper->GateControlList[GateListNum].GateControl << 24U) | Config->Dwmac_pCtrlTxTimeAwareShaper->GateControlList[GateListNum].TimeInterval;
		/* Write value to Gate Control List*/
		ErrorCnt += Dwmac_Ip_WriteGateControlList(Instance, GateListNum, WriteData, (boolean)TRUE);
	}

	/* Write value to BTR (upper Base Time register)*/
	ErrorCnt += Dwmac_Ip_WriteGateControlList(Instance, DWMAC_GCRA_UPPER_BTR, Config->Dwmac_pCtrlTxTimeAwareShaper->BaseTimeSecond, (boolean)FALSE);

	/* Write value to BTR (lower Base Time register)*/
	ErrorCnt += Dwmac_Ip_WriteGateControlList(Instance, DWMAC_GCRA_LOWER_BTR, Config->Dwmac_pCtrlTxTimeAwareShaper->BaseTimeNanoSecond, (boolean)FALSE);

	/* Write value to CTR (upper Cycle Time register)*/
	ErrorCnt += Dwmac_Ip_WriteGateControlList(Instance, DWMAC_GCRA_UPPER_CTR, Config->Dwmac_pCtrlTxTimeAwareShaper->CycleTimeSecond, (boolean)FALSE);

	/* Write value to CTR (lower Cycle Time register)*/
	ErrorCnt += Dwmac_Ip_WriteGateControlList(Instance, DWMAC_GCRA_LOWER_CTR, Config->Dwmac_pCtrlTxTimeAwareShaper->CycleTimeNanoSecond, (boolean)FALSE);

	/* Write value to TER (Time extension register)*/
	ErrorCnt += Dwmac_Ip_WriteGateControlList(Instance, DWMAC_GCRA_TER, Config->Dwmac_pCtrlTxTimeAwareShaper->ExtendedTime, (boolean)FALSE);

	/* Write value to LLR (List Length register)*/
	ErrorCnt += Dwmac_Ip_WriteGateControlList(Instance, DWMAC_GCRA_LLR, (uint32)Config->Dwmac_pCtrlTxTimeAwareShaper->GateControlDepth, (boolean)FALSE);

	Dwmac_apxBases[Instance]->MTL_EST_CONTROL = DWMAC_MTL_EST_CONTROL_SSWL_MASK | DWMAC_MTL_EST_CONTROL_EEST_MASK;

	/* Workaround for Errata ERR050705*/
#if defined(ERR_IPV_DWMAC_E050705)
	#if (STD_ON == ERR_IPV_DWMAC_E050705)
		Dwmac_apxBases[Instance]->MTL_EST_CONTROL |= DWMAC_MTL_EST_CONTROL_DDBF(1U);
	#endif
#endif

	Status = ((ErrorCnt > 0U) ? ((Dwmac_Ip_StatusType)DWMAC_STATUS_TIMEOUT) : ((Dwmac_Ip_StatusType)DWMAC_STATUS_SUCCESS));

	return Status;
}
/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_Deinit
 * Description   : Deinitializes the DWMAC module
 * implements     Dwmac_Ip_Deinit_Activity
 *END**************************************************************************/
void Dwmac_Ip_Deinit(uint8 Instance)
{
	DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];

	/* Reset controller */
	Base->DMA_MODE |= DWMAC_DMA_MODE_SWR_MASK;

	/* Reset state variables */
	Dwmac_apxState[Instance] = NULL_PTR;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_GetPowerState
 * Description   : Gets the current power state of the DWMAC module
 *END**************************************************************************/
Dwmac_Ip_PowerStateType Dwmac_Ip_GetPowerState(uint8 Instance)
{
	const DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];
	return DWMAC_GetPowerState(Base);
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetPowerState
 * Description   : Sets the power state of the DWMAC module
 *END**************************************************************************/
void Dwmac_Ip_SetPowerState(uint8 Instance, Dwmac_Ip_PowerStateType PowerState)
{
	DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];
	DWMAC_SetPowerState(Base, PowerState);
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_EnableController
 * Description   : Enables all Configured transmit and receive buffers and then enables the controller
 *END**************************************************************************/
void Dwmac_Ip_EnableController(uint8 Instance)
{
	uint32 i;

	/* Start all configured TxDMA channels */
	for (i = 0U; i < Dwmac_apxState[Instance]->TxRingCount; i++)
	{
		Dwmac_apxChBases[Instance][i]->DMA_TX_CONTROL |= DWMAC_DMA_CH0_TX_CONTROL_ST_MASK;
	}

	/* Start all configured RxDMA channels */
	for (i = 0U; i < Dwmac_apxState[Instance]->RxRingCount; i++)
	{
		Dwmac_apxChBases[Instance][i]->DMA_RX_CONTROL |= DWMAC_DMA_CH0_RX_CONTROL_SR_MASK;
	}

	/* Enable the MAC transmitter and receiver */
	Dwmac_apxBases[Instance]->MAC_CONFIGURATION |= (DWMAC_MAC_CONFIGURATION_TE_MASK | DWMAC_MAC_CONFIGURATION_RE_MASK);
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_DisableController
 * Description   : Disables the controller and resets all the configured transmit and receive buffers
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_DisableController(uint8 Instance)
{
	Dwmac_Ip_StatusType Status;
	uint32 i;

	/* Stop all configured TxDMA channels and flush the corresponding MTL queues */
	for (i = 0U; i < Dwmac_apxState[Instance]->TxRingCount; i++)
	{
		/* Stop the TxDMA channel (This will set flag DMA_CHi_Status[TPS]) */
		Dwmac_apxChBases[Instance][i]->DMA_TX_CONTROL &= ~DWMAC_DMA_CH0_TX_CONTROL_ST_MASK;

		/* Flush the corresponding MTL Tx Queue (Channels and queues are mapped 1:1) */
		Dwmac_apxQueueBases[Instance][i]->MTL_TXQ_OPERATION_MODE |= DWMAC_MTL_TXQ0_OPERATION_MODE_FTQ_MASK;
	}

	/* Make sure all configured MTL queues are now empty */
	Status = Dwmac_Ip_CheckMTLEmpty(Instance, Dwmac_apxState[Instance]->TxRingCount, (boolean)TRUE);

	if (DWMAC_STATUS_SUCCESS == Status)
	{
		/* Disable the MAC transmitter and receiver */
		Dwmac_apxBases[Instance]->MAC_CONFIGURATION &= ~(DWMAC_MAC_CONFIGURATION_TE_MASK | DWMAC_MAC_CONFIGURATION_RE_MASK);

		/* Stop all configured RxDMA channels and flush the corresponding MTL queues */
		for (i = 0U; i < Dwmac_apxState[Instance]->RxRingCount; i++)
		{
			/* Stop the RxDMA channel (This will set flag DMA_CHi_Status[RPS]) */
			Dwmac_apxChBases[Instance][i]->DMA_RX_CONTROL &= ~DWMAC_DMA_CH0_RX_CONTROL_SR_MASK;

			/* Flush the corresponding MTL Rx Queue (Channels and queues are not necessarily mapped 1:1) */
			Dwmac_apxChBases[Instance][i]->DMA_RX_CONTROL |= DWMAC_DMA_CH0_RX_CONTROL_RPF_MASK;
		}

		Status = Dwmac_Ip_CheckMTLEmpty(Instance, Dwmac_apxState[Instance]->RxRingCount, (boolean)FALSE);

		if (DWMAC_STATUS_SUCCESS == Status)
		{
			/* Restore all Tx buffer addresses, clear all pending Tx requests and unlock all Tx buffers */
			Dwmac_Ip_RestoreTxDescr(Instance);

			/* Restore all Rx buffer addreses and clear all pending Rx requests */
			Dwmac_Ip_RestoreRxDescr(Instance);
		}
	}

	return Status;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetSpeed
 * Description   : Sets the speed of the MII interface
 * implements     Dwmac_Ip_SetSpeed_Activity
 *END**************************************************************************/
void Dwmac_Ip_SetSpeed(uint8 Instance, Dwmac_Ip_SpeedType Speed)
{
	DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];
	DWMAC_SetSpeed(Base, Speed);
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_GetTxBuff
 * Description   : Provides a transmit buffer to be used by the application for transmission.
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_GetTxBuff(uint8 Instance,
									 uint8 Ring,
									 Dwmac_Ip_BufferType * Buff,
									 uint16 * BuffId)
{
	Dwmac_Ip_BufferDescriptorType *Bd;
	const Dwmac_Ip_ChannelType *ChBase;
	Dwmac_Ip_BufferDescriptorType * ListBd;
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_SUCCESS;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Dwmac_apxState[Instance] != NULL_PTR);
	DWMAC_DEV_ASSERT(Ring < Dwmac_apxState[Instance]->TxRingCount);
	DWMAC_DEV_ASSERT(Buff != NULL_PTR);

	ChBase = Dwmac_apxChBases[Instance][Ring];

	Bd = Dwmac_apxState[Instance]->TxCurrentDesc[Ring];
	ListBd = (Dwmac_Ip_BufferDescriptorType *)ChBase->DMA_TXDESC_LIST_ADDRESS;

	if (((Bd->Des3 & DWMAC_TDES3_OWN_MASK) != 0U) ||
		((Bd->Info1 & DWMAC_INFO1_LOCKED_MASK) != 0U))
	{
		Status = DWMAC_STATUS_TX_BUFF_BUSY;
	}
	else
	{
		if (Buff->Length > (Bd->Info1 & DWMAC_INFO1_LENGTH_MASK))
		{
			Status = DWMAC_STATUS_TX_BUFF_OVERFLOW;
			Buff->Length = (uint16)(Bd->Info1 & DWMAC_INFO1_LENGTH_MASK);
		}
		else
		{
			/* Relies on function "Dwmac_Ip_GetTransmitStatus" to restore the Buffer address pointer */
			Buff->Data   = (uint8 *)Bd->Des0;
			Buff->Length = (uint16)(Bd->Info1 & DWMAC_INFO1_LENGTH_MASK);
			Bd->Info1 |= DWMAC_INFO1_LOCKED_MASK;

			if (BuffId != NULL_PTR)
			{
				*BuffId = (uint16)((sint32)(Bd - ListBd));
			}

			Dwmac_apxState[Instance]->TxCurrentDesc[Ring]++;
			if ((uint32)Dwmac_apxState[Instance]->TxCurrentDesc[Ring] >=
				(uint32)&ListBd[ChBase->DMA_TXDESC_RING_LENGTH + 1UL])
			{
				Dwmac_apxState[Instance]->TxCurrentDesc[Ring] = ListBd;
			}
		}
	}

	return Status;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SendFrame
 * Description   : Sends an Ethernet frame
 * implements     Dwmac_Ip_SendFrame_Activity
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_SendFrame(uint8 Instance,
									 uint8 Ring,
									 const Dwmac_Ip_BufferType * Buff,
									 const Dwmac_Ip_TxOptionsType * Options)
{
	Dwmac_Ip_ChannelType *Base;
	Dwmac_Ip_BufferDescriptorType *Bd;
	Dwmac_Ip_BufferDescriptorType *ListBd;
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_SUCCESS;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Dwmac_apxState[Instance] != NULL_PTR);
	DWMAC_DEV_ASSERT(Ring < Dwmac_apxState[Instance]->TxRingCount);
	DWMAC_DEV_ASSERT(Buff != NULL_PTR);

	Base = Dwmac_apxChBases[Instance][Ring];

	Bd = (Dwmac_Ip_BufferDescriptorType *)Base->DMA_TXDESC_TAIL_POINTER;
	ListBd = (Dwmac_Ip_BufferDescriptorType *)Base->DMA_TXDESC_LIST_ADDRESS;

	if ((Bd->Des3 & DWMAC_TDES3_OWN_MASK) != 0U)
	{
		Status = DWMAC_STATUS_TX_QUEUE_FULL;
	}
	else
	{
		Bd->Des0 = (uint32)Buff->Data;
		Bd->Des2 = (uint32)Buff->Length | DWMAC_TDES2_IOC_MASK | DWMAC_TDES2_TTSE_MASK;
		Bd->Info0 = (uint32)Buff->Data;

		/* Barrier which ensures that DES0, DES1, DES2 are updated before DES3. */
		MCAL_DATA_SYNC_BARRIER();

		Bd->Des3 = DWMAC_TDES3_FD_MASK | DWMAC_TDES3_LD_MASK | (uint32)Buff->Length;

		if (Options != NULL_PTR)
		{
			if ((boolean)TRUE == Options->NoInt)
			{
				Bd->Des2 &= ~DWMAC_TDES2_IOC_MASK;
			}
			Bd->Des3 |= DWMAC_TDES3_CPC(Options->CrcPadIns) |
						DWMAC_TDES3_CIC(Options->ChecksumIns);
		}

		/* DWMAC_TDES3_OWN_MASK should be written at the last step in the sequence of writing BD. */
		Bd->Des3 |= DWMAC_TDES3_OWN_MASK;

		Bd++;

		/* Issued DMB Before */
		MCAL_DATA_SYNC_BARRIER();

		Base->DMA_TXDESC_TAIL_POINTER = (uint32)(((uint32)Bd >= (uint32)&ListBd[Base->DMA_TXDESC_RING_LENGTH + 1UL])? ListBd : Bd);
	}

	return Status;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_ReadFrame
 * Description   : Reads a received Ethernet frame
 * implements     Dwmac_Ip_ReadFrame_Activity
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_ReadFrame(uint8 Instance,
									 uint8 Ring,
									 Dwmac_Ip_BufferType * Buff,
									 Dwmac_Ip_RxInfoType * Info)
{
	const Dwmac_Ip_ChannelType *ChBase;
	Dwmac_Ip_BufferDescriptorType *Bd;
	Dwmac_Ip_BufferDescriptorType *ListBd;
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_SUCCESS;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Dwmac_apxState[Instance] != NULL_PTR);
	DWMAC_DEV_ASSERT(Ring < Dwmac_apxState[Instance]->RxRingCount);
	DWMAC_DEV_ASSERT(Buff != NULL_PTR);

	ChBase = Dwmac_apxChBases[Instance][Ring];

	Bd = Dwmac_apxState[Instance]->RxCurrentDesc[Ring];
	ListBd = (Dwmac_Ip_BufferDescriptorType *)ChBase->DMA_RXDESC_LIST_ADDRESS;

	if (((Bd->Des3 & DWMAC_RDES3_OWN_MASK) != 0U) ||
		((Bd->Info1 & DWMAC_INFO1_CONSUMED_MASK) != 0U) ||
		 (Bd->Info0 == 0U))
	{
		Status = DWMAC_STATUS_RX_QUEUE_EMPTY;
	}
	else
	{
		Buff->Data = (uint8 *)Bd->Info0;
		Buff->Length = (uint16)(Bd->Des3 & DWMAC_RDES3_PL_MASK);

	#ifdef MCAL_ENABLE_FAULT_INJECTION
		MCAL_FAULT_INJECTION_POINT(ETH_CHANGE_BUffER_LENGTH_FIP_1);
	#endif

		/* According to requirement CPR_RTD_00284.eth */
		if (Buff->Length > (uint16)(Bd->Info1 & DWMAC_INFO1_LENGTH_MASK))
		{
			Buff->Length = (uint16)(Bd->Info1 & DWMAC_INFO1_LENGTH_MASK);
		}

		Bd->Info0  = 0U;
		Bd->Info1 |= DWMAC_INFO1_CONSUMED_MASK;

		if (Info != NULL_PTR)
		{
			Info->ErrMask = Bd->Des3 & DWMAC_RX_STAT_ERR_MASK;
			Info->PktLen = Buff->Length;

			if ((Bd->Des3 & DWMAC_RDES3_RS1V_MASK) != 0U)
			{
				Info->IpHeaderErr = (boolean)((Bd->Des1 & DWMAC_RDES1_IPHE_MASK) != 0U);
				Info->IpPayloadErr = (boolean)((Bd->Des1 & DWMAC_RDES1_IPCE_MASK) != 0U);
				Info->Ipv4 = (boolean)((Bd->Des1 & DWMAC_RDES1_IPV4_MASK) != 0U);
				Info->Ipv6 = (boolean)((Bd->Des1 & DWMAC_RDES1_IPV6_MASK) != 0U);
				Info->PayloadType = Dwmac_Ip_GetPayloadType(Bd->Des1 & DWMAC_RDES1_PT_MASK);
			}

			if ((Bd->Des3 & DWMAC_RDES3_RS0V_MASK) != 0U)
			{
				Info->OuterVlanTag = (uint16)(Bd->Des0 & DWMAC_RDES0_OVT_MASK);
				Info->InnerVlanTag = (uint16)((Bd->Des0 & DWMAC_RDES0_IVT_MASK) >>
									 DWMAC_RDES0_IVT_SHIFT);
			}
			else
			{
				Info->OuterVlanTag = 0U;
				Info->InnerVlanTag = 0U;
			}

			Dwmac_Ip_ReadTimeStampInfo(Instance, Ring, Info);
		}

		Dwmac_apxState[Instance]->RxCurrentDesc[Ring]++;
		if ((uint32)Dwmac_apxState[Instance]->RxCurrentDesc[Ring] >=
			(uint32)&ListBd[ChBase->DMA_RXDESC_RING_LENGTH + 1UL])
		{
			Dwmac_apxState[Instance]->RxCurrentDesc[Ring] = ListBd;
		}
	}

	return Status;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_ProvideRxBuff
 * Description   : Provides a receive Buffer to be used by the driver for reception.
 * implements     Dwmac_Ip_ProvideRxBuff_Activity
 *END**************************************************************************/
void Dwmac_Ip_ProvideRxBuff(uint8 Instance,
						   uint8 Ring,
						   const Dwmac_Ip_BufferType * Buff)
{
	Dwmac_Ip_ChannelType *Base;
	Dwmac_Ip_BufferDescriptorType *Bd;
	Dwmac_Ip_BufferDescriptorType *CtxtBd;
	Dwmac_Ip_BufferDescriptorType *ListBd;
	uint32 TailPtr;
	uint32 RingLength;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Dwmac_apxState[Instance] != NULL_PTR);
	DWMAC_DEV_ASSERT(Ring < Dwmac_apxState[Instance]->RxRingCount);
	DWMAC_DEV_ASSERT(Buff != NULL_PTR);

	Base = Dwmac_apxChBases[Instance][Ring];

	Bd = Dwmac_apxState[Instance]->RxAllocDesc[Ring];
	ListBd = (Dwmac_Ip_BufferDescriptorType *)Base->DMA_RXDESC_LIST_ADDRESS;
	TailPtr = Base->DMA_RXDESC_TAIL_POINTER;
	RingLength = Base->DMA_RXDESC_RING_LENGTH + 1UL;

	DWMAC_DEV_ASSERT((Bd->Des3 & DWMAC_RDES3_OWN_MASK) == 0U);

	if (((Bd->Des1 & DWMAC_RDES1_TSA_MASK) != 0U ) && ((Bd->Des3 & DWMAC_RDES3_LD_MASK) != 0U))
	{
		CtxtBd = ((uint32)&Bd[1U] >= (uint32)&ListBd[RingLength])? ListBd : &Bd[1U];

		if (Dwmac_Ip_RestoreRxCtxtDescr(CtxtBd) == (boolean)TRUE)
		{
			Dwmac_apxState[Instance]->RxAllocDesc[Ring] = CtxtBd;
		}
	}

	Bd->Des0 = (uint32)Buff->Data;
	Bd->Des1 = 0U;
	Bd->Des2 = 0U;
	Bd->Info0 = (uint32)Buff->Data;
	Bd->Info1 &= ~DWMAC_INFO1_CONSUMED_MASK;
	/* Barrier which ensures that DES0, DES1, DES2 are updated before DES3. */
	MCAL_DATA_SYNC_BARRIER();
	Bd->Des3 = DWMAC_RDES3_OWN_MASK | DWMAC_RDES3_INTE_MASK | DWMAC_RDES3_BUF1V_MASK;

	Dwmac_apxState[Instance]->RxAllocDesc[Ring]++;
	if ((uint32)Dwmac_apxState[Instance]->RxAllocDesc[Ring] >= (uint32)&ListBd[RingLength])
	{
		Dwmac_apxState[Instance]->RxAllocDesc[Ring] = ListBd;
	}

	MCAL_DATA_SYNC_BARRIER();

	Base->DMA_RXDESC_TAIL_POINTER = TailPtr;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_IsFrameAvailable
 * Description   : Checks if there are more frames available in the given queue
 *END**************************************************************************/
boolean Dwmac_Ip_IsFrameAvailable(uint8 Instance,
								 uint8 Ring)
{
	const Dwmac_Ip_BufferDescriptorType *Bd;
	boolean IsFrameAvailable = FALSE;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Dwmac_apxState[Instance] != NULL_PTR);
	DWMAC_DEV_ASSERT(Ring < Dwmac_apxState[Instance]->RxRingCount);

	Bd = Dwmac_apxState[Instance]->RxCurrentDesc[Ring];

	if (((Bd->Des3 & DWMAC_RDES3_OWN_MASK) == 0U) &&
		((Bd->Info1 & DWMAC_INFO1_CONSUMED_MASK) == 0U) &&
		 (Bd->Info0 != 0U))
	{
		IsFrameAvailable = TRUE;
	}

	return IsFrameAvailable;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_GetTransmitStatus
 * Description   : Checks if the transmission of a Buffer is complete.
 * implements     Dwmac_Ip_GetTransmitStatus_Activity
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_GetTransmitStatus(uint8 Instance,
											 uint8 Ring,
											 const Dwmac_Ip_BufferType * Buff,
											 Dwmac_Ip_TxInfoType * Info)
{
	const DWMAC_Type *Base;
	const Dwmac_Ip_ChannelType *ChBase;
	Dwmac_Ip_BufferDescriptorType *Bd;
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_BUFF_NOT_FOUND;
	uint32 i;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Dwmac_apxState[Instance] != NULL_PTR);
	DWMAC_DEV_ASSERT(Ring < Dwmac_apxState[Instance]->TxRingCount);
	DWMAC_DEV_ASSERT(Buff != NULL_PTR);

	Base = Dwmac_apxBases[Instance];
	ChBase = Dwmac_apxChBases[Instance][Ring];

	Bd = (Dwmac_Ip_BufferDescriptorType *)ChBase->DMA_TXDESC_LIST_ADDRESS;
	/* Add fault label for testing */
	#ifdef MCAL_ENABLE_FAULT_INJECTION
		MCAL_FAULT_INJECTION_POINT(ETH_READ_BUffER_ADDRESS_FIP);
	#endif
	/* Search for the Buffer descriptor associated with the given Buffer. */
	for (i = 0; i <= ChBase->DMA_TXDESC_RING_LENGTH; i++)
	{
		if (Bd->Info0 == ((uint32)Buff->Data))
		{
			/* Check if the Buffer descriptor is still in use. */
			if ((Bd->Des3 & DWMAC_TDES3_OWN_MASK) != 0U)
			{
				Status = DWMAC_STATUS_BUSY;
			}
			else
			{
				Status = DWMAC_STATUS_SUCCESS;
				if (Info != NULL_PTR)
				{
					Info->ErrMask = Bd->Des3 & DWMAC_TX_STAT_ERR_MASK;
					Dwmac_Ip_GetTimestamp(Base, Bd, &Info->Timestamp);
				}

				/* Restore Buffer address pointer and clear the descriptor after the Status was read. */
				Bd->Des0  = Bd->Info0;
				Bd->Info0 = 0U;
				Bd->Info1 &= ~DWMAC_INFO1_LOCKED_MASK;
			}
			break;
		}
		Bd++;
	}

	return Status;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_GetCounter
 * Description   : Gets statistics from the specified counter.
 * implements     Dwmac_Ip_GetCounter_Activity
 *END**************************************************************************/
uint32 Dwmac_Ip_GetCounter(uint8 Instance,
							 Dwmac_Ip_CounterType Counter)
{
	const DWMAC_Type *Base;
	volatile uint32 CounterAddr;
	volatile uint32 (*Count_Reg)[FEATURE_DWMAC_NUM_COUNTER_REG];

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];
	CounterAddr = (uint32)(&Base->TX_OCTET_COUNT_GOOD_BAD);
	Count_Reg = (volatile uint32 (*)[FEATURE_DWMAC_NUM_COUNTER_REG])CounterAddr;

	return (*Count_Reg)[Counter];
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_EnableMDIO
 * Description   : Enables the MDIO interface
 * implements     Dwmac_Ip_EnableMDIO_Activity
 *END**************************************************************************/
void Dwmac_Ip_EnableMDIO(uint8 Instance,
						 boolean MiiPreambleDisabled,
						 uint32 ModuleClk)
{
	static const uint32 Freq[DWMAC_MDIO_CSR_NO] = { 20000000U,  35000000U,
												   60000000U,  100000000U,
												   150000000U, 250000000U,
												   300000000U, 500000000U,
												   800000000U};
	static const uint8 CsrValues[DWMAC_MDIO_CSR_NO] = { 2U, 2U, 3U, 0U, 1U, 4U, 5U, 6U, 7U };

	DWMAC_Type *Base;
	uint8 Csr, i;

	DWMAC_DEV_ASSERT(Instance < FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Dwmac_apxState[Instance] != NULL_PTR);
	DWMAC_DEV_ASSERT(ModuleClk != 0U);

	Base = Dwmac_apxBases[Instance];

	Csr = 0U;

	for (i = 0U; i < DWMAC_MDIO_CSR_NO; i++)
	{
		if (ModuleClk <= Freq[i])
		{
			Csr = CsrValues[i];
			break;
		}

	}

	Base->MAC_MDIO_ADDRESS = DWMAC_MAC_MDIO_ADDRESS_PSE(((boolean)TRUE == MiiPreambleDisabled) ? 1UL : 0UL) | DWMAC_MAC_MDIO_ADDRESS_CR(Csr);
	Dwmac_apxState[Instance]->EnableMDIO = TRUE;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_MDIORead
 * Description   : Reads the selected register of the PHY
 * implements     Dwmac_Ip_MDIORead_Activity
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_MDIORead(uint8 Instance,
									uint8 PhyAddr,
									uint8 PhyReg,
									uint16 *Data,
									uint32 TimeoutMs)
{
	DWMAC_Type *Base;
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_ERROR;
	Dwmac_Ip_ManagementInfo ManageInfo;

	DWMAC_DEV_ASSERT(Instance < FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Data != NULL_PTR);
	DWMAC_DEV_ASSERT(Dwmac_apxState[Instance] != NULL_PTR);

	Base = Dwmac_apxBases[Instance];
	ManageInfo.PhysAddr = PhyAddr;
	ManageInfo.PhysReg = PhyReg;
	ManageInfo.MmdAddr = 0U;
	ManageInfo.OpFrameType = DWMAC_MMFR_OP_READ;
	ManageInfo.FrameData = 0U;
	ManageInfo.SupportedClause45 = FALSE;

	if (Dwmac_apxState[Instance]->EnableMDIO == (boolean)TRUE)
	{
		/* Write management frame */
		Status = DWMAC_WriteManagementFrame(Base, &ManageInfo, TimeoutMs * 1000U);

		if (Status == DWMAC_STATUS_SUCCESS)
		{
			*Data = DWMAC_ReadManagementFrameData(Base);
		}
	}

	return Status;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_MDIOWrite
 * Description   : Writes the selected register of the PHY
 * implements     Dwmac_Ip_MDIOWrite_Activity
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_MDIOWrite(uint8 Instance,
									 uint8 PhyAddr,
									 uint8 PhyReg,
									 uint16 Data,
									 uint32 TimeoutMs)
{
	DWMAC_Type *Base;
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_ERROR;
	Dwmac_Ip_ManagementInfo ManageInfo;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Dwmac_apxState[Instance] != NULL_PTR);

	Base = Dwmac_apxBases[Instance];
	ManageInfo.PhysAddr = PhyAddr;
	ManageInfo.PhysReg = PhyReg;
	ManageInfo.MmdAddr = 0U;
	ManageInfo.OpFrameType = DWMAC_MMFR_OP_WRITE;
	ManageInfo.FrameData = Data;
	ManageInfo.SupportedClause45 = FALSE;

	if (Dwmac_apxState[Instance]->EnableMDIO == (boolean)TRUE)
	{
		/* Write management frame */
		Status = DWMAC_WriteManagementFrame(Base, &ManageInfo, TimeoutMs * 1000U);
	}
	return Status;
}

#if STD_ON == ETH_MDIO_CLAUSE45_API
/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_MDIOReadMMD
 * Description   : Reads a register of the specified MMD in a PHY device
 * implements     Dwmac_Ip_MDIOReadMMD_Activity
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_MDIOReadMMD(uint8 Instance,
									   uint8 PhyAddr,
									   uint8 Mmd,
									   uint16 PhyReg,
									   uint16 *Data,
									   uint32 TimeoutMs)
{
	DWMAC_Type *Base;
	Dwmac_Ip_StatusType Status;
	Dwmac_Ip_ManagementInfo ManageInfo;

	DWMAC_DEV_ASSERT(Instance < FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Data != NULL_PTR);

	Base = Dwmac_apxBases[Instance];
	ManageInfo.PhysAddr = PhyAddr;
	ManageInfo.PhysReg = PhyReg;
	ManageInfo.MmdAddr = Mmd;
	ManageInfo.OpFrameType = DWMAC_MMFR_OP_READ;
	ManageInfo.FrameData = 0U;
	ManageInfo.SupportedClause45 = TRUE;

	/* Write management frame */
	Status = DWMAC_WriteManagementFrame(Base, &ManageInfo, TimeoutMs * 1000U);

	if (Status == DWMAC_STATUS_SUCCESS)
	{
		*Data = DWMAC_ReadManagementFrameData(Base);
	}

	return Status;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_MDIOWriteMMD
 * Description   : Writes a register of the specified MMD in a PHY device
 * implements     Dwmac_Ip_MDIOWriteMMD_Activity
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_MDIOWriteMMD(uint8 Instance,
										uint8 PhyAddr,
										uint8 Mmd,
										uint16 PhyReg,
										uint16 Data,
										uint32 TimeoutMs)
{
	DWMAC_Type *Base;
	Dwmac_Ip_StatusType Status;
	Dwmac_Ip_ManagementInfo ManageInfo;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];
	ManageInfo.PhysAddr = PhyAddr;
	ManageInfo.PhysReg = PhyReg;
	ManageInfo.MmdAddr = Mmd;
	ManageInfo.OpFrameType = DWMAC_MMFR_OP_WRITE;
	ManageInfo.FrameData = Data;
	ManageInfo.SupportedClause45 = TRUE;

	/* Write management frame */
	Status = DWMAC_WriteManagementFrame(Base, &ManageInfo, TimeoutMs * 1000U);

	return Status;
}
#endif /* STD_ON == ETH_MDIO_CLAUSE45_API */

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetMacAddr
 * Description   : Configures the physical address of the MAC
 * implements     Dwmac_Ip_SetMacAddr_Activity
 *END**************************************************************************/
void Dwmac_Ip_SetMacAddr(uint8 Instance,
						const uint8 *MacAddr)
{
	uint32 Address;
	DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(MacAddr != NULL_PTR);

	Base = Dwmac_apxBases[Instance];

	/* Set physical address high register. */
	Base->MAC_ADDRESS0_HIGH = ((uint32)MacAddr[5] << DWMAC_BYTE_5_IN_ADDR_SHIFT) |
							  ((uint32)MacAddr[4] << DWMAC_BYTE_4_IN_ADDR_SHIFT) |
							  DWMAC_MAC_ADDRESS0_HIGH_AE_MASK;

	/* Set physical address lower register. */
	Address = ((uint32)MacAddr[3] << DWMAC_BYTE_3_IN_ADDR_SHIFT) |
			  ((uint32)MacAddr[2] << DWMAC_BYTE_2_IN_ADDR_SHIFT) |
			  ((uint32)MacAddr[1] << DWMAC_BYTE_1_IN_ADDR_SHIFT) |
			  ((uint32)MacAddr[0] << DWMAC_BYTE_0_IN_ADDR_SHIFT);
	Base->MAC_ADDRESS0_LOW = Address;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_GetMacAddr
 * Description   : Gets the physical Address of the MAC
 * implements     Dwmac_Ip_GetMacAddr_Activity
 *END**************************************************************************/
void Dwmac_Ip_GetMacAddr(uint8 Instance,
						 uint8 *MacAddr)
{
	const DWMAC_Type *Base;
	uint32 Address;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(MacAddr != NULL_PTR);

	Base = Dwmac_apxBases[Instance];

	/* Get from physical Address lower register. */
	Address = Base->MAC_ADDRESS0_LOW;
	MacAddr[0] = (uint8)(DWMAC_BYTE_MASK & (Address >> DWMAC_BYTE_0_IN_ADDR_SHIFT));
	MacAddr[1] = (uint8)(DWMAC_BYTE_MASK & (Address >> DWMAC_BYTE_1_IN_ADDR_SHIFT));
	MacAddr[2] = (uint8)(DWMAC_BYTE_MASK & (Address >> DWMAC_BYTE_2_IN_ADDR_SHIFT));
	MacAddr[3] = (uint8)(Address >> DWMAC_BYTE_3_IN_ADDR_SHIFT);

	/* Get from physical Address high register. */
	Address = Base->MAC_ADDRESS0_HIGH & DWMAC_MAC_ADDRESS0_HIGH_ADDRHI_MASK;
	MacAddr[4] = (uint8)(DWMAC_BYTE_MASK & (Address >> DWMAC_BYTE_4_IN_ADDR_SHIFT));
	MacAddr[5] = (uint8)(DWMAC_BYTE_MASK & (Address >> DWMAC_BYTE_5_IN_ADDR_SHIFT));
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_GetInterruptFlags
 * Description   : Gets a mask of the common interrupt events which occurred.
 *END**************************************************************************/
uint32 Dwmac_Ip_GetInterruptFlags(uint8 Instance)
{
	const DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];

	return Base->MAC_INTERRUPT_STATUS;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_GetChInterruptFlags
 * Description   : Gets a mask of the interrupt events associated to a channel
 * which occurred.
 *END**************************************************************************/
uint32 Dwmac_Ip_GetChInterruptFlags(uint8 Instance,
									  uint8 Channel)
{
	const Dwmac_Ip_ChannelType *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxChBases[Instance][Channel];

	return Base->DMA_STATUS;
}

#if (STD_ON == ETH_UPDATE_PHYS_ADDR_FILTER_API)
/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetBroadcastForwardAll
 * Description   : Enables/Disables forwarding of the broadcast traffic.
 * implements     Dwmac_Ip_SetBroadcastForwardAll_Activity
 *END**************************************************************************/
void Dwmac_Ip_SetBroadcastForwardAll(uint8 Instance,
									 boolean Enable)
{
	DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];

	if ((boolean)TRUE == Enable)
	{
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_DBF_MASK;
	}
	else
	{
		/* Disable receive all and promiscuous modes. */
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_RA_MASK;
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_PR_MASK;

		Base->MAC_PACKET_FILTER |= DWMAC_MAC_PACKET_FILTER_DBF_MASK;
	}
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetMulticastForwardAll
 * Description   : Enables/Disables forwarding of the multicast traffic,
 * irrespective of the destination MAC Address.
 * implements     Dwmac_Ip_SetMulticastForwardAll_Activity
 *END**************************************************************************/
void Dwmac_Ip_SetMulticastForwardAll(uint8 Instance,
									 boolean Enable)
{
	DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];

	if ((boolean)TRUE == Enable)
	{
		/* Set Pass Multicast bit. */
		Base->MAC_PACKET_FILTER |= DWMAC_MAC_PACKET_FILTER_PM_MASK;
	}
	else
	{
		/* Disable receive all and promiscuous modes. */
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_RA_MASK;
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_PR_MASK;

		/* Reset Pass Multicast and Hash Multicast bits. */
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_PM_MASK;
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_HMC_MASK;
	}
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetUnicastHashFilter
 * Description   : Enables/Disables hash filteRing for unicast traffic.
 * implements     Dwmac_Ip_SetUnicastHashFilter_Activity
 *END**************************************************************************/
void Dwmac_Ip_SetUnicastHashFilter(uint8 Instance,
								   boolean Enable)
{
	DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];

	if ((boolean)TRUE == Enable)
	{
		/* Disable receive all and promiscuous modes. */
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_RA_MASK;
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_PR_MASK;

		Base->MAC_PACKET_FILTER |= DWMAC_MAC_PACKET_FILTER_HUC_MASK;
	}
	else
	{
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_HUC_MASK;
	}
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetMulticastHashFilter
 * Description   : Enables/Disables hash filtering for multicast traffic.
 * implements     Dwmac_Ip_SetMulticastHashFilter_Activity
 *END**************************************************************************/
void Dwmac_Ip_SetMulticastHashFilter(uint8 Instance,
									 boolean Enable)
{
	DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];

	if ((boolean)TRUE == Enable)
	{
		/* Disable receive all and promiscuous modes. */
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_RA_MASK;
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_PR_MASK;

		Base->MAC_PACKET_FILTER |= DWMAC_MAC_PACKET_FILTER_HMC_MASK;
	}
	else
	{
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_HMC_MASK;
	}
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetHashOrPerfectFilter
 * Description   : Enables/Disables either hash or perfect filters.
 * implements     Dwmac_Ip_SetHashOrPerfectFilter_Activity
 *END**************************************************************************/
void Dwmac_Ip_SetHashOrPerfectFilter(uint8 Instance,
									 boolean Enable)
{
	DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];

	if ((boolean)TRUE == Enable)
	{
		/* Disable receive all and promiscuous modes. */
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_RA_MASK;
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_PR_MASK;

		Base->MAC_PACKET_FILTER |= DWMAC_MAC_PACKET_FILTER_HPF_MASK;
	}
	else
	{
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_HPF_MASK;
	}
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_AddDstAddrToHashFilter
 * Description   : Adds a hardware Address to the hash filter.
 * implements     Dwmac_Ip_AddDstAddrToHashFilter_Activity
 *END**************************************************************************/
void Dwmac_Ip_AddDstAddrToHashFilter(uint8 Instance,
									 const uint8 *MacAddr)
{
	const DWMAC_Type *Base;
	uint32 Crc;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(MacAddr != NULL_PTR);

	Base = Dwmac_apxBases[Instance];
	Crc = Dwmac_Ip_ComputeCRC32(MacAddr, 6U);

	DWMAC_AddToHashTable(Base, Crc);
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_RemoveDstAddrFromHashFilter
 * Description   : Removes a hardware Address from the hash filter.
 * implements     Dwmac_Ip_RemoveDstAddrFromHashFilter_Activity
 *END**************************************************************************/
void Dwmac_Ip_RemoveDstAddrFromHashFilter(uint8 Instance,
										  const uint8 *MacAddr)
{
	const DWMAC_Type *Base;
	uint32 Crc;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(MacAddr != NULL_PTR);

	Base = Dwmac_apxBases[Instance];
	Crc = Dwmac_Ip_ComputeCRC32(MacAddr, 6U);

	DWMAC_RemoveFromHashTable(Base, Crc);
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetAddrPerfectFilter
 * Description   : Sets the second destination/source Address perfect filter.
 * implements     Dwmac_Ip_SetAddrPerfectFilter_Activity
 *END**************************************************************************/
void Dwmac_Ip_SetAddrPerfectFilter(uint8 Instance,
								   const uint8 *MacAddr,
								   const uint8 Mask,
								   const Dwmac_Ip_MacAddrFilterType AddrType,
								   boolean Enable)
{
	uint32 Address;
	DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];

	if ((boolean)TRUE == Enable) {
		DWMAC_DEV_ASSERT(MacAddr != NULL_PTR);

		/* Set destination/source Address filtering. */
		if (AddrType != DWMAC_DST_ADRR_FILTER)
		{
			Base->MAC_PACKET_FILTER |= DWMAC_MAC_PACKET_FILTER_SAF_MASK;

			/* Enable source Address inverse filter. */
			if (AddrType == DWMAC_SRC_ADDR_INV_FILTER)
			{
				Base->MAC_PACKET_FILTER |= DWMAC_MAC_PACKET_FILTER_SAIF_MASK;
			}

			/* Enable MAC Address to be used to compare source Address of received packet. */
			Base->MAC_ADDRESS1_HIGH = DWMAC_MAC_ADDRESS1_HIGH_SA(1);
		}
		else
		{
			Base->MAC_ADDRESS1_HIGH = DWMAC_MAC_ADDRESS1_HIGH_SA(0);
		}

		/* Set the mask for group Address filtering. */
		Base->MAC_ADDRESS1_HIGH |= DWMAC_MAC_ADDRESS1_HIGH_MBC(Mask);

		/* Set physical Address high register. */
		Base->MAC_ADDRESS1_HIGH |= ((uint32)MacAddr[5] << DWMAC_BYTE_5_IN_ADDR_SHIFT) |
								   ((uint32)MacAddr[4] << DWMAC_BYTE_4_IN_ADDR_SHIFT) |
									DWMAC_MAC_ADDRESS1_HIGH_AE_MASK;

		/* Set physical Address lower register. */
		Address = ((uint32)MacAddr[3] << DWMAC_BYTE_3_IN_ADDR_SHIFT) |
				  ((uint32)MacAddr[2] << DWMAC_BYTE_2_IN_ADDR_SHIFT) |
				  ((uint32)MacAddr[1] << DWMAC_BYTE_1_IN_ADDR_SHIFT) |
				  ((uint32)MacAddr[0] << DWMAC_BYTE_0_IN_ADDR_SHIFT);
		Base->MAC_ADDRESS1_LOW = Address;
	}
	else
	{
		Base->MAC_ADDRESS1_HIGH = DWMAC_MAC_HW_ADDRESS1_HIGH_RESET_MASK;
		Base->MAC_ADDRESS1_LOW = DWMAC_MAC_HW_ADDRESS1_LOW_RESET_MASK;
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_SAF_MASK;
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_SAIF_MASK;
	}
}
#endif

#if FEATURE_DWMAC_ARP_EN
/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetArpOffloading
 * Description   : Enables/Disables recognition of ARP requests and automatic
 * transmission of ARP responses.
 * implements     Dwmac_Ip_SetArpOffloading_Activity
 *END**************************************************************************/
void Dwmac_Ip_SetArpOffloading(uint8 Instance,
							   const uint8 *DstAddr,
							   boolean Enable)
{
	DWMAC_Type *Base;
	uint32 Address;

   DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

   Base = Dwmac_apxBases[Instance];

   if ((boolean)TRUE == Enable)
   {
	   DWMAC_DEV_ASSERT(DstAddr != NULL_PTR);

	   Base->MAC_CONFIGURATION |= DWMAC_MAC_CONFIGURATION_ARPEN_MASK;

	   Address = ((uint32)DstAddr[0] << DWMAC_BYTE_3_IN_ADDR_SHIFT) |
				 ((uint32)DstAddr[1] << DWMAC_BYTE_2_IN_ADDR_SHIFT) |
				 ((uint32)DstAddr[2] << DWMAC_BYTE_1_IN_ADDR_SHIFT) |
				 ((uint32)DstAddr[3] << DWMAC_BYTE_0_IN_ADDR_SHIFT);
	   Base->MAC_ARP_ADDRESS = Address;
   }
   else
   {
	   Base->MAC_CONFIGURATION &= ~DWMAC_MAC_CONFIGURATION_ARPEN_MASK;
   }
}
#endif /* FEATURE_DWMAC_ARP_EN */

#if (STD_ON == FEATURE_DWMAC_VLAN_EN)
/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_EnableVlan
 * Description   : Enables and configures VLAN for transmitted and received
 * packets.
 * implements     Dwmac_Ip_EnableVlan_Activity
 *END**************************************************************************/
void Dwmac_Ip_EnableVlan(uint8 Instance,
						 const Dwmac_Ip_VlanConfigType * VlanConfig)
{
	DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(VlanConfig != NULL_PTR);

	Base = Dwmac_apxBases[Instance];

	Base->MAC_VLAN_TAG_CTRL = DWMAC_MAC_VLAN_TAG_CTRL_EDVLP(((boolean)TRUE == VlanConfig->EnDoubleVlan) ? 1UL : 0UL) |
							  DWMAC_MAC_VLAN_TAG_CTRL_ESVL(((boolean)TRUE == VlanConfig->EnSvlan) ? 1UL : 0UL) |
							  DWMAC_MAC_VLAN_TAG_CTRL_EIVLRXS(1U) |
							  DWMAC_MAC_VLAN_TAG_CTRL_EIVLS(VlanConfig->InnerVlanStrip) |
							  DWMAC_MAC_VLAN_TAG_CTRL_EVLRXS(1U) |
							  DWMAC_MAC_VLAN_TAG_CTRL_EVLS(VlanConfig->OuterVlanStrip);
	Base->MAC_VLAN_INCL = DWMAC_MAC_VLAN_INCL_VLTI(0U) |
						  DWMAC_MAC_VLAN_INCL_VLP(1U) |
						  ((uint32)(((uint32)VlanConfig->OuterVlanIns) <<
						   DWMAC_MAC_VLAN_INCL_VLC_SHIFT));

	if (VlanConfig->OuterVlanIns == DWMAC_VLAN_TAG_INSERTION)
	{
		Base->MAC_VLAN_INCL |= DWMAC_MAC_VLAN_INCL_CBTI_MASK;
	}

	Base->MAC_INNER_VLAN_INCL = DWMAC_MAC_INNER_VLAN_INCL_VLTI(0U) |
								DWMAC_MAC_INNER_VLAN_INCL_VLP(1U) |
								((uint32)(((uint32)VlanConfig->InnerVlanIns) <<
								 DWMAC_MAC_INNER_VLAN_INCL_VLC_SHIFT));

}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetTxOuterVlanTagForInsertion
 * Description   : Sets outer VLAN type and tag to be inserted for a
 * particular transmission ring.
 * implements     Dwmac_Ip_SetTxOuterVlanTagForInsertion_Activity
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_SetTxOuterVlanTagForInsertion(uint8 Instance,
														 uint8 Ring,
														 Dwmac_Ip_VlanType VlanType,
														 uint16 VlanTag)
{
	DWMAC_Type *Base;
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_TIMEOUT;
	uint32 TimeoutTicks = 0U;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Ring < Dwmac_apxState[Instance]->TxRingCount);

	Base = Dwmac_apxBases[Instance];

	if (((uint32)((Base->MAC_VLAN_INCL & DWMAC_MAC_VLAN_INCL_VLC_MASK) >>
		DWMAC_MAC_VLAN_INCL_VLC_SHIFT)) ==
		((uint32)DWMAC_VLAN_TAG_INSERTION))
	{
		/* Add fault label for testing */
		#ifdef MCAL_ENABLE_FAULT_INJECTION
			MCAL_FAULT_INJECTION_POINT(ETH_VLAN_TAG_INSERTION_BUSY);
		#endif
		/* Check if the Ring is being updated. */
		if ((Base->MAC_VLAN_INCL & DWMAC_MAC_VLAN_INCL_BUSY_MASK) != 0U)
		{
			Status =  DWMAC_STATUS_BUSY;
		}
		else
		{
			Base->MAC_VLAN_INCL &= ~DWMAC_MAC_VLAN_INCL_ADDR_MASK;

			/* Initiate indirect write access for the selected Ring. */
			Base->MAC_VLAN_INCL |= (uint32)(((uint32)Ring) <<
								   DWMAC_MAC_VLAN_INCL_ADDR_SHIFT);

			/* Enable write access. */
			Base->MAC_VLAN_INCL |= DWMAC_MAC_VLAN_INCL_RDWR(1U);

			Base->MAC_VLAN_INCL &= ~(DWMAC_MAC_VLAN_INCL_CSVL_MASK |
									 DWMAC_MAC_VLAN_INCL_VLT_MASK);

			/* Set the VLAN type and tag to be inserted/replaced. */
			Base->MAC_VLAN_INCL |= ((uint32)(((uint32)VlanType) <<
									DWMAC_MAC_VLAN_INCL_CSVL_SHIFT)) |
								   ((uint32)(((uint32)VlanTag) <<
									DWMAC_MAC_VLAN_INCL_VLT_SHIFT));

			/* Disable write access. */
			Base->MAC_VLAN_INCL &= ~DWMAC_MAC_VLAN_INCL_RDWR_MASK;
			/* Add fault label for testing */
			#ifdef MCAL_ENABLE_FAULT_INJECTION
				MCAL_FAULT_INJECTION_POINT(ETH_VLAN_TAG_INSERTION_TIMEOUT);
			#endif
			TimeoutTicks = DWMAC_TIMEOUT_VALUE_US;
			while(1) {
				if ((Base->MAC_VLAN_INCL & DWMAC_MAC_VLAN_INCL_BUSY_MASK) == 0U)
				{
					Status = DWMAC_STATUS_SUCCESS;
					break;
				}
				if (TimeoutTicks-- == 0U) {
					break;
				}
				Mcal_DelayUs(100);
			}
		}
	}
	else
	{
		Status = DWMAC_STATUS_UNSUPPORTED;
	}

   return Status;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetTxOuterVlanTagForReplacement
 * Description   : Sets outer VLAN tag to be replaced for all transmission
 * rings.
 * implements     Dwmac_Ip_SetTxOuterVlanTagForReplacement_Activity
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_SetTxOuterVlanTagForReplacement(uint8 Instance,
														   Dwmac_Ip_VlanType VlanType,
														   uint16 VlanTag)
{
	DWMAC_Type *Base;
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_SUCCESS;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];

	if (((uint32)((Base->MAC_VLAN_INCL & DWMAC_MAC_VLAN_INCL_VLC_MASK) >>
		DWMAC_MAC_VLAN_INCL_VLC_SHIFT)) ==
		((uint32)DWMAC_VLAN_TAG_REPLACEMENT))
	{
		Base->MAC_VLAN_INCL &= ~(DWMAC_MAC_VLAN_INCL_CSVL_MASK |
							   DWMAC_MAC_VLAN_INCL_VLT_MASK);

		/* Set the VLAN type and tag to be inserted/replaced. */
		Base->MAC_VLAN_INCL |= ((uint32)(((uint32)VlanType) <<
								DWMAC_MAC_VLAN_INCL_CSVL_SHIFT)) |
							   ((uint32)(((uint32)VlanTag) <<
								DWMAC_MAC_VLAN_INCL_VLT_SHIFT));
	}
	else
	{
		Status = DWMAC_STATUS_UNSUPPORTED;
	}

	return Status;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetTxInnerVlanTag
 * Description   : Sets inner VLAN type and tag to be inserted/replaced on
 * transmission.
 * implements     Dwmac_Ip_SetTxInnerVlanTag_Activity
 *END**************************************************************************/
void Dwmac_Ip_SetTxInnerVlanTag(uint8 Instance,
							  Dwmac_Ip_VlanType VlanType,
							  uint16 VlanTag)
{
   DWMAC_Type *Base;

   DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

   Base = Dwmac_apxBases[Instance];

   Base->MAC_INNER_VLAN_INCL &= ~(DWMAC_MAC_INNER_VLAN_INCL_CSVL_MASK |
								  DWMAC_MAC_INNER_VLAN_INCL_VLT_MASK);

   /* Set the VLAN type and tag to be inserted/replaced. */
   Base->MAC_INNER_VLAN_INCL |= ((uint32)(((uint32)VlanType) <<
								 DWMAC_MAC_INNER_VLAN_INCL_CSVL_SHIFT)) |
								((uint32)(((uint32)VlanTag) <<
								 DWMAC_MAC_INNER_VLAN_INCL_VLT_SHIFT));
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetVlanTagRxFilter
 * Description   : Enables/disables and configures the Rx filters for VLAN tag.
 * implements     Dwmac_Ip_SetVlanTagRxFilter_Activity
 *END**************************************************************************/
void Dwmac_Ip_SetVlanTagRxFilter(uint8 Instance,
								 boolean Enable,
								 const Dwmac_Ip_VlanRxFilterType * RxFilter)
{
	DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];

	if ((boolean)TRUE == Enable)
	{
		DWMAC_DEV_ASSERT(RxFilter != NULL_PTR);

		Base->MAC_PACKET_FILTER |= DWMAC_MAC_PACKET_FILTER_VTFE_MASK;
#ifndef ERR_IPV_DWMAC_E050109
		Base->MAC_VLAN_TAG_CTRL |= DWMAC_MAC_VLAN_TAG_CTRL_VTHM_MASK;
#endif

		DWMAC_SetVlanTagInvMatch(Base, RxFilter->EnInverseMatch);
#ifndef ERR_IPV_DWMAC_E050109
		Base->MAC_VLAN_TAG_CTRL |= DWMAC_MAC_VLAN_TAG_CTRL_VTHM_MASK;
#endif
		DWMAC_SetVlanTagDataRxMatch(Base,
								   RxFilter->EnInnerVlanMatch,
								   RxFilter->EnSvlanMatch,
								   RxFilter->DisVlanTypeMatch,
								   RxFilter->En12bitMatch);
	}
	else
	{
		Base->MAC_PACKET_FILTER &= ~DWMAC_MAC_PACKET_FILTER_VTFE_MASK;
		Base->MAC_VLAN_TAG_CTRL &= ~DWMAC_MAC_VLAN_TAG_CTRL_VTHM_MASK;
	}
}
/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_AddVlanTagToRxFilter
 * Description   : Adds a VLAN Tag to the Rx filter
 *
 * Note: The acceptance criteria depend on the options configured for the Rx
 * filters. To enable and configure the Rx filter, please see the documentation
 * for Dwmac_Ip_SetVlanTagRxFilter() function.
 * implements     Dwmac_Ip_AddVlanTagToRxFilter_Activity
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_AddVlanTagToRxFilter(uint8 Instance,
												uint8 FilterIdx,
												uint16 VlanTag)
{
	DWMAC_Type *Base;
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_TIMEOUT;
	uint32 TimeoutTicks;
	uint16 Tag;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(FilterIdx < FEATURE_DWMAC_VLAN_RX_FILTERS_NUM);

	Base = Dwmac_apxBases[Instance];

	/* Clear VLAN tag. */
	Base->MAC_VLAN_TAG_DATA &= ~DWMAC_MAC_VLAN_TAG_DATA_VID_MASK;
	/* Clear filter offset. */
	Base->MAC_VLAN_TAG_CTRL &= ~DWMAC_MAC_VLAN_TAG_CTRL_OFS_MASK;

	/* Set the VLAN tag. */
	Base->MAC_VLAN_TAG_DATA |= ((uint32)(((uint32)VlanTag) <<
							   DWMAC_MAC_VLAN_TAG_DATA_VID_SHIFT)) |
							   DWMAC_MAC_VLAN_TAG_DATA_VEN_MASK;

	/* Set filter offset. */
	Base->MAC_VLAN_TAG_CTRL |= (uint32)(((uint32)FilterIdx) <<
							   DWMAC_MAC_VLAN_TAG_CTRL_OFS_SHIFT);
	/* Enable write operation. */
	Base->MAC_VLAN_TAG_CTRL &= ~DWMAC_MAC_VLAN_TAG_CTRL_CT_MASK;
	/* Set busy bit. */
	Base->MAC_VLAN_TAG_CTRL |= DWMAC_MAC_VLAN_TAG_CTRL_OB_MASK;
	/* Add fault label for testing */
	#ifdef MCAL_ENABLE_FAULT_INJECTION
		MCAL_FAULT_INJECTION_POINT(ETH_ADD_VLAN_TAG_TIMEOUT);
	#endif
	TimeoutTicks = DWMAC_TIMEOUT_VALUE_US;
	while(1) {
		if ((Base->MAC_VLAN_TAG_CTRL & DWMAC_MAC_VLAN_TAG_CTRL_OB_MASK) == 0U)
		{
			Status = DWMAC_STATUS_SUCCESS;
			break;
		}
		if (TimeoutTicks-- == 0U) {
			break;
		}
		Mcal_DelayUs(100);
	}

	/* Read filter contents. */
	(void)DWMAC_ReadVlanTagRxFilter(Base, FilterIdx, &Tag);
	(void)Tag;

	return Status;
}
/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_ReadVlanTagRxFilter
 * Description   : Reads a VLAN Tag Rx filter.
 * implements     Dwmac_Ip_ReadVlanTagRxFilter_Activity
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_ReadVlanTagRxFilter(uint8 Instance,
											   uint8 FilterIdx,
											   uint16 * VlanTag)
{
	DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(FilterIdx < FEATURE_DWMAC_VLAN_RX_FILTERS_NUM);

	Base = Dwmac_apxBases[Instance];

	return DWMAC_ReadVlanTagRxFilter(Base, FilterIdx, VlanTag);
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_ClearVlanTagRxFilter
 * Description   : Clears a VLAN Tag Rx filter.
 * implements     Dwmac_Ip_ClearVlanTagRxFilter_Activity
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_ClearVlanTagRxFilter(uint8 Instance,
												uint8 FilterIdx)
{
	DWMAC_Type *Base;
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_TIMEOUT;
	uint32 TimeoutTicks;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(FilterIdx < FEATURE_DWMAC_VLAN_RX_FILTERS_NUM);

	Base = Dwmac_apxBases[Instance];

	/* Clear and disable the VLAN Tag. */
	Base->MAC_VLAN_TAG_DATA &= ~(DWMAC_MAC_VLAN_TAG_DATA_VID_MASK |
											DWMAC_MAC_VLAN_TAG_DATA_VEN_MASK);

	/* Clear filter offset. */
	Base->MAC_VLAN_TAG_CTRL &= ~DWMAC_MAC_VLAN_TAG_CTRL_OFS_MASK;
	/* Set filter offset. */
	Base->MAC_VLAN_TAG_CTRL |= (uint32)(((uint32)FilterIdx) <<
							   DWMAC_MAC_VLAN_TAG_CTRL_OFS_SHIFT);
	/* Enable write operation. */
	Base->MAC_VLAN_TAG_CTRL &= ~DWMAC_MAC_VLAN_TAG_CTRL_CT_MASK;
	/* Set busy bit. */
	Base->MAC_VLAN_TAG_CTRL |= DWMAC_MAC_VLAN_TAG_CTRL_OB_MASK;

	TimeoutTicks = DWMAC_TIMEOUT_VALUE_US;
	while(1) {
		if ((Base->MAC_VLAN_TAG_CTRL & DWMAC_MAC_VLAN_TAG_CTRL_OB_MASK) == 0U)
		{
			Status = DWMAC_STATUS_SUCCESS;
			break;
		}
		if (TimeoutTicks-- == 0U) {
			break;
		}
		Mcal_DelayUs(100);
	}

	return Status;
}
/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_AddVlanTagToHashTable
 * Description   : Adds a VLAN Tag to the hash table
 *
 * Note: The hash table filter only applies to 16-bit outer VLAN tag. The
 * options configured via Dwmac_Ip_SetVlanTagRxFilter() do not apply as
 * acceptance criteria for Hash Table filter.
 * implements     Dwmac_Ip_AddVlanTagToHashTable_Activity
 *END**************************************************************************/
void Dwmac_Ip_AddVlanTagToHashTable(uint8 Instance,
								   uint16 VlanTag)
{
	DWMAC_Type *Base;
	uint32 crc;
	uint32 tag32;
	const uint8 *tag;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];

	tag32 = (uint32)VlanTag;
	tag   = (uint8 *)&tag32;

	crc = Dwmac_Ip_ComputeCRC32(tag, 2U);
	DWMAC_AddVlanToHashTable(Base, crc);
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_RemoveVlanTagFromHashTable
 * Description   : Adds a VLAN Tag to the hash table
 * implements     Dwmac_Ip_RemoveVlanTagFromHashTable_Activity
 *END**************************************************************************/
void Dwmac_Ip_RemoveVlanTagFromHashTable(uint8 Instance,
										uint16 VlanTag)
{
	DWMAC_Type *Base;
	uint32 Crc;
	uint32 Tag32;
	const uint8 *Tag;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];

	Tag32 = (uint32)VlanTag;
	Tag   = (uint8 *)&Tag32;

	Crc = Dwmac_Ip_ComputeCRC32(Tag, 2U);
	DWMAC_RemoveVlanFromHashTable(Base, Crc);
}
#endif /* (STD_ON == FEATURE_DWMAC_VLAN_EN) */

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_InitSysTime
 * Description   : Initializes the system time.
 * implements     Dwmac_Ip_InitSysTime_Activity
 *END**************************************************************************/
void Dwmac_Ip_InitSysTime(uint32 Cntr, uint8 Instance,
						 const Dwmac_Ip_SysTimeConfigType * SysTimeConfig)
{
	DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(SysTimeConfig != NULL_PTR);
	DWMAC_DEV_ASSERT(SysTimeConfig->InitialTimestamp != NULL_PTR);

	Base = Dwmac_apxBases[Instance];

	/* Set Mac 1Us Tic Counter value. */
	Base->MAC_1US_TIC_COUNTER = Cntr;

	/* Set sub-second and sub-nanosecond increments. */
	Base->MAC_SUB_SECOND_INCREMENT = DWMAC_MAC_SUB_SECOND_INCREMENT_SSINC(SysTimeConfig->SubSecondInc) |
									 DWMAC_MAC_SUB_SECOND_INCREMENT_SNSINC(SysTimeConfig->SubNanoSecondsInc);

	/* Enable digital rollover, enable Timestamping for all packets, enable Timestamp. */
	Base->MAC_TIMESTAMP_CONTROL = DWMAC_MAC_TIMESTAMP_CONTROL_TSCTRLSSR_MASK |
								  DWMAC_MAC_TIMESTAMP_CONTROL_TSENALL_MASK |
								  DWMAC_MAC_TIMESTAMP_CONTROL_TSENA_MASK;
	/* Set initial value for system time. */
	Base->MAC_SYSTEM_TIME_HIGHER_WORD_SECONDS = SysTimeConfig->InitialTimestamp->secondsHi;
	Base->MAC_SYSTEM_TIME_SECONDS_UPDATE = SysTimeConfig->InitialTimestamp->seconds;
	Base->MAC_SYSTEM_TIME_NANOSECONDS_UPDATE = (SysTimeConfig->InitialTimestamp->nanoseconds) &
											   DWMAC_MAC_SYSTEM_TIME_NANOSECONDS_UPDATE_TSSS_MASK;
	/* Initialize the Timestamp. */
	Base->MAC_TIMESTAMP_CONTROL |= DWMAC_MAC_TIMESTAMP_CONTROL_TSINIT_MASK;
}

#if (STD_ON == ETH_GLOBAL_TIME_API)
/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetSysTimeCorr
 * Description   : Sets the system time correction by either adding or subtracting
 *                 the selected value from the current system time.
 * implements     Dwmac_Ip_SetSysTimeCorr_Activity
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_SetSysTimeCorr(uint8 Instance,
										  Dwmac_Ip_SysTimeCorrOffsetType Offset,
										  uint32 SecondsUpdate,
										  uint32 NanoSecondsUpdate)
{
	DWMAC_Type *Base;
	uint32 seconds, Nanoseconds;
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_TIMEOUT;
	uint32 TimeoutTicks;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];

	if (((uint32)Offset) != 0U)
	{
		seconds = (uint32)(DWMAC_SYS_TIME_SEC_MAX_VALUE - SecondsUpdate);
		Nanoseconds = (uint32)(DWMAC_SYS_TIME_NANOSEC_MAX_VALUE -
					  NanoSecondsUpdate);
	}
	else
	{
		seconds = SecondsUpdate;
		Nanoseconds = NanoSecondsUpdate;
	}

	Base->MAC_SYSTEM_TIME_NANOSECONDS_UPDATE = DWMAC_MAC_SYSTEM_TIME_NANOSECONDS_UPDATE_ADDSUB(Offset) |
											   DWMAC_MAC_SYSTEM_TIME_NANOSECONDS_UPDATE_TSSS(Nanoseconds);
	Base->MAC_SYSTEM_TIME_SECONDS_UPDATE = DWMAC_MAC_SYSTEM_TIME_SECONDS_UPDATE_TSS(seconds);

	Base->MAC_TIMESTAMP_CONTROL |= DWMAC_MAC_TIMESTAMP_CONTROL_TSUPDT_MASK;

	TimeoutTicks = DWMAC_TIMEOUT_VALUE_US;
	while(1) {
		if ((Base->MAC_TIMESTAMP_CONTROL & DWMAC_MAC_TIMESTAMP_CONTROL_TSUPDT_MASK) == 0U)
		{
			Status = DWMAC_STATUS_SUCCESS;
			break;
		}
		if (TimeoutTicks-- == 0U) {
			break;
		}
		Mcal_DelayUs(100);
	}

	return Status;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetRateRatioCorr
 * Description   : Sets the system time correction by rate ratio
 *                 the selected value from the current system time.
 *
 * Implements    : Dwmac_Ip_SetRateRatioCorr_Activity
 *END**************************************************************************/
Dwmac_Ip_StatusType Dwmac_Ip_SetRateRatioCorr(uint8 Instance,
											float64 RateRatio
										   )
{
	DWMAC_Type *Base;
	Dwmac_Ip_StatusType Status = DWMAC_STATUS_TIMEOUT;
	uint32 TimeoutTicks;

	Base = Dwmac_apxBases[Instance];

	MCAL_DATA_SYNC_BARRIER();
	Base->MAC_TIMESTAMP_ADDEND = DWMAC_MAC_TIMESTAMP_ADDEND_TSAR(((uint32)(((float64)0x100000000ULL) / (RateRatio))));
	MCAL_DATA_SYNC_BARRIER();

	Base->MAC_TIMESTAMP_CONTROL |= DWMAC_MAC_TIMESTAMP_CONTROL_TSADDREG_MASK;
	/* Add fault label for testing */
	#ifdef MCAL_ENABLE_FAULT_INJECTION
		MCAL_FAULT_INJECTION_POINT(ETH_RATE_RATIO_TIMEOUT);
	#endif
	TimeoutTicks = DWMAC_TIMEOUT_VALUE_US;
	while(1) {
		if ((Base->MAC_TIMESTAMP_CONTROL & DWMAC_MAC_TIMESTAMP_CONTROL_TSADDREG_MASK) == 0U)
		{
			Status = DWMAC_STATUS_SUCCESS;
			break;
		}
		if (TimeoutTicks-- == 0U) {
			break;
		}
		Mcal_DelayUs(100);
	}

	Base->MAC_TIMESTAMP_CONTROL |= DWMAC_MAC_TIMESTAMP_CONTROL_TSCFUPDT_MASK;

	return Status;
}
/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_GetSysTime
 * Description   : Gets the current system time.
 * implements     Dwmac_Ip_GetSysTime_Activity
 *END**************************************************************************/
void Dwmac_Ip_GetSysTime(uint8 Instance, Dwmac_Ip_TimestampType * Timestamp)
{
	const DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Timestamp != NULL_PTR);

	Base = Dwmac_apxBases[Instance];

	Timestamp->secondsHi = (uint16)(Base->MAC_SYSTEM_TIME_HIGHER_WORD_SECONDS);
	Timestamp->seconds = (uint32)(Base->MAC_SYSTEM_TIME_SECONDS);
	Timestamp->nanoseconds = (uint32)(Base->MAC_SYSTEM_TIME_NANOSECONDS);
}

#endif /* (STD_ON == ETH_GLOBAL_TIME_API) */

#if (STD_ON == ETH_SET_TX_API)
/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetTxSchedAlgo
 * Description   : Sets the transmitter scheduling algorithm.
 * implements     Dwmac_Ip_SetTxSchedAlgo_Activity
 *END**************************************************************************/
void Dwmac_Ip_SetTxSchedAlgo(uint8 Instance, Dwmac_Ip_TxSchedAlgoType SchedAlgo)
{
	DWMAC_Type *Base;

	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);

	Base = Dwmac_apxBases[Instance];

	DWMAC_SetSchedAlg(Base, SchedAlgo);
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetTxRingWeight
 * Description   : Sets the Weight (in WRR scheduling algorithm) for a
 *                 particular Tx ring.
 *
 * If multiple rings are configured and the WWR scheduling algorithm is
 * selected, the Weight must be programmed with a non-zero value. The maximum
 * value for the Weight is 0x64.
 * implements     Dwmac_Ip_SetTxRingWeight_Activity
 *END**************************************************************************/
void Dwmac_Ip_SetTxRingWeight(uint8 Instance, uint8 Ring, uint32 Weight)
{
	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Ring < Dwmac_apxState[Instance]->TxRingCount);
	DWMAC_DEV_ASSERT((Weight > 0U) && (Weight <= DWMAC_MAX_WEIGHT_VALUE));

	if (Dwmac_apxState[Instance]->TxRingCount > 1U)
	{
		DWMAC_SetTxQueueQuantumWeight(Dwmac_apxQueueBases[Instance][Ring], Weight);
	}
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_EnableTxStoreAndForward
 * Description   : Enables the store and forward feature on the transmit path.
 * implements     Dwmac_Ip_EnableTxStoreAndForward_Activity
 *END**************************************************************************/
void Dwmac_Ip_EnableTxStoreAndForward(uint8 Instance, uint8 Ring)
{
	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Ring < Dwmac_apxState[Instance]->TxRingCount);

	DWMAC_SetTxStoreAndForward(Dwmac_apxQueueBases[Instance][Ring]);
}

/*FUNCTION**********************************************************************
 *
 * Function Name : Dwmac_Ip_SetTxThreshold
 * Description   : Sets transmit threshold levels.
 *
 * The transmission starts when the packet size within the Tx Queue is larger
 * than the threshold. In addition, full packets with length less than the
 * threshold are also transmitted.
 * implements     Dwmac_Ip_SetTxThreshold_Activity
 *END**************************************************************************/
void Dwmac_Ip_SetTxThreshold(uint8 Instance,
							 uint8 Ring,
							 Dwmac_Ip_TxThresholdType ThresholdValue)
{
	DWMAC_DEV_ASSERT(Instance <  FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Ring < Dwmac_apxState[Instance]->TxRingCount);

	DWMAC_SetTxThreshold(Dwmac_apxQueueBases[Instance][Ring], ThresholdValue);
}
#endif /* (STD_ON == ETH_SET_TX_API) */

#if STD_ON == ETH_PHC_PPS_API
/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_IP_PPSOutputConfig
 * Description   : Set PHC PPS waveform output
 * implements    : DWMAC_IP_PPSOutputConfig_Activity
 *END**************************************************************************/
Dwmac_Ip_StatusType DWMAC_IP_PPSOutputConfig(uint8 Instance,
										uint32 ChIdx,
										boolean on,
										Dwmac_Ip_TimestampType StartTime,
										Dwmac_Ip_TimestampType PeriodTime)
{
	DWMAC_Type *Base;
	boolean ret;

	DWMAC_DEV_ASSERT(Instance < FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(ChIdx < FEATURE_DWMAC_PPSOUT_NUM);

	Base = Dwmac_apxBases[Instance];
	ret = DWMAC_PPSOutIsBusy(Base, ChIdx);
	if(ret == TRUE){
		return DWMAC_STATUS_BUSY;
	}

	if(on != TRUE){
		return(DWMAC_PPSOutputSet(Base, FALSE, ChIdx));
	}

	ret = DWMAC_PPSOutputTimeSet(Base, ChIdx, StartTime, PeriodTime);
	if(ret != DWMAC_STATUS_SUCCESS){
		return DWMAC_STATUS_ERROR;
	}

	return DWMAC_PPSOutputSet(Base, TRUE, ChIdx);
}
/*FUNCTION**********************************************************************
 *
 * Function Name : DWMAC_IP_CatchInputPPSConfig
 * Description   : Enables Local PHC catch extern PPS function
 * implements     DWMAC_IP_CatchInputPPSConfig
 *END**************************************************************************/
Dwmac_Ip_StatusType DWMAC_IP_CatchInputPPSConfig(uint8 Instance,
											DWMAC_Ip_ExternPPSCatchType Index,
											boolean on)
{
	DWMAC_DEV_ASSERT(Instance < FEATURE_DWMAC_NUM_INSTANCES);
	DWMAC_DEV_ASSERT(Index < FEATURE_DWMAC_PPSIN_NUM);

	return (DWMAC_CatchInputPPSConfig(Dwmac_apxBases[Instance], Index, on));
}
#endif /* (STD_ON == ETH_PHC_PPS_API) */

#define ETH_STOP_SEC_CODE
#include "Eth_MemMap.h"


#ifdef __cplusplus
}
#endif
/** @} */
