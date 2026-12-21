/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Ecm
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/**
*   @file
*   @implements Ecm_Cfg.c_Artifact
*   @addtogroup ECM_DRIVER_CONFIGURATION Ecm Driver Configuration
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Ecm_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

#define ECM_START_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref ECM_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref ECM_CFG_REF_2 Repeated include file MemMap.h
*/
#include "Ecm_MemMap.h"

// BEGIN ECM ARRAY
Ecm_ChannelConfigType Ecm_SafetyConfigType[] = {
    {
        .pName = "debounce_channel",
        .u16ChannelId = 0,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "reserve",
        .u16ChannelId = 1,
        .u8Enable = 0,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },

    /* name: safety_ocm
    * 描述: safety ocm
    */
    {
        .pName = "safety_ocm_correct",
        .u16ChannelId = 2,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_ocm_uncorrect",
        .u16ChannelId = 3,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: iram
    * 描述: iram
    */
    {
        .pName = "iram_correct",
        .u16ChannelId = 4,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "iram_uncorrect",
        .u16ChannelId = 5,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: fcu
    * 描述: fcu
    */
    {
        .pName = "fcu_correct",
        .u16ChannelId = 6,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "fcu_uncorrect",
        .u16ChannelId = 7,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: dma_top
    * 描述: dma_top
    */
    {
        .pName = "dma_top_correct",
        .u16ChannelId = 8,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "dma_top_uncorrect",
        .u16ChannelId = 9,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: ax_dma_per
    * 描述: ax_dma_per
    */
    {
        .pName = "ax_dma_per_correct",
        .u16ChannelId = 10,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "ax_dma_per_uncorrect",
        .u16ChannelId = 11,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: mem_qspi_tx
    * 描述: mem qspi_tx
    */
    {
        .pName = "mem_qspi_tx_correct",
        .u16ChannelId = 12,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "mem_qspi_tx_uncorrect",
        .u16ChannelId = 13,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: mem_qspi_rx
    * 描述: mem qspi_rx
    */
    {
        .pName = "mem_qspi_rx_correct",
        .u16ChannelId = 14,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "mem_qspi_rx_uncorrect",
        .u16ChannelId = 15,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: pwm1_0
    * 描述: pwm
    */
    {
        .pName = "pwm1_0_correct",
        .u16ChannelId = 16,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "pwm1_0_uncorrect",
        .u16ChannelId = 17,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: pwm1_1
    * 描述: pwm
    */
    {
        .pName = "pwm1_1_correct",
        .u16ChannelId = 18,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "pwm1_1_uncorrect",
        .u16ChannelId = 19,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: pwm1_2
    * 描述: pwm
    */
    {
        .pName = "pwm1_2_correct",
        .u16ChannelId = 20,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "pwm1_2_uncorrect",
        .u16ChannelId = 21,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: pwm1_3
    * 描述: pwm
    */
    {
        .pName = "pwm1_3_correct",
        .u16ChannelId = 22,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "pwm1_3_uncorrect",
        .u16ChannelId = 23,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: pwm1_4
    * 描述: pwm
    */
    {
        .pName = "pwm1_4_correct",
        .u16ChannelId = 24,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "pwm1_4_uncorrect",
        .u16ChannelId = 25,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: pwm1_5
    * 描述: pwm
    */
    {
        .pName = "pwm1_5_correct",
        .u16ChannelId = 26,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "pwm1_5_uncorrect",
        .u16ChannelId = 27,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: pwm1_6
    * 描述: pwm
    */
    {
        .pName = "pwm1_6_correct",
        .u16ChannelId = 28,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "pwm1_6_uncorrect",
        .u16ChannelId = 29,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: pwm1_7
    * 描述: pwm
    */
    {
        .pName = "pwm1_7_correct",
        .u16ChannelId = 30,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "pwm1_7_uncorrect",
        .u16ChannelId = 31,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: pwm2_0
    * 描述: pwm
    */
    {
        .pName = "pwm2_0_correct",
        .u16ChannelId = 32,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "pwm2_0_uncorrect",
        .u16ChannelId = 33,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: pwm2_1
    * 描述: pwm
    */
    {
        .pName = "pwm2_1_correct",
        .u16ChannelId = 34,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "pwm2_1_uncorrect",
        .u16ChannelId = 35,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: pwm2_2
    * 描述: pwm
    */
    {
        .pName = "pwm2_2_correct",
        .u16ChannelId = 36,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "pwm2_2_uncorrect",
        .u16ChannelId = 37,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: pwm2_3
    * 描述: pwm
    */
    {
        .pName = "pwm2_3_correct",
        .u16ChannelId = 38,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "pwm2_3_uncorrect",
        .u16ChannelId = 39,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: pwm2_4
    * 描述: pwm
    */
    {
        .pName = "pwm2_4_correct",
        .u16ChannelId = 40,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "pwm2_4_uncorrect",
        .u16ChannelId = 41,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: pwm2_5
    * 描述: pwm
    */
    {
        .pName = "pwm2_5_correct",
        .u16ChannelId = 42,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "pwm2_5_uncorrect",
        .u16ChannelId = 43,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: pwm2_6
    * 描述: pwm
    */
    {
        .pName = "pwm2_6_correct",
        .u16ChannelId = 44,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "pwm2_6_uncorrect",
        .u16ChannelId = 45,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: pwm2_7
    * 描述: pwm
    */
    {
        .pName = "pwm2_7_correct",
        .u16ChannelId = 46,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "pwm2_7_uncorrect",
        .u16ChannelId = 47,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_rgmii_0
    * 描述: fab
    */
    {
        .pName = "safety_rgmii_0_correct",
        .u16ChannelId = 48,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_rgmii_0_uncorrect",
        .u16ChannelId = 49,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_r5f_1_m
    * 描述: fab
    */
    {
        .pName = "safety_r5f_1_m_correct",
        .u16ChannelId = 50,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_r5f_1_m_uncorrect",
        .u16ChannelId = 51,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_r5f_1_llpp
    * 描述: fab
    */
    {
        .pName = "safety_r5f_1_llpp_correct",
        .u16ChannelId = 52,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_r5f_1_llpp_uncorrect",
        .u16ChannelId = 53,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_r5f_0_m
    * 描述: fab
    */
    {
        .pName = "safety_r5f_0_m_correct",
        .u16ChannelId = 54,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_r5f_0_m_uncorrect",
        .u16ChannelId = 55,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_r5f_0_llpp
    * 描述: fab
    */
    {
        .pName = "safety_r5f_0_llpp_correct",
        .u16ChannelId = 56,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_r5f_0_llpp_uncorrect",
        .u16ChannelId = 57,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_mcu1_slv
    * 描述: fab
    */
    {
        .pName = "safety_mcu1_slv_correct",
        .u16ChannelId = 58,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_mcu1_slv_uncorrect",
        .u16ChannelId = 59,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_mcu0_slv
    * 描述: fab
    */
    {
        .pName = "safety_mcu0_slv_correct",
        .u16ChannelId = 60,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_mcu0_slv_uncorrect",
        .u16ChannelId = 61,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_iram
    * 描述: fab
    */
    {
        .pName = "safety_iram_correct",
        .u16ChannelId = 62,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_iram_uncorrect",
        .u16ChannelId = 63,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_ocm
    * 描述: fab
    */
    {
        .pName = "safety_ocm_correct",
        .u16ChannelId = 64,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_ocm_uncorrect",
        .u16ChannelId = 65,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_gzip
    * 描述: fab
    */
    {
        .pName = "safety_gzip_correct",
        .u16ChannelId = 66,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_gzip_uncorrect",
        .u16ChannelId = 67,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_gic400_2
    * 描述: fab
    */
    {
        .pName = "safety_gic400_2_correct",
        .u16ChannelId = 68,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_gic400_2_uncorrect",
        .u16ChannelId = 69,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_gic400_1
    * 描述: fab
    */
    {
        .pName = "safety_gic400_1_correct",
        .u16ChannelId = 70,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_gic400_1_uncorrect",
        .u16ChannelId = 71,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_ddr
    * 描述: fab
    */
    {
        .pName = "safety_ddr_correct",
        .u16ChannelId = 72,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_ddr_uncorrect",
        .u16ChannelId = 73,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_ce_key
    * 描述: fab
    */
    {
        .pName = "safety_ce_key_correct",
        .u16ChannelId = 74,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_ce_key_uncorrect",
        .u16ChannelId = 75,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_ce_core
    * 描述: fab
    */
    {
        .pName = "safety_ce_core_correct",
        .u16ChannelId = 76,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_ce_core_uncorrect",
        .u16ChannelId = 77,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_brom
    * 描述: fab
    */
    {
        .pName = "safety_brom_correct",
        .u16ChannelId = 78,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_brom_uncorrect",
        .u16ChannelId = 79,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_axera_dma_per_2
    * 描述: fab
    */
    {
        .pName = "safety_axera_dma_per_2_correct",
        .u16ChannelId = 80,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_axera_dma_per_2_uncorrect",
        .u16ChannelId = 81,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_axera_dma_1
    * 描述: fab
    */
    {
        .pName = "safety_axera_dma_1_correct",
        .u16ChannelId = 82,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_axera_dma_1_uncorrect",
        .u16ChannelId = 83,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: safety_axera_crc_engine_1
    * 描述: fab
    */
    {
        .pName = "safety_axera_crc_engine_1_correct",
        .u16ChannelId = 84,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "safety_axera_crc_engine_1_uncorrect",
        .u16ChannelId = 85,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: main_mtx_s8_idcomp
    * 描述: fab
    */
    {
        .pName = "main_mtx_s8_idcomp_correct",
        .u16ChannelId = 86,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "main_mtx_s8_idcomp_uncorrect",
        .u16ChannelId = 87,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: main_mtx_s5
    * 描述: fab
    */
    {
        .pName = "main_mtx_s5_correct",
        .u16ChannelId = 88,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "main_mtx_s5_uncorrect",
        .u16ChannelId = 89,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: main_mtx_s4_idcomp
    * 描述: fab
    */
    {
        .pName = "main_mtx_s4_idcomp_correct",
        .u16ChannelId = 90,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "main_mtx_s4_idcomp_uncorrect",
        .u16ChannelId = 91,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: main_mtx_s4
    * 描述: fab
    */
    {
        .pName = "main_mtx_s4_correct",
        .u16ChannelId = 92,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "main_mtx_s4_uncorrect",
        .u16ChannelId = 93,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: main_mtx_s3_64t32
    * 描述: fab
    */
    {
        .pName = "main_mtx_s3_64t32_correct",
        .u16ChannelId = 94,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "main_mtx_s3_64t32_uncorrect",
        .u16ChannelId = 95,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: main_mtx_s3
    * 描述: fab
    */
    {
        .pName = "main_mtx_s3_correct",
        .u16ChannelId = 96,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "main_mtx_s3_uncorrect",
        .u16ChannelId = 97,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: main_mtx_s2_64t32
    * 描述: fab
    */
    {
        .pName = "main_mtx_s2_64t32_correct",
        .u16ChannelId = 98,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "main_mtx_s2_64t32_uncorrect",
        .u16ChannelId = 99,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: main_mtx_s2
    * 描述: fab
    */
    {
        .pName = "main_mtx_s2_correct",
        .u16ChannelId = 100,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "main_mtx_s2_uncorrect",
        .u16ChannelId = 101,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: main_mtx_s1_64t32
    * 描述: fab
    */
    {
        .pName = "main_mtx_s1_64t32_correct",
        .u16ChannelId = 102,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "main_mtx_s1_64t32_uncorrect",
        .u16ChannelId = 103,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: main_mtx_s1
    * 描述: fab
    */
    {
        .pName = "main_mtx_s1_correct",
        .u16ChannelId = 104,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "main_mtx_s1_uncorrect",
        .u16ChannelId = 105,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: debug_data_32t64
    * 描述: fab
    */
    {
        .pName = "debug_data_32t64_correct",
        .u16ChannelId = 106,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "debug_data_32t64_uncorrect",
        .u16ChannelId = 107,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: cfg_mtx1_s2
    * 描述: fab
    */
    {
        .pName = "cfg_mtx1_s2_correct",
        .u16ChannelId = 108,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "cfg_mtx1_s2_uncorrect",
        .u16ChannelId = 109,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: cfg_mtx1_s1
    * 描述: fab
    */
    {
        .pName = "cfg_mtx1_s1_correct",
        .u16ChannelId = 110,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "cfg_mtx1_s1_uncorrect",
        .u16ChannelId = 111,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: cfg_mtx1_s0
    * 描述: fab
    */
    {
        .pName = "cfg_mtx1_s0_correct",
        .u16ChannelId = 112,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "cfg_mtx1_s0_uncorrect",
        .u16ChannelId = 113,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: cfg_mtx0_s2
    * 描述: fab
    */
    {
        .pName = "cfg_mtx0_s2_correct",
        .u16ChannelId = 114,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "cfg_mtx0_s2_uncorrect",
        .u16ChannelId = 115,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: cfg_mtx0_s1
    * 描述: fab
    */
    {
        .pName = "cfg_mtx0_s1_correct",
        .u16ChannelId = 116,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "cfg_mtx0_s1_uncorrect",
        .u16ChannelId = 117,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: cfg_mtx0_s0
    * 描述: fab
    */
    {
        .pName = "cfg_mtx0_s0_correct",
        .u16ChannelId = 118,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "cfg_mtx0_s0_uncorrect",
        .u16ChannelId = 119,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: ce_async
    * 描述: fab
    */
    {
        .pName = "ce_async_correct",
        .u16ChannelId = 120,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "ce_async_uncorrect",
        .u16ChannelId = 121,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },

    /* name: ce_32t64
    * 描述: fab
    */
    {
        .pName = "ce_32t64_correct",
        .u16ChannelId = 122,
        .u8Enable = 1,
        .u8SelChannelB = 0,
        .u8DebounceEnable = 0,
    },
    {
        .pName = "ce_32t64_uncorrect",
        .u16ChannelId = 123,
        .u8Enable = 1,
        .u8SelChannelB = 1,
        .u8DebounceEnable = 0,
    },
};
// END ECM ARRAY

#define ECM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref ECM_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref ECM_CFG_REF_2 Repeated include file MemMap.h
*/
#include "Ecm_MemMap.h"


#define ECM_START_SEC_CONST_32
/*
* @violates @ref ECM_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref ECM_CFG_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Ecm_MemMap.h"

// BEGIN MODULE COUNT
uint32 Ecm_SafetyConfigCount = sizeof(Ecm_SafetyConfigType) / sizeof(Ecm_ChannelConfigType)/2U;
uint32 Ecm_SafetyDebounceTimes = 10;
// END MODULE COUNT

#define ECM_STOP_SEC_CONST_32
/*
* @violates @ref ECM_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref ECM_CFG_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Ecm_MemMap.h"

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

#ifdef __cplusplus
}
#endif
/** @} */
