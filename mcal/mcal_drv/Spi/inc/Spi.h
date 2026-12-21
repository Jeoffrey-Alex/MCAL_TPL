/**
*	@file	 Spi.h
*	@implements Spi.h_Artifact
*	@version 1.0.0
*
*	@brief	 AUTOSAR Spi - Spi driver header file.
*	@details AUTOSAR specific Spi driver header file.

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

#ifndef SPI_H
#define SPI_H

#ifdef __cplusplus
extern "C"
{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters.
*
* @section Spi_h_REF_1
* Violates MISRA 2004 Required Rule 1.4,
* The compiler/linker shall be checked to ensure that 31 character significance and case sensitivity
* are supported for external identifiers.
* This violation is due to the requirement that requests to have a file version check.
*
* @section Spi_h_REF_2
* Violates MISRA 2004 Required Rule 8.8,
* Precautions shall be taken in order to prevent the redeclaration of external objects.
* An external object shall be declared in only one file.
*
* @section Spi_h_REF_3
* Violates MISRA 2004 Required Rule 19.15,
* Precautions shall be taken in order to prevent the contents of a header file being included twice.
* The inclusion of Spi_MemMap.h is as per Autosar requirement MEMMAP003.
*
* @section Spi_h_REF_4
* Violates MISRA 2004 Required Rule 8.7,
* Objects shall be defined at block scope if they are only accessed from within a single function.
* It is required by the AUTOSAR standard that the objects are defined as external.
*
*/
/*==================================================================================================
*										 INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

#include "Std_Types.h"
#include "Mcal.h"
#include "Spi_Cfg.h"
#include "Spi_IPW_Types.h"

/*==================================================================================================
*							   SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define SPI_VENDOR_ID					 212
#define SPI_MODULE_ID					 83
#define SPI_AR_RELEASE_MAJOR_VERSION	 4
#define SPI_AR_RELEASE_MINOR_VERSION	 4
#define SPI_AR_RELEASE_REVISION_VERSION  0
#define SPI_SW_MAJOR_VERSION			 1
#define SPI_SW_MINOR_VERSION			 0
#define SPI_SW_PATCH_VERSION			 7
/*==================================================================================================
*									  FILE VERSION CHECKS
==================================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
#if (SPI_VENDOR_ID != STD_VENDOR_ID)
	#error "Spi.h and Std_Types.h have different vendor ids"
#endif
#if (( SPI_AR_RELEASE_MAJOR_VERSION    != STD_AR_RELEASE_MAJOR_VERSION) || \
	( SPI_AR_RELEASE_MINOR_VERSION    != STD_AR_RELEASE_MINOR_VERSION) || \
	( SPI_AR_RELEASE_REVISION_VERSION != STD_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Spi.h and Std_Types.h are different"
#endif
#endif

/* Check if this header file and Mcal.h are of the same vendor */
#if (SPI_VENDOR_ID != MCAL_VENDOR_ID)
	#error "Spi.h and Mcal.h have different vendor ids"
#endif

#if (( SPI_AR_RELEASE_MAJOR_VERSION    != MCAL_AR_RELEASE_MAJOR_VERSION) || \
	 ( SPI_AR_RELEASE_MINOR_VERSION    != MCAL_AR_RELEASE_MINOR_VERSION) || \
	 ( SPI_AR_RELEASE_REVISION_VERSION != MCAL_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Spi.h and Mcal.h are different"
#endif

/* Check if this header file and Spi_Cfg.h are of the same vendor */
#if (SPI_VENDOR_ID != SPI_VENDOR_ID_CFG)
	#error "Spi.h and Spi_Cfg.h have different vendor ids"
#endif
#if (SPI_MODULE_ID != SPI_MODULE_ID_CFG)
	#error "Spi.H and Spi_Cfg.h have different module ids"
#endif
#if (( SPI_AR_RELEASE_MAJOR_VERSION    != SPI_AR_RELEASE_MAJOR_VERSION_CFG) || \
	 ( SPI_AR_RELEASE_MINOR_VERSION    != SPI_AR_RELEASE_MINOR_VERSION_CFG) || \
	 ( SPI_AR_RELEASE_REVISION_VERSION != SPI_AR_RELEASE_REVISION_VERSION_CFG))
#error "AutoSar Version Numbers of Spi.h and Spi_Cfg.h are different"
#endif
#if (( SPI_SW_MAJOR_VERSION != SPI_SW_MAJOR_VERSION_CFG) || \
	 ( SPI_SW_MINOR_VERSION != SPI_SW_MINOR_VERSION_CFG) || \
	 ( SPI_SW_PATCH_VERSION != SPI_SW_PATCH_VERSION_CFG))
#error "Software Version Numbers of Spi.h and Spi_Cfg.h are different"
#endif

/* Check if this header file and Spi_IPW_Types.h are of the same vendor */
#if (SPI_VENDOR_ID != SPI_IPW_TYPES_VENDOR_ID)
	#error "Spi.h and Spi_IPW_Types.h have different vendor ids"
#endif
#if (SPI_MODULE_ID != SPI_IPW_TYPES_MODULE_ID)
	#error "Spi.H and Spi_IPW_Types.h have different module ids"
#endif
#if (( SPI_AR_RELEASE_MAJOR_VERSION    != SPI_IPW_TYPES_AR_RELEASE_MAJOR_VERSION) || \
	 ( SPI_AR_RELEASE_MINOR_VERSION    != SPI_IPW_TYPES_AR_RELEASE_MINOR_VERSION) || \
	 ( SPI_AR_RELEASE_REVISION_VERSION != SPI_IPW_TYPES_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Spi.h and Spi_IPW_Types.h are different"
#endif
#if (( SPI_SW_MAJOR_VERSION != SPI_IPW_TYPES_SW_MAJOR_VERSION) || \
	 ( SPI_SW_MINOR_VERSION != SPI_IPW_TYPES_SW_MINOR_VERSION) || \
	 ( SPI_SW_PATCH_VERSION != SPI_IPW_TYPES_SW_PATCH_VERSION))
#error "Software Version Numbers of Spi.h and Spi_IPW_Types.h are different"
#endif

/*==================================================================================================
*										   CONSTANTS
==================================================================================================*/

/*==================================================================================================
*									   DEFINES AND MACROS
==================================================================================================*/
#define SPI_PHYUNIT_SYNC_U32		((uint32)1u)
#define SPI_PHYUNIT_ASYNC_U32		((uint32)0u)

/* Error Values */
/**
* @brief API service called with wrong parameter.
*
* @implements Spi_ErrorCodes_define
*/
#define SPI_E_PARAM_CHANNEL		  ((uint8)0x0Au)
/**
* @brief API service called with wrong parameter.
*
* @implements Spi_ErrorCodes_define
*/
#define SPI_E_PARAM_JOB			  ((uint8)0x0Bu)
/**
* @brief API service called with wrong parameter.
*
* @implements Spi_ErrorCodes_define
*/
#define SPI_E_PARAM_SEQ			  ((uint8)0x0Cu)
/**
* @brief API service called with wrong parameter.
*
* @implements Spi_ErrorCodes_define
*/
#define SPI_E_PARAM_LENGTH		  ((uint8)0x0Du)
/**
* @brief API service called with wrong parameter.
*
* @implements Spi_ErrorCodes_define
*/
#define SPI_E_PARAM_UNIT		  ((uint8)0x0Eu)
/**
* @brief API service used without module initialization.
*
* @implements Spi_ErrorCodes_define
*/
#define SPI_E_UNINIT			  ((uint8)0x1Au)
/**
* @brief Services called in a wrong sequence.
*
* @implements Spi_ErrorCodes_define
*/
#define SPI_E_SEQ_PENDING		  ((uint8)0x2Au)
/**
* @brief Synchronous transmission service called at wrong time.
*
* @implements Spi_ErrorCodes_define
*/
#define SPI_E_SEQ_IN_PROCESS	  ((uint8)0x3Au)
/**
* @brief API SPI_Init service called while the SPI driver has already been initialized.
*
* @implements Spi_ErrorCodes_define
*/
#define SPI_E_ALREADY_INITIALIZED ((uint8)0x4Au)

/**
* @brief   The number of sequences, jobs or channels exceeds precompile time sizes.
* @details The number of sequences, jobs or channels in the configuration
*		   exceeds precompile time related sizes:
*		   SPI_MAX_SEQUENCE, SPI_MAX_JOB or SPI_MAX_CHANNEL.
*
* @implements Spi_ErrorCodes_define
*/
#define SPI_E_CONFIG_OUT_OF_RANGE ((uint8)0x5Au)

/**
* @brief   When a sequence contains uninitialized external buffers.
*
* @implements Spi_ErrorCodes_define
*/
#define SPI_E_PARAM_EB_UNIT		  ((uint8)0x5Bu)

/**
* @brief   No job in sequence.
*
* @implements Spi_ErrorCodes_define
*/
#define SPI_E_SEQ_EMPTY			  ((uint8)0x5Cu)

/**
* @brief   No channel in job.
*
* @implements Spi_ErrorCodes_define
*/
#define SPI_E_JOB_EMPTY			  ((uint8)0x5Du)
/**
* @brief   If the parameter versioninfo is NULL_PTR.
*
* @implements Spi_ErrorCodes_define
*/
#define SPI_E_PARAM_POINTER			  ((uint8)0x10u)

/**
* @brief   API service called with wrong parameter
*
* @implements Spi_ErrorCodes_define
*/
#define SPI_E_SLAVEMODE			  ((uint8)0x5Eu)

#define SPI_CHANNEL_FLAG_TX_DEFAULT_U8 ((uint8) 0x01u) /* TX Buffer is NULL */
#define SPI_CHANNEL_FLAG_RX_DISCARD_U8 ((uint8) 0x02u) /* RX Buffer is NULL */

	/* Service IDs */
/**
* @brief API service ID for SPI Init function.
* @details Parameters used when raising an error or exception.
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_INIT_ID				 ((uint8) 0x00u)
/**
* @brief API service ID for SPI DeInit function.
* @details Parameters used when raising an error or exception.
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_DEINIT_ID			 ((uint8) 0x01u)
/**
* @brief API service ID for SPI write IB function.
* @details Parameters used when raising an error or exception.
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_WRITEIB_ID			 ((uint8) 0x02u)
/**
* @brief API service ID for SPI async transmit function.
* @details Parameters used when raising an error or exception.
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_ASYNCTRANSMIT_ID	 ((uint8) 0x03u)
/**
* @brief API service ID for SPI read IB function.
* @details Parameters used when raising an error or exception.
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_READIB_ID			 ((uint8) 0x04u)
/**
* @brief API service ID for SPI setup EB function.
* @details Parameters used when raising an error or exception.
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_SETUPEB_ID			 ((uint8) 0x05u)
/**
* @brief API service ID for SPI get status function.
* @details Parameters used when raising an error or exception.
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_GETSTATUS_ID		 ((uint8) 0x06u)
/**
* @brief API service ID for SPI get job result function.
* @details Parameters used when raising an error or exception.
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_GETJOBRESULT_ID		 ((uint8) 0x07u)
/**
* @brief API service ID for SPI get sequence result function.
* @details Parameters used when raising an error or exception.
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_GETSEQUENCERESULT_ID ((uint8) 0x08u)
/**
* @brief API service ID for SPI get version info function.
* @details Parameters used when raising an error or exception.
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_GETVERSIONINFO_ID	 ((uint8) 0x09u)
/**
* @brief API service ID for SPI sync transmit function.
* @details Parameters used when raising an error or exception.
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_SYNCTRANSMIT_ID		 ((uint8) 0x0Au)
/**
* @brief API service ID for SPI get hwunit status function.
* @details Parameters used when raising an error or exception.
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_GETHWUNITSTATUS_ID	 ((uint8) 0x0Bu)
/**
* @brief API service ID for SPI cancel function.
* @details Parameters used when raising an error or exception.
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_CANCEL_ID			 ((uint8) 0x0Cu)
/**
* @brief API service ID for SPI set async mode function.
* @details Parameters used when raising an error or exception.
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_SETASYNCMODE_ID		 ((uint8) 0x0Du)
/**
* @brief API service ID for SPI main function
* @details Parameters used when raising an error or exception
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_MAINFUNCTION_HANDLING_ID  ((uint8)0x10u)
/**
* @brief API service ID for SPI set HW Unit async mode.
* @details Parameters used when raising an error or exception.
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_SETHWUNITASYNCMODE_ID  ((uint8)0x80u)
/**
* @brief API service ID for SPI Set Clock Mode.
* @details Parameters used when raising an error or exception.
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_SETCLOCKMODE_ID  ((uint8)0x81u)
/**
* @brief API service ID for Timed Serial Bus Mode.
* @details Parameters used when raising an error or exception
*
* @implements Spi_ServiceIds_Define
*/
#define SPI_SETTSBMODE_ID  ((uint8)0x82u)

#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
/**
* @brief   The number of allowed job priority levels (0..3).
* @details The Priority has to be sint8.
*
*/
#define SPI_JOB_PRIORITY_LEVELS_COUNT	 (4)
#endif /* ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2)) */

/*==================================================================================================
*											 ENUMS
==================================================================================================*/
/**
* @brief   This type defines a range of specific status for SPI Driver.
*
* @implements Spi_StatusType_enumeration
*/
typedef enum
{
	SPI_UNINIT = 0,			 /**< @brief Not initialized or not usable. */
	SPI_IDLE,				 /**< @brief Not currently transmitting any jobs. */
	SPI_BUSY				 /**< @brief Is performing a SPI Job(transmit). */
} Spi_StatusType;

/**
* @brief   This type defines a range of specific Jobs status for SPI Driver.
*
* @implements Spi_JobResultType_enumeration
*/
typedef enum
{
	SPI_JOB_OK = 0,		/**< @brief The last transmission of the Job has been finished successfully. */
	SPI_JOB_PENDING,	/**< @brief The SPI handler/Driver is performing a SPI Job. */
	SPI_JOB_FAILED,		/**< @brief The last transmission of the Job has failed. */
	SPI_JOB_QUEUED		/**< @brief An asynchronous transmit Job has been accepted, while actual
									 transmission for this Job has not started yet. */
} Spi_JobResultType;

/**
* @brief   This type defines a range of specific Sequences status for SPI Driver.
*
* @implements Spi_SeqResultType_enumeration
*/
typedef enum
{
	SPI_SEQ_OK = 0, /**< @brief The last transmission of the Sequence has been finished successfully. */
	SPI_SEQ_PENDING,		 /**< @brief The SPI handler/Driver is performing a SPI Sequence. */
	SPI_SEQ_FAILED,			 /**< @brief The last transmission of the Sequence has failed. */
	SPI_SEQ_CANCELLED	/**< @brief The last transmission of the Sequence has been cancelled by the user. */
} Spi_SeqResultType;

/**
* @brief   The enumeration containing the designated values for buffer types (internal or external).
*
*/
typedef enum
{
	IB = 0,
	EB
} Spi_BufferType;

/**
* @brief   Specifies the asynchronous mechanism mode for SPI buses handled asynchronously in Level 2
* @details #if (LEVEL2 == SPI_LEVEL_DELIVERED)
*			 Specifies the asynchronous mechanism mode for SPI buses handled
*			 asynchronously in LEVEL 2. SPI150: This type is available or not
*			according to the pre compile time parameter:
*			 SPI_LEVEL_DELIVERED. This is only relevant for LEVEL 2.
*
* @implements Spi_AsyncModeType_enumeration
*/
typedef enum
{
	/* The asynchronous mechanism is ensured by polling, so interrupts
	   related to SPI buses handled asynchronously are disabled. */
	SPI_POLLING_MODE = 0,
	/* The asynchronous mechanism is ensured by interrupt, so interrupts
	   related to SPI buses handled asynchronously are enabled. */
	SPI_INTERRUPT_MODE
} Spi_AsyncModeType;


/**
* @brief   Specifies the operation mode (Master or Slave).
*
* @implements Spi_ModeType_enumeration
*/
typedef enum
{
	SPI_MASTER = 0,		   /**< @brief SPI Hardware selected as MASTER. */
	SPI_SLAVE		   /**< @brief SPI Hardware selected as SLAVE. */
}Spi_ModeType;

typedef enum
{
	SPI_CSPOLARITY_HIGH = 0,	/**< @brief SPI CS idle level HIGH. */
	SPI_CSPOLARITY_LOW			/**< @brief SPI CS idle level LOW. */
}Spi_CsPolarityType;

/*==================================================================================================
*								 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*---------------------------------------------------------------------------
*				  SPI Driver AUTOSAR Related Type Definitions
-----------------------------------------------------------------------------*/

/**
* @brief   Type of application data buffer elements.
*/
 /**
* @implements Spi_DataBufferType_typedef
*/
typedef uint8 Spi_DataBufferType;

/**
* @brief   Type for defining the number of data elements of the type Spi_DataType.
* @details Type for defining the number of data elements of the type Spi_DataType
*		   to send or receive by Channel.
*
* @implements Spi_NumberOfDataType_typedef
*/
typedef uint16 Spi_NumberOfDataType;

/**
* @brief   Specifies the identification (ID) for a Channel.
*
* @implements Spi_ChannelType_typedef
*/
typedef uint8 Spi_ChannelType;

/**
* @brief   Specifies the identification (ID) for a Job.
*
* @implements Spi_JobType_typedef.
*/
typedef uint16 Spi_JobType;

/**
* @brief   Specifies the identification (ID) for a sequence of jobs.
*
* @implements Spi_SequenceType_typedef.
*/
typedef uint8 Spi_SequenceType;

/**
* @brief	 Specifies the ID for a SPI Hardware microcontroller peripheral unit.
* @details	This type is used for specifying the identification (ID) for a SPI
*			 Hardware microcontroller peripheral unit.
*
* @implements Spi_HWUnitType_typedef
*/
typedef uint8 Spi_HWUnitType;

/**
* @brief	 Contains the ID of an external device.
* @details	This contains the identification (ID) of the external device for which
*			 there's a collection of particular settings
*
*/
typedef uint8 Spi_ExternalDeviceType;

typedef void (*Spi_NotifyType)(void);

/**
* @brief   This structure contains all the needed data to configure one SPI Sequence.
*
* @implements Spi_SequenceConfigType_struct
*/
typedef struct
{
	/**< @brief Number of jobs in the sequence. */
	Spi_JobType NumJobs;
	/**< @brief Job index list. */
	Spi_JobType *pcJobIndexList;
	/**< @brief Job notification handler. */
	Spi_NotifyType pfEndNotification;
	/**< @brief Boolean indicating if the Sequence is interruptible or not. */
	uint8 u8Interruptible;
} Spi_SequenceConfigType;

/**
* @brief   Internal structure used to manage the sequence state.
*
* @implements Spi_SequenceStateType_struct
*/
typedef struct
{
	Spi_SeqResultType Result;				/**< @brief Seq Result. */
#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
	/**< @brief Pointer to the configuration. */
	Spi_SequenceConfigType *pcSequence;
	/**< @brief Position in JobIndexList to the job in transmission of an async sequence. */
	Spi_JobType *pcCurrentJobIndexPointer;
	/**< @brief Number of jobs in a pending async sequence, not yet transmitted. */
	Spi_JobType RemainingJobs;
#endif
} Spi_SequenceStateType;

/**
* @brief   Internal structure used to manage the job state.
*
*/
typedef struct
{
	Spi_JobResultType Result;				/**< @brief Job Result. */

#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
	/**< @brief Pointer to the state information of the async sequence. */
	Spi_SequenceStateType *pAsyncCrtSequenceState;
	/**< @brief Pointer to the next async job planned for transmission. */
	Spi_JobType AsyncNextJob;
#endif
} Spi_JobStateType;

/**
* @brief   This is the structure containing all the parameters needed to completely define a Job.
*
* @implements Spi_JobConfigType_struct
*/
typedef struct
{
	/**< @brief Number of channels in the job. */
	Spi_ChannelType NumChannels;
	/**< @brief Channel index list. */
	Spi_ChannelType *pcChannelIndexList;
	/**< @brief Job end notification. */
	Spi_NotifyType pfEndNotification;
	/**< @brief Job start notification. */
	Spi_NotifyType pfStartNotification;
	/**< @brief Priority. */
	sint8 s8Priority;
	/**< @brief Implementation specific field referencing the channel internal state. */
	Spi_JobStateType *pJobState;
	/**< @brief HWUnit. */
	Spi_HWUnitType HWUnit;
	/**< @brief HW Unit offset. */
	uint32 u32HWoffset;
	/**< @brief ExternalDevice. */
	Spi_ExternalDeviceType ExternalDevice;
	/**< @brief Implementation specific field: cached LLD device attributes. */
	Spi_Ipw_DeviceAttributesConfigType *ExternalDeviceAttrs;
} Spi_JobConfigType;

/**
* @brief   The structure contains the pointers to the Tx/Rx memory locations for the given buffer (IB or EB).
*
*/
typedef struct
{
	/**< @brief Transmit buffer pointer. */
	Spi_DataBufferType *pBufferTX;
	/**< @brief Receive buffer pointer. */
	Spi_DataBufferType *pBufferRX;
 } Spi_BufferDescriptorType;

/**
* @brief   Internal structure used to manage the channel state.
*
*/
typedef struct
{
	uint8 u8Flags;				 /**< @brief Default Transmit Enabled. */
	Spi_NumberOfDataType Length; /**< @brief Actual Transfer size for EB. */
} Spi_ChannelStateType;

/**
* @brief   The structure contains the channel configuration parameters.
*
* @implements Spi_ChannelConfigType_struct
*/
typedef struct
{
	/**< @brief Buffer Type IB/EB. */
	Spi_BufferType BufferType;
	/**< @brief Default Transmit Value. */
	uint32 u32DefaultTransmitValue;
	/**< @brief Data length. */
	Spi_NumberOfDataType Length;
	/**< @brief Buffer Descriptor. */
	Spi_BufferDescriptorType *pcBufferDescriptor;
	/**< @brief Implementation specific field referencing the channel internal state. */
	Spi_ChannelStateType *pChannelState;
} Spi_ChannelConfigType;

/*---------------------------------------------------------------------------
*			  SPI Driver Low Level Implementation Specific Type Definitions
-----------------------------------------------------------------------------*/

/**
* @brief   This structure holds the HWUnit configuration parameters.
*
* @implements Spi_HWUnitConfigType_struct
*/
typedef struct
{
	/**< @brief DWSPI HWunit physical offset on SOC. */
	uint8 u8Offset;
	/**< @brief Slave Mode or master mode */
	Spi_ModeType eSpiPhyUnitMode;
	/**< @brief Hardware DMA enabled */
	boolean bHwDmaEnable;
	/**< @brief IPC-SPI Func enabled */
	boolean bHwIpcEnable;
	/**< @brief SPI Loopback mode enabled */
	boolean bHwLoopBackEnable;
} Spi_HWUnitConfigType;

/*---------------------------------------------------------------------------
*			  SPI Driver Configuration Main Structure
-----------------------------------------------------------------------------*/
/**
* @brief   This is the top level structure containing all the
*		   needed parameters for the SPI Handler Driver.
*
* @implements Spi_ConfigType_struct
*/
typedef struct
{
	/**< @brief Number of external devices defined in the configuration. */
	uint16 u16MaxExternalDevice;
	/**< @brief Number of channels defined in the configuration. */
	Spi_ChannelType Spi_Max_Channel;
	/**< @brief Number of jobs defined in the configuration. */
	Spi_JobType Spi_Max_Job;
	/**< @brief Number of sequences defined in the configuration. */
	Spi_SequenceType Spi_Max_Sequence;
	/**< @brief Pointer to Array of channels defined in the configuration. */
	Spi_ChannelConfigType *pcChannelConfig;
	/**< @brief Pointer to Array of jobs defined in the configuration. */
	Spi_JobConfigType *pcJobConfig;
	/**< @brief Pointer to Array of sequences defined in the configuration. */
	Spi_SequenceConfigType *pcSequenceConfig;
	/**< @brief Channel & DWSPI HW unit attributes. */
	Spi_Ipw_AttributesConfigType *pcAttributesConfig;
	/**< @brief Pointer to Array of LLD DWSPI device instances. */
	Spi_HWUnitConfigType *pcHWUnitConfig;
	/**
	 * @brief SPI Driver DEM Error: SPI_E_HARDWARE_ERROR
	 *
	 */
#if (SPI_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
	Mcal_DemErrorType Spi_E_Hardware_ErrorCfg;
#endif
} Spi_ConfigType;

/*==================================================================================================
*								 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

#define SPI_START_SEC_VAR_INIT_UNSPECIFIED
/*
* @violates @ref Spi_h_REF_3 Precautions shall be taken in order to prevent
* the contents of a header file being included twice.
*/
 #include "Spi_MemMap.h"

extern const Spi_ConfigType *Spi_pcSpiConfigPtr;

#define SPI_STOP_SEC_VAR_INIT_UNSPECIFIED
/*
* @violates @ref Spi_h_REF_3 Precautions shall be taken in order to prevent
* the contents of a header file being included twice.
*/
 #include "Spi_MemMap.h"

/*
* @violates @ref Spi_h_REF_1 The compiler/linker shall be checked to ensure that 31 character
* significance and case sensitivity are supported for external identifiers.
*/
#define SPI_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*
* @violates @ref Spi_h_REF_3 Precautions shall be taken in order to prevent
* the contents of a header file being included twice.
*/
 #include "Spi_MemMap.h"

/**
* @brief Spi State
*/
/*
* @violates @ref Spi_h_REF_2 Precautions shall be taken in order to prevent
* the redeclaration of external objects.
*/
extern Spi_JobStateType Spi_aSpiJobState[SPI_MAX_JOB];
/*
* @violates @ref Spi_h_REF_2 Precautions shall be taken in order to prevent
* the redeclaration of external objects.
*/
extern Spi_ChannelStateType Spi_aSpiChannelState[SPI_MAX_CHANNEL];
/*
* @violates @ref Spi_h_REF_2 Precautions shall be taken in order to prevent
* the redeclaration of external objects.
*/
extern Spi_SequenceStateType Spi_aSpiSequenceState[SPI_MAX_SEQUENCE];

/*
* @violates @ref Spi_h_REF_1 The compiler/linker shall be checked to ensure that 31 character
* significance and case sensitivity are supported for external identifiers.
*/
#define SPI_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*
* @violates @ref Spi_h_REF_3 Precautions shall be taken in order to prevent
* the contents of a header file being included twice.
*/
 #include "Spi_MemMap.h"

#define SPI_START_SEC_CONFIG_DATA_UNSPECIFIED
/*
* @violates @ref Spi_h_REF_3 Precautions shall be taken in order to prevent
* the contents of a header file being included twice.
*/
 #include "Spi_MemMap.h"

 #if (SPI_PRECOMPILE_SUPPORT == STD_ON)
/*
* @violates @ref Spi_h_REF_4 It is required by the AUTOSAR standard that
* the objects are defined as external.
*/
extern const Spi_ConfigType SpiDriver;
#else
extern const Spi_ConfigType Spi_PBCfgVariantPredefined;
#endif

#define SPI_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/*
* @violates @ref Spi_h_REF_3 Precautions shall be taken in order to prevent
* the contents of a header file being included twice.
*/
 #include "Spi_MemMap.h"

/*==================================================================================================
*									 FUNCTION PROTOTYPES
==================================================================================================*/
#define SPI_START_SEC_CODE
/*
* @violates @ref Spi_h_REF_3 Precautions shall be taken in order to prevent
* the contents of a header file being included twice.
*/
 #include "Spi_MemMap.h"

/**
* @brief   End Job transmission notification handler declaration.
* @details The function (global) is implemented in Spi.c (Autosar Driver Layer).
*
* @param[in]	pJobConfig	 The just transmitted job pointer.
*/
#if ((LEVEL2 == SPI_LEVEL_DELIVERED) || (LEVEL1 == SPI_LEVEL_DELIVERED))
extern void Spi_JobTransferFinished(Spi_JobConfigType *pcJobConfig);
#endif

#if (SPI_VERSION_INFO_API == STD_ON)
void Spi_GetVersionInfo(Std_VersionInfoType *versioninfo);
#endif

void Spi_Init(const Spi_ConfigType *ConfigPtr);

Std_ReturnType Spi_DeInit(void);

#if ((USAGE0 == SPI_CHANNEL_BUFFERS_ALLOWED) || (USAGE2 == SPI_CHANNEL_BUFFERS_ALLOWED ))
Std_ReturnType Spi_WriteIB(Spi_ChannelType Channel,const Spi_DataBufferType *DataBufferPtr);

Std_ReturnType Spi_ReadIB(Spi_ChannelType Channel, Spi_DataBufferType *DataBufferPointer);
#endif

#if ((LEVEL2 == SPI_LEVEL_DELIVERED) || (LEVEL1 == SPI_LEVEL_DELIVERED))
Std_ReturnType Spi_AsyncTransmit(Spi_SequenceType Sequence);
#endif

#if ( ( USAGE1 == SPI_CHANNEL_BUFFERS_ALLOWED) || \
		( USAGE2 == SPI_CHANNEL_BUFFERS_ALLOWED)  )
Std_ReturnType Spi_SetupEB(Spi_ChannelType Channel,const Spi_DataBufferType *SrcDataBufferPtr,
		Spi_DataBufferType *DesDataBufferPtr, Spi_NumberOfDataType Length);
#endif

Spi_StatusType Spi_GetStatus(void);

Spi_JobResultType Spi_GetJobResult(Spi_JobType Job);

Spi_SeqResultType Spi_GetSequenceResult(Spi_SequenceType Sequence);

#if ((LEVEL2 == SPI_LEVEL_DELIVERED) || (LEVEL0 == SPI_LEVEL_DELIVERED))
Std_ReturnType Spi_SyncTransmit(Spi_SequenceType Sequence);
#endif

#if (SPI_HW_STATUS_API == STD_ON)
Spi_StatusType Spi_GetHWUnitStatus(Spi_HWUnitType HWUnit);
#endif

#if (SPI_CANCEL_API == STD_ON)
void Spi_Cancel(Spi_SequenceType Sequence);
#endif

#if (SPI_LEVEL_DELIVERED != LEVEL0)
Std_ReturnType Spi_SetAsyncMode(Spi_AsyncModeType AsyncMode);
#endif

#if (SPI_LEVEL_DELIVERED != LEVEL0)
Std_ReturnType Spi_SetHWUnitAsyncMode(Spi_HWUnitType HWUnit, Spi_AsyncModeType AsyncMode);
#endif /* SPI_LEVEL_DELIVERED == LEVEL2 */

#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
void Spi_MainFunction_Handling(void);
#endif

#define SPI_STOP_SEC_CODE
/*
* @violates @ref Spi_h_REF_3 Precautions shall be taken in order to prevent
* the contents of a header file being included twice.
*/
 #include "Spi_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* SPI_H */

/** @} */
