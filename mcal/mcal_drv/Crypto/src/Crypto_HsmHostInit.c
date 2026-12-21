/**
*   @file    Crypto_HsmHostInit.c
*   @version 1.0.0
*
*
*   @brief   AUTOSAR Crypto - module interface
*   @details This is the Hsm source file, mainly implemented for the Hsm hardware IP.
*
*   @addtogroup Crypto
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : HSM
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2025 Axera Semiconductor, Inc.
*       Copyright 2019-2025 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/


#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "McalLib.h"
#include "Crypto_Cfg.h"
#include "StdRegMacros.h"
#ifdef CRYPTO_FW_LOAD
#include "Crypto_HsmFw.h"
#endif
#include "Crypto_HsmHost.h"
#include "Crypto_HsmToken.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define CRYPTO_HSMHOSTINIT_VENDOR_ID_C                    212
#define CRYPTO_HSMHOSTINIT_AR_RELEASE_MAJOR_VERSION_C     4
#define CRYPTO_HSMHOSTINIT_AR_RELEASE_MINOR_VERSION_C     4
#define CRYPTO_HSMHOSTINIT_AR_RELEASE_REVISION_VERSION_C  0
#define CRYPTO_HSMHOSTINIT_SW_MAJOR_VERSION_C             1
#define CRYPTO_HSMHOSTINIT_SW_MINOR_VERSION_C             0
#define CRYPTO_HSMHOSTINIT_SW_PATCH_VERSION_C             6
/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
 /* Check if Crypto Hsm source file and Mcal header file are of the same AutoSar version */
 #if ((CRYPTO_HSMHOSTINIT_AR_RELEASE_MAJOR_VERSION_C != STDREGMACROS_AR_RELEASE_MAJOR_VERSION) || \
      (CRYPTO_HSMHOSTINIT_AR_RELEASE_MINOR_VERSION_C != STDREGMACROS_AR_RELEASE_MINOR_VERSION) \
     )
 #error "AutoSar Version Numbers of Crypto_Hsm.c and StdRegMacros.h are different"
 #endif
#endif

/* Check if Crypto Hsm source file and Crypto configuration header file are of the same vendor */
#if (CRYPTO_HSMHOSTINIT_VENDOR_ID_C != CRYPTO_VENDOR_ID_CFG)
#error "Crypto_HsmHostInit.c and Crypto_Cfg.h have different vendor ids"
#endif

/* Check if Crypto Hsm source file and Crypto configuration header file are of the same Autosar version */
#if ((CRYPTO_HSMHOSTINIT_AR_RELEASE_MAJOR_VERSION_C != CRYPTO_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (CRYPTO_HSMHOSTINIT_AR_RELEASE_MINOR_VERSION_C != CRYPTO_AR_RELEASE_MINOR_VERSION_CFG) || \
     (CRYPTO_HSMHOSTINIT_AR_RELEASE_REVISION_VERSION_C != CRYPTO_AR_RELEASE_REVISION_VERSION_CFG) \
    )
#error "AutoSar Version Numbers of Crypto_HsmHostInit.c and Crypto_Cfg.h are different"
#endif

/* Check if Crypto Hsm source file and Crypto configuration header file are of the same Software version */
#if ((CRYPTO_HSMHOSTINIT_SW_MAJOR_VERSION_C != CRYPTO_SW_MAJOR_VERSION_CFG) || \
     (CRYPTO_HSMHOSTINIT_SW_MINOR_VERSION_C != CRYPTO_SW_MINOR_VERSION_CFG) || \
     (CRYPTO_HSMHOSTINIT_SW_PATCH_VERSION_C != CRYPTO_SW_PATCH_VERSION_CFG) \
    )
#error "Software Version Numbers of Crypto_HsmHostInit.c and Crypto_Cfg.h are different"
#endif

/* Check if Crypto Hsm source file and Crypto Hsm Token header file are of the same vendor */
#if (CRYPTO_HSMHOSTINIT_VENDOR_ID_C != CRYPTO_HSMTOKEN_VENDOR_ID)
#error "Crypto_HsmHostInit.c and Crypto_HsmToken.h have different vendor ids"
#endif

/* Check if Crypto Hsm source file and Crypto Hsm Token header file are of the same Autosar version */
#if ((CRYPTO_HSMHOSTINIT_AR_RELEASE_MAJOR_VERSION_C != CRYPTO_HSMTOKEN_AR_RELEASE_MAJOR_VERSION) || \
     (CRYPTO_HSMHOSTINIT_AR_RELEASE_MINOR_VERSION_C != CRYPTO_HSMTOKEN_AR_RELEASE_MINOR_VERSION) || \
     (CRYPTO_HSMHOSTINIT_AR_RELEASE_REVISION_VERSION_C != CRYPTO_HSMTOKEN_AR_RELEASE_REVISION_VERSION) \
    )
#error "AutoSar Version Numbers of Crypto_HsmHostInit.c and Crypto_HsmToken.h are different"
#endif

/* Check if Crypto Hsm source file and Crypto Hsm Token header file are of the same Software version */
#if ((CRYPTO_HSMHOSTINIT_SW_MAJOR_VERSION_C != CRYPTO_HSMTOKEN_SW_MAJOR_VERSION) || \
     (CRYPTO_HSMHOSTINIT_SW_MINOR_VERSION_C != CRYPTO_HSMTOKEN_SW_MINOR_VERSION) || \
     (CRYPTO_HSMHOSTINIT_SW_PATCH_VERSION_C != CRYPTO_HSMTOKEN_SW_PATCH_VERSION) \
    )
#error "Software Version Numbers of Crypto_HsmHostInit.c and Crypto_HsmToken.h are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define HSM_REG_BASE                 ((uint32)0x680000)

#define HSM_MAILBOX_IN_BASE          (HSM_REG_BASE)
#define HSM_MAILBOX_OUT_BASE         ((uint32)0x0000)
#define HSM_MAILBOX_SPACING_BYTES    ((uint32)0x0400)  // Actual mailbox size independent
#define HSM_FIRMWARE_RAM_BASE        ((uint32)0x4000 + HSM_REG_BASE)
#define HSM_MAILBOX_STAT             ((uint32)0x3F00 + HSM_REG_BASE)
#define HSM_MAILBOX_CTRL             ((uint32)0x3F00 + HSM_REG_BASE)
#define HSM_MAILBOX_LOCKOUT          ((uint32)0x3F10 + HSM_REG_BASE)
#define HSM_MODULE_STATUS            ((uint32)0x3FE0 + HSM_REG_BASE)
#define HSM_AIC_POL_CTRL             ((uint32)0x3E00 + HSM_REG_BASE)
#define HSM_AIC_TYPE_CTRL            ((uint32)0x3E04 + HSM_REG_BASE)
#define HSM_AIC_ENABLE_CTRL          ((uint32)0x3E08 + HSM_REG_BASE)
#define HSM_AIC_RAW_STAT             ((uint32)0x3E0C + HSM_REG_BASE)
#define HSM_AIC_ENABLE_STAT          ((uint32)0x3E10 + HSM_REG_BASE)
#define HSM_AIC_ACK                  ((uint32)0x3E10 + HSM_REG_BASE)
#define HSM_WAIT_TIMEOUT             ((uint32)4000000)
#define HSM_RAM_SIZE                 ((uint32)0x18000)
#define HSM_CRC24_BUSY               ((uint32)1U << 8)
#define HSM_CRC24_OK                 ((uint32)1U << 9)
#define HSM_FIRMWARE_WRITTEN         ((uint32)1U << 20)
#define HSM_FIRMWARE_CHECKS_DONE     ((uint32)1U << 22)
#define HSM_FIRMWARE_ACCEPTED        ((uint32)1U << 23)
#define HSM_FATAL_ERROR              ((uint32)1U << 31)
#define CRYPTO_OFFICER_ID            ((uint32)0x4F5A3647)

#define SAFETY_WRAP_CLK_BASE            ((uint32)0x600000)
#define SAFETY_WRAP_CLK_MUX_0_SET       (SAFETY_WRAP_CLK_BASE + (uint32)0x400)
#define SAFETY_WRAP_CLK_MUX_0_CLR       (SAFETY_WRAP_CLK_BASE + (uint32)0x800)
#define SAFETY_WARP_CLK_EB3_SET         (SAFETY_WRAP_CLK_BASE + (uint32)0x44c)
#define SAFETY_WARP_CLK_EB3_CLR         (SAFETY_WRAP_CLK_BASE + (uint32)0x84c)
#define SAFETY_WARP_SW_RST0_CLR         (SAFETY_WRAP_CLK_BASE + (uint32)0x920)
#define SAFETY_WARP_SW_RST3_CLR         (SAFETY_WRAP_CLK_BASE + (uint32)0x92c)

#define SAFETY_SEC_GLB_CPUUID0_REMAP    ((uint32)0x5583fc)
#define SAFETY_SEC_GLB_PPROT_CE_SEL     ((uint32)0x5583e4)

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION
==================================================================================================*/
#define CRYPTO_START_SEC_CODE
/**
* @violates @ref Crypto_HsmHost_c_REF_1 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_HsmHost_c_REF_2 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

static Std_ReturnType Crypto_HsmMailboxLink(const uint8 u8HsmMailboxNr)
{
    uint32 u32SetVal;
    uint32 u32GetVal;

    if (u8HsmMailboxNr < 1U || u8HsmMailboxNr > 4U) {
        return E_NOT_OK;
    }

    u32SetVal = (uint32)4U << ((u8HsmMailboxNr - 1U) * 4U);
    REG_WRITE32(HSM_MAILBOX_CTRL, u32SetVal);

    u32GetVal = REG_READ32(HSM_MAILBOX_STAT);
    if ((u32GetVal & u32SetVal) != u32SetVal) {
        return E_NOT_OK;
    }
    return E_OK;
}

static uint32 Crypto_HsmReadModuleStatus(void)
{
    return REG_READ32((const volatile uint32)HSM_MODULE_STATUS);
}

static Std_ReturnType Crypto_HsmMailboxUnlink(const uint8 u8HsmMailboxNr)
{
    uint32 u32SetVal;
    uint32 u32GetVal;

    if (u8HsmMailboxNr < 1U || u8HsmMailboxNr > 4U) {
        return E_NOT_OK;
    }
    u32SetVal = (uint32)8U << ((u8HsmMailboxNr - 1U) * 4U);
    REG_WRITE32(HSM_MAILBOX_CTRL, u32SetVal);
    u32GetVal = REG_READ32((const volatile uint32)HSM_MAILBOX_STAT);
    u32SetVal >>= 1;
    if ((u32GetVal & u32SetVal) != 0U) {
        return E_NOT_OK;
    }
    return E_OK;
}

#ifdef CRYPTO_FW_LOAD
static void Crypto_HsmWriteModuleStatus(uint32 u32Value)
{
    REG_WRITE32((volatile uint32)HSM_MODULE_STATUS, u32Value);
}

static Std_ReturnType Crypto_HsmMailboxCanWriteToken(const uint8 u8HsmMailboxNr)
{
    uint32 u32GetVal;
    uint32 u32Bit;

    if (u8HsmMailboxNr < 1 || u8HsmMailboxNr > 4) {
        return E_NOT_OK;
    }
    u32Bit = 1U << ((u8HsmMailboxNr - 1) * 4);
    u32GetVal = REG_READ32((const volatile uint32)HSM_MAILBOX_STAT);
    if ((u32GetVal & u32Bit) == 0) {
        return E_OK;
    }
    return E_NOT_OK;
}
#endif
Std_ReturnType Crypto_HsmMailboxCanReadToken(const uint8 u8HsmMailboxNr)
{
    uint32 u32GetVal;
    uint32 u32Bit;

    u32Bit = (uint32)2U << ((u8HsmMailboxNr - 1U) * 4U);
    u32GetVal = REG_READ32((const volatile uint32)HSM_MAILBOX_STAT);
    if ((u32GetVal & u32Bit) == 0U) {
        return E_NOT_OK;
    }
    return E_OK;
}

static void Crypto_HsmWriteU32Array(uint32 u32Addr, uint32 *pData, uint32 u32Cnt)
{
    uint32 *ptr = (uint32 *)u32Addr;
    uint32 i;
    for (i = 0; i < u32Cnt; i++) {
        ptr[i] = pData[i];
    }
}

static void Crypto_HsmWriteMailboxControl(uint32 u32Val, const uint8 u8HsmMailboxNr)
{
    REG_WRITE32(HSM_MAILBOX_CTRL, (u32Val << (u8HsmMailboxNr - 1U) * 4U));
}

static Std_ReturnType Crypto_HsmWriteAndSubmitToken(uint32 *pCommandToken, const uint8 u8HsmMailboxNr, uint32 u32Size)
{
    uint32 u32MailboxAddr = HSM_MAILBOX_IN_BASE;

    if (u8HsmMailboxNr < 1U || u8HsmMailboxNr > 4U) {
        return E_NOT_OK;
    }
    u32MailboxAddr += (HSM_MAILBOX_SPACING_BYTES * (uint32)(u8HsmMailboxNr - 1U));
    Crypto_HsmWriteU32Array(u32MailboxAddr, pCommandToken, u32Size);
    Crypto_HsmWriteMailboxControl(1, u8HsmMailboxNr);
    return E_OK;
}
#ifdef CRYPTO_FW_LOAD
static void Crypto_HsmWriteMailboxLockout(uint32 u32Val)
{
    REG_WRITE32(HSM_MAILBOX_LOCKOUT, u32Val);
}
#endif
Std_ReturnType Crypto_HsmMailboxReadToken(uint32 *pResultToken, const uint8 u8HsmMailboxNr)
{
    uint32 u32MailboxAddr = HSM_MAILBOX_IN_BASE;

    if (Crypto_HsmMailboxCanReadToken(u8HsmMailboxNr) == (Std_ReturnType)E_NOT_OK) {
        return E_NOT_OK;
    }
    u32MailboxAddr += (HSM_MAILBOX_SPACING_BYTES * (uint32)(u8HsmMailboxNr - 1U));
    Crypto_HsmWriteU32Array((uint32)pResultToken, (uint32 *)u32MailboxAddr, 64);
    Crypto_HsmWriteMailboxControl(2, u8HsmMailboxNr);
    return E_OK;
}

static Std_ReturnType Crypto_HsmWaitforResultToken(const uint8 u8HsmMailboxNr)
{
    uint32 i = 0;
    // Poll for output token available with sleep
    while (i < HSM_WAIT_TIMEOUT) {
        if (Crypto_HsmMailboxCanReadToken(u8HsmMailboxNr) == E_OK) {
            return E_OK;
        }
        i++;
    }
    return E_NOT_OK;
}

Std_ReturnType Crypto_HsmPhysicalTokenExchange(uint32 *pCommandToken, uint32 *pResultToken, const uint8 u8HsmMailboxNr, boolean bIsSync)
{
    if ((pCommandToken[0] & ((uint32)0xff << 24)) !=
        (uint32)(((uint32)HSMTOKEN_OPCODE_ASSETMANAGEMENT     << 24) |
                 ((uint32)HSMTOKEN_SUBCODE_PROVISIONRANDOMHUK << 28))) {
        pCommandToken[1] = CRYPTO_OFFICER_ID;
    }
    (void)Crypto_HsmWriteAndSubmitToken(pCommandToken, u8HsmMailboxNr, 64);
    if (bIsSync == TRUE) {
        do {
            // Wait for the result token to be available
            if (Crypto_HsmWaitforResultToken(u8HsmMailboxNr) == (Std_ReturnType)E_NOT_OK) {
                return E_NOT_OK;
            }
            // Read the result token from the OUT mailbox
            if (Crypto_HsmMailboxReadToken(pResultToken, u8HsmMailboxNr) ==  (Std_ReturnType)E_NOT_OK) {
                return E_NOT_OK;
            }
        } while ((pCommandToken[0] & 0xffffU) != (pResultToken[0] & 0xffffU));
    }
    return E_OK;
}
#ifdef CRYPTO_FW_LOAD
void Crypto_HsmFirmwareCopy(uint32 dst, uint32 src, uint32 n)
{
    memcpy((uint8*)dst, (uint8*)src, n);
}

static Std_ReturnType Crypto_HsmFirmwareload(uint32* pHsmFw, uint32 u32FwSize)
{
    uint32 nretries;
    uint32 u32Status;
    uint32 i = 0;
    Std_ReturnType RetVal = E_NOT_OK;

    do {
        u32Status = Crypto_HsmReadModuleStatus();
        i++;
        if (i > HSM_WAIT_TIMEOUT)
            return E_NOT_OK;
    } while ((u32Status & HSM_CRC24_BUSY) != 0);
    if (((u32Status & HSM_CRC24_OK) == 0) || ((u32Status & HSM_FATAL_ERROR) != 0)) {
        return E_NOT_OK;
    }
    if ((u32Status & HSM_FIRMWARE_ACCEPTED) != 0) {
        return E_OK;
    }
    RetVal = Crypto_HsmMailboxLink(HSM_MAILBOX_NR);
    if (E_NOT_OK == RetVal) {
        return E_NOT_OK;
    }
    RetVal = Crypto_HsmWriteAndSubmitToken(pHsmFw, HSM_MAILBOX_NR, 64);
    Crypto_HsmMailboxUnlink(HSM_MAILBOX_NR);
    if (E_NOT_OK == RetVal) {
        return E_NOT_OK;
    }
    Crypto_HsmFirmwareCopy(HSM_FIRMWARE_RAM_BASE, ((uint32)pHsmFw + 256), (u32FwSize - 256));
    Crypto_HsmWriteModuleStatus(HSM_FIRMWARE_WRITTEN);
    u32Status = Crypto_HsmReadModuleStatus();
    if (((u32Status & HSM_CRC24_OK) == 0) ||
        ((u32Status & HSM_FATAL_ERROR) != 0)) {
        return E_NOT_OK;
    }
    if ((u32Status & HSM_FIRMWARE_WRITTEN) == 0) {
        return E_NOT_OK;
    }
    for (nretries = 0x7FFFFFF; nretries && ((u32Status & HSM_FIRMWARE_CHECKS_DONE) == 0); nretries--) {
        u32Status = Crypto_HsmReadModuleStatus();
    }
    if ((u32Status & HSM_FIRMWARE_CHECKS_DONE) == 0) {
        return E_NOT_OK;
    }
    if ((u32Status & HSM_FIRMWARE_ACCEPTED) == HSM_FIRMWARE_ACCEPTED) {
        return E_OK;
    }

    return E_NOT_OK;
}

static Std_ReturnType Crypto_HsmFirmwareInit(uint32* pHsmFw, uint32 u32FwSize)
{
    Std_ReturnType RetVal = E_NOT_OK;

    RetVal = Crypto_HsmMailboxLink(HSM_MAILBOX_NR);
    if (E_NOT_OK == RetVal) {
        return E_NOT_OK;
    }

    RetVal = Crypto_HsmMailboxCanWriteToken(HSM_MAILBOX_NR);
    if (E_NOT_OK == RetVal) {
        return E_NOT_OK;
    }

    RetVal = Crypto_HsmFirmwareload(pHsmFw, u32FwSize);
    if (E_NOT_OK == RetVal) {
        return E_NOT_OK;
    }
    Crypto_HsmWriteMailboxLockout(0);

    return E_OK;
}

static void Crypto_HsmEnable(void)
{
    // clk_safe_ce_bus mux select 600m
    REG_WRITE32((volatile uint32)SAFETY_WRAP_CLK_MUX_0_SET, BIT(5));
    REG_WRITE32((volatile uint32)SAFETY_WRAP_CLK_MUX_0_CLR, BIT(4));
    // enalbe ce clks
    //pclk_safe_ce,clk_safe_ce_cnt,clk_safe_ce
    REG_WRITE32((volatile uint32)SAFETY_WARP_CLK_EB3_SET, BIT(9)|BIT(10)|BIT(11));

    // release ce rst
    // man_rst
    REG_WRITE32((volatile uint32)SAFETY_WARP_SW_RST0_CLR, BIT(7));
    //sw_prst, cnt_sw_rst, sw_rst, soft_sw_rst
    REG_WRITE32((volatile uint32)SAFETY_WARP_SW_RST0_CLR, (BIT(4)|BIT(5)|BIT(6)|BIT(8)));
}
#endif

static Std_ReturnType Crypto_HsmWaitReady(void)
{
    uint32 i = 0;
    uint32 u32Status;

    u32Status = Crypto_HsmReadModuleStatus();
    if ((u32Status & HSM_CRC24_OK) == 0U) {
        return E_NOT_OK;
    }
    for (i = 0x7FFFFFF; (i > 0U) && ((u32Status & HSM_FIRMWARE_CHECKS_DONE) == 0U); i--) {
        u32Status = Crypto_HsmReadModuleStatus();
    }
    if ((u32Status & HSM_FIRMWARE_ACCEPTED) == 0U) {
        return E_NOT_OK;
    }
    return E_OK;
}

Std_ReturnType Crypto_HsmInit(void)
{
    Std_ReturnType RetVal = E_NOT_OK;

#ifdef CRYPTO_FW_LOAD
    Crypto_HsmEnable();
    RetVal = Crypto_HsmFirmwareInit((uint32*)Crypto_HsmFw, sizeof(Crypto_HsmFw));
    if (E_NOT_OK == RetVal) {
        return E_NOT_OK;
    }
#endif
    RetVal = Crypto_HsmWaitReady();
    if ((Std_ReturnType)E_NOT_OK == RetVal) {
        return E_NOT_OK;
    }
    RetVal = Crypto_HsmMailboxLink(HSM_MAILBOX_NR);
    if ((Std_ReturnType)E_NOT_OK == RetVal) {
        return E_NOT_OK;
    }

    return E_OK;
}

Std_ReturnType Crypto_HsmDeInit(void)
{
    Std_ReturnType RetVal = E_NOT_OK;

    RetVal = Crypto_HsmMailboxUnlink(HSM_MAILBOX_NR);
    if ((Std_ReturnType)E_NOT_OK == RetVal) {
        return E_NOT_OK;
    }

    return E_OK;
}

#define CRYPTO_STOP_SEC_CODE
/**
* @violates @ref Crypto_HsmHost_c_REF_1 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_HsmHost_c_REF_2 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

#ifdef __cplusplus
}
#endif
