/**
*   @file           Eth_GeneralTypes.h
*   @version 1.0.0
*
*   @brief   AUTOSAR Base driver type definitions header file
*   @details Definitions of types for the Ethernet driver
*            This file contains sample code only. It is not part of the production code deliverables
*   @addtogroup BASE_COMPONENT
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : none
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef ETH_GENERALTYPES_H
#define ETH_GENERALTYPES_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Eth_GeneralTypes_h_REF_1
*      Violates MISRA 2004 Required Rule 1.4, A compiler/linker shall be checked to ensure that 31
*      character significance and case sensitivity are supported for external identifiers.
*      The used compilers use more than 31 chars for identifiers
* @section Eth_GeneralTypes_h_REF_2
*     Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to prevent the
*     contents of a header file being included twice.
*     This is not a violation since all header files are protected against multiple inclusions
* @section [global]
*     Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
*     on the significance of more than 31 characters. The used compilers use more than 31 chars for
*     identifiers.
* @section [global]
*     Violates MISRA 2004 Required Rule 20.2, The names of standard library macros, objects and
*     functions shall not be reused. The driver needs to use defines starting with letter E.

*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/*
 * @violates @ref Eth_GeneralTypes_h_REF_2 precautions to prevent the
 * contents of a header file being included twice  */
#include "ComStack_Types.h" /* Mandatory include - see the SWS */

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define ETH_GENERALTYPES_AR_RELEASE_MAJOR_VERSION     4
#define ETH_GENERALTYPES_AR_RELEASE_MINOR_VERSION     4
#define ETH_GENERALTYPES_AR_RELEASE_REVISION_VERSION  0
#define ETH_GENERALTYPES_SW_MAJOR_VERSION             1
#define ETH_GENERALTYPES_SW_MINOR_VERSION             0
#define ETH_GENERALTYPES_SW_PATCH_VERSION             0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
/**
* @brief          The Ethernet driver state.
* @details        A variable of this type holds the state of the Ethernet driver
*                 module. The driver is at the ETH_STATE_UNINIT at the beginning
*                 until the Eth_Init() function is called. The state remains
*                 equal to the ETH_STATE_INIT until the Eth_ControllerInit()
*                 function is called. Then the state is ETH_STATE_ACTIVE.
* @implements     Eth_StateType_enumeration
*/
typedef enum
{
    ETH_STATE_UNINIT = 0, /**< The driver has not been initialized yet */
    ETH_STATE_INIT,       /**< The driver has not been configured but
                               the controller has not been initialized yet */
} Eth_StateType;

/**
* @brief          The Ethernet controller mode.
* @details        This type is used to store the information whether the
*                 Ethernet controller is stopped or running.
* @implements     Eth_ModeType_enumeration
*/
typedef enum
{
    ETH_MODE_DOWN = 0,    /**< Controller is shut down */
    ETH_MODE_ACTIVE       /**< Controller is active */
}  Eth_ModeType;

/**
* @brief          The Ethernet reception status
* @details        This status is returned by the @c Eth_Receive() function to indicate
*                 whether any frame has been received and if yes, whether there is any
*                 frame still waiting in the queue (for another @c Eth_Receive() call).
* @implements     Eth_RxStatusType_enumeration
*/
 typedef enum
{
    ETH_RECEIVED = 0,   /**< A frame has been received and there are no more frames in the queue */
    ETH_NOT_RECEIVED,   /**< No frames received */
    ETH_RECEIVED_MORE_DATA_AVAILABLE, /**< A frame received and at least another one
                                          in the queue detected */
} Eth_RxStatusType;
 /**
* @brief          Action type for PHY address filtering
* @details        The Enumeration type describes the action to be taken
*                 for the MAC address given in *PhysAddrPtr
* @implements     Eth_FilterActionType_enumeration
*/
typedef enum
{
    ETH_ADD_TO_FILTER = 0,    /**< Add address to the filter */
    ETH_REMOVE_FROM_FILTER    /**< Remove address */
} Eth_FilterActionType;

/**
* @brief          The Ethernet quality of timestamp type
* @details        Depending on the HW, quality information regarding the evaluated time stamp
*                 might be supported. If not supported, the value shall be always Valid. For
*                 Uncertain and Invalid values, the upper layer shall discard the time stamp.
* @implements     Eth_TimeStampQualType_enum
*/
typedef enum
{
    ETH_VALID = 0,         /**< Success */
    ETH_INVALID,       /**< General failure */
    ETH_UNCERTAIN     /**< Ethernet hardware access failure */
}  Eth_TimeStampQualType;

typedef enum{
    ETH_SAFETY_STIMER = 0,
    ETH_MCU_PPS_PAD,
    ETH_IMU_PAD,
    ETH_MAIN_STIMER,
    ETH_MAIN_EMAC,
} Eth_ExternPPSCatchType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
* @brief         Frame type.
* @details       This type is used to pass the value of type or length field in the
*                Ethernet frame header. It is 16 bits long unsigned integer.
*                - Values less than or equal to 1500 represent the length.
*                - Values grater than 1500 represent the type (i.e. 0x800 = IP).
* @implements     Eth_FrameType_type
*/
typedef uint16 Eth_FrameType;

/**
* @brief         Type used to pass transmit or receive data to or from the driver.
* @details       This type was defined as 8 bit wide unsigned integer because
*                this definition is available on all CPU types.
* @implements     Eth_DataType_type
*/
typedef uint8 Eth_DataType;

/**
* @brief         Type used to identify the ethernet buffer.
* @details       This type was defined for index of buffer used in transmitted and received data.
* @implements     Eth_BufIdxType_type
*/
typedef uint32 Eth_BufIdxType;

/**
* @brief         Type used to express the timestamp value.
* @details       Variables of this type are used for expressing time stamps including relative time
*                and absolute calendar time. The absolute time starts acc. to "[5], Annex C/C1"
*                specification at 1970-01-01.
*                0 to 281474976710655s
*                == 3257812230d
*                [0xFFFF FFFF FFFF]
*                0 to 999999999ns
*                [0x3B9A C9FF]
*                invalid value in nanoseconds: [0x3B9A CA00] to [0x3FFF FFFF]
*                Bit 30 and 31 reserved, default: 0
* @implements    Eth_TimeStampType_struct
*/
typedef struct
{
    uint32 nanoseconds;   /**< @brief Nanoseconds part of the time */
    uint32 seconds;       /**< @brief 32 bit LSB of the 48 bits Seconds part of the time */
    uint16 secondsHi;     /**< @brief 16 bit MSB of the 48 bits Seconds part of the time */
} Eth_TimeStampType;

/**
* @brief         Type used to express the diff between timestamp values.
* @details       Variables of this type are used to express time differences in a usual way. The
*                described "TimeInterval" type referenced in ", chapter 6.3.3.3" will not be used
*                and hereby slightly simplified.
* @implements    Eth_TimeIntDiffType_structure
*/
typedef struct
{
    Eth_TimeStampType diff;   /**< @brief diff time difference */
    boolean sign;       /**< @brief Positive (True) Or negative (False) time */
} Eth_TimeIntDiffType;

/**
* @brief         Type used to express frequency ratio.
* @details       Variables of this type are used to express frequency ratios.
* @implements    Eth_RateRatioType_structure
*/
typedef struct
{
    Eth_TimeIntDiffType IngressTimeStampDelta;   /**< @brief   IngressTimeStampSync2 -IngressTimeStampSync1 */
    Eth_TimeIntDiffType OriginTimeStampDelta;       /**< @brief OriginTimeStampSync2[FUP2]-OriginTimeStampSync1[FUP1] */
} Eth_RateRatioType;

/**
* @brief         Type used to statistic counter for diagnostics.
* @details       Variables of this type are used to statistic counter for diagnostics.
* @implements    Eth_CounterType_structure
*/
typedef struct{
    uint32 DropPktBufOverrun;
    uint32 DropPktCrc;
    uint32 UndersizePkt;
    uint32 OversizePkt;
    uint32 AlgnmtErr;
    uint32 SqeTestErr;
    uint32 DiscInbdPkt;
    uint32 ErrInbdPkt;
    uint32 DiscOtbdPkt;
    uint32 ErrOtbdPkt;
    uint32 SnglCollPkt;
    uint32 MultCollPkt;
    uint32 DfrdPkt;
    uint32 LatCollPkt;
    uint32 HwDepCtr0;
    uint32 HwDepCtr1;
    uint32 HwDepCtr2;
    uint32 HwDepCtr3;
}Eth_CounterType;

/**
* @brief         Type used to statistic counter for diagnostics.
* @details       Variables of this type are used to statistic counter for diagnostics.
* @implements    Eth_RxStatsType_structure
*/
typedef struct
{
   uint32 RxStatsDropEvents;
   uint32 RxStatsOctets;
   uint32 RxStatsPkts;
   uint32 RxStatsBroadcastPkts;
   uint32 RxStatsMulticastPkts;
   uint32 RxStatsCrcAlignErrors;
   uint32 RxStatsUndersizePkts;
   uint32 RxStatsOversizePkts;
   uint32 RxStatsFragments;
   uint32 RxStatsJabbers;
   uint32 RxStatsCollisions;
   uint32 RxStatsPkts64Octets;
   uint32 RxStatsPkts65to127Octets;
   uint32 RxStatsPkts128to255Octets;
   uint32 RxStatsPkts256to511Octets;
   uint32 RxStatsPkts512to1023Octets;
   uint32 RxStatsPkts1024to1518Octets;
   uint32 RxUnicastFrames;
}Eth_RxStatsType;

/**
* @brief         Type used to statistic counter for diagnostics.
* @details       Variables of this type are used to statistic counter for diagnostics.
* @implements    Eth_TxStatsType_structure
*/
typedef struct
{
    uint32 TxNumberOfOctets;
    uint32 TxNUcastPkts;
    uint32 TxUniCastPkts;
}Eth_TxStatsType;

/**
* @brief         Type used to statistic counter for diagnostics.
* @details       Variables of this type are used to statistic counter for diagnostics.
* @implements    Eth_TxErrorCounterValuesType_structure
*/
typedef struct
{
    uint32 TxDroppedNoErrorPkts;
    uint32 TxDroppedErrorPkts;
    uint32 TxDeferredTrans;
    uint32 TxSingleCollision;
    uint32 TxMultipleCollision;
    uint32 TxLateCollision;
    uint32 TxExcessiveCollison;
}Eth_TxErrorCounterValuesType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* ETH_GENERALTYPES_H */
/** @} */
