/**
*	@file	 Spi_Demo.c
*	@implements		Spi_Demo.c_Artifact
*	@version 1.0.0
*
*	@brief
*	@details
*
*	@addtogroup SPI_MODULE
*	@{
*/
/*=================================================================================================
*	Project				 : AUTOSAR 4.4 MCAL
*	Platform			 : M57
*	Peripheral			 : SPI
*	Dependencies		 : none
*
*
*	(c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*		Copyright 2019-2024 AXERA.
*	All Rights Reserved.
=================================================================================================*/

/*==================================================================================================
*										 INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Mcal.h"
#include "Spi.h"
#include "Spi_Demo.h"
#include "StdRegMacros.h"
#include "Irq.h"
#include "Spi_Irq.h"

#include "McalLib.h"

#include "CanTrcv_TJA1145_Cfg.h"
#include "CanTrcv_TJA1145.h"

#if (SPI_DMA_USED == STD_ON)
#include "Dma.h"
#endif

#ifdef __cplusplus
extern "C"{
#endif

/* SYNC or ASYNC, Set OFF when test spi slave */
#if (STD_ON == SPI_SLAVE_SUPPORT)
#define SPI_SYNC_MODE	STD_OFF /* Can't modify */
#else
#if (SPI_LEVEL_DELIVERED == LEVEL0)
#define SPI_SYNC_MODE	STD_ON /* Can't modify */
#elif (SPI_LEVEL_DELIVERED == LEVEL1)
#define SPI_SYNC_MODE	STD_OFF /* Can't modify */
#else
#define SPI_SYNC_MODE	STD_OFF /* Could modify ON or OFF when config as LEVEL2 */
#endif
#endif

#if ((STD_ON == SPI_SLAVE_SUPPORT) && (SPI_SYNC_MODE == STD_ON))
#error "spi-slave can not suppot sync-mode!!"
#endif

/* EB or IB, must match with your config in EB-tresos  */
#if (SPI_CHANNEL_BUFFERS_ALLOWED == USAGE0)
#define SPI_IB_USED		STD_ON /* Can't modify */
#elif (SPI_CHANNEL_BUFFERS_ALLOWED == USAGE1)
#define SPI_IB_USED		STD_OFF /* Can't modify */
#else
/* Could modify ON or OFF when config as USAGE2, But must match with your config in EB-tresos */
#define SPI_IB_USED		STD_OFF
#endif
/*==================================================================================================
*									   GLOBAL FUNCTIONS PROTOTYPES
==================================================================================================*/
/*==================================================================================================
*									   GLOBAL CONSTANT PROTOTYPES
==================================================================================================*/
#if (STD_OFF == SPI_LOOPBACK_MODE)

#ifndef MAX_BLOCK_NUM
#define MAX_BLOCK_NUM 4U
#endif

#define SPI_DEMO_LENGTH 128U

extern Spi_DataBufferType CanTrcv_30_Tja1145_SpiOutBuffer[(MAX_BLOCK_NUM)<<3];
extern Spi_DataBufferType CanTrcv_30_Tja1145_SpiInBuffer [(MAX_BLOCK_NUM)<<3];

static	Spi_DataBufferType MstSend_Data[SPI_DEMO_LENGTH];
static	Spi_DataBufferType MstRecv_Data[SPI_DEMO_LENGTH];

static	Spi_DataBufferType SlvSend_Data[SPI_DEMO_LENGTH];
static	Spi_DataBufferType SlvRecv_Data[SPI_DEMO_LENGTH];
#endif


/*==================================================================================================
*									   LOCAL VARIABLES
==================================================================================================*/

#define SPI_START_SEC_VAR_INIT_8
#include "Spi_MemMap.h"

#if (STD_ON == SPI_SLAVE_MODE_TEST)
static SPI_DEMO_RUNNING_STATE Spi_Demo_Status = SPI_DEMO_IDLE_STATE;
#endif

#define SPI_STOP_SEC_VAR_INIT_8
#include "Spi_MemMap.h"

/*==================================================================================================
*									   GLOBAL FUNCTIONS
==================================================================================================*/
#define SPI_START_SEC_CODE
/* @violates @ref SPI_PBCFG_C_REF_1 Only preprocessor statements and comments before '#include'
* @violates @ref SPI_PBCFG_C_REF_2 MISRA 2004 Required Rule 19.15, precautions to prevent the
*	contents of a header file being included twice.*/
#include "Spi_MemMap.h"

#ifdef SPI_DEBUG
void Spi_PrintBuf(Spi_ChannelType Channel, Spi_DataBufferType *Buf, Spi_NumberOfDataType Length);
#endif

void S_SpiJob0EndCB(void)
{
	#ifdef SPI_DEBUG
	printf("Spi transfer job0 end callback!\r\n");
	/* channel-0 used for spi-slv test */
	printf("Spi Slave receive data:\r\n");
	Spi_PrintBuf(SpiConf_SpiChannel_SpiChannel_S_0, SlvRecv_Data, SPI_DEMO_LENGTH);
	#endif
}

void M_SpiJob1EndCB(void)
{
	#ifdef SPI_DEBUG
	printf("Spi transfer job1 end callback!\r\n");
	/* channel-1 used for spi-mst test */
	printf("Spi Master receive data:\r\n");
	Spi_PrintBuf(SpiConf_SpiChannel_SpiChannel_M_1, MstRecv_Data, SPI_DEMO_LENGTH);
	#endif

}

void S_SpiJob0StartCB(void)
{
	#ifdef SPI_DEBUG
	printf("Spi transfer job0 start callback!\r\n");
	/* channel-0 used for spi-slv test */
	printf("Spi Slave Send data:\r\n");
	Spi_PrintBuf(SpiConf_SpiChannel_SpiChannel_S_0, SlvSend_Data, SPI_DEMO_LENGTH);
	#endif
}

void M_SpiJob1StartCB(void)
{
	#ifdef SPI_DEBUG
	printf("Spi transfer job1 start callback!\r\n");
	/* channel-1 used for spi-mst test */
	printf("Spi Master send data:\r\n");
	Spi_PrintBuf(SpiConf_SpiChannel_SpiChannel_M_1, MstSend_Data, SPI_DEMO_LENGTH);
	#endif

}

void mySpiSeq0EndCB(void)
{
	#ifdef SPI_DEBUG
	printf("Spi transfer Seq0 end callback!\r\n");
	#endif
}

void mySpiSeq1EndCB(void)
{
	#ifdef SPI_DEBUG
	printf("Spi transfer Seq1 end callback!\r\n");
	#endif
}


Std_ReturnType Spi_SetupBuf(Spi_ChannelType Channel, Spi_DataBufferType *TxBufPtr, Spi_DataBufferType *RxBufPtr,
		Spi_NumberOfDataType Length)
{
	Std_ReturnType Status = (Std_ReturnType)E_OK;

#if (SPI_IB_USED == STD_ON)
	Status = Spi_WriteIB(Channel, TxBufPtr);
#else
	Status = Spi_SetupEB(Channel, TxBufPtr, RxBufPtr,Length);
#endif
	if (E_OK != Status) {
		#ifdef SPI_DEBUG
		printf("Spi ch[%d] setup buf failed!\r\n", Channel);
		#endif
	}

	return Status;
}

Std_ReturnType Spi_Transfer(Spi_SequenceType Sequence)
{
	Std_ReturnType Status = (Std_ReturnType)E_OK;
#if (SPI_SYNC_MODE == STD_ON)
	Status = Spi_SyncTransmit(Sequence);
#else
	Status = Spi_AsyncTransmit(Sequence);
#endif

	if (E_OK != Status) {
		#ifdef SPI_DEBUG
		printf("Spi Seq[%d] transfer failed!\r\n", Sequence);
		#endif
	}

	return Status;
}

#ifdef SPI_DEBUG
void Spi_PrintBuf(Spi_ChannelType Channel, Spi_DataBufferType *Buf, Spi_NumberOfDataType Length)
{
	int i;
#if (SPI_IB_USED == STD_ON)
	Spi_ReadIB(Channel, Buf);
#endif
	printf("Spi CH[%d] data:\r\n", Channel);
	for (i=0; i<Length; i++) {
		printf(" 0x%x", Buf[i]);
		if ((i+1) % 8 ==0U) {
			printf("\r\n");
		}
	}
	printf("\r\n");
}
#endif


void Spi_Demo(void)
{
	#if (STD_ON == SPI_SLAVE_MODE_TEST)
	int i;
	uint32 u32Times = 0;
	Std_ReturnType Ret = (Std_ReturnType)E_NOT_OK;

	ax_memset(MstRecv_Data, 0, sizeof(MstRecv_Data));
	ax_memset(SlvRecv_Data, 0, sizeof(SlvRecv_Data));

	for (i=0; i< SPI_DEMO_LENGTH; i++) {
			MstSend_Data[i] = 0x11U + i;
			SlvSend_Data[i] = 0x22U + i;
	}
	#endif
#ifdef SPI_LEVEL_DELIVERED
#if (SPI_LEVEL_DELIVERED != LEVEL0)

	#ifdef SPI_0_ENABLED
	#if (SPI_0_ENABLED == STD_ON)
		Irq_Request(IRQ_NUM_SAFETY_SPI_M_1, Spi_DWspi_IsrTCF_SPI_0);
		Irq_Enable(IRQ_NUM_SAFETY_SPI_M_1);
	#endif
	#endif

	#ifdef SPI_1_ENABLED
	#if (SPI_1_ENABLED == STD_ON)
		Irq_Request(IRQ_NUM_SAFETY_SPI_M_2, Spi_DWspi_IsrTCF_SPI_1);
		Irq_Enable(IRQ_NUM_SAFETY_SPI_M_2);
	#endif
	#endif

	#ifdef SPI_2_ENABLED
	#if (SPI_2_ENABLED == STD_ON)
		Irq_Request(IRQ_NUM_SAFETY_SPI_M_3, Spi_DWspi_IsrTCF_SPI_2);
		Irq_Enable(IRQ_NUM_SAFETY_SPI_M_3);
	#endif
	#endif

	#ifdef SPI_3_ENABLED
	#if (SPI_3_ENABLED == STD_ON)
		Irq_Request(IRQ_NUM_SAFETY_SPI_M_4, Spi_DWspi_IsrTCF_SPI_3);
		Irq_Enable(IRQ_NUM_SAFETY_SPI_M_4);
	#endif
	#endif

	#ifdef SPI_4_ENABLED
	#if (SPI_4_ENABLED == STD_ON)
		Irq_Request(IRQ_NUM_SAFETY_SPI_M_6, Spi_DWspi_IsrTCF_SPI_4);
		Irq_Enable(IRQ_NUM_SAFETY_SPI_M_6);
	#endif
	#endif

	#if !defined(SPIPhy5_IPC_MODE) || (SPIPhy5_IPC_MODE == STD_OFF)
	#if (STD_ON == SPI_SLAVE_MODE_TEST)
	#ifdef SPI_5_ENABLED
	#if (SPI_5_ENABLED == STD_ON)
		Irq_Request(IRQ_NUM_SAFETY_SPI_SLV_0, Spi_DWspi_IsrTCF_SPI_5);
		Irq_Enable(IRQ_NUM_SAFETY_SPI_SLV_0);
	#endif
	#endif
	#endif
	#endif

#endif /* SPI_LEVEL_DELIVERED != LEVEL0 */
#endif /* SPI_LEVEL_DELIVERED */

#ifdef SPI_DEBUG
#if (SPI_IB_USED == STD_ON)
#if (SPI_SYNC_MODE == STD_ON)
	printf("------SPI SYNC-IB mode test------\r\n");
#else
	printf("------SPI ASYNC-IB mode test------\r\n");
#endif //SYNC_MODE
#else
#if (SPI_SYNC_MODE == STD_ON)
	printf("------SPI SYNC-EB mode test------\r\n");
#else
	printf("------SPI ASYNC-EB mode test------\r\n");
#endif //SYNC_MODE
#endif //IB_USED
#endif


#if (SPI_VERSION_INFO_API == STD_ON)
	Std_VersionInfoType Spi_Version;
	Spi_GetVersionInfo(&Spi_Version);

	printf("Spi vendor Id is:%d, module id is:%d, major version is:%d, minor version is:%d, patch version is:%d.\r\n",
		   Spi_Version.vendorID, Spi_Version.moduleID, Spi_Version.sw_major_version, Spi_Version.sw_minor_version,
		   Spi_Version.sw_patch_version);
#endif

#if (SPI_PRECOMPILE_SUPPORT == STD_ON)
	Spi_Init(NULL_PTR);
#else
	Spi_Init(&Spi_PBCfgVariantPredefined);
#endif

#if (SPI_SYNC_MODE == STD_OFF)
	if (E_OK != Spi_SetAsyncMode(SPI_INTERRUPT_MODE)) {
		#ifdef SPI_DEBUG
		printf("Spi set asyncmode failed!\r\n");
		#endif
	}
#endif

#if (SPI_DMA_USED == STD_ON)
	Dma_Init(NULL_PTR);
#endif

#if ((STD_OFF == SPI_SLAVE_MODE_TEST))
#if (SpiPhyUnit_0_LOOPBACK_MODE == STD_OFF)

	ax_memset(&CanTrcv_30_Tja1145_SpiOutBuffer[0],0, (MAX_BLOCK_NUM)<<3);
   	ax_memset(&CanTrcv_30_Tja1145_SpiInBuffer[0], 0, (MAX_BLOCK_NUM)<<3);
	#if (TJA1145_MEM_TEST == STD_ON)
	uint8 Tja1145_MemBlockWrite_DataTest[4] = {0xA1,0xB2,0xC3,0xD4};
	#endif

	TJA1145_Device_ID_t Tja1145_DevID;

	Tja1145_DevID = CanTrcv_Tja1145_ID_Read();

	#ifdef SPI_DEBUG
	printf("Tja1145 device id read end,device ID :%x\r\n",Tja1145_DevID);
	#endif
	printf("M57TEST-SAFETY-SPI-0001 Test %s \r\n", ((Tja1145_DevID == TJA1145_IDS_DEVICE_ID_TJA1145) || (Tja1145_DevID ==TJA1145_IDS_DEVICE_ID_TJA1145FD)) ? "Success" : "Fail");
	#if (TJA1145_MEM_TEST == STD_ON)
	(void)CanTrcv_Tja1145_MemBlock_WR_Test(&Tja1145_MemBlockWrite_DataTest[0]);
	#endif
#endif
#endif

#if ((STD_ON == SPI_SLAVE_MODE_TEST))
	while ((SPI_DEMO_END_STATE != Spi_Demo_Status))
	{
		if (SPI_DEMO_FAILED_STATE == Spi_Demo_Status) {
			break;
		}

		switch (Spi_Demo_Status)
		{
			case SPI_DEMO_IDLE_STATE:
				/* channel-0 used for spi-slv test */
				Ret = Spi_SetupBuf(SpiConf_SpiChannel_SpiChannel_S_0, SlvSend_Data, SlvRecv_Data, SPI_DEMO_LENGTH);
				if (E_OK != Ret) {
					Spi_Demo_Status = SPI_DEMO_FAILED_STATE;
					continue;
				}

				/* channel-1 used for spi-mst test */
				Ret = Spi_SetupBuf(SpiConf_SpiChannel_SpiChannel_M_1, MstSend_Data, MstRecv_Data, SPI_DEMO_LENGTH);
				if (E_OK != Ret) {
					Spi_Demo_Status = SPI_DEMO_FAILED_STATE;
					continue;
				}

				if (E_OK == Ret) {
					Spi_Demo_Status = SPI_DEMO_START_STATE;
					u32Times = 0;
				}
				break;

			case SPI_DEMO_START_STATE:
				if (SPI_IDLE == Spi_GetStatus()) {
						/* Sequence-0 used for spi-slv test */
						Ret = Spi_Transfer(SpiConf_SpiSequence_SpiSequence_0_S);
						if (E_OK != Ret) {
							Spi_Demo_Status = SPI_DEMO_FAILED_STATE;
							continue;
						}
					/* Sequence-1 used for spi-mst test */
					Ret = Spi_Transfer(SpiConf_SpiSequence_SpiSequence_1_M);
					if (E_OK != Ret) {
						Spi_Demo_Status = SPI_DEMO_FAILED_STATE;
						continue;
					}

					if (E_OK == Ret) {
						Spi_Demo_Status = SPI_DEMO_WAIT_STATE;
						u32Times = 0;
					}
					} else {
						Mcal_DelayMs(50);
						if (u32Times ++ > 10) {
							printf("Spi test: transfer wait idle timeout!\r\n");
							Spi_Demo_Status = SPI_DEMO_FAILED_STATE;
						}
					}
				break;
			case SPI_DEMO_WAIT_STATE:
				if (SPI_IDLE == Spi_GetStatus()) {
					Spi_Demo_Status = SPI_DEMO_STOP_STATE;

				} else {
					Mcal_DelayMs(50);
					if (u32Times ++ > 10) {
						#ifdef SPI_DEBUG
						printf("Spi test: GetStatus wait idle timeout!\r\n");
						#endif
						Spi_Demo_Status = SPI_DEMO_FAILED_STATE;
					}
				}
				break;
			case SPI_DEMO_STOP_STATE:
				Spi_Demo_Status = SPI_DEMO_DEINIT_STATE;
				#ifdef SPI_DEBUG
				printf("Spi have been stopped, spi status%d!\r\n",(uint32)Spi_GetStatus());
				#endif
				break;

			case SPI_DEMO_DEINIT_STATE:
				Spi_DeInit();
				Spi_Demo_Status = SPI_DEMO_END_STATE;
				break;
			case SPI_DEMO_FAILED_STATE:
				break;
			default:
				break;
		}
	}
	printf("M57TEST-SAFETY-SPI-0002 Test %s \r\n", Spi_Demo_Status == SPI_DEMO_FAILED_STATE ? "Fail" : "Success");
#endif
}


#define SPI_STOP_SEC_CODE
/** @violates @ref SPI_PBCFG_C_REF_1 Only preprocessor statements and comments before '#include' */
/** @violates @ref SPI_PBCFG_C_REF_2 MISRA 2004 Required Rule 19.15, precautions to prevent the
*	contents of a header file being included twice.*/
#include "Spi_MemMap.h"

#ifdef __cplusplus
}
#endif

