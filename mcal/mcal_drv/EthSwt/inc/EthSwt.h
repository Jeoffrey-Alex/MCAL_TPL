/*==================================================================================================
*   Project              : AUTOSAR 4.4
*   Platform             : M57
*   Peripheral           : DWMAC
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/


#ifndef ETHSWT_H
#define ETHSWT_H

/**
*   @file
*
*   @addtogroup ETHSWT Ethernet Switch
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif


/*==================================================================================================
                                         INCLUDE FILES
==================================================================================================*/
#include "Eth_GeneralTypes.h"

/*==================================================================================================
                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ETHSWT_VENDOR_ID                    212
#define ETHSWT_MODULE_ID                    89
#define ETHSWT_AR_RELEASE_MAJOR_VERSION     4
#define ETHSWT_AR_RELEASE_MINOR_VERSION     4
#define ETHSWT_AR_RELEASE_REVISION_VERSION  0
#define ETHSWT_SW_MAJOR_VERSION             1
#define ETHSWT_SW_MINOR_VERSION             0
#define ETHSWT_SW_PATCH_VERSION             0

/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    /* Check if source file and Eth.h header file are of the same Autosar version */
    #if ((ETHSWT_AR_RELEASE_MAJOR_VERSION != ETH_GENERALTYPES_AR_RELEASE_MAJOR_VERSION) || \
         (ETHSWT_AR_RELEASE_MINOR_VERSION != ETH_GENERALTYPES_AR_RELEASE_MINOR_VERSION))
        #error "AutoSar Version Numbers of EthSwt.h and Eth_GeneralTypes.h are different"
    #endif
#endif

/*==================================================================================================
                                           CONSTANTS
==================================================================================================*/


/*==================================================================================================
                                       DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
                                             ENUMS
==================================================================================================*/


/*==================================================================================================
                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
                                     FUNCTION PROTOTYPES
==================================================================================================*/
extern Std_ReturnType EthSwt_EthRxProcessFrame(uint8 CtrlIdx,
                                                               Eth_BufIdxType BufIdx,
                                                               uint8** DataPtr,
                                                               uint16* LengthPtr,
                                                               boolean* IsMgmtFrameOnlyPtr
                                                              );

extern Std_ReturnType EthSwt_EthRxFinishedIndication(uint8 CtrlIdx, Eth_BufIdxType BufIdx);

extern Std_ReturnType EthSwt_EthTxPrepareFrame(uint8 CtrlIdx,
                                                               Eth_BufIdxType BufIdx,
                                                               uint8** DataPtr,
                                                               uint16* LengthPtr
                                                              );

extern void EthSwt_EthTxAdaptBufferLength(uint16* LengthPtr);

extern Std_ReturnType EthSwt_EthTxProcessFrame(uint8 CtrlIdx,
                                               Eth_BufIdxType BufIdx,
                                               uint8** DataPtr,
                                               uint16* LengthPtr
                                              );

extern Std_ReturnType EthSwt_EthTxFinishedIndication(uint8 CtrlIdx,
                                                                     Eth_BufIdxType BufIdx
                                                                    );

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* ETHSWT_H */

