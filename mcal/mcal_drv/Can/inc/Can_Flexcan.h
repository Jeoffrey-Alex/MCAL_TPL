/**
*   @file    Can_FlexCan.h
*   @implements Can_FlexCan.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Can - LLD module interface.
*   @details Low Level Driver header file for IPV = FlexCan.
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


#ifndef CAN_FLEXCAN_H
#define CAN_FLEXCAN_H


#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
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
* @section Can_Flexcan_h_REF_1
* Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used
* This violation is due to the structure of the types used.
*
* @section Can_Flexcan_h_REF_2
* Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
* There are different kinds of execution code sections.
*
* @section Can_Flexcan_h_REF_4
* Violates MISRA 2004 Required Rule 8.7, Global variables containing the generated configuration
* shall be defined in a separate source file and can't be defined inside a function although it is accessed
* by a single function
*
* @section Can_Flexcan_h_REF_5
* Violates MISRA 2004 Required Rule 19.4 , The C macro expand to an Interrupt Service Routine.
* This C macros is needed in order to have a better mentenability of the code and to offer
* flexiblity for ISR definition for different hardware platforms.
*
* @section Can_Flexcan_h_REF_6
* Violates MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
* This violation is because many controllers have defined Interrupt handlers with only 1 macro.
*
* @section Can_Flexcan_h_REF_7
* Violates MISRA 2004 Required Rule 19.12, Multiple use of '#/##' operators in macro definition.
* This violation is due to the use of multiple #/## in a macro because some interrupts can process both Tx/Rx
* in the same interrupt routine and have use twice this parameter. the parameter obtained with #/## is the same for
* all functions called in the interrupt routine.
*
* @section Can_Flexcan_h_REF_8
* Violates MISRA 2004 Advisory Rule 19.13,'#/##' operator used.
* This violation is due to the use of ## used to concatenate the Controller Index (A, B, ..) in ISR function name.
*
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*  (CAN222) Imported types: Dem_Types.h, CanIf_Types.h, Std_Types.h, ComStack_Types.h */
/*
* @file           Can_FlexCan.h
*/
#include "StdRegMacros.h"
#include "Reg_eSys_FlexCan.h"
#include "Can_GeneralTypes.h"
#include "ComStack_Types.h"
#include "CanIf_Cbk.h"
#include "Mcal.h"
#include "Can.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Can_FlexCan.h
*/
#define CAN_FLEXCAN_VENDOR_ID_H                    212
#define CAN_FLEXCAN_MODULE_ID_H                    80
#define CAN_FLEXCAN_AR_RELEASE_MAJOR_VERSION_H     4
#define CAN_FLEXCAN_AR_RELEASE_MINOR_VERSION_H     4
#define CAN_FLEXCAN_AR_RELEASE_REVISION_VERSION_H  0
#define CAN_FLEXCAN_SW_MAJOR_VERSION_H             1
#define CAN_FLEXCAN_SW_MINOR_VERSION_H             1
#define CAN_FLEXCAN_SW_PATCH_VERSION_H             15

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Reg_eSys_FlexCan.h file are of the same vendor */
#if (CAN_FLEXCAN_VENDOR_ID_H != CAN_VENDOR_ID_REGFLEX)
#error "Can_Flexcan.h and Reg_eSys_FlexCan.h have different vendor ids"
#endif
/* Check if current file and Reg_eSys_FlexCan.h file are of the same module */
#if (CAN_FLEXCAN_MODULE_ID_H != CAN_MODULE_ID_REGFLEX)
#error "Can_Flexcan.h and Reg_eSys_FlexCan.h have different module ids"
#endif
/* Check if current file and Reg_eSys_FlexCan.h file are of the same Autosar version */
#if ((CAN_FLEXCAN_AR_RELEASE_MAJOR_VERSION_H != CAN_AR_RELEASE_MAJOR_VERSION_REGFLEX) || \
     (CAN_FLEXCAN_AR_RELEASE_MINOR_VERSION_H != CAN_AR_RELEASE_MINOR_VERSION_REGFLEX) || \
     (CAN_FLEXCAN_AR_RELEASE_REVISION_VERSION_H != CAN_AR_RELEASE_REVISION_VERSION_REGFLEX))
  #error "AutoSar Version Numbers of Can_Flexcan.h and Reg_eSys_FlexCan.h are different"
#endif
/* Check if current file and Reg_eSys_FlexCan.h file are of the same Software version */
#if ((CAN_FLEXCAN_SW_MAJOR_VERSION_H != CAN_SW_MAJOR_VERSION_REGFLEX) || \
     (CAN_FLEXCAN_SW_MINOR_VERSION_H != CAN_SW_MINOR_VERSION_REGFLEX) || \
     (CAN_FLEXCAN_SW_PATCH_VERSION_H != CAN_SW_PATCH_VERSION_REGFLEX))
       #error "Software Version Numbers of Can_Flexcan.h and Reg_eSys_FlexCan.h are different"
#endif

/* Check if current file and Can.h file are of the same vendor */
#if (CAN_FLEXCAN_VENDOR_ID_H != CAN_VENDOR_ID)
#error "Can_Flexcan.h and Can.h have different vendor ids"
#endif
/* Check if current file and Can.h file are of the same module */
#if (CAN_FLEXCAN_MODULE_ID_H != CAN_MODULE_ID)
#error "Can_Flexcan.h and Can.h have different module ids"
#endif
/* Check if current file and Can.h file are of the same Autosar version */
#if ((CAN_FLEXCAN_AR_RELEASE_MAJOR_VERSION_H != CAN_AR_RELEASE_MAJOR_VERSION) || \
     (CAN_FLEXCAN_AR_RELEASE_MINOR_VERSION_H != CAN_AR_RELEASE_MINOR_VERSION) || \
     (CAN_FLEXCAN_AR_RELEASE_REVISION_VERSION_H != CAN_AR_RELEASE_REVISION_VERSION))
  #error "AutoSar Version Numbers of Can_Flexcan.h Can.h are different"
#endif
/* Check if current file and Can.h file are of the same Software version */
#if ((CAN_FLEXCAN_SW_MAJOR_VERSION_H != CAN_SW_MAJOR_VERSION) || \
     (CAN_FLEXCAN_SW_MINOR_VERSION_H != CAN_SW_MINOR_VERSION) || \
     (CAN_FLEXCAN_SW_PATCH_VERSION_H != CAN_SW_PATCH_VERSION))
       #error "Software Version Numbers of Can_Flexcan.h and Can.h are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/
#if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
extern FlexCan_RX_EnhanceFifo_HandleType enhanceFifoData[CAN_MAXCTRL_CONFIGURED];
#endif
/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* The size of register space of FlexCan is 4KB */
#define CAN_FLEXCAN_PROT_MEM_U32 ((uint32)0x04U)
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/**
* @brief          Can_HandleType
* @details        Used for value received by Tressos interface configuration.
*                 Controller does not provide any bit field to differentiate BASIC-CAN & FULL-CAN.
*
*/
typedef enum
{
    CAN_BASIC = 0U,    /*< @brief Basic-CAN device functions */
    CAN_FULL           /*< @brief Full-CAN device functions */
} Can_HandleType;


/**
* @brief          CAN Interrupts state.
* @details        CAN Interrupts state.
*
*/
typedef enum
{
    CAN_INTERRUPT_DISABLED = 0U,  /*< @brief Interrupts disabled */
    CAN_INTERRUPT_ENABLED         /*< @brief Interrupts enabled */

} Can_InterruptStateType;

/**
* @brief          CAN Pretended Networking state.
* @details        CAN Pretended Networking state.
*
*/
 typedef enum
{
    CAN_ICOM_DEACTIVATED = 0U,     /*< @brief Pretended  Networking  is deactivated   */
    CAN_ICOM_ACTIVATED             /*< @brief Pretended  Networking  is  activated */
} Can_IcomStateType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
* @brief          Records the status of a CAN Controller during runtime.
* @details        Records the status of a CAN Controller during runtime.
*
* @note           This structure is not configured by Tresos.
*/
typedef struct
{
#if (CAN_MAXMB_SUPPORTED == FLEXCAN_MB_128_U8)
    boolean bTxGuard[128]; /*< @brief Guard bits for EXCLUSIVE ACCESS to Tx MBs */

    uint32 u32MBInterruptMask[4]; /*< @brief Pre-calculated MB INT masks (used in Can_EnableControllerInterrupts) */

    PduIdType u32TxPduId[128]; /*< @brief Storage space for PDU_ID (supplied in call to Can_Write and needed after Tx in CanIf_TxConfirmation) */

    uint32 u32MBInterruptTxMask[4]; /*< @brief Pre-calculated TX MB INT masks  used to optimize ISR */

    uint32 u32MBInterruptRxMask[4]; /*< @brief Pre-calculated RX MB INT masks  used to optimize ISR */
#elif (CAN_MAXMB_SUPPORTED == FLEXCAN_MB_96_U8)
    boolean bTxGuard[96]; /*< @brief Guard bits for EXCLUSIVE ACCESS to Tx MBs */

    uint32 u32MBInterruptMask[3]; /*< @brief Pre-calculated MB INT masks (used in Can_EnableControllerInterrupts) */

    PduIdType u32TxPduId[96]; /*< @brief Storage space for PDU_ID (supplied in call to Can_Write and needed after Tx in CanIf_TxConfirmation) */

    uint32 u32MBInterruptTxMask[3]; /*< @brief Pre-calculated TX MB INT masks  used to optimize ISR */

    uint32 u32MBInterruptRxMask[3]; /*< @brief Pre-calculated RX MB INT masks  used to optimize ISR */
#elif (CAN_MAXMB_SUPPORTED == FLEXCAN_MB_64_U8)
    boolean bTxGuard[64]; /*< @brief Guard bits for EXCLUSIVE ACCESS to Tx MBs */

    uint32 u32MBInterruptMask[2]; /*< @brief Pre-calculated MB INT masks (used in Can_EnableControllerInterrupts) */

    PduIdType u32TxPduId[64]; /*< @brief Storage space for PDU_ID (supplied in call to Can_Write and needed after Tx in CanIf_TxConfirmation) */

    uint32 u32MBInterruptTxMask[2]; /*< @brief Pre-calculated TX MB INT masks  used to optimize ISR */

    uint32 u32MBInterruptRxMask[2]; /*< @brief Pre-calculated RX MB INT masks  used to optimize ISR */
#else /* (CAN_MAXMB_SUPPORTED == FLEXCAN_MB_32_U8) */
    boolean bTxGuard[32]; /*< @brief Guard bits for EXCLUSIVE ACCESS to Tx MBs */

    uint32 u32MBInterruptMask[1]; /*< @brief Pre-calculated MB INT masks (used in Can_EnableControllerInterrupts) */

    PduIdType u32TxPduId[32]; /*< @brief Storage space for PDU_ID (supplied in call to Can_Write and needed after Tx in CanIf_TxConfirmation) */

    uint32 u32MBInterruptTxMask[1]; /*< @brief Pre-calculated TX MB INT masks  used to optimize ISR */

    uint32 u32MBInterruptRxMask[1]; /*< @brief Pre-calculated RX MB INT masks  used to optimize ISR */
#endif /* (CAN_MAXMB_SUPPORTED == FLEXCAN_MB_32_U8) */

    volatile sint8 s8IntDisableLevel; /*< @brief Storage space for Can_DisableControllerInterrupts nesting level */

    volatile Can_HwHandleType u32CancelMBIndex; /*< @brief Index of MB buffer being cancelled. */

    volatile uint8 u8FirstTxMBIndex; /*< @brief Index of the first MB used for Tx for a specific controller. This value is relative to 0 (which is first MB). */
    Can_InterruptStateType eInterruptMode; /*< @brief Global interrupt autorization state */

    Can_ControllerStateType ControllerState; /*< @brief FlexCAN controller power state */

    uint16 u16MBMapping[CAN_MAXMB_SUPPORTED]; /*< @brief Map for every MB the HOH assigned according to configuration. */

    uint8 u8CurrentBaudRateIndex; /*< @brief Current controller baudrate */

#if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
    Can_IcomStateType eCanIcomState;
#endif /* (CAN_PUBLIC_ICOM_SUPPORT == STD_ON) */

#ifdef ERR_IPV_FLEXCAN_0015
#if(ERR_IPV_FLEXCAN_0015==STD_ON)
    #if (CAN_MAXMB_SUPPORTED == FLEXCAN_MB_96_U8)
    uint32 u32TxCancelFlag[3]; /*< @brief Guard bits for EXCLUSIVE ACCESS to Tx MBs */
    #elif (CAN_MAXMB_SUPPORTED == FLEXCAN_MB_64_U8)
    PduIdType u32TxCancelFlag[2]; /*< @brief Storage space for PDU_ID (supplied in call to Can_Write and needed after Tx in CanIf_TxConfirmation) */
    #else /* (CAN_MAXMB_SUPPORTED == FLEXCAN_MB_32_U8) */
    uint32 u32TxCancelFlag[1]; /*< @brief Guard bits for EXCLUSIVE ACCESS to Tx MBs */
    #endif /* (CAN_MAXMB_SUPPORTED == FLEXCAN_MB_32_U8) */
#else
    #error : the define  ERR_IPV_FLEXCAN_0015 must not be STD_OFF
#endif
#endif
} Can_ControllerStatusType;

/**
* @brief          Records the addresses for an IFLAG and an IMASK register
* @details        Records the addresses for an IFLAG and an IMASK register
*
* @note           This structure is not configured by Tresos.
*/
typedef struct
{
    const uint32 u32CanIflag;
    const uint32 u32CanImask;
} Can_MaskFlagType;


typedef const Can_MBConfigContainerType * Can_PtrMBConfigContainerType;

typedef const Can_ControlerDescriptorType * Can_PtrControlerDescriptorType;


#ifdef CPU_TYPE
    #if (CPU_TYPE == CPU_TYPE_64)
    /**
    * @brief size of pointer type. on CPU_TYPE_64, the size is 64bits.
    */
    typedef uint64 pointerSizeType;
    #elif (CPU_TYPE == CPU_TYPE_32)
    /**
    * @brief size of pointer type. on CPU_TYPE_32, the size is 32bits.
    */
    typedef uint32 pointerSizeType;
    #elif (CPU_TYPE == CPU_TYPE_16)
    /**
    * @brief size of pointer type. on CPU_TYPE_16, the size is 16bits.
    */
    typedef uint16 pointerSizeType;
    #endif
#endif
/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

#define CAN_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*
* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
*/
#include "Can_MemMap.h"

/**
* @brief          Array holding current status/run-time configuration of individual FlexCAN controllers
* @details        Array holding current status/run-time configuration of individual FlexCAN controllers:
*                 - information like Guard bits, Pre-calculated MB INT masks, Storage space for PDU_ID, INT nesting level,
*                 Index of MB buffer being cancelled, Index of the first MB used for Tx
*                 - declared as global variable in "can_IPW.c" file.
*                 See Can_FlexCan.c for declaration.
*
*/

extern Can_ControllerStatusType Can_ControllerStatuses[CAN_MAXCTRL_CONFIGURED];

/**
* @brief          Matrix  holding the addresses of IFLAG and IMASK registers for all controllers
* @details        Matrix  holding the addresses of IFLAG and IMASK registers for all controllers
*
*
*/



#define CAN_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*
* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
*/
#include "Can_MemMap.h"


#define CAN_START_SEC_CONST_UNSPECIFIED
/* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h */

#include "Can_MemMap.h"

extern const Can_MaskFlagType Can_IflagImask[(uint8)((uint8)CAN_MAXMB_SUPPORTED >> FLEXCAN_MB_SHIFT5BIT_U8)][FLEXCAN_CONTROLLERS_NO];

#define CAN_STOP_SEC_CONST_UNSPECIFIED
/*
* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
*/

#include "Can_MemMap.h"
/*==================================================================================================
*                                           MACROS
=====================================================================================================*/
/*==================================================================================================*/

/*ISR for ARM*/
/*==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define CAN_START_SEC_CODE
/*
* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
*/
#include "Can_MemMap.h"

/* This are for little endians cores and supporting rev32 asm instuction */
#define FLEXCAN_IP_SWAP_BYTES_IN_WORD_INDEX(index) (((index) & ~3U) + (3U - ((index) & 3U)))
#define FLEXCAN_IP_SWAP_BYTES_IN_WORD(a, b) FLEXCAN_IP_REV_BYTES_32(a, b)
#define FLEXCAN_IP_REV_BYTES_32(a, b) ((b) = (((a) & 0xFF000000U) >> 24U) | (((a) & 0xFF0000U) >> 8U) \
                                | (((a) & 0xFF00U) << 8U) | (((a) & 0xFFU) << 24U))


void CAN_FlexCan_CLK_Enable(void);

void Can_FlexCan_InitVariables( void);

Std_ReturnType Can_FlexCan_InitController( uint8 Controller);

#ifdef CAN_SET_BAUDRATE_API
    #if (CAN_SET_BAUDRATE_API == STD_ON)
        void Can_FlexCan_SetBaudrate( uint8 Controller);
    #endif
#endif

void Can_FlexCan_DeInitController( uint8 Controller);

Can_ErrorStateType Can_FlexCan_GetControllerErrorState( uint8 Controller);

Std_ReturnType Can_FlexCan_SetControllerMode( uint8 Controller,
                                                           const Can_ControlerDescriptorType* pCanControlerDescriptor,
                                                           Can_ControllerStateType Transition,
                                                           boolean canif_notification_required);


void Can_FlexCan_DisableControllerInterrupts( uint8 Controller);


void Can_FlexCan_EnableControllerInterrupts( uint8 Controller,
                                                          const Can_ControlerDescriptorType * pCanControlerDescriptor);

#if (CAN_API_ENABLE_ABORT_MB == STD_ON)
void Can_FlexCan_Cancel( uint8 controller,uint16 u16MBGlobalIndex );
#endif /* (CAN_API_ENABLE_ABORT_MB == STD_ON) */

#if (CAN_API_ENABLE_ABORT_MB == STD_ON)
void Can_FlexCan_AbortMb( Can_HwHandleType Hth );
#endif

Flexcan_Ip_StatusType Can_FlexCan_Write( Can_HwHandleType Hth, const Can_PduType* PduInfo);

#if ((CAN_ERROR_NOTIFICATION_ENABLE == STD_ON) || (CAN_BUSOFFINT_SUPPORTED == STD_ON) || (CAN_TX_RX_INTR_SUPPORTED == STD_ON))
void Can_FlexCan_ProcessTx( const uint8 controller,
                                          const uint8 mbindex_start,
                                          const uint8 mbindex_end );


void Can_FlexCan_ProcessRx( const uint8 controller,
                                          const uint8 mbindex_start,
                                          const uint8 mbindex_end);
#endif /* (CAN_TX_RX_INTR_SUPPORTED == STD_ON) */

#if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
Std_ReturnType Can_FlexCan_SetIcomConfig( uint8 u8Controller, uint8 u8ConfigIcomIndex );
Std_ReturnType Can_FlexCan_DeactivateIcom( uint8 u8Controller);
void Can_FlexCan_ProcessWakeupPN( const uint8 u8controller);
Std_ReturnType Can_FlexCan_Enter_DozeMode(const uint8 u8controller);
#endif

#if (CAN_TXPOLL_SUPPORTED == STD_ON)

void Can_FlexCan_MainFunctionWrite( void);
#if (CAN_MAINFUNCTION_MULTIPLE_WRITE == STD_ON)
void Can_FlexCan_MainFunctionMultipleWritePoll( uint8 writepoll);
#endif
#endif /* (CAN_TXPOLL_SUPPORTED == STD_ON) */

#if (CAN_RXPOLL_SUPPORTED == STD_ON)

void Can_FlexCan_MainFunctionRead( void);
#if (CAN_MAINFUNCTION_MULTIPLE_READ == STD_ON)
void Can_FlexCan_MainFunctionMultipleReadPoll( uint8 readpoll);
#endif
#endif /* (CAN_RXPOLL_SUPPORTED == STD_ON) */


void Can_FlexCan_ProcessBusOff(uint8 controller);
Std_ReturnType Can_FlexCan_CheckBusOff( uint8 controller);


void Can_FlexCan_MainFunctionMode( void);

#if (CAN_ENHANCE_FIFO_ENABLE == STD_ON)
void FlexCAN_ProcessIRQHandlerEnhancedRxFIFO(uint8 u8CtrlId);
#endif

#if (CAN_FD_MODE_ENABLE == STD_ON)
boolean Can_Flexcan_FD_IsEnable(uint8 u8CtrlId);
#endif

uint8 Can_FlexCan_GetControllerRxErrorCounter(uint8 u8CtrlId);
uint8 Can_FlexCan_GetControllerTxErrorCounter(uint8 u8CtrlId);

#define CAN_STOP_SEC_CODE
/*
* @violates @ref Can_Flexcan_h_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
*/
#include "Can_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* CAN_FLEXCAN_H */

/** @} */
