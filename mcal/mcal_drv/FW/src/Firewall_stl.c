/**
*   @file    Firewall_stl.c
*   @version 1.0.0
*
*   @brief   AUTOSAR IPC module implementation.
*   @details Low Level Driver implementation.
*
*   @addtogroup Firewall_DRIVER
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Firewall
*   Dependencies         : IPC
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/
#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Mcal.h"
#include "McalLib.h"
#include "Std_Types.h"
#include "StdRegMacros.h"

#include "Diag.h"
#include "Diag_Cfg.h"
#include "Fcu.h"
#include "Firewall.h"
#include "Firewall_stl.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
#define FCU_MAIN_TOP_FIREWALL       (61U)
#define FCU_SAFETY_FIREWALL         (114U)

#define FIREALL0_BASE                   (0x544000U)
#define FIREALL1_BASE                   (0x548000U)
#define FIREALL2_BASE                   (0x54c000U)
#define FIREWALL_MAIN_P01_BASE_ADDR     (0xA014000U)
#define FIREWALL_MAIN_P234_BASE_ADDR    (0xA018000U)
/* each set of port setting regs size */
#define PORT_SETTING_REG_SIZE           128U

#define CFG_REG(GRP_BASE)                       ((GRP_BASE) + 0x2400U)
#define PORT_ERROR_STATUS_INT_REG(GRP_BASE)     ((GRP_BASE) + 0x2800U)

#define HW_PARAM_CONFIG(GRP_BASE)               (CFG_REG(GRP_BASE) + 0x8U)

#define PORT_INT_MASKED_STATUS(GRP_BASE)        (PORT_ERROR_STATUS_INT_REG(GRP_BASE) + 0x4U)
#define PORT_INT_MASK(GRP_BASE)                 (PORT_ERROR_STATUS_INT_REG(GRP_BASE) + 0x8U)
#define PORT_INT_CLEAR(GRP_BASE)                (PORT_ERROR_STATUS_INT_REG(GRP_BASE) + 0x14U)
#define PORT_ILLEGAL_WR_LO_ADDR(GRP_BASE)       (PORT_ERROR_STATUS_INT_REG(GRP_BASE) + 0x1cU)
#define PORT_ILLEGAL_WR_HI_ADDR(GRP_BASE)       (PORT_ERROR_STATUS_INT_REG(GRP_BASE) + 0x20U)
#define PORT_ILLEGAL_WR_ATTR0(GRP_BASE)         (PORT_ERROR_STATUS_INT_REG(GRP_BASE) + 0x24U)
#define PORT_ILLEGAL_WR_ATTR1(GRP_BASE)         (PORT_ERROR_STATUS_INT_REG(GRP_BASE) + 0x28U)
#define PORT_ILLEGAL_RD_LO_ADDR(GRP_BASE)       (PORT_ERROR_STATUS_INT_REG(GRP_BASE) + 0x2CU)
#define PORT_ILLEGAL_RD_HI_ADDR(GRP_BASE)       (PORT_ERROR_STATUS_INT_REG(GRP_BASE) + 0x30U)
#define PORT_ILLEGAL_RD_ATTR0(GRP_BASE)         (PORT_ERROR_STATUS_INT_REG(GRP_BASE) + 0x34U)
#define PORT_ILLEGAL_RD_ATTR1(GRP_BASE)         (PORT_ERROR_STATUS_INT_REG(GRP_BASE) + 0x38U)

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
static uint32 fcu_main_top_firewall_array[] = {
    FIREWALL_MAIN_P01_BASE_ADDR,
    FIREWALL_MAIN_P234_BASE_ADDR
};

static uint32 fcu_safety_firewall_array[] = {
    FIREALL0_BASE,
    FIREALL1_BASE,
    FIREALL2_BASE
};
/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/
/* add: static storage for user callback (object, not function-to-object cast) */
static Firewall_CallbackType g_FirewallCallback = (Firewall_CallbackType)NULL_PTR;

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
static Std_ReturnType firewall_get_alarm_info(uint32 u32FirewallBase, Firewall_AlarmInfoType *pAlarmInfo)
{
    Std_ReturnType RetVal = E_NOT_OK;
    uint32 port_num = 0;
    uint32 i = 0;

    port_num = REG_READ32(HW_PARAM_CONFIG(u32FirewallBase)) & 0xFU;
    for (i = 0; i < port_num; i++) {
        uint32 port_int_status = REG_READ32(PORT_INT_MASKED_STATUS(u32FirewallBase) + i * PORT_SETTING_REG_SIZE);
        if ((port_int_status & BIT_ILLEGAL_WR_ALARM) != 0U) {
            /* Get alarm info from illegal write alarm */
            pAlarmInfo->eAlarmType = FIREWALL_ILLEGAL_WRITE_ALARM;
            pAlarmInfo->u32MasterId = (REG_READ32(PORT_ILLEGAL_WR_ATTR1(u32FirewallBase) + i * PORT_SETTING_REG_SIZE) >> 8U) & 0xFFU;
            {
                uint32 hi = REG_READ32(PORT_ILLEGAL_WR_HI_ADDR(u32FirewallBase) + i * PORT_SETTING_REG_SIZE);
                uint32 lo = REG_READ32(PORT_ILLEGAL_WR_LO_ADDR(u32FirewallBase) + i * PORT_SETTING_REG_SIZE);
                pAlarmInfo->u64IllegalAddress = ((uint64)hi << 32U) | (uint64)lo;
            }
            REG_WRITE32(PORT_INT_CLEAR(u32FirewallBase) + i * PORT_SETTING_REG_SIZE, BIT_ILLEGAL_WR_ALARM);
            RetVal = E_OK;
            break;
        }
        if ((port_int_status & BIT_ILLEGAL_RD_ALARM) != 0U) {
            /* Get alarm info from illegal read alarm */
            pAlarmInfo->eAlarmType = FIREWALL_ILLEGAL_READ_ALARM;
            pAlarmInfo->u32MasterId = (REG_READ32(PORT_ILLEGAL_RD_ATTR1(u32FirewallBase) + i * PORT_SETTING_REG_SIZE) >> 8U) & 0xFFU;
            {
                uint32 hi = REG_READ32(PORT_ILLEGAL_RD_HI_ADDR(u32FirewallBase) + i * PORT_SETTING_REG_SIZE);
                uint32 lo = REG_READ32(PORT_ILLEGAL_RD_LO_ADDR(u32FirewallBase) + i * PORT_SETTING_REG_SIZE);
                pAlarmInfo->u64IllegalAddress = ((uint64)hi << 32U) | (uint64)lo;
            }
            REG_WRITE32(PORT_INT_CLEAR(u32FirewallBase) + i * PORT_SETTING_REG_SIZE, BIT_ILLEGAL_RD_ALARM);
            RetVal = E_OK;
            break;
        }
    }

    return RetVal;
}

static sint32 Firewall_Fault_Handler(uint32 u32hwcode, void *pData)
{
    Std_ReturnType RetVal = E_NOT_OK;
    uint32 i = 0;
    uint32 firewall_base = 0;
    Firewall_AlarmInfoType alarm_info;

    (void)memset(&alarm_info, 0, sizeof(Firewall_AlarmInfoType));
    if (u32hwcode == FCU_MAIN_TOP_FIREWALL) {
        for(i = 0; i < ARRAY_SIZE(fcu_main_top_firewall_array); i++)
        {
            firewall_base = fcu_main_top_firewall_array[i];
            RetVal = firewall_get_alarm_info(firewall_base, &alarm_info);
            if (RetVal == E_OK) {
                alarm_info.u32FirewallIndex = (uint32)FIREWALL_P01 + i;
                break;
            }
        }
    } else if (u32hwcode == FCU_SAFETY_FIREWALL) {
        for(i = 0; i < ARRAY_SIZE(fcu_safety_firewall_array); i++)
        {
            firewall_base = fcu_safety_firewall_array[i];
            RetVal = firewall_get_alarm_info(firewall_base, &alarm_info);
            if (RetVal == E_OK) {
                alarm_info.u32FirewallIndex = (uint32)FIREWALL_0 + i; // PRQA S 2986
                break;
            }
        }
    }
    if (RetVal == E_OK) {
       /*
        Mcal_Printf("Firewall Alarm: hwcode=%u, firewall_index=%u, master_id=%u, alarm_type=%u, illegal_addr=0x%llx\n",
                u32hwcode,
                alarm_info.u32FirewallIndex,
                alarm_info.u32MasterId,
                alarm_info.eAlarmType,
                alarm_info.u64IllegalAddress);
        */
        Firewall_CallbackType *pUserCb = (Firewall_CallbackType *)pData;
        if ((pUserCb != NULL_PTR) && (*pUserCb != NULL_PTR)) {
            (*pUserCb)(&alarm_info);
        }
    }

    return (sint32)RetVal;
}

static void firewall_port_int_mask(uint32 mask)
{
    uint32 i = 0;
    uint32 j = 0;
    uint32 port_num = 0;

    for(i = 0; i < ARRAY_SIZE(fcu_safety_firewall_array); i++)
    {
        port_num = REG_READ32(HW_PARAM_CONFIG(fcu_safety_firewall_array[i])) & 0xFU;
        for (j = 0; j < port_num; j++) {
            REG_WRITE32(PORT_INT_MASK(fcu_safety_firewall_array[i]) + j * PORT_SETTING_REG_SIZE, mask);
        }
    }
}
/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define FIREWALL_START_SEC_CODE
#include "Firewall_MemMap.h"

/**
 * @brief Initializes the Firewall self-test library (STL).
 *
 * This function registers the Firewall FCU
 *
 * @return null
 */
void Firewall_StlInit(Firewall_CallbackType callback)
{
    if (callback == NULL_PTR) {
        return;
    }
    firewall_port_int_mask(BIT_UNRECOGNIZED_MASTER_ID | BIT_DUPLICATED_SW_PROGRAM_MASTER_ID);

    g_FirewallCallback = callback;
    Fcu_RequestChannel(FCU_MAIN_TOP_FIREWALL, Firewall_Fault_Handler, &g_FirewallCallback);
    Fcu_RequestChannel(FCU_SAFETY_FIREWALL, Firewall_Fault_Handler, &g_FirewallCallback);
}

#define FIREWALL_STOP_SEC_CODE
#include "Firewall_MemMap.h"


#ifdef __cplusplus
}
#endif