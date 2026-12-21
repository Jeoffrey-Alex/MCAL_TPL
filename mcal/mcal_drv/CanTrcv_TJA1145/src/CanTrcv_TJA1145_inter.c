#include "CanTrcv_TJA1145_types.h"
#include "CanTrcv_TJA1145_Reg.h"
#include "CanTrcv_TJA1145_inter.h"

void TJA1145_setModeControlReg_Config(TJA1145_Mode_Control_t enMC,CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
    if(pDataSet == NULL_PTR)
    {
        return;
    }
    static uint8  ConMode_Data[1];
    ConMode_Data[0] = 0x00;
	ConMode_Data[0] |= (uint8)(enMC << TJA1145_MC_SHIFT);	// shift valid value to correct bit position and add to data

    pDataSet->regAddr = TJA1145_MODE_CONTROL_REG << 1 | TJA1145_WRITE;
    pDataSet->size =1;
    pDataSet->pData = ConMode_Data;
}

void TJA1145_getModeControlReg_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
	static uint8 ModeContrlSta_Data[1]= {Dummy_Byte};

    pDataSet->regAddr = ((TJA1145_MODE_CONTROL_REG << 1) | TJA1145_READ);
    pDataSet->size = 1;
    pDataSet->pData = ModeContrlSta_Data;

}
/// This function is used to set data of the System Event Enable register
/** The function supports the following parameter:
* \param enOTWE  possible values:  Over temperature warning enabled, Over temperature warning disabled
* \param enSPIFE  possible values:  SPI Failure detection enabled, SPI Failure detection disabled
*/
void TJA1145_setSystemEventEnable_Config(TJA1145_Over_Temperature_Warning_Enable_t enOTWE, TJA1145_SPI_Failure_Detect_Enable_t enSPIFE,CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
    if(pDataSet == NULL_PTR)
    {
        return;
    }
    static uint8  SysEventEn_Data[1];
    SysEventEn_Data[0] = 0x00;
	SysEventEn_Data[0] |= (uint8)(enOTWE << TJA1145_OTWE_SHIFT);	// shift valid value to correct bit position and add to data
    SysEventEn_Data[0] |= (uint8)(enSPIFE << TJA1145_SPIFE_SHIFT);	// shift valid value to correct bit position and add to data

    pDataSet->regAddr = TJA1145_SYSTEM_EVENT_ENABLE_REG << 1 | TJA1145_WRITE;
    pDataSet->size =1;
    pDataSet->pData = SysEventEn_Data;
}

/// This function is used to set data of the CAN Control register
/** The function supports the following parameter:
* \param enCFDC  possible values:  CAN FD tolerance enabled, CAN FD tolerance disabled
* \param enPNCOK  possible values:  Partial Network configuration successful, Partial Network configuration invalid
* \param enCPNC  possible values:  CAN selective WakeUp enable, CAN selective WakeUp disable
* \param enCMC  possible values:  Offline mode, Active with VCC undervoltage detection active, Active with VCC undervoltage detection off, Listen only mode
*/
void TJA1145_setCANControl_Config(TJA1145_CAN_FD_tolerance_t enCFDC, TJA1145_Partial_Network_Config_t enPNCOK, TJA1145_CAN_Selective_WakeUp_t enCPNC, TJA1145_CAN_Mode_Selection_t enCMC,CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
    if(pDataSet == NULL_PTR)
    {
        return;
    }
    static uint8  CanCtrl_Data[1];
    CanCtrl_Data[0] = 0x00;
	CanCtrl_Data[0] |= (uint8)(enCFDC << TJA1145_CFDC_SHIFT);	// shift valid value to correct bit position and add to data
    CanCtrl_Data[0] |= (uint8)(enPNCOK << TJA1145_PNCOK_SHIFT);	// shift valid value to correct bit position and add to data
    CanCtrl_Data[0] |= (uint8)(enCPNC << TJA1145_CPNC_SHIFT);	// shift valid value to correct bit position and add to data
    CanCtrl_Data[0] |= (uint8)(enCMC << TJA1145_CMC_SHIFT);	// shift valid value to correct bit position and add to data

    pDataSet->regAddr = TJA1145_CAN_CONTROL_REG << 1 | TJA1145_WRITE;
    pDataSet->size =1;
    pDataSet->pData = CanCtrl_Data;
}


/// This function is used to set data of the Transceiver Event Enable register
/** The function supports the following parameter:
* \param enCBSE  possible values:  CAN Bus silence detection enabled, CAN Bus silence detection disabled
* \param enCFE  possible values:  CAN failure detection enable, CAN failure detection disable
* \param enCWE  possible values:  CAN WakeUp detection enable, CAN WakeUp detection disable
*/
void TJA1145_setTransceiverEventEnable_Config(TJA1145_CAN_Bus_Silence_Detect_t enCBSE, TJA1145_CAN_Failure_Detect_t enCFE, TJA1145_CAN_WakeUp_Detect_t enCWE,CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet )
{
    if(pDataSet == NULL_PTR)
    {
        return;
    }
	static uint8 EventEn_Data[1];

	EventEn_Data[0] = 0x00;
	EventEn_Data[0] |= (uint8)(enCBSE << TJA1145_CBSE_SHIFT);	// shift valid value to correct bit position and add to data
	EventEn_Data[0] |= (uint8)(enCFE << TJA1145_CFE_SHIFT);	// shift valid value to correct bit position and add to data
	EventEn_Data[0] |= (uint8)(enCWE << TJA1145_CWE_SHIFT);	// shift valid value to correct bit position and add to data

    pDataSet->regAddr = TJA1145_TRANSCEIVER_EVENT_ENABLE_REG << 1 | TJA1145_WRITE;
    pDataSet->size =1;
    pDataSet->pData = EventEn_Data;

}

/// This function is used to set data of the Data Rate register
/** The function supports the following parameter:
* \param enCDR  possible values:  50 kbit per s, 100 kbit per s, 125 kbit per s, 250 kbit per s, 500 kbit per s, 1000 kbit per s
*/
void TJA1145_setDataRate_Config(TJA1145_CAN_Data_Rate_t enCDR,CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{

    if(pDataSet == NULL_PTR)
    {
        return;
    }
    static uint8  DataRate_Data[1];
    DataRate_Data[0] = 0x00;
	DataRate_Data[0] |= (uint8)(enCDR << TJA1145_CDR_SHIFT);	// shift valid value to correct bit position and add to data

    pDataSet->regAddr = TJA1145_DATA_RATE_REG << 1 | TJA1145_WRITE;
    pDataSet->size =1;
    pDataSet->pData = DataRate_Data;
}

/// This function is used to set data of the CAN Identifier 0 register
/** The function supports the following parameter:
* \param enID0700  possible values: [0 - 255]
* \return <b>void</b>  possible values: TJA1145_ERROR_WRITE_FAIL = 0, TJA1145_ERROR_READ_FAIL = 1, TJA1145_ERROR_SPI_HW_FAIL = 2, TJA1145_SUCCESS = 3
*/
void TJA1145_setCANIdentifier0_Config(TJA1145_CAN_ID0700_t enID0700,CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
    if(pDataSet == NULL_PTR)
    {
        return;
    }
    static uint8  Id0_Data[1];
    Id0_Data[0] = 0x00;
	Id0_Data[0] |= (uint8)(enID0700 << TJA1145_ID0700_SHIFT);	// shift valid value to correct bit position and add to data

    pDataSet->regAddr = TJA1145_CAN_IDENTIFIER_0_REG << 1 | TJA1145_WRITE;
    pDataSet->size =1;
    pDataSet->pData = Id0_Data;
}

/// This function is used to set data of the CAN Identifier 1 register
/** The function supports the following parameter:
* \param enID1508  possible values: [0 - 255]
* \return <b>void</b>  possible values: TJA1145_ERROR_WRITE_FAIL = 0, TJA1145_ERROR_READ_FAIL = 1, TJA1145_ERROR_SPI_HW_FAIL = 2, TJA1145_SUCCESS = 3
*/
void TJA1145_setCANIdentifier1_Config(TJA1145_CAN_ID1508_t enID1508,CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet )
{
    if(pDataSet == NULL_PTR)
    {
        return;
    }
    static uint8  Id1_Data[1];
    Id1_Data[0] = 0x00;
	Id1_Data[0] |= (uint8)(enID1508 << TJA1145_ID1508_SHIFT);	// shift valid value to correct bit position and add to data

    pDataSet->regAddr = TJA1145_CAN_IDENTIFIER_1_REG << 1 | TJA1145_WRITE;
    pDataSet->size =1;
    pDataSet->pData = Id1_Data;
}


/// This function is used to set data of the CAN Identifier 2 register
/** The function supports the following parameter:
* \param enID2318  possible values: [0 - 255]
* \param enID1716  possible values: [0 - 255]
* \return <b>void</b>  possible values: TJA1145_ERROR_WRITE_FAIL = 0, TJA1145_ERROR_READ_FAIL = 1, TJA1145_ERROR_SPI_HW_FAIL = 2, TJA1145_SUCCESS = 3
*/
void TJA1145_setCANIdentifier2_Config(TJA1145_CAN_ID2318_t enID50, TJA1145_CAN_ID1716_t enID1716 ,CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
    if(pDataSet == NULL_PTR)
    {
        return;
    }
    static uint8  Id2_Data[1];
    Id2_Data[0] = 0x00;
	Id2_Data[0] |= (uint8)(enID50 << TJA1145_ID50_SHIFT);	// shift valid value to correct bit position and add to data
    Id2_Data[0] |= (uint8)(enID1716 << TJA1145_ID1716_SHIFT);

    pDataSet->regAddr = TJA1145_CAN_IDENTIFIER_2_REG << 1 | TJA1145_WRITE;
    pDataSet->size =1;
    pDataSet->pData = Id2_Data;
}


/// This function is used to set data of the CAN Identifier 3 register
/** The function supports the following parameter:
* \param enID2824  possible values: [0 - 255]
* \return <b>void</b>  possible values: TJA1145_ERROR_WRITE_FAIL = 0, TJA1145_ERROR_READ_FAIL = 1, TJA1145_ERROR_SPI_HW_FAIL = 2, TJA1145_SUCCESS = 3
*/
void TJA1145_setCANIdentifier3_Config(TJA1145_CAN_ID2824_t enID106 ,CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
    if(pDataSet == NULL_PTR)
    {
        return;
    }
    static uint8  Id3_Data[1];
    Id3_Data[0] = 0x00;
	Id3_Data[0] |= (uint8)(enID106 << TJA1145_ID106_SHIFT);		// shift valid value to correct bit position and add to data

    pDataSet->regAddr = TJA1145_CAN_IDENTIFIER_3_REG << 1 | TJA1145_WRITE;
    pDataSet->size =1;
    pDataSet->pData = Id3_Data;
}

/// This function is used to set data of the CAN Mask 0 register
/** The function supports the following parameter:
* \param enM0700  possible values: [0 - 255]
*/
void TJA1145_setCANMask0_Config(TJA1145_CAN_M0700_t enM0700,CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet )
{

    if(pDataSet == NULL_PTR)
    {
        return;
    }
    static uint8  Mask0_Data[1];
    Mask0_Data[0] = 0x00;
    Mask0_Data[0] |= (uint8)(enM0700 << TJA1145_M0700_SHIFT);		// shift valid value to correct bit position and add to data

    pDataSet->regAddr = TJA1145_CAN_MASK_0_REG << 1 | TJA1145_WRITE;
    pDataSet->size =1;
    pDataSet->pData = Mask0_Data;
}



/// This function is used to set data of the CAN Mask 1 register
/** The function supports the following parameter:
* \param enM1508  possible values: [0 - 255]
*/
void TJA1145_setCANMask1_Config(TJA1145_CAN_M1508_t enM1508, CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
    if (pDataSet == NULL_PTR)
    {
        return;
    }
    static uint8 Mask1_Data[1];
    Mask1_Data[0] = 0x00;
    Mask1_Data[0] |= (uint8)(enM1508 << TJA1145_M1508_SHIFT);

    pDataSet->regAddr = TJA1145_CAN_MASK_1_REG << 1 | TJA1145_WRITE;
    pDataSet->size = 1;
    pDataSet->pData = Mask1_Data;
}

/// This function is used to set data of the CAN Mask 2 register
/** The function supports the following parameter:
* \param enM2318  possible values: [0 - 255]
* \param enM1716  possible values: [0 - 255]
*/
void TJA1145_setCANMask2_Config(TJA1145_CAN_M2318_t enM2318, TJA1145_CAN_M1716_t enM1716, CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
    if (pDataSet == NULL_PTR)
    {
        return;
    }
    static uint8 Mask2_Data[1];
    Mask2_Data[0] = 0x00;
    Mask2_Data[0] |= (uint8)(enM2318 << TJA1145_M2318_SHIFT);
    Mask2_Data[0] |= (uint8)(enM1716 << TJA1145_M1716_SHIFT);

    pDataSet->regAddr = TJA1145_CAN_MASK_2_REG << 1 | TJA1145_WRITE;
    pDataSet->size = 1;
    pDataSet->pData = Mask2_Data;
}

/// This function is used to set data of the CAN Mask 3 register
/** The function supports the following parameter:
* \param enM2824  possible values: [0 - 255]
* \return <b>void</b>  possible values: TJA1145_ERROR_WRITE_FAIL = 0, TJA1145_ERROR_READ_FAIL = 1, TJA1145_ERROR_SPI_HW_FAIL = 2, TJA1145_SUCCESS = 3
*/
void TJA1145_setCANMask3_Config(TJA1145_CAN_M2824_t enM2824, CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
    if (pDataSet == NULL_PTR)
    {
        return;
    }
    static uint8 Mask3_Data[1];
    Mask3_Data[0] = 0x00;
    Mask3_Data[0] |= (uint8)(enM2824 << TJA1145_M2824_SHIFT);

    pDataSet->regAddr = TJA1145_CAN_MASK_3_REG << 1 | TJA1145_WRITE;
    pDataSet->size = 1;
    pDataSet->pData = Mask3_Data;
}

/// This function is used to set data of the Frame Control register
/** The function supports the following parameter:
* \param enIDE  possible values:  Extended Frame Format 29 Bit, Standard Frame Format 11 Bit
* \param enPNDM  possible values:  data length code and data field are evaluated at wake up, data length code and data field are do not care for wake up
* \param enDLC  possible values:  Expected CAN frame uint8s 0, Expected CAN frame uint8s 1, Expected CAN frame uint8s 2, Expected CAN frame uint8s 3, Expected CAN frame uint8s 4, Expected CAN frame uint8s 5, Expected CAN frame uint8s 6, Expected CAN frame uint8s 7, Expected CAN frame uint8s 8
*/
void TJA1145_setFrameControl_Config(TJA1145_Identifier_Format_t enIDE, TJA1145_Partial_Network_Data_Mask_t enPNDM, TJA1145_CAN_Data_Length_t enDLC, CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
    if(pDataSet == NULL_PTR)
    {
        return;
    }
	static uint8 FrameCtl_Data[1];

    FrameCtl_Data[0] = 0x00;
    FrameCtl_Data[0] |= (uint8)(enIDE << TJA1145_IDE_SHIFT);	// shift valid value to correct bit position and add to data
    FrameCtl_Data[0] |= (uint8)(enPNDM << TJA1145_PNDM_SHIFT);	// shift valid value to correct bit position and add to data
    FrameCtl_Data[0] |= (uint8)(enDLC << TJA1145_DLC_SHIFT);	// shift valid value to correct bit position and add to data

    pDataSet->regAddr = TJA1145_FRAME_CONTROL_REG << 1 | TJA1145_WRITE;
    pDataSet->size =1;
    pDataSet->pData = FrameCtl_Data;
}

//******************************************************************

/// This function is used to set data of the Wake Pin Enable register
/** The function supports the following parameter:
* \param enWPRE  possible values:  WakePin rising edge detect enable, WakePin rising edge detect disable
* \param enWPFE  possible values:  WakePin falling edge detect enable, WakePin falling edge detect disable
*/
void TJA1145_setWakePinEnable_Config(TJA1145_Wake_Pin_Rising_Edge_Detect_t enWPRE, TJA1145_Wake_Pin_Falling_Edge_Detect_t enWPFE, CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
    if (pDataSet == NULL_PTR)
    {
        return;
    }
    static uint8 WakePin_Data[1];
    WakePin_Data[0] = 0x00;
    WakePin_Data[0] |=(uint8)(enWPRE << TJA1145_WPRE_SHIFT);
    WakePin_Data[0] |=(uint8)(enWPFE << TJA1145_WPFE_SHIFT);

    pDataSet->regAddr = TJA1145_WAKE_PIN_ENABLE_REG << 1 | TJA1145_WRITE;
    pDataSet->size = 1;
    pDataSet->pData = WakePin_Data;
}

/*Event capture status*/
void TJA1145_ClearGlobalEventStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{

    if(pDataSet == NULL_PTR)
    {
        return;
    }

    static uint8 GlobalEvent_Data[1] ={(uint8) (TJA1145_WPE_MASK | TJA1145_TRXE_MASK | TJA1145_SYSE_MASK)}; // clear all event

    pDataSet->regAddr = TJA1145_GLOBAL_EVENT_STATUS_REG << 1 | TJA1145_WRITE;
    pDataSet->size =1;
    pDataSet->pData = GlobalEvent_Data;
}

void TJA1145_ReadGlobalEventStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{

    if(pDataSet == NULL_PTR)
    {
        return;
    }
	static uint8 GlobalEvent_Data[1];

    GlobalEvent_Data[0] = 0xFF;

    pDataSet->regAddr = TJA1145_GLOBAL_EVENT_STATUS_REG << 1 | TJA1145_READ;
    pDataSet->size =1;
    pDataSet->pData = GlobalEvent_Data;
}
/// This function is used to set data of the System Event Status register
/** The function supports the following parameter:
* \param enPO  possible values:  Off Mode left, No Power On
* \param enOTW  possible values:  Temperature exceeds warning level, No over temperature
* \param enSPIF  possible values:  SPI Failure detected, No SPI Failure
*/
void TJA1145_ClearSystemEventStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{

    if(pDataSet == NULL_PTR)
    {
        return;
    }

    static uint8 SysEvent_Data[1] ={(uint8) (TJA1145_PO_MASK | TJA1145_OTW_MASK | TJA1145_SPIF_MASK)}; // clear all event

    pDataSet->regAddr = TJA1145_SYSTEM_EVENT_STATUS_REG << 1 | TJA1145_WRITE;
    pDataSet->size =1;
    pDataSet->pData = SysEvent_Data;
}

void TJA1145_ReadSystemEventStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{

    if(pDataSet == NULL_PTR)
    {
        return;
    }
	static uint8 SysEvent_Data[1];

    SysEvent_Data[0] = 0xFF; // clear all event

    pDataSet->regAddr = TJA1145_SYSTEM_EVENT_STATUS_REG << 1 | TJA1145_READ;
    pDataSet->size =1;
    pDataSet->pData = SysEvent_Data;
}
//******************************************************************

/// This function is used to set data of the Transceiver Event Status register
/** The function supports the following parameter:
* \param enPNFDE  possible values:  Partial Network frame error detected, No Partial Network frame error
* \param enCBS  possible values:  No CAN Bus activity, CAN Bus active
* \param enCF  possible values:  CAN Failure detected, No CAN Failure
* \param enCW  possible values:  CAN WakeUp event, No CAN WakeUp
*/
void TJA1145_ClearTransceiverEventStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{

    if(pDataSet == NULL_PTR)
    {
        return;
    }

    static uint8 TransceiveEvent_Data[1] = {(uint8)(TJA1145_PNFDE_MASK | TJA1145_CBS_MASK | TJA1145_CF_MASK | TJA1145_CW_MASK)}; // clear all event;

    pDataSet->regAddr = TJA1145_TRANSCEIVER_EVENT_STATUS_REG << 1 | TJA1145_WRITE;
    pDataSet->size =1;
    pDataSet->pData = TransceiveEvent_Data;
}

void TJA1145_ReadTransceiverEventStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{

    if(pDataSet == NULL_PTR)
    {
        return;
    }
	static uint8 TransceiveEvent_Data[1];

    TransceiveEvent_Data[0] = 0xFF;

    pDataSet->regAddr = TJA1145_TRANSCEIVER_EVENT_STATUS_REG << 1 | TJA1145_READ;
    pDataSet->size =1;
    pDataSet->pData = TransceiveEvent_Data;
}

//This function is used to set data of the Wake Pin Event register
/** The function supports the following parameter:
* \param enWPR  possible values:  WakePin rising edge detected, No WakePin rising edge
* \param enWPF  possible values:  WakePin falling edge detected, No WakePin falling edge
*/
void TJA1145_ClearWakePinEvent_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
    if (pDataSet == NULL_PTR)
    {
        return;
    }

    static uint8 WakePinEvent_Data[1] = {(uint8)(TJA1145_WPR_MASK | TJA1145_WPF_MASK)};

    pDataSet->regAddr = TJA1145_WAKE_PIN_EVENT_REG << 1 | TJA1145_WRITE;
    pDataSet->size = 1;
    pDataSet->pData = WakePinEvent_Data;
}

void TJA1145_ReadWakePinEvent_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
    if (pDataSet == NULL_PTR)
    {
        return;
    }
    static uint8 WakePinEvent_Data[1];
    WakePinEvent_Data[0] = 0xFF;

    pDataSet->regAddr = TJA1145_WAKE_PIN_EVENT_REG << 1 | TJA1145_READ;
    pDataSet->size = 1;
    pDataSet->pData = WakePinEvent_Data;
}

void TJA1145_getIdentification_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
	static uint8 ChipID_Data[1]= {Dummy_Byte};

    pDataSet->regAddr = ((TJA1145_IDENTIFICATION_REG << 1) | TJA1145_READ);
    pDataSet->size = 1;
    pDataSet->pData = ChipID_Data;

}

void TJA1145_getMainStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
	static uint8 MainSta_Data[1]= {Dummy_Byte};

    pDataSet->regAddr = ((TJA1145_MAIN_STATUS_REG << 1) | TJA1145_READ);
    pDataSet->size = 1;
    pDataSet->pData = MainSta_Data;

}

void TJA1145_getTrcvStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
	static uint8 read_TrcvSta_Data[1]= {Dummy_Byte};

    pDataSet->regAddr = ((TJA1145_TRANSCEIVER_STATUS_REG << 1) | TJA1145_READ);
    pDataSet->size = 1;
    pDataSet->pData = read_TrcvSta_Data;

}

void TJA1145_ClearTrcvStatus_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
	static uint8 Clr_TrcvSta_Data[1]=  {(uint8)(TJA1145_CPNERR_MASK | TJA1145_CPNS_MASK | TJA1145_COSCS_MASK |TJA1145_CBSS_MASK  |TJA1145_CFS_MASK)};

    pDataSet->regAddr = ((TJA1145_TRANSCEIVER_STATUS_REG << 1) | TJA1145_WRITE);
    pDataSet->size = 1;
    pDataSet->pData = Clr_TrcvSta_Data;

}

void TJA1145_LockControl_Config(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet,uint8* pLockSet)
{

    pDataSet->regAddr = ((TJA1145_LOCK_CONTROL_REG << 1) | TJA1145_WRITE);
    pDataSet->size = 1;
    pDataSet->pData = pLockSet;
}

void TJA1145_Mem0To3_Write(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet,uint8* pDataW4)
{
    pDataSet->regAddr = ((TJA1145_MEMORY_0_REG << 1) | TJA1145_WRITE);
    pDataSet->size = 4;
    pDataSet->pData = pDataW4;
}

void TJA1145_Mem0_Write(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet,uint8* pDataW)
{
    pDataSet->regAddr = ((TJA1145_MEMORY_0_REG << 1) | TJA1145_WRITE);
    pDataSet->size = 1;
    pDataSet->pData = pDataW;
}

void TJA1145_Mem1_Write(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet,uint8* pDataW)
{
    pDataSet->regAddr = ((TJA1145_MEMORY_1_REG << 1) | TJA1145_WRITE);
    pDataSet->size = 1;
    pDataSet->pData = pDataW;
}

void TJA1145_Mem2_Write(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet,uint8* pDataW)
{
    pDataSet->regAddr = ((TJA1145_MEMORY_2_REG << 1) | TJA1145_WRITE);
    pDataSet->size = 1;
    pDataSet->pData = pDataW;
}

void TJA1145_Mem3_Write(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet,uint8* pDataW)
{
    pDataSet->regAddr = ((TJA1145_MEMORY_3_REG << 1) | TJA1145_WRITE);
    pDataSet->size = 1;
    pDataSet->pData = pDataW;
}

void TJA1145_Mem0To3_Read(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet4)
{
    static uint8 read_mem0To3_Data[4]= {Dummy_Byte,Dummy_Byte,Dummy_Byte,Dummy_Byte};
    pDataSet4->regAddr = ((TJA1145_MEMORY_0_REG << 1) | TJA1145_READ);
    pDataSet4->size = 4;
    pDataSet4->pData = read_mem0To3_Data;
}

void TJA1145_Mem0_Read(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
    static uint8 read_mem0_Data[1]= {Dummy_Byte};
    pDataSet->regAddr = ((TJA1145_MEMORY_0_REG << 1) | TJA1145_READ);
    pDataSet->size = 1;
    pDataSet->pData = read_mem0_Data;
}

void TJA1145_Mem1_Read(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
    static uint8 read_mem1_Data[1]= {Dummy_Byte};
    pDataSet->regAddr = ((TJA1145_MEMORY_1_REG << 1) | TJA1145_READ);
    pDataSet->size = 1;
    pDataSet->pData = read_mem1_Data;
}

void TJA1145_Mem2_Read(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
    static uint8 read_mem2_Data[1]= {Dummy_Byte};
    pDataSet->regAddr = ((TJA1145_MEMORY_2_REG << 1) | TJA1145_READ);
    pDataSet->size = 1;
    pDataSet->pData = read_mem2_Data;
}

void TJA1145_Mem3_Read(CanTrcv_30_Tja1145_SpiTxBlockType* pDataSet)
{
    static uint8 read_mem3_Data[1]= {Dummy_Byte};
    pDataSet->regAddr = ((TJA1145_MEMORY_3_REG << 1) | TJA1145_READ);
    pDataSet->size = 1;
    pDataSet->pData = read_mem3_Data;
}