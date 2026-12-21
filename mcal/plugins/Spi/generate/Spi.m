[!AUTOSPACING!]
[!NOCODE!][!//
/**
  @file    Spi.m
  @version 1.0.0

  @brief   AUTOSAR Spi - File used by the C generation templates.
  @details This file contains macros used by the C generation templates.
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
[!//============================FILE VERSION CHECKS=====================================================
[!MACRO "Spi_FileVersionCheck","VARIANT"="''"!][!//
[!CODE!][!//
/* Check if current file and SPI header file are of the same vendor */
#if (SPI_VENDOR_ID_[!"$VARIANT"!]CFG_C != SPI_VENDOR_ID)
    #error "Spi_[!"$VARIANT"!]Cfg.c and Spi.h have different vendor ids"
#endif
/* Check if current file and SPI header file are of the same module */
#if (SPI_MODULE_ID_[!"$VARIANT"!]CFG_C != SPI_MODULE_ID)
    #error "Spi_[!"$VARIANT"!]Cfg.c and Spi.h have different module ids"
#endif
/* Check if current file and SPI header file are of the same Autosar version */
#if ((SPI_AR_RELEASE_MAJOR_VERSION_[!"$VARIANT"!]CFG_C    != SPI_AR_RELEASE_MAJOR_VERSION) || \
     (SPI_AR_RELEASE_MINOR_VERSION_[!"$VARIANT"!]CFG_C    != SPI_AR_RELEASE_MINOR_VERSION) || \
     (SPI_AR_RELEASE_REVISION_VERSION_[!"$VARIANT"!]CFG_C != SPI_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Spi_[!"$VARIANT"!]Cfg.c and Spi.h are different"
#endif
/* Check if current file and SPI header file are of the same Software version */
#if ((SPI_SW_MAJOR_VERSION_[!"$VARIANT"!]CFG_C != SPI_SW_MAJOR_VERSION) || \
     (SPI_SW_MINOR_VERSION_[!"$VARIANT"!]CFG_C != SPI_SW_MINOR_VERSION) || \
     (SPI_SW_PATCH_VERSION_[!"$VARIANT"!]CFG_C != SPI_SW_PATCH_VERSION))
    #error "Software Version Numbers of Spi_[!"$VARIANT"!]Cfg.c and Spi.h are different"
#endif
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
#if (SPI_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
/* Check if current file and Dem.h file are of the same Autosar version */
#if ((SPI_AR_RELEASE_MAJOR_VERSION_[!"$VARIANT"!]CFG_C    != DEM_AR_RELEASE_MAJOR_VERSION) || \
     (SPI_AR_RELEASE_MINOR_VERSION_[!"$VARIANT"!]CFG_C    != DEM_AR_RELEASE_MINOR_VERSION) || \
     (SPI_AR_RELEASE_REVISION_VERSION_[!"$VARIANT"!]CFG_C != DEM_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Spi_[!"$VARIANT"!]Cfg.c and Dem.h are different"
#endif
#endif /* SPI_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF */
#endif
[!ENDCODE!][!//
[!ENDMACRO!][!//
[!//======================================================================================
[!//
[!//===================Check configuration of sequences=========================
[!MACRO "Spi_CheckSequenceConfig"!]
[!VAR "spiPath" = "node:path(.)"!][!//
[!VAR "Spislavesupported" = "0"!][!//
[!VAR "Spislavenum" = "0"!][!//
[!LOOP "SpiDriver/SpiSequence/*"!]
    [!LOOP "SpiJobAssignment/*"!]
    [!SELECT "node:ref(node:current())"!] [!//
        [!SELECT "node:ref(SpiDeviceAssignment)"!] [!//
        [!IF "SpiSlaveMode = 'true'"!] [!//
            [!VAR "Spislavesupported" = "1"!][!//
            [!VAR "varSpiPhyUnitId"="string(substring-after(node:value(SpiHwUnit),'CSIB'))"!][!//
            [!IF "node:value(concat($spiPath,'/SpiDriver/SpiPhyUnit/SpiPhyUnit_',$varSpiPhyUnitId,'/SpiPhyUnitIndex')) != 'SPIPhy5'"!][!//
                [!ERROR "SpiExternalDevice mode error: In slave mode only SPIPhy5 needs to be selected in SpiPhyUnit"!]
            [!ENDIF!] [!//
            [!VAR "Spislavenum" = "$Spislavenum + 1"!][!//
            [!IF "SpiCsConfig/SpiEnableCs = 'true'"!] [!//
                [!ERROR "SpiExternalDevice CS error: In slave mode CS not needs to be config"!]
            [!ENDIF!] [!//
        [!ELSE!] [!//
            [!VAR "Spislavesupported" = "0"!][!//
            [!VAR "varSpiPhyUnitId"="string(substring-after(node:value(SpiHwUnit),'CSIB'))"!][!//
            [!IF "node:value(concat($spiPath,'/SpiDriver/SpiPhyUnit/SpiPhyUnit_',$varSpiPhyUnitId,'/SpiPhyUnitIndex')) = 'SPIPhy5'"!][!//
                [!ERROR "SpiExternalDevice mode error: In master mode only SPIPhy0~4 needs to be selected in SpiPhyUnit"!]
            [!ENDIF!] [!//
            [!IF "SpiCsConfig/SpiEnableCs != 'true'"!] [!//
                [!ERROR "SpiExternalDevice CS error: In master mode CS needs to be config"!]
            [!ENDIF!] [!//
            [!VAR "CsGpio" = "(node:value(SpiCsConfig/CsGpioGroup) - 1) * 32 + node:value(SpiCsConfig/CsGpioOffset)"!][!//
            [!SELECT "/AUTOSAR/TOP-LEVEL-PACKAGES/Port/ELEMENTS/Port/PortConfigSet"!][!//
            [!LOOP "PortContainer/*"!][!//
                [!SELECT "PortPin"!][!//
                [!LOOP "./*"!][!//
                    [!SELECT "node:current()"!] [!//
                    [!IF "num:i($CsGpio) = num:i(PortPinId)"!]
                        [!IF "node:value(PortPinInitialMode)!='GPIO' or node:value(PortPinDirection)!='PORT_PIN_OUT'"!]
                            [!ERROR "SpiExternalDevice CS error: Please config cs-pin as gpio-output mode in PORT module"!]
                        [!ENDIF!][!//
                    [!ENDIF!][!//
                    [!ENDSELECT!][!//
                [!ENDLOOP!][!//
                [!ENDSELECT!][!//
            [!ENDLOOP!][!//
            [!ENDSELECT!][!//
        [!ENDIF!] [!//
        [!ENDSELECT!] [!//
        [!IF "$Spislavenum>1"!] [!//
            [!ERROR "SpiExternalDevice error(In slave mode only one device can to be configured slave mode)"!]
        [!ENDIF!]
        [!IF "$Spislavesupported=1"!] [!//
            [!IF "(count(SpiChannelList/*))!=1"!]
                [!ERROR "Channel error(In slave mode only one channel needs to be configured)"!]
            [!ENDIF!]
        [!ENDIF!]
    [!ENDSELECT!] [!//
    [!ENDLOOP!] [!//
    [!IF "$Spislavesupported=1"!] [!//
        [!IF "count(SpiJobAssignment/*)!=1"!]
        [!ERROR "Job error(In slave mode only one Job needs to be configured)"!]
        [!ENDIF!]
    [!ENDIF!]
[!VAR "Spislavesupported" = "0"!][!//
[!ENDLOOP!] [!//
[!ENDMACRO!][!//
[!//===================================================================================================
[!//
[!//=================Check repeat of Job, Seq, External device==========================================
[!MACRO "Spi_CheckRepeatOfJobSeqExternalDevice"!]
[!NOCODE!][!//
[!//Check repeat of SpiJobs
[!VAR "OuterLoopCounter" = "0"!][!//
[!VAR "InnerLoopCounter" = "0"!][!//
[!LOOP "SpiDriver/SpiJob/*"!][!//
[!VAR "OuterLoopCounter" = "$OuterLoopCounter + 1"!]
    [!VAR "InnerLoopCounter" = "0"!]
    [!VAR "Matchcounter" = "0"!]
    [!VAR "Name" = "node:name(.)"!]
    [!LOOP "../*"!]
    [!VAR "InnerLoopCounter" = "$InnerLoopCounter + 1"!]
    [!IF "$OuterLoopCounter >= $InnerLoopCounter"!]
      [!IF "($Name = node:name(.))"!]
          [!VAR "Matchcounter" = "$Matchcounter + 1"!]
       [!ENDIF!][!//
    [!ENDIF!][!//
    [!ENDLOOP!][!//
    [!IF "$Matchcounter = 1"!]
    [!ELSE!][!//
        [!ERROR!]SpiJob Symbolic name "[!"@name"!]" for the two or more SpiJobs is repeated.[!ENDERROR!]
    [!ENDIF!][!//
[!ENDLOOP!][!//

[!//Check repeat of SpiSequences
[!VAR "OuterLoopCounter" = "0"!][!//
[!VAR "InnerLoopCounter" = "0"!][!//
[!LOOP "SpiDriver/SpiSequence/*"!][!//
[!VAR "OuterLoopCounter" = "$OuterLoopCounter + 1"!]
    [!VAR "InnerLoopCounter" = "0"!]
    [!VAR "Matchcounter" = "0"!]
    [!VAR "Name" = "node:name(.)"!]
    [!LOOP "../*"!]
    [!VAR "InnerLoopCounter" = "$InnerLoopCounter + 1"!]
    [!IF "$OuterLoopCounter >= $InnerLoopCounter"!]
      [!IF "($Name = node:name(.))"!]
          [!VAR "Matchcounter" = "$Matchcounter + 1"!]
       [!ENDIF!][!//
    [!ENDIF!][!//
    [!ENDLOOP!][!//
    [!IF "$Matchcounter = 1"!]
    [!ELSE!][!//
        [!ERROR!]SpiSequences Symbolic name "[!"@name"!]" for the two or more SpiSequences is repeated.[!ENDERROR!]
    [!ENDIF!][!//
[!ENDLOOP!][!//

[!//Check repeat of SpiExternalDevices
[!VAR "OuterLoopCounter" = "0"!][!//
[!VAR "InnerLoopCounter" = "0"!][!//
[!LOOP "SpiDriver/SpiExternalDevice/*"!][!//
[!VAR "OuterLoopCounter" = "$OuterLoopCounter + 1"!]
    [!VAR "InnerLoopCounter" = "0"!]
    [!VAR "Matchcounter" = "0"!]
    [!VAR "Name" = "node:name(.)"!]
    [!LOOP "../*"!]
    [!VAR "InnerLoopCounter" = "$InnerLoopCounter + 1"!]
    [!IF "$OuterLoopCounter >= $InnerLoopCounter"!]
      [!IF "($Name = node:name(.))"!]
          [!VAR "Matchcounter" = "$Matchcounter + 1"!]
       [!ENDIF!][!//
    [!ENDIF!][!//
    [!ENDLOOP!][!//
    [!IF "$Matchcounter = 1"!]
    [!ELSE!][!//
        [!ERROR!]SpiExternalDevice Symbolic name "[!"@name"!]" for the two or more SpiExternalDevices is repeated.[!ENDERROR!]
    [!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDNOCODE!]
[!ENDMACRO!][!//
[!//==================================================================================================
[!//
[!//============Check the number of sequences, Jobs, Channels =======================================
[!MACRO "Spi_CheckNumberOfSequenceJobChannel"!]
[!NOCODE!][!//
[!// Calculate the maximum number of elements (sequences, jobs, channels) in configuration.
[!VAR "SpiMaxSequencesCount" = "0"!][!//
[!VAR "SpiMaxJobsCount" = "0"!][!//
[!VAR "SpiMaxChannelsCount" = "0"!][!//
[!VAR "SpiMaxOneJobSequences" = "0"!][!//
[!VAR "SpiMaxOneJobSeqChannels" = "0"!][!//
[!VAR "SpiMaxSequencesAllowed" = "256"!][!//
[!VAR "SpiMaxJobsAllowed" = "65536"!][!//
[!VAR "SpiMaxChannelsAllowed" = "256"!][!//

[!VAR "TmpCounter" = "num:i(count(SpiDriver/SpiSequence/*))"!]
[!IF "$SpiMaxSequencesCount < $TmpCounter"!]
    [!VAR "SpiMaxSequencesCount" = "$TmpCounter"!]
[!ENDIF!]
[!VAR "TmpCounter" = "num:i(count(SpiDriver/SpiJob/*))"!]
[!IF "$SpiMaxJobsCount < $TmpCounter"!]
    [!VAR "SpiMaxJobsCount" = "$TmpCounter"!]
[!ENDIF!]
[!VAR "TmpCounter" = "num:i(count(SpiDriver/SpiChannel/*))"!]
[!IF "$SpiMaxChannelsCount < $TmpCounter"!]
    [!VAR "SpiMaxChannelsCount" = "$TmpCounter"!]
[!ENDIF!]
[!VAR "TmpCounter" = "num:i(count(SpiDriver/SpiSequence/*[count(SpiJobAssignment/*) = 1]))"!]
[!IF "$SpiMaxOneJobSequences < $TmpCounter"!]
    [!VAR "SpiMaxOneJobSequences" = "$TmpCounter"!]
[!ENDIF!]
[!VAR "TmpCounter" = "num:i(count(node:refs(SpiDriver/SpiSequence/*[count(SpiJobAssignment/*) = 1]/SpiJobAssignment/*)/SpiChannelList/*/SpiChannelAssignment))"!]
[!IF "$SpiMaxOneJobSeqChannels < $TmpCounter"!]
    [!VAR "SpiMaxOneJobSeqChannels" = "$TmpCounter"!]
[!ENDIF!]

[!IF "$SpiMaxSequencesCount > $SpiMaxSequencesAllowed"!]
    [!ERROR!]
        The number of sequences defined exceeds the maximum number allowed ([!"num:i($SpiMaxSequencesAllowed)"!]).
    [!ENDERROR!]
[!ENDIF!]
[!IF "$SpiMaxChannelsCount > $SpiMaxChannelsAllowed"!]
    [!ERROR!]
        The number of channels defined exceeds the maximum number allowed ([!"num:i($SpiMaxChannelsAllowed)"!]).
    [!ENDERROR!]
[!ENDIF!]
[!IF "$SpiMaxJobsCount > $SpiMaxJobsAllowed"!]
    [!ERROR!]
        The number of jobs defined exceeds the maximum number allowed ([!"num:i($SpiMaxJobsAllowed)"!]).
    [!ENDERROR!]
[!ENDIF!]
[!ENDNOCODE!][!//
[!ENDMACRO!][!//
[!//==================================================================================================
[!//
[!//================= List Of Notification Functions =================================================
[!MACRO "Spi_ListOfNotificationFunctions","VARIANT"="''"!]
/* Job start Notifications */
[!LOOP "SpiDriver/SpiJob/*"!][!//
[!VAR "WhiteSpaceInstartJobNotification"="normalize-space(SpiJobStartNotification)"!][!//
[!IF "(string-length($WhiteSpaceInstartJobNotification)>0) and (SpiJobStartNotification!='NULL_PTR') and (SpiJobStartNotification!='NULL')"!][!//
/*
* @violates @ref Spi_[!"$VARIANT"!]cfg[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_c_REF_8 An external object or function shall be declared in one and only one file.
*/
extern void [!"SpiJobStartNotification"!](void); /* start job Notification for Job '[!"name(.)"!]' */
[!ENDIF!][!//
[!ENDLOOP!][!//
[!//

/* Job End Notifications */
[!LOOP "SpiDriver/SpiJob/*"!][!//
[!VAR "WhiteSpaceInJobEndNotification"="normalize-space(SpiJobEndNotification)"!][!//
[!IF "(string-length($WhiteSpaceInJobEndNotification)>0) and (SpiJobEndNotification!='NULL_PTR') and (SpiJobEndNotification!='NULL')"!][!//
/*
* @violates @ref Spi_[!"$VARIANT"!]cfg[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_c_REF_8 An external object or function shall be declared in one and only one file.
*/
extern void [!"SpiJobEndNotification"!](void); /* End Notification for Job '[!"name(.)"!]' */
[!ENDIF!][!//
[!ENDLOOP!][!//
[!//

/* Sequence End Notifications */
[!NOCODE!]
[!LOOP "SpiDriver/SpiSequence/*"!][!//
[!VAR "WhiteSpaceInSeqEndNotification"="normalize-space(SpiSeqEndNotification)"!][!//
[!IF "(string-length($WhiteSpaceInSeqEndNotification)>0)  and (SpiSeqEndNotification!='NULL_PTR') and (SpiSeqEndNotification!='NULL')"!][!//
[!CODE!]
/*
* @violates @ref Spi_[!"$VARIANT"!]cfg[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_c_REF_8 An external object or function shall be declared in one and only one file.
*/
extern void [!"SpiSeqEndNotification"!](void); /* End Notification for Sequence '[!"name(.)"!]' */
[!ENDCODE!]
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDNOCODE!][!//
[!ENDMACRO!][!//
[!//==================================================================================================
[!//
[!//==================================================================================================
[!MACRO "Spi_CheckChannelAttributes"!]
[!NOCODE!][!//
[!VAR "OuterLoopCounter" = "$OuterLoopCounter + 1"!][!//
    [!VAR "InnerLoopCounter" = "0"!][!//
    [!VAR "Matchcounter" = "0"!][!//
    [!VAR "TempChannel_FirstSpiChannelId" = "0"!][!//
    [!VAR "TempChannel_FirstSpiChannelType" = "SpiChannelType"!][!//
    [!VAR "TempChannel_FirstSpiDataWidth" = "SpiDataWidth"!][!//
    [!IF "node:exists(SpiDefaultData)"!]
        [!VAR "TempChannel_FirstSpiDefaultData" = "SpiDefaultData"!][!//
    [!ENDIF!]
    [!VAR "TempChannel_FirstSpiEbMaxLength" = "SpiEbMaxLength"!][!//
    [!VAR "TempChannel_FirstSpiIbNBuffers" = "SpiChannelType"!][!//
    [!VAR "TempChannel_FirstSpiTransferStart" = "SpiTransferStart"!][!//
    [!VAR "Name" = "node:name(.)"!][!//
    [!LOOP "../*"!][!//
    [!VAR "InnerLoopCounter" = "$InnerLoopCounter + 1"!][!//
    [!IF "$OuterLoopCounter >= $InnerLoopCounter"!][!//
      [!IF "($Name = node:name(.))"!][!//
         [!VAR "Matchcounter" = "$Matchcounter + 1"!][!//
         [!IF "$Matchcounter = 1"!][!//
         [!VAR "TempChannel_FirstSpiChannelId" = "SpiChannelId"!][!//
         [!VAR "TempChannel_FirstSpiChannelType" = "SpiChannelType"!][!//
         [!VAR "TempChannel_FirstSpiDataWidth" = "SpiDataWidth"!][!//
         [!IF "node:exists(SpiDefaultData)"!]
            [!VAR "TempChannel_FirstSpiDefaultData" = "SpiDefaultData"!][!//
         [!ENDIF!]
         [!VAR "TempChannel_FirstSpiEbMaxLength" = "SpiEbMaxLength"!][!//
         [!VAR "TempChannel_FirstSpiIbNBuffers" = "SpiIbNBuffers"!][!//
         [!VAR "TempChannel_FirstSpiTransferStart" = "SpiTransferStart"!][!//
         [!ENDIF!][!//
         [!IF "($Matchcounter > 1) and (SpiChannelType = 'IB')"!][!//
         [!IF "node:exists(SpiDefaultData)"!]
         [!IF "($TempChannel_FirstSpiChannelId != SpiChannelId) or ($TempChannel_FirstSpiChannelType != SpiChannelType) or
         ($TempChannel_FirstSpiDataWidth != SpiDataWidth) or ($TempChannel_FirstSpiDefaultData != SpiDefaultData) or
         ($TempChannel_FirstSpiIbNBuffers != SpiIbNBuffers) or($TempChannel_FirstSpiTransferStart != SpiTransferStart) "!][!//
         [!ERROR!]If the same symbolic channel name [!"node:name(.)"!] is used for more than one channel, all channel attributes shall be identical.[!ENDERROR!]
         [!ENDIF!][!//
         [!ELSE!]
         [!IF "($TempChannel_FirstSpiChannelId != SpiChannelId) or ($TempChannel_FirstSpiChannelType != SpiChannelType) or
         ($TempChannel_FirstSpiDataWidth != SpiDataWidth) or ($TempChannel_FirstSpiIbNBuffers != SpiIbNBuffers) or($TempChannel_FirstSpiTransferStart != SpiTransferStart) "!][!//
         [!ERROR!]If the same symbolic channel name [!"node:name(.)"!] is used for more than one channel, all channel attributes shall be identical.[!ENDERROR!]
         [!ENDIF!][!//
         [!ENDIF!][!//
         [!ENDIF!][!//
         [!IF "($Matchcounter > 1) and (SpiChannelType = 'EB')"!][!//
         [!IF "node:exists(SpiDefaultData)"!]
         [!IF "($TempChannel_FirstSpiChannelId != SpiChannelId) or ($TempChannel_FirstSpiChannelType != SpiChannelType) or
         ($TempChannel_FirstSpiDataWidth != SpiDataWidth) or ($TempChannel_FirstSpiDefaultData != SpiDefaultData) or
         ($TempChannel_FirstSpiEbMaxLength != SpiEbMaxLength) or ($TempChannel_FirstSpiTransferStart != SpiTransferStart) "!][!//
         [!ERROR!]If the same symbolic channel name [!"node:name(.)"!] is used for more than one channel, all channel attributes shall be identical.[!ENDERROR!]
         [!ENDIF!][!//
         [!ELSE!]
         [!IF "($TempChannel_FirstSpiChannelId != SpiChannelId) or ($TempChannel_FirstSpiChannelType != SpiChannelType) or
         ($TempChannel_FirstSpiDataWidth != SpiDataWidth) or ($TempChannel_FirstSpiEbMaxLength != SpiEbMaxLength) or ($TempChannel_FirstSpiTransferStart != SpiTransferStart) "!][!//
         [!ERROR!]If the same symbolic channel name [!"node:name(.)"!] is used for more than one channel, all channel attributes shall be identical.[!ENDERROR!]
         [!ENDIF!][!//
         [!ENDIF!][!//
         [!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
    [!ENDLOOP!][!//
[!ENDNOCODE!][!//
[!ENDMACRO!][!//
[!//==================================================================================================
[!//
[!//===================Buffers Descriptors for EB Channels and Allocate Buffers for IB Channels=======
[!MACRO "Spi_BuffersDescriptorForEBchannel","VARIANT"="'PB'"!]
/*  Buffers Descriptors for EB Channels */
[!NOCODE!][!//
[!VAR "OuterLoopCounter" = "0"!][!//
[!VAR "InnerLoopCounter" = "0"!][!//
[!ENDNOCODE!][!//
[!LOOP "SpiDriver/SpiChannel/*"!][!//
[!CALL "Spi_CheckChannelAttributes"!][!//
[!IF "$Matchcounter = 1"!][!//
[!IF "SpiChannelType = 'EB'"!][!//
static Spi_BufferDescriptorType Buffer_[!"$VARIANT"!][!"name(.)"!];

/* Allocate Buffers for IB Channels */
[!ELSEIF "SpiChannelType = 'IB'"!][!//
[!IF "num:i(SpiDataWidth) > 8"!][!//
/** Compiler_Warning: It is intended for aligning memory. */
static Spi_DataBufferType BufferTX_[!"$VARIANT"!][!"name(.)"!][[!"SpiIbNBuffers"!]], 4)
static Spi_DataBufferType BufferRX_[!"$VARIANT"!][!"name(.)"!][[!"SpiIbNBuffers"!]], 4)
[!ELSE!][!//
static Spi_DataBufferType BufferTX_[!"$VARIANT"!][!"name(.)"!][[!"SpiIbNBuffers"!]];
static Spi_DataBufferType BufferRX_[!"$VARIANT"!][!"name(.)"!][[!"SpiIbNBuffers"!]];
[!ENDIF!][!//
[!ELSE!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!//==================================================================================================
[!//
[!//=================Buffers Descriptors for IB Channels==============================================
[!MACRO "Spi_BuffersDescriptorForIBchannel","VARIANT"="'PB'"!]
/* Buffers Descriptors for IB Channels */
[!NOCODE!][!//
[!VAR "OuterLoopCounter" = "0"!][!//
[!VAR "InnerLoopCounter" = "0"!][!//
[!ENDNOCODE!][!//
[!LOOP "SpiDriver/SpiChannel/*"!][!//
[!CALL "Spi_CheckChannelAttributes"!][!//
[!IF "$Matchcounter = 1"!][!//
[!IF "SpiChannelType = 'IB'"!][!//
static Spi_BufferDescriptorType Buffer_[!"$VARIANT"!][!"name(.)"!] =
{
    BufferTX_[!"$VARIANT"!][!"name(.)"!],
    BufferRX_[!"$VARIANT"!][!"name(.)"!]
};
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!//==================================================================================================
[!//
[!//==================================================================================================
[!// POSTBUILD FLASH from here onward! */
[!//=================Channel Configuration============================================================
[!MACRO "Spi_ChannelConfiguration","VARIANT"="'PB'"!]
[!VAR "idx" = "1"!][!//
[!VAR "LoopVar"="0"!][!//
[!VAR "count" = "count(SpiDriver/SpiChannel/*)"!][!//
/* SpiChannelConfig_[!"$VARIANT"!][!"@index"!] Channel Configuration of [!"name(.)"!]*/
static Spi_ChannelConfigType SpiChannelConfig_[!"$VARIANT"!][!"@index"!][[!"num:i($count)"!]] =
{
[!FOR "x" = "0" TO "num:i(count(SpiDriver/SpiChannel/*))"!][!//
[!LOOP "SpiDriver/SpiChannel/*"!][!//
[!VAR "Loop"="num:i($LoopVar)"!][!//
[!IF "SpiChannelId = $Loop"!][!//
    {
        /* [!"name(.)"!]*/
        [!"SpiChannelType"!],  /* IB OR EB */
[!IF "node:exists(SpiDefaultData)"!][!//
        (uint32)[!"SpiDefaultData"!]U,  /* default data */
[!ELSE!][!//
        (uint32)0U,  /* default data */
[!ENDIF!][!//
[!IF "SpiChannelType = 'IB'"!][!//
        [!"SpiIbNBuffers"!]U,  /* data buf length */
[!ENDIF!][!//
[!IF "SpiChannelType = 'EB'"!][!//
        [!"SpiEbMaxLength"!]U,  /* data buf length */
[!ENDIF!][!//
        &Buffer_[!"$VARIANT"!][!"name(.)"!],  /* data buf pointer */
        &Spi_aSpiChannelState[[!"SpiChannelId"!]]
    }[!IF "$idx!=$count"!],[!ENDIF!][!//
[!VAR "idx" = "$idx + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "LoopVar"="$LoopVar + 1"!][!//
[!CR!][!ENDFOR!][!//
};
[!ENDMACRO!][!//
[!//==================================================================================================
[!//
[!//==================Channel Assignment of Jobs =====================================================
[!MACRO "Spi_ChannelAssignmentOfJobs","VARIANT"="'PB'"!]
/* Channel to Job Assignment */
[!/* Retrieves all Channel assignments */!]
[!LOOP "SpiDriver/SpiJob/*"!][!//
static Spi_ChannelType [!"name(.)"!]_ChannelAssignment_[!"$VARIANT"!][[!"num:i(count(SpiChannelList/*))"!]] = {[!//
[!LOOP "SpiChannelList/*"!][!//
[!IF "@index > 0"!],[!ENDIF!][!//
SpiConf_SpiChannel_[!"name(node:ref(SpiChannelAssignment))"!][!//
[!ENDLOOP!]};
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!//==================================================================================================
[!//
[!//========Configuration of Jobs=====================================================================
[!MACRO "Spi_JobConfiguration","VARIANT"="'PB'"!]
[!VAR "spiPath" = "node:path(.)"!][!//
[!VAR "idx" = "1"!][!//
[!VAR "LoopVar"="0"!][!//
[!VAR "count" = "count(SpiDriver/SpiJob/*)"!][!//
/* SpiJobConfig_[!"$VARIANT"!][!"@index"!] Job Configuration of [!"name(.)"!]*/
static Spi_JobConfigType SpiJobConfig_[!"$VARIANT"!][!"@index"!][[!"num:i($count)"!]] =
{
[!FOR "x" = "0" TO "num:i(count(SpiDriver/SpiJob/*))"!][!//
[!LOOP "SpiDriver/SpiJob/*"!][!//
[!VAR "Loop"="num:i($LoopVar)"!][!//
[!IF "SpiJobId = $Loop"!][!//
    {
[!VAR "WhiteSpaceInJobEndNotification1"="normalize-space(SpiJobEndNotification)"!][!//
[!VAR "WhiteSpaceInstartJobNotification1"="normalize-space(SpiJobStartNotification)"!][!//
        /* [!"name(.)"!] */
        (Spi_ChannelType)[!"num:i(count(SpiChannelList/*))"!]u,
        [!"name(.)"!]_ChannelAssignment_[!"$VARIANT"!], /* List of Channels */
[!IF "(string-length($WhiteSpaceInJobEndNotification1)>0) and (SpiJobEndNotification!='NULL_PTR') and (SpiJobEndNotification!='NULL')"!][!//
        &[!"SpiJobEndNotification"!][!//
[!ELSE!][!//
        NULL_PTR[!//
[!ENDIF!], /* End Notification */
[!IF "(string-length($WhiteSpaceInstartJobNotification1)>0) and (SpiJobStartNotification!='NULL_PTR') and (SpiJobStartNotification!='NULL')"!][!//
        &[!"SpiJobStartNotification"!][!//
[!ELSE!][!//
        NULL_PTR[!//
[!ENDIF!], /* Start Notification */
        (sint8)[!"SpiJobPriority"!], /* Priority */
        &Spi_aSpiJobState[[!"SpiJobId"!]], /* JobState instance */
        [!"node:value(node:ref(SpiDeviceAssignment)/SpiHwUnit)"!], /* HWUnit index */
[!VAR "varSpiHwUnit"="string(substring-after(node:value(node:ref(SpiDeviceAssignment)/SpiHwUnit),'CSIB'))"!][!//
        [!"node:value(concat($spiPath,'/SpiDriver/SpiPhyUnit/SpiPhyUnit_',$varSpiHwUnit,'/SpiPhyUnitIndex'))"!]_OFFSET,  /* SPI device Phy unit offset */
[!SELECT "node:ref(SpiDeviceAssignment)"!][!//
        SPI_[!"name(.)"!], /* External Device Settings */
        &DspiDeviceAttributesConfig[[!"@index"!]]
[!ENDSELECT!][!//
    }[!IF "$idx!=$count"!],[!ENDIF!][!//
[!VAR "idx" = "$idx + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "LoopVar"="$LoopVar + 1"!][!//
[!CR!][!ENDFOR!][!//
};
[!ENDMACRO!][!//
[!//==================================================================================================
[!//
[!//============Job Assignment of Sequences ==========================================================
[!MACRO "Spi_JobAssignmentOfSequences","VARIANT"="'PB'"!]
/* Job to Sequence Assignment */
[!LOOP "SpiDriver/SpiSequence/*"!][!//
static Spi_JobType [!"name(.)"!]_JobAssignment_[!"$VARIANT"!][[!"num:i(count(SpiJobAssignment/*))"!]] = {[!//
[!LOOP "SpiJobAssignment/*"!][!//
[!/* Check if reference node has the name "Job". We need to avoid the name "Job" */!][!//
[!/* driver shall run into problems if a name "Job" is founded */!][!//
[!IF "name(node:ref(.)) = 'Job'"!][!//
Job_default[!//
[!ELSE!][!//
[!IF "@index > 0"!],[!ENDIF!][!//
SpiConf_SpiJob_[!"name(node:ref(.))"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!//==================================================================================================
[!//
[!//==============Configuration of Sequences =========================================================
[!MACRO "Spi_SequenceConfiguration","VARIANT"="'PB'"!]
[!VAR "idx" = "1"!][!//
[!VAR "LoopVar"="0"!][!//
[!VAR "count" = "count(SpiDriver/SpiSequence/*)"!][!//
/* SpiSequenceConfig_[!"$VARIANT"!][!"@index"!] Sequence Configuration of [!"name(.)"!]*/
static Spi_SequenceConfigType SpiSequenceConfig_[!"$VARIANT"!][!"@index"!][[!"num:i($count)"!]] =
{
[!FOR "x" = "0" TO "num:i(count(SpiDriver/SpiSequence/*))"!][!//
[!LOOP "SpiDriver/SpiSequence/*"!][!//
[!VAR "Loop"="num:i($LoopVar)"!][!//
[!IF "SpiSequenceId = $Loop"!][!//
    {  /* [!"name(.)"!] */
[!VAR "WhiteSpaceInSeqEndNotification1"="normalize-space(SpiSeqEndNotification)"!][!//
        (Spi_JobType)[!"num:i(count(SpiJobAssignment/*))"!]u,
        [!"name(.)"!]_JobAssignment_[!"$VARIANT"!], /* List of Jobs */
[!IF "(string-length($WhiteSpaceInSeqEndNotification1)>0) and (SpiSeqEndNotification!='NULL_PTR') and (SpiSeqEndNotification!='NULL')"!][!//
        &[!"SpiSeqEndNotification"!][!//
[!ELSE!][!//
        NULL_PTR[!//
[!ENDIF!], /* End Notification */
        [!IF "SpiInterruptibleSequence"!](uint8)TRUE[!ELSE!](uint8)FALSE[!ENDIF!] /* Interruptible */
    }[!IF "$idx!=$count"!],[!ENDIF!][!//
[!VAR "idx" = "$idx + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "LoopVar"="$LoopVar + 1"!][!//
[!CR!][!ENDFOR!][!//
};
[!ENDMACRO!][!//
[!//==================================================================================================
[!//
[!//===================Attribute Configuration of Channels ===========================================
[!MACRO "Spi_AttributeConfigurationOfChannels","VARIANT"="'PB'"!]
[!VAR "idx" = "1"!][!//
[!VAR "LoopVar"="0"!][!//
[!VAR "count" = "count(SpiDriver/SpiChannel/*)"!][!//
[!CODE!][!//
/* DspiChannelAttributesConfig_[!"$VARIANT"!][!"@index"!] Channel Attribute Configuration of [!"name(.)"!]*/
static Spi_Ipw_ChannelAttributesConfigType DspiChannelAttributesConfig_[!"$VARIANT"!][!"@index"!][[!"num:i($count)"!]] =
{
[!ENDCODE!][!//
[!FOR "x" = "0" TO "num:i(count(SpiDriver/SpiChannel/*))"!][!//
[!LOOP "SpiDriver/SpiChannel/*"!][!//
[!VAR "Loop"="num:i($LoopVar)"!][!//
[!IF "SpiChannelId = $Loop"!][!//
[!CODE!][!//
    {
        [!"SpiDataWidth"!],  /* per word bits */
        [!IF "SpiTransferStart = 'MSB'"!](boolean)TRUE,  /* MSB */[!ELSE!](boolean)FALSE,  /* LSB */[!ENDIF!]
        [!IF "SpiEnableFlip = 'true'"!](boolean)TRUE  /* Flip mode */[!ELSE!](boolean)FALSE  /* Flip mode */[!ENDIF!]
    }[!IF "$idx!=$count"!],[!ENDIF!][!//
[!ENDCODE!][!//
[!VAR "idx" = "$idx + 1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "LoopVar"="$LoopVar + 1"!][!//
[!CR!][!ENDFOR!][!//
[!CODE!][!//
};
[!ENDCODE!][!//
[!ENDMACRO!][!//
[!//==================================================================================================
[!//
[!//==================Attribute Configuration of External Devices ====================================
[!MACRO "DspiDeviceAttributesConfigDeclare"!]
static Spi_Ipw_DeviceAttributesConfigType DspiDeviceAttributesConfig[[!"num:i(count(SpiDriver/SpiExternalDevice/*))"!]];
[!ENDMACRO!][!//
[!MACRO "Spi_AttributeConfigurationOfExternalDevices"!]
[!VAR "var"= "1"!][!VAR "deviceattribute"= "num:i(count(SpiDriver/SpiExternalDevice/*))-1"!][!//
/* External Device Attribute Configuration of [!"name(.)"!] */
static Spi_Ipw_DeviceAttributesConfigType DspiDeviceAttributesConfig[[!"num:i(count(SpiDriver/SpiExternalDevice/*))"!]] =
{
[!LOOP "SpiDriver/SpiExternalDevice/*"!][!//
    {  /* [!"name(.)"!] */
[!IF "SpiSlaveMode = 'false'"!][!//
[!IF "(SpiCsConfig/SpiEnableCs = 'true') and (SpiCsConfig/SpiCsSelection = 'CS_VIA_PERIPHERAL_ENGINE')"!][!//
        (boolean)(FALSE), /* Chip Select Pin Via Peripheral Engine */[!CR!][!//
[!ELSE!][!//
        (boolean)(TRUE), /* Chip Select Via GPIO */[!CR!][!//
[!ENDIF!][!//
[!ELSE!][!//
        (boolean)(FALSE), /* spi slave mode none CS select pin */[!CR!][!//
[!ENDIF!][!//
[!IF "SpiCsConfig/SpiCsPolarity = 'HIGH'"!][!//
        (uint32)SPI_CSPOLARITY_HIGH, /* Chip select polarity */[!CR!][!//
[!ELSE!][!//
        (uint32)SPI_CSPOLARITY_LOW, /* Chip select polarity */[!CR!][!//
[!ENDIF!][!//
[!IF "SpiSlaveMode = 'false'"!][!//
        [!"SpiCsConfig/CsGpioGroup"!]u,  /* spi cs gpio group */[!CR!][!//
        [!"SpiCsConfig/CsGpioOffset"!]u,  /* spi cs gpio offset */[!CR!][!//
[!ELSE!][!//
        0u,  /* spi slave mode none cs gpio group */[!CR!][!//
        0u,  /* spi slave mode none cs gpio offset */[!CR!][!//
[!ENDIF!][!//
[!IF "SpiShiftClockIdleLevel = 'LOW'"!][!//
        0u,  /* spi clk idle level */[!CR!][!//
[!ELSE!][!//
        1u,  /* spi clk idle level */[!CR!][!//
[!ENDIF!][!//
[!IF "SpiDataShiftEdge = 'LEADING'"!][!//
        0u,  /* spi data shift edge */[!CR!][!//
[!ELSE!][!//
        1u,  /* spi data shift edge */[!CR!][!//
[!ENDIF!][!//
        [!"num:i(SpiBaudrate)"!]u  /* spi user rate */
    }[!IF "$deviceattribute>=$var"!],[!ENDIF!][!VAR "var"= "$var+1"!][!//
[!CR!][!ENDLOOP!][!//
};
[!ENDMACRO!][!//
[!//==================================================================================================
[!//
[!//=================Link to Attribute Configuration of Channels and Devices =========================
[!MACRO "Spi_LinkToAttributeConfiguration","VARIANT"="'PB'"!]
/* SpiAttributesConfig_[!"$VARIANT"!][!"@index"!] Attribute Configuration of [!"@name"!] */
static Spi_Ipw_AttributesConfigType SpiAttributesConfig_[!"$VARIANT"!][!"@index"!] =
{
    DspiChannelAttributesConfig_[!"$VARIANT"!][!"@index"!],
    DspiDeviceAttributesConfig
};
[!ENDMACRO!][!//
[!//=================================================================================================
[!//
[!//=============Array of DSPI Unit configurations===================================================
[!MACRO "Spi_HWUnitConfiguration","VARIANT"="'PB'"!]
/* Array of DSPI Unit configurations */
static Spi_HWUnitConfigType HWUnitConfig_[!"$VARIANT"!][SPI_MAX_HWUNIT] =
{
    /* SPI base offset --- SPI mode --- DMA enable --- For IPC -- LoopBackMode enable */
[!VAR "var"= "1"!][!VAR "numdevices"= "num:i(count(SpiDriver/SpiPhyUnit/*))-1"!][!//
[!LOOP "SpiDriver/SpiPhyUnit/*"!][!//
    {[!"SpiPhyUnitIndex"!]_OFFSET,[!//
[!IF "SpiPhyUnitIndex = 'SPIPhy5'"!][!//
 (Spi_ModeType)SPI_SLAVE,[!//
[!ELSE!][!//
 (Spi_ModeType)SPI_MASTER,[!//
[!ENDIF!][!//
[!IF "SpiEnableHwDma = 'true'"!][!//
 (boolean)TRUE,[!//
[!ELSE!][!//
 (boolean)FALSE,[!//
[!ENDIF!][!//
[!IF "SpiEnableForIpc = 'true'"!][!//
 (boolean)TRUE,[!//
[!ELSE!][!//
 (boolean)FALSE,[!//
[!ENDIF!][!//
[!IF "SpiEnableLoopback = 'true'"!][!//
(boolean)TRUE[!//  
[!ELSE!][!//
(boolean)FALSE[!//
[!ENDIF!][!//
}[!IF "$numdevices>=$var"!],[!ENDIF!][!VAR "var"= "$var+1"!][!//
[!CR!][!ENDLOOP!][!//
};
[!ENDMACRO!][!//
[!//==================================================================================================
[!//
[!//==================Spi Configuration===============================================================
[!MACRO "Spi_ConfigurationInfo","VARIANT"="'PB'"!][!//
[!NOCODE!][!//
[!VAR "SpiDemErrorEnable" = "'false'"!][!//
[!IF "node:exists(SpiDemEventParameterRefs)"!][!//
[!VAR "SpiDemErrorEnable" = "'true'"!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!//

/* [!"@name"!] Configuration */
const Spi_ConfigType [!//
[!IF "(IMPLEMENTATION_CONFIG_VARIANT != 'VariantPreCompile' and IMPLEMENTATION_CONFIG_VARIANT != 'VariantLinkTime') and (variant:size() <= 1)"!]Spi_PBCfgVariantPredefined[!//
[!ELSE!][!"as:name(SpiDriver)"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][!ENDIF!] =
{
    [!"num:i(count(SpiDriver/SpiExternalDevice/*))"!]u,
    [!"num:i(num:i(count(SpiDriver/SpiChannel/*)) - 1)"!]u,
    [!"num:i(num:i(count(SpiDriver/SpiJob/*)) - 1)"!]u,
    [!"num:i(num:i(count(SpiDriver/SpiSequence/*)) - 1)"!]u,
    SpiChannelConfig_[!"$VARIANT"!][!"@index"!],
    SpiJobConfig_[!"$VARIANT"!][!"@index"!],
    SpiSequenceConfig_[!"$VARIANT"!][!"@index"!],
    &SpiAttributesConfig_[!"$VARIANT"!][!"@index"!],
    HWUnitConfig_[!"$VARIANT"!]
#if (SPI_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
    /**
    * @brief   DEM error parameters
    */
[!IF "$SpiDemErrorEnable"!][!//
[!IF "node:exists(SpiDemEventParameterRefs/SPI_E_HARDWARE_ERROR)"!][!//
[!IF "node:exists(node:ref(SpiDemEventParameterRefs/SPI_E_HARDWARE_ERROR))"!][!//
    ,{ (uint32)STD_ON, (uint32)DemConf_DemEventParameter_[!"node:name(node:ref(SpiDemEventParameterRefs/SPI_E_HARDWARE_ERROR))"!]} /* SPI_E_HARDWARE_ERROR parameters*/[!//
[!ELSE!][!//
[!ERROR "Invalid reference for SPI_E_HARDWARE_ERROR"!][!//
[!ENDIF!][!//
[!ELSE!][!//
    ,{ (uint32)STD_OFF, (uint32)0U} /* SPI_E_HARDWARE_ERROR parameters*/[!//
[!ENDIF!][!//
[!ELSE!][!//
    ,{ (uint32)STD_OFF, (uint32)0U}/* SPI_E_HARDWARE_ERROR parameters*/[!//
[!ENDIF!][!CR!][!//
#endif /* SPI_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF */
};
[!ENDMACRO!][!//
[!//==================================================================================================
[!ENDNOCODE!][!//

