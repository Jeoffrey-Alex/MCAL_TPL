/**
*   @file    Can.h
*   @implements Can.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Can - module interface.
*   @details API header for CAN driver.
*
*   @addtogroup CAN_DRIVER
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : FLEXCAN
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/


#ifndef CAN_H
#define CAN_H

#ifdef __cplusplus
extern "C"{
#endif

/*
(CAN043) The file Can.h contains the declaration of the Can module API.
(CAN037) The file Can.h only contains 'extern' declarations of constants, global data, type definitions and services
            that are specified in the Can module SWS.
*/

/**
* @file           Can.h
*/


/**
* @page misra_violations MISRA-C:2004 violations
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters. The used compilers use more than 31 chars for
* identifiers.
*
* @section [global]
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
* signifiance and case sensitivity are supported for external identifiers.
* The used compilers use more than 31 chars for identifiers.
*
* @section Can_h_REF_1
* Violates MISRA 2004 Advisory Rule 19.7, Function-like macro defined
* This violation is due to the requirement that request to have empty APIs if polling is not used.
*
* @section Can_h_REF_2
* Violates MISRA 2004 Required Rule 8.7, Global variables containing the generated configuration
* shall be defined in a separate source file and can't be defined inside a function although it is accessed
* by a single function.
*
* @section Can_h_REF_4
* Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
* There are different kinds of execution code sections.
*
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/**
* @file           Can.h
*/
#include "ComStack_Types.h"
#include "Can_Cfg.h"
#include "Can_GeneralTypes.h"


/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/*
    Internal micro-dependent versioning. Check of AUTOSAR & Vendor specification version.
*/
/**
* @{
* @file           Can.h
*/
#define CAN_VENDOR_ID                   212
#define CAN_MODULE_ID                   80
#define CAN_AR_RELEASE_MAJOR_VERSION    4
#define CAN_AR_RELEASE_MINOR_VERSION    4
#define CAN_AR_RELEASE_REVISION_VERSION 0
#define CAN_SW_MAJOR_VERSION            1
#define CAN_SW_MINOR_VERSION            1
#define CAN_SW_PATCH_VERSION            15
/**@}*/

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Can configuration header file are of the same vendor */
#if (CAN_VENDOR_ID != CAN_VENDOR_ID_CFG)
#error "Can.h and Can_Cfg.h have different vendor ids"
#endif
/* Check if current file and Can configuration header file are of the same module */
#if (CAN_MODULE_ID != CAN_MODULE_ID_CFG)
#error "Can.h and Can_Cfg.h have different module ids"
#endif
/* Check if current file and Can configuration header file are of the same Autosar version */
#if ((CAN_AR_RELEASE_MAJOR_VERSION != CAN_AR_RELEASE_MAJOR_VERSION_CFG_H) || \
     (CAN_AR_RELEASE_MINOR_VERSION != CAN_AR_RELEASE_MINOR_VERSION_CFG_H) || \
     (CAN_AR_RELEASE_REVISION_VERSION != CAN_AR_RELEASE_REVISION_VERSION_CFG_H))
  #error "AutoSar Version Numbers of Can.h and Can_Cfg.h are different"
#endif
/* Check if current file and CAN configuration header file are of the same software version */
#if ((CAN_SW_MAJOR_VERSION != CAN_SW_MAJOR_VERSION_CFG_H) || \
     (CAN_SW_MINOR_VERSION != CAN_SW_MINOR_VERSION_CFG_H) || \
     (CAN_SW_PATCH_VERSION != CAN_SW_PATCH_VERSION_CFG_H))
  #error "Software Version Numbers of Can.h and Can_Cfg.h are different"
#endif

/* Check if current file and CAN configuration header file are of the same software version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
#if ((CAN_AR_RELEASE_MAJOR_VERSION != COMTYPE_AR_RELEASE_MAJOR_VERSION) || \
     (CAN_AR_RELEASE_MINOR_VERSION != COMTYPE_AR_RELEASE_MINOR_VERSION) )
  #error "Software Version Numbers of Can.h and ComStack_Types.h are different"
#endif

#if ((CAN_AR_RELEASE_MAJOR_VERSION != CAN_GENERALTYPES_AR_RELEASE_MAJOR_VERSION) || \
     (CAN_AR_RELEASE_MINOR_VERSION != CAN_GENERALTYPES_AR_RELEASE_MINOR_VERSION) )
  #error "Software Version Numbers of Can.h and Can_GeneralTypes.h are different"
#endif
#endif


/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/
/**
* @brief flag used in CNAFD to identify whether the frame is can/canfd.(According to Can_IdType from SWS_Can_Driver.pdf of AUTOSAR4.4)
*/
#define CANID_TYPE_FD_FRAME_MASK                    (uint32)(0x40000000U)
/**
* @brief flag used in extended ID mode to identify whether the ID is Extended/Standard.(According to Can_IdType from SWS_Can_Driver.pdf of AUTOSAR4.4)
*/
#define CANID_TYPE_EXTENDED_MASK                    (uint32)(0x80000000U)

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/**
* @{
* @brief          Development errors.
* @details        (CAN104) The Can module shall be able to detect the following errors and exceptions depending on its configuration (development/production).
*                 (CAN026) Development Errors shall indicate errors that are caused by erroneous usage of the Can module API. This covers API
*                   parameter checks and call sequence errors.
*                 (CAN080) Development error values are of type uint8.
*
*/
#define CAN_E_PARAM_POINTER                 ((uint8)0x01U)
#define CAN_E_PARAM_HANDLE                  ((uint8)0x02U)
#define CAN_E_PARAM_DATA_LENGTH             ((uint8)0x03U)
#define CAN_E_PARAM_CONTROLLER              ((uint8)0x04U)
#define CAN_E_UNINIT                        ((uint8)0x05U)
#define CAN_E_TRANSITION                    ((uint8)0x06U)
#define CAN_E_PARAM_BAUDRATE                ((uint8)0x07U)
#define CAN_E_ICOM_CONFIG_INVALID           ((uint8)0x08U)
#define CAN_E_INIT_FAILED                   ((uint8)0x09U)
#define CAN_E_DATALOST                      ((uint8)0x01U)
#define CAN_E_INVALID_CONTROLLER            ((uint8)0x0AU)
/**@}*/

/**
* @{
* @brief          Service ID (APIs) for Det reporting
* @details        Service ID (APIs) for Det reporting
*
*/
#define CAN_SID_INIT                          ((uint8)0x00U)
#define CAN_SID_MAIN_FUNCTION_WRITE           ((uint8)0x01U)
#define CAN_SID_SET_CONTROLLER_MODE           ((uint8)0x03U)
#define CAN_SID_DISABLE_CONTROLLER_INTERRUPTS ((uint8)0x04U)
#define CAN_SID_ENABLE_CONTROLLER_INTERRUPTS  ((uint8)0x05U)
#define CAN_SID_WRITE                         ((uint8)0x06U)
#define CAN_SID_GET_VERSION_INFO              ((uint8)0x07U)
#define CAN_SID_MAIN_FUNCTION_READ            ((uint8)0x08U)
#define CAN_SID_MAIN_FUNCTION_BUS_OFF         ((uint8)0x09U)
#define CAN_SID_MAIN_FUNCTION_WAKEUP          ((uint8)0x0AU)
#define CAN_SID_CBK_CHECK_WAKEUP              ((uint8)0x0BU)
#define CAN_SID_MAIN_FUNCTION_MODE            ((uint8)0x0CU)
#define CAN_SID_CHANGE_BAUDRATE               ((uint8)0x0DU)
#define CAN_SID_CHECK_BAUDRATE                ((uint8)0x0EU)
#define CAN_SID_SET_BAUDRATE                  ((uint8)0x0FU)
#define CAN_SID_DEINIT                        ((uint8)0x10U)
#define CAN_SID_GETCONTROLLERERRORSTATE       ((uint8)0x11U)
#define CAN_SID_GETCONTROLLERMODE             ((uint8)0x12U)
#define CAN_SID_SETCLOCKMODE                  ((uint8)0x11U)
#define CAN_SID_ABORT_MB                      ((uint8)0x19U)
#define CAN_SID_SET_ICOM_CONFIG               ((uint8)0x21U)

#define CAN_SID_GET_CONTROLLER_RX_ERROR_COUNTER     ((uint8)0x30U)
#define CAN_SID_GET_CONTROLLER_TX_ERROR_COUNTER     ((uint8)0x31U)


/* implements  Flexcan_Ip_StatusType_enum */
typedef enum
{
    FLEXCAN_STATUS_SUCCESS  = E_OK,          /**< Successfull Operation Completed */
    FLEXCAN_STATUS_ERROR = E_NOT_OK,         /**< Error Operation Completed */
    FLEXCAN_STATUS_BUSY,                     /**< Busy Operation Completed */
    FLEXCAN_STATUS_TIMEOUT,                  /**< TimeOut Operation Completed */
    FLEXCAN_STATUS_BUFF_OUT_OF_RANGE,        /**< The specified MB index is out of the configurable range */
    FLEXCAN_STATUS_NO_TRANSFER_IN_PROGRESS,  /**< There is no transmission or reception in progress */
} Flexcan_Ip_StatusType;

typedef Flexcan_Ip_StatusType Can_StatusType;
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
/**
* @brief          Can_ObjType
* @details        Used for value received by Tressos interface configuration.
*                 Describe the MB configuration.
*
*/
typedef enum
{
    CAN_RECEIVE = 0U,   /**< @brief Receive MB */
    CAN_TRANSMIT        /**< @brief Transmit MB */
} Can_ObjType;


/**
* @brief          CanIdType
* @details        Used for value received by Tressos interface configuration.
*                 Used to diferentiate Extended, Mixed or Standard Id type.
*
*/
typedef enum
{
    CAN_EXTENDED = 0U,  /**< @brief Extended ID (29 bits) */
    CAN_STANDARD,       /**< @brief Standard ID (11 bits) */
    CAN_MIXED           /**< @brief Mixed ID (29 bits) */
} CanIdType;


/** @brief Message Buffer Type: TX, RX, RX FIFO */
typedef enum
{
    CAN_RX_MB = 0,            /**< @brief Specifies the HardwareObject is used as Normal Receive Object */
    CAN_RX_LEGACY_FIFO,           /**< @brief Specifies the HardwareObject is used as Legacy FIFO Receive Object */
    CAN_RX_ENHANCE_FIFO,         /**< @brief Specifies the HardwareObject is used as Enhanced FIFO Receive Object */
    CAN_TX_MB                 /**< @brief Specifies the HardwareObject is used as Normal Transmit Object */
}Can_MbType;

/** @brief Legacy FIFO ID Acceptance Mode */
typedef enum
{
    CAN_LEGACY_FIFO_FORMAT_A = 0U,  /**< @brief One full ID (standard and extended) per ID filter table element. */
    CAN_LEGACY_FIFO_FORMAT_B = 1U,  /**< @brief Two full standard IDs or two partial 14-bit (standard and extended) IDs per ID filter table element. */
    CAN_LEGACY_FIFO_FORMAT_C = 2U,  /**< @brief Four partial 8-bit standard IDs per ID filter table element. */
    CAN_LEGACY_FIFO_FORMAT_D = 3U   /*All frames rejected. The TableID and Filter Mask values don't care for this option.*/
}Can_LegacyFIFOAcceptanceModeType;

/**
* @brief          Can_Init_StatusType
* @details        CAN Driver status used for checking and preventing double driver intialization.
*                 CAN_UNINIT = The CAN controller is not initialized. The CAN Controller is not participating on the CAN bus.
*                              All registers belonging to the CAN module are in reset state, CAN interrupts are disabled.
*                 CAN_READY = Controller has initialized: static variables, including flags;
*                             Common setting for the complete CAN HW unit; CAN controller specific settings for each CAN controller.
*
*/
typedef enum
{
    CAN_UNINIT = 0U, /**< @brief Driver not initialized */
    CAN_READY       /**< @brief Driver ready */
} Can_Init_StatusType;

/**
* @brief          Can_FdType
* @details        Used for value received by Tressos interface configuration.
*                 Describe the MB payload.
*
*/
typedef enum
{
    CAN_8_BYTES_PAYLOAD =0U ,    /**< @maximum 8 bytes payload */
    CAN_16_BYTES_PAYLOAD,      /**< @maximum 16 bytes payload */
    CAN_32_BYTES_PAYLOAD,    /**< @maximum 32 bytes payload */
    CAN_64_BYTES_PAYLOAD     /**< @maximum 64 bytes payload */
} Can_FdType;

 /**
* @brief          Can_IcomLevelype
* @details        Defines the level of Pretended Networking.This parameter is reserved for future implementations (Pretended Networking level 2).
*
*/
typedef enum
{
    AND =0U ,
    EQUAL,
    GREATER,
    SMALLER,
    XOR
} Can_IcomSignalOperationType;


 /**
* @brief          Can_IcomLevelype
* @details        Defines the level of Pretended Networking.This parameter is reserved for future implementations (Pretended Networking level 2).
*
*/
typedef enum
{
    EXACTLY =0U,
    GREATER_MINNUM,
    SMALLER_MAXNUM,
    INSIDE_RANGE
} Can_IcomIdOperationType;


#if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
/*! @brief FlexCAN Enhanced Rx FIFO filter type */
/* implements  Flexcan_Ip_EnhancedFilterType_structure */
typedef enum
{
    FLEXCAN_IP_ENHANCED_RX_FIFO_ONE_ID_FILTER = 0U,         /*!< Filter element with filter + mask scheme*/
    FLEXCAN_IP_ENHANCED_RX_FIFO_RANGE_ID_FILTER,       /*!< Filter element with range scheme*/
    FLEXCAN_IP_ENHANCED_RX_FIFO_TWO_ID_FILTER          /*!< Filter element with 2-filter scheme*/
} Flexcan_Ip_EnhancedFilterType;

/*! @brief FlexCAN Enhanced Rx FIFO ID filter table structure */
/* implements  Flexcan_Ip_EnhancedIdTableType_structure */
typedef struct
{
    Flexcan_Ip_EnhancedFilterType filterType;       /*!< Enhanced Rx FIFO filter type*/
    boolean isExtendedFrame;                           /*!< Extended frame*/
    boolean rtr2;                                      /*!< Enhanced Rx FIFO RTR2 */
    boolean rtr1;                                      /*!< Enhanced Rx FIFO RTR1 */
    uint32 id2;                                     /*!< Enhanced Rx FIFO ID2 filter element*/
    uint32 id1;                                     /*!< Enhanced Rx FIFO ID1 filter element*/
} Flexcan_Ip_EnhancedIdTableType;
#endif /* FLEXCAN_IP_FEATURE_HAS_ENHANCED_RX_FIFO */
/* PRQA S 3116 ++ */
#pragma pack(push, 4)
typedef struct
{
    uint32 cs;                        /**< Code and Status*/
    uint32 msgId;                     /**< Message Buffer ID*/
    uint8 data[64];                   /**< Data bytes of the FlexCAN message*/
    uint8 dataLen;                    /**< Length of data in bytes */
    uint8 id_hit;                     /**< Identifier Acceptance Filter Hit Indicator*/
    uint32 time_stamp;                /**< Free-Running Counter Time Stamp*/
} Flexcan_Ip_MsgBuffType;
#pragma pack(pop)
/* PRQA S 3116 -- */
typedef Flexcan_Ip_MsgBuffType Can_MsgBuffType;
/*! @brief The state of a given MB (idle/Rx busy/Tx busy). */
/* implements  Flexcan_Ip_MbStateType_enum */
typedef enum
{
    FLEXCAN_MB_IDLE,      /**< The MB is not used by any transfer. */
    FLEXCAN_MB_RX_BUSY,   /**< The MB is used for a reception. */
    FLEXCAN_MB_TX_BUSY,   /**< The MB is used for a transmission. */
    #if (FLEXCAN_DMA_ENABLE == STD_ON)
    FLEXCAN_MB_DMA_ERROR /**< The MB is used as DMA source and fail to transfer */
    #endif
} Flexcan_Ip_MbStateType;

/*! @brief Information needed for internal handling of a given MB. */
/* implements  Flexcan_Ip_MBhandleType_structure */
typedef struct
{
    Flexcan_Ip_MsgBuffType * pMBmessage;    /**< The FlexCAN MB structure */
    volatile Flexcan_Ip_MbStateType state;  /**< The state of the current MB (idle/Rx busy/Tx busy) */
    boolean isPolling;          /**< @brief Indicates if the MB is used for polling */
} Flexcan_Ip_MBhandleType;

typedef struct
{
    boolean RxEnhanceFifoUsed;              /**< @brief Indicates if the EnhanceFifo is used for Enhanced FIFO */
    Flexcan_Ip_MBhandleType  MBhandle; /**< @brief Pointer to the MB handle */
    #if (FLEXCAN_DMA_ENABLE == STD_ON)
    boolean EnhanceFifoDmaEnable;           /**< @brief Indicates if the DMA is used for reception */
    volatile boolean isDmaBusy;             /**< The state of the current DMA (idle/busy) */
    uint32 u32DmaRxReqId;       /**< @brief DMA request ID used for reception */
    uint32 s32DmaRxCh;          /**< @brief DMA channel used for reception */
    #endif
}FlexCan_RX_EnhanceFifo_HandleType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
#if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
typedef struct
{
    const uint32 CanIcomSignalMaskLow;
    const uint32 CanIcomSignalMaskHigh;
    const Can_IcomSignalOperationType CanIcomSignalOperation;
    const uint32 CanIcomSignalValueLow;
    const uint32 CanIcomSignalValueHigh;
    const uint8 DLCLowValue;
    const uint8 DLCHighValue;
    const uint32 CanIcomSignalRef;
} Can_IcomRxMessageSignalType;

typedef struct
{

    const uint32 CanIcomCounterValue;
    const uint32 CanIcomMessageId;
    const uint32 CanIcomMessageIdMask;
    const uint32 CanIcomMissingMessageTimerValue;
    const Can_IcomIdOperationType CanIcomIdOperation;
    const uint8 u8NumCanIcomRxMessageSignal;
    const boolean CanFiltPayload;
    const Can_IcomRxMessageSignalType* pCanIcomRxMessageSignalConfigs;
} Can_IcomRxMessageConfigsType;

typedef struct
{
    const uint8 u8CanIcomConfigId;
    const uint8 u8NumberCanIcomRxMessage;
    const Can_IcomRxMessageConfigsType* pCanIcomRxMessageConfigs;
} Can_IcomConfigsType;

#endif


/**
* @brief          Configuration of FlexCAN controller.
* @details        This structure is initialized by Tresos considering user settings.
*                 Used by Can_ChangeBaudrate() API to set the default baudrate after initialization.
*                 and to change the baudrate when the FlexCAN is in stopped mode.
*
*/
/** @brief Can Bit Rate */
typedef struct
{
    const uint16 u16ControllerBaudRate; /**< @brief Configured BaudRate in kbps. */
    /** @brief Propagation Segment */
    const uint32 Can_PropSeg;
    /** @brief Phase Segment 1 */
    const uint32 Can_PhaseSeg1;
    /** @brief Phase Segment 2 */
    const uint32 Can_PhaseSeg2;
    /** @brief Prescaler Devider */
    const uint16 Can_Prescaler;
    /** @brief Synchronization Jump Width*/
    const uint32 Can_ResyncJumpWidth;
}Can_TimeSegmentType;


/** @brief Can Baudrate */
typedef struct
{
    /** @brief enhance CBT support */
    const boolean Can_bEnhanceCBTEnable;
    /** @brief Tx Bit Rate Switch */
    const boolean Can_bBitRateSwitch;
    /** @brief Can FD support */
    const boolean Can_bFdEnable;
    /** @brief Nominal Bit Rate */
    const Can_TimeSegmentType Can_NominalBitRate;
    /** @brief Specifies the Transmission Arbitration start delay */
    const uint8 u8TxArbitrationStartDelay;
    #if (CAN_FD_MODE_ENABLE == STD_ON)
    /** @brief Data Bit Rate (using when support FD and Bit Rate Swith is set) */
    const Can_TimeSegmentType Can_DataBitRate;
    /** @brief Transmiter Delay Compensation Enable */
    const boolean Can_bTrcvDelayEnable;
    /** @brief Specifies the Transmiter Delay Compensation Offset */
    const uint8 Can_u8TrcvDelayCompOffset;
    uint32 u32CanFdCTRL2Register;
    #endif
    #if (CAN_SET_BAUDRATE_API == STD_ON)
    const uint16 u16ControllerBaudRateConfigID;
    #endif
}Can_BaudrateConfigType;

/**
* @brief          Configuration of FlexCAN controller.
* @details        This structure is initialized by Tresos considering user settings.
*                 Used by Can_ChangeBaudrate() API to set the default baudrate after initialization.
*                 and to change the baudrate when the FlexCAN is in stopped mode.
*
*/
typedef struct
{
    const uint32 u32ControlRegister; /**< @brief Content of the Control Register (CTRL) fields: PRESDIV, RJW, PSEG1, PSEG2, CLKSRC, LPB, SMP, BOFF_REC, LOM, PROPSEG. */
} CanStatic_ControllerCtrlConfigType;

/*
* @{
* @brief          Can_IdPtrType
* @details        Type for storing pointer to the Identifier Lenght Type.
*                 - used by "Can_ConfigType" structure (pointer to the FilterMasks).
*
*/
typedef const Can_IdType * const Can_IdPtrType;
/**@}*/

/**
* @brief          Type for pointer to function.
* @details        Type for pointer to function. Used for user handlers from plugin.
*
*/
typedef void (*Can_PCallBackType)(void);

/*CAN ISR Error Callback Type, u32ErrStatus indicate CAN_ESR1 status*/
typedef void (*Can_PErrCallBackType)(uint8 instance, uint32 u32ErrStatus);

/**
* @brief          RX MB and Rx Fifo Table IDs and Filter Masks
* @details        RX MB and Rx Fifo Table IDs and Filter Masks
*
*/
typedef struct
{
    const uint32 u32TableId; /**< @brief Table with the IDs specific for Rx Fifo or MB indivial filter code  */

    const uint32 u32TableFilterMask; /**< @brief Table with the Filter masks */

} Can_HwFilterType;



/**
* @brief          Can_MBConfigObjectType
* @details        Type for storing information about Message Buffers (CAN hardware objs).
*                 Used by Can_MBConfigContainerType.
*
*/
typedef struct
{
    Can_HwHandleType uIdMaskIndex; /**< @brief Index  Current MB coresponding global mask filter mask. */

    const uint8 u8ControllerId; /**< @brief Controller ID (index into controller address array containing Can_ControllerPtrType). */

    CanIdType uIdType; /**< @brief ID type: CAN_EXTENDED, CAN_STANDARD, CAN_MIXED. */

    Can_ObjType eMBType; /**< @brief Receive/Transmit */

    uint32 u32HWObjID; /**< @brief HW Obiect ID */

#if (CAN_FD_MODE_ENABLE == STD_ON)
    uint8 u8FdPaddingValue; /**< @brief Padding value for MB > 8 bytes */
#endif

    Can_IdType uMessageId; /**< @brief (extended identifier) (uint16/uint32). configurable by CanHardwareObject/CanIdValue. */
    const uint8 Can_u8HwFilterCount;    /** @brief The number of Can Hw Filter Config */
    const Can_HwFilterType * Can_pHwFilterConfig;/** @brief Pointer to Hw Filter Config */
    Can_MbType  Can_BufferType;  /** @brief Specifies the Message Buffer is TX, RX MB or RX FIFO OR RX ENHANCE FIFO */
    const uint8  u8HWMBIndex;              /**< @brief The index of MB in message buffer memory */
    const uint8  u8MBPayloadLength;        /**< @brief MB data size */
    const uint8 u32CanMainFuncRWPeriodRef; /**< @brief read write period reference */
    const uint16 u16MBOffsetAddr;          /**< @brief offset address of MB */
#if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
    const boolean CanTriggerTransmitEnable; /**< @brief The parameter is used to detect the MB which run with trigger transmit feature*/
#endif
    const boolean CanHwObjectUsesPolling; /**< @brief The parameter is used to detect the MB which is use Polling or Interrupt */
} Can_MBConfigObjectType;


/**
* @brief          Type for storing Message Buffer configurations.
* @details        The MessageBufferConfigs array is sorted according to:
*                 - HRHs first, HTHs next (AutoSAR requirement)
*                 - Controller ID (HRHs and HTHs belonging to all controllers must be grouped together)
*                 - Message ID (to ensure top priority IDs are first which means they will be serviced first)
*
*/
typedef struct
{
    const Can_MBConfigObjectType* pMessageBufferConfigsPtr; /**< @brief Pointer to the MB array . */

    const Can_HwHandleType uMessageBufferConfigCount; /**< @brief Number of elements in the array -( having 6 controllers with 64MBs each uint8 is not enough to store this value -> the type is extended to uint16). */

} Can_MBConfigContainerType;


/**
* @brief          Structure for describing individual FlexCAN controllers on the chip.
* @details        HRH = Hardware Receive Handle (HRH) is defined and provided by the CAN driver.
*                       Each HRH represents exactly one hardware object.
*                       The HRH can be used to optimize software filtering.
*                 HTH = The Hardware Transmit Handle (HTH) is defined and provided by the CAN driver.
*                       Each HTH represents one or several hardware objects, that are
*                       configured as hardware transmit pool.
*
*/
typedef struct
{
    const uint8 u8MaxMBCount; /**< @brief Max Message Buffer number. */
    const uint8 u8MaxBaudRateCount; /**< @brief Max BaudRate number. */
    const uint8 u8DefaultBaudRateIndex; /**< @brief Default baudrate index. */
    const Can_BaudrateConfigType* const pBaudrateConfigsPtr;
#if (CAN_LEGACY_FIFO_ENABLE == STD_ON)
    const uint32 u32RxFifoGlobalMask; /**< @brief Rx Fifo Global mask value */

    const uint8 u8RxFiFoUsedMb; /**< @brief Number of MBs used by Rx Fifo */

    const Can_LegacyFIFOAcceptanceModeType Can_eLegacyAcceptanceMode; /** @brief ID Acceptance Mode */

    const  Can_PCallBackType Can_RxFifoOverflowNotification; /**< @brief Pointer to RX FIFO Overflow notification function. */

    const  Can_PCallBackType Can_RxFifoWarningNotification; /**< @brief Pointer to RX FIFO Warning notification function. */

    const uint16 Can_u16RxFiFoHrhFirst; /**< @brief the HRH used for RX FIFO. */

#endif
#if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
    const Can_PCallBackType Can_pEnhanceFiFoOvfNotif; /* Enhanced FIFO Overflow Notification */
#endif

#if (CAN_FD_MODE_ENABLE == STD_ON)
    const uint32 u32MBBlockSize; /**< @brief This parameter is used to configure for three MBDSR fields in CAN_FDCTRL register */
#endif
    const uint32 u32Options; /**< @brief Interrupt line */

} Can_ControlerDescriptorType;


    /**
* @brief          Structure for describing individual FlexCAN controllers on the chip.
* @details        HRH = Hardware Receive Handle (HRH) is defined and provided by the CAN driver.
*                       Each HRH represents exactly one hardware object.
*                       The HRH can be used to optimize software filtering.
*                 HTH = The Hardware Transmit Handle (HTH) is defined and provided by the CAN driver.
*                       Each HTH represents one or several hardware objects, that are
*                       configured as hardware transmit pool.
*
*/
typedef struct
{
    #ifdef CAN_ENABLE_WAKEUP_SUPPORT
    #if (CAN_ENABLE_WAKEUP_SUPPORT == STD_ON)
        const uint32 u32ECUMWakeupSourceId; /* ID source Wakeup of EcuM*/
    #endif
    #endif
    const uint8 u8ControllerOffset; /**< @brief Hardware Offset for Can controller: FLEXCAN_A = Offset[0], FLEXCAN_B = Offset[1], ... */
    const  CanStatic_ControllerCtrlConfigType* const pStaticControllerCtrlConfigsPtr; /**< @brief Pointer to the Configuration of CTRL value register. */

    boolean is_rx_fifo_needed;                         /**< 1 if needed; 0 if not. This controls whether the Rx FIFO feature is enabled or not.
                                                        @internal gui name="Use rx fifo" id="is_rx_fifo_needed" */
    #if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
    uint32 num_enhanced_std_id_filters;             /**< The number of standard ID filter elements
                                                            @internal gui name="Number of standard ID filter elements" id="num_enhanced_std_id_filters" */
    uint32 num_enhanced_ext_id_filters;             /**< The number of extended ID filter elements
                                                            @internal gui name="Number of extended ID filter elements" id="num_enhanced_ext_id_filters" */
    uint32 num_enhanced_watermark;                  /**< The number of enhanced Rx FIFO watermark
                                                            @internal gui name="Number of enhanced Rx FIFO watermark" id="num_enhanced_watermark" */
    boolean is_enhanced_rx_fifo_needed;                /**< 1 if needed; 0 if not. This controls whether the Enhanced Rx FIFO feature is enabled or not.
                                                            @internal gui name="Use enhanced rx fifo" id="is_enhanced rx_fifo_needed" */
    #if (FLEXCAN_DMA_ENABLE == STD_ON)
    boolean CanEnhanceFifoUsesDMA;
    const  Can_PCallBackType Can_FifoDmaError;
    #endif
    #endif /* CAN_ENHANCE_FIFO_ENABLE */
    #if (CAN_ERROR_NOTIFICATION_ENABLE == STD_ON)
        const Can_PErrCallBackType  Can_ErrorNotification; /*< @brief Pointer to Error interrupt notification function (ESR[ERR_INT]). */
    #endif

    #if ((CAN_ERROR_NOTIFICATION_ENABLE == STD_ON)&&(CAN_FD_MODE_ENABLE == STD_ON))
        const Can_PErrCallBackType  Can_ErrorFDNotification; /*< @brief Pointer to Error interrupt notification function (ESR[ERRFAST_INT]). */
    #endif
        const uint8 u8NumberOfMB; /*< @brief Number of message Buffers available for FlexCan unit. */
    #if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
        const boolean bPnWakeUpSupported;
    #endif
    const uint32 u32Options; /*< @brief BusOff Sw Recovery, RXFifo En, IDAM Type,  Event Trigger Mode TxProcessing/RxProcessing/BusoffProcessing. */
} CanStatic_ControlerDescriptorType;

/**
* @brief          Top Level structure containing all Driver configuration.
* @details        A pointer to this structure is transmitted to Can_Init() to initalize the driver at startup.
*                 The application selects one of the configurations by using a pointer to one of the elements
*                 of this array as a parameter of the Can_Init function.
*
*/
typedef struct
{
    uint8 u8ControllersConfigured; /**< @brief Number of Can Controllers configured in Tresos plugin. */

    const CanStatic_ControlerDescriptorType* StaticControlerDescriptors; /**< @brief Pointer to the first FlexCAN Controller description. */
    /*Maximum Object IDs configured */
    uint32 u32CanMaxObjectId;

#if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
    const uint8 u8NumCanIcomConfigs;

    const Can_IcomConfigsType* pCanIcomConfigs;

#endif
} CanStatic_ConfigType;


/**
* @brief          Top Level structure containing all Driver configuration.
* @details        A pointer to this structure is transmitted to Can_Init() to initalize the driver at startup.
*                 The application selects one of the configurations by using a pointer to one of the elements
*                 of this array as a parameter of the Can_Init function.
*
*/
typedef struct
{
#if (CAN_BCC_SUPPORT_ENABLE == STD_ON)
    Can_IdPtrType pFilterMasks; /**< @brief Pointer to the first FilterMask value - any controller can have many filter masks for Can messages. */
#endif
    const Can_MBConfigContainerType  MBConfigContainer; /**< @brief Pointer to the first MB configuration of this Controller. */
    const Can_ControlerDescriptorType* ControlerDescriptors; /**< @brief Pointer to the first FlexCAN Controller description. */
    /* The index of the first HTH configured */
    const Can_HwHandleType uCanFirstHTHIndex;
} Can_ConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#define CAN_START_SEC_VAR_INIT_UNSPECIFIED
/*
* @violates @ref Can_h_REF_4 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
*/
#include "Can_MemMap.h"

/*
    Holds current status/run-time of CAN driver: CAN_UNINIT or CAN_READY (declared as global variable in "Can.c" file).
    (CAN103) After power-up/reset, the Can module shall be in the state CAN_UNINIT.
    Covers CAN103
*/
extern Can_Init_StatusType Can_eDriverStatus;

#define CAN_STOP_SEC_VAR_INIT_UNSPECIFIED
/*
* @violates @ref Can_h_REF_4 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
*/
#include "Can_MemMap.h"


#define CAN_START_SEC_VAR_INIT_UNSPECIFIED
/*
* @violates @ref Can_h_REF_4 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
*/
#include "Can_MemMap.h"

/* Pointer to the current Driver Configuration (passed to the driver during initialization). Initialized by Can_Init(). */

extern const Can_ConfigType* Can_pCurrentConfig ;
extern const Can_ControlerDescriptorType* Can_pControlerDescriptors ;
extern const CanStatic_ControlerDescriptorType* CanStatic_pControlerDescriptors;
extern const CanStatic_ConfigType* CanStatic_pCurrentConfig ;
#define CAN_STOP_SEC_VAR_INIT_UNSPECIFIED
/*
* @violates @ref Can_h_REF_4 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
*/
#include "Can_MemMap.h"

#define CAN_START_SEC_CONFIG_DATA_UNSPECIFIED
/*
* @violates @ref Can_h_REF_4 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
*/
#include "Can_MemMap.h"

#if (CAN_PRECOMPILE_SUPPORT == STD_OFF)
    /* Export Driver configuration */
    /* @violates @ref Can_h_REF_2 Violates MISRA 2004 Required Rule 8.7, Required*/
    CAN_CONF_PB
#endif /* (<MODULE>_PRECOMPILE_SUPPORT == STD_OFF) */

/* @violates @ref Can_h_REF_2 Violates MISRA 2004 Required Rule 8.7, Required*/
extern const CanStatic_ConfigType CanStatic_ConfigSet;

#define CAN_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/*
* @violates @ref Can_h_REF_4 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
*/
#include "Can_MemMap.h"

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#define CAN_START_SEC_CODE
/*
* @violates @ref Can_h_REF_4 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
*/
#include "Can_MemMap.h"

extern void Can_Init( const Can_ConfigType* Config);

extern void Can_DeInit(void);

extern Std_ReturnType Can_GetControllerMode( uint8 Controller, Can_ControllerStateType* ControllerModePtr);

extern Std_ReturnType Can_GetControllerErrorState( uint8 ControllerId, Can_ErrorStateType* ErrorStatePtr);

#if (CAN_VERSION_INFO_API == STD_ON)
extern void Can_GetVersionInfo( Std_VersionInfoType* versioninfo);
#endif /* (CAN_VERSION_INFO_API == STD_ON) */

#if (CAN_SET_BAUDRATE_API == STD_ON)
extern Std_ReturnType Can_SetBaudrate( uint8 Controller, uint16 BaudRateConfigID);
#endif /* (CAN_SET_BAUDRATE_API == STD_ON) */

extern Std_ReturnType Can_SetControllerMode( uint8 Controller,Can_ControllerStateType Transition);

extern Std_ReturnType Can_CheckWakeup(uint8 controller);

extern void Can_DisableControllerInterrupts( uint8 Controller);

extern void Can_EnableControllerInterrupts( uint8 Controller);

extern Std_ReturnType Can_Write(Can_HwHandleType Hth,const Can_PduType* PduInfo);

#if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
extern Std_ReturnType Can_SetIcomConfiguration( uint8 u8Controller,
                                                IcomConfigIdType ConfigurationId);
extern Std_ReturnType Can_Set_Enter_DozeMode(uint8 u8controller);
#endif


#if (CAN_TXPOLL_SUPPORTED == STD_ON)

extern void Can_MainFunction_Write( void );

#ifdef CAN_MAINFUNCTION_MULTIPLE_WRITE
#if (CAN_MAINFUNCTION_MULTIPLE_WRITE==STD_ON)

#ifdef CAN_MAINFUNCTION_PERIOD_WRITE_0
extern void Can_MainFunction_Write_0( void );
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_WRITE_1
extern void Can_MainFunction_Write_1( void );
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_WRITE_2
extern void Can_MainFunction_Write_2( void );
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_WRITE_3
extern void Can_MainFunction_Write_3( void );
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_WRITE_4
extern void Can_MainFunction_Write_4( void );
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_WRITE_5
extern void Can_MainFunction_Write_5( void );
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_WRITE_6
extern void Can_MainFunction_Write_6( void );
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_WRITE_7
extern void Can_MainFunction_Write_7( void );
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_WRITE_8
extern void Can_MainFunction_Write_8( void );
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_WRITE_9
extern void Can_MainFunction_Write_9( void );
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_WRITE_10
extern void Can_MainFunction_Write_10( void );
#endif


#endif /* (CAN_MAINFUNCTION_MULTIPLE_WRITE==STD_ON) */
#endif /* (ifdef CAN_MAINFUNCTION_MULTIPLE_WRITE) */

#else /* (CAN_TXPOLL_SUPPORTED == STD_OFF) */

/* @violates @ref Can_h_REF_1 Violates MISRA 2004 Advisory Rule 19.7, Function-like macro defined.*/
#define Can_MainFunction_Write()

#endif /* (CAN_TXPOLL_SUPPORTED == STD_OFF) */

#if (CAN_RXPOLL_SUPPORTED == STD_ON)

extern void Can_MainFunction_Read( void);

#ifdef CAN_MAINFUNCTION_MULTIPLE_READ
#if (CAN_MAINFUNCTION_MULTIPLE_READ == STD_ON)

#ifdef CAN_MAINFUNCTION_PERIOD_READ_0
extern void Can_MainFunction_Read_0( void);
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_READ_1
extern void Can_MainFunction_Read_1( void);
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_READ_2
extern void Can_MainFunction_Read_2( void);
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_READ_3
extern void Can_MainFunction_Read_3( void);
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_READ_4
extern void Can_MainFunction_Read_4( void);
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_READ_5
extern void Can_MainFunction_Read_5( void);
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_READ_6
extern void Can_MainFunction_Read_6( void);
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_READ_7
extern void Can_MainFunction_Read_7( void);
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_READ_8
extern void Can_MainFunction_Read_8( void);
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_READ_9
extern void Can_MainFunction_Read_9( void);
#endif

#ifdef CAN_MAINFUNCTION_PERIOD_READ_10
extern void Can_MainFunction_Read_10( void);
#endif

#endif /* (CAN_MAINFUNCTION_MULTIPLE_READ == STD_ON) */
#endif /* ifdef CAN_MAINFUNCTION_MULTIPLE_READ */

#else /* (CAN_RXPOLL_SUPPORTED == STD_OFF) */
/* @violates @ref Can_h_REF_1 Violates MISRA 2004 Advisory Rule 19.7, Function-like macro defined.*/
#define Can_MainFunction_Read()

#endif /* (CAN_RXPOLL_SUPPORTED == STD_OFF) */


#if (CAN_BUSOFFPOLL_SUPPORTED == STD_ON)

extern void Can_MainFunction_BusOff(void);

#else /* (CAN_BUSOFFPOLL_SUPPORTED == STD_OFF) */

/* @violates @ref Can_h_REF_1 Violates MISRA 2004 Advisory Rule 19.7, Function-like macro defined.*/
#define Can_MainFunction_BusOff()

#endif /* (CAN_BUSOFFPOLL_SUPPORTED == STD_OFF) */

extern void Can_MainFunction_Mode( void);

#if (CAN_API_ENABLE_ABORT_MB == STD_ON)
extern void Can_AbortMb(Can_HwHandleType Hth);
#endif /* (CAN_API_ENABLE_ABORT_MB == STD_ON) */

Std_ReturnType Can_GetControllerRxErrorCounter(uint8 ControllerId,uint8* RxErrorCounterPtr);
Std_ReturnType Can_GetControllerTxErrorCounter(uint8 ControllerId,uint8* TxErrorCounterPtr);

#define CAN_STOP_SEC_CODE
/*
* @violates @ref Can_h_REF_4 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
*/
#include "Can_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /*CAN_H*/

/** @} */
