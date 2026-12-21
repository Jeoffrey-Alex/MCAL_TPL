/**
*   @file    Reg_eSys_Fls.h
*   @version 1.0.0
*
*   @brief   AUTOSAR FLS - Fls low level driver register defines.
*   @details The description of the registers of the FLS module.
*
*   @addtogroup FLS
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : FLS
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/


#ifndef REG_ESYS_FLS_H__
#define REG_ESYS_FLS_H__

#ifdef __cplusplus
extern "C"{
#endif

#include "Reg_eSys.h"
#include "StdRegMacros.h"

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define REG_ESYS_FLS_MODULE_ID                       92
#define REG_ESYS_FLS_VENDOR_ID                       212
#define REG_ESYS_FLS_AR_RELEASE_MAJOR_VERSION        4
#define REG_ESYS_FLS_AR_RELEASE_MINOR_VERSION        4
#define REG_ESYS_FLS_AR_RELEASE_REVISION_VERSION     0
#define REG_ESYS_FLS_SW_MAJOR_VERSION                1
#define REG_ESYS_FLS_SW_MINOR_VERSION                0
#define REG_ESYS_FLS_SW_PATCH_VERSION                0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if this header file and Reg_eSys.h are of the same vendor */
#if (REG_ESYS_FLS_VENDOR_ID != REG_ESYS_VENDOR_ID)
    #error "Reg_eSys_Fls.h and Reg_eSys.h have different vendor ids"
#endif

#if (( REG_ESYS_FLS_AR_RELEASE_MAJOR_VERSION    != REG_ESYS_AR_RELEASE_MAJOR_VERSION) || \
     ( REG_ESYS_FLS_AR_RELEASE_MINOR_VERSION    != REG_ESYS_AR_RELEASE_MINOR_VERSION) || \
     ( REG_ESYS_FLS_AR_RELEASE_REVISION_VERSION != REG_ESYS_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Reg_eSys_Fls.h and Reg_eSys.h are different"
#endif

/* Check if this header file and StdRegMacros.h are of the same vendor */
#if (REG_ESYS_FLS_VENDOR_ID != STDREGMACROS_VENDOR_ID)
    #error "Reg_eSys_Fls.h and StdRegMacros.h have different vendor ids"
#endif

#if (( REG_ESYS_FLS_AR_RELEASE_MAJOR_VERSION    != STDREGMACROS_AR_RELEASE_MAJOR_VERSION) || \
     ( REG_ESYS_FLS_AR_RELEASE_MINOR_VERSION    != STDREGMACROS_AR_RELEASE_MINOR_VERSION) || \
     ( REG_ESYS_FLS_AR_RELEASE_REVISION_VERSION != STDREGMACROS_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Reg_eSys_Fls.h and StdRegMacros.h are different"
#endif
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/
#define FLS_START_SEC_CONST_32
/*
* @violates @ref Reg_eSys_Fls_h_REF_2 Precautions shall be taken in order to prevent the contents of a header
* file being included twice.
*/
 #include "Fls_MemMap.h"

#define FLS_STOP_SEC_CONST_32
/*
* @violates @ref Reg_eSys_Fls_h_REF_2 Precautions shall be taken in order to prevent the contents of a header
* file being included twice.
*/
 #include "Fls_MemMap.h"
 /*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/************************* IP [flash_sys ospi] **************************/
#define FLASH_SYS_OSPI_BASE                 (0xC040000U)
#define PIN_MUX_G9_BASE                     (0xC017000U)
/************************* IP [flash_sys gpio] **************************/
#define GPIO6_BASE                          (0xC015000U)
/************************* clk/rst/glb [flash_sys] *******************************/
/* flash_sys_ck_rst */
#define FLASH_SYS_CK_RST_BASE               (0xC001000U)
#define FLASH_SYS_CLK_RST_BASE              FLASH_SYS_CK_RST_BASE

#define FLASH_SYS_CK_RST_MUX0               (FLASH_SYS_CK_RST_BASE + 0x0U)
#define FLASH_SYS_CK_RST_MUX0_SET           (FLASH_SYS_CK_RST_BASE + 0x400U)
#define FLASH_SYS_CK_RST_MUX0_CLR           (FLASH_SYS_CK_RST_BASE + 0x800U)
#define FLASH_SYS_CK_RST_M_EB_SET           (FLASH_SYS_CK_RST_BASE + 0x420U)
#define FLASH_SYS_CK_RST_M_EB_CLR           (FLASH_SYS_CK_RST_BASE + 0x820U)
#define FLASH_SYS_CK_RST_G_EB_SET           (FLASH_SYS_CK_RST_BASE + 0x440U)
#define FLASH_SYS_CK_RST_G_EB_CLR           (FLASH_SYS_CK_RST_BASE + 0x840U)
#define FLASH_SYS_CK_RST_SW_RST0_SET        (FLASH_SYS_CK_RST_BASE + 0x520U)
#define FLASH_SYS_CK_RST_SW_RST0_CLR        (FLASH_SYS_CK_RST_BASE + 0x920U)
#define PCLK_FLASH_PINMUX_EB_SHIFT          (13U)
#define PCLK_FLASH_PINMUX_RST_SHIFT         (14U)

#define FLASH_SYS_CLK_RST_CLK_G_EB0         (0x40U)
#define FLASH_SYS_CLK_RST_SW_RST_0          (0x120U)
#endif /* REG_ESYS_FLS_H__ */
