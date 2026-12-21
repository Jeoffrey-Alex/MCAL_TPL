/**
*   @file           Qspi_Stl.c
*   @version        1.0.0
*
*   @brief          AUTOSAR Fls - Qspi stl driver.
*   @details        Qspi stl driver.
*
*   @addtogroup     FLS_MODULE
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
#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Diag.h"
#include "Diag_Cfg.h"
#include "Ecm.h"
#include "Ecm_Cfg.h"
#include "Qspi_Stl.h"
#ifndef FLS_EMMCFLASH_DRIVER
/*===============================================================================================
*                            SOURCE FILE VERSION INFORMATION
===============================================================================================*/

/*===============================================================================================
*                                      FILE VERSION CHECKS
===============================================================================================*/

/*=================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
=================================================================================================*/

/*=================================================================================================
*                                       LOCAL MACROS
=================================================================================================*/
/* Control debug print information output */
//#define QSPI_STL_DEBUG_PRINT
#ifdef QSPI_STL_DEBUG_PRINT
#define qspi_stl_debug_print(fmt, ...) Mcal_Printf("[DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
#define qspi_stl_debug_print(fmt, ...) (void)0
#endif
/*=================================================================================================
*                                      GLOBAL CONSTANTS
=================================================================================================*/

/*=================================================================================================
*                                       LOCAL CONSTANTS
=================================================================================================*/

/*=================================================================================================
*                                       GLOBAL VARIABLES
=================================================================================================*/
#define FLS_START_SEC_VAR_INIT_32
#include "Fls_MemMap.h"

Qspi_Stl_PrivData Qspi_Stl_Data = { {0}, FALSE };

#define FLS_STOP_SEC_VAR_INIT_32
#include "Fls_MemMap.h"
/*=================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
=================================================================================================*/

/*=================================================================================================
*                                       LOCAL FUNCTIONS
=================================================================================================*/
#define FLS_START_SEC_CODE
#include "Fls_MemMap.h"

static sint32 Qspi_Ecc_Error_Handle(uint32 hw_code, void *pdata)
{
    Qspi_Stl_PrivData *Priv = (Qspi_Stl_PrivData *)pdata;
    int *interrupt_flag = Priv->Qspi_TxRx_Data;
    DIAG_ERROR(Qspi_Err, DIAG_MID_QSPI, DIAG_EID_QSPI_TXFIFO_ECC_CHECK, 0);
    int unknown_flag = 0;

    qspi_stl_debug_print("Qspi_Ecc_Error_Handle hw_code %d", hw_code);

    Qspi_Err.ErrorInfo.u32FirstPayload = hw_code;

    switch (hw_code) {
        case QSPI_TXFIFO_CHANNEL*2U:
            Qspi_Err.ErrorInfo.u16ErrorId = DIAG_EID_QSPI_TXFIFO_ECC_CORRECTABLE;
            interrupt_flag[0] = 1;
            break;
        case QSPI_TXFIFO_CHANNEL*2U+1U:
            Qspi_Err.ErrorInfo.u16ErrorId = DIAG_EID_QSPI_TXFIFO_ECC_CHECK;
            interrupt_flag[1] = 1;
            break;
        case QSPI_RXFIFO_CHANNEL*2U:
            Qspi_Err.ErrorInfo.u16ErrorId = DIAG_EID_QSPI_RXFIFO_ECC_CORRECTABLE;
            interrupt_flag[2] = 1;
            break;
        case QSPI_RXFIFO_CHANNEL*2U+1U:
            Qspi_Err.ErrorInfo.u16ErrorId = DIAG_EID_QSPI_RXFIFO_ECC_CHECK;
            interrupt_flag[3] = 1;
            break;
        default:
            unknown_flag = 1;
            qspi_stl_debug_print("Qspi_Err.mid(%d) is inval, unknown hw_code=%d\n",
                    Qspi_Err.ErrorInfo.u8ModuleId, hw_code);
            break;
    }

    if((Priv->Inject_Flag == FALSE) && (unknown_flag == 0)) {
        (void)Diag_SendError(&Qspi_Err);
    }

    return 0;
}

/*=================================================================================================
*                                       GLOBAL FUNCTIONS
=================================================================================================*/
void Qspi_STL_RequestInterrupt(void)
{
    Ecm_RequestChannel(QSPI_TXFIFO_CHANNEL, 0, Qspi_Ecc_Error_Handle, &Qspi_Stl_Data);
    Ecm_RequestChannel(QSPI_TXFIFO_CHANNEL, 1, Qspi_Ecc_Error_Handle, &Qspi_Stl_Data);
    Ecm_RequestChannel(QSPI_RXFIFO_CHANNEL, 0, Qspi_Ecc_Error_Handle, &Qspi_Stl_Data);
    Ecm_RequestChannel(QSPI_RXFIFO_CHANNEL, 1, Qspi_Ecc_Error_Handle, &Qspi_Stl_Data);
}

void Qspi_STL_ErrInject(uint32 u8HwChannel)
{
    Ecm_FaultInject(u8HwChannel);
}

#define FLS_STOP_SEC_CODE
#include "Fls_MemMap.h"
#endif /* #ifndef FLS_EMMCFLASH_DRIVER */
#ifdef __cplusplus
}
#endif
