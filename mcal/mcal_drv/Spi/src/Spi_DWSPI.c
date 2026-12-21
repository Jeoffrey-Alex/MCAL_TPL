/**
*	@file	 Spi_DWSPI.c
*	@implements Spi_DWSPI.c_Artifact
*	@version 1.0.0
*
*	@brief	 AUTOSAR Spi - DWSPI low-level driver implementations.
*	@details DWSPI low-level driver implementations.
*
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

#ifdef __cplusplus
extern "C"
{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section [global]
* Violates MISRA 2004 Required Rule 20.2, Names of new objects shall be checked in order to
* not cause confusion with standard object names.
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters.
*
* @section Spi_DWSPI_c_REF_1
* Violates MISRA 2004 Advisory Rule 19.1,
* #include statements in a file should only be preceded by other preprocessor directives or comments.
* AUTOSAR imposes the specification of the sections in which certain parts of the driver must be placed.
*
* @section Spi_DWSPI_c_REF_2
* Violates MISRA 2004 Required Rule 19.15,
* Precautions shall be taken in order to prevent the contents of a header file being included twice.
* This comes from the order of includes in the .c file and from include dependencies. As a safe
* approach, any file must include all its dependencies. Header files are already protected against
* double inclusions. The inclusion of Spi_MemMap.h is as per Autosar requirement MEMMAP003.
*
* @section Spi_DWSPI_c_REF_3
* Violates MISRA 2004 Required Rule 11.1, Conversions shall not be performed between a pointer to a
* function and any type other than an integral type.
*
* @section Spi_DWSPI_c_REF_4
* Violates MISRA 2004 Advisory Rule 11.4,
* A cast should not be performed between a pointer to object type and a different pointer to object type.
* Casts between (uint8*) and (uint32*) are used for optimizing the memory accesses.
*
* @section Spi_DWSPI_c_REF_5
* Violates MISRA 2004 Required Rule 8.10,
* All declarations and definitions of objects or functions at file scope shall have
* internal linkage unless external linkage is required.
* Structure shall be public as it is used by Reg_eSys_DWSPI.h which may be sed outside DWSPI module.
*
* @section Spi_DWSPI_c_REF_6
* Violates MISRA 2004 Required Rule 17.4,
* Array indexing shall be the only allowed form of pointer arithmetic.
* Gain in generated code speed
*
* @section Spi_DWSPI_c_REF_8
* Violates MISRA 2004 Required Rule 1.4,
* The compiler/linker shall be checked to ensure that 31 character significance and case sensitivity are
* supported for external identifiers.
* This violation is due to the requirement that requests to have a file version check.
*
* @section Spi_DWSPI_c_REF_11
* Violates MISRA 2004 Required Rule 8.7,
* Objects shall be defined at block scope if they are only accessed from within a single function.
* The variables are defined globally for performance reasons.
*
* @section Spi_DWSPI_c_REF_12
* Violates MISRA 2004 Advisory Rule 11.3,
* A cast should not be performed between a pointer type and an integral type.
*
*/

/*==================================================================================================
*										 INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Mcal.h"
#include "Spi.h"
#include "Spi_DWSPI.h"
#if (SPI_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
/*
* @violates @ref Spi_DWSPI_c_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
#include "Dem.h"
#endif

#include "Reg_eSys_DWSPI.h"
#include "Reg_eSys_Gpio.h"
#include "Reg_eSys_Common.h"
#if (SPI_DMA_USED == STD_ON)
#include "Dma.h"
#endif

#include "SchM_Spi.h"
#include "McalLib.h"
/*==================================================================================================
*										SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define SPI_MODULE_ID_DWSPI_C                       83
#define SPI_VENDOR_ID_DWSPI_C                       212
#define SPI_AR_RELEASE_MAJOR_VERSION_DWSPI_C        4
#define SPI_AR_RELEASE_MINOR_VERSION_DWSPI_C        4
#define SPI_AR_RELEASE_REVISION_VERSION_DWSPI_C     0
#define SPI_SW_MAJOR_VERSION_DWSPI_C                1
#define SPI_SW_MINOR_VERSION_DWSPI_C                0
#define SPI_SW_PATCH_VERSION_DWSPI_C                7

/*==================================================================================================
*									  FILE VERSION CHECKS
==================================================================================================*/
/* Check if this header file and Mcal.h are of the same vendor */
#if (SPI_VENDOR_ID_DWSPI_C != MCAL_VENDOR_ID)
    #error "Spi_DWSPI.c and Mcal.h have different vendor ids"
#endif

#if (( SPI_AR_RELEASE_MAJOR_VERSION_DWSPI_C    != MCAL_AR_RELEASE_MAJOR_VERSION) || \
     ( SPI_AR_RELEASE_MINOR_VERSION_DWSPI_C    != MCAL_AR_RELEASE_MINOR_VERSION) || \
     ( SPI_AR_RELEASE_REVISION_VERSION_DWSPI_C != MCAL_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Spi_DWSPI.c and Mcal.h are different"
#endif

/* Check if this header file and Spi.h are of the same vendor */
#if (SPI_VENDOR_ID_DWSPI_C != SPI_VENDOR_ID)
    #error "Spi_DWSPI.C and Spi.h have different vendor ids"
#endif
#if (SPI_MODULE_ID_DWSPI_C != SPI_MODULE_ID)
    #error "Spi_DWSPI.c and Spi.h have different module ids"
#endif
#if (( SPI_AR_RELEASE_MAJOR_VERSION_DWSPI_C    != SPI_AR_RELEASE_MAJOR_VERSION) || \
     ( SPI_AR_RELEASE_MINOR_VERSION_DWSPI_C    != SPI_AR_RELEASE_MINOR_VERSION) || \
     ( SPI_AR_RELEASE_REVISION_VERSION_DWSPI_C != SPI_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Spi_DWSPI.c and Spi.h are different"
#endif
#if (( SPI_SW_MAJOR_VERSION_DWSPI_C != SPI_SW_MAJOR_VERSION) || \
     ( SPI_SW_MINOR_VERSION_DWSPI_C != SPI_SW_MINOR_VERSION) || \
     ( SPI_SW_PATCH_VERSION_DWSPI_C != SPI_SW_PATCH_VERSION))
#error "Software Version Numbers of Spi_DWSPI.c and Spi.h are different"
#endif

/* Check if this header file and Spi_DWSPI.h are of the same vendor */
#if (SPI_VENDOR_ID_DWSPI_C != SPI_VENDOR_ID_DWSPI)
    #error "Spi_DWSPI.c and Spi_DWSPI.h have different vendor ids"
#endif
#if (SPI_MODULE_ID_DWSPI_C != SPI_MODULE_ID_DWSPI)
    #error "Spi_DWSPI.c and Spi_DWSPI.h have different module ids"
#endif
#if (( SPI_AR_RELEASE_MAJOR_VERSION_DWSPI_C    != SPI_AR_RELEASE_MAJOR_VERSION_DWSPI) || \
     ( SPI_AR_RELEASE_MINOR_VERSION_DWSPI_C    != SPI_AR_RELEASE_MINOR_VERSION_DWSPI) || \
     ( SPI_AR_RELEASE_REVISION_VERSION_DWSPI_C != SPI_AR_RELEASE_REVISION_VERSION_DWSPI))
#error "AutoSar Version Numbers of Spi_DWSPI.c and Spi_DWSPI.h are different"
#endif
#if (( SPI_SW_MAJOR_VERSION_DWSPI_C != SPI_SW_MAJOR_VERSION_DWSPI) || \
     ( SPI_SW_MINOR_VERSION_DWSPI_C != SPI_SW_MINOR_VERSION_DWSPI) || \
     ( SPI_SW_PATCH_VERSION_DWSPI_C != SPI_SW_PATCH_VERSION_DWSPI))
#error "Software Version Numbers of Spi_DWSPI.c and Spi_DWSPI.h are different"
#endif

/* Check if this header file and Reg_eSys_DWSPI.h are of the same vendor */
#if (SPI_VENDOR_ID_DWSPI_C != REG_ESYS_DWSPI_VENDOR_ID)
    #error "Spi_DWSPI.c and Reg_eSys_DWSPI.h have different vendor ids"
#endif
#if (SPI_MODULE_ID_DWSPI_C != REG_ESYS_DWSPI_MODULE_ID)
    #error "Spi_DWSPI.c and Reg_eSys_DWSPI.h have different module ids"
#endif
#if (( SPI_AR_RELEASE_MAJOR_VERSION_DWSPI_C    != REG_ESYS_DWSPI_AR_RELEASE_MAJOR_VERSION) || \
     ( SPI_AR_RELEASE_MINOR_VERSION_DWSPI_C    != REG_ESYS_DWSPI_AR_RELEASE_MINOR_VERSION) || \
     ( SPI_AR_RELEASE_REVISION_VERSION_DWSPI_C != REG_ESYS_DWSPI_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Spi_DWSPI.c and Reg_eSys_DWSPI.h are different"
#endif
#if (( SPI_SW_MAJOR_VERSION_DWSPI_C != REG_ESYS_DWSPI_SW_MAJOR_VERSION) || \
     ( SPI_SW_MINOR_VERSION_DWSPI_C != REG_ESYS_DWSPI_SW_MINOR_VERSION) || \
     ( SPI_SW_PATCH_VERSION_DWSPI_C != REG_ESYS_DWSPI_SW_PATCH_VERSION))
#error "Software Version Numbers of Spi_DWSPI.c and Reg_eSys_DWSPI.h are different"
#endif

/* Check if this header file and Reg_eSys_Common.h are of the same vendor */
#if (SPI_VENDOR_ID_DWSPI_C != REG_ESYS_COMMON_VENDOR_ID)
    #error "Spi_DWSPI.c and Reg_eSys_Common.h have different vendor ids"
#endif

#if (( SPI_AR_RELEASE_MAJOR_VERSION_DWSPI_C    != REG_ESYS_COMMON_AR_RELEASE_MAJOR_VERSION) || \
     ( SPI_AR_RELEASE_MINOR_VERSION_DWSPI_C    != REG_ESYS_COMMON_AR_RELEASE_MINOR_VERSION) || \
     ( SPI_AR_RELEASE_REVISION_VERSION_DWSPI_C != REG_ESYS_COMMON_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Spi_DWSPI.c and Reg_eSys_Common.h are different"
#endif

#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
#if (SPI_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)

#if (( SPI_AR_RELEASE_MAJOR_VERSION_DWSPI_C    != DEM_AR_RELEASE_MAJOR_VERSION) || \
     ( SPI_AR_RELEASE_MINOR_VERSION_DWSPI_C    != DEM_AR_RELEASE_MINOR_VERSION) || \
     ( SPI_AR_RELEASE_REVISION_VERSION_DWSPI_C != DEM_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Spi_DWSPI.c and Dem.h are different"
#endif
#endif
#endif

/*==================================================================================================
*						   LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*										LOCAL MACROS
==================================================================================================*/
// #define DWSPI_HAPS_CLK					(10000000)
#define DWSPI_MST_IPC_SEL_REG			0xb0
#define DWSPI_SLV_IPC_SEL_REG			0xa4
#define DWSPI_SLV_IPC_SEL_REG_SET		0xa8
#define DWSPI_SLV_IPC_SEL_REG_CLR		0xac
// #define SPI_DRV_DEBUG
/*==================================================================================================
*										LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*										LOCAL VARIABLES
==================================================================================================*/
 /*
* @violates @ref Spi_DWSPI_c_REF_8 The compiler/linker shall be checked to ensure that 31 character
* significance and case sensitivity are supported for external identifiers.
*/
#define SPI_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
/*
* @violates @ref Spi_DWSPI_c_REF_1 #include statements in a file should only be preceded
*		 by other preprocessor directives or comments.
* @violates @ref Spi_DWSPI_c_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
 #include "Spi_MemMap.h"
 /**
* @brief DMA TCD descriptors for scatter / gather DMA transmissions
* @note  This buffers must be alligned at 32bytes.
* @note  lint tool detection failed due to macro usage.
*		 Conform with MISRA 2004 Required Rules 8.10 (local variable must be
*		 defined as static)
*/
#if ((SPI_DMA_USED == STD_ON) && \
    ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2)))

volatile static uint32 Spi_u32DmaStatus;

#endif	/* SPI_DMA_USED == STD_ON */

/*
* @violates @ref Spi_DWSPI_c_REF_8 The compiler/linker shall be checked to ensure that 31 character
* significance and case sensitivity are supported for external identifiers.
*/
#define SPI_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
/*
* @violates @ref Spi_DWSPI_c_REF_1 #include statements in a file should only be preceded
*		 by other preprocessor directives or comments.
* @violates @ref Spi_DWSPI_c_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
 #include "Spi_MemMap.h"

#define   SPI_START_SEC_VAR_INIT_UNSPECIFIED
 #include "Spi_MemMap.h"
static boolean Spi_bInitFlag = (boolean)FALSE;
#define   SPI_STOP_SEC_VAR_INIT_UNSPECIFIED
 #include "Spi_MemMap.h"
/*==================================================================================================
*									   GLOBAL CONSTANTS
==================================================================================================*/
#define SPI_START_SEC_CONST_32
/*
* @violates @ref Spi_DWSPI_c_REF_1 #include statements in a file should only be preceded
*		 by other preprocessor directives or comments.
* @violates @ref Spi_DWSPI_c_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
 #include "Spi_MemMap.h"

/**
* @brief DWSPI base address array.
*/
/*
* @violates @ref Spi_DWSPI_c_REF_5 All declarations and definitions of objects or functions at
* file scope shall have internal linkage unless external linkage is required.
*/
const uint32 Spi_DWspi_au32BaseAddrs[6] =
{
    #ifdef	AXERA_SPI_M_1_BASEADDR
        AXERA_SPI_M_1_BASEADDR,
    #else
        ((uint32)0x610000UL),
    #endif
    #ifdef	AXERA_SPI_M_2_BASEADDR
        AXERA_SPI_M_2_BASEADDR,
    #else
        ((uint32)0x611000UL),
    #endif
    #ifdef	AXERA_SPI_M_3_BASEADDR
        AXERA_SPI_M_3_BASEADDR,
    #else
        ((uint32)0x612000UL),
    #endif
    #ifdef	AXERA_SPI_M_4_BASEADDR
        AXERA_SPI_M_4_BASEADDR,
    #else
        ((uint32)0x703000UL),
    #endif
    #ifdef	AXERA_SPI_M_6_BASEADDR
        AXERA_SPI_M_6_BASEADDR,
    #else
        ((uint32)0x704000UL),
    #endif
        /* spi-slv */
    #ifdef	AXERA_SPI_SLV_0_BASEADDR
        AXERA_SPI_SLV_0_BASEADDR,
    #else
        ((uint32)0x520000UL),
    #endif
};

#define SPI_STOP_SEC_CONST_32
/*
* @violates @ref Spi_DWSPI_c_REF_1 #include statements in a file should only be preceded
*		 by other preprocessor directives or comments.
* @violates @ref Spi_DWSPI_c_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
 #include "Spi_MemMap.h"

/*==================================================================================================
                                    GLOBAL VARIABLES
==================================================================================================*/

#if ((SPI_DMA_USED == STD_ON) && \
    ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2)))
/*
* @violates @ref Spi_DWSPI_c_REF_8 The compiler/linker shall be checked to
* ensure that 31 character signifiance and case sensitivity are supported for
* external identifiers.
*/
    #define SPI_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
#else
    #define SPI_START_SEC_VAR_NO_INIT_UNSPECIFIED
#endif /* ((SPI_DMA_USED == STD_ON) && ((SPI_LEVEL_DELIVERED == LEVEL1) ||
        (SPI_LEVEL_DELIVERED == LEVEL2))) */

/*
* @violates @ref Spi_DWSPI_c_REF_1 #include statements in a file should only be preceded
*		 by other preprocessor directives or comments.
* @violates @ref Spi_DWSPI_c_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
 #include "Spi_MemMap.h"

/**
* @brief Keep the HWUnit internal fields.
*
*/
/*
* @violates @ref Spi_DWSPI_c_REF_5 All declarations and definitions of objects or functions at
* file scope shall have internal linkage unless external linkage is required.
*/
Spi_DWspi_DeviceStateType Spi_DWspi_aDeviceState[SPI_MAX_HWUNIT];

#if ((SPI_DMA_USED == STD_ON) && \
    ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2)))
/*
* @violates @ref Spi_DWSPI_c_REF_8 The compiler/linker shall be checked to
* ensure that 31 character signifiance and case sensitivity are supported for
* external identifiers.
*/
    #define SPI_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
#else
    #define SPI_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#endif /* ((SPI_DMA_USED == STD_ON) && ((SPI_LEVEL_DELIVERED == LEVEL1) ||
        (SPI_LEVEL_DELIVERED == LEVEL2))) */

/*
* @violates @ref Spi_DWSPI_c_REF_1 #include statements in a file should only be preceded
*		 by other preprocessor directives or comments.
* @violates @ref Spi_DWSPI_c_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
 #include "Spi_MemMap.h"

/*==================================================================================================
*								   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#define SPI_START_SEC_CODE
/*
* @violates @ref Spi_DWSPI_c_REF_1 #include statements in a file should only be preceded
*		 by other preprocessor directives or comments.
* @violates @ref Spi_DWSPI_c_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
 #include "Spi_MemMap.h"
#define MULTI_CHANNEL_TRANSFER_SIMPLIFY (STD_OFF)
static void dw_spi_set_cs(Spi_DWspi_DeviceStateType *pDWspiDev, boolean enable);
static int dw_spi_transfer_one(Spi_DWspi_DeviceStateType *pDWspiDev);
#if (MULTI_CHANNEL_TRANSFER_SIMPLIFY == STD_ON)
static void dw_spi_transfer_one_Channel_no_DMA(Spi_DWspi_DeviceStateType *pDWspiDev);
#endif

/*==================================================================================================
*									   LOCAL FUNCTIONS
==================================================================================================*/

/*================================================================================================*/
/**
* @brief   This function initializes channel related informations in DWSPI HW Unit structure.
* @details The function must be called before starting the async transfer of a
*		   channel.
*
* @param[in]	 pDWspiDev	   Specifies device involved in transmission
* @param[in]	 Channel	 ID of the channel to be transmitted.
*/
/*================================================================================================*/
#ifdef SPI_LEVEL_DELIVERED
LOCAL_INLINE void Spi_DWspi_ChannelTransferFifoInit(Spi_DWspi_DeviceStateType *pDWspiDev, Spi_ChannelType Channel)
{
    //Spi_Ipw_ChannelAttributesConfigType *pcDWspiChannelAttributesConfig;
    Spi_ChannelConfigType *pcChannelConfig;
    Spi_ChannelStateType *pChannelState;

    /*
    * @violates @ref Spi_DWSPI_c_REF_6 Array indexing shall be the only allowed form of pointer arithmetic.
    */
    pcChannelConfig = &Spi_pcSpiConfigPtr->pcChannelConfig[Channel];
    pChannelState = pcChannelConfig->pChannelState;
    pDWspiDev->RemainingData = pChannelState->Length;
    pDWspiDev->ReceivedData = pChannelState->Length;

    /* identify the TX/RX buffers */
    if (0u != (pChannelState->u8Flags & ((uint8)SPI_CHANNEL_FLAG_TX_DEFAULT_U8)))
    {
        pDWspiDev->pCurrentTxBuffer = NULL_PTR;
    }
    else
    {
        pDWspiDev->pCurrentTxBuffer = pcChannelConfig->pcBufferDescriptor->pBufferTX;
    }

    /* Rx buffer will be NULL if discarding read values */
    pDWspiDev->pCurrentRxBuffer = pcChannelConfig->pcBufferDescriptor->pBufferRX;
}
#endif

/*================================================================================================*/
/**
* @brief   This function sets the Job's attributes and send all the data through the SPI bus.
* @details This function is in charge to setup the Job attribute,
*		   and to send all data though the SPI Bus.
*
* @param[in]	 pcJobConfig	Specifies the Job for which we will set the
*							 register values
*
* @pre	Pre-compile parameter SPI_LEVEL_DELIVERED shall be LEVEL0 or LEVEL2
*
*/
/*================================================================================================*/
#if ((SPI_LEVEL_DELIVERED == LEVEL0) || (SPI_LEVEL_DELIVERED == LEVEL2))
LOCAL_INLINE void Spi_DWspi_SyncJobTransfer(Spi_JobConfigType *pcJobConfig)
{
    Spi_DWspi_DeviceStateType *pDWspiDev = &Spi_DWspi_aDeviceState[pcJobConfig->HWUnit];
    Spi_ChannelType *pcChannelList = pcJobConfig->pcChannelIndexList;
    uint32 job_cs_gpio_index = 0U;
    /* start job notification to assert the non-cs pin,
     when non-cs pin is used as chipselect*/
    if (NULL_PTR != pcJobConfig->pfStartNotification)
    {
        pcJobConfig->pfStartNotification();
    }

    /* memorize the current job */
    pDWspiDev->pcCurrentJob = pcJobConfig;
    pDWspiDev->bIsEndOfJob = (boolean)FALSE;
    pDWspiDev->pcCurrentJob->pJobState->Result = SPI_JOB_PENDING;
    job_cs_gpio_index = pcJobConfig->ExternalDeviceAttrs->u32CsGpioGroup * 32U + pcJobConfig->ExternalDeviceAttrs->u32CsOffset;//PRQA S 1840
    pDWspiDev->u32CsGpio = job_cs_gpio_index;
    /* initialize starting channel index */
    pDWspiDev->RemainingChannels = pcJobConfig->NumChannels;
    while (0U != pDWspiDev->RemainingChannels) {
        pDWspiDev->pcCurrentChannelIndexPointer = pcChannelList;

        /* initialize the transfer parameters for the first channel */
        Spi_DWspi_ChannelTransferFifoInit(pDWspiDev, *pcChannelList);
        (void)dw_spi_transfer_one(pDWspiDev);
        /* reached the end of channel => move to the next channel */
        pcChannelList++;
        pDWspiDev->RemainingChannels--;
    }
    pDWspiDev->pcCurrentJob->pJobState->Result = SPI_JOB_OK;
    pDWspiDev->bIsEndOfJob = (boolean)TRUE;
    /* Job END, Set CS to high */
    if(SPI_MASTER == pDWspiDev->pcHWUnitConfig->eSpiPhyUnitMode) {
        dw_spi_set_cs(pDWspiDev, FALSE);
    }
}
#endif


/*================================================================================================
*									   LOCAL FUNCTIONS
*									   AXERA DW-SPI FUNCTIONS
================================================================================================*/
static void dw_spi_set_clkrst(boolean bEnable)
{
    uint32 u32RegVal = 0u;
    if ((boolean)TRUE == bEnable) {
#ifdef SPI_0_ENABLED
    #if (SPI_0_ENABLED == STD_ON)
        /* RST release */
        u32RegVal = SW_RST_1_SAFE_SPI_M1_SW_PRST_MASK_U32 | SW_RST_1_SAFE_SPI_M1_SW_RST_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_SW_RST_1_CLR_ADDR32(), u32RegVal);
        /* CLK enable */
        u32RegVal = CLK_G_EB_1_PCLK_SAFE_SPI_M1_EB_MASK_U32 | CLK_G_EB_1_CLK_SAFE_SPI_M1_EB_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_CLK_G_EB_1_SET_ADDR32(), u32RegVal);
    #endif
#endif

#ifdef SPI_1_ENABLED
    #if (SPI_1_ENABLED == STD_ON)
        /* RST release */
        u32RegVal = SW_RST_1_SAFE_SPI_M2_SW_PRST_MASK_U32 | SW_RST_1_SAFE_SPI_M2_SW_RST_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_SW_RST_1_CLR_ADDR32(), u32RegVal);
        /* CLK enable */
        u32RegVal = CLK_G_EB_1_PCLK_SAFE_SPI_M2_EB_MASK_U32 | CLK_G_EB_1_CLK_SAFE_SPI_M2_EB_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_CLK_G_EB_1_SET_ADDR32(), u32RegVal);
    #endif
#endif

#ifdef SPI_2_ENABLED
    #if (SPI_2_ENABLED == STD_ON)
        /* RST release */
        u32RegVal = SW_RST_1_SAFE_SPI_M3_SW_PRST_MASK_U32 | SW_RST_1_SAFE_SPI_M3_SW_RST_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_SW_RST_1_CLR_ADDR32(), u32RegVal);
        /* CLK enable */
        u32RegVal = CLK_G_EB_1_PCLK_SAFE_SPI_M3_EB_MASK_U32 | CLK_G_EB_1_CLK_SAFE_SPI_M3_EB_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_CLK_G_EB_1_SET_ADDR32(), u32RegVal);
    #endif
#endif

#ifdef SPI_3_ENABLED
    #if (SPI_3_ENABLED == STD_ON)
        /* RST release */
        u32RegVal = SW_RST_1_SAFE_SPI_M4_SW_PRST_MASK_U32 | SW_RST_1_SAFE_SPI_M4_SW_RST_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_SW_RST_1_CLR_ADDR32(), u32RegVal);
        /* CLK enable */
        u32RegVal = CLK_G_EB_1_PCLK_SAFE_SPI_M4_EB_MASK_U32 | CLK_G_EB_1_CLK_SAFE_SPI_M4_EB_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_CLK_G_EB_1_SET_ADDR32(), u32RegVal);
    #endif
#endif

#ifdef SPI_4_ENABLED
    #if (SPI_4_ENABLED == STD_ON)
        /* RST release */
        u32RegVal = SW_RST_1_SAFE_SPI_M6_SW_PRST_MASK_U32 | SW_RST_1_SAFE_SPI_M6_SW_RST_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_SW_RST_1_CLR_ADDR32(), u32RegVal);
        /* CLK enable */
        u32RegVal = CLK_G_EB_1_PCLK_SAFE_SPI_M6_EB_MASK_U32 | CLK_G_EB_1_CLK_SAFE_SPI_M6_EB_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_CLK_G_EB_1_SET_ADDR32(), u32RegVal);
    #endif
#endif

#ifdef SPI_5_ENABLED
    #if (SPI_5_ENABLED == STD_ON)
        /* RST release */
        u32RegVal = SW_RST_0_SAFE_SPI_S_SW_PRST_MASK_U32 | SW_RST_0_SAFE_SPI_S_SW_RST_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_SW_RST_0_CLR_ADDR32(), u32RegVal);
        /* CLK enable */
        u32RegVal = CLK_G_EB_0_PCLK_SAFE_SPI_S_EB_MASK_U32 | CLK_G_EB_0_CLK_SAFE_SPI_S_EB_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_CLK_G_EB_0_SET_ADDR32(), u32RegVal);
    #endif
#endif
    } else {
#ifdef SPI_0_ENABLED
    #if (SPI_0_ENABLED == STD_ON)
        /* CLK disable */
        u32RegVal = CLK_G_EB_1_PCLK_SAFE_SPI_M1_EB_MASK_U32 | CLK_G_EB_1_CLK_SAFE_SPI_M1_EB_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_CLK_G_EB_1_CLR_ADDR32(), u32RegVal);
        /* RST set */
        u32RegVal = SW_RST_1_SAFE_SPI_M1_SW_PRST_MASK_U32 | SW_RST_1_SAFE_SPI_M1_SW_RST_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_SW_RST_1_SET_ADDR32(), u32RegVal);
    #endif
#endif

#ifdef SPI_1_ENABLED
    #if (SPI_1_ENABLED == STD_ON)
        /* CLK disable */
        u32RegVal = CLK_G_EB_1_PCLK_SAFE_SPI_M2_EB_MASK_U32 | CLK_G_EB_1_CLK_SAFE_SPI_M2_EB_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_CLK_G_EB_1_CLR_ADDR32(), u32RegVal);
        /* RST set */
        u32RegVal = SW_RST_1_SAFE_SPI_M2_SW_PRST_MASK_U32 | SW_RST_1_SAFE_SPI_M2_SW_RST_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_SW_RST_1_SET_ADDR32(), u32RegVal);
    #endif
#endif

#ifdef SPI_2_ENABLED
    #if (SPI_2_ENABLED == STD_ON)
        /* CLK disable */
        u32RegVal = CLK_G_EB_1_PCLK_SAFE_SPI_M3_EB_MASK_U32 | CLK_G_EB_1_CLK_SAFE_SPI_M3_EB_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_CLK_G_EB_1_CLR_ADDR32(), u32RegVal);
        /* RST set */
        u32RegVal = SW_RST_1_SAFE_SPI_M3_SW_PRST_MASK_U32 | SW_RST_1_SAFE_SPI_M3_SW_RST_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_SW_RST_1_SET_ADDR32(), u32RegVal);
    #endif
#endif

#ifdef SPI_3_ENABLED
    #if (SPI_3_ENABLED == STD_ON)
        /* CLK disable */
        u32RegVal = CLK_G_EB_1_PCLK_SAFE_SPI_M4_EB_MASK_U32 | CLK_G_EB_1_CLK_SAFE_SPI_M4_EB_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_CLK_G_EB_1_CLR_ADDR32(), u32RegVal);
        /* RST set */
        u32RegVal = SW_RST_1_SAFE_SPI_M4_SW_PRST_MASK_U32 | SW_RST_1_SAFE_SPI_M4_SW_RST_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_SW_RST_1_SET_ADDR32(), u32RegVal);
    #endif
#endif

#ifdef SPI_4_ENABLED
    #if (SPI_4_ENABLED == STD_ON)
        /* CLK disable */
        u32RegVal = CLK_G_EB_1_PCLK_SAFE_SPI_M6_EB_MASK_U32 | CLK_G_EB_1_CLK_SAFE_SPI_M6_EB_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_CLK_G_EB_1_CLR_ADDR32(), u32RegVal);
        /* RST set */
        u32RegVal = SW_RST_1_SAFE_SPI_M6_SW_PRST_MASK_U32 | SW_RST_1_SAFE_SPI_M6_SW_RST_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_SW_RST_1_SET_ADDR32(), u32RegVal);
    #endif
#endif

#ifdef SPI_5_ENABLED
    #if (SPI_5_ENABLED == STD_ON)
        /* CLK disable */
        u32RegVal = CLK_G_EB_0_PCLK_SAFE_SPI_S_EB_MASK_U32 | CLK_G_EB_0_CLK_SAFE_SPI_S_EB_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_CLK_G_EB_0_CLR_ADDR32(), u32RegVal);
        /* RST set */
        u32RegVal = SW_RST_0_SAFE_SPI_S_SW_PRST_MASK_U32 | SW_RST_0_SAFE_SPI_S_SW_RST_MASK_U32;
        REG_WRITE32(WRAP_CK_RST_SW_RST_0_SET_ADDR32(), u32RegVal);
    #endif
#endif

    }
}

static void dw_spi_set_csgpio(uint32 u32GpioIdx, boolean bHighLevel)
{
    uint32 u32RegVal;
    uint32 u32PortGroup;
    uint32 u32Index;

    u32PortGroup = u32GpioIdx / 32U;
    u32Index = u32GpioIdx % 32U;
    SchM_Enter_Spi_SPI_EXCLUSIVE_AREA_09();
    u32RegVal = REG_READ32(GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Index));//PRQA S 1840,3432

    u32RegVal |= GPIO_PORTAn_FUNC_DDR_BIT_MASK;
    if ((boolean)TRUE == bHighLevel) {
        u32RegVal |= GPIO_PORTAn_FUNC_DR_BIT_MASK;
    } else {
        u32RegVal &= (~GPIO_PORTAn_FUNC_DR_BIT_MASK);
    }
    REG_WRITE32((GPIO_GROUPn_BASE_ADDR(u32PortGroup) + GPIO_PORTAn_FUNC_OFFSET_U32(u32Index)), u32RegVal);//PRQA S 1840,3432
    SchM_Exit_Spi_SPI_EXCLUSIVE_AREA_09();
}

static void dw_spi_set_cs(Spi_DWspi_DeviceStateType *pDWspiDev, boolean enable)
{
    /*
     * DW SPI controller demands any native CS being set in order to
     * proceed with data transfer. So in order to activate the SPI
     * communications we must set a corresponding bit in the Slave
     * Enable register no matter whether the SPI core is configured to
     * support active-high or active-low CS level.
     */
    if ((boolean)TRUE == enable) {
        /* cs gpio output low */
        dw_spi_set_csgpio(pDWspiDev->u32CsGpio, (boolean)FALSE);
        //dw_writel(pDWspiDev, DW_SPI_SER, BIT(spi->chip_select));
        dw_writel(pDWspiDev, DW_SPI_SER, BIT(0));
    } else {
        /* cs gpio output high */
        dw_spi_set_csgpio(pDWspiDev->u32CsGpio, (boolean)TRUE);
        dw_writel(pDWspiDev, DW_SPI_SER, 0);
    }
}

/* Return the max entries we can fill into tx fifo */
static inline uint32 dw_spi_tx_max(Spi_DWspi_DeviceStateType *pDWspiDev)
{
    uint32 tx_room, rxtx_gap;

    tx_room = pDWspiDev->fifo_len - dw_readl(pDWspiDev, DW_SPI_TXFLR);

    /*
     * Another concern is about the tx/rx mismatch, we
     * though to use (dws->fifo_len - rxflr - txflr) as
     * one maximum value for tx, but it doesn't cover the
     * data which is out of tx/rx fifo and inside the
     * shift registers. So a control from sw point of
     * view is taken.
     */
    rxtx_gap = (uint32)pDWspiDev->fifo_len - ((uint32)pDWspiDev->ReceivedData - (uint32)pDWspiDev->RemainingData);

    if (tx_room < pDWspiDev->RemainingData) {
        if (tx_room < rxtx_gap) {
            return tx_room;
        } else {
            return rxtx_gap;
        }
    } else {
        if (rxtx_gap < pDWspiDev->RemainingData) {
            return rxtx_gap;
        } else {
            return pDWspiDev->RemainingData;
        }
    }
    //return min3((uint32)dws->tx_len, tx_room, rxtx_gap);
}

/* Return the max entries we should read out of rx fifo */
static uint32 dw_spi_rx_max(Spi_DWspi_DeviceStateType *pDWspiDev)
{
    uint32 val;
    val = dw_readl(pDWspiDev, DW_SPI_RXFLR);
    if (pDWspiDev->ReceivedData > val) {
        return val;
    } else {
        return pDWspiDev->ReceivedData;
    }
}

static void dw_writer(Spi_DWspi_DeviceStateType *pDWspiDev)
{
    uint32 max = dw_spi_tx_max(pDWspiDev);
    uint32 txw = 0;

    while (max > 0U) {
        max--;
        if (pDWspiDev->pCurrentTxBuffer != NULL_PTR) {
            if (pDWspiDev->n_bytes == 1U)
            {
                txw = *(uint8 *)(pDWspiDev->pCurrentTxBuffer);
            }
            else if (pDWspiDev->n_bytes == 2U)
            {
                txw = *(uint16 *)(pDWspiDev->pCurrentTxBuffer);
            }
            else
            {
                txw = *(uint32 *)(pDWspiDev->pCurrentTxBuffer);
            }
            pDWspiDev->pCurrentTxBuffer += pDWspiDev->n_bytes;
        }
        //dw_write_io_reg(pDWspiDev, DW_SPI_DR, txw);
        dw_writel(pDWspiDev, DW_SPI_DR, txw);
        --pDWspiDev->RemainingData;
    }
}

static void dw_reader(Spi_DWspi_DeviceStateType *pDWspiDev)
{
    uint32 max = dw_spi_rx_max(pDWspiDev);
    uint32 rxw;
    while (max > 0U) {
        max--;
        //rxw = dw_read_io_reg(pDWspiDev, DW_SPI_DR);
        rxw = dw_readl(pDWspiDev, DW_SPI_DR);
        if (pDWspiDev->pCurrentRxBuffer != NULL_PTR) {
            if (pDWspiDev->n_bytes == 1U)
            {
                *(uint8 *)(pDWspiDev->pCurrentRxBuffer) = (uint8)(rxw & 0xFFU);
            }
            else if (pDWspiDev->n_bytes == 2U)
            {
                *(uint16 *)(pDWspiDev->pCurrentRxBuffer) = (uint16)(rxw & 0xFFFFU);
            }
            else
            {
                *(uint32 *)(pDWspiDev->pCurrentRxBuffer) = rxw;
            }
            pDWspiDev->pCurrentRxBuffer += pDWspiDev->n_bytes;
        }
        --pDWspiDev->ReceivedData;
    }
}

static int dw_spi_check_status(Spi_DWspi_DeviceStateType *pDWspiDev, boolean raw)
{
    uint32 irq_status;
    int ret = 0;

    if (raw != 0U)
        irq_status = dw_readl(pDWspiDev, DW_SPI_RISR);
    else
        irq_status = dw_readl(pDWspiDev, DW_SPI_ISR);

    if ((irq_status & DW_SPI_INT_RXOI) != 0U) {
        //printf("RX FIFO overflow detected\n");
        ret = -1;
    }

    if ((irq_status & DW_SPI_INT_RXUI) != 0U) {
        //printf("RX FIFO underflow detected\n");
        ret = -1;
    }

    if ((irq_status & DW_SPI_INT_TXOI)!= 0U) {
        //printf("TX FIFO overflow detected\n");
        ret = -1;
    }

    /* Generically handle the erroneous situation */
    if (0 != ret) {
        /* dw_spi_reset_chip(dws); */
        dw_spi_enable_chip(pDWspiDev, 0);
        dw_spi_mask_intr(pDWspiDev, 0xff);
        (void)dw_readl(pDWspiDev, DW_SPI_ICR);
        dw_writel(pDWspiDev, DW_SPI_SER, 0);
    }

    return ret;
}

#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
#if (SPI_DMA_USED == STD_ON)
LOCAL_INLINE int dw_spi_request_dma(Spi_DWspi_DeviceStateType *pDWspiDev)
{
    Spi_HWUnitConfigType *pcHWUnitConfig;
    pcHWUnitConfig = pDWspiDev->pcHWUnitConfig;
    if (pDWspiDev->s32DmaRxCh >= 0) {
        return 0;
    }
    switch(pcHWUnitConfig->u8Offset) {
    case 0:	/* spi-m1 */
        pDWspiDev->u32DmaRxReqId = 6;
        pDWspiDev->u32DmaTxReqId = 7;
        pDWspiDev->s32DmaRxCh = Dma_ChRequest(6); /* request dma channel */
        pDWspiDev->s32DmaTxCh = Dma_ChRequest(7); /* request dma channel */
        break;
    case 1:	/* spi-m2 */
        pDWspiDev->u32DmaRxReqId = 8;
        pDWspiDev->u32DmaTxReqId = 9;
        pDWspiDev->s32DmaRxCh = Dma_ChRequest(8); /* request dma channel */
        pDWspiDev->s32DmaTxCh = Dma_ChRequest(9); /* request dma channel */
        break;
    case 2:	/* spi-m3 */
        pDWspiDev->u32DmaRxReqId = 10;
        pDWspiDev->u32DmaTxReqId = 11;
        pDWspiDev->s32DmaRxCh = Dma_ChRequest(10); /* request dma channel */
        pDWspiDev->s32DmaTxCh = Dma_ChRequest(11); /* request dma channel */
        break;
    case 3:	/* spi-m4 */
        pDWspiDev->u32DmaRxReqId = 12;
        pDWspiDev->u32DmaTxReqId = 13;
        pDWspiDev->s32DmaRxCh = Dma_ChRequest(12); /* request dma channel */
        pDWspiDev->s32DmaTxCh = Dma_ChRequest(13); /* request dma channel */
        break;
    case 4:	/* spi-m6 */
        pDWspiDev->u32DmaRxReqId = 14;
        pDWspiDev->u32DmaTxReqId = 15;
        pDWspiDev->s32DmaRxCh = Dma_ChRequest(14); /* request dma channel */
        pDWspiDev->s32DmaTxCh = Dma_ChRequest(15); /* request dma channel */
        break;
    case 5:	/* spi-s0 */
        pDWspiDev->u32DmaRxReqId = 16;
        pDWspiDev->u32DmaTxReqId = 17;
        pDWspiDev->s32DmaRxCh = Dma_ChRequest(16); /* request dma channel */
        pDWspiDev->s32DmaTxCh = Dma_ChRequest(17); /* request dma channel */
        break;
    default:
        return -1;
        break;
    }
    if (pDWspiDev->s32DmaRxCh < 0 || pDWspiDev->s32DmaTxCh < 0) {
        return -1;
    } else {
        return 0;
    }
}

LOCAL_INLINE void dw_spi_release_dma(Spi_DWspi_DeviceStateType *pDWspiDev)
{
    if (pDWspiDev->s32DmaRxCh >= 0) {
        Dma_ChRelease(pDWspiDev->s32DmaRxCh); /* release dma channel */
        Dma_ChRelease(pDWspiDev->s32DmaTxCh); /* release dma channel */
    }
    pDWspiDev->s32DmaRxCh = -1;
    pDWspiDev->s32DmaTxCh = -1;
}

LOCAL_INLINE void dw_spi_stop_dma(Spi_DWspi_DeviceStateType *pDWspiDev)
{
    Dma_ChStopTransfer(pDWspiDev->s32DmaRxCh);
    Dma_ChStopTransfer(pDWspiDev->s32DmaTxCh);
}
#endif /* DMA STD_ON*/

static int dw_spi_finalize_current_transfer(Spi_DWspi_DeviceStateType *pDWspiDev, boolean bSuccess)
{
    if ((boolean)FALSE == bSuccess) {
#if (SPI_DMA_USED == STD_ON)
        if (pDWspiDev->s32DmaRxCh >= 0) {
            /* stop dma */
            dw_spi_stop_dma(pDWspiDev);
        }
#endif
        goto CUR_JOB_OVER;
    }

    if ((boolean)FALSE == pDWspiDev->bIsEndOfJob) {
        /* check for the channel switch */
        if ( 0u == pDWspiDev->RemainingData ) {
            if (0U == pDWspiDev->RemainingChannels) {
                goto CUR_JOB_OVER;
            }

            /* reached the end of channel => move to the next channel */
            pDWspiDev->RemainingChannels--;
            pDWspiDev->pcCurrentChannelIndexPointer++;
            #if (MULTI_CHANNEL_TRANSFER_SIMPLIFY == STD_ON)
            dw_spi_transfer_one_Channel_no_DMA(pDWspiDev);
            // Mcal_DelayUs(10U);
            #else
            /* prepare next channel transmission */
            Spi_DWspi_ChannelTransferFifoInit(pDWspiDev, *(pDWspiDev->pcCurrentChannelIndexPointer));
            (void)dw_spi_transfer_one(pDWspiDev);
            #endif
            return 0;
        }
    }

CUR_JOB_OVER:
    if(SPI_MASTER == pDWspiDev->pcHWUnitConfig->eSpiPhyUnitMode) {
        dw_spi_set_cs(pDWspiDev, FALSE);
    }
#if (SPI_DMA_USED == STD_ON)
    if (pDWspiDev->s32DmaRxCh >= 0U) {
        /* release dma */
        dw_spi_release_dma(pDWspiDev);
    }
#endif

    if ((boolean)FALSE == bSuccess) {
        pDWspiDev->pcCurrentJob->pJobState->Result = SPI_JOB_FAILED;
    } else {
        pDWspiDev->pcCurrentJob->pJobState->Result = SPI_JOB_OK;
    }
    pDWspiDev->bIsEndOfJob = (boolean)TRUE;
    if (pDWspiDev->sync_mode != (boolean)TRUE) {
        if(NULL_PTR != pDWspiDev->pcCurrentJob->pJobState->pAsyncCrtSequenceState) {
            /* finish current job transfer */
            Spi_JobTransferFinished(pDWspiDev->pcCurrentJob);
        }
    }

    return 0;
}
#endif

static inline uint32 dw_spi_prepare_cr0(const Spi_Ipw_DeviceAttributesConfigType *pcDWspiDeviceAttributesConfig)
{
    uint32 cr0 = 0;

    /* CTRLR0[ 5: 4] Frame Format: Motorolla SPI Frame Format */
    cr0 |= (uint32)((uint8)DW_SPI_CTRLR0_FRF_MOTO_SPI << DW_PSSI_CTRLR0_FRF_OFFSET) ;

    /*
    * SPI mode (SCPOL|SCPH)
    * CTRLR0[ 6] Serial Clock Phase
    * CTRLR0[ 7] Serial Clock Polarity
    */
    if (pcDWspiDeviceAttributesConfig->u32CPOL == 1U) {
        cr0 |= DW_PSSI_CTRLR0_SCPOL;
    }

    if (pcDWspiDeviceAttributesConfig->u32CPHA == 1U) {
        cr0 |= DW_PSSI_CTRLR0_SCPHA;
    }

    return cr0;
}

static uint32 dw_spi_prepare_axera_ctl(const Spi_Ipw_ChannelAttributesConfigType *pcDWspiChannelAttributesConfig)
{
    uint32 axera_ctl = 0U;

    /*
     * AXERA_CTL[7:6] RX WORD/HALF-WORD Format,00:no;01:half;10:word
     * AXERA_CTL[5:4] TX WORD/HALF-WORD Format,00:no;01:half;10:word
     * AXERA_CTL[3] RX LSB/MSB Format,0:msb;1:lsb
     * AXERA_CTL[2] TX LSB/MSB Format,0:msb;1:lsb
     * */
    if ((pcDWspiChannelAttributesConfig->bMSB == (boolean)FALSE)) {
        axera_ctl |= DW_SPI_AXERA_CTL_LSB;
    }

    if ((pcDWspiChannelAttributesConfig->bFlip) == (boolean)TRUE) {
        if (pcDWspiChannelAttributesConfig->u32BitsPerWord == 32U) {
            axera_ctl |= (uint32)(DW_SPI_AXERA_CTL_WORD_FLIP << DW_SPI_AXERA_CTL_FLIP_OFFSET); //PRQA S 4543
        } else if (pcDWspiChannelAttributesConfig->u32BitsPerWord == 16U) {
            axera_ctl |= (uint32)(DW_SPI_AXERA_CTL_HALFWORD_FLIP << DW_SPI_AXERA_CTL_FLIP_OFFSET); //PRQA S 4543
        } else {
            axera_ctl |= (uint32)(DW_SPI_AXERA_CTL_NONE_FLIP << DW_SPI_AXERA_CTL_FLIP_OFFSET); //PRQA S 4543,2985
        }
    }

    return axera_ctl;
}

static void dw_spi_update_config(Spi_DWspi_DeviceStateType *pDWspiDev,
        const Spi_Ipw_ChannelAttributesConfigType *pcDWspiChannelAttributesConfig)
{
    uint32 cr0;
    uint32 axera_ctl;
    uint32 speed_hz;
    uint16 clk_div;
    Spi_JobConfigType *pcJobConfig;
    const Spi_Ipw_DeviceAttributesConfigType *pcDWspiDeviceAttributesConfig;
    const Spi_HWUnitConfigType* pcHWUnitConfig;

    pcJobConfig = pDWspiDev->pcCurrentJob;
    pcDWspiDeviceAttributesConfig = &Spi_pcSpiConfigPtr->pcAttributesConfig->pcDeviceAttributesConfig[pcJobConfig->ExternalDevice];
    pcHWUnitConfig = &Spi_pcSpiConfigPtr->pcHWUnitConfig[pcJobConfig->HWUnit];

    cr0 = dw_spi_prepare_cr0(pcDWspiDeviceAttributesConfig);
    /* CTRLR0[ 4/3: 0] or CTRLR0[ 20: 16] Data Frame Size bits per word */
    cr0 |= (uint32)((pcDWspiChannelAttributesConfig->u32BitsPerWord - 1U) << pDWspiDev->dfs_offset); //PRQA S 4543,2985

    /* CTRLR0[ 9:8] Transfer Mode:xmit & recv */
    cr0 |= ((uint32)DW_SPI_CTRLR0_TMOD_TR << DW_PSSI_CTRLR0_TMOD_OFFSET); //PRQA S 4543,2985,0449

    /* CTRLR0[11] Shift Register LoopBack */
    if (pcHWUnitConfig->bHwLoopBackEnable == (boolean)TRUE) {
        cr0 |= DW_PSSI_CTRLR0_SRL;
    }

    dw_writel(pDWspiDev, DW_SPI_CTRLR0, cr0);

    /* Note DW APB SSI clock divider doesn't support odd numbers */
    //clk_div = (DIV_ROUND_UP(dws->max_freq, cfg->freq) + 1) & 0xfffe;
#ifdef DWSPI_HAPS_CLK
    clk_div = (uint16)(((DWSPI_HAPS_CLK + pcDWspiDeviceAttributesConfig->u32RATE - 1U) / pcDWspiDeviceAttributesConfig->u32RATE) + 1U) & (uint16)0xfffeU;
    speed_hz = (uint32)(DWSPI_HAPS_CLK / clk_div);
#else
    clk_div = (uint16)(((SPI_CLK_SEL_HZ + pcDWspiDeviceAttributesConfig->u32RATE - 1U) / pcDWspiDeviceAttributesConfig->u32RATE) + 1U) & (uint16)0xfffeU;
    speed_hz = (uint32)(SPI_CLK_SEL_HZ / clk_div);
#endif

    if (pDWspiDev->current_freq != speed_hz) {
#if (SPI_SLAVE_SUPPORT == STD_ON)
        if(SPI_SLAVE != pDWspiDev->pcHWUnitConfig->eSpiPhyUnitMode)
#endif
        {
            dw_spi_set_clk(pDWspiDev, clk_div);
        }
        pDWspiDev->current_freq = speed_hz;
    }

    /* Update RX sample delay if required
    if (dws->cur_rx_sample_dly != chip->rx_sample_dly) {
        dw_writel(pDWspiDev, DW_SPI_RX_SAMPLE_DLY, chip->rx_sample_dly);
        dws->cur_rx_sample_dly = chip->rx_sample_dly;
    }*/

    /* update LSB/MSB and config flip for axera spi */
    axera_ctl = dw_spi_prepare_axera_ctl(pcDWspiChannelAttributesConfig);
    dw_writel(pDWspiDev, DW_SPI_AXERA_CTL, axera_ctl);
}

#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
static void dw_spi_irq_setup(Spi_DWspi_DeviceStateType *pDWspiDev, uint32 enable)
{
    uint16 level;
    uint8 imask;

    /*
     * Originally Tx and Rx data lengths match. Rx FIFO Threshold level
     * will be adjusted at the final stage of the IRQ-based SPI transfer
     * execution so not to lose the leftover of the incoming data.
     */
    //level = min_t(unsigned int, pDWspiDev->fifo_len / 2, dws->tx_len);
    if ((uint16)(pDWspiDev->fifo_len / 2U) > pDWspiDev->RemainingData) {
        level = pDWspiDev->RemainingData;
    } else {
        level = (uint16)(pDWspiDev->fifo_len / 2U);
    }
    dw_writel(pDWspiDev, DW_SPI_TXFTLR, (uint32)level);
    dw_writel(pDWspiDev, DW_SPI_RXFTLR, (uint32)(level - 1U));

    if (1U == enable) {
        imask = (uint8)(DW_SPI_INT_TXEI | DW_SPI_INT_TXOI |
                DW_SPI_INT_RXUI | DW_SPI_INT_RXOI | DW_SPI_INT_RXFI);
        dw_spi_umask_intr(pDWspiDev, imask);
    } else {
        dw_spi_mask_intr(pDWspiDev, 0xff);
    }
}
#endif

#if ((SPI_DMA_USED == STD_ON) && \
    ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2)))
static void dw_spi_dma_tx_done(void *data)
{
    Spi_DWspi_DeviceStateType *pDWspiDev = (Spi_DWspi_DeviceStateType *)data;
    pDWspiDev->RemainingData = 0;
    /* clear tx flag */
    Spi_u32DmaStatus &= 0x10;
    #ifdef SPI_DRV_DEBUG
    printf("SPI %d DMA tx done\r\n",pDWspiDev->pcHWUnitConfig->u8Offset);
    #endif
    /* check rx running */
    if ((Spi_u32DmaStatus & 0x10) != 0) {
        return;
    }
    dw_spi_finalize_current_transfer(pDWspiDev, TRUE);
}

static void dw_spi_dma_rx_done(void *data)
{
    Spi_DWspi_DeviceStateType *pDWspiDev = (Spi_DWspi_DeviceStateType *)data;
    /* clear rx flag */
    Spi_u32DmaStatus &= 0x01;
    #ifdef SPI_DRV_DEBUG
    printf("SPI %d DMA rx done\r\n",pDWspiDev->pcHWUnitConfig->u8Offset);
    #endif
    /* check tx running */
    if ((Spi_u32DmaStatus & 0x01) != 0) {
        return;
    }
    dw_spi_finalize_current_transfer(pDWspiDev, TRUE);
}

int dw_spi_dma_transfer(Spi_DWspi_DeviceStateType *pDWspiDev)
{
    uint32 u32Xferlen;
    Dma_XferConfig spiDmaTxXfer;
    Dma_EventsType spiDmaTxEvent;
    Dma_XferConfig spiDmaRxXfer;
    Dma_EventsType spiDmaRxEvent;

    if(0 != dw_spi_request_dma(pDWspiDev)) {
        return -1;
    }

    /* switch to bytes */
    u32Xferlen = pDWspiDev->RemainingData * pDWspiDev->n_bytes;
    /* TX dma config */
    spiDmaTxXfer.req_id = pDWspiDev->u32DmaTxReqId;
    spiDmaTxXfer.chan_id = pDWspiDev->s32DmaTxCh;
    spiDmaTxXfer.src_addr = (uint32)pDWspiDev->pCurrentTxBuffer;
    spiDmaTxXfer.dst_addr = pDWspiDev->u32DmaAddr;
    spiDmaTxXfer.xfer_len = u32Xferlen;
    spiDmaTxXfer.src_width = DMA_TR_WIDTH_8BITS;
    spiDmaTxXfer.dst_width = (pDWspiDev->n_bytes > 2) ? 2 : (pDWspiDev->n_bytes - 1);
    spiDmaTxXfer.burst_len = pDWspiDev->fifo_len / 2;
    spiDmaTxXfer.endian = DMA_ENDIAN_DISABLE;
    spiDmaTxXfer.direction = DMA_MEM_TO_DEV;

    spiDmaTxEvent.Dma_Callback = dw_spi_dma_tx_done;
    spiDmaTxEvent.Dma_Callback_param = pDWspiDev;

    /* RX dma config */
    spiDmaRxXfer.req_id = pDWspiDev->u32DmaRxReqId;
    spiDmaRxXfer.chan_id = pDWspiDev->s32DmaRxCh;
    spiDmaRxXfer.src_addr = pDWspiDev->u32DmaAddr;
    spiDmaRxXfer.dst_addr = (uint32)pDWspiDev->pCurrentRxBuffer;
    spiDmaRxXfer.xfer_len = u32Xferlen;
    spiDmaRxXfer.src_width = (pDWspiDev->n_bytes > 2) ? 2 : (pDWspiDev->n_bytes - 1);
    spiDmaRxXfer.dst_width = DMA_TR_WIDTH_8BITS;
    spiDmaRxXfer.burst_len = pDWspiDev->fifo_len / 2;
    spiDmaRxXfer.endian = DMA_ENDIAN_DISABLE;
    spiDmaRxXfer.direction = DMA_DEV_TO_MEM;

    spiDmaRxEvent.Dma_Callback = dw_spi_dma_rx_done;
    spiDmaRxEvent.Dma_Callback_param = pDWspiDev;

    /* enable dma of spi */
    dw_writel(pDWspiDev, DW_SPI_DMACR, DW_SPI_DMACR_TDMAE | DW_SPI_DMACR_RDMAE);

    /* enable underflow and overflow irq */
    dw_spi_umask_intr(pDWspiDev, DW_SPI_INT_RXUI | DW_SPI_INT_RXOI);

    /* Rx dma flag : Tx dma flag */
    Spi_u32DmaStatus = 0x11;
    /* start dma transfer */
    Dma_ChStartTransfer((const Dma_XferConfig)spiDmaRxXfer, (const Dma_EventsType)spiDmaRxEvent);
    Dma_ChStartTransfer((const Dma_XferConfig)spiDmaTxXfer, (const Dma_EventsType)spiDmaTxEvent);
    /* check dma timeout */
    /*1kb SPI DMA trasnfer time is about 15ms
      2kb SPI DMA trasnfer time is about 23ms*/

    return 0;
}
#endif /* (SPI_DMA_USED == STD_ON) */

#if ((SPI_LEVEL_DELIVERED == LEVEL0) || (SPI_LEVEL_DELIVERED == LEVEL2))
static int dw_spi_poll_transfer(Spi_DWspi_DeviceStateType *pDWspiDev)
{
    int ret;

    do {
        dw_writer(pDWspiDev);
        //spi_delay_exec(&delay, transfer);
        dw_reader(pDWspiDev);

        /* check raw-irq-status */
        ret = dw_spi_check_status(pDWspiDev, TRUE);
        if (ret != 0)
            return ret;
    } while (pDWspiDev->ReceivedData != 0U);

    return 0;
}
#endif

#if (MULTI_CHANNEL_TRANSFER_SIMPLIFY == STD_ON)
static void dw_spi_transfer_one_Channel_no_DMA(Spi_DWspi_DeviceStateType *pDWspiDev)
{
    channel_finish ++;
    const Spi_Ipw_ChannelAttributesConfigType *pcDWspiChannelAttributesConfig;
    Spi_ChannelType Channel = *(pDWspiDev->pcCurrentChannelIndexPointer);
    Spi_DWspi_ChannelTransferFifoInit(pDWspiDev, Channel);
    pcDWspiChannelAttributesConfig = &Spi_pcSpiConfigPtr->pcAttributesConfig->pcChannelAttributesConfig[Channel];

    pDWspiDev->n_bytes =
        (uint8)((pcDWspiChannelAttributesConfig->u32BitsPerWord + BITS_PER_BYTE - 1U) / BITS_PER_BYTE);

    pDWspiDev->RemainingData = pDWspiDev->RemainingData / pDWspiDev->n_bytes;
    pDWspiDev->ReceivedData = pDWspiDev->RemainingData;
    dw_spi_irq_setup(pDWspiDev,1U);
    dw_writel(pDWspiDev, DW_SPI_SER, BIT(0));
    return ;
}
#endif

static int dw_spi_transfer_one(Spi_DWspi_DeviceStateType *pDWspiDev)
{
    //int ret;
    const Spi_Ipw_ChannelAttributesConfigType *pcDWspiChannelAttributesConfig;
    Spi_ChannelType Channel = *(pDWspiDev->pcCurrentChannelIndexPointer);

    pcDWspiChannelAttributesConfig = &Spi_pcSpiConfigPtr->pcAttributesConfig->pcChannelAttributesConfig[Channel];

    //dws->dma_mapped = 0;
    pDWspiDev->n_bytes =
        (uint8)((pcDWspiChannelAttributesConfig->u32BitsPerWord + BITS_PER_BYTE - 1U) / BITS_PER_BYTE);

    /*
    dws->tx = (void *)transfer->tx_buf;
    dws->tx_len = transfer->len / dws->n_bytes;
    dws->rx = transfer->rx_buf;
    dws->rx_len = dws->tx_len;
    */
    pDWspiDev->RemainingData = pDWspiDev->RemainingData / pDWspiDev->n_bytes;
    pDWspiDev->ReceivedData = pDWspiDev->RemainingData;

    /* Ensure the data above is visible for all CPUs */
    //smp_mb();

    dw_spi_enable_chip(pDWspiDev, 0);

    dw_spi_update_config(pDWspiDev, pcDWspiChannelAttributesConfig);

    /* For poll mode just disable all interrupts */
    dw_spi_mask_intr(pDWspiDev, 0xff);

    dw_spi_enable_chip(pDWspiDev, 1);

    if(SPI_MASTER == pDWspiDev->pcHWUnitConfig->eSpiPhyUnitMode) {
        dw_spi_set_cs(pDWspiDev, TRUE);
    }

    /*
    if (dws->dma_mapped) {
        return dws->dma_ops->dma_transfer(dws, transfer);
    } else if (dws->irq == IRQ_NOTCONNECTED) {
        return dw_spi_poll_transfer(dws, transfer);
    } else {
        dw_spi_irq_setup(pDWspiDev, 1);
    }
    */
    if (pDWspiDev->sync_mode == (boolean)TRUE) {
#if ((SPI_LEVEL_DELIVERED == LEVEL0) || (SPI_LEVEL_DELIVERED == LEVEL2))
        (void)dw_spi_poll_transfer(pDWspiDev);
#endif
    } else {
#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
#if (SPI_DMA_USED == STD_ON)
        if (pDWspiDev->pcHWUnitConfig->bHwDmaEnable == (boolean)TRUE &&
                pDWspiDev->RemainingData > pDWspiDev->fifo_len)
        {
            #ifdef SPI_DRV_DEBUG
            printf("SPI %d DMA start transfer time :%d\r\n",pDWspiDev->pcHWUnitConfig->u8Offset);
            #endif
            dw_spi_dma_transfer(pDWspiDev);
        }
        else
#endif
        {
            dw_spi_irq_setup(pDWspiDev, 1);
        }
#endif
    }
    return 1;
}

#if ((SPI_CANCEL_API == STD_ON) && (SPI_SLAVE_SUPPORT == STD_ON))
static int dw_spi_slave_abort(Spi_DWspi_DeviceStateType *pDWspiDev)
{
#if (SPI_DMA_USED == STD_ON)
    if (pDWspiDev->s32DmaRxCh >= 0) {
        /* stop and release dma */
        dw_spi_stop_dma(pDWspiDev);
        dw_spi_release_dma(pDWspiDev);
    }
#endif

    /* dw_spi_reset_chip(dws); */
    dw_spi_enable_chip(pDWspiDev, 0);
    dw_spi_mask_intr(pDWspiDev, 0xff);
    dw_readl(pDWspiDev, DW_SPI_ICR);
    dw_writel(pDWspiDev, DW_SPI_SER, 0);
    return 0;
}
#endif

#if defined(SPIPhy5_IPC_MODE) && (SPIPhy5_IPC_MODE == STD_ON)
static void dw_spi_ipc_setup(Spi_DWspi_DeviceStateType *pDWspiDev, Spi_JobConfigType *pcJobConfig)
{
    const Spi_Ipw_ChannelAttributesConfigType *pcDWspiChannelAttributesConfig;
    Spi_ChannelType *pcChannelList = pcJobConfig->pcChannelIndexList;
    Spi_ChannelType Channel = *(pDWspiDev->pcCurrentChannelIndexPointer);

    /* initialize starting channel index */
    pDWspiDev->pcCurrentChannelIndexPointer = pcChannelList;
    pDWspiDev->RemainingChannels = pcJobConfig->NumChannels - (Spi_ChannelType) 1u;
    /* memorize the current job */
    pDWspiDev->pcCurrentJob = pcJobConfig;
    pDWspiDev->pcCurrentJob->pJobState->Result = SPI_JOB_PENDING;
    pDWspiDev->bIsEndOfJob = (boolean)FALSE;
    /* initialize the transfer parameters for the first channel */
    Spi_DWspi_ChannelTransferFifoInit(pDWspiDev, *pcChannelList);

    pcDWspiChannelAttributesConfig = &Spi_pcSpiConfigPtr->pcAttributesConfig->pcChannelAttributesConfig[Channel];

    dw_spi_enable_chip(pDWspiDev, 0);

    dw_spi_update_config(pDWspiDev, pcDWspiChannelAttributesConfig);

    /* For ipc mode just disable all interrupts of spi controller */
    dw_spi_mask_intr(pDWspiDev, 0xff);

    dw_spi_enable_chip(pDWspiDev, 1);
}

static void dw_spi_ipc_en(uint8 u8SpiIndex)
{
    uint32 u32RegVal = 0u;
#ifdef SPIPhy5_OFFSET
    /* spi-slv used for ipc */
    if (u8SpiIndex == SPIPhy5_OFFSET) {
        /* enable ipc mode and cs irq */
        //u32RegVal = REG_READ32(AXERA_SAFETY_SYS_GLB_BASEADDR + (uint32)DWSPI_SLV_IPC_SEL_REG_SET);
        u32RegVal = BIT(2) | BIT(4);
        REG_WRITE32(AXERA_SAFETY_SYS_GLB_BASEADDR + (uint32)DWSPI_SLV_IPC_SEL_REG_SET, u32RegVal);
    }
    else
#endif
    {
        /* spi-mst used for ipc */
        u32RegVal = ((uint32)BIT(u8SpiIndex)) | ((uint32)u8SpiIndex << 5);
        REG_WRITE32(AXERA_SAFETY_SYS_GLB_BASEADDR + (uint32)DWSPI_MST_IPC_SEL_REG, u32RegVal);
    }
}
#endif

/* Restart the controller, disable all interrupts, clean rx fifo */
static void dw_spi_hw_init(Spi_DWspi_DeviceStateType *pDWspiDev)
{
    uint32 cr0, tmp;
    dw_spi_reset_chip(pDWspiDev);

    /*
     * Retrieve the Synopsys component version if it hasn't been specified
     * by the platform. CoreKit version ID is encoded as a 3-chars ASCII
     * code enclosed with '*' (typical for the most of Synopsys IP-cores).
     */
    if (0U == pDWspiDev->ver) {
        pDWspiDev->ver = dw_readl(pDWspiDev, DW_SPI_VERSION);
    }

    /*
     * Try to detect the FIFO depth if not set by interface driver,
     * the depth could be from 2 to 256 from HW spec
     */
    if (0U == pDWspiDev->fifo_len) {
        uint32 fifo;

        for (fifo = 1; fifo < 256U; fifo++) {
            dw_writel(pDWspiDev, DW_SPI_TXFTLR, fifo);
            if (fifo != dw_readl(pDWspiDev, DW_SPI_TXFTLR))
                break;
        }
        dw_writel(pDWspiDev, DW_SPI_TXFTLR, 0);

        pDWspiDev->fifo_len = (fifo == 1U) ? 0U : fifo;
    }
    pDWspiDev->current_freq = 0;

    /*
     * Detect CTRLR0.DFS field size and offset by testing the lowest bits
     * writability. Note DWC SSI controller also has the extended DFS, but
     * with zero offset.
     */
    tmp = dw_readl(pDWspiDev, DW_SPI_CTRLR0);

    dw_spi_enable_chip(pDWspiDev, 0);
    dw_writel(pDWspiDev, DW_SPI_CTRLR0, 0xffffffffU);
    cr0 = dw_readl(pDWspiDev, DW_SPI_CTRLR0);
    dw_writel(pDWspiDev, DW_SPI_CTRLR0, tmp);
    dw_spi_enable_chip(pDWspiDev, 1);
    /*PRQA S 0499,1840 ++*/
    if (0U == (cr0 & DW_PSSI_CTRLR0_DFS_MASK)) {
        pDWspiDev->dfs_offset = DW_PSSI_CTRLR0_DFS32_OFFSET;
    } else {
        pDWspiDev->dfs_offset = DW_PSSI_CTRLR0_DFS_OFFSET;
    }
    /*PRQA L: 0499,1840*/
}
/* Axera DW-SPI end */

/*==================================================================================================
*									   GLOBAL FUNCTIONS
==================================================================================================*/
#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
int dw_spi_transfer_irq_handler(Spi_DWspi_DeviceStateType *pDWspiDev)
{
    uint32 u32RegVal;
#if defined(SPIPhy5_IPC_MODE) && (SPIPhy5_IPC_MODE == STD_ON)
    if (pDWspiDev->pcHWUnitConfig->bHwIpcEnable == (boolean)TRUE) {
        /* clear cs irq */
        u32RegVal = BIT(5);
        REG_WRITE32(AXERA_SAFETY_SYS_GLB_BASEADDR + (uint32)DWSPI_SLV_IPC_SEL_REG_SET, u32RegVal);
        REG_WRITE32(AXERA_SAFETY_SYS_GLB_BASEADDR + (uint32)DWSPI_SLV_IPC_SEL_REG_CLR, u32RegVal);
        if (NULL_PTR != pDWspiDev->pcCurrentJob->pfEndNotification)
        {
            pDWspiDev->pcCurrentJob->pfEndNotification();
        }
        return 0;
    }
#endif
    u32RegVal = dw_readl(pDWspiDev, DW_SPI_ISR);
    int spi_check_status = dw_spi_check_status(pDWspiDev, FALSE);
    /*PRQA S 0499,1840 ++*/
    if ((0U == ((uint16)u32RegVal & DW_SPI_INT_MASK)) || (0 != spi_check_status)) {
            (void)dw_spi_finalize_current_transfer(pDWspiDev, FALSE);
        return 0;
    }
    /*PRQA L: 0499,1840*/
    /*
     * Read data from the Rx FIFO every time we've got a chance executing
     * this method. If there is nothing left to receive, terminate the
     * procedure. Otherwise adjust the Rx FIFO Threshold level if it's a
     * final stage of the transfer. By doing so we'll get the next IRQ
     * right when the leftover incoming data is received.
     */
    dw_reader(pDWspiDev);
    if (0U == pDWspiDev->ReceivedData) {
        dw_spi_mask_intr(pDWspiDev, 0xff);
        (void)dw_spi_finalize_current_transfer(pDWspiDev, TRUE);
    }
    else if (pDWspiDev->ReceivedData <= dw_readl(pDWspiDev, DW_SPI_RXFTLR)) {
        dw_writel(pDWspiDev, DW_SPI_RXFTLR,(uint32)(pDWspiDev->ReceivedData - 1U));
    }
    else
    {}

    /*
     * Send data out if Tx FIFO Empty IRQ is received. The IRQ will be
     * disabled after the data transmission is finished so not to
     * have the TXE IRQ flood at the final stage of the transfer.
     */
    if ((u32RegVal & DW_SPI_INT_TXEI) != 0U) {
        dw_writer(pDWspiDev);
        if ( 0U == pDWspiDev->RemainingData)
            dw_spi_mask_intr(pDWspiDev, DW_SPI_INT_TXEI);
    }
    return 0;
}
#endif

/*================================================================================================*/
/**
* @brief   Low-level initialize function.
* @details Initialize the specific Spi unit with all configuration
*		   parameters like Baud Rate, CS, Clock polarity, etc.
*		   Also this function initializes all structure parameters
*		   from the specific DWSPI unit.
*
* @param[in]	  HWUnit	  Specifies which DWSPI peripheral is used
* @param[in]	  AsyncMode   operation mode
*							  (SPI_INTERRUPT_MODE | SPI_POLLING_MODE)
* @param[in]	  pStatus	  pointer to the Autosar SPI HWUnit State
*
*/
/*================================================================================================*/
void Spi_DWspi_Init(Spi_HWUnitType HWUnit, Spi_StatusType *pStatus)
{
    //Spi_Ipw_DeviceAttributesConfigType *pcDWspiDeviceAttributesConfig;
    Spi_DWspi_DeviceStateType *pDWspiDev = NULL_PTR;
    Spi_HWUnitConfigType *pcHWUnitConfig;
    uint32 u32Job;
    Spi_JobConfigType *pcJobConfig;
    Spi_Ipw_DeviceAttributesConfigType *pcExternalDeviceAttrs;
    uint8 u8HWoffset;

    /* Get physical device instances and link them */
    pDWspiDev = &Spi_DWspi_aDeviceState[HWUnit]; /* Initialize Spi_DWspi_aDeviceState */
    /*
    * @violates @ref Spi_DWSPI_c_REF_6 Array indexing shall be the only allowed form of pointer arithmetic.
    */
    pcHWUnitConfig = &Spi_pcSpiConfigPtr->pcHWUnitConfig[HWUnit];
    pDWspiDev->pcHWUnitConfig = pcHWUnitConfig;
    pDWspiDev->pStatus = pStatus;

    /* Reset poll flag */
    pDWspiDev->u8IsPollRequest = 0u;

    /* Peripheral Registers */
    u8HWoffset = pcHWUnitConfig->u8Offset;

    /* DWSPI base addr */
    pDWspiDev->u32DWspiBaseAddress = DWSPI_GET_BASE_ADDRESS_U32(u8HWoffset);
    pDWspiDev->fifo_len = 0U;

    dw_spi_set_clkrst((boolean)TRUE);
    dw_spi_hw_init(pDWspiDev);

#if defined(SPIPhy5_IPC_MODE) && (SPIPhy5_IPC_MODE == STD_ON)
    /* IPC-SPI en */
    if (pcHWUnitConfig->bHwIpcEnable == (boolean)TRUE) {
        dw_spi_ipc_en(u8HWoffset);
    }
#endif

    /* config cs-gpio for spi master */
    for (u32Job = 0u; u32Job <= (uint32)(Spi_pcSpiConfigPtr->Spi_Max_Job); u32Job++)
    {
        pcJobConfig = &Spi_pcSpiConfigPtr->pcJobConfig[u32Job];
        if (pcJobConfig->HWUnit == HWUnit)
        {
            /* config cs-gpio for spi master */
            if (pcHWUnitConfig->eSpiPhyUnitMode == SPI_MASTER) {
                /* External device attributes config cs polarity */
                pcExternalDeviceAttrs = pcJobConfig->ExternalDeviceAttrs;
                if (pcHWUnitConfig->bHwIpcEnable == (boolean)TRUE) {
                    /* cs-gpio is gpio3_a31 fixed when ICP-SPI enable */
                    pDWspiDev->u32CsGpio = 95;	/* 2 * 32 + 31 */
                } else {
                    pDWspiDev->u32CsGpio = pcExternalDeviceAttrs->u32CsGpioGroup * 32U + pcExternalDeviceAttrs->u32CsOffset;//PRQA S 1840
                }
                /* cs gpio output high */
                dw_spi_set_csgpio(pDWspiDev->u32CsGpio, (boolean)TRUE);
            }

#if defined(SPIPhy5_IPC_MODE) && (SPIPhy5_IPC_MODE == STD_ON)
            /* config ipc for spi */
            if (pcHWUnitConfig->bHwIpcEnable == (boolean)TRUE) {
                dw_spi_ipc_setup(pDWspiDev, pcJobConfig);
            }
#endif
        }
    }

#if ( (SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2) )
#if (SPI_DMA_USED == STD_ON)
    if (pcHWUnitConfig->bHwDmaEnable == (boolean)TRUE)
    {
        /* initialize DMA addr */
        pDWspiDev->u32DmaAddr = pDWspiDev->u32DWspiBaseAddress + DW_SPI_DR;

        /* config dma-reg of spi */
        dw_writel(pDWspiDev, DW_SPI_DMARDLR, pDWspiDev->fifo_len / 2 - 1);
        dw_writel(pDWspiDev, DW_SPI_DMATDLR, pDWspiDev->fifo_len / 2);

        pDWspiDev->s32DmaRxCh = -1;
        pDWspiDev->s32DmaTxCh = -1;
    }
#endif /* (SPI_DMA_USED == STD_ON) */
#endif
    Spi_bInitFlag = (boolean)TRUE;
}

/*================================================================================================*/
/**
* @brief   IRQ configure functions.
* @details Activate/deactivate TCF interrupts for async HWUnit according to
*		   the driver operation mode (polling or interrupt).
*
* @param[in]	 HWUnit		 Specifies which DWSPI peripheral is used
* @param[in]	 AsyncMode	 Specifies the operation mode
*							  (SPI_INTERRUPT_MODE | SPI_POLLING_MODE)
*
*/
#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
/*================================================================================================*/
/*
* @violates @ref Spi_DWSPI_c_REF_5 All declarations and definitions of objects or functions at
* file scope shall have internal linkage unless external linkage is required.
*/
void Spi_DWspi_IrqConfig(Spi_HWUnitType HWUnit, Spi_AsyncModeType AsyncMode)
{
    Spi_DWspi_DeviceStateType *pDWspiDev = &Spi_DWspi_aDeviceState[HWUnit];

    /* set the async mode for the HWUnit */
    pDWspiDev->AsyncMode = AsyncMode;

    if (SPI_INTERRUPT_MODE == AsyncMode)
    {
        //dw_spi_irq_setup(pDWspiDev, 1);
    }
    else
    {
        dw_spi_irq_setup(pDWspiDev, 0);
    }
}
#endif /* #if ( (SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2) ) */

/*================================================================================================*/
/**
* @brief   IRQ polling functions.
* @details Configures DMA unit to detect received data via
*		   interrupt or by polling a bit in the RSER register.
*
* @param[in]	 HWUnit		Specifies which DWSPI peripheral is used
*
* @pre	Pre-compile parameter SPI_LEVEL_DELIVERED shall be LEVEL1 or LEVEL2
*
*/
/*================================================================================================*/
#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
void Spi_DWspi_IrqPoll(Spi_HWUnitType HWUnit)
{
    Spi_DWspi_DeviceStateType *pDWspiDev = NULL_PTR;

    pDWspiDev = DWSPI_HWUNIT2DWSPI(HWUnit);

    if (SPI_POLLING_MODE == pDWspiDev->AsyncMode)
    {
        /* Set pool request flag */
        pDWspiDev->u8IsPollRequest = 1u;
    }
}
#endif /* ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2)) */

/*================================================================================================*/
/**
* @brief   This function performs the de-initialization of a specific peripheral unit.
* @details This function de-initializes all configured values
*		   in the MCR register and CTAR registers.
*
* @param[in]	 HWUnit		 Specifies which DWSPI peripheral is used
*
*/
/*================================================================================================*/
void Spi_DWspi_DeInit(Spi_HWUnitType HWUnit)
{
    Spi_DWspi_DeviceStateType *pDWspiDev = NULL_PTR;

    pDWspiDev = DWSPI_HWUNIT2DWSPI(HWUnit);

    //if (dws->dma_ops && dws->dma_ops->dma_exit)
        //dws->dma_ops->dma_exit(dws);

    if (Spi_bInitFlag == (boolean)TRUE) {
        Spi_bInitFlag = (boolean)FALSE;
        dw_spi_shutdown_chip(pDWspiDev);
    }
    dw_spi_set_clkrst((boolean)FALSE);
}

/*================================================================================================*/
/**
* @brief   This function sets the Job's attributes and send all the data through the SPI bus.
* @details This function is in charge to setup the Job attribute,
*		   and to send all data though the SPI Bus.
*
* @param[in]	 pcJobConfig	Specifies the Job for which we will set the
*							 register values
*
* @pre	Pre-compile parameter SPI_LEVEL_DELIVERED shall be LEVEL1 or LEVEL2
*
*/
/*================================================================================================*/
#if ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2))
void Spi_DWspi_JobTransfer(Spi_JobConfigType *pcJobConfig)
{
    Spi_DWspi_DeviceStateType *pDWspiDev = &Spi_DWspi_aDeviceState[pcJobConfig->HWUnit];
    Spi_ChannelType *pcChannelList = pcJobConfig->pcChannelIndexList;
    uint32 job_cs_gpio_index = 0U;
    /* start job notification to assert the non-cs pin,
     when non-cs pin is used as chipselect*/
    if (NULL_PTR != pcJobConfig->pfStartNotification)
    {
        pcJobConfig->pfStartNotification();
    }

    /* initialize starting channel index */
    pDWspiDev->pcCurrentChannelIndexPointer = pcChannelList;
    pDWspiDev->RemainingChannels = pcJobConfig->NumChannels - (Spi_ChannelType) 1u;

    /* memorize the current job */
    pDWspiDev->pcCurrentJob = pcJobConfig;
    pDWspiDev->pcCurrentJob->pJobState->Result = SPI_JOB_PENDING;

    pDWspiDev->bIsEndOfJob = (boolean)FALSE;

    job_cs_gpio_index = pcJobConfig->ExternalDeviceAttrs->u32CsGpioGroup * 32U + pcJobConfig->ExternalDeviceAttrs->u32CsOffset;//PRQA S 1840
    pDWspiDev->u32CsGpio = job_cs_gpio_index;
    /* initialize the transfer parameters for the first channel */
    Spi_DWspi_ChannelTransferFifoInit(pDWspiDev, *pcChannelList);
    (void)dw_spi_transfer_one(pDWspiDev);
}
#endif


/*================================================================================================*/
#if ( (SPI_LEVEL_DELIVERED == LEVEL2) || (SPI_LEVEL_DELIVERED == LEVEL0) )
/**
* @brief   This function performs the synchronous transmission for a sequence.
* @details This function is pre compile time selectable by the
*		   configuration parameter: SPI_LEVEL_DELIVERED. This function is only
*		   relevant for LEVEL 0 and LEVEL 2.
*
* @param[in]	 Sequence	   Specifies the sequence for which we will have
*							   the synchronous transmission
*
* @return Std_ReturnType
* @retval E_OK			  Transmission command has been completed
* @retval E_NOT_OK		  Transmission command has not been accepted
*
* @pre	Pre-compile parameter SPI_LEVEL_DELIVERED shall be LEVEL0 or LEVEL2
*
* @implements Spi_DWspi_SyncTransmit_Activity
*/
Std_ReturnType Spi_DWspi_SyncTransmit(Spi_SequenceType Sequence)
{
    Spi_SequenceConfigType *pcSequenceConfig;
    Spi_JobConfigType *pcJobConfig;
    Spi_DWspi_DeviceStateType *pDWspiDev = NULL_PTR;
    Spi_JobType JobsCount;
    Spi_JobType Job;
    Spi_JobType *pcJobIndexList;
    Std_ReturnType Status = (Std_ReturnType)E_OK;
    Spi_JobStateType *pJobState;

    /* Get sequence configuration */
    /*
    * @violates @ref Spi_DWSPI_c_REF_6 Array indexing shall be the only allowed form of pointer arithmetic.
    */
    pcSequenceConfig = &Spi_pcSpiConfigPtr->pcSequenceConfig[Sequence];
    /* Get the number of jobs in the sequence */
    JobsCount = pcSequenceConfig->NumJobs;

    pcJobIndexList = pcSequenceConfig->pcJobIndexList;
    while (0u < JobsCount)
    {
        /* Get the job id */
        Job = *pcJobIndexList;
        /* Set the job status as pending */
        pJobState = &Spi_aSpiJobState[Job];
        pJobState->Result = SPI_JOB_PENDING;
        /*
        * @violates @ref Spi_DWSPI_c_REF_6 Array indexing shall be the only allowed form of pointer arithmetic.
        */
        pcJobConfig = &Spi_pcSpiConfigPtr->pcJobConfig[Job];

        /* start job notification to assert the non-cs pin,
            when non-cs pin is used as chipselect*/
        //if (NULL_PTR != pcJobConfig->pfStartNotification)
        //{
        //	pcJobConfig->pfStartNotification();
        //}

        pDWspiDev = &Spi_DWspi_aDeviceState[pcJobConfig->HWUnit];
        pDWspiDev->sync_mode = TRUE;

        /* mark HW unit as busy */
        *(pDWspiDev->pStatus) = SPI_BUSY;

        /* retrieve the CTAR setting for the corresponding external device */

        Spi_DWspi_SyncJobTransfer(pcJobConfig);

        pDWspiDev->sync_mode = FALSE;
        /* release the HW unit */
        *(pDWspiDev->pStatus) = SPI_IDLE;

        if (SPI_JOB_OK == pDWspiDev->pcCurrentJob->pJobState->Result)
        {
            /* Job is done set the status as OK */
            pJobState->Result = SPI_JOB_OK;
            /* Perform job EndNotification (if there is one) */
            if (NULL_PTR != pcJobConfig->pfEndNotification)
            {
                pcJobConfig->pfEndNotification();
            }
        }
        else
        {
            /* transmission failed */
            /* set the remaining job status (including the current one) as FAILED */
            do
            {
                /* Set the job status as FAILED */
                Spi_aSpiJobState[*pcJobIndexList].Result = SPI_JOB_FAILED;
                /* Update pointer position for pcJobConfig */
                /*
                * @violates @ref Spi_DWSPI_c_REF_6 Array indexing shall be the only allowed form of pointer arithmetic.
                */
                pcJobConfig = &Spi_pcSpiConfigPtr->pcJobConfig[*pcJobIndexList];
                /* Perform job EndNotification (if there is one) */
                if (NULL_PTR != pcJobConfig->pfEndNotification)
                {
                    pcJobConfig->pfEndNotification();
                }
                /*
                * @violates @ref Spi_DWSPI_c_REF_6 Array indexing shall be
                *		the only allowed form of pointer arithmetic.
                */
                pcJobIndexList++;
                JobsCount--;
            } while (0u < JobsCount);
            JobsCount = 1u;  /* needed to end correctly the outer loop */
            Status = (Std_ReturnType)E_NOT_OK;
        }
        /* iterate to next job in sequence */
        /*
        * @violates @ref Spi_DWSPI_c_REF_6 Array indexing shall be
        *		the only allowed form of pointer arithmetic.
        */
        pcJobIndexList++;
        JobsCount--;
    } /* while (JobsCount > 0u) */

    if ((Std_ReturnType)E_OK != Status)
    {
#if (SPI_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
        /* Call Dem_ReportErrorStatus. */
        if ((uint32)STD_ON == Spi_pcSpiConfigPtr->Spi_E_Hardware_ErrorCfg.state)
        {
            (void)Dem_SetEventStatus((Dem_EventIdType)Spi_pcSpiConfigPtr->Spi_E_Hardware_ErrorCfg.id, DEM_EVENT_STATUS_FAILED);
        }
#endif
    }
    else
    {
#if (SPI_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
        /* Call Dem_ReportErrorStatus. */
        if ((uint32)STD_ON == Spi_pcSpiConfigPtr->Spi_E_Hardware_ErrorCfg.state)
        {
            (void)Dem_SetEventStatus((Dem_EventIdType)Spi_pcSpiConfigPtr->Spi_E_Hardware_ErrorCfg.id, DEM_EVENT_STATUS_PASSED);
        }
#endif
    }
    return Status;
}
#endif /* #if ( (SPI_LEVEL_DELIVERED == LEVEL2) || (SPI_LEVEL_DELIVERED == LEVEL0) ) */

#if ((SPI_CANCEL_API == STD_ON) && (SPI_SLAVE_SUPPORT == STD_ON))
/*================================================================================================*/
/**
* @brief   This function is used to request the cancelation of the given sequence for Slave and stop sequence immediately.
* @details This function is used to request the cancelation of the given sequence for Slave and stop sequence immediately.
*		   - Sync or Async:		  Asynchronous
*
* @param[in]	  Sequence			  Sequence ID
*
* @pre	parameters: (SPI_CANCEL_API == STD_ON) && (SPI_SLAVE_SUPPORT == STD_ON)
*
*/
/*================================================================================================*/
void Spi_DWspi_SlaveCancel(Spi_SequenceType Sequence)
{
    Spi_JobConfigType *pcJobConfig;
    Spi_JobType Job;
    Spi_DWspi_DeviceStateType *pDWspiDev = NULL_PTR;
    Spi_SequenceStateType *pSequenceState;
    Spi_JobType *pcJob;

    /* Set sequence state to Cancel */
    Spi_aSpiSequenceState[Sequence].Result = SPI_SEQ_CANCELLED;

    pSequenceState = &Spi_aSpiSequenceState[Sequence];
    pcJob = pSequenceState->pcCurrentJobIndexPointer;
    Job = *pcJob;
    /*
    * @violates @ref Spi_DWSPI_c_REF_6 Array indexing shall be the only allowed form of pointer arithmetic.
    */
    pcJobConfig = &Spi_pcSpiConfigPtr->pcJobConfig[Job];
    pDWspiDev = &Spi_DWspi_aDeviceState[pcJobConfig->HWUnit];
    if(SPI_SLAVE == pDWspiDev->pcHWUnitConfig->eSpiPhyUnitMode)
    {
        dw_spi_slave_abort(pDWspiDev);

        Spi_JobTransferFinished(pcJobConfig);
    }
}
#endif	/* ((SPI_CANCEL_API == STD_ON) && (SPI_SLAVE_SUPPORT == STD_ON)) */
/*================================================================================================*/
#define SPI_STOP_SEC_CODE
/*
* @violates @ref Spi_DWSPI_c_REF_1 #include statements in a file should only be preceded
*		 by other preprocessor directives or comments.
* @violates @ref Spi_DWSPI_c_REF_2 Precautions shall be taken in order to prevent the contents
*		 of a header file being included twice.
*/
 #include "Spi_MemMap.h"

#ifdef __cplusplus
}
#endif

/** @} */
