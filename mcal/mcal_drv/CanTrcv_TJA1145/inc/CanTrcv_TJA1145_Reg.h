#ifndef CANTRCV_TJA1145_REG_H
#define CANTRCV_TJA1145_REG_H

/* Main control register registers */
// register 0x01
//---------------------------------------------------
#define TJA1145_MODE_CONTROL_REG      (0x01)
#define TJA1145_MODE_CONTROL_REG_MASK (0x07)
//--------------------------------------
typedef enum
{
	TJA1145_MC_SLEEP_MODE		= 1,
	TJA1145_MC_STANDBY_MODE		= 4,
	TJA1145_MC_NORMAL_MODE		= 7
}TJA1145_Mode_Control_t;

#define TJA1145_MC_MASK   (0x07)   // bit [2:0]
#define TJA1145_MC_SHIFT  (0)

//---------------------------------------------------
// register 0x03
//---------------------------------------------------
#define TJA1145_MAIN_STATUS_REG      (0x03)
#define TJA1145_MAIN_STATUS_REG_MASK (0xE0)
//--------------------------------------
typedef enum
{
	TJA1145_FSMS_AN_UNDERVOLTAGE_ON_VCC_AND_OR_VIO_FORCED_A_TRANSITION_TO_SLEEP_MODE	= 1,
	TJA1145_FSMS_TRANSITION_TO_SLEEP_MODE_WAS_NOT_TRIGGERED_BY_AN_UNDERVOLTAGE_ON_VCC_AND_OR_VIO	= 0
}TJA1145_Forced_Sleep_Mode_Status_t;

#define TJA1145_FSMS_MASK   (0x80)   // bit [7]
#define TJA1145_FSMS_SHIFT  (7)
//--------------------------------------
typedef enum
{
	TJA1145_OTWS_TEMP_ABOVE	= 1,
	TJA1145_OTWS_TEMP_BELOW	= 0
}TJA1145_Over_Temperature_Warning_Status_t;

#define TJA1145_OTWS_MASK   (0x40)   // bit [6]
#define TJA1145_OTWS_SHIFT  (6)
//--------------------------------------
typedef enum
{
	TJA1145_NMS_NORMAL_MODE_NOT_ENTERED	= 1,
	TJA1145_NMS_NORMAL_MODE_ENTERED	= 0
}TJA1145_Normal_Mode_Status_t;

#define TJA1145_NMS_MASK   (0x20)   // bit [5]
#define TJA1145_NMS_SHIFT  (5)

//---------------------------------------------------
// register 0x04
//---------------------------------------------------
#define TJA1145_SYSTEM_EVENT_ENABLE_REG      (0x04)
#define TJA1145_SYSTEM_EVENT_ENABLE_REG_MASK (0x06)
//--------------------------------------
typedef enum
{
	TJA1145_OTWE_OVER_TEMPERATURE_WARNING_ENABLED	= 1,
	TJA1145_OTWE_OVER_TEMPERATURE_WARNING_DISABLED	= 0
}TJA1145_Over_Temperature_Warning_Enable_t;

#define TJA1145_OTWE_MASK   (0x04)   // bit [2]
#define TJA1145_OTWE_SHIFT  (2)
//--------------------------------------
typedef enum
{
	TJA1145_SPIFE_SPI_FAILURE_DETECTION_ENABLED	= 1,
	TJA1145_SPIFE_SPI_FAILURE_DETECTION_DISABLED	= 0
}TJA1145_SPI_Failure_Detect_Enable_t;

#define TJA1145_SPIFE_MASK   (0x02)   // bit [1]
#define TJA1145_SPIFE_SHIFT  (1)

//---------------------------------------------------
// register 0x06
//---------------------------------------------------
#define TJA1145_MEMORY_0_REG      (0x06)
#define TJA1145_MEMORY_0_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145_RAM_Memory_0700_t;

#define TJA1145_GPM0_MASK   (0xFF)   // bit [7:0]
#define TJA1145_GPM0_SHIFT  (0)

//---------------------------------------------------
// register 0x07
//---------------------------------------------------
#define TJA1145_MEMORY_1_REG      (0x07)
#define TJA1145_MEMORY_1_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145_RAM_Memory_0815_t;

#define TJA1145_GPM1_MASK   (0xFF)   // bit [7:0]
#define TJA1145_GPM1_SHIFT  (0)

//---------------------------------------------------
// register 0x08
//---------------------------------------------------
#define TJA1145_MEMORY_2_REG      (0x08)
#define TJA1145_MEMORY_2_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145_RAM_Memory_1623_t;

#define TJA1145_GPM2_MASK   (0xFF)   // bit [7:0]
#define TJA1145_GPM2_SHIFT  (0)

//---------------------------------------------------
// register 0x09
//---------------------------------------------------
#define TJA1145_MEMORY_3_REG      (0x09)
#define TJA1145_MEMORY_3_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145_RAM_Memory_2431_t;

#define TJA1145_GPM3_MASK   (0xFF)   // bit [7:0]
#define TJA1145_GPM3_SHIFT  (0)

//---------------------------------------------------
// register 0x0A
//---------------------------------------------------
#define TJA1145_LOCK_CONTROL_REG      (0x0A)
#define TJA1145_LOCK_CONTROL_REG_MASK (0x7F)
//--------------------------------------
typedef enum
{
	TJA1145_LK6C_SPI_WRITE_ACCESS_DISABLED_0X68_TO_0X6F	= 1,
	TJA1145_LK6C_SPI_WRITE_ACCESS_ENABLED_0X68_TO_0X6F	= 0
}TJA1145_Lock_Control_6_t;

#define TJA1145_LK6C_MASK   (0x40)   // bit [6]
#define TJA1145_LK6C_SHIFT  (6)
//--------------------------------------
typedef enum
{
	TJA1145_LK5C_SPI_WRITE_ACCESS_DISABLED_0X50_TO_0X5F	= 1,
	TJA1145_LK5C_SPI_WRITE_ACCESS_ENABLED_0X50_TO_0X5F	= 0
}TJA1145_Lock_Control_5_t;

#define TJA1145_LK5C_MASK   (0x20)   // bit [5]
#define TJA1145_LK5C_SHIFT  (5)
//--------------------------------------
typedef enum
{
	TJA1145_LK4C_SPI_WRITE_ACCESS_DISABLED_0X40_TO_0X4F	= 1,
	TJA1145_LK4C_SPI_WRITE_ACCESS_ENABLED_0X40_TO_0X4F	= 0
}TJA1145_Lock_Control_4_t;

#define TJA1145_LK4C_MASK   (0x10)   // bit [4]
#define TJA1145_LK4C_SHIFT  (4)
//--------------------------------------
typedef enum
{
	TJA1145_LK3C_SPI_WRITE_ACCESS_DISABLED_0X30_TO_0X3F	= 1,
	TJA1145_LK3C_SPI_WRITE_ACCESS_ENABLED_0X30_TO_0X3F	= 0
}TJA1145_Lock_Control_3_t;

#define TJA1145_LK3C_MASK   (0x08)   // bit [3]
#define TJA1145_LK3C_SHIFT  (3)
//--------------------------------------
typedef enum
{
	TJA1145_LK2C_SPI_WRITE_ACCESS_DISABLED_0X20_TO_0X2F	= 1,
	TJA1145_LK2C_SPI_WRITE_ACCESS_ENABLED_0X20_TO_0X2F	= 0
}TJA1145_Lock_Control_2_t;

#define TJA1145_LK2C_MASK   (0x04)   // bit [2]
#define TJA1145_LK2C_SHIFT  (2)
//--------------------------------------
typedef enum
{
	TJA1145_LK1C_SPI_WRITE_ACCESS_DISABLED_0X10_TO_0X1F	= 1,
	TJA1145_LK1C_SPI_WRITE_ACCESS_ENABLED_0X10_TO_0X1F	= 0
}TJA1145_Lock_Control_1_t;

#define TJA1145_LK1C_MASK   (0x02)   // bit [1]
#define TJA1145_LK1C_SHIFT  (1)
//--------------------------------------
typedef enum
{
	TJA1145_LK0C_SPI_WRITE_ACCESS_DISABLED_0X06_TO_0X09	= 1,
	TJA1145_LK0C_SPI_WRITE_ACCESS_ENABLED_0X06_TO_0X09	= 0
}TJA1145_Lock_Control_0_t;

#define TJA1145_LK0C_MASK   (0x01)   // bit [0]
#define TJA1145_LK0C_SHIFT  (0)
/* Main control register registers */

/* Transceiver Control registers */
//---------------------------------------------------
// register 0x20
//---------------------------------------------------
#define TJA1145_CAN_CONTROL_REG      (0x20)
#define TJA1145_CAN_CONTROL_REG_MASK (0x73)
//--------------------------------------
typedef enum
{
	TJA1145_CFDC_CAN_FD_TOLERANCE_ENABLED	= 1,
	TJA1145_CFDC_CAN_FD_TOLERANCE_DISABLED	= 0
}TJA1145_CAN_FD_tolerance_t;

#define TJA1145_CFDC_MASK   (0x40)   // bit [6]
#define TJA1145_CFDC_SHIFT  (6)
//--------------------------------------
typedef enum
{
	TJA1145_PNCOK_PARTIAL_NETWORK_CONFIGURATION_SUCCESSFUL	= 1,
	TJA1145_PNCOK_PARTIAL_NETWORK_CONFIGURATION_INVALID	= 0
}TJA1145_Partial_Network_Config_t;

#define TJA1145_PNCOK_MASK   (0x20)   // bit [5]
#define TJA1145_PNCOK_SHIFT  (5)
//--------------------------------------
typedef enum
{
	TJA1145_CPNC_CAN_SELECTIVE_WAKEUP_ENABLE	= 1,
	TJA1145_CPNC_CAN_SELECTIVE_WAKEUP_DISABLE	= 0
}TJA1145_CAN_Selective_WakeUp_t;

#define TJA1145_CPNC_MASK   (0x10)   // bit [4]
#define TJA1145_CPNC_SHIFT  (4)
//--------------------------------------
typedef enum
{
	TJA1145_CMC_OFFLINE_MODE	= 0,
	TJA1145_CMC_ACTIVE_WITH_VCC_UNDERVOLTAGE_DETECTION_ACTIVE	= 1,
	TJA1145_CMC_ACTIVE_WITH_VCC_UNDERVOLTAGE_DETECTION_OFF	= 2,
	TJA1145_CMC_LISTEN_ONLY_MODE	= 3
}TJA1145_CAN_Mode_Selection_t;

#define TJA1145_CMC_MASK   (0x03)   // bit [1:0]
#define TJA1145_CMC_SHIFT  (0)

//---------------------------------------------------
// register 0x22
//---------------------------------------------------
#define TJA1145_TRANSCEIVER_STATUS_REG      (0x22)
#define TJA1145_TRANSCEIVER_STATUS_REG_MASK (0xFB)
//--------------------------------------
typedef enum
{
	TJA1145_CTS_CAN_TRANSMITTER_READY_TO_TRANSMIT_DATA	= 1,
	TJA1145_CTS_CAN_TRANSMITTER_DISABLED	= 0
}TJA1145_CAN_Transmitter_Status_t;

#define TJA1145_CTS_MASK   (uint8)(0x80)   // bit [7]
#define TJA1145_CTS_SHIFT  (7)
//--------------------------------------
typedef enum
{
	TJA1145_CPNERR_PARTIAL_NETWORK_ERROR_DETECTED	= 1,
	TJA1145_CPNERR_NO_PARTIAL_NETWORK_ERROR	= 0
}TJA1145_Partial_Network_Error_t;

#define TJA1145_CPNERR_MASK   (uint8)(0x40)   // bit [6]
#define TJA1145_CPNERR_SHIFT  (6)
//--------------------------------------
typedef enum
{
	TJA1145_CPNS_PARTIAL_NETWORK_CONFIGURATION_OK	= 1,
	TJA1145_CPNS_PARTIAL_NETWORK_CONFIGURATION_ERROR	= 0
}TJA1145_Partial_Network_Config_Error_t;

#define TJA1145_CPNS_MASK   (0x20)   // bit [5]
#define TJA1145_CPNS_SHIFT  (5)
//--------------------------------------
typedef enum
{
	TJA1145_COSCS_OSCILLATOR_RUNNING_ON_TARGET_FREQ	= 1,
	TJA1145_COSCS_OSCILLATOR_NOT_RUNNING_ON_TARGET_FREQ	= 0
}TJA1145_Partial_Network_Osc_t;

#define TJA1145_COSCS_MASK   (0x10)   // bit [4]
#define TJA1145_COSCS_SHIFT  (4)
//--------------------------------------
typedef enum
{
	TJA1145_CBSS_CAN_BUS_INACTIVE	= 1,
	TJA1145_CBSS_CAN_BUS_ACTIVE	= 0
}TJA1145_CAN_Bus_Status_t;

#define TJA1145_CBSS_MASK   (0x08)   // bit [3]
#define TJA1145_CBSS_SHIFT  (3)
//--------------------------------------
typedef enum
{
	TJA1145_VCS_OUTPUT_VOLTAGE_ON_V1_IS_BELOW_THE_90_THRESHOLD	= 1,
	TJA1145_VCS_OUTPUT_VOLTAGE_ON_V1_IS_ABOVE_THE_90_THRESHOLD	= 0
}TJA1145_VCAN_Status_t;

#define TJA1145_VCS_MASK   (0x02)   // bit [1]
#define TJA1145_VCS_SHIFT  (1)
//--------------------------------------
typedef enum
{
	TJA1145_CFS_TIMEOUT_EVENT_DISABLED_CAN_TRANSMITTER	= 1,
	TJA1145_CFS_NO_TXD_TIMEOUT_EVENT	= 0
}TJA1145_Dominant_Timeout_Event_t;

#define TJA1145_CFS_MASK   (0x01)   // bit [0]
#define TJA1145_CFS_SHIFT  (0)

//---------------------------------------------------
// register 0x23
//---------------------------------------------------
#define TJA1145_TRANSCEIVER_EVENT_ENABLE_REG      (0x23)
#define TJA1145_TRANSCEIVER_EVENT_ENABLE_REG_MASK (0x13)
//--------------------------------------
typedef enum
{
	TJA1145_CBSE_CAN_BUS_SILENCE_DETECTION_ENABLED	= 1,
	TJA1145_CBSE_CAN_BUS_SILENCE_DETECTION_DISABLED	= 0
}TJA1145_CAN_Bus_Silence_Detect_t;

#define TJA1145_CBSE_MASK   (0x10)   // bit [4]
#define TJA1145_CBSE_SHIFT  (4)
//--------------------------------------
typedef enum
{
	TJA1145_CFE_CAN_FAILURE_DETECTION_ENABLE	= 1,
	TJA1145_CFE_CAN_FAILURE_DETECTION_DISABLE	= 0
}TJA1145_CAN_Failure_Detect_t;

#define TJA1145_CFE_MASK   (0x02)   // bit [1]
#define TJA1145_CFE_SHIFT  (1)
//--------------------------------------
typedef enum
{
	TJA1145_CWE_CAN_WAKEUP_DETECTION_ENABLE	= 1,
	TJA1145_CWE_CAN_WAKEUP_DETECTION_DISABLE	= 0
}TJA1145_CAN_WakeUp_Detect_t;

#define TJA1145_CWE_MASK   (0x01)   // bit [0]
#define TJA1145_CWE_SHIFT  (0)
/* Transceiver Control registers */


/* Partial Networking Configuration Registers */
//---------------------------------------------------
// register 0x26
//---------------------------------------------------
#define TJA1145_DATA_RATE_REG      (0x26)
#define TJA1145_DATA_RATE_REG_MASK (0x07)
//--------------------------------------
typedef enum
{
	TJA1145_CDR_50_KBIT_PER_S	= 	0,
	TJA1145_CDR_100_KBIT_PER_S	= 1,
	TJA1145_CDR_125_KBIT_PER_S	= 2,
	TJA1145_CDR_250_KBIT_PER_S	= 3,
	TJA1145_CDR_500_KBIT_PER_S	= 5,
	TJA1145_CDR_1000_KBIT_PER_S	= 7
}TJA1145_CAN_Data_Rate_t;

#define TJA1145_CDR_MASK   (0x07)   // bit [2:0]
#define TJA1145_CDR_SHIFT  (0)

//---------------------------------------------------
// register 0x27
//---------------------------------------------------
#define TJA1145_CAN_IDENTIFIER_0_REG      (0x27)
#define TJA1145_CAN_IDENTIFIER_0_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145_CAN_ID0700_t;

#define TJA1145_ID0700_MASK   (0xFF)   // bit [7:0]
#define TJA1145_ID0700_SHIFT  (0)

//---------------------------------------------------
// register 0x28
//---------------------------------------------------
#define TJA1145_CAN_IDENTIFIER_1_REG      (0x28)
#define TJA1145_CAN_IDENTIFIER_1_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145_CAN_ID1508_t;

#define TJA1145_ID1508_MASK   (0xFF)   // bit [7:0]
#define TJA1145_ID1508_SHIFT  (0)

//---------------------------------------------------
// register 0x29
//---------------------------------------------------
#define TJA1145_CAN_IDENTIFIER_2_REG      (0x29)
#define TJA1145_CAN_IDENTIFIER_2_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145_CAN_ID2318_t;

#define TJA1145_ID50_MASK   (0xFC)   // bit [7:2]
#define TJA1145_ID50_SHIFT  (2)
//--------------------------------------
typedef unsigned char TJA1145_CAN_ID1716_t;

#define TJA1145_ID1716_MASK   (0x03)   // bit [1:0]
#define TJA1145_ID1716_SHIFT  (0)

//---------------------------------------------------
// register 0x2A
//---------------------------------------------------
#define TJA1145_CAN_IDENTIFIER_3_REG      (0x2A)
#define TJA1145_CAN_IDENTIFIER_3_REG_MASK (0x1F)
//--------------------------------------
typedef unsigned char TJA1145_CAN_ID2824_t;

#define TJA1145_ID106_MASK   (0x1F)   // bit [4:0]
#define TJA1145_ID106_SHIFT  (0)

//---------------------------------------------------
// register 0x2B
//---------------------------------------------------
#define TJA1145_CAN_MASK_0_REG      (0x2B)
#define TJA1145_CAN_MASK_0_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145_CAN_M0700_t;

#define TJA1145_M0700_MASK   (0xFF)   // bit [7:0]
#define TJA1145_M0700_SHIFT  (0)

//---------------------------------------------------
// register 0x2C
//---------------------------------------------------
#define TJA1145_CAN_MASK_1_REG      (0x2C)
#define TJA1145_CAN_MASK_1_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145_CAN_M1508_t;

#define TJA1145_M1508_MASK   (0xFF)   // bit [7:0]
#define TJA1145_M1508_SHIFT  (0)

//---------------------------------------------------
// register 0x2D
//---------------------------------------------------
#define TJA1145_CAN_MASK_2_REG      (0x2D)
#define TJA1145_CAN_MASK_2_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145_CAN_M2318_t;

#define TJA1145_M2318_MASK   (0xFC)   // bit [7:2]
#define TJA1145_M2318_SHIFT  (2)
//--------------------------------------
typedef unsigned char TJA1145_CAN_M1716_t;

#define TJA1145_M1716_MASK   (0x03)   // bit [1:0]
#define TJA1145_M1716_SHIFT  (0)

//---------------------------------------------------
// register 0x2E
//---------------------------------------------------
#define TJA1145_CAN_MASK_3_REG      (0x2E)
#define TJA1145_CAN_MASK_3_REG_MASK (0x1F)
//--------------------------------------
typedef unsigned char TJA1145_CAN_M2824_t;

#define TJA1145_M2824_MASK   (0x1F)   // bit [4:0]
#define TJA1145_M2824_SHIFT  (0)

//---------------------------------------------------
// register 0x2F
//---------------------------------------------------
#define TJA1145_FRAME_CONTROL_REG      (0x2F)
#define TJA1145_FRAME_CONTROL_REG_MASK (0xCF)
//--------------------------------------
typedef enum
{
	TJA1145_IDE_EXTENDED_FRAME_FORMAT_29_BIT	= 1,
	TJA1145_IDE_STANDARD_FRAME_FORMAT_11_BIT	= 0
}TJA1145_Identifier_Format_t;

#define TJA1145_IDE_MASK   (0x80)   // bit [7]
#define TJA1145_IDE_SHIFT  (7)
//--------------------------------------
typedef enum
{
	TJA1145_PNDM_DATA_LENGTH_CODE_AND_DATA_FIELD_ARE_EVALUATED_AT_WAKE_UP	= 1,
	TJA1145_PNDM_DATA_LENGTH_CODE_AND_DATA_FIELD_ARE_DO_NOT_CARE_FOR_WAKE_UP	= 0
}TJA1145_Partial_Network_Data_Mask_t;

#define TJA1145_PNDM_MASK   (0x40)   // bit [6]
#define TJA1145_PNDM_SHIFT  (6)
//--------------------------------------
typedef enum
{
	TJA1145_DLC_EXPECTED_CAN_FRAME_BYTES_0	= 0,
	TJA1145_DLC_EXPECTED_CAN_FRAME_BYTES_1	= 1,
	TJA1145_DLC_EXPECTED_CAN_FRAME_BYTES_2	= 2,
	TJA1145_DLC_EXPECTED_CAN_FRAME_BYTES_3	= 3,
	TJA1145_DLC_EXPECTED_CAN_FRAME_BYTES_4	= 4,
	TJA1145_DLC_EXPECTED_CAN_FRAME_BYTES_5	= 5,
	TJA1145_DLC_EXPECTED_CAN_FRAME_BYTES_6	= 6,
	TJA1145_DLC_EXPECTED_CAN_FRAME_BYTES_7	= 7,
	TJA1145_DLC_EXPECTED_CAN_FRAME_BYTES_8	= 8
}TJA1145_CAN_Data_Length_t;

#define TJA1145_DLC_MASK   (0x0F)   // bit [3:0]
#define TJA1145_DLC_SHIFT  (0)

//---------------------------------------------------
// register 0x68
//---------------------------------------------------
#define TJA1145FD_DATA_MASK_0_REG      (0x68)
#define TJA1145FD_DATA_MASK_0_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145FD_Data_Mask_0_Config_t;

#define TJA1145FD_DM0_MASK   (0xFF)   // bit [7:0]
#define TJA1145FD_DM0_SHIFT  (0)

//---------------------------------------------------
// register 0x69
//---------------------------------------------------
#define TJA1145FD_DATA_MASK_1_REG      (0x69)
#define TJA1145FD_DATA_MASK_1_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145FD_Data_Mask_1_Config_t;

#define TJA1145FD_DM1_MASK   (0xFF)   // bit [7:0]
#define TJA1145FD_DM1_SHIFT  (0)

//---------------------------------------------------
// register 0x6A
//---------------------------------------------------
#define TJA1145FD_DATA_MASK_2_REG      (0x6A)
#define TJA1145FD_DATA_MASK_2_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145FD_Data_Mask_2_Config_t;

#define TJA1145FD_DM2_MASK   (0xFF)   // bit [7:0]
#define TJA1145FD_DM2_SHIFT  (0)

//---------------------------------------------------
// register 0x6B
//---------------------------------------------------
#define TJA1145FD_DATA_MASK_3_REG      (0x6B)
#define TJA1145FD_DATA_MASK_3_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145FD_Data_Mask_3_Config_t;

#define TJA1145FD_DM3_MASK   (0xFF)   // bit [7:0]
#define TJA1145FD_DM3_SHIFT  (0)

//---------------------------------------------------
// register 0x6C
//---------------------------------------------------
#define TJA1145FD_DATA_MASK_4_REG      (0x6C)
#define TJA1145FD_DATA_MASK_4_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145FD_Data_Mask_4_Config_t;

#define TJA1145FD_DM4_MASK   (0xFF)   // bit [7:0]
#define TJA1145FD_DM4_SHIFT  (0)

//---------------------------------------------------
// register 0x6D
//---------------------------------------------------
#define TJA1145FD_DATA_MASK_5_REG      (0x6D)
#define TJA1145FD_DATA_MASK_5_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145FD_Data_Mask_5_Config_t;

#define TJA1145FD_DM5_MASK   (0xFF)   // bit [7:0]
#define TJA1145FD_DM5_SHIFT  (0)

//---------------------------------------------------
// register 0x6E
//---------------------------------------------------
#define TJA1145FD_DATA_MASK_6_REG      (0x6E)
#define TJA1145FD_DATA_MASK_6_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145FD_Data_Mask_6_Config_t;

#define TJA1145FD_DM6_MASK   (0xFF)   // bit [7:0]
#define TJA1145FD_DM6_SHIFT  (0)

//---------------------------------------------------
// register 0x6F
//---------------------------------------------------
#define TJA1145FD_DATA_MASK_7_REG      (0x6F)
#define TJA1145FD_DATA_MASK_7_REG_MASK (0xFF)
//--------------------------------------
typedef unsigned char TJA1145FD_Data_Mask_7_Config_t;

#define TJA1145FD_DM7_MASK   (0xFF)   // bit [7:0]
#define TJA1145FD_DM7_SHIFT  (0)
/* Partial Networking Configuration Registers */

/* WAKE Pin registers */
//---------------------------------------------------
// register 0x4B
//---------------------------------------------------
#define TJA1145_WAKE_STATUS_REG      (0x4B)
#define TJA1145_WAKE_STATUS_REG_MASK (0x02)
//--------------------------------------
typedef enum
{
	TJA1145_WPVS_VOLTAGE_ABOVE_SWITCHING_THRESHOLD	= 1,
	TJA1145_WPVS_VOLTAGE_BELOW_SWITCHING_THRESHOLD	= 0
}TJA1145_Wake_Pin_Status_t;

#define TJA1145_WPVS_MASK   (0x02)   // bit [1]
#define TJA1145_WPVS_SHIFT  (1)

//---------------------------------------------------
// register 0x4C
//---------------------------------------------------
#define TJA1145_WAKE_PIN_ENABLE_REG      (0x4C)
#define TJA1145_WAKE_PIN_ENABLE_REG_MASK (0x03)
//--------------------------------------
typedef enum
{
	TJA1145_WPRE_WAKEPIN_RISING_EDGE_DETECT_ENABLE	= 1,
	TJA1145_WPRE_WAKEPIN_RISING_EDGE_DETECT_DISABLE	= 0
}TJA1145_Wake_Pin_Rising_Edge_Detect_t;

#define TJA1145_WPRE_MASK   (0x02)   // bit [1]
#define TJA1145_WPRE_SHIFT  (1)
//--------------------------------------
typedef enum
{
	TJA1145_WPFE_WAKEPIN_FALLING_EDGE_DETECT_ENABLE	= 1,
	TJA1145_WPFE_WAKEPIN_FALLING_EDGE_DETECT_DISABLE	= 0
}TJA1145_Wake_Pin_Falling_Edge_Detect_t;

#define TJA1145_WPFE_MASK   (0x01)   // bit [0]
#define TJA1145_WPFE_SHIFT  (0)
/* WAKE Pin registers */

/* Event capture registers */
//---------------------------------------------------
// register 0x60
//---------------------------------------------------
#define TJA1145_GLOBAL_EVENT_STATUS_REG      (0x60)
#define TJA1145_GLOBAL_EVENT_STATUS_REG_MASK (0x0D)
//--------------------------------------
typedef enum
{
	TJA1145_WPE_WAKE_PIN_EVENT_PENDING	= 1,
	TJA1145_WPE_NO_WAKE_PIN_EVENT	= 0
}TJA1145_Wake_Pin_Event_t;

#define TJA1145_WPE_MASK   (uint8)(0x08)   // bit [3]
#define TJA1145_WPE_SHIFT  (3)
//--------------------------------------
typedef enum
{
	TJA1145_TRXE_TRANSCEIVER_EVENT_PENDING	= 1,
	TJA1145_TRXE_NO_TRANSCEIVER_EVENT	= 0
}TJA1145_Transceiver_Event_t;

#define TJA1145_TRXE_MASK   (uint8)(0x04)   // bit [2]
#define TJA1145_TRXE_SHIFT  (2)
//--------------------------------------
typedef enum
{
	TJA1145_SYSE_SYSTEM_EVENT_PENDING	= 1,
	TJA1145_SYSE_NO_SYSTEM_EVENT	= 0
}TJA1145_System_Event_t;

#define TJA1145_SYSE_MASK   (uint8)(0x01)   // bit [0]
#define TJA1145_SYSE_SHIFT  (0)

//---------------------------------------------------
// register 0x61
//---------------------------------------------------
#define TJA1145_SYSTEM_EVENT_STATUS_REG      (0x61)
#define TJA1145_SYSTEM_EVENT_STATUS_REG_MASK (0x16)
//--------------------------------------
typedef enum
{
	TJA1145_PO_OFF_MODE_LEFT	= 1,
	TJA1145_PO_NO_POWER_ON	= 0
}TJA1145_Power_On_t;

#define TJA1145_PO_MASK   (uint8)(0x10)   // bit [4]
#define TJA1145_PO_SHIFT  (4)
//--------------------------------------
typedef enum
{
	TJA1145_OTW_TEMPERATURE_EXCEEDS_WARNING_LEVEL	= 1,
	TJA1145_OTW_NO_OVER_TEMPERATURE	= 0
}TJA1145_Over_Temperature_Warning_t;

#define TJA1145_OTW_MASK   (uint8)(0x04)   // bit [2]
#define TJA1145_OTW_SHIFT  (2)
//--------------------------------------
typedef enum
{
	TJA1145_SPIF_SPI_FAILURE_DETECTED	= 1,
	TJA1145_SPIF_NO_SPI_FAILURE	= 0
}TJA1145_SPI_Failure_t;

#define TJA1145_SPIF_MASK   (uint8)(0x02)   // bit [1]
#define TJA1145_SPIF_SHIFT  (1)

//---------------------------------------------------
// register 0x63
//---------------------------------------------------
#define TJA1145_TRANSCEIVER_EVENT_STATUS_REG      (0x63)
#define TJA1145_TRANSCEIVER_EVENT_STATUS_REG_MASK (0x33)
//--------------------------------------
typedef enum
{
	TJA1145_PNFDE_PARTIAL_NETWORK_FRAME_ERROR_DETECTED	= 1,
	TJA1145_PNFDE_NO_PARTIAL_NETWORK_FRAME_ERROR	= 0
}TJA1145_Partial_Network_Frame_Detect_t;

#define TJA1145_PNFDE_MASK   (uint8)(0x20)   // bit [5]
#define TJA1145_PNFDE_SHIFT  (5)
//--------------------------------------
typedef enum
{
	TJA1145_CBS_NO_CAN_BUS_ACTIVITY	= 1,
	TJA1145_CBS_CAN_BUS_ACTIVE	= 0
}TJA1145_CAN_Bus_Active_t;

#define TJA1145_CBS_MASK   (uint8)(0x10)   // bit [4]
#define TJA1145_CBS_SHIFT  (4)
//--------------------------------------
typedef enum
{
	TJA1145_CF_CAN_FAILURE_DETECTED	= 1,
	TJA1145_CF_NO_CAN_FAILURE	= 0
}TJA1145_CAN_Failure_t;

#define TJA1145_CF_MASK   (uint8)(0x02)   // bit [1]
#define TJA1145_CF_SHIFT  (1)
//--------------------------------------
typedef enum
{
	TJA1145_CW_CAN_WAKEUP_EVENT	= 1,
	TJA1145_CW_NO_CAN_WAKEUP	= 0
}TJA1145_CAN_WakeUp_t;

#define TJA1145_CW_MASK   (uint8)(0x01)   // bit [0]
#define TJA1145_CW_SHIFT  (0)

//---------------------------------------------------
// register 0x64
//---------------------------------------------------
#define TJA1145_WAKE_PIN_EVENT_REG      (0x64)
#define TJA1145_WAKE_PIN_EVENT_REG_MASK (0x03)
//--------------------------------------
typedef enum
{
	TJA1145_WPR_WAKEPIN_RISING_EDGE_DETECTED	= 1,
	TJA1145_WPR_NO_WAKEPIN_RISING_EDGE			= 0
}TJA1145_Rising_Wake_Pin_Event_t;

#define TJA1145_WPR_MASK   (uint8)(0x02)   // bit [1]
#define TJA1145_WPR_SHIFT  (1)
//--------------------------------------
typedef enum
{
	TJA1145_WPF_WAKEPIN_FALLING_EDGE_DETECTED	= 1,
	TJA1145_WPF_NO_WAKEPIN_FALLING_EDGE	= 0
}TJA1145_Falling_Wake_Pin_Event_t;

#define TJA1145_WPF_MASK   (uint8)(0x01)   // bit [0]
#define TJA1145_WPF_SHIFT  (0)
/* Event capture registers */


/* Identification Register */
//---------------------------------------------------
// register 0x7E
//---------------------------------------------------
#define TJA1145_IDENTIFICATION_REG      (0x7E)
#define TJA1145_IDENTIFICATION_REG_MASK (0xFF)
//--------------------------------------
typedef enum
{
	TJA1145_IDS_DEVICE_ID_Error			= 0xFFU,
	TJA1145_IDS_DEVICE_ID_TJA1145 		= 0x70U,
	TJA1145_IDS_DEVICE_ID_TJA1145FD		= 0x74U,
}TJA1145_Device_ID_t;

#define TJA1145_IDS_MASK   (0xFF)   // bit [7:0]
#define TJA1145_IDS_SHIFT  (0)
/* Identification Register */

#endif

