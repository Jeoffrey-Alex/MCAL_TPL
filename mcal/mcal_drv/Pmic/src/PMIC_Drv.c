#include "Pmic_Cfg.h"
#include "PMIC_Drv.h"
#include "I2C.h"
#include "Std_Types.h"

#ifdef __cplusplus
extern "C" {
#endif
#define PMIC_START_SEC_CODE
/*
* @violates @ref PMIC_H_REF_1 precautions to prevent the contents
*        of a header file being included twice
*/
#include "PMIC_MemMap.h"

Std_ReturnType PMIC_Vout_Set(uint8 I2c_Channel,uint8 SlaveAddr,uint16 VoutVal)
{
    Std_ReturnType retVal =E_NOT_OK;
    if((VoutVal < 1000U) || (VoutVal > 21470U))
    {
        return PMIC_INIT_E_VOUT_OUTRANGE;
    }
    uint32 vout_command =  ((uint32)VoutVal * 1024U + 500U) / 1000U;
    uint8 vout_command_data[3] = {CMD_VOUT_COMMAND_REG,(uint8)(vout_command >> 8U),(uint8)(vout_command & (uint8)0xFF)};
    retVal = I2c_Write(I2c_Channel,SlaveAddr,&vout_command_data[0],3U,NULL_PTR);

    return retVal;
}

Std_ReturnType PMIC_Init(const PMIC_ConfigType * pConfigSet)
{
    Std_ReturnType retVal =E_NOT_OK;
    uint16 vout_cmd_temp =0x0U;
    uint8 slave_addr = pConfigSet->u8SlaveAddr;

    uint8 cmd_operation_data[2] = {CMD_OPEARTION_REG,OPEARTION_REG_OPERATION_EN_MASK};

    vout_cmd_temp = pConfigSet->default_vout_mv;
    retVal |= PMIC_Vout_Set(pConfigSet->u8I2C_Channel,slave_addr,vout_cmd_temp);

    #if (PMIC_CURRENT_LIMIT == STD_ON)
    uint8 current_limit_data[2] = {CMD_MFR_CURRENT_LIMIT_REG,pConfigSet->CurrentLimitVal};

    retVal |= I2c_Write(pConfigSet->u8I2C_Channel,slave_addr,&current_limit_data[0],2U,NULL_PTR);
    #endif
    // output en
    retVal |= I2c_Write(pConfigSet->u8I2C_Channel,slave_addr,&cmd_operation_data[0],2U,NULL_PTR);

    return retVal;
}

Std_ReturnType PMIC_Status_Read(PMIC_ConfigType * pConfigSet)
{
    Std_ReturnType PMIC_Pwr_Status = PMIC_STATUS_PG;

    #ifdef PMIC_MPQ4232_USED
    const uint8 slave_addr = pConfigSet->u8SlaveAddr;
    uint8 status_data[2] = {0};
    uint8 status_word_cmd = CMD_STATUS_WORD_REG;
    (void)I2c_Read(pConfigSet->u8I2C_Channel,slave_addr,&status_word_cmd,1,status_data,2U,NULL_PTR);
    status_data[0] &= STATUS_LOW_REG_VOUT_OV_FAULT_MASK;
    status_data[1] &= STATUS_HIGH_REG_VOUT_STATUS_MASK;
    if((status_data[0] != 0U ) || (status_data[1] != 0U))
    {
        PMIC_Pwr_Status = PMIC_STATUS_E_VOUT_OV; //PRQA S 2982
    }
    status_data[0] &= STATUS_LOW_REG_IOUT_OC_FAULT_MASK;
    status_data[1] &= STATUS_HIGH_REG_IOUT_STATUS_MASK;
    /*PRQA S 2996 ++ */ /*PRQA S 2992 ++ */
    if((status_data[0] != 0U) || (status_data[1] != 0U))
    {
        PMIC_Pwr_Status |= PMIC_STATUS_E_IOUT_OC;
    }

    if((status_data[0] &= STATUS_LOW_REG_VOUT_UV_FAULT_MASK) != 0U)
    {
        PMIC_Pwr_Status |= PMIC_STATUS_E_VOUT_UV;
    }

    if((status_data[1] &= STATUS_HIGH_REG_PG_STATUS_MASK) != 0U)
    {
        PMIC_Pwr_Status |= PMIC_STATUS_E_PG;
    }
    else
    {
        PMIC_Pwr_Status = PMIC_STATUS_PG;
    }
    /*PRQA S 2996 -- */ /*PRQA S 2992 -- */
    #endif
    return PMIC_Pwr_Status;
}


void PMIC_Fault_Clear(const PMIC_ConfigType * pConfigSet)
{
    #ifdef PMIC_MPQ4232_USED
    uint8 slave_addr = pConfigSet->u8SlaveAddr;
    uint8 clear_fault_data[2] = {CMD_CLEAR_FAULTS_REG,0xFF};

    (void)I2c_Write(pConfigSet->u8I2C_Channel,slave_addr,&clear_fault_data[0],2,NULL_PTR);


    #endif
}

#define PMIC_STOP_SEC_CODE
/*
* @violates @ref PMIC_H_REF_1 precautions to prevent the contents
*        of a header file being included twice
*/
#include "PMIC_MemMap.h"


#ifdef __cplusplus
}
#endif