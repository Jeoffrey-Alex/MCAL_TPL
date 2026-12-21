/**
*   @file           PMIC.h
*   @implements     PMIC.h_Artifact
*   @version        1.0.0
*
*   @brief          PMIC - PMIC module API header.
*   @details        PMIC module API header.
*
*   @addtogroup     PMIC_MODULE
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           :
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef PMIC_H
#define PMIC_H

#include "Std_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*===============================================================================================
                                     FUNCTION PROTOTYPES
===============================================================================================*/
#define PMIC_START_SEC_CODE
/*
* @violates @ref PMIC_H_REF_1 precautions to prevent the contents
*        of a header file being included twice
*/
#include "PMIC_MemMap.h"


/*MPQ4232 Register Addr */
#define CMD_OPEARTION_REG                       ((uint8)0x01U)
#define CMD_CLEAR_FAULTS_REG                    ((uint8)0x03U)
#define CMD_VOUT_COMMAND_REG                    ((uint8)0x21U)
#define CMD_STATUS_WORD_REG                     ((uint8)0x79U)
#define CMD_STATUS_TEMPERATURE_REG              ((uint8)0x7DU)
#define CMD_MFR_CTRL1_REG                       ((uint8)0xD0U)
#define CMD_MFR_CURRENT_LIMIT_REG               ((uint8)0xD1U)
#define CMD_MFR_CTRL2_REG                       ((uint8)0xD2U)
#define CMD_MFR_CTRL3_REG                       ((uint8)0xD3U)
#define CMD_MFR_CTRL4_REG                       ((uint8)0xD4U)
#define CMD_MFR_STATUS_MASK_REG                 ((uint8)0xD8U)
#define CMD_MFR_OTP_CONFIGURATION_CODE          ((uint8)0xD9U)
#define CMD_MFR_OTP_REVISION_NUMBER             ((uint8)0xDAU)

/*MPQ4232 Register Descripton */

/*CMD_OPEARTION_REG */
#define OPEARTION_REG_OPERATION_EN_MASK             (uint8)0x80U /* bit 7: 0 the output is off, 1 the output is on*/

/*VOUT_COMMAND REG*/
#define VOUT_COMMAND_REG_VOUT_MASK                  (uint16)0xFFFFU

/* STATUS_WORD_REG (16-bit combined from two bytes) */
#define STATUS_LOW_REG_VOUT_OV_FAULT_MASK           (uint8)0x20U  /* bit5: Output over-voltage fault occurred */
#define STATUS_LOW_REG_IOUT_OC_FAULT_MASK           (uint8)0x10U  /* bit4: Output over-current fault (CC/peak limit or low hiccup mode) */
#define STATUS_LOW_REG_VIN_OV_FAULT_MASK            (uint8)0x08U  /* bit3: Input over-voltage fault occurred */
#define STATUS_LOW_REG_TEMPERATURE_MASK             (uint8)0x04U  /* bit2: Temperature fault/warning occurred */
#define STATUS_LOW_REG_VOUT_UV_FAULT_MASK           (uint8)0x02U  /* bit1:  Output under-voltage fault (VOUT<40% & <2.97V) */

#define STATUS_HIGH_REG_VOUT_STATUS_MASK            (uint8)0x80U  /* bit15:  Output voltage fault/warning */
#define STATUS_HIGH_REG_IOUT_STATUS_MASK            (uint8)0x40U  /* bit14:  Output current fault (CC/peak limit or hiccup mode) */
#define STATUS_HIGH_REG_OC_EXIT_MASK                (uint8)0x10U  /* bit12:  CC current limit exit (transition to non-CC mode) */
#define STATUS_HIGH_REG_PG_STATUS_MASK              (uint8)0x08U  /* bit11:  Power good status (1=abnormal, 0=normal) */

/* STATUS_TEMPERATURE */
#define STATUS_TEMPERATURE_OT_FAULT_MASK                (uint8)0x80U  /* D7: OT_FAULT */
#define STATUS_TEMPERATURE_OT_WARNING_MASK              (uint8)0x40U  /* D6: OT_WARNING */

/* MFR_CTRL1 */
#define MFR_CTRL1_DITHER_EN_MASK                        (uint8)0x80U  /* D7: Dither Enable */
#define MFR_CTRL1_FREQ_MASK                             (uint8)0x60U  /* D6:D5: FREQ */
#define MFR_CTRL1_PWM_PFM_MODE_MASK                     (uint8)0x18U  /* D4:D3: PWM/PFM Mode */
#define MFR_CTRL1_OVP_EN_MASK                           (uint8)0x04U  /* D2: Output Overvoltage Protection Enable */
#define MFR_CTRL1_DISCHARGE_EN_MASK                     (uint8)0x02U  /* D1: Output Discharge Enable */
#define MFR_CTRL1_RSENS_MASK                            (uint8)0x01U  /* D0: Current Sense Resistor Select */

#define MFR_CTRL1_FREQ_DEFAULT                          (uint8)0x20U
#define MFR_CTRL1_PWM_PFM_MODE_DEFAULT                  (uint8)0x08U

/* MFR_CURRENT_LIMIT */
#define MFR_CURRENT_LIMIT_LDC_DISABLE_MASK                  (uint8)0x80U  /* D7: LDC Disable */
#define MFR_CURRENT_LIMIT_CONSTANT_CURRENT_LIMIT_MASK       (uint8)0x7FU  /* D6:D0: Constant Current Limit (0.5A-6.35A/50mA STEP) */

/* MFR_CTRL2 */
#define MFR_CTRL2_LINE_DROP_COMPENSATION_MASK               (uint8)0x03U  /* D1:D0: Line Drop Compensation */

/* MFR_CTRL3 */
#define MFR_CTRL3_SWITCHING_CURRENT_LIMIT_MASK              (uint8)0xC0U  /* D7:D6 Switching Current Limit */
#define MFR_CTRL3_CC_A_DJ_MASK                              (uint8)0x20U  /* D5: Switching Current Control A DJ */
#define MFR_CTRL3_SLEW_RATE_RISE_MASK                       (uint8)0x18U  /* D4:D3 Slew Rate Rise */
#define MFR_CTRL3_SLEW_RATE_FALL_MASK                       (uint8)0x06U  /* D2:D1 Slew Rate Fall */
#define MFR_CTRL3_FREQ_MODE_MASK                            (uint8)0x01U  /* D0: FREQ MODE */

/* MFR_CTRL4 */
#define MFR_CTRL4_CC_BLANK_TIMER_MASK     (uint8)0xC0U  /* D7:D6: CC Blank Timer */
#define MFR_CTRL4_HICCU_P_EN_MASK         (uint8)0x20U  /* D5: HICCU Power Enable */
#define MFR_CTRL4_I2C_ADDRESS_MASK        (uint8)0x1FU  /* D4:D0: I2C Address (A5-A1) */

/* MFR_STATUS_MASK */
#define MFR_STATUS_MASK_MASK              (uint8)0xFFU  /* D7:D0: Mask the ALT# pin indication when fault or event happens */

/* MFR_OTP_CONFIGURATION_CODE */
#define MFR_OTP_CONFIGURATION_CODE_MASK   (uint8)0xFFU  /* D7:D0: OTP configuration code, defined by MPS */

/* MFR_OTP_REVISION_NUMBER */
#define MFR_OTP_REVISION_NUMBER_MASK      (uint8)0xFFU  /* D7:D0: OTP software revision number, defined by MPS */


typedef struct Pmic_ConfigType
{
    uint8 u8I2C_Channel;
    uint8 u8SlaveAddr;
    uint16 default_vout_mv;
} PMIC_ConfigType;

typedef enum
{
    PMIC_SHUTDOWN = 0,
    PMIC_STANDBY,
    PMIC_V5V_SHUTDOWN,
    PMIC_POWER_ON
}PMIC_STATE_TYPE;


#define    PMIC_STATUS_PG               (uint8)0x00U
#define    PMIC_STATUS_E_VOUT_UV        (uint8)0x01U
#define    PMIC_STATUS_E_TEMP           (uint8)0x02U
#define    PMIC_STATUS_E_IOUT_OC        (uint8)0x04U
#define    PMIC_STATUS_E_VOUT_OV        (uint8)0x08U
#define    PMIC_STATUS_E_VIN_OV         (uint8)0x10U
#define    PMIC_STATUS_E_PG             (uint8)0x20U


#define PMIC_INIT_E_VOUT_OUTRANGE    (uint8)0x13U

Std_ReturnType PMIC_Init(const PMIC_ConfigType * pConfigSet);
Std_ReturnType PMIC_Vout_Set(uint8 I2c_Channel,uint8 SlaveAddr,uint16 VoutVal);
Std_ReturnType PMIC_Status_Read(PMIC_ConfigType * pConfigSet);
void PMIC_Fault_Clear(const PMIC_ConfigType * pConfigSet);
/*===============================================================================================*/

#define PMIC_STOP_SEC_CODE
/*
* @violates @ref PMIC_H_REF_1 precautions to prevent the contents
*        of a header file being included twice
*/
#include "PMIC_MemMap.h"


#ifdef __cplusplus
}
#endif

#endif /* PMIC_H */
