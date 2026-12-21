/**
*	@file	 Spi_DWSPI.h
*	@implements Spi_DWSPI.h_Artifact
*	@version 1.0.0
*
*	@brief	 AUTOSAR Spi - DWSPI LLD header file.
*	@details DWSPI peripheral LLD header file.

*	@addtogroup [SPI_MODULE]
*	@{
*/
/*==================================================================================================
*	Project				 : AUTOSAR 4.4 MCAL
*	Platform			 : M57
*	Peripheral			 : DWSPI
*	Dependencies		 : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*	All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef SPI_DWSPI_H
#define SPI_DWSPI_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters.
*
* @section Spi_DWSPI_h_REF_1
* Violates MISRA 2004 Advisory Rule 19.1,
* #include statements in a file should only be preceded by other preprocessor directives or comments.
* AUTOSAR imposes the specification of the sections in which certain parts of the driver must be placed.
*
* @section Spi_DWSPI_h_REF_2
* Violates MISRA 2004 Required Rule 19.15,
* Precautions shall be taken in order to prevent the contents of a header file being included twice.
* This comes from the order of includes in the .c file and from include dependencies. As a safe
* approach, any file must include all its dependencies. Header files are already protected against
* double inclusions. The inclusion of Spi_MemMap.h is as per Autosar requirement MEMMAP003.
*
* @section Spi_DWSPI_h_REF_3
* Violates MISRA 2004 Advisory Rule 19.7,
* A function should be used in preference to a function-like macro.
* This violation is due to function like macros defined for register operations.
* Function like macros are used to reduce code complexity.
*
* @section Spi_DWSPI_h_REF_4
* Violates MISRA 2004 Required Rule 1.4,
* The compiler/linker shall be checked to ensure that 31 character significance and case sensitivity are
* supported for external identifiers.
* This violation is due to the requirement that requests to have a file version check.
*
* @section Spi_DWSPI_h_REF_5
* Violates MISRA 2004 Required Rule 8.8,
* An external object or function shall be declared in one and only one file.
*
* @section Spi_DWSPI_h_REF_6
* Violates MISRA 2004 Required Rule 19.4,
* C macros shall only expand to a braced initialiser, a constant, a string literal, a parenthesised expression,
* a type qualifier, a storage class specifier, or a do-while-zero construct.
*/

/*==================================================================================================
*										 INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
*							   SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define SPI_MODULE_ID_DWSPI					   83
#define SPI_VENDOR_ID_DWSPI					   212
#define SPI_AR_RELEASE_MAJOR_VERSION_DWSPI	   4
#define SPI_AR_RELEASE_MINOR_VERSION_DWSPI	   4
#define SPI_AR_RELEASE_REVISION_VERSION_DWSPI  0
#define SPI_SW_MAJOR_VERSION_DWSPI			   1
#define SPI_SW_MINOR_VERSION_DWSPI			   0
#define SPI_SW_PATCH_VERSION_DWSPI			   7

/*==================================================================================================
*									  FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*										   CONSTANTS
==================================================================================================*/


/*==================================================================================================
*									   DEFINES AND MACROS
==================================================================================================*/
/**
* @brief  Map HWUnit to DWSPI device structure.
*/
/*
* @violates @ref Spi_DWSPI_h_REF_3 A function should be used in preference to a function-like macro.
*/
#define DWSPI_HWUNIT2DWSPI(HWUnit)	  (&Spi_DWspi_aDeviceState[(HWUnit)])

/*==================================================================================================
*											 ENUMS
==================================================================================================*/


/*==================================================================================================
*								 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
* @brief This structure holds runtime configuration parameters for Spi handler.
*/
typedef struct
{
    /**< @brief Reference to the corresponding HWUnit config instance. */
    Spi_HWUnitConfigType *pcHWUnitConfig;
#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
#if (SPI_DMA_USED == STD_ON)
    /**< @brief Address of SPI Fifo. */
    uint32 u32DmaAddr;
    /**< @brief Channel ID used for dma TX. */
    sint32 s32DmaTxCh;
    /**< @brief Channel ID used for dma RX. */
    sint32 s32DmaRxCh;
    /**< @brief Req ID used for request DMA TX channel. */
    uint32 u32DmaTxReqId;
    /**< @brief Req ID used for request DMA RX channel. */
    uint32 u32DmaRxReqId;
#endif
#endif
    /**< @brief Position in ChannelIndexList to the channel in transmission. */
    Spi_ChannelType *pcCurrentChannelIndexPointer;
    /**< @brief Reference to the current job. */
    Spi_JobConfigType *pcCurrentJob;
    /**< @brief Indicates if this is the last chunk of data in the job. */
    boolean bIsEndOfJob;
    /**< @brief Pointer to the Tx buffer of the channel currently in transmission. */
    Spi_DataBufferType *pCurrentTxBuffer;
    /**< @brief Pointer to the Rx buffer of the channel currently in transmission. */
    Spi_DataBufferType *pCurrentRxBuffer;
     /**< @brief The frame command value to be used for the channel in transmission. */
    uint32 u32CurrentCmd;
    /**< @brief Number of channels in a pending job, not yet transmitted. */
    Spi_ChannelType RemainingChannels;
    /**< @brief Number of frames in a pending channel, not yet transmitted. */
    Spi_NumberOfDataType RemainingData;
    /**< @brief Memory mapped registers base address. */
    uint32 u32DWspiBaseAddress;
    /**< @brief Asynchronous operating mode of the DWSPI unit. */
    Spi_AsyncModeType AsyncMode;
    /**< @brief Pointer to the Autosar HW unit SPI state. */
    Spi_StatusType *pStatus;
    Spi_NumberOfDataType ReceivedData;
    /**< @brief Flag that indicates a poll request */
    uint8 u8IsPollRequest;

    uint8 n_bytes;		/* DRx Reg used in bytes */
    uint32 ver;			/* Synopsys component version */
    uint32 fifo_len;	/* depth of the FIFO buffer */
    uint32 dfs_offset;	/* CTRLR0 DFS field offset */
    uint32 current_freq;/* frequency in hz */
    uint32 u32CsGpio;		/* spi cs gpio */
    boolean sync_mode;	/* sync or async mode */
} Spi_DWspi_DeviceStateType;


/*==================================================================================================
*								 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#define SPI_START_SEC_VAR_INIT_UNSPECIFIED
/*
* @violates @ref Spi_DWSPI_h_REF_1 #include statements in a file should only be preceded
*		 by other preprocessor directives or comments.
*
* @violates @ref Spi_DWSPI_h_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/

 #include "Spi_MemMap.h"


#define SPI_STOP_SEC_VAR_INIT_UNSPECIFIED
/*
* @violates @ref Spi_DWSPI_h_REF_1 #include statements in a file should only be preceded
*		 by other preprocessor directives or comments.
*
* @violates @ref Spi_DWSPI_h_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
 #include "Spi_MemMap.h"

#if ((SPI_DMA_USED == STD_ON) && \
    ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2)))
/*
* @violates @ref Spi_DWSPI_h_REF_4 The compiler/linker shall be checked to
* ensure that 31 character signifiance and case sensitivity are supported for
* external identifiers.
*/
    #define SPI_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
#else
    #define SPI_START_SEC_VAR_NO_INIT_UNSPECIFIED
#endif /* ((SPI_DMA_USED == STD_ON) && ((SPI_LEVEL_DELIVERED == LEVEL1) ||
        (SPI_LEVEL_DELIVERED == LEVEL2))) */

/*
* @violates @ref Spi_DWSPI_h_REF_1 #include statements in a file should only be preceded
*		 by other preprocessor directives or comments.
* @violates @ref Spi_DWSPI_h_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
 #include "Spi_MemMap.h"

/**
* @brief Keep the HWUnit internal fields.
*/
/*
* @violates @ref Spi_DWSPI_h_REF_5 An external object or function shall be declared in one and
* only one file
*/
extern Spi_DWspi_DeviceStateType Spi_DWspi_aDeviceState[SPI_MAX_HWUNIT];

#if ((SPI_DMA_USED == STD_ON) && \
    ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2)))
/*
* @violates @ref Spi_DWSPI_h_REF_4 The compiler/linker shall be checked to
* ensure that 31 character signifiance and case sensitivity are supported for
* external identifiers.
*/
    #define SPI_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
#else
    #define SPI_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#endif /* ((SPI_DMA_USED == STD_ON) && ((SPI_LEVEL_DELIVERED == LEVEL1) ||
        (SPI_LEVEL_DELIVERED == LEVEL2))) */

/*
* @violates @ref Spi_DWSPI_h_REF_1 #include statements in a file should only be preceded
*		 by other preprocessor directives or comments.
* @violates @ref Spi_DWSPI_h_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
 #include "Spi_MemMap.h"

/*==================================================================================================
*									 FUNCTION PROTOTYPES
==================================================================================================*/
#define SPI_START_SEC_CODE
/*
* @violates @ref Spi_DWSPI_h_REF_1 #include statements in a file should only be preceded
*		 by other preprocessor directives or comments.
*
* @violates @ref Spi_DWSPI_h_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
 #include "Spi_MemMap.h"

void Spi_DWspi_Init(Spi_HWUnitType HWUnit, Spi_StatusType *pStatus);

void Spi_DWspi_DeInit(Spi_HWUnitType HWUnit);

#if ( (SPI_LEVEL_DELIVERED == LEVEL2) || (SPI_LEVEL_DELIVERED == LEVEL0) )
Std_ReturnType Spi_DWspi_SyncTransmit(Spi_SequenceType Sequence);
#endif

#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
void Spi_DWspi_JobTransfer(Spi_JobConfigType *pcJobConfig);
#endif

#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
void Spi_DWspi_IrqConfig(Spi_HWUnitType HWUnit, Spi_AsyncModeType AsyncMode);
#endif

#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
void Spi_DWspi_IrqPoll(Spi_HWUnitType HWUnit);
#endif

#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
void Spi_DWspi_IsrFifoRx(Spi_DWspi_DeviceStateType *pDWspiDev, uint8 u8HWoffset);
int dw_spi_transfer_irq_handler(Spi_DWspi_DeviceStateType *pDWspiDev);
#endif

#if ((SPI_CANCEL_API == STD_ON) && (SPI_SLAVE_SUPPORT == STD_ON))
void Spi_DWspi_SlaveCancel(Spi_SequenceType Sequence);
#endif

#if ((SPI_DMA_USED == STD_ON) && \
    ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2)))
void Spi_DWspi_IsrDmaRx(Spi_DWspi_DeviceStateType *pDWspiDev);
#endif

#define SPI_STOP_SEC_CODE
/*
* @violates @ref Spi_DWSPI_h_REF_1 #include statements in a file should only be preceded
*		 by other preprocessor directives or comments.
*
* @violates @ref Spi_DWSPI_h_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
 #include "Spi_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* SPI_DWSPI_H */

/** @} */
