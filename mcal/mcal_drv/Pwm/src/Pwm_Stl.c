#include "Ecm.h"
#include "Diag_Cfg.h"
#include "Diag.h"
#include "Pwm_Ftm.h"
#include "Pwm_Stl.h"
#include "StdRegMacros.h"
#include "Pwm_Ftm_Types.h"
#include "Reg_eSys_Ftm.h"
#include "Pwm_Cfg.h"
#include "McalLib.h"
/*===============================================================================================
*                            SOURCE FILE VERSION INFORMATION
===============================================================================================*/
/**
* @{
* @file         Pwm_Ftm.c
*/
#define PWM_STL_VENDOR_ID_C                     212
#define PWM_STL_MODULE_ID_C                     121
#define PWM_STL_AR_RELEASE_MAJOR_VERSION_C      4
#define PWM_STL_AR_RELEASE_MINOR_VERSION_C      4
#define PWM_STL_AR_RELEASE_REVISION_VERSION_C   0
#define PWM_STL_SW_MAJOR_VERSION_C              1
#define PWM_STL_SW_MINOR_VERSION_C              0
#define PWM_STL_SW_PATCH_VERSION_C              7
/**@}*/
/*===============================================================================================
*                                       FILE VERSION CHECKS
===============================================================================================*/
/* Check if source file and Pwm_Stl.h file are of the same Software version */
#if ((PWM_STL_SW_MAJOR_VERSION_C != PWM_STL_SW_MAJOR_VERSION) || \
     (PWM_STL_SW_MINOR_VERSION_C != PWM_STL_SW_MINOR_VERSION) || \
     (PWM_STL_SW_PATCH_VERSION_C != PWM_STL_SW_PATCH_VERSION))
    #error "Software Version Numbers of Pwm.c and Pwm_STL.h are different"
#endif

#define PWM_START_SEC_VAR_INIT_UNSPECIFIED
/* @violates @ref Can_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_c_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h */
#include "Pwm_MemMap.h"
/* PRQA S 2983,2985,1891,2991,2995 ++ */
#define PWM_STL_REG_ENTRY(offset, mask) \
    { \
        (uint32)(offset), \
        (uint32)(mask), \
        0x0, \
        TRUE \
    }

#define PWM_CHANNEL_STL_CONFIG(module, ch) \
    { \
        module, \
        ch##_INDEX, \
        (Pwm_Ftm_STL_REG_InfoType[]) { \
            PWM_STL_REG_ENTRY(TIMER_N_LOAD_CNT_REG_OFFSET_U32, TIMER_N_LOAD_CNT_MASK_U32), \
            PWM_STL_REG_ENTRY(TIMER_N_LOAD_CNT2_REG_OFFSET_U32, TIMER_N_LOAD_CNT2_MASK_U32) \
        }, \
        2,\
    }

Pwm_Ftm_STL_CHANNEL_InfoType pwm_stl_reg_cycle_read[] = {
    #if (PWM_1_USED == STD_ON)
    #ifdef PWM_1_CH_0_USED
    PWM_CHANNEL_STL_CONFIG(PWM_1, PWM_1_CH_0),
    #endif
    #ifdef PWM_1_CH_1_USED
    PWM_CHANNEL_STL_CONFIG(PWM_1, PWM_1_CH_1),
    #endif
    #ifdef PWM_1_CH_2_USED
    PWM_CHANNEL_STL_CONFIG(PWM_1, PWM_1_CH_2),
    #endif
    #ifdef PWM_1_CH_3_USED
    PWM_CHANNEL_STL_CONFIG(PWM_1, PWM_1_CH_3),
    #endif
    #ifdef PWM_1_CH_4_USED
    PWM_CHANNEL_STL_CONFIG(PWM_1, PWM_1_CH_4),
    #endif
    #ifdef PWM_1_CH_5_USED
    PWM_CHANNEL_STL_CONFIG(PWM_1, PWM_1_CH_5),
    #endif
    #ifdef PWM_1_CH_6_USED
    PWM_CHANNEL_STL_CONFIG(PWM_1, PWM_1_CH_6),
    #endif
    #ifdef PWM_1_CH_7_USED
    PWM_CHANNEL_STL_CONFIG(PWM_1, PWM_1_CH_7),
    #endif
    #endif

    #if (PWM_2_USED == STD_ON)
    #ifdef PWM_2_CH_0_USED
    PWM_CHANNEL_STL_CONFIG(PWM_2, PWM_2_CH_0),
    #endif
    #ifdef PWM_2_CH_1_USED
    PWM_CHANNEL_STL_CONFIG(PWM_2, PWM_2_CH_1),
    #endif
    #ifdef PWM_2_CH_2_USED
    PWM_CHANNEL_STL_CONFIG(PWM_2, PWM_2_CH_2),
    #endif
    #ifdef PWM_2_CH_3_USED
    PWM_CHANNEL_STL_CONFIG(PWM_2, PWM_2_CH_3),
    #endif
    #ifdef PWM_2_CH_4_USED
    PWM_CHANNEL_STL_CONFIG(PWM_2, PWM_2_CH_4),
    #endif
    #ifdef PWM_2_CH_5_USED
    PWM_CHANNEL_STL_CONFIG(PWM_2, PWM_2_CH_5),
    #endif
    #ifdef PWM_2_CH_6_USED
    PWM_CHANNEL_STL_CONFIG(PWM_2, PWM_2_CH_6),
    #endif
    #ifdef PWM_2_CH_7_USED
    PWM_CHANNEL_STL_CONFIG(PWM_2, PWM_2_CH_7),
    #endif
    #endif
};

const uint32 pwm_stl_reg_cycle_read_size = sizeof(pwm_stl_reg_cycle_read)/sizeof(pwm_stl_reg_cycle_read[0]);

extern int loopback_err_flag[PWM_FTM_MODULE_CHANNELS_NO];

#define PWM_STOP_SEC_VAR_INIT_UNSPECIFIED
/*
* @violates @ref Can_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* @violates @ref Can_c_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
*/

#include "Pwm_MemMap.h"


#define PWM_START_SEC_CODE
/*
* @violates @ref Pwm_Ftm_H_REF_1 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"

static sint32 Pwm1_STL_Poll_Read(void* pData)
{
    uint8 ret = 0;
    uint8 rback_err = 0;
    uint32 reg_val_real = 0;
    Pwm_ChannelType u8HwChannel = *(Pwm_ChannelType*)pData;
    for (uint8 i = 0; i< pwm_stl_reg_cycle_read_size; i++)
    {
        if((u8HwChannel == pwm_stl_reg_cycle_read[i].timer_channel) && (pwm_stl_reg_cycle_read[i].module_id == PWM_1))
        {
            DIAG_ERROR(pwm1_poll_read_err, DIAG_MID_PWM1, DIAG_EID_PWM1_REG_CYCLECHECK_ERROR, 0);
            for (uint8 j = 0; j < pwm_stl_reg_cycle_read[i].reg_info_num; j++)
            {
                uint32 value_set =  pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].value_set;
                uint32 reg_mask = pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].valid_mask;
                if(pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].reg_offset == TIMER_N_LOAD_CNT_REG_OFFSET_U32)
                {
                    reg_val_real = REG_BIT_GET32(TIMERN_LOAD_CNT_ADDR32(PWM_1,u8HwChannel),reg_mask);
                }
                else if (pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].reg_offset == TIMER_N_LOAD_CNT2_REG_OFFSET_U32)
                {
                    reg_val_real = REG_BIT_GET32(TIMERN_LOAD_CNT2_ADDR32(PWM_1,u8HwChannel),reg_mask);
                }
                else
                {
                    /*do nothing*/
                }
                if ((reg_val_real != value_set) && (pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].need_cycle_check == TRUE))
                {
                    rback_err = 1;
                    break;
                }
            }
            if(rback_err == 0U)
            {
                return 0;
            }
            ret = Diag_ShouldInjection(&pwm1_poll_read_err);
            if ((rback_err !=0U) || (ret != 0U))
            {
                (void)Diag_SendError(&pwm1_poll_read_err);
            }
            return -1;
        }
    }
    return 0;
}


static sint32 Pwm2_STL_Poll_Read(void* pData)
{
    uint8 ret = 0;
    uint8 rback_err = 0;
    uint32 reg_val_real = 0;
    Pwm_ChannelType u8HwChannel = *(Pwm_ChannelType*)pData;
    for (uint8 i = 0; i< pwm_stl_reg_cycle_read_size; i++)
    {
        if((u8HwChannel == pwm_stl_reg_cycle_read[i].timer_channel) && (pwm_stl_reg_cycle_read[i].module_id == PWM_2))
        {
            DIAG_ERROR(pwm2_poll_read_err, DIAG_MID_PWM2, DIAG_EID_PWM2_REG_CYCLECHECK_ERROR, 0);

            for (uint8 j = 0; j < pwm_stl_reg_cycle_read[i].reg_info_num; j++)
            {
                uint32 value_set =  pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].value_set;
                uint32 reg_mask = pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].valid_mask;
                if(pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].reg_offset == TIMER_N_LOAD_CNT_REG_OFFSET_U32)
                {
                    reg_val_real = REG_BIT_GET32(TIMERN_LOAD_CNT_ADDR32(PWM_2,(u8HwChannel-8U)),reg_mask);
                }
                else if (pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].reg_offset == TIMER_N_LOAD_CNT2_REG_OFFSET_U32)
                {
                    reg_val_real = REG_BIT_GET32(TIMERN_LOAD_CNT2_ADDR32(PWM_2,(u8HwChannel-8U)),reg_mask);
                }
                else
                {
                    /*do nothing*/
                }
                if ((reg_val_real != value_set) && (pwm_stl_reg_cycle_read[i].pStl_cycle_Reg_info[j].need_cycle_check == TRUE))
                {
                    rback_err = 1;
                    break;
                }
            }
            if(rback_err == 0U)
            {
                return 0;
            }
            ret = Diag_ShouldInjection(&pwm2_poll_read_err); // PRQA S 2983
            if ((rback_err !=0U) || (ret != 0U))
            {
                (void)Diag_SendError(&pwm2_poll_read_err);
            }
            return -1;
        }
    }
    return 0;
}

#if ((PWM_ENABLE_LOOPBACK_CHECK == STD_ON))
static void Pwm_STL_ErrInject(Pwm_ChannelType u8HwChannel,boolean enable)
{
    PWM_Ftm_STL_ERR_Inject(u8HwChannel,enable);
}

static sint32 PWM1_loopback_err_uncorrect_handle(uint32 hw_code, void *pdata)
{
    int *interrupt_flag = (int *)pdata;
    if (interrupt_flag != 0)
    *interrupt_flag = 1;
    #ifdef PWM_DEBUG
    printf("hw_code:%d pdata: %p,intflag:%d \r\n",hw_code,pdata,(*(int*)(pdata)));
    #endif
    uint8 u8HwChannel=0;
    DIAG_HAPPEN_ERROR(PWM1_STLErrSta,DIAG_MID_PWM1,DIAG_EID_PWM_1_LOOPBACKCHECK_ERROR,(hw_code));// PRQA S 3432
    (void)Diag_SendError(&PWM1_STLErrSta);
    u8HwChannel = (uint8)(((hw_code -1U)/2U)-8U);
    Pwm_STL_ErrInject(u8HwChannel,FALSE);
    DIAG_RESUME_ERROR(PWM1_STLErrRecSta,DIAG_MID_PWM1,DIAG_EID_PWM_1_LOOPBACKCHECK_ERROR,(0));// PRQA S 3432
    (void)Diag_SendError(&PWM1_STLErrRecSta);
    return 0;
}


static sint32 PWM2_loopback_err_uncorrect_handle(uint32 hw_code, void *pdata)
{
    int *interrupt_flag = (int *)pdata;
    if (interrupt_flag != 0)
    *interrupt_flag = 1;
    #ifdef PWM_DEBUG
    printf("hw_code:%d pdata: %p,intflag:%d \r\n",hw_code,pdata,(*(int*)(pdata)));
    #endif
    uint8 u8HwChannel=0;
    DIAG_HAPPEN_ERROR(PWM2_STLErrSta,DIAG_MID_PWM2,DIAG_EID_PWM_2_LOOPBACKCHECK_ERROR,(hw_code));// PRQA S 3432
    (void)Diag_SendError(&PWM2_STLErrSta);
    u8HwChannel = (uint8)(((hw_code -1U)/2U)-8U);
    Pwm_STL_ErrInject(u8HwChannel,FALSE);
    DIAG_RESUME_ERROR(PWM2_STLErrRecSta,DIAG_MID_PWM2,DIAG_EID_PWM_2_LOOPBACKCHECK_ERROR,(0));// PRQA S 3432
    (void)Diag_SendError(&PWM2_STLErrRecSta);
    return 0;
}

void Pwm_STL_Loopback_Check(Pwm_ChannelType u8HwChannel,int* pErrFlag)
{
    uint32 u32HwChannelEcm =0;
    if (u8HwChannel < 8U)
    {
        u32HwChannelEcm = (uint32)u8HwChannel + 8U;
        Ecm_RequestChannel(u32HwChannelEcm,1,PWM1_loopback_err_uncorrect_handle,pErrFlag);
    }
    else
    {
        u32HwChannelEcm = (uint32)u8HwChannel + 8U;
        Ecm_RequestChannel(u32HwChannelEcm,1,PWM2_loopback_err_uncorrect_handle,pErrFlag);
    }
}

int Pwm_STL_Loopback_Check_Test(Pwm_ChannelType u8HwChannel)
{
    uint64 start_time =0U;
    #ifdef PWM_DEBUG
    uint64 endtime =0U;
    #endif
    Pwm_STL_ErrInject(u8HwChannel,TRUE);
    start_time = Mcal_GetCurrTime(TIME_MSEC);
    while (loopback_err_flag[u8HwChannel] == 0)
    {
        if (Mcal_GetCurrTime(TIME_MSEC) - start_time > 500U)
        {
            #ifdef PWM_DEBUG
            endtime = Mcal_GetCurrTime(TIME_MSEC);
            printf("loopback_err_flag[u8HwChannel]:%d start time:%d , end time : %d\r\n",(loopback_err_flag[u8HwChannel]),start_time,endtime);
            #endif
            break;
        }
    }
    return loopback_err_flag[u8HwChannel];
}
#endif /* PWM_ENABLE_LOOPBACK_CHECK  */

Std_ReturnType Pwm_STL_poll_read_Init(Pwm_ChannelType u8HwChannel)
{
    static Pwm_ChannelType u8HwChanneltemp[PWM_FTM_MODULE_CHANNELS_NO] = {0};
    u8HwChanneltemp[u8HwChannel] = u8HwChannel;
    Std_ReturnType ret = E_OK;
    if(u8HwChannel < 8U)
    {
        /* Register the periodic readback STL cycle callback function */
        ret = Diag_AddModuleCycleCallback(DIAG_MID_PWM1, Pwm1_STL_Poll_Read, &u8HwChanneltemp[u8HwChannel]);
    }
    else
    {
        /* Register the periodic readback STL cycle callback function */
        ret = Diag_AddModuleCycleCallback(DIAG_MID_PWM2, Pwm2_STL_Poll_Read, &u8HwChanneltemp[u8HwChannel]);
    }
    if (E_OK != ret) {
        #ifdef PWM_DEBUG
        printf("Failed to register cycle readback callback, ret %d\n", ret);
        #endif
        return E_NOT_OK;
    }
    return ret;
}

/* PRQA S 2983,2985,1891,2991,2995 -- */
#define PWM_STOP_SEC_CODE
/*
* @violates @ref Pwm_Ftm_C_REF_1 Only preprocessor statements and comments before 'include'
*/
/*
* @violates @ref Pwm_Ftm_C_REF_3 precautions to prevent the contents
*        of a header file being included twice
*/
#include "Pwm_MemMap.h"
