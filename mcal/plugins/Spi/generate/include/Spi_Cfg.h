/*====================================================================================================*/
/**
*   @file    Spi_Cfg.h
*   @implements Spi_Cfg.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Spi - Spi configuration header file.
*   @details This file is the header containing all the necessary information for SPI
*            module configuration(s).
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
[!CODE!][!//

#ifndef SPI_CFG_H
#define SPI_CFG_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
* 4) user callback header files
==================================================================================================*/
[!NOCODE!][!//
[!INCLUDE "Spi.m"!][!//
[!ENDNOCODE!][!//
#include "Std_Types.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define SPI_MODULE_ID_CFG                       83
#define SPI_VENDOR_ID_CFG                       212
#define SPI_AR_RELEASE_MAJOR_VERSION_CFG        4
#define SPI_AR_RELEASE_MINOR_VERSION_CFG        4
#define SPI_AR_RELEASE_REVISION_VERSION_CFG     0
#define SPI_SW_MAJOR_VERSION_CFG                1
#define SPI_SW_MINOR_VERSION_CFG                0
#define SPI_SW_PATCH_VERSION_CFG                7

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    /* Check if header file and Std_Types.h file are of the same Autosar version */
    #if ((SPI_AR_RELEASE_MAJOR_VERSION_CFG != STD_AR_RELEASE_MAJOR_VERSION) || \
         (SPI_AR_RELEASE_MINOR_VERSION_CFG != STD_AR_RELEASE_MINOR_VERSION)    \
        )
        #error "AutoSar Version Numbers of Spi_Cfg.h and Std_Types.h are different"
    #endif
#endif
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/
[!NOCODE!][!//
[!//Check repeat of Job, Seq, External device
[!CALL "Spi_CheckRepeatOfJobSeqExternalDevice"!][!//
[!ENDNOCODE!][!//

[!NOCODE!][!//
[!CALL "Spi_CheckNumberOfSequenceJobChannel"!][!//
[!ENDNOCODE!][!//

[!NOCODE!][!//
    [!SELECT "node:ref(SpiGeneral/SpiClkSrcRef)"!][!//
    [!VAR "CoreFrequency" = "McuClockReferencePointFrequency"!][!//
    [!ENDSELECT!]
[!ENDNOCODE!][!//
#define SPI_CLK_SEL_HZ       ((uint32)([!"num:i($CoreFrequency)"!]))
/**
* @brief Switches the Development Error functionality ON or OFF.
* @details Switches the Development Error Detection and Notification ON or OFF.
* @implements SPI_DEV_ERROR_DETECT_define
*/
#define SPI_DEV_ERROR_DETECT           ([!IF "SpiGeneral/SpiDevErrorDetect"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief Switches the Version Information API functionality ON or OFF.
* @details Switches the Spi_GetVersionInfo function ON or OFF.
*/
#define SPI_VERSION_INFO_API           ([!IF "SpiGeneral/SpiVersionInfoApi"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief Switches the Interruptible Sequences handling functionality ON or OFF.
* @details This parameter depends on SPI_LEVEL_DELIVERED value.
*        It is only used for SPI_LEVEL_DELIVERED configured to 1 or 2.
* @implements SPI_INTERRUPTIBLE_SEQ_ALLOWED_define
*/
#define SPI_INTERRUPTIBLE_SEQ_ALLOWED  ([!IF "SpiGeneral/SpiInterruptibleSeqAllowed"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief Switches the Spi_GetHWUnitStatus function ON or OFF.
* @details Switches the Spi_GetHWUnitStatus function ON or OFF.
* @implements SPI_HW_STATUS_API_define
*/
#define SPI_HW_STATUS_API          ([!IF "SpiGeneral/SpiHwStatusApi"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/**
* @brief Switches the Spi_Cancel function ON or OFF.
* @details Switches the Spi_Cancel function ON or OFF. (see chapter 8.3.13)
* @implements SPI_CANCEL_API_define
*/
#define SPI_CANCEL_API             ([!IF "SpiGeneral/SpiCancelApi"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/* Only Internal Buffers are allowed in Handler Driver.*/
#define USAGE0                          0x00u

/* Only External Buffers are allowed in Handler Driver.*/
#define USAGE1                          0x01u

/* Both Buffer types are allowd in Handler Driver. */
#define USAGE2                          0x02u

/**
* @brief Selects the SPI Handler Driver Channel Buffers usage allowed and delivered.
* @details Selects the SPI Handler Driver Channel Buffers usage allowed and delivered.
*        (see chapter 7.2.1)
* @implements SPI_CHANNEL_BUFFERS_ALLOWED_define
*/
#define SPI_CHANNEL_BUFFERS_ALLOWED    (USAGE[!"SpiGeneral/SpiChannelBuffersAllowed"!])

/* The LEVEL 0 Simple Synchronous SPI Handler Driver functionalities are selected.*/
#define LEVEL0                          0x00u

/* The LEVEL 1 Basic Asynchronous SPI Handler Driver functionalities are selected.*/
#define LEVEL1                          0x01u

/* The LEVEL 2 Enhanced SPI Handler Driver functionalities are selected. */
#define LEVEL2                          0x02u

/**
* @brief Selects the SPI Handler Driver level of scalable functionality.
* @details Selects the SPI Handler Driver level of scalable functionality that
* is available and delivered. (see chapter 7.1)
* @implements SPI_LEVEL_DELIVERED_define
*/
#define SPI_LEVEL_DELIVERED            (LEVEL[!"SpiGeneral/SpiLevelDelivered"!])

/* Loop back mode set */

[!VAR "LoopbackSupport" = "0"!][!//
[!LOOP "SpiDriver/SpiPhyUnit/*"!][!//
    [!IF "SpiEnableLoopback = 'true'"!][!//
    [!VAR "LoopbackSupport" = "1"!]
#define [!"name(.)"!]_LOOPBACK_MODE 		(STD_ON)
    [!ELSE!]
#define [!"name(.)"!]_LOOPBACK_MODE 		(STD_OFF)
    [!ENDIF!][!//
[!ENDLOOP!][!//

#define SPI_LOOPBACK_MODE [!WS "1"!][!IF "$LoopbackSupport = 1"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!][!CR!]

/* SPI IPC mode set */
[!LOOP "SpiDriver/SpiPhyUnit/*"!][!//
[!IF "SpiEnableForIpc = 'true'"!][!//
#define [!"SpiPhyUnitIndex"!]_IPC_MODE    (STD_ON)
[!ENDIF!][!//
[!ENDLOOP!][!//
/**
* @brief Defines the maximum number of supported channels.
* @details Defines the maximum number of supported channels
*     for all the driver configurations.
*/
[!NOCODE!][!//
[!VAR "OuterLoopCounter" = "0"!][!//
[!VAR "InnerLoopCounter" = "0"!][!//
[!ENDNOCODE!][!//
[!LOOP "SpiDriver/SpiChannel/*"!][!//
[!CALL "Spi_CheckChannelAttributes"!][!//
[!IF "$Matchcounter = 1"!][!//
/*
* @violates @ref Spi_Cfg_h_REF_4 The compiler/linker shall be checked to
* ensure that 31 character signifiance and case sensitivity are supported for
* external identifiers.
*/
#define SpiConf_SpiChannel_[!"name(.)"!]    ((Spi_ChannelType)[!"SpiChannelId"!])
[!ENDIF!][!//
[!ENDLOOP!][!//
#define SPI_MAX_CHANNEL  ([!"num:i($SpiMaxChannelsCount)"!]u)

/**
* @brief Total number of Jobs configured.
* @details Defines the maximum number of supported jobs
*     for all the driver configurations.
*/
[!LOOP "SpiDriver/SpiJob/*"!][!//
[!LOOP "SpiChannelList/*"!][!//
[!SELECT "node:ref(SpiChannelAssignment)"!][!//
[!IF "node:value(SpiDataWidth) = 32"!][!//
#define SPI_SUPPORT_32BITS (STD_ON)
[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDLOOP!][!//
/*
* @violates @ref Spi_Cfg_h_REF_4 The compiler/linker shall be checked to
* ensure that 31 character signifiance and case sensitivity are supported for
* external identifiers.
*/
#define SpiConf_SpiJob_[!"name(.)"!]   ((Spi_JobType)[!"SpiJobId"!])
[!ENDLOOP!][!//
#define SPI_MAX_JOB     ([!"num:i($SpiMaxJobsCount)"!]u)

/**
* @brief Total number of Sequences configured.
* @details Defines the maximum number of supported sequences
*     for all the driver configurations.
*/
[!LOOP "SpiDriver/SpiSequence/*"!][!//
/*
* @violates @ref Spi_Cfg_h_REF_4 The compiler/linker shall be checked to
* ensure that 31 character signifiance and case sensitivity are supported for
* external identifiers.
*/
#define SpiConf_SpiSequence_[!"name(.)"!]   ((Spi_SequenceType)[!"SpiSequenceId"!])
[!ENDLOOP!][!//
#define SPI_MAX_SEQUENCE  ([!"num:i($SpiMaxSequencesCount)"!]u)


/**
* @brief Defines the peripherals used throughout the configuration(s).
* @details Defines the peripherals used throughout the configuration(s).
*/
[!LOOP "SpiDriver/SpiPhyUnit/*"!][!//
#define CSIB[!"@index"!]  ((uint8)[!"@index"!]u)
[!ENDLOOP!][!//
#define SPI_MAX_HWUNIT   ([!"num:i(count(SpiDriver/SpiPhyUnit/*))"!]u)

/**
* @brief Physical HWUnits definition - as from resource manager.
* @details Physical HWUnits definition - as from resource manager.
*/
[!VAR "SPI_0_Counter" = "0"!][!//
[!VAR "SPI_1_Counter" = "0"!][!//
[!VAR "SPI_2_Counter" = "0"!][!//
[!VAR "SPI_3_Counter" = "0"!][!//
[!VAR "SPI_4_Counter" = "0"!][!//
[!VAR "SPI_5_Counter" = "0"!][!//
[!VAR "SPI_DMA_Cfg" = "0"!][!//

[!VAR "DSPI_SLAVE_FLAG" = "0"!][!//
[!LOOP "SpiDriver/SpiPhyUnit/*"!][!//
[!IF "SpiPhyUnitIndex = 'SPIPhy0'"!][!//
[!VAR "SPI_0_Counter" = "$SPI_0_Counter + 1"!][!//
#define SPI_0_HWUNIT   (CSIB[!"@index"!])
[!ENDIF!][!//
[!IF "SpiPhyUnitIndex = 'SPIPhy1'"!][!//
[!VAR "SPI_1_Counter" = "$SPI_1_Counter + 1"!][!//
#define SPI_1_HWUNIT   (CSIB[!"@index"!])
[!ENDIF!][!//
[!IF "SpiPhyUnitIndex = 'SPIPhy2'"!][!//
[!VAR "SPI_2_Counter" = "$SPI_2_Counter + 1"!][!//
#define SPI_2_HWUNIT   (CSIB[!"@index"!])
[!ENDIF!][!//
[!IF "SpiPhyUnitIndex = 'SPIPhy3'"!][!//
[!VAR "SPI_3_Counter" = "$SPI_3_Counter + 1"!][!//
#define SPI_3_HWUNIT   (CSIB[!"@index"!])
[!ENDIF!][!//
[!IF "SpiPhyUnitIndex = 'SPIPhy4'"!][!//
[!VAR "SPI_4_Counter" = "$SPI_4_Counter + 1"!][!//
#define SPI_4_HWUNIT   (CSIB[!"@index"!])
[!ENDIF!][!//
[!IF "SpiPhyUnitIndex = 'SPIPhy5'"!][!//
[!VAR "DSPI_SLAVE_FLAG" = "1"!][!//
[!VAR "SPI_5_Counter" = "$SPI_5_Counter + 1"!][!//
#define SPI_5_HWUNIT   (CSIB[!"@index"!])
[!ENDIF!][!//
[!IF "SpiEnableHwDma = 'true'"!][!//
[!VAR "SPI_DMA_Cfg" = "$SPI_DMA_Cfg + 1"!][!//
[!IF "SpiLevelDelivered = '0'"!][!//
[!ERROR "SpiEnableHwDma error: Please config SpiLevelDelivered as 1 or 2."!]
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//

/**
* @brief Physical HWUnits enabled/disabled
* @details Physical HWUnits enabled/disabled
*/
#define SPI_0_ENABLED  ([!IF "$SPI_0_Counter = 1"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!])
#define SPI_1_ENABLED  ([!IF "$SPI_1_Counter = 1"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!])
#define SPI_2_ENABLED  ([!IF "$SPI_2_Counter = 1"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!])
#define SPI_3_ENABLED  ([!IF "$SPI_3_Counter = 1"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!])
#define SPI_4_ENABLED  ([!IF "$SPI_4_Counter = 1"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!])
#define SPI_5_ENABLED  ([!IF "$SPI_5_Counter = 1"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!])

#define SPI_SLAVE_SUPPORT  ([!IF "$DSPI_SLAVE_FLAG = 1"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!])

[!IF "$SPI_0_Counter = 1"!][!//
#define SPIPhy0_OFFSET  0u
[!ENDIF!][!//
[!IF "$SPI_1_Counter = 1"!][!//
#define SPIPhy1_OFFSET  1u
[!ENDIF!][!//
[!IF "$SPI_2_Counter = 1"!][!//
#define SPIPhy2_OFFSET  2u
[!ENDIF!][!//
[!IF "$SPI_3_Counter = 1"!][!//
#define SPIPhy3_OFFSET  3u
[!ENDIF!][!//
[!IF "$SPI_4_Counter = 1"!][!//
#define SPIPhy4_OFFSET  4u
[!ENDIF!][!//
[!IF "$SPI_5_Counter = 1"!][!//
#define SPIPhy5_OFFSET  5u
[!ENDIF!][!//

[!IF "$SPI_DMA_Cfg != 0"!][!//
#define SPI_DMA_USED   (STD_ON)
[!ELSE!][!//
#define SPI_DMA_USED   (STD_OFF)
[!ENDIF!][!//

#define SPI_FIFO_SIZE   ((uint8)32u)

#define SPI_NUMBER_OF_UNITS   ([!"num:i(SpiPublishedInformation/SpiMaxHwUnit)"!]u)

/**
* @brief Defines the external devices the driver will use.
* @details Reference to the external device used by this job.
*/
[!LOOP "SpiDriver/SpiExternalDevice/*"!][!//
/*
* @violates @ref Spi_Cfg_h_REF_4 The compiler/linker shall be checked to
* ensure that 31 character signifiance and case sensitivity are supported for
* external identifiers.
*/
#define SPI_[!"name(.)"!]  ((Spi_ExternalDeviceType)[!"@index"!]u)
[!ENDLOOP!][!//

[!NOCODE!][!//
[!VAR "SpiDemErrorEnable" = "'false'"!][!//
[!VAR "nconf" = "count(SpiDriver/*)"!][!//
[!VAR "iconf" = "0"!][!//
[!FOR "iconf" = "1" TO "$nconf"!][!//
[!IF "node:exists(SpiDemEventParameterRefs)"!][!//
[!VAR "SpiDemErrorEnable" = "'true'"!][!//
[!ENDIF!][!//
[!ENDFOR!][!//
[!ENDNOCODE!][!//
/**
* @brief   Switches the Production Error Detection and Notification OFF
*
* @implements SPI_DISABLE_DEM_REPORT_ERROR_STATUS_define
*
*/
#define SPI_DISABLE_DEM_REPORT_ERROR_STATUS   [!IF "$SpiDemErrorEnable"!](STD_OFF)  /* Enable Production Error Detection */[!ELSE!](STD_ON) /* Disable Production Error Detection */[!ENDIF!]


/*==================================================================================================
 *                                     DEFINES AND MACROS
==================================================================================================*/
/**
* @brief Define values for Autosar configuration variants.
* @details Define values for Autosar configuration variants.
*/
#define SPI_VARIANT_PRECOMPILE  (0)
#define SPI_VARIANT_POSTBUILD   (1)
#define SPI_VARIANT_LINKTIME    (2)

[!IF "IMPLEMENTATION_CONFIG_VARIANT='VariantPreCompile'"!][!//
/**
* @brief Defines the use of Pre-Compile(PC) support
* @details VARIANT-PRE-COMPILE: Only parameters with "Pre-compile time" configu-ration are allowed
*        in this variant.
*/
/* Pre-Compile(PC) Support. */
[!ELSEIF "IMPLEMENTATION_CONFIG_VARIANT='VariantPostBuild'"!][!//
/**
* @brief Defines the use of Post-Build(PB) support.
* @details VARIANT-POST-BUILD: Parameters with "Pre-compile time",
*        "Link time" and "Post-build time" are allowed in this variant.
*/
/* Post-Build(PB) Support. */
[!ELSEIF "IMPLEMENTATION_CONFIG_VARIANT='VariantLinkTime'"!][!//
/**
* @brief Defines the use of Link-Time(L) support.
* @details VARIANT-LINK-TIME: Only parameters with "Pre-compile time"
*        and "Link time" are allowed in this variant.
*/
/* Link Time Support. */
[!ENDIF!][!//
/**
* @implements SPI_CONFIG_VARIANT_define
*/
#define SPI_CONFIG_VARIANT      [!//
[!IF "IMPLEMENTATION_CONFIG_VARIANT='VariantPreCompile'"!][!//
(SPI_VARIANT_PRECOMPILE)
[!ELSEIF "IMPLEMENTATION_CONFIG_VARIANT='VariantPostBuild'"!][!//
(SPI_VARIANT_POSTBUILD)
[!ELSEIF "IMPLEMENTATION_CONFIG_VARIANT='VariantLinkTime'"!][!//
(SPI_VARIANT_LINKTIME)
[!ENDIF!][!//


/**
* @brief Define precompile support.
* @details Define precompile support if VariantPreCompile or VariantLinkTime is selected and number of variant <=1.
*/
#define SPI_PRECOMPILE_SUPPORT  [!//
[!IF "(IMPLEMENTATION_CONFIG_VARIANT = 'VariantPreCompile' or IMPLEMENTATION_CONFIG_VARIANT='VariantLinkTime') and (variant:size() <= 1)"!][!//
    (STD_ON)
[!ELSE!][!//
    (STD_OFF)
[!ENDIF!][!//


/**
* @brief Allow simultaneous calls to Spi_SyncTransmit() for different threads.
* @details Two concurrent calls to Spi_SyncTransmit() will be allowed only if the related sequences
*       do not share HW units.
*/
#define SPI_SUPPORT_CONCURRENT_SYNC_TRANSMIT    ([!IF "SpiGeneral/SpiSupportConcurrentSyncTransmit"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])

/*==================================================================================================
 *                                           Non AUTOSAR DEFINES
==================================================================================================*/
[!IF " node:exists(SpiGeneral/SpiMainFunctionPeriod)"!][!//
/**
* @brief If enabled, SPI_MAIN_FUNCTION_PERIOD defines the cycle time of the function Spi_MainFunction_Handling in seconds
*/
#define SPI_MAIN_FUNCTION_PERIOD            ([!"num:f(SpiGeneral/SpiMainFunctionPeriod)"!])
[!ENDIF!][!//


/*==================================================================================================
*                                            ENUMS
==================================================================================================*/


/*==================================================================================================
*                               STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/


#ifdef __cplusplus
}
#endif

#endif /*SPI_CFG_H*/

/** @} */
[!ENDCODE!][!//
