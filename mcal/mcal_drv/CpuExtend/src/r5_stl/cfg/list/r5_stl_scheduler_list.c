//------------------------------------------------------------------------------
// The confidential and proprietary information contained in this file may
// only be used by a person authorised under and to the extent permitted
// by a subsisting licensing agreement from ARM Limited or its affiliates.
//
// (C) COPYRIGHT 2018-2022 ARM Limited or its affiliates.
// ALL RIGHTS RESERVED
//
// This entire notice must be reproduced on all copies of this file
// and copies of this file may only be made by a person if such person is
// permitted to do so under the terms of a subsisting license agreement
// from ARM Limited or its affiliates.
//
// Release Information : Cortex-R5 STL-r0p0-00rel0
//
//------------------------------------------------------------------------------
#include <stdint.h>
#include "r5_stl_common_types.h"
#include "r5_stl_defs.h"
#include "r5_stl_scheduler.h"
#include "r5_stl_scheduler_list.h"
#include "r5_stl_part_defs.h"

#define CPU_EXTEND_START_SEC_CONST_UNSPECIFIED
#include "CpuExtend_MemMap.h"

#if defined(__clang__) && defined(__ARMCC_VERSION) /* AXERA Adapt for defalut armclang */
const stl_test_t tests[NUM_TESTS]={{.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_dpu_div_p001_n002},
                                   {.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_fpu_spvdiv_p001_n002},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_fpu_spvmul_p002_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_fpu_spvmlsa_p003_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_fpu_regbank_p004_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_fpu_regbank_p005_n002},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_fpu_spvcvt_p006_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_fpu_spnan_p007_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_fpu_spvmul_p008_n002},
                                   {.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_fpu_dpvdiv_p010_n002},
                                   {.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_fpu_dpvmul_p011_n002},
                                   {.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_fpu_dpvmlsa_p012_n002},
                                   {.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_fpu_dpvcvt_p013_n002},
                                   {.mode=(STL_OoR | STL_OnL), .iter=4u, .run=&r5_stl_dpu_mac_p002_n004},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_regbank_p003_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_alu_p004_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_alu_p005_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_dpu_alu_p006_n002},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_cc_p011_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_decarm_p008_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_decarm_p009_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_decthumb_p010_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_dualissue_p012_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_ldrstr_p013_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_thumb_p014_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_cp15_p007_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_cpsr_p015_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_fpu_fpreg_p009_n001}};
#elif defined(__GNUC__) && !defined(__clang__)     /* AXERA Adapt for GNU */
const stl_test_t tests[NUM_TESTS]={//{.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_dpu_div_p001_n002},
                                   /*{.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_fpu_spvdiv_p001_n002},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_fpu_spvmul_p002_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_fpu_spvmlsa_p003_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_fpu_regbank_p004_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_fpu_regbank_p005_n002},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_fpu_spvcvt_p006_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_fpu_spnan_p007_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_fpu_spvmul_p008_n002},
                                   {.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_fpu_dpvdiv_p010_n002},
                                   {.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_fpu_dpvmul_p011_n002},
                                   {.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_fpu_dpvmlsa_p012_n002},
                                   {.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_fpu_dpvcvt_p013_n002}, */
                                   {.mode=(STL_OoR | STL_OnL), .iter=4u, .run=&r5_stl_dpu_mac_p002_n004},
                                   //{.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_regbank_p003_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_alu_p004_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_alu_p005_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=2u, .run=&r5_stl_dpu_alu_p006_n002},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_cc_p011_n001},
                                   //{.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_decarm_p008_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_decarm_p009_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_decthumb_p010_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_dualissue_p012_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_ldrstr_p013_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_thumb_p014_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_cp15_p007_n001},
                                   {.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_dpu_cpsr_p015_n001},
                                   /*{.mode=(STL_OoR | STL_OnL), .iter=1u, .run=&r5_stl_fpu_fpreg_p009_n001}*/};
#endif

#define CPU_EXTEND_STOP_SEC_CONST_UNSPECIFIED
#include "CpuExtend_MemMap.h"