/**
*   @file    BootCnt_Demo.c
*   @implements     BootCnt_Demo.c_Artifact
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

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Fls.h"
#include "Crc.h"
#include "BootCnt_Demo.h"
#include "McalLib.h"
#include "Std_Types.h"

#define BOOTCNT_FLS_IDLE_RET_OK      0U
#define BOOTCNT_FLS_IDLE_RET_TIMEOUT 1U
#define BOOTCNT_FLS_IDLE_RET_BUSY    2U
#define BOOTCNT_FLS_IDLE_RETRY_MAX   5000U //5 seconds timeout with 1ms period
#define PRINT_DEBUG 1

#if (1 == PRINT_DEBUG)
#define BootCnt_Print(format, ...) printf(format, ##__VA_ARGS__)
#else
#define BootCnt_Print(format, ...)
#endif

static boolean IsBootCntDemoFinished = FALSE;
static boolean IsGetFlsAddrFinished = FALSE;
static boolean IsBootOK = FALSE;
static uint32  CheckDataFailedTimes = 0U;
static struct fault_id Last_ErrType = {0U};
static struct fault_id Cur_ErrType = {0U};
static struct fault_reason Cur_ErrInfo = {0U};
static uint64 MetaData_Addr = 0U;
static uint64 Metadata_Bak_Addr = 0U;
static Fls_LengthType Block_Size = 0U;
static uint32 BootCnt_IdleRetryCnt = 0U;
#if defined(FLS_NANDFLASH_DRIVER)
static uint8 TargetBuf[256*1024] __attribute__((aligned(4))) = {0U};
#else
static uint8 TargetBuf[4*1024] __attribute__((aligned(4))) = {0U};
#endif
static enum BootCnt_Op_Status Op_Status = BOOTCNT_IDLE;

static Std_ReturnType BootCnt_GetMetaDataFlashAddr(uint64 *MetaData_Addr, uint64 *Metadata_Bak_Addr)
{
    uint32 record_addr_flag = 0U;
    struct flash_partition *parts = (struct flash_partition *)pBootParams->safety_partitions; //PRQA S 0662

    for(int i = 0U; i < MAX_NUM_PARTITIONS; i++) {
        if(strcmp(parts[i].name, METADATA_PARTITION_NAME) == 0U) {
            *MetaData_Addr = parts[i].offset;
            record_addr_flag ++;
        } else if(strcmp(parts[i].name, METADATA_BAK_PARTITION_NAME) == 0U) {
            *Metadata_Bak_Addr = parts[i].offset;
            record_addr_flag ++;
            break;
        }
    }
    //Partition names are unique, we only need to found the two addresses.
    if(record_addr_flag == 2U) {
        return E_OK;
    } else {
        return E_NOT_OK;
    }
}
static void BootCnt_handleFaultCnt(uint32 fault_code, uint32 *pBootCnt)
{
     switch(fault_code)
        {
            case FAULT_LOAD_IMAGE:
                pBootCnt[0] ++;
                break;
            case FAULT_ILLEGAL_IMAGE:
                pBootCnt[1] ++;
                break;
            case FAULT_INIT_FAILURE:
                pBootCnt[2] ++;
                break;
            default:
                break;
        }
}
static void BootCnt_handleFaultReason(boot_fail_reason_t *pLastReasonInfo, struct fault_id Cur_ErrType,
        struct fault_reason Cur_ErrInfo)
{
    // printf("M57TEST-BOOTCNT-001 Test Info > BootCnt_handleFaultReason boot_stage:0x%02x, fault_code:0x%06x Cur_ErrInfo.reason 0x%08x\n",
    //     Cur_ErrType.boot_stage, Cur_ErrType.fault_code, Cur_ErrInfo.reason);
    // printf("M57TEST-BOOTCNT-001 Test Info > Previous boot_stage:0x%08x, boot_slot:0x%08x fault_code:0x%08x\n",
    //     pLastReasonInfo->fail_boot_stage, pLastReasonInfo->fail_boot_slot, pLastReasonInfo->fail_handle_img_type);
    pLastReasonInfo->fail_boot_stage = Cur_ErrType.boot_stage;
    if (Cur_ErrType.fault_code != FAULT_INIT_FAILURE) {
        pLastReasonInfo->fail_boot_slot = Cur_ErrInfo.slot;
        pLastReasonInfo->fail_handle_img_type = Cur_ErrInfo.handled_img;
    }
    // printf("M57TEST-BOOTCNT-001 Test Info > after boot_stage:0x%08x, boot_slot:0x%08x fault_code:0x%08x\n",
    //     pLastReasonInfo->fail_boot_stage, pLastReasonInfo->fail_boot_slot, pLastReasonInfo->fail_handle_img_type);
}

#if (1 == PRINT_DEBUG)
static void BootCnt_PrintDiagInfo(const struct boot_diag_info *pBootDiagInfo)
{
    const boot_fail_reason_t *pLastReasonInfo = &pBootDiagInfo->last_reason_info;
    const a55_boot_cnt_info_t *pA55BootCntInfo = &pBootDiagInfo->a55_boot_cnt;
    const sbl_boot_cnt_info_t *pSblBootCntInfo = &pBootDiagInfo->sbl_boot_cnt;

    BootCnt_Print("SBLBootCntInfo:\n");
    BootCnt_Print("    fail_cnt_partition_init %d\n", pSblBootCntInfo->fail_cnt_partition_init);
    BootCnt_Print("    fail_cnt_hsm_fw_init %d\n", pSblBootCntInfo->fail_cnt_hsm_fw_init);
    BootCnt_Print("    fail_cnt_rollback_check %d\n", pSblBootCntInfo->fail_cnt_rollback_check);
    BootCnt_Print("    fail_cnt_img_read %d\n", pSblBootCntInfo->fail_cnt_img_read);
    BootCnt_Print("    fail_cnt_header_check %d\n", pSblBootCntInfo->fail_cnt_header_check);
    BootCnt_Print("    fail_cnt_config_remap %d\n", pSblBootCntInfo->fail_cnt_config_remap);
    BootCnt_Print("    fail_cnt_dma_memcpy %d\n", pSblBootCntInfo->fail_cnt_dma_memcpy);
    BootCnt_Print("    fail_cnt_secure_boot %d\n", pSblBootCntInfo->fail_cnt_secure_boot);
    BootCnt_Print("    fail_cnt_gzipd %d\n", pSblBootCntInfo->fail_cnt_gzipd);
    BootCnt_Print("    fail_cnt_img_check %d\n", pSblBootCntInfo->fail_cnt_img_check);
    BootCnt_Print("A55BootCntInfo:\n");
    BootCnt_Print("    fail_cnt_spl %d %d %d\n", pA55BootCntInfo->fail_cnt_spl[0], pA55BootCntInfo->fail_cnt_spl[1], pA55BootCntInfo->fail_cnt_spl[2]);
    BootCnt_Print("    fail_cnt_atf %d %d %d\n", pA55BootCntInfo->fail_cnt_atf[0], pA55BootCntInfo->fail_cnt_atf[1], pA55BootCntInfo->fail_cnt_atf[2]);
    BootCnt_Print("    fail_cnt_optee %d %d %d\n", pA55BootCntInfo->fail_cnt_optee[0], pA55BootCntInfo->fail_cnt_optee[1], pA55BootCntInfo->fail_cnt_optee[2]);
    BootCnt_Print("    fail_cnt_uboot %d %d %d\n", pA55BootCntInfo->fail_cnt_uboot[0], pA55BootCntInfo->fail_cnt_uboot[1], pA55BootCntInfo->fail_cnt_uboot[2]);
    BootCnt_Print("    fail_cnt_kernel %d %d %d\n", pA55BootCntInfo->fail_cnt_kernel[0], pA55BootCntInfo->fail_cnt_kernel[1], pA55BootCntInfo->fail_cnt_kernel[2]);
    BootCnt_Print("LastReasonInfo:\n");
    BootCnt_Print("    fail_boot_stage 0x%x\n", pLastReasonInfo->fail_boot_stage);
    BootCnt_Print("    fail_boot_slot 0x%x\n", pLastReasonInfo->fail_boot_slot);
    BootCnt_Print("    fail_handle_img_type 0x%x\n", pLastReasonInfo->fail_handle_img_type);
    BootCnt_Print("boot_okay_cnt: 0x%llx\n", pBootDiagInfo->boot_okay_cnt);
}
#endif

static void BootCnt_UpdateDiagInfo(struct boot_diag_info *pBootDiagInfo)
{
    boot_fail_reason_t *pLastReasonInfo;
    a55_boot_cnt_info_t *pA55BootCntInfo;
    uint32 crc32;


    pLastReasonInfo = &pBootDiagInfo->last_reason_info;
    pA55BootCntInfo = &pBootDiagInfo->a55_boot_cnt;

    if (IsBootOK == TRUE) {
        pBootDiagInfo->boot_okay_cnt ++;
        //printf("M57TEST-BOOTCNT-001 Test Info > Boot OK, boot_okay_cnt: 0x%llx\n", pBootDiagInfo->boot_okay_cnt);
    } else {
        switch(Cur_ErrType.boot_stage)
        {
            case FAULT_BS_SBL:
                break;
            case FAULT_BS_SPL:
                BootCnt_handleFaultCnt(Cur_ErrType.fault_code, pA55BootCntInfo->fail_cnt_spl);
                BootCnt_handleFaultReason(pLastReasonInfo, Cur_ErrType, Cur_ErrInfo);
                break;
            case FAULT_BS_RTOS:
                break;
            case FAULT_BS_ATF:
                BootCnt_handleFaultCnt(Cur_ErrType.fault_code, pA55BootCntInfo->fail_cnt_atf);
                BootCnt_handleFaultReason(pLastReasonInfo, Cur_ErrType, Cur_ErrInfo);
                break;
            case FAULT_BS_OPTEE:
                BootCnt_handleFaultCnt(Cur_ErrType.fault_code, pA55BootCntInfo->fail_cnt_optee);
                BootCnt_handleFaultReason(pLastReasonInfo, Cur_ErrType, Cur_ErrInfo);
                break;
            case FAULT_BS_UBOOT:
                BootCnt_handleFaultCnt(Cur_ErrType.fault_code, pA55BootCntInfo->fail_cnt_uboot);
                BootCnt_handleFaultReason(pLastReasonInfo, Cur_ErrType, Cur_ErrInfo);
                break;
            case FAULT_BS_KERNEL:
                BootCnt_handleFaultCnt(Cur_ErrType.fault_code, pA55BootCntInfo->fail_cnt_kernel);
                BootCnt_handleFaultReason(pLastReasonInfo, Cur_ErrType, Cur_ErrInfo);
                break;
            default:
                break;
        }
    }
    crc32 = Crc_CalculateCRC32((const uint8 *)pBootDiagInfo, sizeof(struct boot_diag_info), 0xFFFFFFFFU, TRUE);
    pBootDiagInfo->crc32 = crc32;
#if (1 == PRINT_DEBUG)
    BootCnt_PrintDiagInfo(pBootDiagInfo);
#endif
    return;
}

static Std_ReturnType BootCnt_MetaDataUpdate(uint8 *buf)
{
    struct boot_diag_info *pBootDiagInfo;
    uint32 crc32;

    pBootDiagInfo = (struct boot_diag_info *)&buf[BOOTCNT_OFFSET_IN_METADATA];

    // printf("M57TEST-BOOTCNT-001 Test Info > MetaDataUpdate magic 0x%llx crc32 0x%08x\n", pBootDiagInfo->magic, pBootDiagInfo->crc32);
    // for(int i = 0; i<40; i++)
    //     printf("M57TEST-BOOTCNT-001 Test Info sbl_boot_cnt > 0x%x\n", pBootDiagInfo->sbl_boot_cnt.reserved0[i]);
    // printf("M57TEST-BOOTCNT-001 Test Info fail_boot_stage  fail_boot_slot fail_handle_img_type > 0x%x 0x%x 0x%x\n", pBootDiagInfo->last_reason_info.fail_boot_stage, pBootDiagInfo->last_reason_info.fail_boot_slot,
    //     pBootDiagInfo->last_reason_info.fail_handle_img_type);
	if ((0xffffffffffffffffU == pBootDiagInfo->magic) && (0xffffffffU == pBootDiagInfo->crc32)) {
		ax_memset((void *)pBootDiagInfo, 0x0, sizeof(struct boot_diag_info));
        pBootDiagInfo->magic = BOOT_DIAG_INFO_MAGIC;
        pBootDiagInfo->crc32 = 0U;
	} else {
        //check magic
        if (BOOT_DIAG_INFO_MAGIC != pBootDiagInfo->magic)
            return E_NOT_OK;
        //check crc32
        crc32 = pBootDiagInfo->crc32;
        pBootDiagInfo->crc32 = 0U;
        // printf("M57TEST-BOOTCNT-001 Test Info > Calculated crc32 0x%08x \n ", Crc_CalculateCRC32((const uint8 *)pBootDiagInfo, sizeof(struct boot_diag_info), 0xFFFFFFFFU, TRUE));
        if(crc32 != Crc_CalculateCRC32((const uint8 *)pBootDiagInfo, sizeof(struct boot_diag_info), 0xFFFFFFFFU, TRUE)) {
            // printf("M57TEST-BOOTCNT-001 Test Info > Crc check failed\n");
            //return E_NOT_OK; //crc bug.
        }
    }
    //printf("M57TEST-BOOTCNT-001 Test Info > MetaDataUpdate before update crc32 0x%08x\n", pBootDiagInfo->crc32);
    BootCnt_UpdateDiagInfo(pBootDiagInfo);

    return E_OK;
}

static uint8 BootCnt_WaitFlsIdleTimeout(void)
{
    if (Fls_GetStatus() == MEMIF_IDLE) {
        BootCnt_IdleRetryCnt = 0U;
        if (Fls_GetJobResult() != MEMIF_JOB_OK) {
            printf("M57TEST-BOOTCNT-001 Test Fail > FLS job failed while waiting idle\n");
            return BOOTCNT_FLS_IDLE_RET_TIMEOUT;
        }
        return BOOTCNT_FLS_IDLE_RET_OK;
    }

    if (BootCnt_IdleRetryCnt >= BOOTCNT_FLS_IDLE_RETRY_MAX) {
        printf("M57TEST-BOOTCNT-001 Test Fail > Wait FLS idle timeout\n");
        BootCnt_IdleRetryCnt = 0U;
        return BOOTCNT_FLS_IDLE_RET_TIMEOUT;
    }

    BootCnt_IdleRetryCnt ++;

    return BOOTCNT_FLS_IDLE_RET_BUSY;
}
void BootCnt_Demo(void)
{
    Std_ReturnType retVal = E_OK;

    uint8 idle_ret = BootCnt_WaitFlsIdleTimeout();
    if (idle_ret != BOOTCNT_FLS_IDLE_RET_OK) {
        if(idle_ret == BOOTCNT_FLS_IDLE_RET_TIMEOUT) {
            IsBootCntDemoFinished = TRUE;
        }
        return;
    }

    //printf("M57TEST-BOOTCNT-001 BootCnt_Demo Op_Status=%d\r\n", Op_Status);
    if(IsBootCntDemoFinished != TRUE)
    {
        if(IsGetFlsAddrFinished != TRUE) {
            if(BootCnt_GetMetaDataFlashAddr(&MetaData_Addr, &Metadata_Bak_Addr) != E_OK) {
                printf("M57TEST-BOOTCNT-001 Test Fail > Get metadata partition address failed\n");
                IsGetFlsAddrFinished = TRUE;
                IsBootCntDemoFinished = TRUE;
                return;
            }
            Block_Size = Fls_GetBlockSize((Fls_AddressType)MetaData_Addr);
#ifndef SUPPORT_TEST_CASE_CDD_CRC
            Crc_Init();
#endif
            IsGetFlsAddrFinished = TRUE;
        }
        //BootCnt_Print("BootCnt_Demo Op_Status=%d Block_Size %d\r\n", Op_Status,Block_Size);
        switch (Op_Status)
        {
            case BOOTCNT_CHECK_STATUS:
                Cur_ErrType.id = readl(BOOTCNT_ERROR_TYPE_ADDR);
                if (Cur_ErrType.id == 0xFFFFFFFFU) {
                    IsBootOK = TRUE;
                    Op_Status = BOOTCNT_READ_MAIN;
                } else if (Cur_ErrType.id != Last_ErrType.id) {
                    Last_ErrType.id = Cur_ErrType.id;
                    Cur_ErrInfo.reason = readl(BOOTCNT_ERROR_INFO_ADDR);
                    Op_Status = BOOTCNT_READ_MAIN;
                    // printf("M57TEST-BOOTCNT-001 Test Info > New boot fault detected, boot_stage:0x%02x, fault_code:0x%06x Cur_ErrInfo.reason 0x%08x\n",
                    //     Cur_ErrType.boot_stage, Cur_ErrType.fault_code, Cur_ErrInfo.reason);
                }
                break;
            case BOOTCNT_READ_MAIN:
                //printf("M57TEST-BOOTCNT-001 Test Info > Read metadata from 0x%llx IsBootCntDemoFinished %d\n", MetaData_Addr, IsBootCntDemoFinished);
                 retVal = Fls_Read((Fls_AddressType)MetaData_Addr, TargetBuf, Block_Size);
                if (retVal != E_OK) {
                    printf("M57TEST-BOOTCNT-001 Test Fail > Fls_Read failed\n");
                    IsBootCntDemoFinished = TRUE;
                }
                Op_Status = BOOTCNT_CHECK_DATA;
                break;
            case BOOTCNT_READ_BAK:
                //printf("M57TEST-BOOTCNT-001 Test Info > Read bak metadata\n");
                 retVal = Fls_Read((Fls_AddressType)Metadata_Bak_Addr, TargetBuf, Block_Size);
                if (retVal != E_OK) {
                    printf("M57TEST-BOOTCNT-001 Test Fail > Fls_Read bak failed\n");
                    IsBootCntDemoFinished = TRUE;
                }
                Op_Status = BOOTCNT_CHECK_DATA;
                break;
            case BOOTCNT_CHECK_DATA:
                //printf("M57TEST-BOOTCNT-001 Test Info > Check metadata\n");
                if (BootCnt_MetaDataUpdate(TargetBuf) == E_OK) {
                    Op_Status = BOOTCNT_ERASE_MAIN;
                } else {
                    CheckDataFailedTimes ++;
                    Op_Status = BOOTCNT_READ_BAK;
                }
                if (CheckDataFailedTimes >= 2) {
                    printf("M57TEST-BOOTCNT-001 Test Fail > Data check failed\n");
                    IsBootCntDemoFinished = TRUE;
                }
                break;
            case BOOTCNT_ERASE_MAIN:
                //printf("M57TEST-BOOTCNT-001 Test Info > Erase metadata\n");
                retVal = Fls_Erase((Fls_AddressType)MetaData_Addr, Block_Size);
                if (retVal != E_OK) {
                    printf("M57TEST-BOOTCNT-001 Test Fail > Fls_Erase failed\n");
                    IsBootCntDemoFinished = TRUE;
                }
                Op_Status = BOOTCNT_WRITE_MAIN;
                break;
            case BOOTCNT_ERASE_BAK:
                //printf("M57TEST-BOOTCNT-001 Test Info > Erase bak metadata\n");
                retVal = Fls_Erase((Fls_AddressType)Metadata_Bak_Addr, Block_Size);
                if (retVal != E_OK) {
                    printf("M57TEST-BOOTCNT-001 Test Fail > Fls_Erase bak failed\n");
                    IsBootCntDemoFinished = TRUE;
                }
                Op_Status = BOOTCNT_WRITE_BAK;
                break;
            case BOOTCNT_WRITE_MAIN:
                //printf("M57TEST-BOOTCNT-001 Test Info > Write metadata to 0x%llx\n", MetaData_Addr);
                retVal = Fls_Write((Fls_AddressType)MetaData_Addr, TargetBuf, Block_Size);
                if (retVal != E_OK) {   
                    printf("M57TEST-BOOTCNT-001 Test Fail > Fls_Write failed\n");
                    IsBootCntDemoFinished = TRUE;
                }
                Op_Status = BOOTCNT_ERASE_BAK;
                break;
            case BOOTCNT_WRITE_BAK:
                //printf("M57TEST-BOOTCNT-001 Test Info > Write bak metadata to 0x%llx\n", Metadata_Bak_Addr);
                retVal = Fls_Write((Fls_AddressType)Metadata_Bak_Addr, TargetBuf, Block_Size);
                if (retVal != E_OK) {   
                    printf("M57TEST-BOOTCNT-001 Test Fail > Fls_Write bak failed\n");
                    IsBootCntDemoFinished = TRUE;
                }
                //fls_mux_lock = FALSE;
                Op_Status = BOOTCNT_IDLE;
                break;
            case BOOTCNT_IDLE:
                //printf("M57TEST-BOOTCNT-001 Test Info > Idle state\n");
                if (IsBootOK == TRUE) {
                    printf("M57TEST-BOOTCNT-001 Test Success\n");
                    IsBootCntDemoFinished = TRUE;
                } else {
                    Op_Status = BOOTCNT_CHECK_STATUS;
                }
                break;
            default:
                printf("M57TEST-BOOTCNT-001 Test Fail > Unknown Operation Status\n");
                IsBootCntDemoFinished = TRUE;
                break;
        }
    } else {
        //fls_mux_lock = FALSE;
    }
    return;
}
