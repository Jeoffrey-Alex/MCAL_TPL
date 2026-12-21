#include "I2C_Demo.h"
#include "I2C.h"
#include "I2C_Cfg.h"
#include "I2C_DW.h"
#include "Irq.h"
#include "McalLib.h"
#include "PMIC_Drv.h"
#include "Pmic_Cfg.h"

#ifdef I2C_DEBUG
static uint8 transfer_done_state = 0U;
#endif

void I2C_2_transfer_Done(void* pPara)
{
    uint8 state = *((uint8*)pPara);
    #ifdef I2C_DEBUG
    transfer_done_state = state;
    #endif
    (void)state;
}

void I2C_Demo(void)
{
    #ifdef AXERA_I2C_2
    Irq_Request(IRQ_NUM_SAFETY_I2C_M_2, I2C_Isr_2);
    Irq_Enable(IRQ_NUM_SAFETY_I2C_M_2);
    #endif

    #ifdef AXERA_I2C_3
    Irq_Request(IRQ_NUM_SAFETY_I2C_M_3, I2C_Isr_3);
    Irq_Enable(IRQ_NUM_SAFETY_I2C_M_3);
    #endif

    #ifdef AXERA_I2C_10
    Irq_Request(IRQ_NUM_SAFETY_I2C_M_10, I2C_Isr_10);
    Irq_Enable(IRQ_NUM_SAFETY_I2C_M_10);
    #endif

    static uint8 OTP_VER_4232 = 0U;
    uint8 mpq4232_otp_reg = MPQ4232_OTP_VER_REG;
    uint8 RetVal=0U;

    I2c_Init(&I2c_ChannelConfig[0]);

    // read MPQ4232 ID use interrupt mode
    for(uint8 i = 0U; i < 3U; i++)
    {
        RetVal += I2c_Read(AXERA_I2C_2,MPQ4232_ADDR,&mpq4232_otp_reg,1,&OTP_VER_4232,1,NULL_PTR);
    }

    #ifdef I2C_DEBUG
    printf(" MPQ4232 OTP VERION: %x, transfer_done_state: %d\r\n",OTP_VER_4232,transfer_done_state);
    #endif

    if((OTP_VER_4232 == 0x11U) && RetVal == 0U)
    {
        printf("M57TEST-SAFETY-I2C-0001 Test %s\n","Success");
    }
    else
    {
        printf("M57TEST-SAFETY-I2C-0001 Test %s\n","Fail");
    }
    #if (I2C_POLL_MODE_TEST == STD_ON)
    //Clear MPQ4232 Fault use poll mode

    uint8 MPQ4232_Fault_clr[2] = {MPQ4232_CLR_FAULT_REG, 0xFF};
    RetVal = 0U;
    for(uint8 i = 0U; i < 3U; i++)
    {
        RetVal += I2C_Mainfunction_Write(AXERA_I2C_2,MPQ4232_ADDR,MPQ4232_Fault_clr,2,NULL_PTR);
    }

    if(RetVal == 0U)
    {
        printf("M57TEST-SAFETY-I2C-0002 Test %s\n","Success");
    }
    else
    {
        printf("M57TEST-SAFETY-I2C-0002 Test %s\n","Fail");
    }

    // read MPQ4232 vout reg use poll mode
    static uint8 MPQ4232_vout[2] = {0U,0U};
    uint8 mpq4232_vout_reg = MPQ4232_VOUT_COMMAND;
    RetVal = 0U;
    for(uint8 i = 0U; i < 3U; i++)
    {
        RetVal += I2C_Mainfunction_Read(AXERA_I2C_2,MPQ4232_ADDR,&mpq4232_vout_reg,1,&MPQ4232_vout[0],2,NULL_PTR);
    }

    #ifdef I2C_DEBUG
    printf(" MPQ4232 vout : %x, %x\r\n",MPQ4232_vout[0],MPQ4232_vout[1]);
    #endif

    if(RetVal == 0U)
    {
        printf("M57TEST-SAFETY-I2C-0003 Test %s\n","Success");
    }
    else
    {
        printf("M57TEST-SAFETY-I2C-0003 Test %s\n","Fail");
    }
    #endif

    #if (PMIC_MPQ4232_SERDES_12V_EN == STD_ON)
    PMIC_Fault_Clear(&PMIC_MPQ4232_Config);
    (void)PMIC_Init(&PMIC_MPQ4232_Config);
    #endif
    I2c_DeInit(&I2c_ChannelConfig[0]);

}
