//PRQA S 0292, 0380, 3408 EOF

/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : ETH
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/

/**
*   @file
*   @implements Dwmac_Ip_PBcfg.c_Artifact
*   @addtogroup DWMAC_DRIVER_CONFIGURATION DWMAC Driver Configuration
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
#include "Dwmac_Ip_Types.h"
#include "Dwmac_Ip_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_VENDOR_ID_C                     212
#define DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_AR_RELEASE_MAJOR_VERSION_C      4
#define DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_AR_RELEASE_MINOR_VERSION_C      4
#define DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_AR_RELEASE_REVISION_VERSION_C   0
#define DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_SW_MAJOR_VERSION_C              1
#define DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_SW_MINOR_VERSION_C              0
#define DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_SW_PATCH_VERSION_C              5

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Checks against Dwmac_Ip_Types.h */
#if (DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_VENDOR_ID_C != DWMAC_IP_TYPES_VENDOR_ID)
    #error "Dwmac_Ip[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c and Dwmac_Ip_Types.h have different vendor ids"
#endif
#if ((DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_AR_RELEASE_MAJOR_VERSION_C    != DWMAC_IP_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_AR_RELEASE_MINOR_VERSION_C    != DWMAC_IP_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_AR_RELEASE_REVISION_VERSION_C != DWMAC_IP_TYPES_AR_RELEASE_REVISION_VERSION))
     #error "AUTOSAR Version Numbers of Dwmac_Ip[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c and Dwmac_Ip_Types.h are different"
#endif
#if ((DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_SW_MAJOR_VERSION_C != DWMAC_IP_TYPES_SW_MAJOR_VERSION) || \
     (DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_SW_MINOR_VERSION_C != DWMAC_IP_TYPES_SW_MINOR_VERSION) || \
     (DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_SW_PATCH_VERSION_C != DWMAC_IP_TYPES_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Dwmac_Ip[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c and Dwmac_Ip_Types.h are different"
#endif

/* Checks against Dwmac_Ip_Cfg.h */
#if (DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_VENDOR_ID_C != DWMAC_IP_CFG_VENDOR_ID)
    #error "Dwmac_Ip[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c and Dwmac_Ip_Cfg.h have different vendor ids"
#endif
#if ((DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_AR_RELEASE_MAJOR_VERSION_C    != DWMAC_IP_CFG_AR_RELEASE_MAJOR_VERSION) || \
     (DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_AR_RELEASE_MINOR_VERSION_C    != DWMAC_IP_CFG_AR_RELEASE_MINOR_VERSION) || \
     (DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_AR_RELEASE_REVISION_VERSION_C != DWMAC_IP_CFG_AR_RELEASE_REVISION_VERSION))
     #error "AUTOSAR Version Numbers of Dwmac_Ip[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c and Dwmac_Ip_Cfg.h are different"
#endif
#if ((DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_SW_MAJOR_VERSION_C != DWMAC_IP_CFG_SW_MAJOR_VERSION) || \
     (DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_SW_MINOR_VERSION_C != DWMAC_IP_CFG_SW_MINOR_VERSION) || \
     (DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_SW_PATCH_VERSION_C != DWMAC_IP_CFG_SW_PATCH_VERSION) \
    )
    #error "Software Version Numbers of Dwmac_Ip[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PBcfg.c and Dwmac_Ip_Cfg.h are different"
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
[!MACRO "GetPhysicalAddress"!][!//
[!NOCODE!]
    [!VAR "PhysAddr" = "'00:00:00:00:00:00'"!]
    [!IF "node:exists(EthCtrlPhyAddress)"!]
        [!VAR "PhysAddr" = "node:value(EthCtrlPhyAddress)"!]
    [!ENDIF!]

    [!FOR "AddrByteIdx" = "1" TO "6"!]
        [!CODE!][!"concat('0x', text:split($PhysAddr, ':')[num:i($AddrByteIdx)])"!]U[!IF "$AddrByteIdx < 6"!], [!ENDIF!][!ENDCODE!]
    [!ENDFOR!]
[!ENDNOCODE!][!//
[!ENDMACRO!][!//

[!MACRO "GetMacLayerType"!][!//
[!NOCODE!]
    [!VAR "MacLayer" = "string(null)"!]
    [!VAR "MacLayer" = "string(null)"!]

    [!IF "substring-after(EthCtrlMacLayerType, 'ETH_MAC_LAYER_TYPE_') = 'XMII'"!]
        [!IF "EthCtrlMacLayerSubType = 'STANDARD'"!]
            [!VAR "MacLayer" = "'MII'"!]
        [!ELSEIF "EthCtrlMacLayerSubType = 'SERIAL'"!]
            [!VAR "MacLayer" = "'SMII'"!]
        [!ELSEIF "EthCtrlMacLayerSubType = 'REDUCED'"!]
            [!VAR "MacLayer" = "'RMII'"!]
        [!ENDIF!]
    [!ELSEIF "substring-after(EthCtrlMacLayerType, 'ETH_MAC_LAYER_TYPE_') = 'XGMII'"!]
        [!IF "EthCtrlMacLayerSubType = 'STANDARD'"!]
            [!VAR "MacLayer" = "'GMII'"!]
        [!ELSEIF "EthCtrlMacLayerSubType = 'SERIAL'"!]
            [!VAR "MacLayer" = "'SGMII'"!]
        [!ELSEIF "EthCtrlMacLayerSubType = 'REDUCED'"!]
            [!VAR "MacLayer" = "'RGMII'"!]
        [!ENDIF!]
    [!ENDIF!]

    [!IF "$MacLayer = string(null)"!][!ERROR!]Unknown or unsupported media independent interface! ([!"EthCtrlMacLayerType"!], [!"EthCtrlMacLayerSubType"!])[!ENDERROR!][!ENDIF!]
    [!CODE!][!"$MacLayer"!][!ENDCODE!]
[!ENDNOCODE!][!//
[!ENDMACRO!][!//

[!MACRO "GetMacConfigMask"!][!//
[!NOCODE!]
    [!VAR "MacCfgMask" = "'0U'"!]

    [!LOOP "EthCtrlVendorSpecific/EthCtrlConfigMac/*"!]
        [!IF "node:value(.) = 'true'"!]
            [!VAR "MacCfgMask" = "concat($MacCfgMask, ' | (uint32)DWMAC_', @name)"!]
        [!ENDIF!]
    [!ENDLOOP!]

    [!IF "node:containsValue(../../../EthGeneral/EthCtrlOffloading/*, 'true')"!]
        [!VAR "MacCfgMask" = "concat($MacCfgMask, ' | (uint32)DWMAC_MAC_CONFIG_CHECKSUM_OFFLOAD')"!]
    [!ENDIF!]

    [!CODE!][!"$MacCfgMask"!][!ENDCODE!]
[!ENDNOCODE!][!//
[!ENDMACRO!][!//

[!MACRO "GetMacPktFilterMask"!][!//
[!NOCODE!]
    [!VAR "MacPktFilterMask" = "'0U'"!]

    [!LOOP "EthCtrlVendorSpecific/EthCtrlConfigPacketFilter/*"!]
        [!IF "node:value(.) = 'true'"!]
            [!VAR "MacPktFilterMask" = "concat($MacPktFilterMask, ' | (uint32)DWMAC_', @name)"!]
        [!ENDIF!]
    [!ENDLOOP!]

    [!CODE!][!"$MacPktFilterMask"!][!ENDCODE!]
[!ENDNOCODE!][!//
[!ENDMACRO!][!//

[!MACRO "GetPriorityMask", "QueueType"!][!//
[!NOCODE!]
    [!VAR "PriorityMask"     = "string(null)"!]
    [!VAR "PriorityListPath" = "concat('EthCtrlConfig', $QueueType, 'FifoPriorityAssignment')"!]

    [!LOOP "node:order(node:ref($PriorityListPath)/*, 'node:value(.)')"!]
        [!IF "$PriorityMask = string(null)"!]
            [!VAR "PriorityMask" = "concat($PriorityMask, '(uint8)DWMAC_VLAN_PRIORITY_', node:value(.))"!]
        [!ELSE!]
            [!VAR "PriorityMask" = "concat($PriorityMask, ' | (uint8)DWMAC_VLAN_PRIORITY_', node:value(.))"!]
        [!ENDIF!]
    [!ENDLOOP!]

    [!CODE!][!IF "$PriorityMask = string(null)"!]0U[!ELSE!][!"$PriorityMask"!][!ENDIF!][!ENDCODE!]
[!ENDNOCODE!][!//
[!ENDMACRO!][!//

[!MACRO "GetDmaBurstLength", "QueueType", "DataBusWidthInBytes", "MaxDataBusBurstLength"!][!//
[!NOCODE!]
    [!VAR "BufferLength" = "node:value(concat('EthCtrlConfig', $QueueType, 'FifoBufLenByte'))"!]
    [!VAR "BufferCount"  = "node:value(concat('EthCtrlConfig', $QueueType, 'FifoBufTotal'))"!]

    [!VAR "v1" = "num:i($BufferLength div $DataBusWidthInBytes)"!]
    [!VAR "v2" = "num:i(($BufferLength * $BufferCount div $DataBusWidthInBytes) div 2)"!]
    [!VAR "v3" = "num:i(2 * $MaxDataBusBurstLength)"!]

    [!VAR "BurstLength" = "num:min(text:split(concat($v1, ' ', $v2, ' ', $v3)))"!]

    [!// Round up BurstLength to next power of 2
    [!VAR "BurstLengthPow2" = "1"!]
    [!FOR "pow" = "1" TO "8"!]
        [!IF "$BurstLengthPow2 < $BurstLength"!]
            [!VAR "BurstLengthPow2" = "$BurstLengthPow2 * 2"!]
        [!ELSE!]
            [!BREAK!]
        [!ENDIF!]
    [!ENDFOR!]

    [!CODE!][!"num:i($BurstLengthPow2)"!]U[!ENDCODE!]
[!ENDNOCODE!][!//
[!ENDMACRO!][!//

[!MACRO "GetPortTransferRate"!][!//
[!NOCODE!]
    [!VAR "portTransferRate" = "0"!]

    [!IF "substring-after(EthCtrlMacLayerSpeed, 'ETH_MAC_LAYER_SPEED_') = '10M'"!]
        [!VAR "portTransferRate"   = "10000000"!]
        [!VAR "portClockFrequency" = "2500000"!]
    [!ELSEIF "substring-after(EthCtrlMacLayerSpeed, 'ETH_MAC_LAYER_SPEED_') = '100M'"!]
        [!VAR "portTransferRate"   = "100000000"!]
        [!VAR "portClockFrequency" = "25000000"!]
    [!ELSEIF "substring-after(EthCtrlMacLayerSpeed, 'ETH_MAC_LAYER_SPEED_') = '1G'"!]
        [!VAR "portTransferRate"   = "1000000000"!]
        [!VAR "portClockFrequency" = "125000000"!]
    [!ENDIF!]

    [!IF "$portTransferRate = 0"!][!ERROR!]Unknown or unsupported MAC Layer Speed! ([!"EthCtrlMacLayerSpeed"!])[!ENDERROR!][!ENDIF!]
    [!CODE!][!"num:i($portTransferRate)"!][!ENDCODE!]
[!ENDNOCODE!][!//
[!ENDMACRO!][!//

[!MACRO "GetPortBitsPerCycle"!][!//
[!NOCODE!]
    [!VAR "portTransferRate" = "0"!]
    [!VAR "portClockFrequency" = "0"!]

    [!IF "substring-after(EthCtrlMacLayerSpeed, 'ETH_MAC_LAYER_SPEED_') = '10M'"!]
        [!VAR "portTransferRate"   = "10000000"!]
        [!VAR "portClockFrequency" = "2500000"!]
    [!ELSEIF "substring-after(EthCtrlMacLayerSpeed, 'ETH_MAC_LAYER_SPEED_') = '100M'"!]
        [!VAR "portTransferRate"   = "100000000"!]
        [!VAR "portClockFrequency" = "25000000"!]
    [!ELSEIF "substring-after(EthCtrlMacLayerSpeed, 'ETH_MAC_LAYER_SPEED_') = '1G'"!]
        [!VAR "portTransferRate"   = "1000000000"!]
        [!VAR "portClockFrequency" = "125000000"!]
    [!ENDIF!]

    [!IF "$portTransferRate = 0"!][!ERROR!]Unknown or unsupported MAC Layer Speed! ([!"EthCtrlMacLayerSpeed"!])[!ENDERROR!][!ENDIF!]
    [!CODE!][!"num:i($portTransferRate div $portClockFrequency)"!][!ENDCODE!]
[!ENDNOCODE!][!//
[!ENDMACRO!][!//

[!MACRO "GateControl"!][!//
[!NOCODE!][!//
        [!VAR "GateNums" = "num:i(count(EthGateControlFifo/*) - 1)"!]
        [!VAR "GateControlReg" = "num:i(0)"!]
        [!FOR "FifoIdx" = "0" TO "$GateNums"!]
            [!LOOP "EthGateControlFifo/*"!]
                [!VAR "GateFifoIdx" = "node:ref(EthCtrlConfigFifoRef)/EthCtrlConfigEgressFifoIdx"!]
                [!IF "$GateFifoIdx = $FifoIdx"!]
                    [!IF "EthCtrlConfigGateStatus = 'OPEN'"!]
                        [!VAR "GateControlReg" = "bit:or(bit:shl(1,$FifoIdx),$GateControlReg)"!]
                    [!ENDIF!]
                    [!BREAK!]
                [!ENDIF!]
            [!ENDLOOP!]
            [!VAR "FifoIdx" = "$FifoIdx + 1"!]
        [!ENDFOR!]
    [!CODE!] [!"$GateControlReg"!]U[!ENDCODE!]
[!ENDNOCODE!][!//
[!ENDMACRO!][!//

[!MACRO "PreemptionClassic"!][!//
[!NOCODE!][!//
        [!VAR "GateNums" = "num:i(count(EthPreemptionClassification/*) - 1)"!]
        [!VAR "PreempClassReg" = "num:i(0)"!]
        [!FOR "FifoIdx" = "0" TO "$GateNums"!]
            [!LOOP "EthPreemptionClassification/*"!]
                [!VAR "PreemptionFifoIdx" = "node:ref(EthPreemptionFifoRef)/EthCtrlConfigEgressFifoIdx"!]
                [!IF "$PreemptionFifoIdx = $FifoIdx"!]
                    [!IF "EthCtrlConfigPreemptionClassification = 'PREEMPTABLE'"!]
                        [!VAR "PreempClassReg" = "bit:or(bit:shl(1,$FifoIdx),$PreempClassReg)"!]
                    [!ENDIF!]
                    [!BREAK!]
                [!ENDIF!]
            [!ENDLOOP!]
            [!VAR "FifoIdx" = "$FifoIdx + 1"!]
        [!ENDFOR!]

    [!CODE!] [!"$PreempClassReg"!]U[!ENDCODE!]
[!ENDNOCODE!][!//
[!ENDMACRO!][!//
/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
#define DWMAC_MAC_ADDR_LENGTH        (6U)

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define ETH_START_SEC_CODE
#include "Eth_MemMap.h"

/*! @brief Channel callbacks external declarations */
[!NOCODE!]
[!IF "EthConfigSet/EthCtrlConfig/*/EthCtrlEnableRxInterrupt"!]
[!CODE!]extern void Eth_RxIrqCallback(const uint8 CtrlIdx, const uint8 DMAChannel);[!CR!][!ENDCODE!]
[!ENDIF!]

[!IF "EthConfigSet/EthCtrlConfig/*/EthCtrlEnableTxInterrupt"!]
[!CODE!]extern void Eth_TxIrqCallback(const uint8 CtrlIdx, const uint8 DMAChannel);[!CR!][!ENDCODE!]
[!ENDIF!]

[!IF "node:containsValue(EthConfigSet/EthCtrlConfig/*/EthCtrlVendorSpecific/EthCtrlConfigSafety/*, 'true')"!]
[!CODE!]extern void Eth_Ipw_SafetyIrqCallback(const uint8 CtrlIdx, const Dwmac_Ip_SafetyErrorType Error);[!CR!][!ENDCODE!]
[!ENDIF!]
[!ENDNOCODE!]

[!VAR "WhiteSpacePPSinIrqNotification"="normalize-space(EthGeneral/PhcPPSinputNotifyIrq)"!]
[!IF "(string-length($WhiteSpacePPSinIrqNotification)>0) and (EthGeneral/PhcPPSinputNotifyIrq!='NULL_PTR') and (EthGeneral/PhcPPSinputNotifyIrq!='NULL')"!]
[!CODE!]extern void [!"EthGeneral/PhcPPSinputNotifyIrq"!](const uint8 CtrlIdx, const Dwmac_Ip_TimestampType time);[!CR!][!ENDCODE!]
[!ENDIF!]

[!VAR "WhiteSpacePPSoutIrqNotification"="normalize-space(EthGeneral/PhcPPSoutputNotifyIrq)"!]
[!IF "(string-length($WhiteSpacePPSoutIrqNotification)>0) and (EthGeneral/PhcPPSoutputNotifyIrq!='NULL_PTR') and (EthGeneral/PhcPPSoutputNotifyIrq!='NULL')"!]
[!CODE!]extern void [!"EthGeneral/PhcPPSoutputNotifyIrq"!](const uint8 CtrlIdx, const uint8 Channel);[!CR!][!ENDCODE!]
[!ENDIF!]


#define ETH_STOP_SEC_CODE
#include "Eth_MemMap.h"

/*==================================================================================================
*                                      BUFFER DECLARATIONS
==================================================================================================*/
#define ETH_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
#include "Eth_MemMap.h"

[!NOCODE!]
    [!LOOP "node:order(EthConfigSet/EthCtrlConfig/*, 'EthCtrlIdx')"!]
        [!VAR "CtrlIdx" = "node:value(EthCtrlIdx)"!]

        [!LOOP "node:order(EthCtrlConfigIngress/EthCtrlConfigIngressFifo/*, 'EthCtrlConfigIngressFifoIdx')"!]
            [!VAR "RingIdx" = "node:value(EthCtrlConfigIngressFifoIdx)"!]
[!CODE!]
extern Dwmac_Ip_BufferDescriptorType DWMAC_[!"num:i($CtrlIdx)"!]_RxRing_[!"num:i($RingIdx)"!]_DescBuffer[];
extern uint8 DWMAC_[!"num:i($CtrlIdx)"!]_RxRing_[!"num:i($RingIdx)"!]_DataBuffer[];
[!ENDCODE!]
        [!ENDLOOP!][!// RingIdx

        [!LOOP "node:order(EthCtrlConfigEgress/EthCtrlConfigEgressFifo/*, 'EthCtrlConfigEgressFifoIdx')"!]
            [!VAR "RingIdx" = "node:value(EthCtrlConfigEgressFifoIdx)"!]
[!CODE!]
extern Dwmac_Ip_BufferDescriptorType DWMAC_[!"num:i($CtrlIdx)"!]_TxRing_[!"num:i($RingIdx)"!]_DescBuffer[];
extern uint8 DWMAC_[!"num:i($CtrlIdx)"!]_TxRing_[!"num:i($RingIdx)"!]_DataBuffer[];
[!ENDCODE!]
        [!ENDLOOP!][!// RingIdx

    [!ENDLOOP!][!// CtrlIdx
[!ENDNOCODE!]

#define ETH_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
#include "Eth_MemMap.h"

/*==================================================================================================
*                                   STATE STRUCTURE DECLARATIONS
==================================================================================================*/
#define ETH_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Eth_MemMap.h"

[!NOCODE!]
    [!LOOP "node:order(EthConfigSet/EthCtrlConfig/*, 'EthCtrlIdx')"!]
        [!VAR "CtrlIdx" = "node:value(EthCtrlIdx)"!]
[!CODE!]
extern Dwmac_Ip_StateType DWMAC_[!"num:i($CtrlIdx)"!]_StateStructure;
[!ENDCODE!]
    [!ENDLOOP!][!// CtrlIdx
[!ENDNOCODE!]

#define ETH_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Eth_MemMap.h"

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/
#define ETH_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eth_MemMap.h"


/*! @brief The MAC address(es) of the configured controller(s) */
[!NOCODE!]
    [!VAR "NumOfEthCtrls" = "count(EthConfigSet/EthCtrlConfig/*)"!]
    [!IF "$NumOfEthCtrls > 0"!]
        [!LOOP "node:order(EthConfigSet/EthCtrlConfig/*, 'EthCtrlIdx')"!]
[!CODE!][!//
static const uint8 DWMAC_[!"num:i(EthCtrlIdx)"!]_au8MacAddrPB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][DWMAC_MAC_ADDR_LENGTH] = { [!CALL "GetPhysicalAddress"!] };
[!ENDCODE!]
        [!ENDLOOP!][!// EthCtrlConfig/*
    [!ENDIF!][!// $NumOfEthCtrls > 0
[!ENDNOCODE!]

[!NOCODE!]
    [!VAR "NumOfEthCtrls" = "count(EthConfigSet/EthCtrlConfig/*)"!]
    [!IF "$NumOfEthCtrls > 0"!]
        [!LOOP "node:order(EthConfigSet/EthCtrlConfig/*, 'EthCtrlIdx')"!]
            [!VAR "CtrlIdx" = "node:value(EthCtrlIdx)"!]
            [!VAR "NumOfRxFifos" = "count(EthCtrlConfigIngress/EthCtrlConfigIngressFifo/*)"!]
            [!IF "$NumOfRxFifos > 0"!]
[!CODE!]
/*! @brief Reception ring configuration structures */
static const Dwmac_Ip_RxRingConfigType DWMAC_[!"num:i($CtrlIdx)"!]_aRxRingConfigPB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][[!"num:i($NumOfRxFifos)"!]U] =
{
[!ENDCODE!]
    [!VAR "FirstFifo" = "1"!]
    [!LOOP "node:order(EthCtrlConfigIngress/EthCtrlConfigIngressFifo/*, 'EthCtrlConfigIngressFifoIdx')"!]
[!CODE!][!//
    [!IF "num:i($FirstFifo)=0"!],[!ENDIF!][!VAR "FirstFifo"="0"!]
    /* The configuration structure for Rx Ring [!"num:i(EthCtrlConfigIngressFifoIdx)"!] */
    {
        /*.ringDesc = */DWMAC_[!"num:i($CtrlIdx)"!]_RxRing_[!"num:i(EthCtrlConfigIngressFifoIdx)"!]_DescBuffer,
        /*.callback = */[!IF "../../../EthCtrlEnableRxInterrupt"!]Eth_RxIrqCallback[!ELSE!]NULL_PTR[!ENDIF!],
        /*.buffer = */DWMAC_[!"num:i($CtrlIdx)"!]_RxRing_[!"num:i(EthCtrlConfigIngressFifoIdx)"!]_DataBuffer,
        /*.interrupts = */(uint32)[!IF "../../../EthCtrlEnableRxInterrupt"!]DWMAC_CH_INTERRUPT_RI[!ELSE!]0U[!ENDIF!],
        /*.bufferLen = */[!"num:i(EthCtrlConfigIngressFifoBufLenByte)"!]U,
        /*.ringSize = */[!"num:i(EthCtrlConfigIngressFifoBufTotal)"!]U,
        /*.priorityMask = */[!CALL "GetPriorityMask",
                                   "QueueType" = "'Ingress'"!],
        /*.dmaBurstLength = */[!CALL "GetDmaBurstLength",
                                     "QueueType" = "'Ingress'",
                                     "DataBusWidthInBytes" = "8",
                                     "MaxDataBusBurstLength" = "32"!]
    }
[!ENDCODE!]
    [!ENDLOOP!][!// EthCtrlConfigIngress/EthCtrlConfigIngressFifo/*
[!CODE!]
};
[!ENDCODE!]
            [!ENDIF!][!// $NumOfRxFifos > 0
        [!ENDLOOP!][!// EthCtrlConfig/*
    [!ENDIF!][!// $NumOfEthCtrls > 0
[!ENDNOCODE!]


[!NOCODE!]
    [!VAR "NumOfEthCtrls" = "count(EthConfigSet/EthCtrlConfig/*)"!]
    [!IF "$NumOfEthCtrls > 0"!]
        [!LOOP "node:order(EthConfigSet/EthCtrlConfig/*, 'EthCtrlIdx')"!]
            [!VAR "CtrlIdx" = "node:value(EthCtrlIdx)"!]
            [!VAR "NumOfTxFifos" = "count(EthCtrlConfigEgress/EthCtrlConfigEgressFifo/*)"!]
            [!IF "$NumOfTxFifos > 0"!]
                [!VAR "transferRate"!][!CALL "GetPortTransferRate"!][!ENDVAR!]
                [!VAR "bitsPerCycle"!][!CALL "GetPortBitsPerCycle"!][!ENDVAR!]
[!CODE!]
/*! @brief Transmission ring configuration structures */
static const Dwmac_Ip_TxRingConfigType DWMAC_[!"num:i($CtrlIdx)"!]_aTxRingConfigPB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][[!"num:i($NumOfTxFifos)"!]U] =
{
[!ENDCODE!]
    [!VAR "FirstFifo" = "1"!]
    [!LOOP "node:order(EthCtrlConfigEgress/EthCtrlConfigEgressFifo/*, 'EthCtrlConfigEgressFifoIdx')"!]
[!CODE!][!//
    [!IF "num:i($FirstFifo)=0"!],[!ENDIF!][!VAR "FirstFifo"="0"!]
    /* The configuration structure for Tx Ring [!"num:i(EthCtrlConfigEgressFifoIdx)"!] */
    {
        /*.weight = */0U,
        /*.idleSlopeCredit = */0U,
        /*.sendSlopeCredit = */0U,
        /*.hiCredit = */0U,
        /*.loCredit = */0,
        /*.ringDesc = */DWMAC_[!"num:i($CtrlIdx)"!]_TxRing_[!"num:i(EthCtrlConfigEgressFifoIdx)"!]_DescBuffer,
        /*.callback = */[!IF "../../../EthCtrlEnableTxInterrupt"!]Eth_TxIrqCallback[!ELSE!]NULL_PTR[!ENDIF!],
        /*.buffer = */DWMAC_[!"num:i($CtrlIdx)"!]_TxRing_[!"num:i(EthCtrlConfigEgressFifoIdx)"!]_DataBuffer,
        /*.interrupts = */(uint32)[!IF "../../../EthCtrlEnableTxInterrupt"!]DWMAC_CH_INTERRUPT_TI[!ELSE!]0U[!ENDIF!],
        /*.bufferLen = */[!"num:i(EthCtrlConfigEgressFifoBufLenByte)"!]U,
        /*.ringSize = */[!"num:i(EthCtrlConfigEgressFifoBufTotal)"!]U,
        /*.priorityMask = */[!CALL "GetPriorityMask",
                               "QueueType" = "'Egress'"!],
        /*.dmaBurstLength = */[!CALL "GetDmaBurstLength",
                                     "QueueType" = "'Egress'",
                                     "DataBusWidthInBytes" = "8",
                                     "MaxDataBusBurstLength" = "32"!],
        /*.queueOpMode = */DWMAC_OP_MODE_DCB_GEN
    }
[!ENDCODE!]
    [!ENDLOOP!][!// EthCtrlConfigEgress/EthCtrlConfigEgressFifo/*
[!CODE!]
};
[!ENDCODE!]
            [!ENDIF!][!// $NumOfTxFifos > 0
        [!ENDLOOP!][!// EthCtrlConfig/*
    [!ENDIF!][!// $NumOfEthCtrls > 0
[!ENDNOCODE!]

/*! @brief Module configuration structure */
[!NOCODE!]
    [!VAR "NumOfEthCtrls" = "count(EthConfigSet/EthCtrlConfig/*)"!]
    [!IF "$NumOfEthCtrls > 0"!]
        [!LOOP "node:order(EthConfigSet/EthCtrlConfig/*, 'EthCtrlIdx')"!]
[!CODE!]
static const Dwmac_Ip_ConfigType DWMAC_[!"num:i(EthCtrlIdx)"!]_InitConfigPB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!] =
{
    /*.rxRingCount = */[!"num:i(count(EthCtrlConfigIngress/EthCtrlConfigIngressFifo/*))"!]U,
    /*.txRingCount = */[!"num:i(count(EthCtrlConfigEgress/EthCtrlConfigEgressFifo/*))"!]U,
#if (FEATURE_DWMAC_ASP_ALL || FEATURE_DWMAC_ASP_ECC)
    /*.safetyInterrupts = */0,
    /*.safetyCallback = */NULL_PTR,
#endif
    /*.interrupts = */([!IF "node:value(../../../EthGeneral/EthPhcPPSinInterruptEnable) = 'true' or node:value(../../../EthGeneral/EthPhcPPSoutInterruptEnable) = 'true'"!]DWMAC_MAC_INTERRUPT_TSIS[!ELSE!]0U[!ENDIF!]),
    /*.callback = */NULL_PTR,
    /*.miiMode = */DWMAC_[!CALL "GetMacLayerType"!]_MODE,
    /*.txSchedAlgo = */DWMAC_SCHED_ALGO_SP,
    /*.speed = */DWMAC_SPEED_[!"substring-after(EthCtrlMacLayerSpeed, 'ETH_MAC_LAYER_SPEED_')"!],
    /*.duplex = */DWMAC_[!"substring-after(EthCtrlVendorSpecific/EthCtrlConfigGeneral/EthDuplexMode, 'ETH_')"!],
    /*.macConfig = */[!CALL "GetMacConfigMask"!],
    /*.macPktFilterConfig = */[!CALL "GetMacPktFilterMask"!],
    /*.enableCtrl = */(boolean)FALSE,
	/* PPSinCallbackFunc = */[!VAR "WhiteSpaceNotification1"="normalize-space(../../../EthGeneral/PhcPPSinputNotifyIrq)"!][!//
	[!IF "(string-length($WhiteSpaceNotification1)>0) and (../../../EthGeneral/PhcPPSinputNotifyIrq!='NULL_PTR') and (../../../EthGeneral/PhcPPSinputNotifyIrq!='NULL')"!][!//
[!"../../../EthGeneral/PhcPPSinputNotifyIrq"!][!//
	[!ELSE!][!//
NULL_PTR[!//
	[!ENDIF!],
    /* PPSoutCallbackFunc = */[!VAR "WhiteSpaceNotification2"="normalize-space(../../../EthGeneral/PhcPPSoutputNotifyIrq)"!][!//
	[!IF "(string-length($WhiteSpaceNotification2)>0) and (../../../EthGeneral/PhcPPSoutputNotifyIrq!='NULL_PTR') and (../../../EthGeneral/PhcPPSoutputNotifyIrq!='NULL')"!][!//
[!"../../../EthGeneral/PhcPPSoutputNotifyIrq"!][!//
	[!ELSE!][!//
NULL_PTR[!//
	[!ENDIF!],
};
[!ENDCODE!]
        [!ENDLOOP!][!// EthCtrlConfig/*
    [!ENDIF!][!// $NumOfEthCtrls > 0
[!ENDNOCODE!]

[!NOCODE!]
    [!VAR "NumOfEthCtrls" = "count(EthConfigSet/EthCtrlConfig/*)"!]
    [!IF "$NumOfEthCtrls > 0"!]
        [!LOOP "node:order(EthConfigSet/EthCtrlConfig/*, 'EthCtrlIdx')"!]
            [!VAR "CtrlIdx" = "node:value(EthCtrlIdx)"!]
            [!VAR "NumOfTimeShaper" = "num:i(count(EthCtrlConfigTimeAwareShaper/EthCtrlConfigTimeAwareShaper/*))"!]
            [!LOOP "EthCtrlConfigTimeAwareShaper/EthCtrlConfigTimeAwareShaper/*"!]
                [!VAR "CycleNanoSecond" = "EthGateConfigCycleTime"!]
                [!CALL "SecondNanoSecondSplit", "NanoSecond" = "$CycleNanoSecond"!]
                [!VAR "NumOfGateList" = "num:i(count(EthGateControlList/*))"!]
                [!VAR "PreempClassReg"!][!CALL "PreemptionClassic"!][!ENDVAR!]
                [!VAR "EnablePreemtion" = "node:value(EthCtrlEnablePreemtion)"!]
                [!VAR "EthReleaseAdvanceTime" = "num:i(EthReleaseAdvanceTime)"!]
                [!VAR "EthHoldAdvanceTime" = "num:i(EthHoldAdvanceTime)"!]
                [!VAR "EthGateConfigExtendTime" = "num:i(EthGateConfigExtendTime)"!]
                [!VAR "EthGateConfigBaseTimeInNanoSecond" = "num:i(EthGateConfigBaseTimeInNanoSecond)"!]
                [!VAR "EthGateConfigBaseTimeInSecond" = "num:i(EthGateConfigBaseTimeInSecond)"!]
            [!ENDLOOP!]
[!CODE!]
static const Dwmac_Ip_TxGateControl Dwmac_Ip_GateControlListPB[!"num:i($CtrlIdx)"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][[!IF "$NumOfTimeShaper > 0"!][!"$NumOfGateList"!][!ELSE!]1[!ENDIF!]U] =
{
[!ENDCODE!]
    [!VAR "FirstGate" = "1"!]
    [!IF "$NumOfTimeShaper > 0"!]
        [!LOOP "EthCtrlConfigTimeAwareShaper/EthCtrlConfigTimeAwareShaper/*"!]
        [!LOOP "EthGateControlList/*"!]
        [!VAR "timeInterval" = "num:i(EthCtrlConfigInterval)"!]
[!CODE!][!//
    [!IF "num:i($FirstGate) = 0"!],[!ENDIF!][!VAR "FirstGate" = "0"!]
    {
        /*.timeInterval = */[!"$timeInterval"!]U,
        /*.gateControlFifo = */[!CALL "GateControl"!]
    }
[!ENDCODE!][!//
        [!ENDLOOP!]
        [!ENDLOOP!]
    [!ELSE!]
[!CODE!][!//
    {
        /*.timeInterval = */0U,
        /*.gateControlFifo = */0U
    }
[!ENDCODE!][!//
    [!ENDIF!]
[!CODE!]
};
[!ENDCODE!]
[!CODE!]
static const Dwmac_Ip_TxTimeAwareShaper DWMAC_[!"num:i($CtrlIdx)"!]_pTxTimeShaperPB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!] =
{
    /*.baseTimeSecond = */[!IF "$NumOfTimeShaper > 0"!][!"$EthGateConfigBaseTimeInSecond"!][!ELSE!]0[!ENDIF!]U,
    /*.baseTimenanoSecond = */[!IF "$NumOfTimeShaper > 0"!][!"$EthGateConfigBaseTimeInNanoSecond"!][!ELSE!]0[!ENDIF!]U,
    /*.cycleTimeSecond = */[!IF "$NumOfTimeShaper > 0"!][!"$cycleSecond"!][!ELSE!]0[!ENDIF!]U,
    /*.cycleTimeNanoSecond = */[!IF "$NumOfTimeShaper > 0"!][!"$cycleNanoSecond"!][!ELSE!]0[!ENDIF!]U,
    /*.extendedTime = */[!IF "$NumOfTimeShaper > 0"!][!"$EthGateConfigExtendTime"!][!ELSE!]0[!ENDIF!]U,
    /*.gateControlListDepth = */[!IF "$NumOfTimeShaper > 0"!][!"num:i($NumOfGateList)"!][!ELSE!]0[!ENDIF!]U,
    /*.releaseAdvanceTime = */[!IF "$NumOfTimeShaper > 0"!][!IF "$EnablePreemtion = 'true'"!][!"$EthReleaseAdvanceTime"!]U[!ELSE!]0U[!ENDIF!][!ELSE!]0U[!ENDIF!],
    /*.holdAdvanceTime = */[!IF "$NumOfTimeShaper > 0"!][!IF "$EnablePreemtion = 'true'"!][!"$EthHoldAdvanceTime"!]U[!ELSE!]0U[!ENDIF!][!ELSE!]0U[!ENDIF!],
    /*.preemptionClassification = */[!IF "$NumOfTimeShaper > 0"!][!IF "$EnablePreemtion = 'true'"!][!"$PreempClassReg"!][!ELSE!]0U[!ENDIF!][!ELSE!]0U[!ENDIF!],
    /*.GateControlList = */Dwmac_Ip_GateControlListPB[!"num:i($CtrlIdx)"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]
};
[!ENDCODE!]
        [!ENDLOOP!]
    [!ENDIF!]
[!ENDNOCODE!]

#define ETH_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eth_MemMap.h"

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
#define ETH_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eth_MemMap.h"

[!NOCODE!]
    [!VAR "NumOfEthCtrls" = "num:i(count(EthConfigSet/EthCtrlConfig/*))"!]
    [!IF "num:i($NumOfEthCtrls) > 0"!]
[!CODE!]
const Dwmac_CtrlConfigType Dwmac_aCtrlConfigPB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][[!"$NumOfEthCtrls"!]U] =
{
[!ENDCODE!]
    [!VAR "FirstCtrl" = "1"!]
    [!LOOP "EthConfigSet/EthCtrlConfig/*"!]
        [!VAR "CtrlHwId"  = "num:i(EthCtrlIdx)"!]
[!CODE!][!//
    [!IF "num:i($FirstCtrl)=0"!],[!ENDIF!][!VAR "FirstCtrl"="0"!]
    /* The configuration structure for Dwmac_aCtrlConfig[[!"num:i(@index)"!]U] */
    {
        &DWMAC_[!"$CtrlHwId"!]_StateStructure,
        &DWMAC_[!"$CtrlHwId"!]_InitConfigPB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!],
        &DWMAC_[!"$CtrlHwId"!]_aRxRingConfigPB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][0U],
        &DWMAC_[!"$CtrlHwId"!]_aTxRingConfigPB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][0U],
        &DWMAC_[!"$CtrlHwId"!]_au8MacAddrPB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!][0U],
        &DWMAC_[!"$CtrlHwId"!]_pTxTimeShaperPB[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]
    }
[!ENDCODE!]
    [!ENDLOOP!][!// EthCtrlConfig/*
[!CODE!][!//
};
[!ENDCODE!]
    [!ENDIF!][!// num:i($NumOfEthCtrls) > 0
[!ENDNOCODE!]

#define ETH_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Eth_MemMap.h"

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/


/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */
