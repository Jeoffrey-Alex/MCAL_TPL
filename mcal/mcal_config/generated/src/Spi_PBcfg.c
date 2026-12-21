/*====================================================================================================
*   @file    Spi_PBcfg.c
*   @implements Spi_PBcfg.c_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Spi - Post-Build(PB) configuration file code template.
*   @details Code template for Post-Build(PB) configuration file generation.
*
*   @addtogroup [SPI_MODULE]
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : SPI
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/
#ifdef __cplusplus
extern "C"
{
#endif


/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

#include "Spi.h"

#if (SPI_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
#include "Dem.h"
#endif /* SPI_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF */

#if (SPI_PRECOMPILE_SUPPORT != STD_ON)
/*==================================================================================================
*                                    SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define SPI_MODULE_ID_PBCFG_C                        83
#define SPI_VENDOR_ID_PBCFG_C                        212
#define SPI_AR_RELEASE_MAJOR_VERSION_PBCFG_C         4
#define SPI_AR_RELEASE_MINOR_VERSION_PBCFG_C         4
#define SPI_AR_RELEASE_REVISION_VERSION_PBCFG_C      0
#define SPI_SW_MAJOR_VERSION_PBCFG_C                 1
#define SPI_SW_MINOR_VERSION_PBCFG_C                 0
#define SPI_SW_PATCH_VERSION_PBCFG_C                 7

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/* Check if current file and SPI header file are of the same vendor */
#if (SPI_VENDOR_ID_PBCFG_C != SPI_VENDOR_ID)
    #error "Spi_PBCfg.c and Spi.h have different vendor ids"
#endif
/* Check if current file and SPI header file are of the same module */
#if (SPI_MODULE_ID_PBCFG_C != SPI_MODULE_ID)
    #error "Spi_PBCfg.c and Spi.h have different module ids"
#endif
/* Check if current file and SPI header file are of the same Autosar version */
#if ((SPI_AR_RELEASE_MAJOR_VERSION_PBCFG_C    != SPI_AR_RELEASE_MAJOR_VERSION) || \
     (SPI_AR_RELEASE_MINOR_VERSION_PBCFG_C    != SPI_AR_RELEASE_MINOR_VERSION) || \
     (SPI_AR_RELEASE_REVISION_VERSION_PBCFG_C != SPI_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Spi_PBCfg.c and Spi.h are different"
#endif
/* Check if current file and SPI header file are of the same Software version */
#if ((SPI_SW_MAJOR_VERSION_PBCFG_C != SPI_SW_MAJOR_VERSION) || \
     (SPI_SW_MINOR_VERSION_PBCFG_C != SPI_SW_MINOR_VERSION) || \
     (SPI_SW_PATCH_VERSION_PBCFG_C != SPI_SW_PATCH_VERSION))
    #error "Software Version Numbers of Spi_PBCfg.c and Spi.h are different"
#endif
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
#if (SPI_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
/* Check if current file and Dem.h file are of the same Autosar version */
#if ((SPI_AR_RELEASE_MAJOR_VERSION_PBCFG_C    != DEM_AR_RELEASE_MAJOR_VERSION) || \
     (SPI_AR_RELEASE_MINOR_VERSION_PBCFG_C    != DEM_AR_RELEASE_MINOR_VERSION) || \
     (SPI_AR_RELEASE_REVISION_VERSION_PBCFG_C != DEM_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Spi_PBCfg.c and Dem.h are different"
#endif
#endif /* SPI_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF */
#endif

/*==================================================================================================
*                         LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/


/*==================================================================================================
*                                  LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/
#define SPI_START_SEC_CODE
/*
* @violates @ref Spi_PBcfg_c_REF_1 #include statements in a file should only be preceded
*        by other preprocessor directives or comments.
* @violates @ref Spi_PBcfg_c_REF_2 Precautions shall be taken in order to prevent the contents
*        of a header file being included twice.
*/
 #include "Spi_MemMap.h"


/* Job start Notifications */
/*
* @violates @ref Spi_PBcfg_c_REF_8 An external object or function shall be declared in one and only one file.
*/
extern void M_SpiJob1StartCB(void); /* start job Notification for Job 'SpiJob_1_M' */
/*
* @violates @ref Spi_PBcfg_c_REF_8 An external object or function shall be declared in one and only one file.
*/
extern void SPI_TJA1145_Byte_Job_Write_Start(void); /* start job Notification for Job 'SpiJob_CanTrcv_Byte_W' */
/*
* @violates @ref Spi_PBcfg_c_REF_8 An external object or function shall be declared in one and only one file.
*/
extern void SPI_TJA1145_Byte_Job_Read_Start(void); /* start job Notification for Job 'SpiJob_CanTrcv_Byte_R' */
/*
* @violates @ref Spi_PBcfg_c_REF_8 An external object or function shall be declared in one and only one file.
*/
extern void SPI_TJA1145_Block_Job_RW_Start(void); /* start job Notification for Job 'SpiJob_CanTrcv_Block_RW' */

/* Job End Notifications */
/*
* @violates @ref Spi_PBcfg_c_REF_8 An external object or function shall be declared in one and only one file.
*/
extern void IpcRpmsgSpiIrq(void); /* End Notification for Job 'SpiJob_0_S' */
/*
* @violates @ref Spi_PBcfg_c_REF_8 An external object or function shall be declared in one and only one file.
*/
extern void M_SpiJob1EndCB(void); /* End Notification for Job 'SpiJob_1_M' */
/*
* @violates @ref Spi_PBcfg_c_REF_8 An external object or function shall be declared in one and only one file.
*/
extern void SPI_TJA1145_Byte_Job_Write_End(void); /* End Notification for Job 'SpiJob_CanTrcv_Byte_W' */
/*
* @violates @ref Spi_PBcfg_c_REF_8 An external object or function shall be declared in one and only one file.
*/
extern void SPI_TJA1145_Byte_Job_Read_End(void); /* End Notification for Job 'SpiJob_CanTrcv_Byte_R' */
/*
* @violates @ref Spi_PBcfg_c_REF_8 An external object or function shall be declared in one and only one file.
*/
extern void SPI_TJA1145_Block_Job_RW_End(void); /* End Notification for Job 'SpiJob_CanTrcv_Block_RW' */

/* Sequence End Notifications */

/*
* @violates @ref Spi_PBcfg_c_REF_8 An external object or function shall be declared in one and only one file.
*/
extern void mySpiSeq1EndCB(void); /* End Notification for Sequence 'SpiSequence_1_M' */

/*
* @violates @ref Spi_PBcfg_c_REF_8 An external object or function shall be declared in one and only one file.
*/
extern void SPI_TJA1145_Block_Seq_RW_End(void); /* End Notification for Sequence 'SpiSequence_TJA1145_Block_RW' */


#define SPI_STOP_SEC_CODE
/*
* @violates @ref Spi_PBcfg_c_REF_1 #include statements in a file should only be preceded
*        by other preprocessor directives or comments.
* @violates @ref Spi_PBcfg_c_REF_2 Precautions shall be taken in order to prevent the contents
*        of a header file being included twice.
*/
 #include "Spi_MemMap.h"

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
#if ((SPI_DMA_USED == STD_ON) && \
    ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2)))
    /*
    * @violates @ref Spi_PBcfg_c_REF_3 The compiler/linker shall be checked to ensure that 31 character
    * signifiance and case sensitivity are supported for external identifiers.
    */
    #define SPI_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
#else
    #define SPI_START_SEC_VAR_NO_INIT_UNSPECIFIED
#endif /* ((SPI_DMA_USED == STD_ON) && ((SPI_LEVEL_DELIVERED == LEVEL1) ||
        (SPI_LEVEL_DELIVERED == LEVEL2))) */

/*
* @violates @ref Spi_PBcfg_c_REF_1 #include statements in a file should only be preceded
*        by other preprocessor directives or comments.
* @violates @ref Spi_PBcfg_c_REF_2 Precautions shall be taken in order to prevent the contents
*        of a header file being included twice.
*/

 #include "Spi_MemMap.h"


/*  Buffers Descriptors for EB Channels */

static Spi_BufferDescriptorType Buffer_PBSpiChannel_S_0;

/* Allocate Buffers for IB Channels */

static Spi_BufferDescriptorType Buffer_PBSpiChannel_M_1;

/* Allocate Buffers for IB Channels */

static Spi_BufferDescriptorType Buffer_PBSpiChannel_CanTrcv_Byte_W;

/* Allocate Buffers for IB Channels */

static Spi_BufferDescriptorType Buffer_PBSpiChannel_CanTrcv_Byte_R;

/* Allocate Buffers for IB Channels */

static Spi_BufferDescriptorType Buffer_PBSpiChannel_CanTrcv_Block_RW1;

/* Allocate Buffers for IB Channels */

static Spi_BufferDescriptorType Buffer_PBSpiChannel_CanTrcv_Block_RW2;

/* Allocate Buffers for IB Channels */


#if ((SPI_DMA_USED == STD_ON) && \
    ((SPI_LEVEL_DELIVERED == LEVEL1) || (SPI_LEVEL_DELIVERED == LEVEL2)))
    /*
    * @violates @ref Spi_PBcfg_c_REF_3 The compiler/linker shall be checked to ensure that 31 character
    * signifiance and case sensitivity are supported for external identifiers.
    */
    #define SPI_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
#else
    #define SPI_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#endif /* ((SPI_DMA_USED == STD_ON) && ((SPI_LEVEL_DELIVERED == LEVEL1) ||
        (SPI_LEVEL_DELIVERED == LEVEL2))) */

/*
* @violates @ref Spi_PBcfg_c_REF_1 #include statements in a file should only be preceded
*        by other preprocessor directives or comments.
* @violates @ref Spi_PBcfg_c_REF_2 Precautions shall be taken in order to prevent the contents
*        of a header file being included twice.
*/
 #include "Spi_MemMap.h"

#define SPI_START_SEC_VAR_INIT_UNSPECIFIED
/*
* @violates @ref Spi_PBcfg_c_REF_1 #include statements in a file should only be preceded
*        by other preprocessor directives or comments.
* @violates @ref Spi_PBcfg_c_REF_2 Precautions shall be taken in order to prevent the contents
*        of a header file being included twice.
*/
 #include "Spi_MemMap.h"



/* Buffers Descriptors for IB Channels */








#define SPI_STOP_SEC_VAR_INIT_UNSPECIFIED
/*
* @violates @ref Spi_PBcfg_c_REF_1 #include statements in a file should only be preceded
*        by other preprocessor directives or comments.
* @violates @ref Spi_PBcfg_c_REF_2 Precautions shall be taken in order to prevent the contents
*        of a header file being included twice.
*/
 #include "Spi_MemMap.h"
 /*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/
#define SPI_START_SEC_CONFIG_DATA_UNSPECIFIED
/*
* @violates @ref Spi_PBcfg_c_REF_1 #include statements in a file should only be preceded
*        by other preprocessor directives or comments.
* @violates @ref Spi_PBcfg_c_REF_2 Precautions shall be taken in order to prevent the contents
*        of a header file being included twice.
*/
 #include "Spi_MemMap.h"




/* SpiChannelConfig_PB0 Channel Configuration of Spi*/
static Spi_ChannelConfigType SpiChannelConfig_PB0[6] =
{
    {
        /* SpiChannel_S_0*/
        EB,  /* IB OR EB */
        (uint32)0U,  /* default data */
        4096U,  /* data buf length */
        &Buffer_PBSpiChannel_S_0,  /* data buf pointer */
        &Spi_aSpiChannelState[0]
    },
    {
        /* SpiChannel_M_1*/
        EB,  /* IB OR EB */
        (uint32)0U,  /* default data */
        4096U,  /* data buf length */
        &Buffer_PBSpiChannel_M_1,  /* data buf pointer */
        &Spi_aSpiChannelState[1]
    },
    {
        /* SpiChannel_CanTrcv_Byte_W*/
        EB,  /* IB OR EB */
        (uint32)0U,  /* default data */
        8U,  /* data buf length */
        &Buffer_PBSpiChannel_CanTrcv_Byte_W,  /* data buf pointer */
        &Spi_aSpiChannelState[2]
    },
    {
        /* SpiChannel_CanTrcv_Byte_R*/
        EB,  /* IB OR EB */
        (uint32)0U,  /* default data */
        8U,  /* data buf length */
        &Buffer_PBSpiChannel_CanTrcv_Byte_R,  /* data buf pointer */
        &Spi_aSpiChannelState[3]
    },
    {
        /* SpiChannel_CanTrcv_Block_RW1*/
        EB,  /* IB OR EB */
        (uint32)0U,  /* default data */
        8U,  /* data buf length */
        &Buffer_PBSpiChannel_CanTrcv_Block_RW1,  /* data buf pointer */
        &Spi_aSpiChannelState[4]
    },
    {
        /* SpiChannel_CanTrcv_Block_RW2*/
        EB,  /* IB OR EB */
        (uint32)0U,  /* default data */
        8U,  /* data buf length */
        &Buffer_PBSpiChannel_CanTrcv_Block_RW2,  /* data buf pointer */
        &Spi_aSpiChannelState[5]
    }

};



/* Channel to Job Assignment */

static Spi_ChannelType SpiJob_0_S_ChannelAssignment_PB[1] = {SpiConf_SpiChannel_SpiChannel_S_0};
static Spi_ChannelType SpiJob_1_M_ChannelAssignment_PB[1] = {SpiConf_SpiChannel_SpiChannel_M_1};
static Spi_ChannelType SpiJob_CanTrcv_Byte_W_ChannelAssignment_PB[1] = {SpiConf_SpiChannel_SpiChannel_CanTrcv_Byte_W};
static Spi_ChannelType SpiJob_CanTrcv_Byte_R_ChannelAssignment_PB[1] = {SpiConf_SpiChannel_SpiChannel_CanTrcv_Byte_R};
static Spi_ChannelType SpiJob_CanTrcv_Block_RW_ChannelAssignment_PB[2] = {SpiConf_SpiChannel_SpiChannel_CanTrcv_Block_RW1,SpiConf_SpiChannel_SpiChannel_CanTrcv_Block_RW2};



/* External Device Attribute Configuration of Spi */
static Spi_Ipw_DeviceAttributesConfigType DspiDeviceAttributesConfig[2] =
{
    {  /* SpiExternalDevice_TJA1145 */
        (boolean)(TRUE), /* Chip Select Via GPIO */
        (uint32)SPI_CSPOLARITY_LOW, /* Chip select polarity */
        1u,  /* spi cs gpio group */
        24u,  /* spi cs gpio offset */
        0u,  /* spi clk idle level */
        1u,  /* spi data shift edge */
        1000000u  /* spi user rate */
    },
    {  /* SpiExternalDevice_1 */
        (boolean)(FALSE), /* spi slave mode none CS select pin */
        (uint32)SPI_CSPOLARITY_LOW, /* Chip select polarity */
        0u,  /* spi slave mode none cs gpio group */
        0u,  /* spi slave mode none cs gpio offset */
        0u,  /* spi clk idle level */
        0u,  /* spi data shift edge */
        25000000u  /* spi user rate */
    }
};



/* SpiJobConfig_PB0 Job Configuration of Spi*/
static Spi_JobConfigType SpiJobConfig_PB0[5] =
{
    {
        /* SpiJob_0_S */
        (Spi_ChannelType)1u,
        SpiJob_0_S_ChannelAssignment_PB, /* List of Channels */
        &IpcRpmsgSpiIrq, /* End Notification */
        NULL_PTR, /* Start Notification */
        (sint8)0, /* Priority */
        &Spi_aSpiJobState[0], /* JobState instance */
        CSIB1, /* HWUnit index */
        SPIPhy5_OFFSET,  /* SPI device Phy unit offset */
        SPI_SpiExternalDevice_1, /* External Device Settings */
        &DspiDeviceAttributesConfig[1]
    },
    {
        /* SpiJob_1_M */
        (Spi_ChannelType)1u,
        SpiJob_1_M_ChannelAssignment_PB, /* List of Channels */
        &M_SpiJob1EndCB, /* End Notification */
        &M_SpiJob1StartCB, /* Start Notification */
        (sint8)0, /* Priority */
        &Spi_aSpiJobState[1], /* JobState instance */
        CSIB0, /* HWUnit index */
        SPIPhy0_OFFSET,  /* SPI device Phy unit offset */
        SPI_SpiExternalDevice_TJA1145, /* External Device Settings */
        &DspiDeviceAttributesConfig[0]
    },
    {
        /* SpiJob_CanTrcv_Byte_W */
        (Spi_ChannelType)1u,
        SpiJob_CanTrcv_Byte_W_ChannelAssignment_PB, /* List of Channels */
        &SPI_TJA1145_Byte_Job_Write_End, /* End Notification */
        &SPI_TJA1145_Byte_Job_Write_Start, /* Start Notification */
        (sint8)0, /* Priority */
        &Spi_aSpiJobState[2], /* JobState instance */
        CSIB0, /* HWUnit index */
        SPIPhy0_OFFSET,  /* SPI device Phy unit offset */
        SPI_SpiExternalDevice_TJA1145, /* External Device Settings */
        &DspiDeviceAttributesConfig[0]
    },
    {
        /* SpiJob_CanTrcv_Byte_R */
        (Spi_ChannelType)1u,
        SpiJob_CanTrcv_Byte_R_ChannelAssignment_PB, /* List of Channels */
        &SPI_TJA1145_Byte_Job_Read_End, /* End Notification */
        &SPI_TJA1145_Byte_Job_Read_Start, /* Start Notification */
        (sint8)0, /* Priority */
        &Spi_aSpiJobState[3], /* JobState instance */
        CSIB0, /* HWUnit index */
        SPIPhy0_OFFSET,  /* SPI device Phy unit offset */
        SPI_SpiExternalDevice_TJA1145, /* External Device Settings */
        &DspiDeviceAttributesConfig[0]
    },
    {
        /* SpiJob_CanTrcv_Block_RW */
        (Spi_ChannelType)2u,
        SpiJob_CanTrcv_Block_RW_ChannelAssignment_PB, /* List of Channels */
        &SPI_TJA1145_Block_Job_RW_End, /* End Notification */
        &SPI_TJA1145_Block_Job_RW_Start, /* Start Notification */
        (sint8)0, /* Priority */
        &Spi_aSpiJobState[4], /* JobState instance */
        CSIB0, /* HWUnit index */
        SPIPhy0_OFFSET,  /* SPI device Phy unit offset */
        SPI_SpiExternalDevice_TJA1145, /* External Device Settings */
        &DspiDeviceAttributesConfig[0]
    }

};



/* Job to Sequence Assignment */
static Spi_JobType SpiSequence_0_S_JobAssignment_PB[1] = {SpiConf_SpiJob_SpiJob_0_S};
static Spi_JobType SpiSequence_1_M_JobAssignment_PB[1] = {SpiConf_SpiJob_SpiJob_1_M};
static Spi_JobType SpiSequence_TJA1145_Byte_Write_JobAssignment_PB[1] = {SpiConf_SpiJob_SpiJob_CanTrcv_Byte_W};
static Spi_JobType SpiSequence_TJA1145_Byte_Read_JobAssignment_PB[1] = {SpiConf_SpiJob_SpiJob_CanTrcv_Byte_R};
static Spi_JobType SpiSequence_TJA1145_Block_RW_JobAssignment_PB[1] = {SpiConf_SpiJob_SpiJob_CanTrcv_Block_RW};



/* SpiSequenceConfig_PB0 Sequence Configuration of Spi*/
static Spi_SequenceConfigType SpiSequenceConfig_PB0[5] =
{
    {  /* SpiSequence_0_S */
        (Spi_JobType)1u,
        SpiSequence_0_S_JobAssignment_PB, /* List of Jobs */
        NULL_PTR, /* End Notification */
        (uint8)FALSE /* Interruptible */
    },
    {  /* SpiSequence_1_M */
        (Spi_JobType)1u,
        SpiSequence_1_M_JobAssignment_PB, /* List of Jobs */
        &mySpiSeq1EndCB, /* End Notification */
        (uint8)FALSE /* Interruptible */
    },
    {  /* SpiSequence_TJA1145_Byte_Write */
        (Spi_JobType)1u,
        SpiSequence_TJA1145_Byte_Write_JobAssignment_PB, /* List of Jobs */
        NULL_PTR, /* End Notification */
        (uint8)FALSE /* Interruptible */
    },
    {  /* SpiSequence_TJA1145_Byte_Read */
        (Spi_JobType)1u,
        SpiSequence_TJA1145_Byte_Read_JobAssignment_PB, /* List of Jobs */
        NULL_PTR, /* End Notification */
        (uint8)FALSE /* Interruptible */
    },
    {  /* SpiSequence_TJA1145_Block_RW */
        (Spi_JobType)1u,
        SpiSequence_TJA1145_Block_RW_JobAssignment_PB, /* List of Jobs */
        &SPI_TJA1145_Block_Seq_RW_End, /* End Notification */
        (uint8)FALSE /* Interruptible */
    }

};



/* DspiChannelAttributesConfig_PB0 Channel Attribute Configuration of Spi*/
static Spi_Ipw_ChannelAttributesConfigType DspiChannelAttributesConfig_PB0[6] =
{
    {
        8,  /* per word bits */
        (boolean)TRUE,  /* MSB */
        (boolean)FALSE  /* Flip mode */
    },
    {
        8,  /* per word bits */
        (boolean)TRUE,  /* MSB */
        (boolean)FALSE  /* Flip mode */
    },
    {
        8,  /* per word bits */
        (boolean)TRUE,  /* MSB */
        (boolean)FALSE  /* Flip mode */
    },
    {
        8,  /* per word bits */
        (boolean)TRUE,  /* MSB */
        (boolean)FALSE  /* Flip mode */
    },
    {
        8,  /* per word bits */
        (boolean)TRUE,  /* MSB */
        (boolean)FALSE  /* Flip mode */
    },
    {
        8,  /* per word bits */
        (boolean)TRUE,  /* MSB */
        (boolean)FALSE  /* Flip mode */
    }

};



/* SpiAttributesConfig_PB0 Attribute Configuration of MODULE-CONFIGURATION */
static Spi_Ipw_AttributesConfigType SpiAttributesConfig_PB0 =
{
    DspiChannelAttributesConfig_PB0,
    DspiDeviceAttributesConfig
};



/* Array of DSPI Unit configurations */
static Spi_HWUnitConfigType HWUnitConfig_PB[SPI_MAX_HWUNIT] =
{
    /* SPI base offset --- SPI mode --- DMA enable --- For IPC -- LoopBackMode enable */
    {SPIPhy0_OFFSET, (Spi_ModeType)SPI_MASTER, (boolean)FALSE, (boolean)FALSE,(boolean)FALSE},
    {SPIPhy5_OFFSET, (Spi_ModeType)SPI_SLAVE, (boolean)FALSE, (boolean)TRUE,(boolean)FALSE}
};

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/


/* MODULE-CONFIGURATION Configuration */
const Spi_ConfigType Spi_PBCfgVariantPredefined =
{
    2u,
    5u,
    4u,
    4u,
    SpiChannelConfig_PB0,
    SpiJobConfig_PB0,
    SpiSequenceConfig_PB0,
    &SpiAttributesConfig_PB0,
    HWUnitConfig_PB
#if (SPI_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
    /**
    * @brief   DEM error parameters
    */
    ,{ (uint32)STD_OFF, (uint32)0U} /* SPI_E_HARDWARE_ERROR parameters*/
#endif /* SPI_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF */
};


#define SPI_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/*
* @violates @ref Spi_PBcfg_c_REF_1 #include statements in a file should only be preceded
*        by other preprocessor directives or comments.
* @violates @ref Spi_PBcfg_c_REF_2 Precautions shall be taken in order to prevent the contents
*        of a header file being included twice.
*/
 #include "Spi_MemMap.h"

#endif /* SPI_PRECOMPILE_SUPPORT != STD_ON */

#ifdef __cplusplus
}
#endif
/** @} */
