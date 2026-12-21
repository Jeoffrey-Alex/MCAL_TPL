/**
*   @file    CDD_Efuse.c
*   @version 1.0.0
*
*   @brief   AUTOSAR EFUSE - axera eFuse driver.
*   @details This file contains the functions defined by AutoSAR.
*
*   @addtogroup EFUSE
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : EFUSE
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
#include "Std_Types.h"
#include "StdRegMacros.h"
#include "Det.h"
#include "McalLib.h"
#include "Diag_Cfg.h"
#include "Efuse.h"
#if (CDD_EFUSE_STL == STD_ON)
#include "Efuse_stl.h"
#endif
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
                                        FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define EFSC0_BASE (0x6c0000U)
#define EFSC1_BASE (0x6c1000U)

#define EFSC0_BLK_MAX_ID 63U
#define EFSC1_BLK_MAX_ID 127U

#define EFSC_INTR_STATUS        (0x04U)
#define EFSC_INT_CLR            (0x18U)
#define EFSC_PASSWORD           (0x24U)
#define EFSC_PGM_VALUE          (0x30U)
#define EFSC_APB_CTRL           (0x3CU)
#define EFSC_EFS_START          (0x48U)
#define EFSC_SHADOW_0           (0x58U)

#define EFSC_PASS_WD            (0x61696370U)
#define EFSC_TIMEOUT            10000U
#define EFSC0_LOCK_BLK          31U
#define EFSC1_LOCK0_BLK         62U
#define EFSC1_LOCK1_BLK         63U
#define PGM_DONE_FLAG               (1U << 0)
#define AUTOSENSE_DONE_FLAG         (1U << 1)
#define AUTOSENSE_TIMEOUT_FLAG      (1U << 2)
#define BLK_LOCK_FLAG               (1U << 3)
#define WRITE_TWICE_FLAG            (1U << 4)
#define FALUT_DETECT_FLAG           (1U << 5)
/*==================================================================================================
                              LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/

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
#define EFUSE_START_SEC_CODE
/**
* @violates @ref Crypto_HsmHost_c_REF_1 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_HsmHost_c_REF_2 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Efuse_MemMap.h"

static Std_ReturnType Efuse_Ctrl_Init(uint32 u32BaseAddr)
{
    uint32 u32GetVal;

    u32GetVal = REG_READ32(u32BaseAddr + EFSC_INTR_STATUS);
    if ((u32GetVal & AUTOSENSE_TIMEOUT_FLAG) != 0U) {
        return E_NOT_OK;
    }
    return E_OK;
}

static Std_ReturnType _Efuse_Write(uint32 u32BaseAddr, uint32 u32Blk, uint32 u32Value)
{
    Std_ReturnType RetVal = E_NOT_OK;
    uint32 u32Val;
    uint32 i;

    u32Val = (u32Blk << 3);
    /*passwd*/
    REG_WRITE32(u32BaseAddr + EFSC_PASSWORD, EFSC_PASS_WD);
    /*pgm_value*/
    REG_WRITE32(u32BaseAddr + EFSC_PGM_VALUE, u32Value);
    /*apb ctrl blk_addr[18:3],mode[2:0] 0: pgm mode*/
    REG_WRITE32(u32BaseAddr + EFSC_APB_CTRL, u32Val);
    /*efs start*/
    REG_WRITE32(u32BaseAddr + EFSC_EFS_START, 1);
    /*clr efs start*/
    REG_WRITE32(u32BaseAddr + EFSC_EFS_START, 0);
    for (i = 0; i < EFSC_TIMEOUT; i++) {
        u32Val = REG_READ32(u32BaseAddr + EFSC_INTR_STATUS);
        if ((u32Val & PGM_DONE_FLAG) != 0U) {
            RetVal = E_OK;
            break;
        } else if ((u32Val & (BLK_LOCK_FLAG | WRITE_TWICE_FLAG | FALUT_DETECT_FLAG)) != 0U) {
            RetVal = E_NOT_OK;
            break;
        }
    }
    if (i >= EFSC_TIMEOUT) {
        RetVal = E_NOT_OK;
    }
    /*interrupt status clear*/
    REG_WRITE32(u32BaseAddr + EFSC_INT_CLR, 0x3f);
    /*passwd*/
    REG_WRITE32(u32BaseAddr + EFSC_PASSWORD, 0);
    /*clear pgm done*/
    REG_WRITE32(u32BaseAddr + EFSC_APB_CTRL, 0);
    return RetVal;
}
/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/
/**
* @brief            initializes Efuse
* @details          This function initializes the Efuse module.
*
* @param[in]        void
*
* @return           E_OK: initializes success
*                   E_NOT_OK: initializes failure
*/
Std_ReturnType Efuse_Init(void)
{
    Std_ReturnType RetVal = E_NOT_OK;

    RetVal = Efuse_Ctrl_Init(EFSC0_BASE);
    if (RetVal != E_OK) {
        return RetVal;
    }
    RetVal = Efuse_Ctrl_Init(EFSC1_BASE);
    if (RetVal != E_OK) {
        return RetVal;
    }
#if (CDD_EFUSE_STL == STD_ON)
    Efuse_StlInit();
#endif
    return RetVal;
}

/**
* @brief            read Efuse
* @details          This function read the Efuse module.
*
* @param[in]        u32Blk: efuse block
*
* @param[out]       pValue: read efuse block value
*
* @return           E_OK: read success
*                   E_NOT_OK: read failure
*/
Std_ReturnType Efuse_Read(uint32 u32Blk, uint32 *pValue)
{
    if (u32Blk <= EFSC0_BLK_MAX_ID) {
        *pValue = REG_READ32(EFSC0_BASE + EFSC_SHADOW_0 + u32Blk * 4U);
        return E_OK;
    }
    if (u32Blk <= EFSC1_BLK_MAX_ID) {
        *pValue = REG_READ32(EFSC1_BASE + EFSC_SHADOW_0 + (u32Blk - 64U) * 4U);
        return E_OK;
    }
    return E_NOT_OK;
}

/**
* @brief            Write Efuse
* @details          This function Write the Efuse module.
*
* @param[in]        u32Blk: efuse block
*                   u32Value: write efuse block value
*
* @return           E_OK: write success
*                   E_NOT_OK: write failure
*/
Std_ReturnType Efuse_Write(uint32 u32Blk, uint32 u32Value)
{
    if (u32Blk <= EFSC0_BLK_MAX_ID) {
        return _Efuse_Write(EFSC0_BASE, u32Blk, u32Value);
    }
    if (u32Blk <= EFSC1_BLK_MAX_ID) {
        return _Efuse_Write(EFSC1_BASE, u32Blk - 64U, u32Value);
    }
    return E_NOT_OK;
}

/**
* @brief            Lock Efuse
* @details          This function Lock the Efuse block.
*
* @param[in]        u32Blk: efuse block
*
* @return           E_OK: Lock success
*                   E_NOT_OK: Lock failure
*/
Std_ReturnType Efuse_Lock(uint32 u32Blk)
{
    uint32 u32Val;

    if (u32Blk <= EFSC0_BLK_MAX_ID) {
        if (u32Blk < EFSC0_LOCK_BLK) {
            u32Val = ((uint32)1U << u32Blk);
            return _Efuse_Write(EFSC0_BASE, EFSC0_LOCK_BLK, u32Val);
        } else {
            return E_NOT_OK;
        }
    }
    if (u32Blk <= EFSC1_BLK_MAX_ID) {
        u32Blk = u32Blk-64U;
        if (u32Blk < 32U) {
            u32Val = ((uint32)1U << u32Blk);
            return _Efuse_Write(EFSC1_BASE, EFSC1_LOCK0_BLK, u32Val);
        } else {
            u32Val = ((uint32)1U << (u32Blk-32U));
            return _Efuse_Write(EFSC1_BASE, EFSC1_LOCK1_BLK, u32Val);
        }
    }
    return E_NOT_OK;
}
#define EFUSE_STOP_SEC_CODE
/**
* @violates @ref Crypto_HsmHost_c_REF_1 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_HsmHost_c_REF_2 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Efuse_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */

