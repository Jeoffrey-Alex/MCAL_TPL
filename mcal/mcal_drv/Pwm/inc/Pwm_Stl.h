#ifndef __PWM_STL_H__
#define __PWM_STL_H__

#include "Pwm_Ftm_Types.h"
#include "Pwm.h"
#include "Pwm_Cfg.h"

/**
* @{
* @file           Pwm_Stl.h
*/
#define PWM_STL_VENDOR_ID                         212
#define PWM_STL_MODULE_ID                         121
#define PWM_STL_AR_RELEASE_MAJOR_VERSION          4
#define PWM_STL_AR_RELEASE_MINOR_VERSION          4
#define PWM_STL_AR_RELEASE_REVISION_VERSION       0
#define PWM_STL_SW_MAJOR_VERSION                  1
#define PWM_STL_SW_MINOR_VERSION                  0
#define PWM_STL_SW_PATCH_VERSION                  7
/**@}*/

#define PWM_START_SEC_VAR_INIT_UNSPECIFIED
/* @violates @ref Can_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_c_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h */
#include "Pwm_MemMap.h"
extern Pwm_Ftm_STL_CHANNEL_InfoType pwm_stl_reg_cycle_read[];
extern const uint32 pwm_stl_reg_cycle_read_size;
#define PWM_STOP_SEC_VAR_INIT_UNSPECIFIED
/* @violates @ref Can_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_c_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h */
#include "Pwm_MemMap.h"

Std_ReturnType Pwm_STL_poll_read_Init(Pwm_ChannelType u8HwChannel);

#if ((PWM_ENABLE_LOOPBACK_CHECK == STD_ON))
void Pwm_STL_Loopback_Check(Pwm_ChannelType u8HwChannel,int* pErrFlag);
int Pwm_STL_Loopback_Check_Test(Pwm_ChannelType u8HwChannel);
#endif

#endif
