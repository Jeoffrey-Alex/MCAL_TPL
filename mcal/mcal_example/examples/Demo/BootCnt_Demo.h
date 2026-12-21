/**
*   @file    BootCnt_Demo.h
*   @implements     BootCnt_Demo.h_Artifact
*   @version 1.0.0
*
*   @brief
*   @details
*
*   @addtogroup BOOTCNT_MODULE
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : none
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

#ifndef BOOTCNT_DEMO_H
#define BOOTCNT_DEMO_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"
#include "Reg_eSys.h"
#include "StdRegMacros.h"

#define BOOTCNT_ERROR_TYPE_ADDR    ((AXERA_FCU_BASEADDR) + (0x3CU))
#define BOOTCNT_ERROR_INFO_ADDR    ((AXERA_FCU_BASEADDR) + (0x48U))

#define MAX_NUM_PARTITIONS         (11U)
#define MAX_LEN_PARTITION_NAME     (16U)
#define METADATA_PARTITION_NAME     "metadata"
#define METADATA_BAK_PARTITION_NAME "metadata_bak"
#define BOOTCNT_OFFSET_IN_METADATA   (3*1024U)
#define BOOT_DIAG_INFO_MAGIC 0x424F4F5444494147ULL

#define writel(value, address)  REG_WRITE32(address, value)
#define readl(address)          REG_READ32(address)

enum fault_boot_stage {
    FAULT_BS_SBL    = 0x01U,
    FAULT_BS_SPL    = 0x02U,
    FAULT_BS_RTOS   = 0x04U,
    FAULT_BS_ATF    = 0x08U,
    FAULT_BS_OPTEE  = 0x10U,
    FAULT_BS_UBOOT  = 0x20U,
    FAULT_BS_KERNEL = 0x40U,
};
 
enum fault_code {
    /* fault happen when loading image */
    FAULT_LOAD_IMAGE      = 0x1U,
    /* corrupted image */
    FAULT_ILLEGAL_IMAGE   = 0x2U,
    /* boot initialization failure */
    FAULT_INIT_FAILURE    = 0x4U,
};
 
enum fault_image_type {
    FAULT_IMAGE_TYPE_UNKNOWN = 0x0U,
    FAULT_IMAGE_TYPE_ATF     = 0x4U,
    FAULT_IMAGE_TYPE_OPTEE   = 0x8U,
    FAULT_IMAGE_TYPE_UBOOT   = 0x10U,
    FAULT_IMAGE_TYPE_KERNEL  = 0x20U,
    FAULT_IMAGE_TYPE_ROOTFS  = 0x40U,
};
 
// FCU 0x3C
struct fault_id {
    union {
        uint32 id;
        struct {
            uint32 fault_code:24U;
            uint32 boot_stage:8U;
        };
    };
};
 
// FCU 0x48
struct fault_reason {
    union {
        uint32 reason;
        struct {
            uint32 handled_img:24U;
            uint32 slot:8U;
        };
    };
};

typedef struct sbl_boot_cnt_info {
    /* Rcore SBL boot cnt info */
    union {
        uint8 reserved0[128];
        struct {
            /**
            * @brief  Various failure count of boot failed
            */
            uint32 fail_cnt_partition_init;
            uint32 fail_cnt_hsm_fw_init;
            uint32 fail_cnt_rollback_check;
            uint32 fail_cnt_img_read;
            uint32 fail_cnt_header_check;
            uint32 fail_cnt_config_remap;
            uint32 fail_cnt_dma_memcpy;
            uint32 fail_cnt_secure_boot;
            uint32 fail_cnt_gzipd;
            uint32 fail_cnt_img_check;
        };
    };
} sbl_boot_cnt_info_t;
   
typedef struct a55_boot_cnt_info {
    union {
        uint8 reserved0[128];
        struct {
            union {
                uint32 fail_cnt_spl[3];
                struct {
                    uint32 fail_cnt_spl_load_image;
                    uint32 fail_cnt_spl_illegal_image;
                    uint32 fail_cnt_spl_init_failure;
                };
            };
            union {
                uint32 fail_cnt_atf[3];
                struct {
                    uint32 fail_cnt_atf_init_failure;
                    uint32 fail_cnt_atf_reserved0[2];
                };
            };
            union {
                uint32 fail_cnt_optee[3];
                struct {
                    uint32 fail_cnt_optee_init_failure;
                    uint32 fail_cnt_optee_reserved0[2];
                };
            };
            union {
                uint32 fail_cnt_uboot[3];
                struct {
                    uint32 fail_cnt_uboot_load_image;
                    uint32 fail_cnt_uboot_illegal_image;
                    uint32 fail_cnt_uboot_init_failure;
                };
            };
            union {
                uint32 fail_cnt_kernel[3];
                struct {
                    uint32 fail_cnt_kernel_init_failure;
                    uint32 fail_cnt_kernel_reserved0[2];
                };
            };
        };
    };
} a55_boot_cnt_info_t;
  
typedef struct boot_fail_reason {
    union {
        uint8 reserved0[64];
        struct {
            /**
            * @brief Which boot stage failed; meanings are as follows:
            * BIT(0) - SBL
            * BIT(1) - SPL
            * BIT(2) - RTOS
            * BIT(3) - ATF
            * BIT(4) - OPTEE
            * BIT(5) - UBOOT
            * BIT(6) - KERNEL
            * BIT(7:31) - Reserved for future use.
            *
            */
            uint32 fail_boot_stage;
            /**
            * @brief Which boot slot was used when the boot failed; meanings are as follows:
            * BIT(0) - 0 - slot A,      1 - slot B
            * BIT(1:31) - Reserved for future use.
            */
            uint32 fail_boot_slot;
  
            /**
            * @brief  The image type handled when SBL or SPL or U-Boot boot failed
            * BIT(0) - SPL handled by SBL
            * BIT(1) - RTOS handled by SBL
            * BIT(2) - ATF handled by SPL
            * BIT(3) - OPTEE handled by SPL
            * BIT(4) - U-Boot handled by SPL
            * BIT(5) - Kernel handled by U-Boot
            * BIT(6) - ROOTFS handled by U-Boot
            * BIT(7:31) - Reserved for future use.
            */
            uint32 fail_handle_img_type;
        };
    };
} boot_fail_reason_t;
   
struct boot_diag_info {
    union {
        uint8 reserved0[1024];
        struct {
            uint64 magic;
            uint32 crc32;
            boot_fail_reason_t last_reason_info;
            sbl_boot_cnt_info_t sbl_boot_cnt;
            a55_boot_cnt_info_t a55_boot_cnt;
            uint64 boot_okay_cnt;
        };
    };
};


struct flash_partition {
    char name[MAX_LEN_PARTITION_NAME];  /* partition string */
    uint64 size;                           /* partition size */
    uint64 offset;                         /* partition offset within the storage space */
    uint32 mask_flags;                     /* partition flags */
    uint32 flash_type;                     /* storage type */
};

enum BootCnt_Op_Status {
    BOOTCNT_IDLE = 0,
    BOOTCNT_CHECK_STATUS,
    BOOTCNT_CHECK_DATA,
    BOOTCNT_READ_MAIN,
    BOOTCNT_READ_BAK,
    BOOTCNT_ERASE_MAIN,
    BOOTCNT_ERASE_BAK,
    BOOTCNT_WRITE_MAIN,
    BOOTCNT_WRITE_BAK,
};

void BootCnt_Demo(void);

#ifdef __cplusplus
}
#endif

#endif

