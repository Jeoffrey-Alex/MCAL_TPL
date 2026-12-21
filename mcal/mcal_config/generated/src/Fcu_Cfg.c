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
/**
*   @file
*   @implements Fcu_Cfg.c_Artifact
*   @addtogroup FCU_DRIVER_CONFIGURATION Fcu Driver Configuration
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
#include "Fcu_Cfg.h"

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

#define FCU_START_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref FCU_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref FCU_CFG_REF_2 Repeated include file MemMap.h
*/
#include "Fcu_MemMap.h"

// BEGIN FCU ARRAY
Fcu_ChannelConfigType Fcu_MainConfigType[] = {

    /* name: fault_cpu_sys_core0_err
    * 描述: core0 error
    */
    {
        .pName = "fault_cpu_sys_core0_err",
        .u16ChannelId = 0,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_cpu_sys_core0_fault
    * 描述: core0 fault
    */
    {
        .pName = "fault_cpu_sys_core0_fault",
        .u16ChannelId = 1,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_cpu_sys_core1_err
    * 描述: core1 error
    */
    {
        .pName = "fault_cpu_sys_core1_err",
        .u16ChannelId = 2,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_cpu_sys_core1_fault
    * 描述: core1 fault
    */
    {
        .pName = "fault_cpu_sys_core1_fault",
        .u16ChannelId = 3,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_cpu_sys_core2_err
    * 描述: core2 error
    */
    {
        .pName = "fault_cpu_sys_core2_err",
        .u16ChannelId = 4,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_cpu_sys_core2_fault
    * 描述: core2 fault
    */
    {
        .pName = "fault_cpu_sys_core2_fault",
        .u16ChannelId = 5,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_cpu_sys_core3_err
    * 描述: core3 error
    */
    {
        .pName = "fault_cpu_sys_core3_err",
        .u16ChannelId = 6,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_cpu_sys_core3_fault
    * 描述: core3 fault
    */
    {
        .pName = "fault_cpu_sys_core3_fault",
        .u16ChannelId = 7,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_cpu_sys_cluster_err
    * 描述: DSU error
    */
    {
        .pName = "fault_cpu_sys_cluster_err",
        .u16ChannelId = 8,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_cpu_sys_cluster_fault
    * 描述: DSU fault
    */
    {
        .pName = "fault_cpu_sys_cluster_fault",
        .u16ChannelId = 9,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_cpu_sys_ecm_a
    * 描述: fault a, fab_par_check,
    */
    {
        .pName = "fault_cpu_sys_ecm_a",
        .u16ChannelId = 10,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_cpu_sys_ecm_b
    * 描述: fault b, fab_par_check,
    */
    {
        .pName = "fault_cpu_sys_ecm_b",
        .u16ChannelId = 11,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_sw_0
    * 描述: software fault0
    */
    {
        .pName = "fault_main_sw_0",
        .u16ChannelId = 12,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_sw_1
    * 描述: software fault1
    */
    {
        .pName = "fault_main_sw_1",
        .u16ChannelId = 13,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_sw_2
    * 描述: software fault2
    */
    {
        .pName = "fault_main_sw_2",
        .u16ChannelId = 14,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_sw_3
    * 描述: software fault3
    */
    {
        .pName = "fault_main_sw_3",
        .u16ChannelId = 15,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_sw_4
    * 描述: software fault4
    */
    {
        .pName = "fault_main_sw_4",
        .u16ChannelId = 16,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_sw_5
    * 描述: software fault5
    */
    {
        .pName = "fault_main_sw_5",
        .u16ChannelId = 17,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_sw_6
    * 描述: software fault6
    */
    {
        .pName = "fault_main_sw_6",
        .u16ChannelId = 18,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_sw_7
    * 描述: software fault7
    */
    {
        .pName = "fault_main_sw_7",
        .u16ChannelId = 19,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_ext_0
    * 描述: GPIO0
（Des 0 error pin） mainpin那边是0表示fault， 1表示正常； fcu收到的是取反之后的， 同时这些信号也取反后给GPI
    */
    {
        .pName = "fault_main_ext_0",
        .u16ChannelId = 20,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_ext_1
    * 描述: GPIO1
（Des 1 error pin）mainpin那边是0表示fault， 1表示正常； fcu收到的是取反之后的， 同时这些信号也取反后给GPI
    */
    {
        .pName = "fault_main_ext_1",
        .u16ChannelId = 21,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_ext_2
    * 描述: GPIO2
（POC0 int(给camera 供电的））mainpin那边是0表示fault， 1表示正常； fcu收到的是取反之后的， 同时这些信号也取反后给GPI
    */
    {
        .pName = "fault_main_ext_2",
        .u16ChannelId = 22,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_ext_3
    * 描述: GPIO3
POC1 int(给camera 供电的）mainpin那边是0表示fault， 1表示正常； fcu收到的是取反之后的， 同时这些信号也取反后给GPI
    */
    {
        .pName = "fault_main_ext_3",
        .u16ChannelId = 23,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_ext_4
    * 描述: GPIO4 mainpin那边是0表示fault， 1表示正常； fcu收到的是取反之后的， 同时这些信号也取反后给GPI
    */
    {
        .pName = "fault_main_ext_4",
        .u16ChannelId = 24,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_ext_5
    * 描述: GPIO5 mainpin那边是0表示fault， 1表示正常； fcu收到的是取反之后的， 同时这些信号也取反后给GPI
    */
    {
        .pName = "fault_main_ext_5",
        .u16ChannelId = 25,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_ext_6
    * 描述: GPIO6 mainpin那边是0表示fault， 1表示正常； fcu收到的是取反之后的， 同时这些信号也取反后给GPI
    */
    {
        .pName = "fault_main_ext_6",
        .u16ChannelId = 26,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_ext_7
    * 描述: GPIO7 mainpin那边是0表示fault， 1表示正常； fcu收到的是取反之后的， 同时这些信号也取反后给GPI
    */
    {
        .pName = "fault_main_ext_7",
        .u16ChannelId = 27,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_npu_sys_ecm0_a
    * 描述: ecm err_req信号总共40bit，其中
[15:0]：conv_mem_err_req
[28:16]：sys_mem_err_req
[36:29]：fab_ocm_err_req
[37]：cfg_bus_err_req
[38]：ext_bus_err_req
[39]：ddr_bus_err_req
    */
    {
        .pName = "fault_npu_sys_ecm0_a",
        .u16ChannelId = 28,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_npu_sys_ecm0_b
    * 描述: ecm err_req信号总共40bit，其中
[15:0]：conv_mem_err_req
[28:16]：sys_mem_err_req
[36:29]：fab_ocm_err_req
[37]：cfg_bus_err_req
[38]：ext_bus_err_req
[39]：ddr_bus_err_req
    */
    {
        .pName = "fault_npu_sys_ecm0_b",
        .u16ChannelId = 29,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: reserved_0
    * 描述: reserved
    */
    {
        .pName = "reserved_0",
        .u16ChannelId = 30,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_npu_sys_internal_err
    * 描述: 里面有4个源，每个源可以配置到中断或者到FCU，需要软件注意， 4个源需要自己选择
①NPU timeout 中断（软件mask这个配置）推荐配置中断到A55
②NPU 中各个EU error中断，软件处理，可以软件控制，参看相应的类型做相应的处理，具体参考后续的NPU软件使用手册。包含STL（软件mask这个配置）
包括：
fsm_err
fifo_overflow under flow
STL crc_error
start_error
推荐配置中断到A55
③NPU Fabric error中断
推荐配置中断到FCU
④CFG非法地址中断，推荐配置中断到A55
    */
    {
        .pName = "fault_npu_sys_internal_err",
        .u16ChannelId = 31,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_isp_sys_ecm0_a
    * 描述: fault a：
memory wrapper ECC
fab_par_check ,
ask SoC
    */
    {
        .pName = "fault_isp_sys_ecm0_a",
        .u16ChannelId = 32,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_isp_sys_ecm0_b
    * 描述: fault B：
memory wrapper ECC
fab_par_check ,
ask SoC
    */
    {
        .pName = "fault_isp_sys_ecm0_b",
        .u16ChannelId = 33,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_isp_sys_func
    * 描述: 既可以汇报给A55 又可以汇报给FCU ，里面有很多源，这些源都是可以独立配置给A55或者FCU
ISP function block的error：
推荐配置中断到A55
    */
    {
        .pName = "fault_isp_sys_func",
        .u16ChannelId = 34,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_sen_lpwm_lpbk
    * 描述: PWM/LPWM loopback hardware check error
    */
    {
        .pName = "fault_sen_lpwm_lpbk",
        .u16ChannelId = 35,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_sen_csi2rx_0_err
    * 描述: from sen sys: int_req_sen_csi2rx_0_err中断和FCU是一根信号， 只能2选1
    */
    {
        .pName = "fault_sen_csi2rx_0_err",
        .u16ChannelId = 36,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fautl_sen_csi2rx_1_err
    * 描述: from sen sys: int_req_sen_csi2rx_1_err中断和FCU是一根信号， 只能2选1
    */
    {
        .pName = "fautl_sen_csi2rx_1_err",
        .u16ChannelId = 37,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_mm_sys_ecm0_a
    * 描述: memory wrapper ECC(GDC VPP IVE CVE FBCDC)
fab_par_check,
    */
    {
        .pName = "fault_mm_sys_ecm0_a",
        .u16ChannelId = 38,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_mm_sys_ecm0_b
    * 描述: memory wrapper ECC(GDC VPP IVE CVE FBCDC)
fab_par_check,
    */
    {
        .pName = "fault_mm_sys_ecm0_b",
        .u16ChannelId = 39,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_mm_sys_func
    * 描述: 可以汇报给A55 也可以汇报给FCU。里面有很多源，这些源都是可以独立配置给A55或者FCU。 都是可配置的
CDMA Pattern test error 中断
GDC pattern test error 中断

DPU Pattern test error（做2图层混合）
VPP Pattern test error（金字塔）
start_error
CRC checker error
推荐配置中断到A55
    */
    {
        .pName = "fault_mm_sys_func",
        .u16ChannelId = 40,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_ddr_sys_ecm0_a
    * 描述: fab_par_check,
建飞
    */
    {
        .pName = "fault_ddr_sys_ecm0_a",
        .u16ChannelId = 41,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_ddr_sys_ecm0_b
    * 描述: fab_par_check
    */
    {
        .pName = "fault_ddr_sys_ecm0_b",
        .u16ChannelId = 42,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_ddr_sys_ddrc_ecc
    * 描述: datapath parity error
    */
    {
        .pName = "fault_ddr_sys_ddrc_ecc",
        .u16ChannelId = 43,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_ddr_sys_uncor_inline_ecc
    * 描述: inline ecc correctable fault
    */
    {
        .pName = "fault_ddr_sys_uncor_inline_ecc",
        .u16ChannelId = 44,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_ddr_sys_cor_inline_ecc
    * 描述: inline ecc uncorrectable fault
    */
    {
        .pName = "fault_ddr_sys_cor_inline_ecc",
        .u16ChannelId = 45,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_ddr_sys_pll_lose_lock
    * 描述: ddr sys
FSM error
    */
    {
        .pName = "fault_ddr_sys_pll_lose_lock",
        .u16ChannelId = 46,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_flash_sys_ecm0_a
    * 描述: memory wrapper ECC
fab_par_check
dma_per ram ECC/
fab_err fault a
    */
    {
        .pName = "fault_flash_sys_ecm0_a",
        .u16ChannelId = 47,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_flash_sys_ecm0_b
    * 描述: memory wrapper ECC
fab_par_check
 ECC/fab_err fault b
    */
    {
        .pName = "fault_flash_sys_ecm0_b",
        .u16ChannelId = 48,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_flash_sys_emmc
    * 描述: EMMC error：中断和FCU是一根信号， 只能2选1，需要注意是第三方，建议A55中断驱动处理
CRC error
timeout
out of range
command error
data error
adma error
    */
    {
        .pName = "fault_flash_sys_emmc",
        .u16ChannelId = 49,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_flash_sys_dma_per_check
    * 描述: fault如下：
illegal write operation
multi-block transfer error
register invalid error
data read write error
overflow underflow error
DMA handshake error
data read/write error(delete，是中断，不是fault)
    */
    {
        .pName = "fault_flash_sys_dma_per_check",
        .u16ChannelId = 50,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_periph_sys_ecm0_a
    * 描述: memory wrapper/fab_par_check/dma_per ram ECC/fab_err fault a
    */
    {
        .pName = "fault_periph_sys_ecm0_a",
        .u16ChannelId = 51,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_periph_sys_ecm0_b
    * 描述: memory wrapper/fab_par_check, /dma_per ram ECC/fab_err fault a
    */
    {
        .pName = "fault_periph_sys_ecm0_b",
        .u16ChannelId = 52,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_periph_sys_dma_per_check
    * 描述: fault如下：
illegal write operation
multi-block transfer error
register invalid error
data read write error
overflow underflow error
DMA handshake error
data read/write error(delete，是中断，不是fault)
    */
    {
        .pName = "fault_periph_sys_dma_per_check",
        .u16ChannelId = 53,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_periph_sys_dma_check
    * 描述: illegal write operation
lli change  error
register invalid error
data read write
    */
    {
        .pName = "fault_periph_sys_dma_check",
        .u16ChannelId = 54,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_top_ecm0_a
    * 描述: （A55 和FCU可配置）
fab_par_check,
 fault a
    */
    {
        .pName = "fault_main_top_ecm0_a",
        .u16ChannelId = 55,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_top_ecm0_b
    * 描述: 下列A55 和FCU可配置：

fab_par_check,
 
t fault b
    */
    {
        .pName = "fault_main_top_ecm0_b",
        .u16ChannelId = 56,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_top_mbist
    * 描述: MBIST fail
(CPU RAM
NPU RAM
ISP MEM
FBCDC MEM
EMMC RAM
GDC RAM
DPU RAM
IVE RAM
VPP CVE RAM
DMA RAM
)
    */
    {
        .pName = "fault_main_top_mbist",
        .u16ChannelId = 57,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 1,
        .u8NmiEnable = 0
    },

    /* name: fault_main_top_lbist
    * 描述: LBIST fail (启动相关)
(Core 0 LBIST)
    */
    {
        .pName = "fault_main_top_lbist",
        .u16ChannelId = 58,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_top_por_ctrl
    * 描述: wwdt还有 thermal overheat 和软件复位safety 的 rst request 引起的main doamin reset status;冗余信号， main的rst也会给到pad
    */
    {
        .pName = "fault_main_top_por_ctrl",
        .u16ChannelId = 59,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_top_bus
    * 描述: A55 和FCU可配置：
bus_mnr(debug)+bus_lock+bus_tmo
bus放在top层了
    */
    {
        .pName = "fault_main_top_bus",
        .u16ChannelId = 60,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_top_firewall
    * 描述: firewall, unintentional access to DDR，软件需要2选1，没有多个源，只有1个
    */
    {
        .pName = "fault_main_top_firewall",
        .u16ChannelId = 61,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_top_pll_lose_lock
    * 描述: PLL lost of lock
    */
    {
        .pName = "fault_main_top_pll_lose_lock",
        .u16ChannelId = 62,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_main_top_clk_monitor
    * 描述: clock_monitor
    */
    {
        .pName = "fault_main_top_clk_monitor",
        .u16ChannelId = 63,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },
};


Fcu_ChannelConfigType Fcu_SafetyConfigType[] = {

    /* name: fault_safety_island_bus
    * 描述: bus error:
Lockup/bus Monitoring
    */
    {
        .pName = "fault_safety_island_bus",
        .u16ChannelId = 80,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_mbist_fail
    * 描述: MBIST fail
（R5 cache
 R5 TCM
R5 OCM
safety DMA RAM
BUS RAM ）
    */
    {
        .pName = "fault_safety_island_mbist_fail",
        .u16ChannelId = 81,
        .u8AlarmEnable = 0,
        .u8EoutEnable = 1,
        .u8ResetEnable = 1,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_lbist_fail
    * 描述: LBIST fail
（thm control，等数字电路
）
    */
    {
        .pName = "fault_safety_island_lbist_fail",
        .u16ChannelId = 82,
        .u8AlarmEnable = 0,
        .u8EoutEnable = 1,
        .u8ResetEnable = 1,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_ecm0_a
    * 描述: ECM fault A, A和B二选一
1bit(可配置)
Safety OCM ECC
IRAM
Safety DMA RAM ECC
QSPI ECC
FCU MEM ECC
SCIC ECC
FAB FIFO ECC
FAB ECC/parity
等等
    */
    {
        .pName = "fault_safety_island_ecm0_a",
        .u16ChannelId = 83,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_ecm0_b
    * 描述: ECM fault B,A和B二选一
2 bit(可配置)
Safety OCM
IRAM
QSPI ECC
FCU
FAB ECC/parity
等等
内网 俊松
    */
    {
        .pName = "fault_safety_island_ecm0_b",
        .u16ChannelId = 84,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_r5f0
    * 描述: r5f core 0 fault
CORE 0 I-cache D-cache ECC
CORE 0 TCM ECC
    */
    {
        .pName = "fault_safety_island_r5f0",
        .u16ChannelId = 85,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_r5f1
    * 描述: r5f core 1 fault
CORE 1 I-cache D-cache ECC
CORE 1 TCM ECC
    */
    {
        .pName = "fault_safety_island_r5f1",
        .u16ChannelId = 86,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_r5f_lockstep
    * 描述: r5f lockstep
    */
    {
        .pName = "fault_safety_island_r5f_lockstep",
        .u16ChannelId = 87,
        .u8AlarmEnable = 0,
        .u8EoutEnable = 1,
        .u8ResetEnable = 1,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_r5f_rccu
    * 描述: r5f compare is err
    */
    {
        .pName = "fault_safety_island_r5f_rccu",
        .u16ChannelId = 88,
        .u8AlarmEnable = 0,
        .u8EoutEnable = 1,
        .u8ResetEnable = 1,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_pll_lose_lock
    * 描述: PLL lose of lock
    */
    {
        .pName = "fault_safety_island_pll_lose_lock",
        .u16ChannelId = 89,
        .u8AlarmEnable = 0,
        .u8EoutEnable = 1,
        .u8ResetEnable = 1,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_dma_per_lockstep
    * 描述: fault_ls_dma_per （DMA lockstep比较出错出错）
    */
    {
        .pName = "fault_safety_island_dma_per_lockstep",
        .u16ChannelId = 90,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_dma_per_rccu
    * 描述: fault_ls_dma_per_rccu（比较器的错误）
    */
    {
        .pName = "fault_safety_island_dma_per_rccu",
        .u16ChannelId = 91,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_dma_per_check
    * 描述: dma_per check err （ 硬件安全机制）
illegal write operation
multi-block transfer error
register invalid error
data read write error
overflow underflow error
data read/write error(delete)
    */
    {
        .pName = "fault_safety_island_dma_per_check",
        .u16ChannelId = 92,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_dma_lockstep
    * 描述: fault_ls_dma_MEM（DMA lockstep比较出错出错）
    */
    {
        .pName = "fault_safety_island_dma_lockstep",
        .u16ChannelId = 93,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_dma_rccu
    * 描述: fault_ls_dma_MEM_rccu（比较器的错误）
    */
    {
        .pName = "fault_safety_island_dma_rccu",
        .u16ChannelId = 94,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_dma_check
    * 描述: dma_mem check err （ 硬件安全机制）
illegal write operation
multi-block transfer error
register invalid error
data read write error
overflow underflow error
data read/write error(delete)
    */
    {
        .pName = "fault_safety_island_dma_check",
        .u16ChannelId = 95,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_sw_0
    * 描述: FCU SW Fault 0
    */
    {
        .pName = "fault_safety_island_sw_0",
        .u16ChannelId = 96,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_sw_1
    * 描述: FCU SW Fault 1
    */
    {
        .pName = "fault_safety_island_sw_1",
        .u16ChannelId = 97,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_sw_2
    * 描述: FCU SW Fault 2
    */
    {
        .pName = "fault_safety_island_sw_2",
        .u16ChannelId = 98,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_sw_3
    * 描述: FCU SW Fault 3
    */
    {
        .pName = "fault_safety_island_sw_3",
        .u16ChannelId = 99,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_sw_4
    * 描述: FCU SW Fault 4
    */
    {
        .pName = "fault_safety_island_sw_4",
        .u16ChannelId = 100,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_sw_5
    * 描述: FCU SW Fault 5
    */
    {
        .pName = "fault_safety_island_sw_5",
        .u16ChannelId = 101,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_sw_6
    * 描述: FCU SW Fault 6
    */
    {
        .pName = "fault_safety_island_sw_6",
        .u16ChannelId = 102,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_sw_7
    * 描述: FCU SW Fault 7
    */
    {
        .pName = "fault_safety_island_sw_7",
        .u16ChannelId = 103,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_fcu_cfg_timeout
    * 描述: fcu cfg timeout
    */
    {
        .pName = "fault_safety_island_fcu_cfg_timeout",
        .u16ChannelId = 104,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_efuse
    * 描述: efuse bondopt redantce
    */
    {
        .pName = "fault_safety_island_efuse",
        .u16ChannelId = 105,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_thm_adc
    * 描述: thm to rerst chip
    */
    {
        .pName = "fault_safety_island_thm_adc",
        .u16ChannelId = 106,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 1,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_clk_monitor
    * 描述: clock_monitor
    */
    {
        .pName = "fault_safety_island_clk_monitor",
        .u16ChannelId = 107,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_gic400_lockstep
    * 描述: fault_ls_gic400
    */
    {
        .pName = "fault_safety_island_gic400_lockstep",
        .u16ChannelId = 108,
        .u8AlarmEnable = 0,
        .u8EoutEnable = 1,
        .u8ResetEnable = 1,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_gic400_rccu
    * 描述: fault_ls_gic400 rccu
    */
    {
        .pName = "fault_safety_island_gic400_rccu",
        .u16ChannelId = 109,
        .u8AlarmEnable = 0,
        .u8EoutEnable = 1,
        .u8ResetEnable = 1,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_scic_m_ddr
    * 描述: SCIC fault m_ddr,from safety to main
    */
    {
        .pName = "fault_safety_island_scic_m_ddr",
        .u16ChannelId = 110,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_scic_s_ddr
    * 描述: SCIC fault s_ddr, from safety to main
    */
    {
        .pName = "fault_safety_island_scic_s_ddr",
        .u16ChannelId = 111,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_scic_m_top_cfg
    * 描述: SCIC fault m_top_cfg,from main to safety
    */
    {
        .pName = "fault_safety_island_scic_m_top_cfg",
        .u16ChannelId = 112,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_scic_s_top_cfg
    * 描述: SCIC fault s_top_cfg, from main to safety
    */
    {
        .pName = "fault_safety_island_scic_s_top_cfg",
        .u16ChannelId = 113,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },

    /* name: fault_safety_island_firewall
    * 描述: safety firewall 非法访问导致的中断
详见内网。
主域访问safety island权限
safety island访问主域权限
OCM权限
    */
    {
        .pName = "fault_safety_island_firewall",
        .u16ChannelId = 114,
        .u8AlarmEnable = 1,
        .u8EoutEnable = 0,
        .u8ResetEnable = 0,
        .u8NmiEnable = 0
    },
};
// END FCU ARRAY

#define FCU_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref FCU_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref FCU_CFG_REF_2 Repeated include file MemMap.h
*/
#include "Fcu_MemMap.h"


#define FCU_START_SEC_CONST_32
/*
* @violates @ref FCU_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref FCU_CFG_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"

// BEGIN MODULE COUNT
uint32 Fcu_MainConfigCount = sizeof(Fcu_MainConfigType) / sizeof(Fcu_ChannelConfigType);
uint32 Fcu_SafetyConfigCount = sizeof(Fcu_SafetyConfigType) / sizeof(Fcu_ChannelConfigType);
// END MODULE COUNT

#define FCU_STOP_SEC_CONST_32
/*
* @violates @ref FCU_CFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref FCU_CFG_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Fcu_MemMap.h"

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
