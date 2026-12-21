/**
*   @file    CDD_Firewall.c
*   @version 1.0.0
*
*   @brief   AUTOSAR FIREWALL - axera firewall driver.
*   @details This file contains the functions defined by AutoSAR.
*
*   @addtogroup FW
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : FIREWALL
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
#include "Firewall.h"
#include "Diag_Cfg.h"
#if (CDD_FW_STL == STD_ON)
#include "Firewall_stl.h"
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
#define FIREALL0_BASE           (0x544000U)
#define FIREALL1_BASE           (0x548000U)
#define FIREALL2_BASE           (0x54c000U)
#define SAFETY_GLB_BASE         (0x601000U)

/* each set of region setting regs size */
#define REGION_SETTING_REG_SIZE 128U
/* each set of master setting regs size */
#define MASTER_SETTING_REG_SIZE 4U

#define REGION_SETTING_REG(GRP_BASE)            (GRP_BASE)
#define MASTER_SETTING_REG(GRP_BASE)            ((GRP_BASE) + 0x2000U)
#define CFG_REG(GRP_BASE)                       ((GRP_BASE) + 0x2400U)
#define PORT_ERROR_STATUS_INT_REG(GRP_BASE)     ((GRP_BASE) + 0x2800U)

#define CHOSEN_MASTER_ID(GRP_BASE)              MASTER_SETTING_REG(GRP_BASE)

#define REGION_START(GRP_BASE)                  REGION_SETTING_REG(GRP_BASE)
#define REGION_END(GRP_BASE)                    (REGION_SETTING_REG(GRP_BASE) + 0x4U)
#define REGION_EN(GRP_BASE)                     (REGION_SETTING_REG(GRP_BASE) + 0x8U)
#define REGION_PERMITTED_MASTER0(GRP_BASE)      (REGION_SETTING_REG(GRP_BASE) + 0xCU)
#define REGION_WRITE_CONTROL0(GRP_BASE)         (REGION_SETTING_REG(GRP_BASE) + 0x24U)
#define REGION_IGNORE_MASTER_PROT0(GRP_BASE)    (REGION_SETTING_REG(GRP_BASE) + 0x3CU)
#define REGION_UPD_PRMTD_MASTER(GRP_BASE)       (REGION_SETTING_REG(GRP_BASE) + 0x54U)

#define AUTO_CLK_GATING(GRP_BASE)               (CFG_REG(GRP_BASE) + 0xCU)

#define PORT_INT_MASK(GRP_BASE)                 (PORT_ERROR_STATUS_INT_REG(GRP_BASE) + 0x8U)

#define BIT_FIREWALL_AUTO_CLK_GATE_EN           (1U << 0)
#define BIT_FIREWALL_REGION_EN                  (1U << 0)

#define BIT_ILLEGAL_WR_ALARM                    (1U << 0)
#define BIT_ILLEGAL_RD_ALARM                    (1U << 1)
#define SAFETY_WRAP_CK_RST_BASE                 (0x600000U)
#define SAFETY_WRAP_CLK_EB_0_SET_ADDR           (SAFETY_WRAP_CK_RST_BASE + 0x440U)
#define SAFETY_WRAP_CLK_EB_0_CLR_ADDR           (SAFETY_WRAP_CK_RST_BASE + 0x840U)
#define SAFETY_WRAP_SW_RST1_SET_ADDR            (SAFETY_WRAP_CK_RST_BASE + 0x524U)
#define SAFETY_WRAP_SW_RST1_CLR_ADDR            (SAFETY_WRAP_CK_RST_BASE + 0x924U)
#define BIT_PLCK_FW0_EB_SET                     ((uint32)1U << 27)
#define BIT_PLCK_FW1_EB_SET                     ((uint32)1U << 28)
#define BIT_PLCK_FW2_EB_SET                     ((uint32)1U << 29)
#define BIT_PLCK_FW0_RST_SET                    ((uint32)1U << 5)
#define BIT_PLCK_FW1_RST_SET                    ((uint32)1U << 6)
#define BIT_PLCK_FW2_RST_SET                    ((uint32)1U << 7)

#define SEMA_ADDR_4K_REG                        (0x558408U)
#define SEMA_INT_MASK_REG                       (0x558440U)
#define SEMA_PROT_SW_REG                        (0x558458U)
#define SEMA_CFG_REG                            (0x558464U)

#define SAFETY_FAB_INT_MASK_REG                 (SAFETY_GLB_BASE + 0xf0U)
/*==================================================================================================
                              LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/**
* @brief This type definition holds the Firewall Master configuration data.
*
* @implements   Uart_ConfigType_structure
*/
typedef struct {
    /**< @brief  Master Firewall base addr */
    uint32 u32FirewallBase;
    /**< @brief  Master ID */
    uint8 u8MasterID;
    /**< @brief  Master index in FireWall */
    uint8 u8MasterIndex;
} Firewall_Master_ConfigType;

/*==================================================================================================
*                                      LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL CONSTANTS
==================================================================================================*/
#define FIREWALL_START_SEC_CONST_UNSPECIFIED
/**
* @violates @ref Firewall_c_REF_1 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Firewall_c_REF_2 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Firewall_MemMap.h"
static const Firewall_Master_ConfigType Fw_Masters[] = {
    {FIREALL0_BASE, FIREWALL_MASTER_ID_CPU_CA55, 0},
    {FIREALL0_BASE, FIREWALL_MASTER_ID_FLASH_EMMC, 1},
    {FIREALL0_BASE, FIREWALL_MASTER_ID_PER_DMA_PER, 2},
    {FIREALL0_BASE, FIREWALL_MASTER_ID_PER_RGMI, 3},
    {FIREALL1_BASE, FIREWALL_MASTER_ID_SAFETY_R5F0, 0},
    {FIREALL1_BASE, FIREWALL_MASTER_ID_SAFETY_R5F1, 1},
    {FIREALL1_BASE, FIREWALL_MASTER_ID_SAFETY_CE, 2},
    {FIREALL1_BASE, FIREWALL_MASTER_ID_SAFETY_DMA_PER, 3},
    {FIREALL1_BASE, FIREWALL_MASTER_ID_SAFETY_AXDMA, 4},
    {FIREALL1_BASE, FIREWALL_MASTER_ID_SAFETY_CRC_ENGINE, 5},
    {FIREALL1_BASE, FIREWALL_MASTER_ID_SAFETY_GZIP, 6},
    {FIREALL1_BASE, FIREWALL_MASTER_ID_SAFETY_RGMII, 7},
    {FIREALL1_BASE, FIREWALL_MASTER_ID_SAFETY_SPI2AXI, 8},
    {FIREALL1_BASE, FIREWALL_MASTER_ID_SAFETY_DAP, 9},
    {FIREALL1_BASE, FIREWALL_MASTER_ID_CPU_CA55, 10},
    {FIREALL1_BASE, FIREWALL_MASTER_ID_FLASH_EMMC, 11},
    {FIREALL1_BASE, FIREWALL_MASTER_ID_PER_DMA_PER, 12},
    {FIREALL1_BASE, FIREWALL_MASTER_ID_PER_RGMI, 13},
    {FIREALL2_BASE, FIREWALL_MASTER_ID_SAFETY_R5F0, 0},
    {FIREALL2_BASE, FIREWALL_MASTER_ID_SAFETY_R5F1, 1},
    {FIREALL2_BASE, FIREWALL_MASTER_ID_SAFETY_CE, 2},
    {FIREALL2_BASE, FIREWALL_MASTER_ID_SAFETY_DMA_PER, 3},
    {FIREALL2_BASE, FIREWALL_MASTER_ID_SAFETY_AXDMA, 4},
    {FIREALL2_BASE, FIREWALL_MASTER_ID_SAFETY_CRC_ENGINE, 5},
    {FIREALL2_BASE, FIREWALL_MASTER_ID_SAFETY_GZIP, 6},
    {FIREALL2_BASE, FIREWALL_MASTER_ID_SAFETY_RGMII, 7},
};

#define FIREWALL_STOP_SEC_CONST_UNSPECIFIED
/**
* @violates @ref Firewall_c_REF_1 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Firewall_c_REF_2 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Firewall_MemMap.h"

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
#define FIREWALL_START_SEC_CODE
/**
* @violates @ref Firewall_c_REF_1 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Firewall_c_REF_2 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Firewall_MemMap.h"

static void firewall_pclk_enable(boolean enable)
{
    uint32 val;

    val = BIT_PLCK_FW0_EB_SET | BIT_PLCK_FW1_EB_SET | BIT_PLCK_FW2_EB_SET;
    if (enable == TRUE) {
        REG_WRITE32(SAFETY_WRAP_CLK_EB_0_SET_ADDR, val);
    } else {
        REG_WRITE32(SAFETY_WRAP_CLK_EB_0_CLR_ADDR, val);
    }
}

static void firewall_sw_rst(boolean enable)
{
    uint32 val;

    val = BIT_PLCK_FW0_RST_SET | BIT_PLCK_FW1_RST_SET | BIT_PLCK_FW2_RST_SET;
    if (enable == TRUE) {
        REG_WRITE32(SAFETY_WRAP_SW_RST1_SET_ADDR, val);
    } else {
        REG_WRITE32(SAFETY_WRAP_SW_RST1_CLR_ADDR, val);
    }
}

static void firewall_region_enable(uint32 grp_base, uint32 region, boolean enable)
{
    if (enable == TRUE)
       REG_WRITE32(REGION_EN(grp_base) + region * REGION_SETTING_REG_SIZE, BIT_FIREWALL_REGION_EN);
    else
       REG_WRITE32(REGION_EN(grp_base) + region * REGION_SETTING_REG_SIZE, 0);
}

static void firewall_init_masters(void)
{
    uint32 i = 0;

    for(i = 0; i < ARRAY_SIZE(Fw_Masters); i++)
    {
        REG_WRITE32(CHOSEN_MASTER_ID(Fw_Masters[i].u32FirewallBase) + ((uint32)(Fw_Masters[i].u8MasterIndex * MASTER_SETTING_REG_SIZE)),
                        Fw_Masters[i].u8MasterID);
    }
}

static void firewall_auto_clk_gateing(boolean enable)
{
    uint32 i = 0;

    for(i = 0; i < ARRAY_SIZE(Fw_Masters); i++)
    {
        if (enable == TRUE) {
            REG_WRITE32(AUTO_CLK_GATING(Fw_Masters[i].u32FirewallBase),
                            BIT_FIREWALL_AUTO_CLK_GATE_EN);
        } else {
            REG_WRITE32(AUTO_CLK_GATING(Fw_Masters[i].u32FirewallBase),
                            0);
        }
    }
}

static uint32 firewall_master_index_switch(uint32 u32FirewallBase, uint32 u32MasterMask)
{
    uint32 i = 0;
    uint32 u32RegionMaster = 0;

    for(i = 0; i < ARRAY_SIZE(Fw_Masters); i++)
    {
        if (u32FirewallBase == Fw_Masters[i].u32FirewallBase) {
            if ((((uint32)1U << Fw_Masters[i].u8MasterID) & u32MasterMask) != 0U) {
                u32RegionMaster |= ((uint32)1U << Fw_Masters[i].u8MasterIndex);
            }
        }
    }

    return u32RegionMaster;
}

/**
* @brief            Firewall config
* @details          This function config the Firewall module.
*
* @param[in]        pConfigPtr: Pointer to Firewall driver configuration set
*
* @return           E_OK: config success
*                   E_NOT_OK: config failure
*/
static Std_ReturnType Firewall_Config(const Firewall_ConfigType *const pConfigPtr)
{
    const Firewall_Region_ConfigType *pRegionConfig;
    uint8 u8Regions;
    uint8 i;
    uint32 u32FirewallBase;
    uint32 u32RegionIndex;

    if (NULL_PTR == pConfigPtr) {
        return E_NOT_OK;
    }
    u8Regions = pConfigPtr->u8NoOfRegion;
    for (i = 0; i < u8Regions; i++) {
        pRegionConfig = &(pConfigPtr->pRegionConfig[i]);
        if (pRegionConfig->u32FirewallIndex == (uint32)FIREWALL_0) {
            u32FirewallBase = FIREALL0_BASE;
        } else if (pRegionConfig->u32FirewallIndex == (uint32)FIREWALL_1) {
            u32FirewallBase = FIREALL1_BASE;
        } else if (pRegionConfig->u32FirewallIndex == (uint32)FIREWALL_2) {
            u32FirewallBase = FIREALL2_BASE;
        } else {
            return E_NOT_OK;
        }
        u32RegionIndex = pRegionConfig->u32RegionIndex;
        /* set region start and end */
        REG_WRITE32(REGION_START(u32FirewallBase) + u32RegionIndex * REGION_SETTING_REG_SIZE,
                        pRegionConfig->u32RegionStart4KB);
        REG_WRITE32(REGION_END(u32FirewallBase) + u32RegionIndex * REGION_SETTING_REG_SIZE,
                        pRegionConfig->u32RegionEnd4KB);
        /* region permitted master */
        REG_WRITE32(REGION_PERMITTED_MASTER0(u32FirewallBase) + u32RegionIndex * REGION_SETTING_REG_SIZE,
                        firewall_master_index_switch(u32FirewallBase, pRegionConfig->u32RegionPermittedMaster));
        /* control region access write permission */
        REG_WRITE32(REGION_WRITE_CONTROL0(u32FirewallBase) + u32RegionIndex * REGION_SETTING_REG_SIZE,
                        firewall_master_index_switch(u32FirewallBase, pRegionConfig->u32RegionMasterWriteControl));
        /* control whether current region ignore master transfer's security attribute */
        REG_WRITE32(REGION_IGNORE_MASTER_PROT0(u32FirewallBase) + u32RegionIndex * REGION_SETTING_REG_SIZE,
                        firewall_master_index_switch(u32FirewallBase, pRegionConfig->u32RegionIgnoreMasterProt));
        /* update */
        REG_WRITE32(REGION_UPD_PRMTD_MASTER(u32FirewallBase) + u32RegionIndex * REGION_SETTING_REG_SIZE, 1);
    }

    return E_OK;
}
/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/
/**
* @brief            initializes Firewall
* @details          This function initializes the Firewall module.
*
* @param[in]        pConfigPtr: Pointer to Firewall driver configuration set
*
* @return           E_OK: config success
*                   E_NOT_OK: config failure
*/
Std_ReturnType Firewall_Init(const Firewall_ConfigType *const pConfigPtr)
{
    if (NULL_PTR == pConfigPtr) {
        return E_NOT_OK;
    }
    firewall_pclk_enable(TRUE);
    firewall_sw_rst(FALSE);
    firewall_init_masters();
    firewall_auto_clk_gateing(TRUE);
    /* mask firewall safe fab int */
    REG_WRITE32(SAFETY_FAB_INT_MASK_REG, 0xc00);
#if (CDD_FW_STL == STD_ON)
    Firewall_StlInit(pConfigPtr->pCallback);
#endif
    return Firewall_Config(pConfigPtr);
}

/**
* @brief            Firewall enable
* @details          This function enable the Firewall module.
*
* @param[in]        pConfigPtr: Pointer to Firewall driver configuration set
*
* @return           E_OK: enable success
*                   E_NOT_OK: enable failure
*/
Std_ReturnType Firewall_Enable(const Firewall_ConfigType *const pConfigPtr)
{
    const Firewall_Region_ConfigType *pRegionConfig;
    uint8 u8Regions;
    uint8 i;
    uint32 u32FirewallBase;
    uint32 u32RegionIndex;

    if (NULL_PTR == pConfigPtr) {
        return E_NOT_OK;
    }
    u8Regions = pConfigPtr->u8NoOfRegion;
    for (i = 0; i < u8Regions; i++) {
        pRegionConfig = &(pConfigPtr->pRegionConfig[i]);
        if (pRegionConfig->u32FirewallIndex == (uint32)FIREWALL_0) {
            u32FirewallBase = FIREALL0_BASE;
        } else if (pRegionConfig->u32FirewallIndex == (uint32)FIREWALL_1) {
            u32FirewallBase = FIREALL1_BASE;
        } else if (pRegionConfig->u32FirewallIndex == (uint32)FIREWALL_2) {
            u32FirewallBase = FIREALL2_BASE;
        } else {
            return E_NOT_OK;
        }
        u32RegionIndex = pRegionConfig->u32RegionIndex;
        /* region en */
        firewall_region_enable(u32FirewallBase, u32RegionIndex, TRUE);
    }

    return E_OK;
}

/**
* @brief            Firewall disable
* @details          This function disable the Firewall module.
*
* @param[in]        pConfigPtr: Pointer to Firewall driver configuration set
*
* @return           E_OK: disable success
*                   E_NOT_OK: disable failure
*/
Std_ReturnType Firewall_Disable(const Firewall_ConfigType *const pConfigPtr)
{
    const Firewall_Region_ConfigType *pRegionConfig;
    uint8 u8Regions;
    uint8 i;
    uint32 u32FirewallBase;
    uint32 u32RegionIndex;

    if (NULL_PTR == pConfigPtr) {
        return E_NOT_OK;
    }
    u8Regions = pConfigPtr->u8NoOfRegion;
    for (i = 0; i < u8Regions; i++) {
        pRegionConfig = &(pConfigPtr->pRegionConfig[i]);
        if (pRegionConfig->u32FirewallIndex == (uint32)FIREWALL_0) {
            u32FirewallBase = FIREALL0_BASE;
        } else if (pRegionConfig->u32FirewallIndex == (uint32)FIREWALL_1) {
            u32FirewallBase = FIREALL1_BASE;
        } else if (pRegionConfig->u32FirewallIndex == (uint32)FIREWALL_2) {
            u32FirewallBase = FIREALL2_BASE;
        } else {
            return E_NOT_OK;
        }
        u32RegionIndex = pRegionConfig->u32RegionIndex;
        /* region en */
        firewall_region_enable(u32FirewallBase, u32RegionIndex, FALSE);
    }

    return E_OK;
}

/**
* @brief            Sema enable
* @details          This function enable/disable the Sema module.
*
* @param[in]        enable: true/false
*
* @return           none
*/
void Sema_Enable(boolean enable)
{
	if (enable == TRUE) {
		REG_WRITE32(SEMA_CFG_REG, 0x1);
	} else {
		REG_WRITE32(SEMA_CFG_REG, 0x0);
	}
}

/**
* @brief            Sema Region Config
* @details          This function Config the Sema region.
*
* @param[in]        u32RegionMask: bit[0-15] represent every iram 4K,total 64KB
*
* @return           none
*/
void Sema_RegionConfig(uint32 u32RegionMask)
{
	REG_WRITE32(SEMA_ADDR_4K_REG, u32RegionMask);
	REG_WRITE32(SEMA_INT_MASK_REG, 0x0);
	REG_WRITE32(SEMA_PROT_SW_REG, 0x0);
}

#define FIREWALL_STOP_SEC_CODE
/**
* @violates @ref Firewall_c_REF_1 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Firewall_c_REF_2 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Firewall_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */

