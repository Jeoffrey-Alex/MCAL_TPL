/**
*   @file   Fcu_Ip.h
*   @implements Fcu_Ip.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Fcu - contains the data exported by the watchodg module
*   @details Contains the information that will be exported by the module, as requested by Autosar.
*
*   @addtogroup  Fcu
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Fcu
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef FCU_IP_H
#define FCU_IP_H


#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Fcu_Ip.h
*/
#ifdef PRODUCT_AUTOSAR
#include "Mcal.h"
#if FCU_DEBUG == STD_ON
#include "McalLib.h"
#else
#define printf(...) do { } while (0)
#endif
#endif
#include "Fcu_Cfg.h"
#include "Fcu.h"
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

#define NR_FCUS 128U

#define INIT_FCU_VIRT_MSG(var_name, cmd_val, hw_code_val) \
    struct fcu_virt_msg var_name = { \
        .cmd = cmd_val, \
        .hw_code = hw_code_val \
    }

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
typedef enum {
    FAULT_SET_REQ = 0,
    FAULT_SET_MASK,
    FAULT_SET_ENABLE,
    FAULT_SET_EOI,
    FAULT_SET_CLEAR,
    FAULT_SET_INJECT,
    FAULT_SET_EOUT,
    FAULT_SET_RST,
    FAULT_SET_ALARM,

    SEND_FAULT = 100,
    HANDSHAKE = 200,

    FCU_SET_TRANS_LOCK = 400,
    FCU_SET_PERMNT_LOCK,
    FCU_SET_CONFIG_MODE,
    FCU_SET_CONFIG_TIMEOUT,
    FCU_SET_ALARM_TIMEOUT,
    FCU_SET_FOSU_ENABLE,
    FCU_SET_ALARM_RESET,
    FCU_SET_EOUT_ENABLE,
    FCU_SET_EOUT_PROTOCOL,
    FCU_SET_EOUT_REVERSAL,
    FCU_SET_EOUT_ALL_LOW,
    FCU_SET_EOUT_FAST,
    FCU_SET_EOUT_RATE,

    FAULT_GET_MASK = 2000,
    FAULT_GET_ENABLE,
    FAULT_GET_EOUT,
    FAULT_GET_RST,
    FAULT_GET_ALARM,
    FAULT_GET_RAW_STATUS,
    FAULT_GET_STATUS,

    FCU_GET_CONFIG_MODE = 2400,
    FCU_GET_FOSU_ENABLE,
    FCU_GET_CONFIG_TIMEOUT,
    FCU_GET_ALARM_TIMEOUT,
    FCU_GET_RAW_INFO_L,
    FCU_GET_RAW_INFO_H,
    FCU_GET_INFO_L,
    FCU_GET_INFO_H,
    FCU_GET_FSM,
    FCU_GET_EOUT_ENABLE,
    FCU_GET_EOUT_PROTOCOL,
    FCU_GET_EOUT_REVERSAL,
    FCU_GET_EOUT_ALL_LOW,
    FCU_GET_EOUT_FAST,
    FCU_GET_EOUT_RATE,
    FCU_GET_DEBUG_EOUT,
    FCU_GET_DEBUG_RESET,
    FCU_GET_DEBUG_NMI,
    FCU_GET_DEBUG_INTR,
    FCU_GET_DEBUG_TRICK_FROM_ALARM,
} FCU_HAL_CMD;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
struct fcu_virt_msg {
	FCU_HAL_CMD cmd;
	uint32 hw_code;
    uint64 value;
};

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/* Allocate defined section for Fcu code */
#define FCU_START_SEC_CODE
/**
* @violates @ref Fcu_H_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
* MemMap.h
*/
#include "Fcu_MemMap.h"

void fcu_init(void);
void fcu_hal_handler(int hw_code, Fcu_HandlerPtrType handler, void *pdata);
void fcu_fault_set_ncf(uint32 hw_code, uint32 value);
uint32 fcu_fault_get_ncf(uint32 hw_code);
void fcu_fault_set_clear(uint32 hw_code, uint32 value);
void fcu_fault_set_disable(uint32 hw_code, uint32 value);
uint32 fcu_fault_get_disable(uint32 hw_code);
void fcu_fault_set_mask(uint32 hw_code, uint32 value);
uint32 fcu_fault_get_mask(uint32 hw_code);
void fcu_fault_set_eout(uint32 hw_code, uint32 value);
uint32 fcu_fault_get_eout(uint32 hw_code);
void fcu_fault_set_nmi(uint32 hw_code, uint32 value);
uint32 fcu_fault_get_nmi(uint32 hw_code);
void fcu_fault_set_rst(uint32 hw_code, uint32 value);
uint32 fcu_fault_get_rst(uint32 hw_code);
void fcu_fosu_enable(uint32 enable);
void fcu_alarm_timer_reset(void);
uint32 fcu_config_mode_is_enable(void);
uint32 fcu_fosu_status_get(void);
uint32 fcu_get_fsm_index(void);
void fcu_trans_lock(uint32 lock);
void fcu_permnt_lock(void);
uint32 fcu_status_get(void);
void fcu_config_mode_enable(uint32 enable);
void fcu_config_mode_timeout_set(uint64 timeout);
void fcu_eout_config(uint32 enable, EOUT_PROTOCOL protocol,
		  uint32 reversal, uint32 tie_low, uint32 fast,
		  uint32 rate);
void fcu_eout_get(uint32 *enable, EOUT_PROTOCOL *protocol,
		  uint32 *reversal, uint32 *tie_low, uint32 *fast,
		  uint32 *rate);
uint64 fcu_config_mode_timeout_get(void);
uint32 fcu_alarm_timeout_get(void);
void fcu_fault_info_get(uint64 *info_l, uint64 *info_h);
void fcu_alarm_timeout_set(uint32 timeout);
const char *fcu_get_fault_name(uint32 index);
int fcu_get_fault_index_by_name(char *name);

void fcu_fault_raw_info_get(uint64 *info_l, uint64 *info_h);
const char *fcu_fsm_get(void);
void free_fcu(uint32 hw_code);
void Fcu_FaultForwardEnable(unsigned int i, int enable);

#define FCU_STOP_SEC_CODE
/**
* @violates @ref Fcu_H_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
* MemMap.h
*/
#include "Fcu_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* FCU_IP_H*/
