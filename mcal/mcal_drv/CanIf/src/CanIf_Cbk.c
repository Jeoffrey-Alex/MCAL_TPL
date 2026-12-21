/*==================================================================================================
*   Project              : AUTOSAR 4.4
*   Platform             : M57
*   Peripheral           : FLEXCAN
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "ComStackTypes.h"
#include "CanIf_Cbk.h"
#include "Can_Cfg.h"
#include "Can.h"
#include "McalLib.h"
/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/
my_test_CAN_data_info_t my_test_CAN_data_info = {0};

#if (STD_ON == CAN_FD_MODE_ENABLE)
my_test_CANFD_data_info_t my_test_CANFD_data_info = {0};
#endif
/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
void my_test_ParseCANData(const Can_HwType* Mailbox, const PduInfoType* PduInfoPtr)
{
	my_test_CAN_data_info.lenth = PduInfoPtr->SduLength;
	for (int i = 0; i < 8; i++) {
    	my_test_CAN_data_info.data[i] = 0;
	}
	for (int j = 0; j < my_test_CAN_data_info.lenth; j++) {
    	my_test_CAN_data_info.data[j] = PduInfoPtr->SduDataPtr[j];
	}
	// ax_memset(my_test_CAN_data_info.data, 0, 8);
	// ax_memcpy(my_test_CAN_data_info.data, PduInfoPtr->SduDataPtr, my_test_CAN_data_info.lenth);

	if(((Mailbox->CanId) & CANID_TYPE_EXTENDED_MASK) != 0U)
	{
		my_test_CAN_data_info.frameType = CAN_EXTENDED_ID_TYPE;
	}
	else
	{
		my_test_CAN_data_info.frameType = CAN_STANDARD_ID_TYPE;
	}
	if (my_test_CAN_data_info.frameType == CAN_EXTENDED_ID_TYPE )
	{
		my_test_CAN_data_info.ID = Mailbox->CanId & 0x1FFFFFFF;
	}
	else
	{
		my_test_CAN_data_info.ID = Mailbox->CanId & 0x7FF;
	}
	my_test_CAN_data_info.HWobjectid = Mailbox->Hoh;

}

#if (STD_ON == CAN_FD_MODE_ENABLE)
void my_test_ParseCANFDData(const Can_HwType* Mailbox, const PduInfoType* PduInfoPtr)
{
	my_test_CANFD_data_info.lenth = PduInfoPtr->SduLength;
	for (int i = 0; i < 64; i++) {
    	my_test_CANFD_data_info.data[i] = 0;
	}
	for (int j = 0; j < my_test_CANFD_data_info.lenth; j++) {
    	my_test_CANFD_data_info.data[j] = PduInfoPtr->SduDataPtr[j];
	}
	// ax_memset(my_test_CAN_data_info.data, 0, 8);
	// ax_memcpy(my_test_CAN_data_info.data, PduInfoPtr->SduDataPtr, my_test_CAN_data_info.lenth);

	if(((Mailbox->CanId) & CANID_TYPE_EXTENDED_MASK) != 0U)
	{
		my_test_CANFD_data_info.frameType = CANFD_EXTENDED_ID_TYPE;
	}
	else
	{
		my_test_CANFD_data_info.frameType = CANFD_STANDARD_ID_TYPE;

	}

	if (my_test_CANFD_data_info.frameType == CANFD_EXTENDED_ID_TYPE )
	{
		my_test_CANFD_data_info.ID = Mailbox->CanId & 0x1FFFFFFF;
	}
	else
	{
		my_test_CANFD_data_info.ID = Mailbox->CanId & 0x7FF;
	}

	my_test_CANFD_data_info.HWobjectid = Mailbox->Hoh;
}
#endif
/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

uint8 CanIf_u8TxConfirmCnt = 0U;
boolean CanIf_bTxFlag = FALSE;
uint8 CanIf_u8RxIndicationCnt = 0U;
boolean CanIf_bRxFlag = FALSE;


/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/


void CanIf_RxIndication(const Can_HwType* Mailbox, const PduInfoType* PduInfoPtr)
{
    CanIf_u8RxIndicationCnt++;
    CanIf_bRxFlag = TRUE;
	if((Mailbox->CanId & CANID_TYPE_FD_FRAME_MASK) != 0U)
	{
		my_test_ParseCANFDData(Mailbox, PduInfoPtr);
	}
    else
	{
		my_test_ParseCANData(Mailbox, PduInfoPtr);
	}
    (void)Mailbox;
    (void)PduInfoPtr;
}

void CanIf_TxConfirmation(PduIdType CanTxPduId)
{
    CanIf_u8TxConfirmCnt++;
    CanIf_bTxFlag = TRUE;
    (void)CanTxPduId;
}

void CanIf_ControllerBusOff(uint8 ControllerId)
{
    printf("Can Controller : %d BusOff\r\n",ControllerId);
	(void)ControllerId;
}

void CanIf_ControllerModeIndication(uint8 ControllerId, Can_ControllerStateType ControllerMode )
{
    (void)ControllerId;
    (void)ControllerMode;
}

#if (CAN_TRIGGER_TRANSMIT_EN == STD_ON)
Std_ReturnType CanIf_TriggerTransmit( PduIdType TxPduId,PduInfoType* PduInfoPtr )
{
	(void)TxPduId;
    (void)PduInfoPtr;
	return (Std_ReturnType)E_OK;
}
#endif

#if (CAN_PUBLIC_ICOM_SUPPORT == STD_ON)
void CanIf_CurrentIcomConfiguration(uint8 ControllerId, IcomConfigIdType ConfigurationId, IcomSwitch_ErrorType Error)
{
	printf("Can Controller : %d Set Icome config %d Result: %d\r\n",ControllerId,ConfigurationId,Error);
    (void)ControllerId;
	(void)ConfigurationId;
	(void)Error;
}
#endif