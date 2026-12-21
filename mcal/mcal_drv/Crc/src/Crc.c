/**
*   @file    CDD_Crc.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Crc - High level part of CRC driver.
*   @details This file contains the functions defined by AutoSAR.
*
*   @addtogroup CRC
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : CRC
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
extern "C"
{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include <stdint.h>
#include <Mcal.h>
#include "Reg_eSys_Common.h"
#include "StdRegMacros.h"
#include "Reg_eSys.h"
#include "Spinlock.h"
#include "Crc.h"
#include "Crc_Cfg.h"
#include "McalLib.h"
#include "Diag_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

typedef enum {
    CRC_8,
    CRC_8H2F,
    CRC_16,
    CRC_16ARC,
    CRC_32,
    CRC_32P4,
    CRC_64,
} Crc_Algo;

typedef struct __attribute__((aligned(8))) {
    uint32 data_addr_l;
    uint32 data_addr_h;
    unsigned int size : 29;
    unsigned int crc_algo : 3;
    unsigned int : 32;
    uint32 init_l;
    uint32 init_h;
    uint32 busy;
    uint32 is_async;
    uint64 crc_result;
    SpinlockType lock;
    Crc_Crc8PtrType crc8_callback;
    Crc_Crc16PtrType crc16_callback;
    Crc_Crc32PtrType crc32_callback;
    Crc_Crc64PtrType crc64_callback;
} Crc_Desc;

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

#define CRC_CMD_ADDR_LOW_ADDR  0X0
#define CRC_CMD_ADDR_HIGH_ADDR 0X4
#define CRC_ENGINE_CTRL        0X8
#define CRC_RESULT0_L          0XC
#define CRC_RESULT0_H          0X10
#define IRQ_RAW_STA            0X8C
#define IRQ_MASKED_STA         0X90
#define IRQ_MASK               0X94
#define IRQ_CLR                0X98

#define CRC_ENGINE_TRIG        0
#define CRC_CMD_NUM_SHIFT      8
#define AXI_OSTD_NUM_SHIFT     16

#define CRC_8_STARTVALUE       0xFFU
#define CRC_8_POLYNOMIAL       0x1DU
#define CRC_8_XOR              0xFFU

#define CRC_8H2F_STARTVALUE    0xFFU
#define CRC_8H2F_POLYNOMIAL    0x2FU
#define CRC_8H2F_XOR           0xFFU


#define CRC_16_STARTVALUE 0xFFFFU
#define CRC_16_POLYNOMIAL 0x1021U
#define CRC_16_XOR        0x0000U

#define CRC_16ARC_STARTVALUE   0x0U
#define CRC_16ARC_POLYNOMIAL   0x8005U
#define CRC_16ARC_XOR          0x0000U

#define CRC_32_STARTVALUE      0xFFFFFFFFU
#define CRC_32_POLYNOMIAL      0x04C11DB7U
#define CRC_32_XOR             0xFFFFFFFFU

#define CRC_32P4_STARTVALUE    0xFFFFFFFFU
#define CRC_32P4_POLYNOMIAL    0xF4ACFB13U
#define CRC_32P4_XOR           0xFFFFFFFFU

#define CRC_64_STARTVALUE      0xFFFFFFFFFFFFFFFFULL
#define CRC_64_POLYNOMIAL      0x42F0E1EBA9EA3693ULL
#define CRC_64_XOR             0xFFFFFFFFFFFFFFFFULL

/*==================================================================================================
                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/
#define CRC_START_SEC_VAR_NO_INIT_UNSPECIFIED
/**
* @violates @ref CRC_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref CRC_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Crc_MemMap.h"

static Crc_Desc Crc_HardDesc;

static uint8 Crc_InitFlg = 0U;

#define CRC_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/**
* @violates @ref CRC_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref CRC_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Crc_MemMap.h"
/*==================================================================================================
                                       GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
                                       LOCAL FUNCTIONS
==================================================================================================*/

#define CRC_START_SEC_CODE
/**
* @violates @ref CRC_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref CRC_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Crc_MemMap.h"

static inline void Crc_Writel(uint32 offset, uint32 value)
{
#if (CDD_CRC_STL == STD_ON)
    Crc_Stl_Wrback_Check(AXERA_CRC_1_BASEADDR + offset, value);
#else
    REG_WRITE32(AXERA_CRC_1_BASEADDR + offset, value);
#endif
}

static inline uint32 Crc_Readl(uint32 offset)
{
    return REG_READ32(AXERA_CRC_1_BASEADDR + offset);
}

static int Crc_ModeSet(Crc_Algo algo, void *callback, uint32 is_async)
{
    uint32 TimeoutVal = CRC_TIMEOUT_LOOPS;
    while (Spinlock_TryLock(&Crc_HardDesc.lock) != 0) {
        if (TimeoutVal == 0U) {
            return CRC_E_TIMEOUT;
        }
        TimeoutVal--;
    }
    switch (algo) {
        case CRC_8:
        case CRC_8H2F:
            Crc_HardDesc.crc8_callback = (Crc_Crc8PtrType)(uintptr_t)callback;
            break;
        case CRC_16:
        case CRC_16ARC:
            Crc_HardDesc.crc16_callback = (Crc_Crc16PtrType)(uintptr_t)callback;
            break;
        case CRC_32:
        case CRC_32P4:
            Crc_HardDesc.crc32_callback = (Crc_Crc32PtrType)(uintptr_t)callback;
            break;
        case CRC_64:
            Crc_HardDesc.crc64_callback = (Crc_Crc64PtrType)(uintptr_t)callback;
            break;
        default:
            Crc_HardDesc.crc8_callback = (Crc_Crc8PtrType)(uintptr_t)callback;
            break;
    }

    Crc_HardDesc.is_async = is_async;
    return 0;
}

static void Crc_ModeClear(void)
{
    Crc_HardDesc.crc8_callback  = NULL_PTR;
    Crc_HardDesc.crc16_callback = NULL_PTR;
    Crc_HardDesc.crc32_callback = NULL_PTR;
    Crc_HardDesc.crc64_callback = NULL_PTR;
    Crc_HardDesc.is_async = 0;
    Spinlock_Unlock(&Crc_HardDesc.lock);
}

/**
 * @brief Interrupt handler for CRC (Cyclic Redundancy Check) operations.
 *
 * This function handles the interrupt generated by the CRC hardware module. It reads the interrupt
 * status, processes the CRC result if the interrupt is due to a completed CRC calculation, and
 * invokes the appropriate callback function if the operation was asynchronous.
 *
 * @details The function performs the following steps:
 * 1. Reads the masked interrupt status register to determine the cause of the interrupt.
 * 2. If the interrupt is due to a completed CRC calculation (indicated by BIT(0)):
 *    - Combines the lower and upper 32-bit CRC results into a 64-bit value.
 *    - Clears the interrupt flag.
 *    - Marks the CRC operation as not busy.
 *    - If the operation was asynchronous, invokes the appropriate callback function based on the CRC algorithm.
 *
 * @note This function assumes that the CRC hardware module and its registers are properly initialized
 * and that the callback functions are set up correctly for asynchronous operations.
 *
 * @param None
 * @return None
 *
 * @see Crc_Readl, Crc_Writel, Crc_HardDesc
 */
ISR(Crc_IrqHandler)
{
    uint32 int_status = Crc_Readl(IRQ_MASKED_STA);

    if ((int_status & BIT(0)) != 0U) {
        //printf("crc: 0x%x\n", Crc_Readl(CRC_RESULT0_L));
        //printf("crc: 0x%x\n", Crc_Readl(CRC_RESULT0_H));
        Crc_HardDesc.crc_result = (uint64)Crc_Readl(CRC_RESULT0_L) | ((uint64)Crc_Readl(CRC_RESULT0_H) << 32);
        Crc_Writel(IRQ_CLR, BIT(0));
        Crc_HardDesc.busy = 0;

        if (Crc_HardDesc.is_async != 0U) {
            switch ((Crc_Algo)Crc_HardDesc.crc_algo) {
                case CRC_8:
                case CRC_8H2F:
                    Crc_HardDesc.crc8_callback((uint8)Crc_HardDesc.crc_result);
                    break;
                case CRC_16:
                case CRC_16ARC:
                    Crc_HardDesc.crc16_callback((uint16)Crc_HardDesc.crc_result);
                    break;
                case CRC_32:
                case CRC_32P4:
                    Crc_HardDesc.crc32_callback((uint32)Crc_HardDesc.crc_result);
                    break;
                case CRC_64:
                    Crc_HardDesc.crc64_callback(Crc_HardDesc.crc_result);
                    break;
                default:
                    Crc_HardDesc.crc8_callback((uint8)Crc_HardDesc.crc_result);
                    break;
            }

            Crc_ModeClear();
        }
    }
}

static void Crc_HardCalc(Crc_Algo algo, const uint64 init_value, const uint8* const addr, const uint32 size, uint64 *crc)
{
    uint64 phy_addr = Mcal_Virt2PhyAddr((uint32)addr);
    Crc_HardDesc.data_addr_l = (uint32)(phy_addr & 0xFFFFFFFFU);
    Crc_HardDesc.data_addr_h = (uint32)(phy_addr >> 32);
    Crc_HardDesc.crc_algo    = (unsigned char)algo;
    Crc_HardDesc.size        = size - 1U;
    Crc_HardDesc.init_l      = (uint32)(init_value & 0xFFFFFFFFU);
    Crc_HardDesc.init_h      = (uint32)(init_value >> 32);
    Crc_HardDesc.busy        = 1;

    Crc_Writel(IRQ_CLR, BIT(0));
    Crc_Writel(IRQ_MASK, 0x1);
    Crc_Writel(CRC_CMD_ADDR_LOW_ADDR, ((uint32 )(uintptr_t)&Crc_HardDesc));
#if defined(__aarch64__)
    Crc_Writel(CRC_CMD_ADDR_HIGH_ADDR,((uint32 )((uintptr_t)&Crc_HardDesc >> 32)));
#endif
    Crc_Writel(CRC_ENGINE_CTRL,
               CRC_OUTSTANDING << AXI_OSTD_NUM_SHIFT
               | 1UL << CRC_CMD_NUM_SHIFT);
    Crc_Writel(CRC_ENGINE_CTRL,
               CRC_OUTSTANDING << AXI_OSTD_NUM_SHIFT
               | 1UL << CRC_CMD_NUM_SHIFT
               | BIT(CRC_ENGINE_TRIG));

    if (Crc_HardDesc.is_async == 0U) {
        while ((Crc_Readl(IRQ_RAW_STA) & BIT(0)) == 0U);
        Crc_HardDesc.crc_result = (uint64)Crc_Readl(CRC_RESULT0_L) | ((uint64)Crc_Readl(CRC_RESULT0_H) << 32);
        Crc_Writel(IRQ_CLR, BIT(0));
        *crc = Crc_HardDesc.crc_result;
        Crc_HardDesc.busy = 0;
    } else {
        Crc_Writel(IRQ_MASK, 0x0);
    }
}

#define CRC_STOP_SEC_CODE
/**
* @violates @ref CRC_C_REF_1 Violates MISRA 2004 Advisory Rule 19.1, Only preprocessor statements
*                and comments before "#include"
* @violates @ref CRC_C_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
*                MemMap.h
*/
#include "Crc_MemMap.h"

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/

#define CRC_START_SEC_CODE
/**
* @violates @ref CRC_C_REF_1 Only preprocessor statements and comments before "#include"
* @violates @ref CRC_C_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Crc_MemMap.h"

void Crc_Init(void)
{
#if (CDD_CRC_STL == STD_ON)
    Std_ReturnType ret;
#endif
    if(0U == Crc_InitFlg)
    {
        Crc_InitFlg = 1U;
        Spinlock_Init((SpinlockType *)&Crc_HardDesc.lock);

        REG_BIT_SET32(WRAP_CK_RST_CLK_G_EB_0_ADDR32(),
                    CLK_G_EB_0_PCLK_SAFE_CRC_ENGINE_EB_MASK_U32
                    | CLK_G_EB_0_CLK_SAFE_CRC_ENGINE_EB_MASK_U32);

        REG_BIT_CLEAR32(WRAP_CK_RST_SW_RST_1_ADDR32(),
                        SW_RST_1_SAFE_CRC_ENGINE_SW_PRST_MASK_U32
                        | SW_RST_1_SAFE_CRC_ENGINE_SW_RST_MASK_U32);

    #if (CDD_CRC_STL == STD_ON)
        ret = Crc_StlInit(AXERA_CRC_1_BASEADDR);
        if (ret != E_OK) {
            printf("crc stl init fail\n");
        }
    #endif
    }
}

#if (CRC_SYNC_API == STD_ON)

#ifdef CRC_8_MODE
uint8 Crc_CalculateCRC8(const uint8* const Crc_DataPtr,
                        const uint32 Crc_Length,
                        const uint8 Crc_StartValue8,
                        const boolean Crc_IsFirstCall)
{
    uint8 StartValue8;
    uint64 crc_ret;
    int ret;

    /* Is this the first call to compute the CRC? */
    /* [cover parentID={572EB332-8188-4a2d-BC86-EBDD5F49C5E6}]
    Is this first call?
    [/cover] */
    if(Crc_IsFirstCall == (boolean)TRUE) {
        /* [cover parentID={DE2366E4-FC2E-4cf0-BCBF-C8B872AAC4A6}]
        Set Start Value to Initial value for 8 bit CRC
        [/cover] */
        /* Initial value being assigned for the first call of
        * the CRC computation. */
        StartValue8 = CRC_8_STARTVALUE;

    } else {
        /* [cover parentID={F3ADCCAE-0E6E-4608-A7DA-7ABB274AE6CB}]
        XOR Start Value with XOR Value for the 8 bit CRC
        [/cover] */
        StartValue8 = Crc_StartValue8;
        /* This is not the first call. We will XOR the start value. */
        StartValue8 = StartValue8 ^ CRC_8_XOR;
    }
    ret = Crc_ModeSet(CRC_8, NULL_PTR, 0);
    if (ret != 0) {
        printf("Crc Failed to Mode Set\n");
        return 0;
    }
    Crc_HardCalc(CRC_8, StartValue8, Crc_DataPtr, Crc_Length, &crc_ret);
    Crc_ModeClear();

    return (uint8)(crc_ret & 0xffU);
}
#endif

#ifdef CRC_8H2F_MODE
uint8 Crc_CalculateCRC8H2F(const uint8* const Crc_DataPtr,
                        const uint32 Crc_Length,
                        const uint8 Crc_StartValue8H2F,
                        const boolean Crc_IsFirstCall)
{
    uint8 StartValue8;
    uint64 crc_ret;
    int ret;

    if(Crc_IsFirstCall == (boolean)TRUE) {
        StartValue8 = CRC_8H2F_STARTVALUE;
    } else {
        StartValue8 = Crc_StartValue8H2F;
        StartValue8 = StartValue8 ^ CRC_8H2F_XOR;
    }
    ret = Crc_ModeSet(CRC_8H2F, NULL_PTR, 0);
    if (ret != 0) {
        printf("Crc Failed to Mode Set\n");
        return 0;
    }
    Crc_HardCalc(CRC_8H2F, StartValue8, Crc_DataPtr, Crc_Length, &crc_ret);
    Crc_ModeClear();

    return (uint8)(crc_ret & 0xffU);
}
#endif

#ifdef CRC_16_MODE
uint16 Crc_CalculateCRC16(const uint8* const Crc_DataPtr,
                        const uint32 Crc_Length,
                        const uint16 Crc_StartValue16,
                        const boolean Crc_IsFirstCall)
{
    uint16 StartValue16;
    uint64 crc_ret;
    int ret;

    if(Crc_IsFirstCall == (boolean)TRUE) {
        StartValue16 = CRC_16_STARTVALUE;
    } else {
        StartValue16 = Crc_StartValue16;
        StartValue16 = StartValue16 ^ CRC_16_XOR; /*PRQA S 2985*/
    }
    ret = Crc_ModeSet(CRC_16, NULL_PTR, 0);
    if (ret != 0) {
        printf("Crc Failed to Mode Set\n");
        return 0;
    }
    Crc_HardCalc(CRC_16, StartValue16, Crc_DataPtr, Crc_Length, &crc_ret);
    Crc_ModeClear();

    return (uint16)(crc_ret & 0xffffU);
}
#endif

#ifdef CRC_16ARC_MODE
uint16 Crc_CalculateCRC16ARC(const uint8* const Crc_DataPtr,
                        const uint32 Crc_Length,
                        const uint16 Crc_StartValue16,
                        const boolean Crc_IsFirstCall)
{
    uint16 StartValue16;
    uint64 crc_ret;
    int ret;

    if(Crc_IsFirstCall == (boolean)TRUE) {
        StartValue16 = CRC_16ARC_STARTVALUE;
    } else {
        StartValue16 = Crc_StartValue16;
        StartValue16 = StartValue16 ^ CRC_16ARC_XOR; /*PRQA S 2985*/
    }
    ret = Crc_ModeSet(CRC_16ARC, NULL_PTR, 0);
    if (ret != 0) {
        printf("Crc Failed to Mode Set\n");
        return 0;
    }
    Crc_HardCalc(CRC_16ARC, StartValue16, Crc_DataPtr, Crc_Length, &crc_ret);
    Crc_ModeClear();

    return (uint16)(crc_ret & 0xffffU);
}
#endif

#ifdef CRC_32_MODE
uint32 Crc_CalculateCRC32(const uint8* const Crc_DataPtr,
                        const uint32 Crc_Length,
                        const uint32 Crc_StartValue32,
                        const boolean Crc_IsFirstCall)
{
    uint32 StartValue32;
    uint64 crc_ret;
    int ret;

    if(Crc_IsFirstCall == (boolean)TRUE) {
        StartValue32 = CRC_32_STARTVALUE;
    } else {
        StartValue32 = Crc_StartValue32;
        StartValue32 = StartValue32 ^ CRC_32_XOR;
    }
    ret = Crc_ModeSet(CRC_32, NULL_PTR, 0);
    if (ret != 0) {
        printf("Crc Failed to Mode Set\n");
        return 0;
    }
    Crc_HardCalc(CRC_32, StartValue32, Crc_DataPtr, Crc_Length, &crc_ret);
    Crc_ModeClear();

    return (uint32)(crc_ret & 0xffffffffU);
}
#endif

#ifdef CRC_32P4_MODE
uint32 Crc_CalculateCRC32P4(const uint8* const Crc_DataPtr,
                        const uint32 Crc_Length,
                        const uint32 Crc_StartValue32,
                        const boolean Crc_IsFirstCall)
{
    uint32 StartValue32;
    uint64 crc_ret;
    int ret;

    if(Crc_IsFirstCall == (boolean)TRUE) {
        StartValue32 = CRC_32P4_STARTVALUE;
    } else {
        StartValue32 = Crc_StartValue32;
        StartValue32 = StartValue32 ^ CRC_32P4_XOR;
    }
    ret = Crc_ModeSet(CRC_32P4, NULL_PTR, 0);
    if (ret != 0) {
        printf("Crc Failed to Mode Set\n");
        return 0;
    }
    Crc_HardCalc(CRC_32P4, StartValue32, Crc_DataPtr, Crc_Length, &crc_ret);
    Crc_ModeClear();

    return (uint32)(crc_ret & 0xffffffffU); /*PRQA S 2985*/
}
#endif

#ifdef CRC_64_MODE
uint64 Crc_CalculateCRC64(const uint8* const Crc_DataPtr,
                        const uint32 Crc_Length,
                        const uint64 Crc_StartValue64,
                        const boolean Crc_IsFirstCall)
{
    uint64 StartValue64;
    uint64 crc_ret;
    int ret;

    if(Crc_IsFirstCall == (boolean)TRUE) {
        StartValue64 = CRC_64_STARTVALUE;
    } else {
        StartValue64 = Crc_StartValue64;
        StartValue64 = StartValue64 ^ CRC_64_XOR;
    }
    ret = Crc_ModeSet(CRC_64, NULL_PTR, 0);
    if (ret != 0) {
        printf("Crc Failed to Mode Set\n");
        return 0;
    }
    Crc_HardCalc(CRC_64, StartValue64, Crc_DataPtr, Crc_Length, &crc_ret);
    Crc_ModeClear();

    return (uint64)(crc_ret & 0xffffffffffffffffU); /*PRQA S 2985*/
}
#endif

#endif

#if (CRC_ASYNC_API == STD_ON)

#ifdef CRC_8_MODE
Std_ReturnType Crc_AsyncCalculateCRC8(const uint8* const Crc_DataPtr,
                        const uint32 Crc_Length,
                        const uint8 Crc_StartValue8,
                        const boolean Crc_IsFirstCall,
                        const Crc_Crc8PtrType Crc_AsyncCallbcak)
{
    uint8 StartValue8;
    uint64 crc_ret;
    int ret;

    /* Is this the first call to compute the CRC? */
    /* [cover parentID={572EB332-8188-4a2d-BC86-EBDD5F49C5E6}]
    Is this first call?
    [/cover] */
    if(Crc_IsFirstCall == (boolean)TRUE) {
        /* [cover parentID={DE2366E4-FC2E-4cf0-BCBF-C8B872AAC4A6}]
        Set Start Value to Initial value for 8 bit CRC
        [/cover] */
        /* Initial value being assigned for the first call of
        * the CRC computation. */
        StartValue8 = CRC_8_STARTVALUE;

    } else {
        /* [cover parentID={F3ADCCAE-0E6E-4608-A7DA-7ABB274AE6CB}]
        XOR Start Value with XOR Value for the 8 bit CRC
        [/cover] */
        StartValue8 = Crc_StartValue8;
        /* This is not the first call. We will XOR the start value. */
        StartValue8 = StartValue8 ^ CRC_8_XOR;
    }
    ret = Crc_ModeSet(CRC_8, Crc_AsyncCallbcak, 1); /*PRQA S 0432*/
    if (ret != 0) {
        printf("Crc Failed to Mode Set\n");
        return 0;
    }
    Crc_HardCalc(CRC_8, StartValue8, Crc_DataPtr, Crc_Length, &crc_ret);

    return E_OK;
}
#endif


#ifdef CRC_8H2F_MODE
Std_ReturnType Crc_AsyncCalculateCRC8H2F(const uint8* const Crc_DataPtr,
                        const uint32 Crc_Length,
                        const uint8 Crc_StartValue8H2F,
                        const boolean Crc_IsFirstCall,
                        const Crc_Crc8PtrType Crc_AsyncCallbcak)
{
    uint8 StartValue8;
    uint64 crc_ret;
    int ret;

    if(Crc_IsFirstCall == (boolean)TRUE) {
        StartValue8 = CRC_8H2F_STARTVALUE;
    } else {
        StartValue8 = Crc_StartValue8H2F;
        StartValue8 = StartValue8 ^ CRC_8H2F_XOR;
    }
    ret = Crc_ModeSet(CRC_8H2F, Crc_AsyncCallbcak, 1); /*PRQA S 0432*/
    if (ret != 0) {
        printf("Crc Failed to Mode Set\n");
        return 0;
    }
    Crc_HardCalc(CRC_8H2F, StartValue8, Crc_DataPtr, Crc_Length, &crc_ret);

    return E_OK;
}
#endif


#ifdef CRC_16_MODE
Std_ReturnType Crc_AsyncCalculateCRC16(const uint8* const Crc_DataPtr,
                        const uint32 Crc_Length,
                        const uint16 Crc_StartValue16,
                        const boolean Crc_IsFirstCall,
                        const Crc_Crc16PtrType Crc_AsyncCallbcak)
{
    uint16 StartValue16;
    uint64 crc_ret;
int ret;

    if(Crc_IsFirstCall == (boolean)TRUE) {
        StartValue16 = CRC_16_STARTVALUE;
    } else {
        StartValue16 = Crc_StartValue16;
        StartValue16 = StartValue16 ^ CRC_16_XOR; /*PRQA S 2985*/
    }
    ret = Crc_ModeSet(CRC_16, Crc_AsyncCallbcak, 1); /*PRQA S 0432*/
    if (ret != 0) {
        printf("Crc Failed to Mode Set\n");
        return 0;
    }
    Crc_HardCalc(CRC_16, StartValue16, Crc_DataPtr, Crc_Length, &crc_ret);

    return E_OK;
}
#endif

#ifdef CRC_16ARC_MODE
Std_ReturnType Crc_AsyncCalculateCRC16ARC(const uint8* const Crc_DataPtr,
                        const uint32 Crc_Length,
                        const uint16 Crc_StartValue16,
                        const boolean Crc_IsFirstCall,
                        const Crc_Crc16PtrType Crc_AsyncCallbcak)
{
    uint16 StartValue16;
    uint64 crc_ret;
    int ret;

    if(Crc_IsFirstCall == (boolean)TRUE) {
        StartValue16 = CRC_16ARC_STARTVALUE;
    } else {
        StartValue16 = Crc_StartValue16;
        StartValue16 = StartValue16 ^ CRC_16ARC_XOR; /*PRQA S 2985*/
    }
    ret = Crc_ModeSet(CRC_16ARC, Crc_AsyncCallbcak, 1); /*PRQA S 0432*/
    if (ret != 0) {
        printf("Crc Failed to Mode Set\n");
        return 0;
    }
    Crc_HardCalc(CRC_16ARC, StartValue16, Crc_DataPtr, Crc_Length, &crc_ret);

    return E_OK;
}
#endif

#ifdef CRC_32_MODE
Std_ReturnType Crc_AsyncCalculateCRC32(const uint8* const Crc_DataPtr,
                        const uint32 Crc_Length,
                        const uint32 Crc_StartValue32,
                        const boolean Crc_IsFirstCall,
                        const Crc_Crc32PtrType Crc_AsyncCallbcak)
{
    uint32 StartValue32;
    uint64 crc_ret;
    int ret;

    if(Crc_IsFirstCall == (boolean)TRUE) {
        StartValue32 = CRC_32_STARTVALUE;
    } else {
        StartValue32 = Crc_StartValue32;
        StartValue32 = StartValue32 ^ CRC_32_XOR;
    }
    ret = Crc_ModeSet(CRC_32, Crc_AsyncCallbcak, 1); /*PRQA S 0432*/
    if (ret != 0) {
        printf("Crc Failed to Mode Set\n");
        return 0;
    }
    Crc_HardCalc(CRC_32, StartValue32, Crc_DataPtr, Crc_Length, &crc_ret);

    return E_OK;
}
#endif

#ifdef CRC_32P4_MODE
Std_ReturnType Crc_AsyncCalculateCRC32P4(const uint8* const Crc_DataPtr,
                        const uint32 Crc_Length,
                        const uint32 Crc_StartValue32,
                        const boolean Crc_IsFirstCall,
                        const Crc_Crc32PtrType Crc_AsyncCallbcak)
{
    uint32 StartValue32;
    uint64 crc_ret;
    int ret;

    if(Crc_IsFirstCall == (boolean)TRUE) {
        StartValue32 = CRC_32P4_STARTVALUE;
    } else {
        StartValue32 = Crc_StartValue32;
        StartValue32 = StartValue32 ^ CRC_32P4_XOR;
    }
    ret = Crc_ModeSet(CRC_32P4, Crc_AsyncCallbcak, 1); /*PRQA S 0432*/
    if (ret != 0) {
        printf("Crc Failed to Mode Set\n");
        return 0;
    }
    Crc_HardCalc(CRC_32P4, StartValue32, Crc_DataPtr, Crc_Length, &crc_ret);

    return E_OK;
}
#endif

#ifdef CRC_64_MODE
Std_ReturnType Crc_AsyncCalculateCRC64(const uint8* const Crc_DataPtr,
                        const uint32 Crc_Length,
                        const uint64 Crc_StartValue64,
                        const boolean Crc_IsFirstCall,
                        const Crc_Crc64PtrType Crc_AsyncCallbcak)
{
    uint64 StartValue64;
    uint64 crc_ret;
    int ret;

    if(Crc_IsFirstCall == (boolean)TRUE) {
        StartValue64 = CRC_64_STARTVALUE;
    } else {
        StartValue64 = Crc_StartValue64;
        StartValue64 = StartValue64 ^ CRC_64_XOR;
    }
    ret = Crc_ModeSet(CRC_64, Crc_AsyncCallbcak, 1); /*PRQA S 0432*/
    if (ret != 0) {
        printf("Crc Failed to Mode Set\n");
        return 0;
    }
    Crc_HardCalc(CRC_64, StartValue64, Crc_DataPtr, Crc_Length, &crc_ret);

    return E_OK;
}
#endif

#endif

#define CRC_STOP_SEC_CODE
/**
* @violates @ref CRC_C_REF_1 Violates MISRA 2004 Advisory Rule 19.1, Only preprocessor statements
*                and comments before "#include"
* @violates @ref CRC_C_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
*                MemMap.h
*/
#include "Crc_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
