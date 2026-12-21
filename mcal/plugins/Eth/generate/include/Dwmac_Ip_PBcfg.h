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

#ifndef DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_H
#define DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_H

/**
*   @file
*
*   @addtogroup DWMAC_DRIVER_CONFIGURATION DWMAC Driver Configuration
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
                                         INCLUDE FILES
 1) system and project includes
 2) needed interfaces from external units
 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
                                SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_VENDOR_ID                     212
#define DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_AR_RELEASE_MAJOR_VERSION      4
#define DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_AR_RELEASE_MINOR_VERSION      4
#define DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_AR_RELEASE_REVISION_VERSION   0
#define DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_SW_MAJOR_VERSION              1
#define DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_SW_MINOR_VERSION              0
#define DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_SW_PATCH_VERSION              5

/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
                                        LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/
[!NOCODE!]
[!IF "var:defined('postBuildVariant')"!][!//
  [!VAR "postBuildVariantNameUnderscore" = "concat('_',$postBuildVariant)"!][!//
[!CODE!]#define DWMAC_CONFIG_[!"$postBuildVariant"!]_PB \[!CR!][!ENDCODE!]
[!ELSE!][!//
  [!VAR "postBuildVariantNameUnderscore" = "string(null)"!][!//
[!CODE!]#define DWMAC_CONFIG_PB \[!CR!][!ENDCODE!]
[!ENDIF!][!//
    [!CODE!][!WS "4"!]extern const Dwmac_CtrlConfigType Dwmac_aCtrlConfigPB[!"$postBuildVariantNameUnderscore"!][];[!ENDCODE!]
[!ENDNOCODE!]

/*! @brief Device instance number */
[!NOCODE!]
[!LOOP "EthConfigSet/EthCtrlConfig/*"!]
[!CODE!][!//
#ifndef INST_DWMAC_[!"num:i(EthCtrlIdx)"!]
    #define INST_DWMAC_[!"num:i(EthCtrlIdx)"!]    ([!"num:i(EthCtrlIdx)"!]U)
#elif (INST_DWMAC_[!"num:i(EthCtrlIdx)"!] != [!"num:i(EthCtrlIdx)"!])
    #error "[TPS_ECUC_06074] Invalid configuration due to symbolic name values"
#endif
[!ENDCODE!]
[!ENDLOOP!]
[!ENDNOCODE!]


/* Used for allocation of TX buffers */
[!NOCODE!]
[!LOOP "EthConfigSet/EthCtrlConfig/*"!]
    [!VAR "CtrlIdx" = "node:value(EthCtrlIdx)"!]
    [!LOOP "EthCtrlConfigEgress/EthCtrlConfigEgressFifo/*"!]
        [!VAR "RingIdx" = "node:value(EthCtrlConfigEgressFifoIdx)"!]
[!CODE!][!//
#ifndef DWMAC_[!"num:i($CtrlIdx)"!]_TXRING_[!"num:i($RingIdx)"!]_DESCR
    #define DWMAC_[!"num:i($CtrlIdx)"!]_TXRING_[!"num:i($RingIdx)"!]_DESCR
#endif
#ifndef DWMAC_[!"num:i($CtrlIdx)"!]_TXRING_[!"num:i($RingIdx)"!]_DATA
    #define DWMAC_[!"num:i($CtrlIdx)"!]_TXRING_[!"num:i($RingIdx)"!]_DATA
#endif
[!ENDCODE!]
    [!ENDLOOP!]
[!ENDLOOP!]
[!ENDNOCODE!]

/* Used for allocation of RX buffers */
[!NOCODE!]
[!LOOP "EthConfigSet/EthCtrlConfig/*"!]
    [!VAR "CtrlIdx" = "node:value(EthCtrlIdx)"!]
    [!LOOP "EthCtrlConfigIngress/EthCtrlConfigIngressFifo/*"!]
        [!VAR "RingIdx" = "node:value(EthCtrlConfigIngressFifoIdx)"!]
[!CODE!][!//
#ifndef DWMAC_[!"num:i($CtrlIdx)"!]_RXRING_[!"num:i($RingIdx)"!]_DESCR
    #define DWMAC_[!"num:i($CtrlIdx)"!]_RXRING_[!"num:i($RingIdx)"!]_DESCR
#endif
#ifndef DWMAC_[!"num:i($CtrlIdx)"!]_RXRING_[!"num:i($RingIdx)"!]_DATA
    #define DWMAC_[!"num:i($CtrlIdx)"!]_RXRING_[!"num:i($RingIdx)"!]_DATA
#endif
[!ENDCODE!]
    [!ENDLOOP!]
[!ENDLOOP!]
[!ENDNOCODE!]

/* Maximum number of configured buffers for a Tx Ring */
[!NOCODE!]
[!LOOP "EthConfigSet/EthCtrlConfig/*"!]
    [!VAR "MaxCtrlTxBuffersSupported" = "num:i(node:fallback('->num:max(EthCtrlConfigEgress/EthCtrlConfigEgressFifo/*/EthCtrlConfigEgressFifoBufTotal)', 0))"!]
[!CODE!][!//
#ifndef DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_TXBUFF_SUPPORTED
    #define DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_TXBUFF_SUPPORTED    ([!"num:i($MaxCtrlTxBuffersSupported)"!]U)
#elif (DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_TXBUFF_SUPPORTED < [!"num:i($MaxCtrlTxBuffersSupported)"!])
    #undef DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_TXBUFF_SUPPORTED
    #define DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_TXBUFF_SUPPORTED    ([!"num:i($MaxCtrlTxBuffersSupported)"!]U)
#endif
[!ENDCODE!]
[!ENDLOOP!]
[!ENDNOCODE!]

/* Maximum number of configured buffers for an Rx Ring */
[!NOCODE!]
[!LOOP "EthConfigSet/EthCtrlConfig/*"!]
    [!VAR "MaxCtrlRxBuffersSupported" = "num:i(node:fallback('->num:max(EthCtrlConfigIngress/EthCtrlConfigIngressFifo/*/EthCtrlConfigIngressFifoBufTotal)', 0))"!]
[!CODE!][!//
#ifndef DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_RXBUFF_SUPPORTED
    #define DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_RXBUFF_SUPPORTED    ([!"num:i($MaxCtrlRxBuffersSupported)"!]U)
#elif (DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_RXBUFF_SUPPORTED < [!"num:i($MaxCtrlRxBuffersSupported)"!])
    #undef DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_RXBUFF_SUPPORTED
    #define DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_RXBUFF_SUPPORTED    ([!"num:i($MaxCtrlRxBuffersSupported)"!]U)
#endif
[!ENDCODE!]
[!ENDLOOP!]
[!ENDNOCODE!]

/* Maximum length of a single buffer across all Tx Rings */
[!NOCODE!]
[!LOOP "EthConfigSet/EthCtrlConfig/*"!]
    [!VAR "MaxCtrlTxBufferLengthSupported" = "num:i(node:fallback('->num:max(EthCtrlConfigEgress/EthCtrlConfigEgressFifo/*/EthCtrlConfigEgressFifoBufLenByte)', 64))"!]
[!CODE!][!//
#ifndef DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_TXBUFFLEN_SUPPORTED
    #define DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_TXBUFFLEN_SUPPORTED    ([!"num:i($MaxCtrlTxBufferLengthSupported)"!]U)
#elif (DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_TXBUFFLEN_SUPPORTED < [!"num:i($MaxCtrlTxBufferLengthSupported)"!])
    #undef DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_TXBUFFLEN_SUPPORTED
    #define DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_TXBUFFLEN_SUPPORTED    ([!"num:i($MaxCtrlTxBufferLengthSupported)"!]U)
#endif
[!ENDCODE!]
[!ENDLOOP!]
[!ENDNOCODE!]

/* Maximum length of a single buffer across all Rx Rings */
[!NOCODE!]
[!LOOP "EthConfigSet/EthCtrlConfig/*"!]
    [!VAR "MaxCtrlRxBufferLengthSupported" = "num:i(node:fallback('->num:max(EthCtrlConfigIngress/EthCtrlConfigIngressFifo/*/EthCtrlConfigIngressFifoBufLenByte)', 64))"!]
[!CODE!][!//
#ifndef DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_RXBUFFLEN_SUPPORTED
    #define DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_RXBUFFLEN_SUPPORTED    ([!"num:i($MaxCtrlRxBufferLengthSupported)"!]U)
#elif (DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_RXBUFFLEN_SUPPORTED < [!"num:i($MaxCtrlRxBufferLengthSupported)"!])
    #undef DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_RXBUFFLEN_SUPPORTED
    #define DWMAC_[!"num:i(EthCtrlIdx)"!]_MAX_RXBUFFLEN_SUPPORTED    ([!"num:i($MaxCtrlRxBufferLengthSupported)"!]U)
#endif
[!ENDCODE!]
[!ENDLOOP!]
[!ENDNOCODE!]

/*==================================================================================================
                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
                                       LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* DWMAC_IP_PBCFG[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_H */

