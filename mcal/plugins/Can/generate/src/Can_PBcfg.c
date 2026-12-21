/**
*   @file    Can[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Can - module interface
*   @details Configuration Structures for PostBuild.
*
*   @addtogroup CAN_DRIVER
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : FLEXCAN
*   Dependencies         :
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifdef __cplusplus
extern "C"{
#endif

/**
*
* @page misra_violations MISRA-C:2004 violations
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and
* external) shall not rely
* on the significance of more than 31 characters. The used compilers use more than 31 chars for
* identifiers.
*
* @section [global]
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
* signifiance and case sensitivity are supported for external identifiers.
* The used compilers use more than 31 chars for identifiers.
*
* @section Can_PBcfg_c_REF_1
* Violates MISRA 2004 Advisory Rule 19.1,#include preceded by non preproc directives.
* This violation is not fixed since the inclusion of MemMap.h is as per Autosar requirement MEMMAP003.
*
* @section Can_PBcfg_c_REF_2
* Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
* There are different kinds of execution code sections.
*
* @section Can_PBcfg_c_REF_5
* Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer.
* This macro compute the address of any register by using the hardware ofsset of the controller. The address calculated as an unsigned int
* is passed to  a macro for initializing the pointer with that address. (ex: see REG_WRITE32 macro).
*
* @section Can_PBcfg_c_REF_4
* Violates MISRA 2004 Required Rule 8.10, external ... could be made static
* The respective code could not be made static because of layers architecture design of the driver.
*
* @section Can_PBcfg_c_REF_6
* Violates MISRA 2004 Required Rule 8.8, external object should be declared in one and only one file
*
*/

/*
   (CAN078) The code file structure shall not be defined within this specification completely.
            At this point it shall be pointed out that the code-file structure shall include the following file named: Can[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c.
            This file shall contain all post-build time configurable parameters.
   (CAN221) VariantPB: (Mix of precompile and Post Build multiple selectable configurable configurations.
*/
/**
* @file           Can[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Can.h"
#include "Can_IPW.h"

[!AUTOSPACING!]
[!NOCODE!]
/*
 Example 1 of valid configuration:
   Source Clock = 8MHz, Bit Rate = 1Mb/sec,
   CanControllerTimeQuanta  = 125ns
      -> Presclaer = 1, CanBit = 8Tq (these ale calculated in background)
   CanControllerPropSeg  = 3, CanControllerSeg1 = 0, CanControllerSeg2 = 1, CanControllerSyncJumpWidth = 0.

 Example 2 of valid configuration:
   Source Clock = 8MHz, Bit Rate = 125Kb/sec,
   CanControllerTimeQuanta  = 1000ns,
      -> Presclaer = 8, CanBit = 8Tq (these ale calculated in background)
   CanControllerPropSeg  = 0, CanControllerSeg1 = 2, CanControllerSeg2 = 2, CanControllerSyncJumpWidth = 2.
*/
[!ENDNOCODE!][!//

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/*
* @file           Can[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c
*/
#define CAN_VENDOR_ID_PBCFG_C                    212
#define CAN_MODULE_ID_PBCFG_C                    80
#define CAN_AR_RELEASE_MAJOR_VERSION_PBCFG_C     4
#define CAN_AR_RELEASE_MINOR_VERSION_PBCFG_C     4
#define CAN_AR_RELEASE_REVISION_VERSION_PBCFG_C  0
#define CAN_SW_MAJOR_VERSION_PBCFG_C             1
#define CAN_SW_MINOR_VERSION_PBCFG_C             1
#define CAN_SW_PATCH_VERSION_PBCFG_C             15

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/* Check if current file and Can.h header file are of the same vendor */
#if (CAN_VENDOR_ID_PBCFG_C != CAN_VENDOR_ID)
#error "Can[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c and Can.h have different vendor ids"
#endif
/* Check if current file and Can.h header file are of the same module */
#if (CAN_MODULE_ID_PBCFG_C != CAN_MODULE_ID)
#error "Can[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c and Can.h have different module ids"
#endif
/* Check if current file and Can.h header file are of the same Autosar version */
#if ((CAN_AR_RELEASE_MAJOR_VERSION_PBCFG_C != CAN_AR_RELEASE_MAJOR_VERSION) || \
     (CAN_AR_RELEASE_MINOR_VERSION_PBCFG_C != CAN_AR_RELEASE_MINOR_VERSION) || \
     (CAN_AR_RELEASE_REVISION_VERSION_PBCFG_C != CAN_AR_RELEASE_REVISION_VERSION))
  #error "AutoSar Version Numbers of Can[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c and Can.h are different"
#endif
/* Check if current file and Can.h header file are of the same Software version */
#if ((CAN_SW_MAJOR_VERSION_PBCFG_C != CAN_SW_MAJOR_VERSION) || \
     (CAN_SW_MINOR_VERSION_PBCFG_C != CAN_SW_MINOR_VERSION) || \
     (CAN_SW_PATCH_VERSION_PBCFG_C != CAN_SW_PATCH_VERSION))
       #error "Software Version Numbers of Can[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c and Can.h are different"
#endif

/* Check if current file and Can_IPW header file are of the same vendor */
#if (CAN_VENDOR_ID_PBCFG_C  != CAN_IPW_VENDOR_ID_H)
#error "Can_IPW.h and Can[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c have different vendor ids"
#endif
/* Check if current file and Can_IPW.h header file are of the same module */
#if (CAN_MODULE_ID_PBCFG_C != CAN_IPW_MODULE_ID_H)
#error "Can_IPW.h and Can[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c have different module ids"
#endif
/* Check if current file and CAN_IPW header file are of the same Autosar version */
#if ((CAN_AR_RELEASE_MAJOR_VERSION_PBCFG_C != CAN_IPW_AR_RELEASE_MAJOR_VERSION_H) || \
     (CAN_AR_RELEASE_MINOR_VERSION_PBCFG_C != CAN_IPW_AR_RELEASE_MINOR_VERSION_H) || \
     (CAN_AR_RELEASE_REVISION_VERSION_PBCFG_C != CAN_IPW_AR_RELEASE_REVISION_VERSION_H))
  #error "AutoSar Version Numbers of Can[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c and Can_IPW.h are different"
#endif
/* Check if current file and CAN_IPW header file are of the same Software version */
#if ((CAN_SW_MAJOR_VERSION_PBCFG_C != CAN_IPW_SW_MAJOR_VERSION_H) || \
     (CAN_SW_MINOR_VERSION_PBCFG_C != CAN_IPW_SW_MINOR_VERSION_H) || \
     (CAN_SW_PATCH_VERSION_PBCFG_C != CAN_IPW_SW_PATCH_VERSION_H))
       #error "Software Version Numbers of Can[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c and Can_IPW.h are different"
#endif

/*==================================================================================================
*                                   GLOBAL FUNCTION PROTOTYPES
==================================================================================================*/
#define CAN_START_SEC_CONFIG_DATA_UNSPECIFIED
/* @violates @ref Can_PBcfg_c_REF_2 MISRA 2004 Rule 19.15, Repeated include file MemMap.h  */
#include "Can_MemMap.h"
/* Check if current file and Can_MemMap.h header file are of the same version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if ((CAN_AR_RELEASE_MAJOR_VERSION_PBCFG_C != CAN_MEMMAP_AR_RELEASE_MAJOR_VERSION) || \
         (CAN_AR_RELEASE_MINOR_VERSION_PBCFG_C != CAN_MEMMAP_AR_RELEASE_MINOR_VERSION))
        #error "AutoSar Version Numbers of Can[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c and Can_MemMap.h are different"
    #endif
#endif
/**
@brief    Prototype of User Notifications
*/
[!NOCODE!][!INCLUDE "Can_NotifyCheck_Src.m"!][!ENDNOCODE!][!//
[!NOCODE!][!INCLUDE "Can_SourceClock.m"!][!ENDNOCODE!][!//

[!INDENT "0"!]
    [!CALL "Can_NotificationHandler"!]
[!ENDINDENT!]
/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

[!NOCODE!]
[!VAR "LoopVar"="0"!]
[!SELECT "CanConfigSet"!]
    [!VAR "HOHCount" = "num:i(count(CanHardwareObject/*))"!]
    [!VAR "additionalHTH" = "0"!]
    [!IF "(../CanGeneral/CanMultiplexedTransmission = 'true')"!]
        [!LOOP "CanHardwareObject/*"!]
            [!IF "(CanObjectType = 'TRANSMIT') and (node:value(CanHwObjectCount) > 1 )"!]
                [!VAR "additionalHTH" = "$additionalHTH + node:value(CanHwObjectCount) - 1 "!]
            [!ENDIF!]
        [!ENDLOOP!]
    [!ENDIF!]
[!ENDSELECT!]
[!VAR "MaxConfiguredMBs" = "num:i($additionalHTH + $HOHCount)"!]

[!SELECT "CanConfigSet"!]
    [!VAR "MaxObjectIdForReceiveHO" = "0"!]
    [!LOOP "CanHardwareObject/*"!]
        [!IF "CanObjectType = 'RECEIVE'"!]
            [!IF "$MaxObjectIdForReceiveHO < CanObjectId"!]
                [!VAR "MaxObjectIdForReceiveHO" = "CanObjectId"!]
            [!ENDIF!]
        [!ENDIF!]
    [!ENDLOOP!]
    [!LOOP "CanHardwareObject/*"!]
        [!IF "CanObjectType = 'TRANSMIT'"!]
            [!IF "$MaxObjectIdForReceiveHO >= CanObjectId"!]
                [!ERROR!]
                The HRH and HTH Ids are defined under two different name-spaces (Refer to CAN326).
                Example: HRH0-0, HRH1-1, HTH0-2, HTH1-3.
                The HRHs of all controllers are grouped before the HTHs of all controllers
                    (there must not be any HTH of any controller with an object ID lower than
                    that of any HRH configured for this driver).
                [!ENDERROR!]
            [!ENDIF!]
        [!ENDIF!]
    [!ENDLOOP!]
    [!LOOP "CanHardwareObject/*"!]
        [!IF "@index > 0"!]
          [!FOR "x" = "0" TO "num:i(@index)"!]
            [!IF "num:i(CanObjectId) = num:i(../*[position() = ($x+1)]/CanObjectId)"!]
                [!IF "contains(node:path(node:ref(CanControllerRef)), node:path(node:ref(../*[position() = ($x+1)]/CanControllerRef)))"!]
                [!ELSE!]
                    [!ERROR!]
                    If Multiplex transmission = ON, the Hardware Objects that has the same CanObjectId must refer to the same controller, and must be of type TRANSMIT.
                    CanHardwareOblect "[!"node:name(.)"!]" and "[!"node:name(../*[position() = ($x+1)])"!]" have the same CanObjectId but refer to different controllers.
                    [!ENDERROR!]
                [!ENDIF!]
            [!ENDIF!]
          [!ENDFOR!]
        [!ENDIF!]
    [!ENDLOOP!]
[!ENDSELECT!]

[!ENDNOCODE!]

/* This macro defines the total of HOH configured */
#define CAN_MAXMBCOUNT_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]  [!WS!][!"$MaxConfiguredMBs"!]U[!CR!]

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
[!/* This section is for global variables, local to this file */!][!//
[!VAR "Tsyncsegment" = "1"!][!/* Sync_seg has 1 Tq length */!][!//
[!NOCODE!][!//
[!/*
    Sync-seg = is the segment that is used to synchronise the nodes on the bus. A bit edge (if there is a data change) is expected during this segment.
    Prop-Seg = is a period of time that is used to compensate for physical delay times within the network.
    Phase-seg1 = is a buffer segment that may be lengthened during resynchronisation to compensate for oscillator drift and positive phase differences between the oscillators of the transmitting and receiving node(s).
    Phase-seg2 = is a buffer segment that may be shortened during resynchronisation (described below) to compensate for negative phase errors and oscillator drift.

    The Sample point is always at the end of Phase-seg1 and is the time at which the bus level is read and interpreted as the value of the current bit.
    Whether transmitting or receiving, all nodes on a single CAN bus must have the same nominal bit time. Bit time is programmable at each node on a CAN Bus and is a function
        of the period of the oscillator local to each node, the value that is user-programmed into a Baud Rate Prescaler (BRP) register in the controller at each node, and the programmed number of time quanta per bit.
    When any node receives a data frame or a remote frame, it is necessary for the receiver to synchronise with the transmitter.
        1. The first is hard synchronisation and occurs at Start-of-Frame (SOF).
        2. For subsequent bits in any received frame, if a bit edge does not occur in the Sync-seg segment of bit time, resynchronisation is automatically invoked and will shorten or lengthen the current bit time depending
            on where the edge occurs. The maximum amount by which the bit time is lengthened or shortened is determined by a user-programmable number of time quanta known as the Synchronisation Jump Width (SJW).
*/!]
[!ENDNOCODE!]

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
[!INDENT "0"!]
[!NOCODE!]
[!VAR "CanSyncSeg" = "1"!]
/* Nominal Bit Time */
[!VAR "CanPropSegN" = "1"!]
[!VAR "CanPhaseSeg1N" = "1"!]
[!VAR "CanPhaseSeg2N" = "1"!]
[!VAR "CanSJWN" = "1"!]
/* Data Bit Time */
[!VAR "CanPropSegD" = "1"!]
[!VAR "CanPhaseSeg1D" = "1"!]
[!VAR "CanPhaseSeg2D" = "1"!]
[!VAR "CanSJWD" = "1"!]

[!VAR "Can_aHwBufferConfig" = "''"!]
[!VAR "Can_aNumberOfMbUsed" = "''"!]
[!VAR "Can_aCtrlBlockArray" = "''"!][!// Create an array of Controller Configured that contain array of ram block.
[!VAR "Can_aCtrlMaxMbPerBlockArray" = "''"!][!// Create an array of Controller Configured that contain array Max Mbs of ram block.
[!/* Error Log */!]
[!SELECT "CanConfigSet"!]
    [!LOOP "node:order(./CanController/*, './CanControllerId')"!]
        [!VAR "CtrlID" = "num:i(./CanControllerId)"!]
        [!VAR "Suffix" = "substring-after(./CanHwChannel, '_')"!]
        [!IF "$Suffix = 'A'"!]
            [!VAR "CtrlhwOffsetIdx" = "0"!]
        [!ELSEIF "$Suffix = 'B'"!]
            [!VAR "CtrlhwOffsetIdx" = "1"!]
        [!ELSEIF "$Suffix = 'C'"!]
            [!VAR "CtrlhwOffsetIdx" = "2"!]
        [!ELSEIF "$Suffix = 'D'"!]
            [!VAR "CtrlhwOffsetIdx" = "3"!]
        [!ELSEIF "$Suffix = 'E'"!]
            [!VAR "CtrlhwOffsetIdx" = "4"!]
        [!ELSEIF "$Suffix = 'F'"!]
            [!VAR "CtrlhwOffsetIdx" = "5"!]
        [!ELSE!]
            [!VAR "CtrlhwOffsetIdx" = "0"!] [!// Default value if Suffix is invalid
        [!ENDIF!]
        [!VAR "MaxLegacyFifoFilterAvailable" = "num:i((ecu:list('Can.CanConfigSet.CanController.NoMB')[position() - 1 = $CtrlhwOffsetIdx] - 6) * 4)"!]
        [!IF "$MaxLegacyFifoFilterAvailable > 128"!]
            [!VAR "MaxLegacyFifoFilterAvailable" = "num:i(128)"!][!// max filters supported by hw is 128
        [!ENDIF!]
        [!VAR "CtrlFiFoFlag" = "0"!]
        [!VAR "HwBufferConfig" = "0"!]
        [!VAR "CtrlNumberOfMbUsed" = "0"!]
        [!VAR "CtrlHighestBlockConfig" = "num:i(0)"!]
        [!VAR "Can_aMaxMbPerBlock" = "'0x00 0x00 0x00 0x00 0x07 0x07 0x07 0x07'"!]
        [!VAR "Can_aMbConfigPerBlock" = "'0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00'"!]
        [!VAR "Can_aCtrlBlockArray" = "concat($Can_aCtrlBlockArray, $Can_aMbConfigPerBlock, '#')"!]
        [!VAR "CtrlFDUsed" = "node:exists(node:ref(./CanControllerDefaultBaudrate)/CanControllerFdBaudrateConfig)"!]
        [!IF "$CtrlFDUsed = 'true' and node:name(./CanRamBlock) = 'CanRamBlockSpecified'"!]
            [!VAR "PayloadLength" = "0"!]
            [!VAR "NumOfMbBlock" = "0"!][!// total number of MBs in blocks 0, 1, 2, 3
            [!FOR "i" = "1" TO "num:i(count(./CanRamBlock/*))"!]
                [!VAR "SubCan_aMaxMbPerBlockBefore" = "substring($Can_aMaxMbPerBlock, 1, num:i(($i - 1) * 5))"!]
                [!VAR "SubCan_aMaxMbPerBlockAfter" = "substring($Can_aMaxMbPerBlock, num:i($i * 5))"!]
                [!VAR "PayloadLength" = "substring-before(substring-after(./CanRamBlock/*[number($i)], '_'), '_')"!]
                [!IF "$PayloadLength = 8"!]
                    [!VAR "MaxMbForBlock" = "32"!]
                [!ELSEIF "$PayloadLength = 16"!]
                    [!VAR "MaxMbForBlock" = "21"!]
                [!ELSEIF "$PayloadLength = 32"!]
                    [!VAR "MaxMbForBlock" = "12"!]
                [!ELSEIF "$PayloadLength = 64"!]
                    [!VAR "MaxMbForBlock" = "7"!]
                [!ENDIF!]
                [!VAR "NumOfMbBlock" = "num:i($NumOfMbBlock + $MaxMbForBlock)"!]
                [!VAR "Can_aMaxMbPerBlock" = "text:join(concat($SubCan_aMaxMbPerBlockBefore, num:inttohex($MaxMbForBlock, 2), $SubCan_aMaxMbPerBlockAfter))"!]
            [!ENDFOR!]
			[!/*WARNING!]INFO : Can_aMaxMbPerBlock:  [!"$Can_aMaxMbPerBlock"!][!ENDWARNING*/!]
        [!ENDIF!]
        [!LOOP "node:order(../../CanHardwareObject/*[node:ref(./CanControllerRef)/CanControllerId = $CtrlID], './CanObjectId')"!]
            [!// Log Error FIFO
            [!IF "node:exists(node:ref(./CanControllerRef)/CanRxFiFo) and (./CanObjectType = 'RECEIVE') and $CtrlFiFoFlag = 0"!]
                [!VAR "CtrlFiFoFlag" = "1"!]
                [!VAR "HwFilterCount" = "num:i(count(./CanHwFilter/*))"!][!// Count number of Hw filter configured for HwObject
                [!IF "node:name(node:ref(./CanControllerRef)/CanRxFiFo) = 'CanLegacyFiFo'"!][!// Legacy FIFO
                    [!IF "./CanIdType = 'MIXED'"!]
                        [!ERROR!]
                            [!"@name"!] is configured with MIXED ID type, but Legacy FIFO does not support MIXED ID filtering.
                            MIXED ID filtering is only supported in Enhanced FIFO mode. Please enable Enhanced FIFO (CanEnhanceFiFo) for [!"node:ref(./CanControllerRef)/@name"!].
                        [!ENDERROR!]
                    [!ENDIF!]
                    [!VAR "HwBufferConfig" = "num:i($HwBufferConfig + 1)"!]
                    [!VAR "FIFOAcptMode" = "node:ref(./CanControllerRef)/CanRxFiFo/CanIdAcceptanceMode"!]
                    [!IF "node:value(./CanHwObjectCount) != 6"!]
                        [!ERROR!]
                            Since [!"@name"!] is used for Legacy FIFO, the CanHwObjectCount configured must be 6.
                        [!ENDERROR!]
                    [!ELSEIF "($FIFOAcptMode = 'FORMAT_A')"!]
                        [!VAR "max_HwFilter_Element" = "num:i($MaxLegacyFifoFilterAvailable)"!]
                        [!/*WARNING!]
                            INFO : CanHwChannel: [!"node:ref(./CanControllerRef)/CanHwChannel"!], HwFilterCount: [!"$HwFilterCount"!],MaxLegacyFifoFilterAvailable: [!"$MaxLegacyFifoFilterAvailable"!]
                        [!ENDWARNING*/!]
                        [!IF "($HwFilterCount mod 8) != 0 or $HwFilterCount > $max_HwFilter_Element"!]
                            [!ERROR!]
                                Since [!"@name"!] is used [!"$FIFOAcptMode"!] of Legacy FIFO, the CanHwFilter configured must be multiple of 8 and in range [8:[!"$max_HwFilter_Element"!]].
                            [!ENDERROR!]
                        [!ELSE!]
                            [!VAR "CtrlNumberOfMbUsed" = "num:i($CtrlNumberOfMbUsed + 6 + ($HwFilterCount div 4))"!]
                        [!ENDIF!]
                    [!ELSEIF "($FIFOAcptMode = 'FORMAT_B')"!]
                        [!VAR "max_HwFilter_Element" = "num:i($MaxLegacyFifoFilterAvailable * 2)"!]
                        [!IF "($HwFilterCount mod 16) != 0 or $HwFilterCount > $max_HwFilter_Element"!]
                            [!ERROR!]
                                Since [!"@name"!] is used [!"$FIFOAcptMode"!] of Legacy FIFO, the CanHwFilter configured must be multiple of 16 and in range [16:[!"$max_HwFilter_Element"!]]
                            [!ENDERROR!]
                        [!ELSE!]
                            [!VAR "CtrlNumberOfMbUsed" = "num:i($CtrlNumberOfMbUsed + 6 + ($HwFilterCount div 8))"!]
                        [!ENDIF!]
                    [!ELSEIF "($FIFOAcptMode = 'FORMAT_C')"!]
                        [!VAR "max_HwFilter_Element" = "num:i(num:i($MaxLegacyFifoFilterAvailable * 4))"!]
                        [!IF "($HwFilterCount mod 32) != 0 or $HwFilterCount > $max_HwFilter_Element"!]
                            [!ERROR!]
                                Since [!"@name"!] is used [!"$FIFOAcptMode"!] of Legacy FIFO, the CanHwFilter configured must be multiple of 32 and in range [32:[!"$max_HwFilter_Element"!]]
                            [!ENDERROR!]
                        [!ELSE!]
                            [!VAR "CtrlNumberOfMbUsed" = "num:i($CtrlNumberOfMbUsed + 6 + ($HwFilterCount div 16))"!]
                        [!ENDIF!]
                    [!ENDIF!]
                [!ELSEIF "node:name(node:ref(./CanControllerRef)/CanRxFiFo) = 'CanEnhanceFiFo'"!][!// Enhanced FIFO
                    [!IF "node:ref(./CanControllerRef)/CanRxFiFo/CanEnhancedSchemeType != 'MASK_FILTER_SCHEME'"!]
                        [!IF "(($HwFilterCount mod 2) != 0)"!]
                            [!ERROR!]
                                Since [!"@name"!] used as Enhanced FIFO,
                                for Enhance RxFifo Scheme Type is RANGE_FILTER_SCHEME or TWO_FILTER_SCHEME,
                                2 consecutive elements in CanHwFilter are used to configure for 1 enhance RxFiFo filter element
                                need to add/remove one element in CanHwFilter!
                            [!ENDERROR!]
                        [!ENDIF!]
                        [!VAR "HwFilterCount" = "num:i($HwFilterCount div 2)"!]
                    [!ENDIF!]
                    [!IF "(./CanIdType = 'STANDARD') and ((($HwFilterCount mod 2) != 0) or ($HwFilterCount < 2) or ($HwFilterCount > 128))"!]
                        [!ERROR!]
                            Since [!"@name"!] used Enhanced FIFO with STANDARD Message ID, the Enhance FIFO Filter Elements configured must be multiple of 2 and in range [2:128].
                            (for Enhance RxFifo Scheme Type is RANGE_FILTER_SCHEME or TWO_FILTER_SCHEME, 2 consecutive elements in CanHwFilter are used to configure for 1 Enhance FIFO Filter Element,
                            ID filter1 is CanHwFilterCode in the first element and  ID filter2 is CanHwFilterCode in second element).
                        [!ENDERROR!]
                    [!ELSEIF "(./CanIdType = 'MIXED')"!]
                        [!/* For MIXED ID type, count extended and standard filters separately */!]
                        [!VAR "mixedExtCount" = "num:i(0)"!]
                        [!VAR "mixedStdCount" = "num:i(0)"!]
                        [!LOOP "./CanHwFilter/*"!]
                            [!IF "node:value(./CanHwFilterCode) > num:hextoint('0x7FF')"!]
                                [!VAR "mixedExtCount" = "num:i($mixedExtCount + 1)"!]
                            [!ELSE!]
                                [!VAR "mixedStdCount" = "num:i($mixedStdCount + 1)"!]
                            [!ENDIF!]
                        [!ENDLOOP!]
                        [!IF "$mixedExtCount < 1"!]
                            [!ERROR!]
                                Since [!"@name"!] used Enhanced FIFO with MIXED Message ID, there must be at least 1 Extended ID filter element.
                                Extended ID filters are placed first in the Enhanced Rx FIFO filter region.
                            [!ENDERROR!]
                        [!ENDIF!]
                        [!IF "($mixedStdCount mod 2) != 0"!]
                            [!ERROR!]
                                Since [!"@name"!] used Enhanced FIFO with MIXED Message ID, the number of Standard ID filter elements must be even
                                (hardware constraint: Standard filter count = 2 x (NFE - NEXIF + 1)).
                                Current Standard ID filter count is [!"$mixedStdCount"!], please add or remove one Standard ID filter.
                            [!ENDERROR!]
                        [!ENDIF!]
                        [!IF "($HwFilterCount < 1) or ($HwFilterCount > 128)"!]
                            [!ERROR!]
                                Since [!"@name"!] used Enhanced FIFO with MIXED Message ID hence the Enhance FIFO Filter Elements configured must be in range [1:128]
                                (for Enhance RxFifo Scheme Type is RANGE_FILTER_SCHEME or TWO_FILTER_SCHEME, 2 consecutive elements in CanHwFilter are used to configure for 1 Enhance FIFO Filter Element,
                                ID filter1 is CanHwFilterCode in the first element and  ID filter2 is CanHwFilterCode in second element).
                            [!ENDERROR!]
                        [!ENDIF!]
                    [!ELSEIF "(./CanIdType = 'EXTENDED') and (($HwFilterCount < 1) or ($HwFilterCount > 64))"!]
                        [!ERROR!]
                            Since [!"@name"!] used Enhanced FIFO with EXTENDED Message ID hence the Enhance FIFO Filter Elements configured must be in range [1:64]
                            (for Enhance RxFifo Scheme Type is RANGE_FILTER_SCHEME or TWO_FILTER_SCHEME, 2 consecutive elements in CanHwFilter are used to configure for 1 Enhance FIFO Filter Element,
                            ID filter1 is CanHwFilterCode in the first element and  ID filter2 is CanHwFilterCode in second element).
                        [!ENDERROR!]
                    [!ELSEIF "node:value(./CanHwObjectCount) > num:i(ecu:get('Can.CanConfigSet.CanRxFiFoEnhancedDeep'))"!]
                        [!ERROR!]
                            Since [!"@name"!] is used for Enhanced FIFO, the Depth of Enhance FIFO is [!"ecu:get('Can.CanConfigSet.CanRxFiFoEnhancedDeep')"!].
                        [!ENDERROR!]
                    [!ENDIF!]
                [!ENDIF!]
            [!ELSE!]
                [!// Log Error CAN FD
                [!IF "(./CanObjectType = 'RECEIVE') and (./CanIdType = 'MIXED')"!]
                    [!ERROR!]
                        [!"@name"!] is configured with MIXED ID type, but RX normal mailbox does not support MIXED ID filtering.
                        MIXED ID filtering is only supported in Enhanced FIFO mode. Please enable Enhanced FIFO (CanEnhanceFiFo) for [!"node:ref(./CanControllerRef)/@name"!].
                    [!ENDERROR!]
                [!ELSEIF "(./CanObjectType = 'RECEIVE') and (node:value(./CanHwObjectCount) > 1)"!]
                    [!ERROR!]
                        Since [!"@name"!] is used for Rx normal buffer, the CanHwObjectCount configured must be 1.
                    [!ENDERROR!]
                [!ELSEIF "$CtrlFDUsed = 'true'"!]
                    [!IF "node:name(node:ref(./CanControllerRef)/CanRamBlock) = 'CanRamBlockUnified'"!][!// Can FD Ram Block Unified
                        [!VAR "HwBufferConfig" = "num:i($HwBufferConfig + ./CanHwObjectCount)"!]
                        [!VAR "CtrlNumberOfMbUsed" = "num:i($CtrlNumberOfMbUsed + ./CanHwObjectCount)"!]
                    [!ELSE!][!// Can FD Ram Block specified
                        [!VAR "CtrlRamBlockIdx" = "substring-after(./CanHwObjectUsesBlock, 'CAN_RAM_BLOCK_')"!]
                        [!VAR "SubCan_aMbConfigPerBlockBefore" = "substring($Can_aMbConfigPerBlock, 1, num:i($CtrlRamBlockIdx * 5))"!]
                        [!VAR "SubCan_aMbConfigPerBlockAfter" = "substring($Can_aMbConfigPerBlock, num:i(($CtrlRamBlockIdx + 1) * 5))"!]
                        [!VAR "MbConfig" = "text:split($Can_aMbConfigPerBlock)[position() - 1 = number($CtrlRamBlockIdx)]"!]
                        [!VAR "MaxMb" = "text:split($Can_aMaxMbPerBlock)[position() - 1 = number($CtrlRamBlockIdx)]"!]
                        [!VAR "MbConfig" = "num:i(num:hextoint($MbConfig) + node:value(./CanHwObjectCount))"!]
                        [!IF "$CtrlRamBlockIdx = 4"!]
                            [!IF "$NumOfMbBlock = 128"!]
                                [!ERROR!]
                                    The Message Buffers reserved for four first block (0, 1, 2, 3) is [!"num:i($NumOfMbBlock)"!], is maximum MBs supported by
                                    [!"node:name(node:ref(CanControllerRef))"!]. To select lower block or remove [!"node:name(.)"!] will be resolved error.
                                [!ENDERROR!]
                            [!ELSEIF "num:i($NumOfMbBlock + $MbConfig) > 128"!]
                                [!ERROR!]
                                    [!"node:name(.)"!] assigned to [!"./CanHwObjectUsesBlock"!] is taken over than the maximum MBs supported by
                                    [!"node:name(node:ref(CanControllerRef))"!]. To reduce CanHwObjectCount value or remove [!"node:name(.)"!] or refer to other Controller will be resolved error.
                                [!ENDERROR!]
                            [!ENDIF!]
                        [!ELSEIF "$CtrlRamBlockIdx = 5"!]
                            [!IF "num:i($NumOfMbBlock  + 7)= 128"!]
                                [!ERROR!]
                                    The Message Buffers reserved for five first block (0, 1, 2, 3, 4) is [!"num:i($NumOfMbBlock  + 7)"!], is maximum MBs supported by
                                    [!"node:name(node:ref(CanControllerRef))"!]. To select lower block or remove [!"node:name(.)"!] will be resolved error.
                                [!ENDERROR!]
                            [!ELSEIF "num:i($NumOfMbBlock  + 7 + $MbConfig) > 128"!]
                                [!ERROR!]
                                    [!"node:name(.)"!] assigned to [!"./CanHwObjectUsesBlock"!] is taken over than the maximum MBs supported by
                                    [!"node:name(node:ref(CanControllerRef))"!]. To reduce CanHwObjectCount value or remove [!"node:name(.)"!] or refer to other Controller will be resolved error.
                                [!ENDERROR!]
                            [!ENDIF!]
                        [!ELSEIF "$CtrlRamBlockIdx = 6"!]
                            [!IF "num:i($NumOfMbBlock  + 2 * 7)= 128"!]
                                [!ERROR!]
                                    The Message Buffers reserved for six first block (0, 1, 2, 3, 4, 5) is [!"num:i($NumOfMbBlock  + 2 * 7)"!], is maximum MBs supported by
                                    [!"node:name(node:ref(CanControllerRef))"!]. To select lower block or remove [!"node:name(.)"!] will be resolved error.
                                [!ENDERROR!]
                            [!ELSEIF "num:i($NumOfMbBlock  + 2 * 7 + $MbConfig) > 128"!]
                                [!ERROR!]
                                    [!"node:name(.)"!] assigned to [!"./CanHwObjectUsesBlock"!] is taken over than the maximum MBs supported by
                                    [!"node:name(node:ref(CanControllerRef))"!]. To reduce CanHwObjectCount value or remove [!"node:name(.)"!] or refer to other Controller will be resolved error.
                                [!ENDERROR!]
                            [!ENDIF!]
                        [!ELSEIF "$CtrlRamBlockIdx = 7"!]
                            [!IF "num:i($NumOfMbBlock  + 3 * 7)= 128"!]
                                [!ERROR!]
                                    The Message Buffers reserved for seven first block (0, 1, 2, 3, 4, 5, 6) is [!"num:i($NumOfMbBlock  + 3 * 7)"!], is maximum MBs supported by
                                    [!"node:name(node:ref(CanControllerRef))"!]. To select lower block or remove [!"node:name(.)"!] will be resolved error.
                                [!ENDERROR!]
                            [!ELSEIF "num:i($NumOfMbBlock  + 3 * 7 + $MbConfig) > 128"!]
                                [!ERROR!]
                                    [!"node:name(.)"!] assigned to [!"./CanHwObjectUsesBlock"!] is taken over than the maximum MBs supported by
                                    [!"node:name(node:ref(CanControllerRef))"!]. To reduce CanHwObjectCount value or remove [!"node:name(.)"!] or refer to other Controller will be resolved error.
                                [!ENDERROR!]
                            [!ENDIF!]
                        [!ELSEIF "$MbConfig > num:hextoint($MaxMb)"!]
                            [!ERROR!]
                                The total of Message Buffer configured for is [!"$MbConfig"!], that is over than the max Message Buffer
                                required [!"num:hextoint($MaxMb)"!] in [!"./CanHwObjectUsesBlock"!]. [!"node:name(.)"!] should be reduce CanHwObjectCount value or
                                assign to other block.
                            [!ENDERROR!]
                        [!ENDIF!]
                        [!IF "$CtrlRamBlockIdx > $CtrlHighestBlockConfig"!][!VAR "CtrlHighestBlockConfig" = "$CtrlRamBlockIdx"!][!ENDIF!]
                        [!VAR "Can_aMbConfigPerBlock" = "text:join(concat($SubCan_aMbConfigPerBlockBefore, num:inttohex($MbConfig, 2), $SubCan_aMbConfigPerBlockAfter))"!]
                        [!/*WARNING!][INFO]Can_aMbConfigPerBlock :[!"$Can_aMbConfigPerBlock"!][!ENDWARNING*/!][!//
                        [!VAR "HwBufferConfig" = "num:i($HwBufferConfig + ./CanHwObjectCount)"!]
                    [!ENDIF!]
                [!ELSE!]
                    [!VAR "HwBufferConfig" = "num:i($HwBufferConfig + ./CanHwObjectCount)"!]
                    [!VAR "CtrlNumberOfMbUsed" = "num:i($CtrlNumberOfMbUsed + ./CanHwObjectCount)"!]
                [!ENDIF!]
            [!ENDIF!]
        [!ENDLOOP!]
        [!IF "node:exists(./CanRxFiFo) and $CtrlFiFoFlag = 0"!]
            [!ERROR!]
                Since CanRxFiFo is enabled, there must be at least 1 CanHwObject with CanObjectType like RECEIVE configured for [!"node:name(.)"!].
            [!ENDERROR!]
        [!ENDIF!]
        [!IF "$CtrlFDUsed = 'true' and node:name(./CanRamBlock) = 'CanRamBlockSpecified'"!]
            [!IF "$CtrlHighestBlockConfig = 7"!]
                [!VAR "MbUsed" = "text:split($Can_aMbConfigPerBlock)[position() - 1 = number($CtrlHighestBlockConfig)]"!]
                [!VAR "CtrlNumberOfMbUsed" = "num:i($NumOfMbBlock + 3 * 7 + num:hextoint($MbUsed))"!]
            [!ELSEIF "$CtrlHighestBlockConfig = 6"!]
                [!VAR "MbUsed" = "text:split($Can_aMbConfigPerBlock)[position() - 1 = number($CtrlHighestBlockConfig)]"!]
                [!VAR "CtrlNumberOfMbUsed" = "num:i($NumOfMbBlock + 2 * 7 + num:hextoint($MbUsed))"!]
            [!ELSEIF "$CtrlHighestBlockConfig = 5"!]
                [!VAR "MbUsed" = "text:split($Can_aMbConfigPerBlock)[position() - 1 = number($CtrlHighestBlockConfig)]"!]
                [!VAR "CtrlNumberOfMbUsed" = "num:i($NumOfMbBlock + 7 + num:hextoint($MbUsed))"!]
            [!ELSEIF "$CtrlHighestBlockConfig = 4"!]
                [!VAR "MbUsed" = "text:split($Can_aMbConfigPerBlock)[position() - 1 = number($CtrlHighestBlockConfig)]"!]
                [!VAR "CtrlNumberOfMbUsed" = "num:i($NumOfMbBlock + num:hextoint($MbUsed))"!]
            [!ELSEIF "$CtrlHighestBlockConfig = 3"!]
                [!VAR "MbUsed" = "text:split($Can_aMbConfigPerBlock)[position() - 1 = number($CtrlHighestBlockConfig)]"!]
                [!FOR "i" = "1" TO "$CtrlHighestBlockConfig"!]
                    [!VAR "Temp" = "text:split($Can_aMaxMbPerBlock)[number($i)]"!]
                    [!VAR "CtrlNumberOfMbUsed" = "$CtrlNumberOfMbUsed + num:hextoint($Temp)"!]
                [!ENDFOR!]
                [!VAR "CtrlNumberOfMbUsed" = "num:i($CtrlNumberOfMbUsed + num:hextoint($MbUsed))"!]
            [!ELSEIF "$CtrlHighestBlockConfig = 2"!]
                [!VAR "MbUsed" = "text:split($Can_aMbConfigPerBlock)[position() - 1 = number($CtrlHighestBlockConfig)]"!]
                [!FOR "i" = "1" TO "$CtrlHighestBlockConfig"!]
                    [!VAR "Temp" = "text:split($Can_aMaxMbPerBlock)[number($i)]"!]
                    [!VAR "CtrlNumberOfMbUsed" = "$CtrlNumberOfMbUsed + num:hextoint($Temp)"!]
                [!ENDFOR!]
                [!VAR "CtrlNumberOfMbUsed" = "num:i($CtrlNumberOfMbUsed + num:hextoint($MbUsed))"!]
                [!/*WARNING!][INFO block0~2]CtrlNumberOfMbUsed :[!"$CtrlNumberOfMbUsed"!][!ENDWARNING*/!][!//
            [!ELSEIF "$CtrlHighestBlockConfig = 1"!]
                [!VAR "MbUsed" = "text:split($Can_aMbConfigPerBlock)[position() - 1 = number($CtrlHighestBlockConfig)]"!]
                [!FOR "i" = "1" TO "$CtrlHighestBlockConfig"!]
                    [!VAR "Temp" = "text:split($Can_aMaxMbPerBlock)[number($i)]"!]
                    [!VAR "CtrlNumberOfMbUsed" = "$CtrlNumberOfMbUsed + num:hextoint($Temp)"!]
                [!ENDFOR!]
                [!VAR "CtrlNumberOfMbUsed" = "num:i($CtrlNumberOfMbUsed + num:hextoint($MbUsed))"!]
            [!ELSEIF "$CtrlHighestBlockConfig = 0"!]
                [!VAR "MbUsed" = "text:split($Can_aMbConfigPerBlock)[position() - 1 = number($CtrlHighestBlockConfig)]"!]
                [!VAR "CtrlNumberOfMbUsed" = "num:i($CtrlNumberOfMbUsed + num:hextoint($MbUsed))"!]
            [!ENDIF!]
        [!ENDIF!]
        [!/*
            In case, only one HwObject configured for Enhance FIFO and this is not counted as a MB taken control by MCR_MAXMB
            CtrlNumberOfMbUsed is set to be 1 to avoid overwritten MCR register during initialization.
        */!]
        [!IF "$CtrlNumberOfMbUsed = 0"!][!VAR "CtrlNumberOfMbUsed" = "num:i(1)"!][!ENDIF!]
        [!VAR "Can_aHwBufferConfig" = "concat($Can_aHwBufferConfig, $HwBufferConfig, '#')"!]
        [!VAR "Can_aNumberOfMbUsed" = "concat($Can_aNumberOfMbUsed, $CtrlNumberOfMbUsed, '#')"!]
        [!VAR "Can_aCtrlMaxMbPerBlockArray" = "concat($Can_aCtrlMaxMbPerBlockArray, $Can_aMaxMbPerBlock, '#')"!]
    [!ENDLOOP!]
    [!/*WARNING!]
        INFO : Can_aHwBufferConfig:  [!"$Can_aHwBufferConfig"!] Can_aNumberOfMbUsed:[!"$Can_aNumberOfMbUsed"!]
    [!ENDWARNING*/!]
[!ENDSELECT!]
[!ENDNOCODE!]

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/* golbal RX MB mask config when BCC is enable*/
#if CAN_BCC_SUPPORT_ENABLE == STD_ON
[!SELECT "CanConfigSet"!]
    [!VAR "CSET_NR" = "num:i(0)"!]
    [!INDENT "0"!]
    static const Can_IdType Can_FilterMasks[!"$CSET_NR"!]_PB[CAN_MAXFILTERCOUNT_[!"$CSET_NR"!]] =
    {
        [!INDENT "4"!]
        [!VAR "END_COMMA"="0"!][!//
        [!VAR "Can_ProcessedControllers" = "'0 0 0 0 0'"!][!//
        [!LOOP "node:order(./CanHardwareObject/*[./CanObjectType = 'RECEIVE'], './CanObjectId')"!][!//
            [!VAR "FIFOEnable" = "node:exists(node:ref(CanControllerRef)/CanRxFiFo)"!][!//
            [!VAR "filtermaskcount"="num:i(count(./CanHwFilter/*))"!][!//
            [!VAR "BCCStatus" = "node:value(node:ref(CanControllerRef)/CanBccSupport)"!][!//
            [!VAR "ControllerID" = "node:value(node:ref(CanControllerRef)/CanControllerId)"!][!//
            [!VAR "HWObjectID" = "node:value(./CanObjectId)"!][!//
            [!VAR "GlobalMaskCtrlIDFlag" = "text:split($Can_ProcessedControllers)[position() - 1 = $ControllerID]"!][!//
            [!/*WARNING!]INFO : CanHwChannel: [!"node:ref(./CanControllerRef)/CanHwChannel"!], filtermaskcount: [!"$filtermaskcount"!],ControllerID: [!"$ControllerID"!],BCCStatus [!"$BCCStatus"!],Can_ProcessedControllers [!"$Can_ProcessedControllers"!]
            [!ENDWARNING*/!][!//
            [!IF "($FIFOEnable = 'false') and ($BCCStatus = 'true') and ($GlobalMaskCtrlIDFlag = 0)"!][!//
                [!IF "($filtermaskcount != 1) "!][!//
                    [!ERROR!]
                    "ControllerID: [!"$ControllerID"!], HWObjectID: [!"$HWObjectID"!] CanHwFilter must configure exactly one Hw filter as global mask when RX MB is configured and global mask is enable  "
                    [!ENDERROR!]
                [!ELSE!][!//
                        [!VAR "CanHwFilterMask" = "node:value(./CanHwFilter/*[number(1)]/CanHwFilterMask)"!]
                        [!INDENT "4"!]
                        (Can_IdType)[!"num:inttohex($CanHwFilterMask)"!]U, /*ControllerID: [!"$ControllerID"!], HWObjectID: [!"$HWObjectID"!]*/
                        [!ENDINDENT!][!//
                        [!VAR "Can_ProcessedControllers" = "concat(substring($Can_ProcessedControllers, 1, $ControllerID * 2),'1',substring($Can_ProcessedControllers, $ControllerID * 2 + 2))"!][!//
                [!ENDIF!][!//
            [!ENDIF!][!//
        [!ENDLOOP!][!//
        [!ENDINDENT!]
    };
    [!ENDINDENT!]
[!ENDSELECT!]
#endif

[!SELECT "CanConfigSet"!]
    #define NULL_VAL (uint16)0U
    [!LOOP "node:order(./CanController/*, './CanControllerId')"!]
        [!VAR "CtrlID" = "num:i(./CanControllerId)"!]
        [!/*VAR "CtrHwOjb" = "num:i(substring-after(CanHwChannel, 'FLEXCAN_'))"*/!]
        [!/*VAR "CtrHwOjb" = "num:i(substring(CanHwChannel, string-length(CanHwChannel) - 1) - '65')"*/!]
        [!VAR "CanFDEnable" = "'false'"!]
        [!VAR "CanBlockSpecified" = "'false'"!]
        [!IF "node:exists(node:ref(./CanControllerDefaultBaudrate)/CanControllerFdBaudrateConfig)"!]
            [!VAR "CanFDEnable" = "'true'"!]
        [!ENDIF!]
        [!VAR "PayloadLength" = "8"!]
        [!VAR "HwBufferCount" = "text:split($Can_aHwBufferConfig, '#')[position() - 1 = $CtrlID]"!]
        [!/*WARNING!]
            INFO :CtrlID : [!"$CtrlID"!] HwBufferCount:  [!"$HwBufferCount"!]
        [!ENDWARNING*/!]
        [!VAR "Can_aControllerHwBufferAddr" = "'0x0080 0x0080 0x0080 0x0080 0x0080 0x0080 0x0080 0x0080'"!]
        [!VAR "SubCan_aControllerHwBufferAddrBefore" = "substring($Can_aControllerHwBufferAddr, 1, num:i($CtrlID * 7))"!]
        [!VAR "SubCan_aControllerHwBufferAddrAfter" = "substring($Can_aControllerHwBufferAddr, num:i(($CtrlID + 1) * 7))"!]
        [!VAR "Can_aRamBlockAddr" = "'0x0080 0x0280 0x0480 0x0680 0x1000 0x1200 0x1400 0x1600'"!][!// Specify the Address start of each block
        [!VAR "Can_aRamBlockAddrUpdate" = "'0x0080 0x0280 0x0480 0x0680 0x1000 0x1200 0x1400 0x1600'"!][!// Get Address of buffer in each block and update the new one then.
        [!IF "$HwBufferCount > 0"!]
            /**
            *   @brief  Hardware Buffer Address of [!"@name"!]
            */
            [!INDENT "4"!]
            [!VAR "HwBufferIdx" = "0"!]
            [!VAR "CtrlFiFoFlag" = "0"!]
            [!VAR "CtrlRamBlockIdx" = "0"!]
            [!VAR "Suffix" = "substring-after(./CanHwChannel, '_')"!]
            [!IF "$Suffix = 'A'"!]
                [!VAR "CtrlhwOffsetIdx" = "0"!]
            [!ELSEIF "$Suffix = 'B'"!]
                [!VAR "CtrlhwOffsetIdx" = "1"!]
            [!ELSEIF "$Suffix = 'C'"!]
                [!VAR "CtrlhwOffsetIdx" = "2"!]
            [!ELSEIF "$Suffix = 'D'"!]
                [!VAR "CtrlhwOffsetIdx" = "3"!]
            [!ELSEIF "$Suffix = 'E'"!]
                [!VAR "CtrlhwOffsetIdx" = "4"!]
            [!ELSEIF "$Suffix = 'F'"!]
                [!VAR "CtrlhwOffsetIdx" = "5"!]
            [!ELSE!]
                [!VAR "CtrlhwOffsetIdx" = "0"!] [!// Default value if Suffix is invalid
            [!ENDIF!]
            [!VAR "CtrlRamSizeMax" = "num:i(text:split(ecu:get('Can.CanConfigSet.CanController.NoMB'), ',')[position() - 1 = $CtrlhwOffsetIdx] * 16 + num:hextoint('0x80'))"!]
            [!VAR "CtrlExpandedRamSizeMax" = "num:i(num:hextoint('0x1000') + num:hextoint('0x200') * 4)"!][!// Expended Message Buffer size
            [!LOOP "node:order(../../CanHardwareObject/*[node:ref(./CanControllerRef)/CanControllerId = $CtrlID], './CanObjectId')"!]
                [!VAR "ObjectFilterCount" = "num:i(count(./CanHwFilter/*))"!]
                [!IF "$CanFDEnable = 'false'"!][!// CAN Classic
                    [!VAR "CtrlMbAddr" = "text:split($Can_aControllerHwBufferAddr)[position() - 1 = $CtrlID]"!]
                    [!/*WARNING!]
                        DEBUG: Classic CAN legacy fifo MB addr  CtrlID : [!"$CtrlID"!],CtrlMbAddr: [!"$CtrlMbAddr"!], CtrlRamSizeMax: [!"$CtrlRamSizeMax"!]
                        [!INFO : CanHwChannel: [!"node:ref(./CanControllerRef)/CanHwChannel"!], Suffix: [!"$Suffix"!],CtrlhwOffsetIdx:[!"$CtrlhwOffsetIdx"!]!]
                    [!ENDWARNING*/!]
                    [!IF "node:exists(node:ref(CanControllerRef)/CanRxFiFo) and ($CtrlFiFoFlag = 0)"!]
                        [!VAR "CtrlFiFoFlag" = "1"!]
                        [!IF "node:name(node:ref(CanControllerRef)/CanRxFiFo) = 'CanLegacyFiFo'"!]
                            [!VAR "HwBufferIdx" = "num:i($HwBufferIdx + 1)"!]
                            [!VAR "OffsetValue" = "$CtrlMbAddr"!]
                            [!/*(uint32)[!"$OffsetValue"!]U[!IF "$HwBufferIdx < $HwBufferCount"!],[!ENDIF!][!CR!]*/!]
                            [!IF "$HwBufferIdx <= $HwBufferCount"!]
                                #define CAN_U32HWBUFFERADDR_[!"$CtrlID"!]_[!"num:i($HwBufferIdx - 1)"!] (uint16)[!"$OffsetValue"!]U
                            [!ENDIF!]
                            [!IF "node:ref(./CanControllerRef)/CanRxFiFo/CanIdAcceptanceMode = 'FORMAT_A'"!]
                                [!VAR "ObjectFilterCount" = "$ObjectFilterCount"!]
                            [!ELSEIF "node:ref(./CanControllerRef)/CanRxFiFo/CanIdAcceptanceMode = 'FORMAT_B'"!]
                                [!VAR "ObjectFilterCount" = "num:i($ObjectFilterCount div 2)"!]
                            [!ELSEIF "node:ref(./CanControllerRef)/CanRxFiFo/CanIdAcceptanceMode = 'FORMAT_C'"!]
                                [!VAR "ObjectFilterCount" = "num:i($ObjectFilterCount div 4)"!]
                            [!ENDIF!]
                            [!VAR "Can_aControllerHwBufferAddr" = "text:join(concat($SubCan_aControllerHwBufferAddrBefore, num:inttohex(num:hextoint($CtrlMbAddr) + 6 * (8 + $PayloadLength) + 4 * $ObjectFilterCount, 4), $SubCan_aControllerHwBufferAddrAfter))"!]
                            [!/*WARNING!]
                                INFO: Classic CAN legacy fifo CtrlID:[!"$CtrlID"!] HwBufferIdx:[!"$HwBufferIdx"!] Can_aControllerHwBufferAddr:[!"$Can_aControllerHwBufferAddr"!]
                            [!ENDWARNING*/!]
                        [!ENDIF!]
                    [!ELSE!]
                        [!FOR "i" = "1" TO "node:value(./CanHwObjectCount)"!]
                            [!VAR "HwBufferIdx" = "num:i($HwBufferIdx + 1)"!]
                            [!VAR "OffsetValue" = "$CtrlMbAddr"!]
                            [!/*(uint32)[!"$OffsetValue"!]U[!IF "$HwBufferIdx < $HwBufferCount"!],[!ENDIF!][!CR!]*/!]
                            [!IF "$HwBufferIdx <= $HwBufferCount"!]
                                #define CAN_U32HWBUFFERADDR_[!"$CtrlID"!]_[!"num:i($HwBufferIdx - 1)"!] (uint16)[!"$OffsetValue"!]U
                            [!ENDIF!]
                            [!IF "$CtrlRamSizeMax < num:i(num:hextoint($CtrlMbAddr) + 8 + $PayloadLength)"!]
                                [!ERROR!]
                                    [!"node:name(.)"!] with payload length ([!"num:i($PayloadLength)"!]) refered to [!"node:name(node:ref(./CanControllerRef))"!] is out of
                                    the Max Message Buffer required. To reduce the value of CanHwObjectCount or assign Object to another Controller will be resolved error.
                                [!ENDERROR!]
                            [!ENDIF!]
                            [!VAR "CtrlMbAddr" = "num:inttohex(num:hextoint($CtrlMbAddr) + 8 + $PayloadLength, 4)"!]
                        [!ENDFOR!]
                        [!VAR "Can_aControllerHwBufferAddr" = "text:join(concat($SubCan_aControllerHwBufferAddrBefore, $CtrlMbAddr, $SubCan_aControllerHwBufferAddrAfter))"!]
                    [!ENDIF!]
                [!ELSE!][!// CAN FD
                    [!IF "node:exists(node:ref(./CanControllerRef)/CanRxFiFo) and ($CtrlFiFoFlag = 0)"!][!// Object used for Enhance FIFO, that isn't palce in Mb ram
                        [!VAR "CtrlFiFoFlag" = "1"!]
                        [!/*VAR "EnhanceFifoBaseAddr" = "0x2000"*/!] [!// Base address of Enhanced FIFO
                    [!ELSE!]
                        [!IF "node:name(node:ref(./CanControllerRef)/CanRamBlock) = 'CanRamBlockUnified'"!]
                            [!VAR "PayloadLength" = "substring-before(substring-after(node:ref(./CanControllerRef)/CanRamBlock/CanBlockUnifiedPayloadLength,'_'),'_')"!]
                            [!FOR "i" = "1" TO "node:value(./CanHwObjectCount)"!]
                                [!VAR "CtrlMbAddr" = "text:split($Can_aControllerHwBufferAddr)[position() - 1 = $CtrlID]"!]
                                [!VAR "CtrlBlockAddrCurr" = "text:split($Can_aRamBlockAddr)[position() - 1 = number($CtrlRamBlockIdx)]"!][!// Address Start of current block
                                [!VAR "CanBlockSizeMax" = "num:hextoint('0x200') + num:hextoint($CtrlBlockAddrCurr)"!][!// size of each block
                                [!VAR "HwBufferIdx" = "num:i($HwBufferIdx + 1)"!]
                                [!VAR "OffsetValue" = "$CtrlMbAddr"!]
                                [!/*(uint32)[!"$OffsetValue"!]U[!IF "$HwBufferIdx < $HwBufferCount"!],[!ENDIF!][!CR!]*/!]
                                [!IF "$HwBufferIdx <= $HwBufferCount"!]
                                #define CAN_U32HWBUFFERADDR_[!"$CtrlID"!]_[!"num:i($HwBufferIdx - 1)"!] (uint16)[!"$OffsetValue"!]U
                                [!ENDIF!]
                                [!IF "$PayloadLength = 8"!][!// Payload length is 8
                                    [!IF "$CtrlRamSizeMax < num:i(num:hextoint($CtrlMbAddr) + 8 + $PayloadLength)"!]
                                        [!ERROR!]
                                            [!"node:name(.)"!] with payload length ([!"num:i($PayloadLength)"!]) refered to [!"node:name(node:ref(./CanControllerRef))"!] is out of
                                            the Max Message Buffer required. To reduce the value of CanHwObjectCount or assign [!"node:name(.)"!] to another Controller will be resolved error.
                                        [!ENDERROR!]
                                    [!ENDIF!]
                                    [!VAR "CtrlMbAddr" = "num:inttohex(num:hextoint($CtrlMbAddr) + 8 + $PayloadLength, 4)"!]
                                [!ELSE!][!// Payload length over than 8, there remaining spaces that does not fit for a Mb. So, the spaces will be ignored and move Mb to next block.
                                    [!IF "(node:ref(./CanControllerRef)/CanHwChannel = text:split(ecu:get('Can.CanConfigSet.CanExpandedMBMemoryList'), ',')[position() - 1 = $CtrlhwOffsetIdx]) and $PayloadLength = 64"!]
                                        [!IF "$CtrlExpandedRamSizeMax < num:i(num:hextoint($CtrlMbAddr) + 8 + $PayloadLength)"!]
                                            [!ERROR!]
                                                [!"node:name(.)"!] with payload length ([!"num:i($PayloadLength)"!]) refered to [!"node:name(node:ref(./CanControllerRef))"!] is out of
                                                the Max Message Buffer required. To reduce the value of CanHwObjectCount or assign [!"node:name(.)"!] to another Controller will be resolved error.
                                            [!ENDERROR!]
                                        [!ENDIF!]
                                    [!ELSE!][!// Expanded Mb Memory unsupported
                                        [!IF "$CtrlRamSizeMax < num:i(num:hextoint($CtrlMbAddr) + 8 + $PayloadLength)"!]
                                            [!ERROR!]
                                                [!"node:name(.)"!] with payload length ([!"num:i($PayloadLength)"!]) refered to [!"node:name(node:ref(./CanControllerRef))"!] is out of
                                                the Max Message Buffer required. To reduce the value of CanHwObjectCount or assign [!"node:name(.)"!] to another Controller will be resolved error.
                                            [!ENDERROR!]
                                        [!ENDIF!]
                                    [!ENDIF!]
                                    [!IF "$CanBlockSizeMax < num:i(num:hextoint($CtrlMbAddr) + 2 * (8 + $PayloadLength))"!]
                                        [!VAR "CtrlRamBlockIdx" = "num:i($CtrlRamBlockIdx + 1)"!]
                                        [!VAR "CtrlMbAddr" = "text:split($Can_aRamBlockAddr)[position() - 1 = number($CtrlRamBlockIdx)]"!]
                                    [!ELSE!]
                                        [!VAR "CtrlMbAddr" = "num:inttohex(num:hextoint($CtrlMbAddr) + 8 + $PayloadLength, 4)"!]
                                    [!ENDIF!]
                                [!ENDIF!]
                                [!VAR "Can_aControllerHwBufferAddr" = "text:join(concat($SubCan_aControllerHwBufferAddrBefore, $CtrlMbAddr, $SubCan_aControllerHwBufferAddrAfter))"!]
                            [!ENDFOR!]
                        [!ELSE!][!// Ram block specified
                            [!IF "./CanHwObjectUsesBlock = 'CAN_RAM_BLOCK_0'"!]
                                [!VAR "CtrlRamBlockIdx" = "0"!]
                                [!VAR "PayloadLength" = "substring-before(substring-after(node:ref(./CanControllerRef)/CanRamBlock/CanBlock0PayloadLength,'_'),'_')"!]
                            [!ELSEIF "./CanHwObjectUsesBlock = 'CAN_RAM_BLOCK_1'"!]
                                [!VAR "CtrlRamBlockIdx" = "1"!]
                                [!VAR "PayloadLength" = "substring-before(substring-after(node:ref(./CanControllerRef)/CanRamBlock/CanBlock1PayloadLength,'_'),'_')"!]
                            [!ELSEIF "./CanHwObjectUsesBlock = 'CAN_RAM_BLOCK_2'"!]
                                [!VAR "CtrlRamBlockIdx" = "2"!]
                                [!VAR "PayloadLength" = "substring-before(substring-after(node:ref(./CanControllerRef)/CanRamBlock/CanBlock2PayloadLength,'_'),'_')"!]
                            [!ELSEIF "./CanHwObjectUsesBlock = 'CAN_RAM_BLOCK_3'"!]
                                [!VAR "CtrlRamBlockIdx" = "3"!]
                                [!VAR "PayloadLength" = "substring-before(substring-after(node:ref(./CanControllerRef)/CanRamBlock/CanBlock3PayloadLength,'_'),'_')"!]
                            [!ELSE!]
                                [!VAR "CtrlRamBlockIdx" = "substring-after(./CanHwObjectUsesBlock, 'CAN_RAM_BLOCK_')"!]
                                [!VAR "PayloadLength" = "64"!]
                            [!ENDIF!]
                            [!VAR "CtrlBlockAddrCurr" = "text:split($Can_aRamBlockAddr)[position() - 1 = number($CtrlRamBlockIdx)]"!][!// Address Start of current block
                            [!VAR "CanBlockSizeMax" = "num:hextoint('0x200') + num:hextoint($CtrlBlockAddrCurr)"!][!// size of each block
                            [!VAR "SubCan_aRamBlockAddrUpdateBefore" = "substring($Can_aRamBlockAddrUpdate, 1, num:i($CtrlRamBlockIdx * 7))"!]
                            [!VAR "SubCan_aRamBlockAddrUpdateAfter" = "substring($Can_aRamBlockAddrUpdate, num:i(($CtrlRamBlockIdx + 1) * 7))"!]
                            [!FOR "i" = "1" TO "node:value(./CanHwObjectCount)"!]
                                [!VAR "CtrlMbAddr" = "text:split($Can_aRamBlockAddrUpdate)[position() - 1 = number($CtrlRamBlockIdx)]"!]
                                [!IF "$CanBlockSizeMax < num:i(num:hextoint($CtrlMbAddr) + 8 + $PayloadLength)"!]
                                    [!ERROR!]
                                    The total of Message Buffer configured for [!"node:name(.)"!] is [!"node:value(./CanHwObjectCount)"!], that is over than the max Message Buffer
                                    required [!"num:i(512 div ($PayloadLength + 8))"!] in [!"./CanHwObjectUsesBlock"!]. [!"node:name(.)"!] should be reduce CanHwObjectCount value or
                                    assign to other block.
                                    [!ENDERROR!]
                                [!ENDIF!]
                                [!VAR "HwBufferIdx" = "num:i($HwBufferIdx + 1)"!]
                                [!VAR "OffsetValue" = "$CtrlMbAddr"!]
                                [!IF "$HwBufferIdx <= $HwBufferCount"!]
                                #define CAN_U32HWBUFFERADDR_[!"$CtrlID"!]_[!"num:i($HwBufferIdx - 1)"!] (uint16)[!"$OffsetValue"!]U
                                [!ENDIF!]
                                [!VAR "CtrlMbAddr" = "num:inttohex(num:hextoint($CtrlMbAddr) + 8 + $PayloadLength, 4)"!]
                                [!VAR "Can_aRamBlockAddrUpdate" = "text:join(concat($SubCan_aRamBlockAddrUpdateBefore, $CtrlMbAddr, $SubCan_aRamBlockAddrUpdateAfter))"!]
                            [!ENDFOR!]
                        [!ENDIF!]
                    [!ENDIF!]
                [!ENDIF!]
            [!ENDLOOP!]
            [!ENDINDENT!]
            [!CR!]
        [!ENDIF!]
    [!ENDLOOP!]

    [!VAR "Can_aFlagFIFO" = "'0 0 0 0 0 0 0 0'"!]
    [!LOOP "node:order(./CanHardwareObject/*[./CanObjectType = 'RECEIVE'], './CanObjectId')"!]
        /**
        *   @brief  Hardware Filter of [!"@name"!]
        */
        [!VAR "CtrlID" = "node:ref(CanControllerRef)/CanControllerId"!]
        [!VAR "CtrlFiFoFlag" = "text:split($Can_aFlagFIFO)[position() - 1 = $CtrlID]"!]
        [!IF "node:exists(node:ref(./CanControllerRef)/CanRxFiFo) and ($CtrlFiFoFlag = 0)"!]
            [!VAR "CtrlFiFoFlag" = "1"!]
            [!IF "node:name(node:ref(./CanControllerRef)/CanRxFiFo) = 'CanLegacyFiFo'"!]
                /* Legacy FIFO indivial filter mask*/
                [!VAR "ObjectFilterCount" = "num:i(count(./CanHwFilter/*))"!]
                static const Can_HwFilterType Can_aHwFilter_Object[!"./CanObjectId"!][[!"$ObjectFilterCount"!]U]=
                {
                    [!INDENT "4"!]
                    [!FOR "i" = "1" TO "$ObjectFilterCount"!]
                        [!VAR "CanHwFilterCode" = "node:value(./CanHwFilter/*[number($i)]/CanHwFilterCode)"!]
                        [!VAR "CanHwFilterMask" = "node:value(./CanHwFilter/*[number($i)]/CanHwFilterMask)"!]
                        {
                            [!INDENT "8"!]
                            (uint32)[!"num:inttohex($CanHwFilterCode, 8)"!]U,
                            (uint32)[!"num:inttohex($CanHwFilterMask, 8)"!]U
                            [!ENDINDENT!]
                        }[!IF "num:i($i) < $ObjectFilterCount"!],[!ENDIF!][!CR!]
                    [!ENDFOR!]
                    [!ENDINDENT!]
                };
            [!ELSE!]
                /* Enhance FIFO */
                [!VAR "ObjectFilterCount" = "num:i(count(./CanHwFilter/*))"!]
                [!IF "node:ref(./CanControllerRef)/CanRxFiFo/CanEnhancedSchemeType != 'MASK_FILTER_SCHEME'"!]
                    [!VAR "ObjectFilterCount" = "num:i($ObjectFilterCount div 2)"!]
                [!ENDIF!]
                [!VAR "sChemeType" = "num:hextoint('0x00000000')"!]
                [!IF "node:ref(./CanControllerRef)/CanRxFiFo/CanEnhancedSchemeType = 'RANGE_FILTER_SCHEME'"!]
                    [!VAR "sChemeType" = "num:hextoint('0x40000000')"!][!/* FSCH = b01*/!]
                [!ELSEIF "node:ref(./CanControllerRef)/CanRxFiFo/CanEnhancedSchemeType = 'TWO_FILTER_SCHEME'"!]
                    [!VAR "sChemeType" = "num:hextoint('0x80000000')"!][!/* FSCH = b10*/!]
                [!ENDIF!]
                static const Can_HwFilterType Can_aHwFilter_Object[!"./CanObjectId"!][[!"$ObjectFilterCount"!]U]=
                {
                    [!VAR "TableIdCountLocal" = "0"!]
                    [!VAR "IdType" = "CanIdType"!]
                    [!VAR "hwojb" = "node:ref(./CanControllerRef)/CanHwChannel"!]
                    [!IF "./CanIdType = 'MIXED'"!]
                        [!/* MIXED mode: output Extended ID filters first, then Standard ID filters */!]
                        [!IF "node:ref(./CanControllerRef)/CanRxFiFo/CanEnhancedSchemeType = 'MASK_FILTER_SCHEME'"!]
                            [!/* First pass: output Extended ID filters (CanHwFilterCode > 0x7FF) */!]
                            [!FOR "i" = "0" TO "num:i(count(./CanHwFilter/*)) - 1"!]
                                [!VAR "EnhancedFilterID1" = "./CanHwFilter/*[$i + 1]/CanHwFilterCode"!]
                                [!IF "$EnhancedFilterID1 > num:hextoint('0x7FF')"!]
                                    [!VAR "EnhancedFilterID2" = "./CanHwFilter/*[$i + 1]/CanHwFilterMask"!]
                                    [!VAR "TableIdCountLocal" = "$TableIdCountLocal+1"!]
                                    [!VAR "EnhancedFilterID1" = "bit:or($EnhancedFilterID1, $sChemeType)"!]
                                    [!INDENT "4"!]
                                    /* [!"../@name"!]: EXTENDED filter for [!"$hwojb"!] with scheme type [!"node:ref(./CanControllerRef)/CanRxFiFo/CanEnhancedSchemeType"!]*/
                                    {
                                        [!INDENT "8"!]
                                        (uint32)[!"num:inttohex($EnhancedFilterID1, 8)"!]U,
                                        (uint32)[!"num:inttohex($EnhancedFilterID2, 8)"!]U
                                        [!ENDINDENT!]
                                    }[!IF "$ObjectFilterCount != $TableIdCountLocal"!],[!ENDIF!][!CR!]
                                    [!ENDINDENT!]
                                [!ENDIF!]
                            [!ENDFOR!]
                            [!/* Second pass: output Standard ID filters (CanHwFilterCode <= 0x7FF) */!]
                            [!FOR "i" = "0" TO "num:i(count(./CanHwFilter/*)) - 1"!]
                                [!VAR "EnhancedFilterID1" = "./CanHwFilter/*[$i + 1]/CanHwFilterCode"!]
                                [!IF "$EnhancedFilterID1 <= num:hextoint('0x7FF')"!]
                                    [!VAR "EnhancedFilterID2" = "./CanHwFilter/*[$i + 1]/CanHwFilterMask"!]
                                    [!VAR "TableIdCountLocal" = "$TableIdCountLocal+1"!]
                                    [!VAR "EnhancedFilterID1" = "bit:or($EnhancedFilterID1, $sChemeType)"!]
                                    [!INDENT "4"!]
                                    /* [!"../@name"!]: STANDARD filter for [!"$hwojb"!] with scheme type [!"node:ref(./CanControllerRef)/CanRxFiFo/CanEnhancedSchemeType"!]*/
                                    {
                                        [!INDENT "8"!]
                                        (uint32)[!"num:inttohex($EnhancedFilterID1, 8)"!]U,
                                        (uint32)[!"num:inttohex($EnhancedFilterID2, 8)"!]U
                                        [!ENDINDENT!]
                                    }[!IF "$ObjectFilterCount != $TableIdCountLocal"!],[!ENDIF!][!CR!]
                                    [!ENDINDENT!]
                                [!ENDIF!]
                            [!ENDFOR!]
                        [!ELSE!]
                            [!/* Non MASK_FILTER_SCHEME (RANGE or TWO_FILTER): Extended first, then Standard */!]
                            [!VAR "RawFilterCount" = "num:i(count(./CanHwFilter/*))"!]
                            [!/* First pass: output Extended ID filters (CanHwFilterCode > 0x7FF) */!]
                            [!FOR "i" = "0" TO "num:i($RawFilterCount div 2) - 1"!]
                                [!VAR "EnhancedFilterID1" = "./CanHwFilter/*[2 * $i + 1]/CanHwFilterCode"!]
                                [!IF "$EnhancedFilterID1 > num:hextoint('0x7FF')"!]
                                    [!VAR "EnhancedFilterID2" = "./CanHwFilter/*[(2 * $i) + 2]/CanHwFilterCode"!]
                                    [!IF "(node:ref(./CanControllerRef)/CanRxFiFo/CanEnhancedSchemeType = 'RANGE_FILTER_SCHEME') and ($EnhancedFilterID2 > $EnhancedFilterID1)"!]
                                        [!VAR "TempID" = "$EnhancedFilterID1"!]
                                        [!VAR "EnhancedFilterID1" = "$EnhancedFilterID2"!]
                                        [!VAR "EnhancedFilterID2" = "$TempID"!]
                                    [!ENDIF!]
                                    [!VAR "TableIdCountLocal" = "$TableIdCountLocal+1"!]
                                    [!VAR "EnhancedFilterID1" = "bit:or($EnhancedFilterID1, $sChemeType)"!]
                                    [!INDENT "4"!]
                                    /* [!"../@name"!]: EXTENDED filter for [!"$hwojb"!] with scheme type [!"node:ref(./CanControllerRef)/CanRxFiFo/CanEnhancedSchemeType"!]*/
                                    {
                                        [!INDENT "8"!]
                                        (uint32)[!"num:inttohex($EnhancedFilterID1, 8)"!]U,
                                        (uint32)[!"num:inttohex($EnhancedFilterID2, 8)"!]U
                                        [!ENDINDENT!]
                                    }[!IF "$ObjectFilterCount != $TableIdCountLocal"!],[!ENDIF!][!CR!]
                                    [!ENDINDENT!]
                                [!ENDIF!]
                            [!ENDFOR!]
                            [!/* Second pass: output Standard ID filters (CanHwFilterCode <= 0x7FF) */!]
                            [!FOR "i" = "0" TO "num:i($RawFilterCount div 2) - 1"!]
                                [!VAR "EnhancedFilterID1" = "./CanHwFilter/*[2 * $i + 1]/CanHwFilterCode"!]
                                [!IF "$EnhancedFilterID1 <= num:hextoint('0x7FF')"!]
                                    [!VAR "EnhancedFilterID2" = "./CanHwFilter/*[(2 * $i) + 2]/CanHwFilterCode"!]
                                    [!IF "(node:ref(./CanControllerRef)/CanRxFiFo/CanEnhancedSchemeType = 'RANGE_FILTER_SCHEME') and ($EnhancedFilterID2 > $EnhancedFilterID1)"!]
                                        [!VAR "TempID" = "$EnhancedFilterID1"!]
                                        [!VAR "EnhancedFilterID1" = "$EnhancedFilterID2"!]
                                        [!VAR "EnhancedFilterID2" = "$TempID"!]
                                    [!ENDIF!]
                                    [!VAR "TableIdCountLocal" = "$TableIdCountLocal+1"!]
                                    [!VAR "EnhancedFilterID1" = "bit:or($EnhancedFilterID1, $sChemeType)"!]
                                    [!INDENT "4"!]
                                    /* [!"../@name"!]: STANDARD filter for [!"$hwojb"!] with scheme type [!"node:ref(./CanControllerRef)/CanRxFiFo/CanEnhancedSchemeType"!]*/
                                    {
                                        [!INDENT "8"!]
                                        (uint32)[!"num:inttohex($EnhancedFilterID1, 8)"!]U,
                                        (uint32)[!"num:inttohex($EnhancedFilterID2, 8)"!]U
                                        [!ENDINDENT!]
                                    }[!IF "$ObjectFilterCount != $TableIdCountLocal"!],[!ENDIF!][!CR!]
                                    [!ENDINDENT!]
                                [!ENDIF!]
                            [!ENDFOR!]
                        [!ENDIF!]
                    [!ELSE!]
                        [!/* Non-MIXED mode: output filters in configured order */!]
                        [!FOR "i" = "0" TO "$ObjectFilterCount - 1"!]
                            [!VAR "TableIdCountLocal" = "$TableIdCountLocal+1"!][!//
                            [!IF "node:ref(./CanControllerRef)/CanRxFiFo/CanEnhancedSchemeType != 'MASK_FILTER_SCHEME'"!]
                                [!VAR "EnhancedFilterID1" = "./CanHwFilter/*[(2 * $i) + 2]/CanHwFilterCode"!]
                                [!VAR "EnhancedFilterID2" = "./CanHwFilter/*[2 * $i + 1]/CanHwFilterCode"!]
                                [!IF "(node:ref(./CanControllerRef)/CanRxFiFo/CanEnhancedSchemeType = 'RANGE_FILTER_SCHEME') and ($EnhancedFilterID2 > $EnhancedFilterID1)"!]
                                    [!VAR "EnhancedFilterID1" = "./CanHwFilter/*[2 * $i + 1]/CanHwFilterCode"!]
                                    [!VAR "EnhancedFilterID2" = "./CanHwFilter/*[(2 * $i) + 2]/CanHwFilterCode"!]
                                [!ENDIF!]
                            [!ELSE!]
                                [!VAR "EnhancedFilterID1" = "./CanHwFilter/*[$i + 1]/CanHwFilterCode"!]
                                [!VAR "EnhancedFilterID2" = "./CanHwFilter/*[$i + 1]/CanHwFilterMask"!]
                            [!ENDIF!]
                            [!VAR "FilterIdType" = "$IdType"!]
                            [!VAR "EnhancedFilterID1" = "bit:or($EnhancedFilterID1, $sChemeType)"!]
                            [!INDENT "4"!]
                            /* [!"../@name"!]: [!"$FilterIdType"!] filter for [!"$hwojb"!] with scheme type [!"node:ref(./CanControllerRef)/CanRxFiFo/CanEnhancedSchemeType"!]*/
                            {
                                [!INDENT "8"!]
                                (uint32)[!"num:inttohex($EnhancedFilterID1, 8)"!]U,
                                (uint32)[!"num:inttohex($EnhancedFilterID2, 8)"!]U
                                [!ENDINDENT!]
                            }[!IF "$ObjectFilterCount != $TableIdCountLocal"!],[!ENDIF!][!CR!]
                            [!ENDINDENT!]
                        [!ENDFOR!][!//
                    [!ENDIF!]
                };
            [!ENDIF!]
            [!VAR "SubCan_aFlagFIFOBefore" = "substring($Can_aFlagFIFO, 1, num:i($CtrlID * 2))"!]
            [!VAR "SubCan_aFlagFIFOAfter" = "substring($Can_aFlagFIFO, num:i(($CtrlID + 1) * 2))"!]
            [!VAR "Can_aFlagFIFO" = "text:join(concat($SubCan_aFlagFIFOBefore, num:i($CtrlFiFoFlag) , $SubCan_aFlagFIFOAfter))"!][!// Set FIFO flag to avoid generate twice
        [!ELSE!]
            /*Mail Box individual mask*/
            [!VAR "BCCStatus" = "node:value(node:ref(CanControllerRef)/CanBccSupport)"!]
            [!IF "($BCCStatus = 'false')"!]
                static const Can_HwFilterType Can_aHwFilter_Object[!"./CanObjectId"!]=
                {
                    [!VAR "CanHwFilterCode" = "node:value(./CanHwFilter/*[number(1)]/CanHwFilterCode)"!]
                    [!VAR "CanHwFilterMask" = "num:hextoint('0x0')"!][!// Comparation of both Rx mailbox filter's IDE and RTR bit with their corresponding bits
                    [!IF "./CanIdType != 'STANDARD'"!]
                        [!VAR "CanHwFilterMask" = "$CanHwFilterMask + bit:shl(node:value(./CanHwFilter/*[number(1)]/CanHwFilterMask), 0)"!]
                    [!ELSE!]
                        [!VAR "CanHwFilterMask" = "$CanHwFilterMask + bit:shl(node:value(./CanHwFilter/*[number(1)]/CanHwFilterMask), 18)"!]
                    [!ENDIF!]
                    [!INDENT "4"!]
                    (uint32)[!"num:inttohex($CanHwFilterCode, 8)"!]U,
                    (uint32)[!"num:inttohex($CanHwFilterMask, 8)"!]U
                    [!ENDINDENT!]
                };
            [!ENDIF!]
        [!ENDIF!]
    [!ENDLOOP!]
[!ENDSELECT!]
[!ENDINDENT!]



[!VAR "Can_aFlagFIFO" = "'0 0 0 0 0 0 0 0'"!]
[!VAR "Can_aCtrlMbIdx" = "'0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00'"!][!// Get and update Message buffer index in Message Ram
[!VAR "Can_aCtrlMbAddrIdx" = "'0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00'"!][!// Get and update Address index of Mb in Can_au32HwBufferAddr array
[!INDENT "0"!]
[!SELECT "CanConfigSet"!]
    /**
    *   @brief  Can Hardware Object Config
    */
    /* @violates @ref Can_PBcfg[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_c_REF_5 MISRA 2012 Required Rule 8.4*/
    [!VAR "CSET_NR" = "num:i(0)"!]
    static const Can_MBConfigObjectType MessageBufferConfigs[!"$CSET_NR"!]_PB[CAN_MAXMBCOUNT_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]] =
    {
        [!INDENT "4"!]
        [!VAR "ObjConfigCount" = "num:i(count(./CanHardwareObject/*))"!]
        [!VAR "ObjIdx" = "0"!]
        [!LOOP "node:order(./CanHardwareObject/*, './CanObjectId')"!]

            [!INDENT "4"!]
            [!VAR "ObjIdx" = "num:i($ObjIdx + 1)"!]
            [!VAR "CtrlID" = "node:ref(CanControllerRef)/CanControllerId"!]
            [!VAR "CtrlFiFoFlag" = "0"!]
            [!VAR "PayloadLength" = "0"!]
            [!VAR "SubCan_aCtrlMbIdxBefore" = "substring($Can_aCtrlMbIdx, 1, num:i($CtrlID * 5))"!]
            [!VAR "SubCan_aCtrlMbIdxAfter" = "substring($Can_aCtrlMbIdx, num:i(($CtrlID + 1) * 5))"!]
            [!VAR "CtrlMbIdx" = "0"!]
            [!VAR "CtrlMbAddrIdx" = "text:split($Can_aCtrlMbAddrIdx)[position() - 1 = $CtrlID]"!]
            [!VAR "SubCan_aCtrlMbAddrIdxBefore" = "substring($Can_aCtrlMbAddrIdx, 1, num:i($CtrlID * 5))"!]
            [!VAR "SubCan_aCtrlMbAddrIdxAfter" = "substring($Can_aCtrlMbAddrIdx, num:i(($CtrlID + 1) * 5))"!]
            [!IF "./CanObjectType = 'RECEIVE'"!]
            [!VAR "CanHwFilterCode" = "node:value(./CanHwFilter/*[number(1)]/CanHwFilterCode)"!]
            [!VAR "FilterCode" = "$CanHwFilterCode"!]
            [!ELSE!]
            [!VAR "FilterCode" = "0"!]
            [!ENDIF!]
            [!VAR "BCCStatus" = "node:value(node:ref(CanControllerRef)/CanBccSupport)"!]
            [!IF "node:exists(node:ref(node:ref(./CanControllerRef)/CanControllerDefaultBaudrate)/CanControllerFdBaudrateConfig)"!]
                [!IF "node:name(node:ref(./CanControllerRef)/CanRamBlock) = 'CanRamBlockUnified'"!]
                    [!VAR "PayloadLength" = "substring-before(substring-after(node:ref(./CanControllerRef)/CanRamBlock/CanBlockUnifiedPayloadLength,'_'),'_')"!]
                [!ELSE!]
                    [!IF "./CanHwObjectUsesBlock = 'CAN_RAM_BLOCK_0'"!]
                        [!VAR "PayloadLength" = "substring-before(substring-after(node:ref(./CanControllerRef)/CanRamBlock/CanBlock0PayloadLength,'_'),'_')"!]
                    [!ELSEIF "./CanHwObjectUsesBlock = 'CAN_RAM_BLOCK_1'"!]
                        [!VAR "PayloadLength" = "substring-before(substring-after(node:ref(./CanControllerRef)/CanRamBlock/CanBlock1PayloadLength,'_'),'_')"!]
                    [!ELSEIF "./CanHwObjectUsesBlock = 'CAN_RAM_BLOCK_2'"!]
                        [!VAR "PayloadLength" = "substring-before(substring-after(node:ref(./CanControllerRef)/CanRamBlock/CanBlock2PayloadLength,'_'),'_')"!]
                    [!ELSEIF "./CanHwObjectUsesBlock = 'CAN_RAM_BLOCK_3'"!]
                        [!VAR "PayloadLength" = "substring-before(substring-after(node:ref(./CanControllerRef)/CanRamBlock/CanBlock3PayloadLength,'_'),'_')"!]
                    [!ELSE!]
                        [!VAR "PayloadLength" = "64"!]
                    [!ENDIF!]
                [!ENDIF!]
            [!ELSE!]
                [!VAR "PayloadLength" = "8"!]
            [!ENDIF!]
            [!IF "./CanObjectType = 'RECEIVE'"!]
            /* [!"@name"!] of [!"node:ref(CanControllerRef)/@name"!]*/
                {
                    [!INDENT "8"!]
                    [!IF "node:exists(CanHwFilter)"!]
                    (Can_HwHandleType)[!"num:inttohex($CtrlID)"!]U, /* uIdMaskIndex */
                    [!ENDIF!]
                    /* ControllerId  - based on the order from CanController list */
                    [!SELECT "node:ref(CanControllerRef)"!]
                    (uint8)[!"num:i(CanControllerId)"!]U,
                    [!ENDSELECT!]
                    /* ID Message type */
                    CAN_[!"./CanIdType"!],
                    /* Hardware Object handle type */
                    CAN_[!"./CanObjectType"!],
                    /* Hardware Object ID */
                    (Can_HwHandleType)[!"./CanObjectId"!]U,
                    /* Padding value */
                    [!IF "ecu:get('Can.CanConfigSet.CanFdEnable')='STD_ON'"!]
                    #if (CAN_FD_MODE_ENABLE == STD_ON)
                    (uint8)[!IF "node:exists(./CanFdPaddingValue)"!][!"num:i(./CanFdPaddingValue)"!]U[!ELSE!]0U[!ENDIF!],
                    #endif
                    [!ENDIF!]
                    [!VAR "ObjectFilterCount" = "num:i(count(./CanHwFilter/*))"!][!//
                    [!VAR "CtrlFiFoFlag" = "text:split($Can_aFlagFIFO)[position() - 1 = $CtrlID]"!][!//
                    [!IF "node:exists(node:ref(./CanControllerRef)/CanRxFiFo) and $CtrlFiFoFlag = 0"!][!//
                        [!IF "node:name(node:ref(./CanControllerRef)/CanRxFiFo) = 'CanLegacyFiFo'"!][!// Legacy FIFO
                        [!IF "node:exists(./CanHardwareObjectUsesPolling)"!]
                            [!/*IF "./CanHardwareObjectUsesPolling = 'true' and node:ref(./CanControllerRef)/CanRxFiFo/CanLegacyFiFoDmaEnable = 'true'"!]
                                [!ERROR!]
                                    [!"@name"!] referred to [!"node:ref(./CanControllerRef)/@name"!] enabling DMA implied to INTERRUPT,
                                    change this HRH to INTERRUPT or disable DMA to resolve this error.
                                [!ENDERROR!]
                            [!ENDIF*/!]
                        [!ENDIF!]
                        [!IF "node:ref(./CanControllerRef)/CanRxFiFo/CanIdAcceptanceMode = 'FORMAT_A'"!]
                            [!VAR "ObjectFilterCount" = "$ObjectFilterCount"!]
                        [!ELSEIF "node:ref(./CanControllerRef)/CanRxFiFo/CanIdAcceptanceMode = 'FORMAT_B'"!]
                            [!VAR "ObjectFilterCount" = "num:i($ObjectFilterCount div 2)"!]
                        [!ELSEIF "node:ref(./CanControllerRef)/CanRxFiFo/CanIdAcceptanceMode = 'FORMAT_C'"!]
                            [!VAR "ObjectFilterCount" = "num:i($ObjectFilterCount div 4)"!]
                        [!ENDIF!]
                        [!VAR "Can_aCtrlMbIdx" = "text:join(concat($SubCan_aCtrlMbIdxBefore, num:inttohex(($ObjectFilterCount div 4)+ 6, 2) , $SubCan_aCtrlMbIdxAfter))"!][!// Update the next index of hw buffer
                        [!VAR "Can_aCtrlMbAddrIdx" = "text:join(concat($SubCan_aCtrlMbAddrIdxBefore, num:inttohex(num:hextoint($CtrlMbAddrIdx) + 1, 2) , $SubCan_aCtrlMbAddrIdxAfter))"!][!// Update the next Address index of Mb
                        [!/*WARNING!]INFO: CtrlMbAddrIdx :[!"$CtrlMbAddrIdx"!] Can_aCtrlMbIdx:[!"$Can_aCtrlMbIdx"!] Can_aCtrlMbAddrIdx:[!"$Can_aCtrlMbAddrIdx"!][!ENDWARNING*/!][!//
                        (Can_IdType)0x0U,/* MessageId */
                        /* Hardware Filter Count */
                        (uint8)[!"num:i($ObjectFilterCount)"!]U,
                        /* Hw indivial Filter Config */
                        Can_aHwFilter_Object[!"./CanObjectId"!],
                        /* Message Buffer is Legacy FIFO */
                        CAN_RX_LEGACY_FIFO,
                        /* Buffer Index in Message buffer ram */
                        (uint8)0U,
                        /* Data Payload length */
                        (uint8)[!"num:i($PayloadLength)"!]U,
                        /* MainFunction RW period reference */
                        (uint8)[!IF "node:exists(./CanMainFunctionRWPeriodRef)"!][!"node:name(node:ref(./CanMainFunctionRWPeriodRef))"!][!ELSE!]0xFFU[!ENDIF!],
                        /* Message buffer address */
                        CAN_U32HWBUFFERADDR_[!"node:ref(./CanControllerRef)/CanControllerId"!]_[!"num:hextoint($CtrlMbAddrIdx)"!],
                        [!ELSE!][!// Enhance FIFO
                        [!IF "node:exists(./CanHardwareObjectUsesPolling)"!]
                            [!/*IF "./CanHardwareObjectUsesPolling = 'true' and node:ref(./CanControllerRef)/CanRxFiFo/CanEnhanceFiFoDmaEnable = 'true'"!]
                                [!ERROR!]
                                    [!"@name"!] referred to [!"node:ref(./CanControllerRef)/@name"!] enabling DMA implied to INTERRUPT,
                                    change this HRH to INTERRUPT or disable DMA to resolve this error.
                                [!ENDERROR!]
                            [!ENDIF*/!]
                        [!ENDIF!]
                        [!IF "node:ref(./CanControllerRef)/CanRxFiFo/CanEnhancedSchemeType != 'MASK_FILTER_SCHEME'"!]
                            [!VAR "ObjectFilterCount" = "num:i($ObjectFilterCount div 2)"!]
                        [!ENDIF!]
                        /* MessageId */
                        (Can_IdType)0x0U,
                        /* Hardware Filter Count */
                        (uint8)[!"num:i($ObjectFilterCount)"!]U,
                        /* Hw individual Filter Config */
                        Can_aHwFilter_Object[!"./CanObjectId"!],
                        /* Message Buffer is Enhance FIFO */
                        CAN_RX_ENHANCE_FIFO,
                        /* Buffer Index in Message buffer ram */
                        (uint8)0xFFU,
                        /* Data Payload length */
                        (uint8)[!"num:i($PayloadLength)"!]U,
                        /* MainFunction RW period reference */
                        (uint8)[!IF "node:exists(./CanMainFunctionRWPeriodRef)"!][!"node:name(node:ref(./CanMainFunctionRWPeriodRef))"!][!ELSE!]0xFFU[!ENDIF!],
                        /* Message buffer address */
                        NULL_VAL,
                    [!ENDIF!]
                    [!VAR "SubCan_aFlagFIFOBefore" = "substring($Can_aFlagFIFO, 1, num:i($CtrlID * 2))"!]
                    [!VAR "SubCan_aFlagFIFOAfter" = "substring($Can_aFlagFIFO, num:i(($CtrlID + 1) * 2))"!]
                    [!VAR "Can_aFlagFIFO" = "text:join(concat($SubCan_aFlagFIFOBefore, 1 , $SubCan_aFlagFIFOAfter))"!][!// Set FIFO flag to avoid generate twice
                    [!ELSE!][!// Receive Normal
                    [!IF "node:exists(./CanHwObjectUsesBlock)"!][!// Using Can FD with Block specified
                        [!VAR "SubCan_aCtrlBlockArrayBefore" = "substring($Can_aCtrlBlockArray, 1, num:i($CtrlID * 8 * 5))"!]
                        [!VAR "SubCan_aCtrlBlockArrayAfter" = "substring($Can_aCtrlBlockArray, num:i(($CtrlID + 1) * 8 * 5))"!]
                        [!VAR "CtrlBlockIdx" = "substring-after(./CanHwObjectUsesBlock, 'CAN_RAM_BLOCK_')"!][!// Get the Block Index that HwObject selected
                        [!VAR "CtrlBlockArr" = "text:split($Can_aCtrlBlockArray, '#')[position() - 1 = $CtrlID]"!][!// Get the array block which belonged to current Controller
                        [!VAR "SubCtrlBlockArrBefore" = "substring($CtrlBlockArr, 1, num:i($CtrlBlockIdx * 5))"!][!// Slice the part value before the Current Block
                        [!VAR "SubCtrlBlockArrAfter" = "substring($CtrlBlockArr, num:i(($CtrlBlockIdx + 1) * 5))"!][!// Slice the part value After the Current Block
                        [!VAR "CtrlMaxMbPerBlockArr" = "text:split($Can_aCtrlMaxMbPerBlockArray, '#')[position() - 1 = $CtrlID]"!][!// Get the array Max Mbs per block which belonged to current Controller
                        [!VAR "MbUsed" = "text:split($CtrlBlockArr)[position() - 1 = $CtrlBlockIdx]"!][!// Get the number of Mbs configured in Block
                        [!IF "$CtrlBlockIdx != 0"!]
                            [!FOR "i" = "1" TO "$CtrlBlockIdx"!]
                                [!VAR "Temp" = "text:split($CtrlMaxMbPerBlockArr)[number($i)]"!]
                                [!VAR "CtrlMbIdx" = "$CtrlMbIdx + num:hextoint($Temp)"!]
                            [!ENDFOR!]
                            [!VAR "CtrlMbIdx" = "$CtrlMbIdx + num:hextoint($MbUsed)"!]
                        [!ELSE!]
                            [!VAR "CtrlMbIdx" = "num:hextoint($MbUsed)"!]
                        [!ENDIF!]
                        [!VAR "CtrlBlockArr" = "text:join(concat($SubCtrlBlockArrBefore, num:inttohex(num:hextoint($MbUsed) + node:value(./CanHwObjectCount), 2) , $SubCtrlBlockArrAfter))"!]
                        [!VAR "Can_aCtrlBlockArray" = "text:join(concat($SubCan_aCtrlBlockArrayBefore, $CtrlBlockArr , $SubCan_aCtrlBlockArrayAfter))"!]
                        [!VAR "CtrlMbIdx" = "num:inttohex($CtrlMbIdx, 2)"!]
                    [!ELSE!][!// Other
                        [!VAR "CtrlMbIdx" = "text:split($Can_aCtrlMbIdx)[position() - 1 = $CtrlID]"!][!//
                        [!VAR "Can_aCtrlMbIdx" = "text:join(concat($SubCan_aCtrlMbIdxBefore, num:inttohex(num:hextoint($CtrlMbIdx) + node:value(./CanHwObjectCount), 2) , $SubCan_aCtrlMbIdxAfter))"!][!// Update the next index of hw buffer
                    [!ENDIF!]
                    [!VAR "Can_aCtrlMbAddrIdx" = "text:join(concat($SubCan_aCtrlMbAddrIdxBefore, num:inttohex(num:hextoint($CtrlMbAddrIdx) + 1, 2) , $SubCan_aCtrlMbAddrIdxAfter))"!][!// Update the next Address index of Mb
                    [!/*WARNING!]INFO: CtrlMbIdx :[!"$CtrlMbIdx"!] Can_aCtrlBlockArray:[!"$Can_aCtrlBlockArray"!][!ENDWARNING*/!][!//
                    /* MessageId */
                    (Can_IdType)[!"num:inttohex($FilterCode)"!]U,
                    /* Hardware Filter Count */
                    (uint8)1U,
                    /* Hw individual Filter Config */
                    [!IF "($BCCStatus = 'false')"!][!//
                    &Can_aHwFilter_Object[!"./CanObjectId"!],
                    [!ELSE!][!//
                    NULL_PTR,
                    [!ENDIF!][!//
                    /* Message Buffer is Rx normal */
                    CAN_RX_MB,
                    /* Buffer Index in Message buffer ram */
                    (uint8)[!"num:hextoint($CtrlMbIdx)"!]U,
                    /* Data Payload length */
                    (uint8)[!"num:i($PayloadLength)"!]U,
                    /* MainFunction RW period reference */
                    (uint8)[!IF "node:exists(./CanMainFunctionRWPeriodRef)"!][!"node:name(node:ref(./CanMainFunctionRWPeriodRef))"!][!ELSE!]0xFFU[!ENDIF!],
                    /* Message buffer address */
                    CAN_U32HWBUFFERADDR_[!"node:ref(./CanControllerRef)/CanControllerId"!]_[!"num:hextoint($CtrlMbAddrIdx)"!],
                [!ENDIF!]
                #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
                [!IF "(node:exists(CanTriggerTransmitEnable) and (CanTriggerTransmitEnable ='true'))"!]
                    /* The parameter is used to detect the MB which run with trigger transmit feature */
                    (boolean)TRUE,
                    [!IF "CanObjectType != 'TRANSMIT'"!]
                        [!ERROR!]
                            For [!"node:name(.)"!], The trigger transmit only valid when CanObjectType is TRANSMIT.
                        [!ENDERROR!]
                [!ENDIF!]
                [!ELSE!]
                /* The parameter is used to detect the MB which run with trigger transmit feature */
                    (boolean)FALSE,
                [!ENDIF!]
                #endif
                /* Object uses polling */
                [!IF "(node:exists(CanHardwareObjectUsesPolling) and (CanHardwareObjectUsesPolling = 'true')) or ((node:ref(CanControllerRef)/CanRxProcessing = 'POLLING') and (CanObjectType = 'RECEIVE')) or ((node:ref(CanControllerRef)/CanTxProcessing = 'POLLING') and (CanObjectType = 'TRANSMIT'))"!]
                /* The parameter is used to detect the MB which is use Polling or Interrupt */
                (boolean)TRUE, /* [!"@name"!] uses Polling */
                [!ELSE!]
                /* The parameter is used to detect the MB which is use Polling or Interrupt */
                (boolean)FALSE, /* [!"@name"!] uses Interrupt */
                [!ENDIF!]
                [!ENDINDENT!]
                },
            [!ENDIF!]
            [!IF "./CanObjectType = 'TRANSMIT'"!][!// Transmit Object
                [!/*WARNING!]INFO : CanHwObjectCount:  [!"node:value(./CanHwObjectCount)"!][!ENDWARNING*/!][!//
                [!VAR "HwBufferIdx" = "0"!][!//
                [!FOR "i" = "1" TO "node:value(./CanHwObjectCount)"!]
                /* [!"@name"!] TX_MB_Index_[!"num:i($HwBufferIdx)"!] of [!"node:ref(CanControllerRef)/@name"!]*/
                {
                [!INDENT "8"!]
                [!NOCODE!][!//
                    [!VAR "HwBufferIdx" = "num:i($HwBufferIdx +1)"!][!//
                    [!IF "node:exists(./CanHwObjectUsesBlock)"!][!// Using Can FD with Block specified
                        [!VAR "SubCan_aCtrlBlockArrayBefore" = "substring($Can_aCtrlBlockArray, 1, num:i($CtrlID * 8 * 5))"!]
                        [!VAR "SubCan_aCtrlBlockArrayAfter" = "substring($Can_aCtrlBlockArray, num:i(($CtrlID + 1) * 8 * 5))"!]
                        [!VAR "CtrlBlockIdx" = "substring-after(./CanHwObjectUsesBlock, 'CAN_RAM_BLOCK_')"!][!// Get the Block Index that HwObject selected
                        [!VAR "CtrlBlockArr" = "text:split($Can_aCtrlBlockArray, '#')[position() - 1 = $CtrlID]"!][!// Get the array block which belonged to current Controller
                        [!VAR "SubCtrlBlockArrBefore" = "substring($CtrlBlockArr, 1, num:i($CtrlBlockIdx * 5))"!][!// Slice the part value before the Current Block
                        [!VAR "SubCtrlBlockArrAfter" = "substring($CtrlBlockArr, num:i(($CtrlBlockIdx + 1) * 5))"!][!// Slice the part value After the Current Block
                        [!VAR "CtrlMaxMbPerBlockArr" = "text:split($Can_aCtrlMaxMbPerBlockArray, '#')[position() - 1 = $CtrlID]"!][!// Get the array Max Mbs per block which belonged to current Controller
                        [!VAR "MbUsed" = "text:split($CtrlBlockArr)[position() - 1 = $CtrlBlockIdx]"!][!// Get the number of Mbs configured in Block
                            [!IF "$CtrlBlockIdx != 0"!]
                            [!VAR "CtrlMbIdx" = "0"!]
                            [!FOR "i" = "1" TO "$CtrlBlockIdx"!]
                            [!VAR "Temp" = "text:split($CtrlMaxMbPerBlockArr)[number($i)]"!]
                            [!VAR "CtrlMbIdx" = "$CtrlMbIdx + num:hextoint($Temp)"!]
                            [!ENDFOR!]
                            [!VAR "CtrlMbIdx" = "$CtrlMbIdx + num:hextoint($MbUsed)"!]
                            [!ELSE!]
                            [!VAR "CtrlMbIdx" = "num:hextoint($MbUsed)"!]
                            [!ENDIF!]
                            [!/*VAR "CtrlBlockArr" = "text:join(concat($SubCtrlBlockArrBefore, num:inttohex(num:hextoint($MbUsed) + node:value(./CanHwObjectCount), 2) , $SubCtrlBlockArrAfter))"*/!]
                            [!VAR "CtrlBlockArr" = "text:join(concat($SubCtrlBlockArrBefore, num:inttohex(num:hextoint($MbUsed) + 1, 2) , $SubCtrlBlockArrAfter))"!]
                            [!VAR "Can_aCtrlBlockArray" = "text:join(concat($SubCan_aCtrlBlockArrayBefore, $CtrlBlockArr , $SubCan_aCtrlBlockArrayAfter))"!]
                            [!VAR "CtrlMbIdx" = "num:inttohex($CtrlMbIdx, 2)"!]
                            [!/*WARNING!]INFO: Can_aCtrlBlockArray :[!"$Can_aCtrlBlockArray"!] CtrlMbIdx :[!"$CtrlMbIdx"!] CtrlMaxMbPerBlockArr : [!"$CtrlMaxMbPerBlockArr"!][!ENDWARNING*/!][!//
                    [!ELSE!][!// Other
                            [!VAR "CtrlMbIdx" = "text:split($Can_aCtrlMbIdx)[position() - 1 = $CtrlID]"!][!//
                            [!VAR "Can_aCtrlMbIdx" = "text:join(concat($SubCan_aCtrlMbIdxBefore, num:inttohex(num:hextoint($CtrlMbIdx)+1,2) , $SubCan_aCtrlMbIdxAfter))"!][!// Update the next index of hw buffer
                            [!/*VAR "Can_aCtrlMbIdx" = "text:join(concat($SubCan_aCtrlMbIdxBefore, num:inttohex(num:hextoint($CtrlMbIdx) + node:value(./CanHwObjectCount), 2) , $SubCan_aCtrlMbIdxAfter))"*/!][!//
                    [!ENDIF!][!//
                [!/*VAR "Can_aCtrlMbAddrIdx" = "text:join(concat($SubCan_aCtrlMbAddrIdxBefore, num:inttohex(num:hextoint($CtrlMbAddrIdx) + node:value(./CanHwObjectCount), 2) , $SubCan_aCtrlMbAddrIdxAfter))"*/!][!// Update the next Address index of Mb
                [!VAR "Can_aCtrlMbAddrIdx" = "text:join(concat($SubCan_aCtrlMbAddrIdxBefore, num:inttohex(num:hextoint($CtrlMbAddrIdx) + 1, 2) , $SubCan_aCtrlMbAddrIdxAfter))"!][!// Update the next Address index of Mb
                [!/*WARNING!]INFO: CtrlMbIdx :[!"$CtrlMbIdx"!] Can_aCtrlMbAddrIdx:[!"$Can_aCtrlMbAddrIdx"!] [!ENDWARNING*/!][!//
                [!ENDNOCODE!][!//
                (Can_HwHandleType)CAN_MAXMASKCOUNT, /* uIdMaskIndex */
                /* ControllerId  - based on the order from CanController list */
                [!SELECT "node:ref(CanControllerRef)"!]
                (uint8)[!"num:i(CanControllerId)"!]U,
                [!ENDSELECT!]
                /* ID Message type */
                CAN_[!"./CanIdType"!],
                /* Hardware Object handle type */
                CAN_[!"./CanObjectType"!],
                /* Hardware Object ID */
                (Can_HwHandleType)[!"./CanObjectId"!]U,
                /* Padding value */
                [!IF "ecu:get('Can.CanConfigSet.CanFdEnable')='STD_ON'"!]
                #if (CAN_FD_MODE_ENABLE == STD_ON)
                (uint8)[!IF "node:exists(./CanFdPaddingValue)"!][!"num:i(./CanFdPaddingValue)"!]U[!ELSE!]0U[!ENDIF!],
                #endif
                [!ENDIF!]
                /* MessageId */
                (Can_IdType)0x0U,
                /* Hardware Filter Count */
                (uint8)0U,
                /* Hw Filter Config */
                NULL_PTR,
                /* Message Buffer is Tx normal */
                CAN_TX_MB,
                /* Buffer Index in Message buffer ram */
                (uint8)[!"num:hextoint($CtrlMbIdx)"!]U,
                /* Data Payload length */
                (uint8)[!"num:i($PayloadLength)"!]U,
                /* MainFunction RW period reference */
                (uint8)[!IF "node:exists(./CanMainFunctionRWPeriodRef)"!][!"node:name(node:ref(./CanMainFunctionRWPeriodRef))"!][!ELSE!]0xFFU[!ENDIF!],
                /* Message buffer address */
                CAN_U32HWBUFFERADDR_[!"node:ref(./CanControllerRef)/CanControllerId"!]_[!"num:hextoint($CtrlMbAddrIdx)"!],
                [!NOCODE!] [!VAR "CtrlMbAddrIdx_int" = "num:hextoint($CtrlMbAddrIdx)"!] [!VAR "CtrlMbAddrIdx" = "num:inttohex($CtrlMbAddrIdx_int + 1, 2)"!][!ENDNOCODE!][!//
                #if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
                [!IF "(node:exists(CanTriggerTransmitEnable) and (CanTriggerTransmitEnable ='true'))"!]
                /* The parameter is used to detect the MB which run with trigger transmit feature */
                (boolean)TRUE,
                    [!IF "CanObjectType != 'TRANSMIT'"!]
                    [!ERROR!]
                        For [!"node:name(.)"!], The trigger transmit only valid when CanObjectType is TRANSMIT.
                    [!ENDERROR!]
                    [!ENDIF!]
                [!ELSE!]
                    /* The parameter is used to detect the MB which run with trigger transmit feature */
                    (boolean)FALSE,
                [!ENDIF!]
                #endif
                /* Object uses polling */
                [!IF "(node:exists(CanHardwareObjectUsesPolling) and (CanHardwareObjectUsesPolling = 'true')) or ((node:ref(CanControllerRef)/CanRxProcessing = 'POLLING') and (CanObjectType = 'RECEIVE')) or ((node:ref(CanControllerRef)/CanTxProcessing = 'POLLING') and (CanObjectType = 'TRANSMIT'))"!]
                /* The parameter is used to detect the MB which is use Polling or Interrupt */
                (boolean)TRUE, /* [!"@name"!] uses Polling */
                [!ELSE!]
                /* The parameter is used to detect the MB which is use Polling or Interrupt */
                (boolean)FALSE, /* [!"@name"!] uses Interrupt */
                [!ENDIF!]
                [!ENDINDENT!][!//
                },[!CR!]
                [!ENDFOR!]
        [!ENDIF!]
        [!ENDINDENT!]
        [!ENDLOOP!]
        [!ENDINDENT!]
    };
[!ENDSELECT!]
[!ENDINDENT!]

/*==================================================================================================*/
/**
* @brief          Configuration of FlexCan controller
* @details        Configuration of FlexCan controller
*
*/
[!INDENT "0"!]
[!SELECT "CanConfigSet"!]
    [!LOOP "node:order(./CanController/*, './CanControllerId')"!]
        /**
        *   @brief  Can Baudrate Config of [!"@name"!]
        */
        [!VAR "OutCanClockFrequencyFromMcu" = "0"!]
        [!IF "./CanGeneral/CanEnableDualClockMode = 'true'"!]
        [!VAR "OutCanClockFrequencyFromMcu_Alternate" = "0"!]
        [!ENDIF!]
        [!/*CALL "CanClockFrequency_M"*/!]
        [!VAR "CanClockSrc" = "node:ref(./CanCpuClockRef)/McuClockReferencePointFrequency"!]
        [!IF "node:value(../../../CanGeneral/CanEnableDualClockMode) = 'true'"!]
            [!VAR "CanClockSrcAlternate" = "node:ref(./CanCpuClockRefAlternate)/McuClockReferencePointFrequency"!]
        [!ENDIF!]
        /*
        =================================================
        Clock Size = [!"$CanClockSrc"!] Hz  - Clock from BUS. [!CR!]
        =================================================
         */
        [!IF "CanControllerActivation = 'true'"!]
        /* Configuration for CanController_ID_[!"CanControllerId"!] == [!"CanHwChannel"!] */
        [!VAR "BaudrateConfigCount" = "num:i(count(./CanControllerBaudrateConfig/*))"!]
        static const Can_BaudrateConfigType Can_aBaudrateConfig_Ctrl[!"./CanControllerId"!][[!"$BaudrateConfigCount"!]U]=
        {
            [!INDENT "4"!]
            [!VAR "BaudrateIdx" = "0"!]
            [!LOOP "node:order(./CanControllerBaudrateConfig/*, './CanControllerBaudRateConfigID')"!]
            {
                [!INDENT "8"!]
                [!VAR "TimeQuantum" = "num:i(./CanControllerPrescaller) div $CanClockSrc"!]
                [!VAR "BaudrateIdx" = "num:i($BaudrateIdx + 1)"!]
                /*Can_bEnhanceCBTEnable*/
                (boolean)[!IF "CanBaudrateTypeSuport = 'ENHANCE_CBT'"!]TRUE[!ELSE!]FALSE[!ENDIF!],[!CR!]
                /* Tx Bit Rate Switch */
                (boolean)[!IF "node:exists(./CanControllerFdBaudrateConfig)"!][!"text:toupper(./CanControllerFdBaudrateConfig/CanControllerTxBitRateSwitch)"!][!ELSE!]FALSE[!ENDIF!],[!CR!]
                /* FD enable */
                (boolean)[!"text:toupper(node:exists(./CanControllerFdBaudrateConfig))"!],
                /* Nominal bit rate */
                {
                    [!INDENT "12"!]
                    [!VAR "NumOfTQN" = "($CanClockSrc div (./CanControllerBaudRate * 1000 * ./CanControllerPrescaller))"!][!// Number of Tq in normal bit time.
                    [!IF "node:value(../../../../../CanGeneral/CanEnableDualClockMode) = 'true'"!]
                        [!VAR "NumOfTQNAlternate" = "($CanClockSrcAlternate div (./CanControllerBaudRate * 1000 * ./CanControllerPrescallerAlternate))"!]
                        [!IF "$NumOfTQNAlternate != $NumOfTQN"!]
                            [!WARNING!]
                                The total time quanta configured ([!"$NumOfTQN"!]) with Normal Prescaler is not equal to
                                the Alternate one computed ([!"$NumOfTQNAlternate"!]) with Alternate Prescaler.
                            [!ENDWARNING!]
                        [!ENDIF!]
                    [!ENDIF!]
                    [!IF "./CanAdvancedSetting = 'false'"!]
                        [!IF "$NumOfTQN != num:i(./CanControllerPropSeg + ./CanControllerSeg1 + ./CanControllerSeg2 + ./CanControllerSyncSeg)"!][!//
                            [!WARNING!]
                                The total time quanta configured ([!"(num:i(./CanControllerPropSeg + ./CanControllerSeg1 + ./CanControllerSeg2 + ./CanControllerSyncSeg))"!]) is not equal to
                                the one computed ([!"$NumOfTQN"!]) from Can Clock, Prescaler and Nominal Baudrate configured
                            [!ENDWARNING!]
                        [!ENDIF!][!//
                        (uint16)[!"num:i(CanControllerBaudRate)"!]U,     /*[!"CanControllerBaudRate"!]kbps baud rate */
                        (uint8)[!"num:i(./CanControllerPropSeg - 1)"!]U,       /*PropSeg-1*/
                        (uint8)[!"num:i(./CanControllerSeg1 - 1)"!]U,       /*Seg1 -1*/
                        (uint8)[!"num:i(./CanControllerSeg2 - 1)"!]U,       /*Seg2 -1*/
                        (uint16)[!"num:i(./CanControllerPrescaller - 1)"!]U,      /*Prescaller -1*/
                        (uint8)[!"num:i(./CanControllerSyncJumpWidth - 1)"!]U       /*SJWN-1*/
                    [!ELSE!]
                        [!VAR "BusPropogationDelay" = "5 div 1000000000"!][!//      /*Hard coded to 5ns/m.*/
                        [!VAR "PhysicalDelayOfBus" = "(./CanBusLength) * $BusPropogationDelay"!]
                        [!VAR "tPropseg" = "2 * ($PhysicalDelayOfBus + (./CanPropDelayTranceiver) div 1000000000)"!]
                        [!VAR "CanPropSegN" = "num:i(ceiling($tPropseg div $TimeQuantum))"!]
                        [!IF "$CanPropSegN >= 1 and $CanPropSegN <= 8"!]
                            [!VAR "CanPhaseSeg" = "num:i($NumOfTQN - $CanPropSegN - $CanSyncSeg)"!]
                            [!IF "$CanPhaseSeg >= 3 and $CanPhaseSeg <= 16"!]
                                [!IF "($CanPhaseSeg > 3) and (($CanPhaseSeg mod 2) = 1) and $CanPropSegN + 1 <= 8"!]
                                    [!VAR "CanPropSegN" = "$CanPropSegN + 1"!]
                                    [!VAR "CanPhaseSeg1N" = "num:i(($CanPhaseSeg -1) div 2)"!]
                                    [!VAR "CanPhaseSeg2N" = "num:i($CanPhaseSeg1N)"!]
                                [!ELSE!]
                                    [!IF "num:i($CanPhaseSeg mod 2) = 0"!]
                                        [!VAR "CanPhaseSeg1N" = "num:i($CanPhaseSeg div 2)"!]
                                        [!VAR "CanPhaseSeg2N" = "num:i($CanPhaseSeg1N)"!]
                                    [!ELSE!]
                                        [!VAR "CanPhaseSeg1N" = "num:i(($CanPhaseSeg - 1) div 2)"!]
                                        [!VAR "CanPhaseSeg2N" = "num:i($CanPhaseSeg1N + 1)"!]
                                    [!ENDIF!]
                                [!ENDIF!]
                                [!IF "$CanPhaseSeg1N < 4"!][!// RJW is the smaller of 4 and PHASE_SEG1.
                                    [!VAR "CanSJWN" = "$CanPhaseSeg1N"!]
                                [!ELSE!]
                                    [!VAR "CanSJWN" = "4"!]
                                [!ENDIF!]
                                [!VAR "baudrate_recalculated" = "$CanClockSrc div ((($CanPropSegN + $CanPhaseSeg1N + $CanPhaseSeg2N + $CanSyncSeg) * num:i(./CanControllerPrescaller)) * 1000)"!][!// /* re-calculate bitrate
                                [!IF "($baudrate_recalculated != ./CanControllerBaudRate)"!]
                                    [!WARNING!]
                                        For [!"./@name"!] of [!"../../@name"!]
                                        Baurate after automatic calculation ([!"$baudrate_recalculated"!]Kbps) is not equal to expected value ([!"./CanControllerBaudRate"!])Kbps,
                                        changing prescler to have an even value of timequanta may resolve it!
                                    [!ENDWARNING!]
                                [!ENDIF!]
                            [!ELSE!]
                                [!ERROR!]
                                    For [!"./@name"!] of [!"../../@name"!]
                                    PHASE_SEG1 + PHASE_SEG2 is ([!"$CanPhaseSeg"!]) and it's out of range [3:16]
                                [!ENDERROR!]
                            [!ENDIF!]
                        [!ELSE!]
                            [!ERROR!]
                                For [!"./@name"!] of [!"../../@name"!]
                                Propagation Segment is ([!"$CanPropSegN"!]) and it's out of range [1:8]

                                The formula used:
                                TimeQuantum = Presscaler div CanClockSrc
                                BusPropagationDelay = 5e-9 s/m
                                PhysicalDelayOfBus = CanBusLength * BusPropagationDelay
                                tPropSeg = 2 * (PhysicalDelayOfBus + CanPropDelayTranceiver div 1000000000)
                                PropSeg = ROUND_UP(tPropSeg div TimeQuantum)
                            [!ENDERROR!]
                        [!ENDIF!]
                        (uint16)[!"num:i(CanControllerBaudRate)"!]U,      /*[!"CanControllerBaudRate"!]kbps baud rate */
                        (uint8)[!"num:i($CanPropSegN - 1)"!]U,       /*PropSeg -1*/
                        (uint8)[!"num:i($CanPhaseSeg1N - 1)"!]U,       /* SEG1-1 - Segment 1 */
                        (uint8)[!"num:i($CanPhaseSeg2N - 1)"!]U,       /* SEG2-1 - Segment 2 */
                        (uint16)[!"num:i(./CanControllerPrescaller - 1)"!]U,      /*Prescaller -1*/
                        (uint8)[!"num:i($CanSJWN - 1)"!]U              /*RJW-1*/
                    [!ENDIF!]
                    [!ENDINDENT!]
                },
                /* Tx Arbitration Start delay */
                (uint8)[!"num:i(./CanTxArbitrationStartDelay)"!]U,[!CR!]
                #if (CAN_FD_MODE_ENABLE == STD_ON)
                /* Data bit rate */
                [!IF "node:exists(./CanControllerFdBaudrateConfig) and (./CanControllerFdBaudrateConfig/CanControllerTxBitRateSwitch = 'true')"!]
                    [!VAR "NumOfTQD" = "($CanClockSrc div (./CanControllerFdBaudrateConfig/CanControllerFdBaudRate * 1000 * ./CanControllerPrescaller))"!]
                    [!SELECT "./CanControllerFdBaudrateConfig"!]
                    {
                        [!IF "node:exists(./CanFdControllerPrescaller)"!]
                            [!VAR "NumOfTQD" = "($CanClockSrc div (./CanControllerFdBaudRate * 1000 * ./CanFdControllerPrescaller))"!]
                        [!ENDIF!]
                        [!IF "$NumOfTQD != num:i(./CanControllerPropSeg + ./CanControllerSeg1 + ./CanControllerSeg2 + ./CanControllerFdSyncSeg)"!]
                            [!WARNING!]
                                The total time quanta configured ([!"(num:i(./CanControllerPropSeg + ./CanControllerSeg1 + ./CanControllerSeg2 + ./CanControllerFdSyncSeg))"!]) is over than
                                the one computed ([!"$NumOfTQD"!]) from Can Clock, Prescaler and Data Baudrate configured
                            [!ENDWARNING!]
                        [!ENDIF!]
                        [!INDENT "12"!]
                        (uint16)[!"num:i(./CanControllerFdBaudRate)"!]U,      /*[!"./CanControllerFdBaudRate"!]kbps baud rate */
                        (uint8)[!"num:i(./CanControllerPropSeg)"!]U,        /*PropSeg*/
                        (uint8)[!"num:i(./CanControllerSeg1 - 1)"!]U,       /*Seg1 -1*/
                        (uint8)[!"num:i(./CanControllerSeg2 - 1)"!]U,       /*Seg2 -1*/
                        [!IF "node:exists(CanFdControllerPrescaller)"!]
                        (uint16)[!"num:i(node:value(CanFdControllerPrescaller) - 1)"!]U,       /*Prescaller -1 */
                        [!ELSE!]
                        (uint16)[!"num:i(node:value(../CanControllerPrescaller) - 1)"!]U,       /*Prescaller -1 */
                        [!ENDIF!]
                        (uint8)[!"num:i(./CanControllerSyncJumpWidth - 1)"!]U       /*RJW-1 */
                        [!ENDINDENT!]
                    },
                    [!ENDSELECT!]
                [!ELSE!]
                    {
                        (uint16)0U,
                        (uint8)0U,
                        (uint8)0U,
                        (uint8)0U,
                        (uint16)0U,
                        (uint8)0U
                    },
                [!ENDIF!]

                [!IF "node:exists(./CanControllerFdBaudrateConfig/CanControllerSspOffset)"!]
                    /* Tranceiver Delay Enable */
                    (boolean)TRUE,
                    /* Tranceiver Delay Compensation Offset */
                    (uint8)[!"num:i(./CanControllerFdBaudrateConfig/CanControllerSspOffset)"!]U
                [!ELSE!][!// Disable Tranceiver Delay.
                    (boolean)FALSE,
                    (uint8)0U
                [!ENDIF!]

                [!IF "node:exists(./CanControllerFdBaudrateConfig)"!]
                , (uint32)(
                    #if (CAN_CONTROLLER_FD_ISO_CANFD == STD_ON)
                    [!IF "(node:value(../../CanControllerFdISO) = 'true')"!]
                    (uint32)((uint32)1U<<FLEXCAN_FD_CTRL2_ISOCANFD_SHIFT_U32)
                    [!ELSE!]
                    (uint32)((uint32)0U<<FLEXCAN_FD_CTRL2_ISOCANFD_SHIFT_U32)
                    [!ENDIF!]
                    #endif
                    #if (CAN_CONTROLLER_FD_PREXCEN == STD_ON)
                    [!IF "(node:value(../../CanControllerPrExcEn)= 'true')"!]
                    | (uint32)((uint32)1U<<FLEXCAN_FD_CTRL2_PREXCEN_SHIFT_U32)
                    [!ELSE!]
                    | (uint32)((uint32)0U<<FLEXCAN_FD_CTRL2_PREXCEN_SHIFT_U32)
                    [!ENDIF!]
                    #endif
                    #if (CAN_CONTROLLER_FD_EDFLTDIS == STD_ON)
                    [!IF "(node:value(../../CanControllerEdgeFilter) = 'true')"!]
                    | (uint32)((uint32)1U<<FLEXCAN_FD_CTRL2_EDFLTDIS_SHIFT_U32)
                    [!ELSE!]
                    | (uint32)((uint32)0U<<FLEXCAN_FD_CTRL2_EDFLTDIS_SHIFT_U32)
                    [!ENDIF!]
                    #endif
                    )
                [!ELSE!]
                    , (uint32)0U
                [!ENDIF!]
                #endif
                [!ENDINDENT!]
                #if (CAN_SET_BAUDRATE_API == STD_ON)
                ,(uint16)[!"CanControllerBaudRateConfigID"!]
                #endif
            }[!IF "$BaudrateIdx < $BaudrateConfigCount"!],[!ENDIF!][!CR!]
            [!ENDLOOP!]
            [!ENDINDENT!]
        };
    [!ENDIF!]
    [!ENDLOOP!]
[!ENDSELECT!]
[!ENDINDENT!]
/*==================================================================================================*/
/**
* @brief          Description of individual FlexCan controllers on chip
* @details        Description of individual FlexCan controllers on chip
*
*/
[!VAR "LoopVar"="0"!]
[!INDENT "0"!]
[!SELECT "CanConfigSet"!]
    [!VAR "CSET_NR" = "num:i(0)"!]
    static const Can_ControlerDescriptorType ControlerDescriptors[!"$CSET_NR"!]_PB[CAN_MAXCONTROLLERCOUNT_[!"$CSET_NR"!]] =
    {
        [!INDENT "4"!]
        [!VAR "MASK_COUNT4"="num:i(count(CanController/*))"!]
        [!VAR "END_COMMA4"="0"!]
        [!VAR "tableidcount" = "0"!]
        [!LOOP "node:order(CanController/*,'node:value(CanControllerId)')"!]
           /* ControlerDescriptor of CanController_ID_[!"node:value(CanControllerId)"!] == [!"CanHwChannel"!]*/
            {
                [!INDENT "8"!]
                [!IF "CanControllerActivation = 'true'"!]
                    /* No. of Message Buffers for current controller - u8MaxMBCount */
                    [!VAR "CtrlID" = "CanControllerId"!]
                    [!VAR "CtrlNumberOfMbUsed" = "text:split($Can_aNumberOfMbUsed, '#')[position() - 1 = $CtrlID]"!]
                    (uint8)[!"num:i($CtrlNumberOfMbUsed)"!]U,
                    [!VAR "CanControllerRxEnhancedFifoEnable" = "false()"!]
                    [!VAR "CanControllerRxFifoEnable" = "false()"!]
                    [!IF "node:exists(CanRxFiFo) and node:name(CanRxFiFo) = 'CanLegacyFiFo'"!][!//
                        [!VAR "CanControllerRxFifoEnable" = "true()"!][!//
                    [!ELSE!][!//
                    [!IF "node:exists(CanRxFiFo) and node:name(CanRxFiFo) = 'CanEnhanceFiFo'"!][!//
                        [!VAR "CanControllerRxFifoEnable" = "true()"!]
                    [!ENDIF!][!//
                    [!ENDIF!][!//
                    /* No. of BaudRate configured for current controller - u8MaxBaudRateCount */
                    [!VAR "maxbrcount" = "num:i(count(CanControllerBaudrateConfig/*))"!]
                    (uint8)[!"num:i($maxbrcount)"!]U,
                    [!IF "contains(node:path(node:ref(CanControllerDefaultBaudrate)),node:path(CanControllerBaudrateConfig))"!]
                    [!ELSE!]
                        [!ERROR!]
                            Please select CanControllerDefaultBaudrate from the "[!"substring-after(node:path(CanControllerBaudrateConfig),'ELEMENTS/')"!]" container.
                        [!ENDERROR!]
                    [!ENDIF!]
                    /* Default BaudRate configured for current controller - u8DefaultBaudRateIndex */
                    [!VAR "defaultbaudrateref" = "node:path(node:ref(CanControllerDefaultBaudrate))"!]
                    [!VAR "defaultbaudrateindex" = "0"!]
                    [!LOOP "CanControllerBaudrateConfig/*"!]
                        [!IF "$defaultbaudrateref = node:path(.)"!]
                            (uint8)[!"num:i($defaultbaudrateindex)"!]U,
                            [!BREAK!]
                        [!ENDIF!]
                        [!VAR "defaultbaudrateindex" = "$defaultbaudrateindex + 1"!]
                    [!ENDLOOP!]
                     /* pControllerBaudrateConfigsPtr - pControllerBaudrateConfigsPtr*/
                     Can_aBaudrateConfig_Ctrl[!"CanControllerId"!],
                    #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
                        [!IF "node:exists(./CanRxFiFo) and node:name(./CanRxFiFo) = 'CanLegacyFiFo'"!]
                            [!SELECT "./CanRxFiFo"!]
                            [!VAR "LegacyIDType" = "../../../CanHardwareObject/*[CanHwObjectCount = 6 and text:contains(string(CanControllerRef), $CtrlName) and CanObjectType = 'RECEIVE']/CanIdType"!]
                            [!IF "./CanIdAcceptanceMode = 'FORMAT_A'"!][!// format A
                                [!VAR "RXFGMASK" = "num:hextoint('0xC0000000')"!][!// mask for IDE, RTR
                                [!IF "$LegacyIDType = 'STANDARD'"!][!//
                                    [!VAR "temp" = "bit:shl(CanLegacyFIFOGlobalMask0, 19)"!][!//
                                    [!VAR "RXFGMASK" = "bit:or($RXFGMASK, $temp)"!][!//
                                [!ELSE!][!//
                                    [!VAR "temp" = "bit:shl(CanLegacyFIFOGlobalMask0, 1)"!][!//
                                    [!VAR "RXFGMASK" = "bit:or($RXFGMASK, $temp)"!][!//
                                [!ENDIF!][!//
                            [!ELSEIF "./CanIdAcceptanceMode = 'FORMAT_B'"!][!// format B
                                [!VAR "RXFGMASK" = "num:hextoint('0xC000C000')"!][!// mask for IDE, RTR
                                [!IF "$LegacyIDType = 'STANDARD'"!][!//
                                    [!VAR "temp" = "bit:shl(CanLegacyFIFOGlobalMask0, 19)"!][!//
                                    [!VAR "RXFGMASK" = "bit:or($RXFGMASK, $temp)"!][!//
                                    [!VAR "temp" = "bit:shl(CanLegacyFIFOGlobalMask1, 3)"!][!//
                                    [!VAR "RXFGMASK" = "bit:or($RXFGMASK, $temp)"!][!//
                                [!ELSE!][!//
                                    [!VAR "temp" = "bit:shr(CanLegacyFIFOGlobalMask0, 15)"!][!//
                                    [!VAR "temp" = "bit:shl($temp, 16)"!][!//
                                    [!VAR "RXFGMASK" = "bit:or($RXFGMASK, $temp)"!][!//
                                    [!VAR "temp" = "bit:shr(CanLegacyFIFOGlobalMask1, 15)"!][!//
                                    [!VAR "temp" = "bit:shl($temp, 0)"!][!//
                                    [!VAR "RXFGMASK" = "bit:or($RXFGMASK, $temp)"!][!//
                                [!ENDIF!][!//
                            [!ELSE!][!// format C
                                [!VAR "RXFGMASK" = "0"!][!// no mask for IDE, RTR
                                [!IF "$LegacyIDType = 'STANDARD'"!][!//
                                    [!VAR "temp" = "bit:shr(CanLegacyFIFOGlobalMask0, 3)"!][!//
                                    [!VAR "temp" = "bit:shl($temp, 24)"!][!//
                                    [!VAR "RXFGMASK" = "bit:or($RXFGMASK, $temp)"!][!//
                                    [!VAR "temp" = "bit:shr(CanLegacyFIFOGlobalMask1, 3)"!][!//
                                    [!VAR "temp" = "bit:shl($temp, 16)"!][!//
                                    [!VAR "RXFGMASK" = "bit:or($RXFGMASK, $temp)"!][!//
                                    [!VAR "temp" = "bit:shr(CanLegacyFIFOGlobalMask2, 3)"!][!//
                                    [!VAR "temp" = "bit:shl($temp, 8)"!][!//
                                    [!VAR "RXFGMASK" = "bit:or($RXFGMASK, $temp)"!][!//
                                    [!VAR "temp" = "bit:shr(CanLegacyFIFOGlobalMask3, 3)"!][!//
                                    [!VAR "temp" = "bit:shl($temp, 0)"!][!//
                                    [!VAR "RXFGMASK" = "bit:or($RXFGMASK, $temp)"!][!//
                                [!ELSE!][!//
                                    [!VAR "temp" = "bit:shr(CanLegacyFIFOGlobalMask0, 21)"!][!//
                                    [!VAR "temp" = "bit:shl($temp, 24)"!][!//
                                    [!VAR "RXFGMASK" = "bit:or($RXFGMASK, $temp)"!][!//
                                    [!VAR "temp" = "bit:shr(CanLegacyFIFOGlobalMask1, 21)"!][!//
                                    [!VAR "temp" = "bit:shl($temp, 16)"!][!//
                                    [!VAR "RXFGMASK" = "bit:or($RXFGMASK, $temp)"!][!//
                                    [!VAR "temp" = "bit:shr(CanLegacyFIFOGlobalMask2, 21)"!][!//
                                    [!VAR "temp" = "bit:shl($temp, 8)"!][!//
                                    [!VAR "RXFGMASK" = "bit:or($RXFGMASK, $temp)"!][!//
                                    [!VAR "temp" = "bit:shr(CanLegacyFIFOGlobalMask3, 21)"!][!//
                                    [!VAR "temp" = "bit:shl($temp, 0)"!][!//
                                    [!VAR "RXFGMASK" = "bit:or($RXFGMASK, $temp)"!][!//
                                [!ENDIF!][!//
                            [!ENDIF!][!//
                            [!LOOP "node:order(../../../CanHardwareObject/*,'node:value(CanObjectId)')"!]
                                [!IF "node:ref(CanControllerRef)/CanControllerId = $CtrlID and CanObjectType = 'RECEIVE'"!]
                                    [!VAR "ObjectFilterCount" = "num:i(count(./CanHwFilter/*))"!][!// Count number of Hw filter configured for HwObject
                                    [!IF "node:ref(./CanControllerRef)/CanRxFiFo/CanIdAcceptanceMode = 'FORMAT_A'"!]
                                        [!VAR "ObjectFilterCount" = "$ObjectFilterCount"!]
                                    [!ELSEIF "node:ref(./CanControllerRef)/CanRxFiFo/CanIdAcceptanceMode = 'FORMAT_B'"!]
                                        [!VAR "ObjectFilterCount" = "num:i($ObjectFilterCount div 2)"!]
                                    [!ELSEIF "node:ref(./CanControllerRef)/CanRxFiFo/CanIdAcceptanceMode = 'FORMAT_C'"!]
                                        [!VAR "ObjectFilterCount" = "num:i($ObjectFilterCount div 4)"!]
                                    [!ENDIF!]
                                    [!/*WARNING!]
                                    DEBUG: Classic CAN legacy fifo MB addr  CtrlID : [!"$CtrlID"!]ObjectFilterCount: [!"$ObjectFilterCount"!]
                                    [!ENDWARNING*/!]
                                [!ENDIF!]
                            [!ENDLOOP!]
                            /* Global mask of Legacy FIFO */
                            (uint32)[!"num:inttohex($RXFGMASK, 8)"!]U,
                            /* Number of MBs used by Rx Fifo  */
                            (uint8)[!"num:i(num:i($ObjectFilterCount div 4) + 6)"!]U,
                            /* ID Acceptance Mode */
                            [!"concat('CAN_LEGACY_FIFO_', node:value(./CanIdAcceptanceMode))"!],
                            /* Legacy FIFO Warning Notification */
                            [!IF "./CanFiFoWarnNotif != 'NULL_PTR'"!][!"normalize-space(./CanFiFoWarnNotif)"!][!ELSE!]NULL_PTR[!ENDIF!],
                            /* Legacy FIFO Overflow Notification */
                            [!IF "./CanFiFoOverflowNotif != 'NULL_PTR'"!][!"normalize-space(./CanFiFoOverflowNotif)"!][!ELSE!]NULL_PTR[!ENDIF!],
                            [!ENDSELECT!]
                        [!ELSE!]
                            /* --- Default values when Legacy FIFO is not available --- */
                            /* Global mask of Legacy FIFO */
                            (uint32)0xFFFFFFFFU,
                            /* Number of MBs used by Rx Fifo  */
                            (uint8)0U,
                            /* ID Acceptance Mode */
                            CAN_LEGACY_FIFO_FORMAT_A,
                            /* Legacy FIFO Warning Notification */
                            NULL_PTR,
                            /* Legacy FIFO Overflow Notification */
                            NULL_PTR,
                        [!ENDIF!]
                        [!IF "(node:exists(CanRxFiFo) and node:name(CanRxFiFo) = 'CanLegacyFiFo')"!]
                            [!VAR "FirstHrhFifo" = "1000000"!]
                            [!LOOP "node:order(../../CanHardwareObject/*,'node:value(CanObjectId)')"!]
                                [!IF "node:ref(CanControllerRef)/CanControllerId = $CtrlID and CanObjectType = 'RECEIVE'"!]
                                    [!VAR "FirstHrhFifo" = "CanObjectId"!]
                                    [!BREAK!]
                                [!ENDIF!]
                            [!ENDLOOP!]
                            [!IF "$FirstHrhFifo = 1000000"!][!/* There is not any HRH used to FIFO */!]
                                [!ERROR!]
                                    For node:name(.), At least one HRH in the CanHardwareObject container should be configured for this controller(if RX FIFO is enabled).
                                [!ENDERROR!]
                            [!ENDIF!]
                            (uint16)[!"$FirstHrhFifo"!]U, /* First HRH used for RX FIFO */
                        [!ELSE!]
                            (uint16)0U, /* First HRH used for RX FIFO */
                        [!ENDIF!]
                    #endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */
                    #if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
                    [!IF "node:exists(./CanRxFiFo) and node:name(./CanRxFiFo) = 'CanEnhanceFiFo'"!]
                    [!SELECT "./CanRxFiFo"!]
                    [!IF "./CanFiFoOverflowNotif != 'NULL_PTR'"!][!"normalize-space(./CanFiFoOverflowNotif)"!][!ELSE!]NULL_PTR[!ENDIF!],
                    [!ENDSELECT!]
                    [!ELSE!]
                        NULL_PTR,
                    [!ENDIF!]
                    #endif
                    #if (CAN_FD_MODE_ENABLE == STD_ON)
                        /* Message Buffer Data Size for three RAM regions */
                        (uint32)(
                                    [!INDENT "18"!]
                                    [!IF "(ecu:get('Can.CanConfigSet.CanFdEnable')='STD_ON') and (node:exists(CanControllerBaudrateConfig/*/CanControllerFdBaudrateConfig))"!]
                                        /* Exist FD */
                                        [!IF "node:name(./CanRamBlock) = 'CanRamBlockSpecified'"!]
                                            [!VAR "payload0" = "substring-before(substring-after(./CanRamBlock/CanBlock0PayloadLength,'_'),'_')"!]
                                            [!VAR "payload1" = "substring-before(substring-after(./CanRamBlock/CanBlock1PayloadLength,'_'),'_')"!]
                                            [!VAR "payload2" = "substring-before(substring-after(./CanRamBlock/CanBlock2PayloadLength,'_'),'_')"!]
                                            /* CanSpecifiedRAMBlockSize */
                                            ((uint32)CAN_[!"$payload0"!]_BYTES_PAYLOAD_U32 << (uint32)FLEXCAN_MBDSR0_OFFSET_U8) |
                                            ((uint32)CAN_[!"$payload1"!]_BYTES_PAYLOAD_U32 << (uint32)FLEXCAN_MBDSR1_OFFSET_U8) |
                                            ((uint32)CAN_[!"$payload2"!]_BYTES_PAYLOAD_U32 << (uint32)FLEXCAN_MBDSR2_OFFSET_U8)
                                        [!ELSE!]
                                            [!VAR "payload" = "substring-before(substring-after(./CanRamBlock/CanBlockUnifiedPayloadLength,'_'),'_')"!]
                                            /* CanUnifiedRAMBlockSize */
                                            ((uint32)CAN_[!"$payload"!]_BYTES_PAYLOAD_U32 << (uint32)FLEXCAN_MBDSR0_OFFSET_U8) |
                                            ((uint32)CAN_[!"$payload"!]_BYTES_PAYLOAD_U32 << (uint32)FLEXCAN_MBDSR1_OFFSET_U8) |
                                            ((uint32)CAN_[!"$payload"!]_BYTES_PAYLOAD_U32 << (uint32)FLEXCAN_MBDSR2_OFFSET_U8)
                                        [!ENDIF!]
                                    [!ELSE!]
                                        0U
                                    [!ENDIF!]
                                    [!ENDINDENT!]
                       [!WS "8"!]),
                    #endif
                    /* ===== Controller Options ===== -  u32Options*/
                    (uint32)(
                                [!INDENT "20"!]
                                [!IF "(node:exists(CanRxFiFo) and node:name(CanRxFiFo) = 'CanLegacyFiFo')"!]
                                    CAN_CONTROLLERCONFIG_RXFIFO_U32 | /* Legacy RX Fifo Enabled */
                                [!ELSE!]
                                    /* RX  Legacy Fifo Disabled */
                                [!ENDIF!]
                                [!IF "(node:exists(CanRxFiFo) and node:name(CanRxFiFo) = 'CanEnhanceFiFo')"!]
                                    CAN_CONTROLLERCONFIG_ERFIFO_U32 | /* Enhance RX Fifo Enabled */
                                [!ELSE!]
                                    /* RX Enhance Rx Fifo Disabled */
                                [!ENDIF!]
                                [!IF "CanHRTimeStampSupport = 'true' "!]
                                    CAN_CONTROLLERCONFIG_HR_TIMER_EN_U32 |  /* HR timer enable when use enhance fifo */
                                [!ENDIF!]
                                [!IF "node:exists(CanErrorNotification) and (normalize-space(/CanErrorNotification) != 'NULL_PTR')"!]
                                    CAN_CONTROLLERCONFIG_ERR_EN_U32 | /* Error Notification enabled */
                                [!ELSE!]
                                    /* Error Notification disable */
                                [!ENDIF!]
                                [!IF "(node:exists(CanRxFiFo) and node:name(CanRxFiFo) = 'CanLegacyFiFo')"!]
                                    #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
                                        [!IF "(normalize-space(CanRxFifoOverflowNotification) != 'NULL_PTR')"!]
                                            CAN_CONTROLLERCONFIG_OVER_EN_U32 | /* Rx Fifo Overflow handling enabled */
                                        [!ELSE!]
                                            /* Rx Fifo Overflow handling disabled */
                                        [!ENDIF!]
                                        [!IF "(normalize-space(CanRxFifoWarningNotification) != 'NULL_PTR')"!]
                                            CAN_CONTROLLERCONFIG_WARN_EN_U32 | /* Rx Fifo Warning handling enabled */
                                        [!ELSE!]
                                            /* Rx Fifo Warning handling disabled */
                                        [!ENDIF!]
                                        [!IF "CanRxFifo/CanControllerIDAcceptanceMode = 'A'"!]
                                            CAN_CONTROLLERCONFIG_IDAM_A_U32 | /* ID Acceptance Mode A */
                                        [!ELSEIF "CanRxFifo/CanControllerIDAcceptanceMode = 'B'"!]
                                            CAN_CONTROLLERCONFIG_IDAM_B_U32 | /* ID Acceptance Mode B */
                                        [!ELSEIF "CanRxFifo/CanControllerIDAcceptanceMode = 'C'"!]
                                            CAN_CONTROLLERCONFIG_IDAM_C_U32 | /* ID Acceptance Mode C */
                                        [!ELSEIF "CanRxFifo/CanControllerIDAcceptanceMode = 'D'"!]
                                            CAN_CONTROLLERCONFIG_IDAM_D_U32 | /* ID Acceptance Mode D: All frames rejected */
                                        [!ENDIF!]
                                    #endif
                                [!ENDIF!]
                                [!IF "(node:exists(CanRxFiFo) and node:name(CanRxFiFo) = 'CanEnhanceFiFo')"!]
                                    #if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
                                        [!IF "(normalize-space(CanRxFifoOverflowNotification) != 'NULL_PTR')"!]
                                            CAN_CONTROLLERCONFIG_ER_OVER_EN_U32 | /* Rx Fifo Overflow handling enabled */
                                        [!ELSE!]
                                            /* Rx Enhance Fifo Overflow handling disabled */
                                        [!ENDIF!]
                                    #endif
                                [!ENDIF!]
                                [!VAR "canName" = "@name"!]
                                [!IF "CanRxProcessing != 'POLLING'"!]
                                    [!IF "node:exists(../../CanHardwareObject/*[text:split(CanControllerRef, '/')[5] = $canName and CanObjectType = 'RECEIVE' and (not(node:exists(CanHardwareObjectUsesPolling)) or (node:exists(CanHardwareObjectUsesPolling) and node:value(CanHardwareObjectUsesPolling) = 'false'))])"!]
                                        CAN_CONTROLLERCONFIG_RXINT_EN_U32 | /* There is At least one interrupt HRH */
                                    [!ELSE!]
                                        /* Rx Interrupt was disabled */
                                    [!ENDIF!]
                                [!ELSE!]
                                    /* Rx Interrupt was disabled */
                                [!ENDIF!]
                                [!IF "CanTxProcessing != 'POLLING'"!]
                                    [!IF "node:exists(../../CanHardwareObject/*[text:split(CanControllerRef, '/')[5] = $canName and CanObjectType = 'TRANSMIT' and (not(node:exists(CanHardwareObjectUsesPolling)) or (node:exists(CanHardwareObjectUsesPolling) and node:value(CanHardwareObjectUsesPolling) = 'false'))])"!]
                                        CAN_CONTROLLERCONFIG_TXINT_EN_U32 | /* There is At least one interrupt HTH */
                                    [!ELSE!]
                                        /* Tx Interrupt was disabled */
                                    [!ENDIF!]
                                [!ELSE!]
                                    /* Tx Interrupt was disabled */
                                [!ENDIF!]
                                0U
                                [!ENDINDENT!]
                    [!WS "8"!])
                [!ELSE!]
                    /* No. of Message Buffers for current controller - u8MaxMBCount */
                    (uint8)0U,
                    /* No. of BaudRate configured for current controller - u8MaxBaudRateCount */
                    (uint8)0U,
                    /* Default BaudRate configured for current controller */
                    (uint8)0U,
                    /* pControllerBaudrateConfigsPtr */
                    ControllerBaudrateCfgSet[!"$CSET_NR"!]_PB_[!"CanControllerId"!],

                    #if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
                    /*Rx Fifo Global mask value*/
                    (uint32)0U,
                    /* Number of MBs used by Rx Fifo */
                    (uint8)0U,
                    /* Pointer to RxFifo Overflow notification function. */
                    NULL_PTR,
                    /* Pointer to RxFifo Warning notification function. */
                    NULL_PTR,
                    /* First HRH used for RX FIFO */
                    (uint16)0U,
                    #endif /* (CAN_LEGACY_FIFO_ENABLE == STD_ON) */
                    #if (CAN_FD_MODE_ENABLE == STD_ON)
                        /* Message Buffer Data Size for three RAM regions */
                        (uint32)0U,
                    #endif
                    /* ===== Controller Options ===== */
                    (uint32)(0U)
                [!ENDIF!]
               [!ENDINDENT!]
            }[!//
            [!VAR "END_COMMA4"="$END_COMMA4 + 1"!][!//
            [!IF "$END_COMMA4 < $MASK_COUNT4"!][!//
                , /* ControlerDescriptors CanController_[!"node:value(CanControllerId)"!] end */
            [!ENDIF!]
            [!CR!]
        [!ENDLOOP!]
        [!ENDINDENT!]
    };
[!ENDSELECT!]
[!ENDINDENT!]

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
/*==================================================================================================*/
/**
* @brief          Top level structure containing all Can driver configurations
* @details        Top level structure containing all Can driver configurations
*
*/
[!VAR "LoopVar"="0"!]
[!INDENT "0"!]
[!SELECT "CanConfigSet"!]
    [!VAR "CSET_NR" = "num:i(0)"!]
    /* @violates @ref Can_PBcfg_c_REF_4 Violates MISRA 2004 Required Rule 8.10*/
    [!IF "((../IMPLEMENTATION_CONFIG_VARIANT != 'VariantPostBuild') and (variant:size()>1)) or (../IMPLEMENTATION_CONFIG_VARIANT = 'VariantPostBuild')"!]
        const Can_ConfigType Can_Config[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!] =
    [!ELSE!]
        const Can_ConfigType Can_Config =
    [!ENDIF!]
    {
        [!INDENT "4"!]
        #if CAN_BCC_SUPPORT_ENABLE == STD_ON
        Can_FilterMasks[!"$CSET_NR"!]_PB, /*  - pFilterMasks */
        #endif
        /* MessageBufferConfigContainer - MBConfigContainer */
        {
            [!INDENT "8"!]
            MessageBufferConfigs[!"$CSET_NR"!]_PB, /* pMessageBufferConfigsPtr */
            (Can_HwHandleType)CAN_MAXMBCOUNT_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!], /* uMessageBufferConfigCount */
            [!ENDINDENT!]
        },

        ControlerDescriptors[!"$CSET_NR"!]_PB, /* FlexCAN controller description - ControlerDescriptors*/

        /* The index of the first HTH configured */
        [!VAR "Can_First_HTH_Index" = "0"!]
        [!VAR "Can_Check_ExistHTH" = "0"!]
        [!LOOP "node:order(CanHardwareObject/*,'node:value(CanObjectId)')"!]
            [!IF "CanObjectType = 'TRANSMIT'"!]
                [!IF "$Can_Check_ExistHTH = 0"!]
                    [!VAR "Can_First_HTH_Index" = "CanObjectId"!]
                [!ENDIF!]
                [!VAR "Can_Check_ExistHTH" = "1"!]
            [!ENDIF!]
        [!ENDLOOP!]
        [!IF "$Can_Check_ExistHTH = 0"!][!/* Unless it has any HTH, Can_First_HTH_Index will be equal Max MB count  */!]
            (Can_HwHandleType)CAN_MAXMBCOUNT_PB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]
        [!ELSE!]
            (Can_HwHandleType)[!"num:i($Can_First_HTH_Index)"!]U
        [!ENDIF!]
        [!ENDINDENT!]
    };
[!ENDSELECT!]
[!ENDINDENT!]
/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

#define CAN_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/* @violates @ref Can_PBcfg_c_REF_1 MISRA 2004  Rule 19.1, #include preceded by non preproc directives.*/
/* @violates @ref Can_PBcfg_c_REF_2 MISRA 2004 Rule 19.15, Repeated include file MemMap.h  */
#include "Can_MemMap.h"

#ifdef __cplusplus
}
#endif

/** @} */
