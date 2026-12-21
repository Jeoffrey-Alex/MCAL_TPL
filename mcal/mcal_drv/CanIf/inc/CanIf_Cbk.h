/**
*   @file    CanIf.h
*   @version 1.0.0
*
*   @brief   AUTOSAR CanIf - CanIf Cbk module interface
*   @details AUTOSAR CanIf Cbk module interface.- Stub Version
*   This file contains sample code only. It is not part of the production code deliverables.
*
*   @addtogroup CANIF_MODULE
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
#ifndef CANIF_CBK_H
#define CANIF_CBK_H

#ifdef  __cplusplus
extern "C"
{
#endif
#include "CanIf_Types.h"
#include "Std_Types.h"
/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define CANIF_CBK_VENDOR_ID                         212
#define CANIF_CBK_MODULE_ID                         60
#define CANIF_CBK_AR_RELEASE_MAJOR_VERSION          4
#define CANIF_CBK_AR_RELEASE_MINOR_VERSION          4
#define CANIF_CBK_AR_RELEASE_REVISION_VERSION       0
#define CANIF_CBK_SW_MAJOR_VERSION                  1
#define CANIF_CBK_SW_MINOR_VERSION                  0
#define CANIF_CBK_SW_PATCH_VERSION                  1
/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and CanIf_Types.h header file are of the same vendor */
#if (CANIF_CBK_VENDOR_ID != CANIF_TYPES_VENDOR_ID)
#error "CanIf_Cbk.h and CanIf_Types.h have different vendor ids"
#endif
/* Check if current file and CanIf_Types.h header file are of the same module */
#if (CANIF_CBK_MODULE_ID != CANIF_TPYES_MODULE_ID)
#error "CanIf_Cbk.h and CanIf_Types.h have different module ids"
#endif
/* Check if current file and CanIf_Types.h header file are of the same Autosar version */
#if ((CANIF_CBK_AR_RELEASE_MAJOR_VERSION != CANIF_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (CANIF_CBK_AR_RELEASE_MINOR_VERSION != CANIF_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (CANIF_CBK_AR_RELEASE_REVISION_VERSION != CANIF_TYPES_AR_RELEASE_REVISION_VERSION))
  #error "AutoSar Version Numbers of CanIf_Cbk.h and CanIf_Types.h are different"
#endif
/* Check if current file and CanIf_Types.h header file are of the same software version */
#if ((CANIF_CBK_SW_MAJOR_VERSION != CANIF_TYPES_SW_MAJOR_VERSION) || \
     (CANIF_CBK_SW_MINOR_VERSION != CANIF_TYPES_SW_MINOR_VERSION) || \
     (CANIF_CBK_SW_PATCH_VERSION != CANIF_TYPES_SW_PATCH_VERSION))
  #error "Software Version Numbers of CanIf_Cbk.h and CanIf_Types.h are different"
#endif
/*==================================================================================================
*                                             GLOBAL VARIABLES
==================================================================================================*/
typedef enum
{
	CAN_STANDARD_ID_TYPE	=0,
	CANFD_STANDARD_ID_TYPE 	=1,
	CAN_EXTENDED_ID_TYPE	=2,
	CANFD_EXTENDED_ID_TYPE	=3,
}FrameType;

typedef struct {
	uint8 data[8];
	uint8 lenth;
	uint32 ID;
	FrameType frameType;
	Can_HwHandleType HWobjectid;
}my_test_CAN_data_info_t;
extern my_test_CAN_data_info_t my_test_CAN_data_info;

#if (STD_ON == CAN_FD_MODE_ENABLE)
typedef struct {
	uint8 data[64];
	uint8 lenth;
	uint32 ID;
	FrameType frameType;
	Can_HwHandleType HWobjectid;
}my_test_CANFD_data_info_t;
extern my_test_CANFD_data_info_t my_test_CANFD_data_info;
#endif

extern uint8 CanIf_u8TxConfirmCnt;
extern boolean CanIf_bTxFlag;
extern uint8 CanIf_u8RxIndicationCnt;
extern boolean CanIf_bRxFlag;
/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/

void CanIf_TxConfirmation(PduIdType CanTxPduId);

void CanIf_RxIndication(const Can_HwType* Mailbox, const PduInfoType* PduInfoPtr);

void CanIf_ControllerBusOff(uint8 ControllerId);

void CanIf_ControllerModeIndication(uint8 ControllerId, Can_ControllerStateType ControllerMode );

#if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
Std_ReturnType CanIf_TriggerTransmit( PduIdType TxPduId,PduInfoType* PduInfoPtr );
#endif

#if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
void CanIf_CurrentIcomConfiguration(uint8 ControllerId, IcomConfigIdType ConfigurationId, IcomSwitch_ErrorType Error);
#endif

#ifdef __cplusplus
}
#endif

#endif                          /* CANIF_CBK_H */

/** @} */

