// PRQA MS "dma_error" ALL EOF
// PRQA MS "REG_WRITE32" ALL EOF
/**
 *  \file     Dma_stl.c
 *
 *  \brief    This file contains DMA MCAL driver stl functions
 *
 */

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */
#include "McalLib.h"
#include "Reg_eSys_Common.h"
#include "Reg_eSys_Dma.h"
#include "StdRegMacros.h"
#include "Reg_eSys.h"
#include "Diag.h"
#include "Diag_Cfg.h"
#include "Dma.h"
#include "Fcu.h"
#include "Ecm.h"
#include "Dma_stl.h"

/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */
#define AX_DMAPER_LOCKSTEP              (AXERA_SAFETY_SYS_GLB_BASEADDR + (uint32)0x000UL)
#define AX_DMAPER_LOCKSTEP_INIT_DONE    (AXERA_SAFETY_SYS_GLB_BASEADDR + (uint32)0x21CUL)

#define AX_DMAPER_FAULT_MASK        (AXERA_DMA_PER_2_BASEADDR + (uint32)0x2F4UL)
#define AX_DMAPER_FAULT_RAW         (AXERA_DMA_PER_2_BASEADDR + (uint32)0x2F8UL)
#define AX_DMAPER_FAULT_STA         (AXERA_DMA_PER_2_BASEADDR + (uint32)0x2FCUL)
#define AX_DMAPER_FAULT_CLEAR       (AXERA_DMA_PER_2_BASEADDR + (uint32)0x300UL)

#define AX_DMAPER_ECC_ERR_INJECT    (AXERA_DMA_PER_2_BASEADDR + (uint32)0x304UL)

#define DMAC_DEFAULT_MASK           (0xFFFFFFFFUL)
#define DMAC_WRITE_TIME_MAX         (3U)

#define FCU_SAFETY_DMAPER_LOCKSTEP  (90)
#define FCU_SAFETY_DMAPER_RCCU      (91)
#define FCU_SAFETY_DMAPER_CHECK     (92)
#define ECM_SAFETY_DMAPER           (5)

#define DMA_REG_DECLARE(_addr, _mask)       \
            { .addr = (_addr), .mask = (_mask)}

/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */
enum {
    DMAPER_LOCKSTEP_INFO            = 0x0FE8, //GENMASK(11, 3),
    DMAPER_LOCKSTEP_INJ             = BIT(2),
    DMAPER_LOCKSTEP_CLEAR           = BIT(1),
    DMAPER_LOCKSTEP_OPEN            = BIT(0),
};

enum {
    DMAPER_FAULT_ALL                = 0x0007, //GENMASK(2, 0),
    DMAPER_FAULT_LLI_ILLEGAL_CHANGE = BIT(2),
    DMAPER_FAULT_WR_TO_RO_REG       = BIT(1),
    DMAPER_FAULT_REG_ILLEGAL_RW     = BIT(0),
};

struct dma_register_info {
    uint32 addr;
    uint32 val;
    uint32 mask;
};

/* ========================================================================== */
/*                 Internal Function Declarations                             */
/* ========================================================================== */

/* ========================================================================== */
/*                            Global Variables                                */
/* ========================================================================== */

/* ========================================================================== */
/*                            Local Variables                                */
/* ========================================================================== */


/* Used to save the register values that need to be periodically read back */
static struct dma_register_info dmaper_check_regs[] = {
    DMA_REG_DECLARE(AX_DMAPER_CHN_EN,               DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CTRL,                 DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_TIMEOUT_REQ,          DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_TIMEOUT_RD,           DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CHN_PRIORITY,         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CHN_LLI_H(0),         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CHN_LLI_L(0),         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CHN_LLI_H(1),         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CHN_LLI_L(1),         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CHN_LLI_H(2),         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CHN_LLI_L(2),         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CHN_LLI_H(3),         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CHN_LLI_L(3),         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CHN_LLI_H(4),         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CHN_LLI_L(4),         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CHN_LLI_H(5),         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CHN_LLI_L(5),         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CHN_LLI_H(6),         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CHN_LLI_L(6),         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CHN_LLI_H(7),         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_CHN_LLI_L(7),         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_HIGH_PERF,            DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_INT_GLB_MASK,         DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_INT_RESP_ERR_MASK,    DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_INT_MASK(0),          DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_INT_MASK(1),          DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_INT_MASK(2),          DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_INT_MASK(3),          DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_INT_MASK(4),          DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_INT_MASK(5),          DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_INT_MASK(6),          DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_INT_MASK(7),          DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_FAULT_MASK,           DMAC_DEFAULT_MASK),
    DMA_REG_DECLARE(AX_DMAPER_ECC_ERR_INJECT,       DMAC_DEFAULT_MASK)
};

static int dmaper_rb_err = 0;

/**
 * @brief This function dma module Write-Rback check implementation.
 *
 * @param set_addr The address to which the value should be written.
 * @param set_val The value to be written to the specified address.
 *
 */
void Dma_Stl_Wrback_Check(uint32 set_addr, uint32 set_val)
{
    uint32 rback_val = 0, i = 0, mask = 0;
    uint8 ret = 0, times = 0;
    DIAG_ERROR(dma_write_rback_err, DIAG_MID_DMAPER, DIAG_EID_DMAPER_REG_READBACK_ERROR, 0);
    DIAG_ERROR(dma_write_rback_odds, DIAG_MID_DMAPER, DIAG_EID_DMAPER_REG_READBACK_ODDS, 0);

    for (i = 0; i < ARRAY_SIZE(dmaper_check_regs); i++) {
        if (dmaper_check_regs[i].addr == set_addr) {
            mask = dmaper_check_regs[i].mask;
            break;
        }
    }

    if (mask != 0U) {
        while (times < DMAC_WRITE_TIME_MAX) {
            REG_WRITE32(set_addr, set_val);
            rback_val = REG_READ32(set_addr);
            if ((rback_val & mask) == (set_val & mask)) {
                break;
            }
            times++;
        }
        dmaper_check_regs[i].val = rback_val;
    } else {
        REG_WRITE32(set_addr, set_val);
    }

    if (times == DMAC_WRITE_TIME_MAX) {
        dmaper_rb_err++;
        dma_error("write_rback_err %d: reg %#x, val %#x, rb_val %#x\n", dmaper_rb_err, set_addr, set_val, rback_val);
    }

    ret = Diag_ShouldInjection(&dma_write_rback_err);
    if ((times == DMAC_WRITE_TIME_MAX) || ret != 0U) {
        ret = Diag_SendError(&dma_write_rback_err);
        if (ret != 0U)
            dma_error("Diag_SendError error: write_rback_err!\n");
    }

    ret = Diag_ShouldInjection(&dma_write_rback_odds);
    if ((times > 0U && times < DMAC_WRITE_TIME_MAX) || ret != 0U) {
        ret = Diag_SendError(&dma_write_rback_odds);
        if (ret != 0U)
            dma_error("Diag_SendError error: write_rback_odds!\n");
    }
}

void Dma_Stl_Startup_Error(uint32 status)
{
    uint8 ret = 0;
    DIAG_ERROR(startup_check, DIAG_MID_DMAPER, DIAG_EID_DMAPER_STARTUP_CHECK_ERROR, 0);

    if (status != 0U || dmaper_rb_err != 0) {
        ret = Diag_SendError(&startup_check);
        if (ret != 0U)
            dma_error("Diag_SendError error: startup_check!\n");
    }
}

void Dma_Stl_Chan_HSK_Timeout(uint32 chn_status)
{
    uint8 ret = 0;
    DIAG_ERROR(hsk_timtout, DIAG_MID_DMAPER, DIAG_EID_DMAPER_HSK_TIMEOUT_ERROR, 0);

    ret = Diag_ShouldInjection(&hsk_timtout);
    if ((chn_status & (uint32)HSK_TIMEOUT_ERR) != 0U || ret != 0U) {
        ret = Diag_SendError(&hsk_timtout);
        if (ret != 0U)
            dma_error("Diag_SendError error: hsk_timtout!\n");
    }
}

void Dma_Stl_Resp_Error(uint32 resp_err_status)
{
    uint8 ret = 0;
    DIAG_ERROR(rd_timtout,  DIAG_MID_DMAPER, DIAG_EID_DMAPER_RD_TIMEOUT_ERROR, 0);
    DIAG_ERROR(lli_rd_resp, DIAG_MID_DMAPER, DIAG_EID_DMAPER_LLI_RD_RESP_ERROR, 0);
    DIAG_ERROR(src_rd_resp, DIAG_MID_DMAPER, DIAG_EID_DMAPER_SRC_RD_RESP_ERROR, 0);
    DIAG_ERROR(dst_wr_resp, DIAG_MID_DMAPER, DIAG_EID_DMAPER_DST_WR_RESP_ERROR, 0);

    ret = Diag_ShouldInjection(&lli_rd_resp);
    if ((resp_err_status & (uint32)LLI_RD_RESP_ERR) != 0U || ret != 0U) {
        ret = Diag_SendError(&lli_rd_resp);
        if (ret != 0U)
            dma_error("Diag_SendError error: lli_rd_resp!\n");
    }

    ret = Diag_ShouldInjection(&src_rd_resp);
    if ((resp_err_status & (uint32)SRC_RD_RESP_ERR) != 0U || ret != 0U) {
        ret = Diag_SendError(&src_rd_resp);
        if (ret != 0U)
            dma_error("Diag_SendError error: src_wr_resp!\n");
    }

    ret = Diag_ShouldInjection(&dst_wr_resp);
    if ((resp_err_status & (uint32)DST_WR_RESP_ERR) != 0U || ret != 0U) {
        ret = Diag_SendError(&dst_wr_resp);
        if (ret != 0U)
            dma_error("Diag_SendError error: dst_wr_resp!\n");
    }

    ret = Diag_ShouldInjection(&rd_timtout);
    if ((resp_err_status & (uint32)RD_TIMEOUT_ERR) != 0U || ret != 0U) {
        ret = Diag_SendError(&rd_timtout);
        if (ret != 0U)
            dma_error("Diag_SendError error: rd_timtout!\n");
    }
}

/**
 * @brief Callback function for DMA cycle readback.
 *
 * This function performs a self-test by reading back DMA register values and comparing them
 * with expected values. If a mismatch is detected or if an error injection is requested,
 * an error is reported.
 *
 * @param pData Pointer to data (unused in this function).
 * @return E_OK on success.
 *
 */
static sint32 Dma_Stl_CycleRbackCallback(void *pData)
{
    uint32 i = 0, dma_per_regs_err = 0;
    uint32 readback_val;
    uint8 ret = 0;
    DIAG_ERROR(dma_rback_cycle_err, DIAG_MID_DMAPER, DIAG_EID_DMAPER_REG_CYCLECHECK_ERROR, 0);
    DIAG_ERROR(startup_check,       DIAG_MID_DMAPER, DIAG_EID_DMAPER_STARTUP_CHECK_ERROR, 0);
    DIAG_ERROR(lli_illegal,         DIAG_MID_DMAPER, DIAG_EID_DMAPER_LLI_ILLEGAL_CHANGE_ERROR, 0);
    DIAG_ERROR(wr_to_ro,            DIAG_MID_DMAPER, DIAG_EID_DMAPER_WR_TO_RO_REG_ERROR, 0);
    DIAG_ERROR(reg_illegal_rw,      DIAG_MID_DMAPER, DIAG_EID_DMAPER_REG_ILLEGAL_RW_ERROR, 0);
    DIAG_ERROR(lockstep,            DIAG_MID_DMAPER, DIAG_EID_DMAPER_LOCKSTEP_ERROR, 0);
    DIAG_ERROR(ecc,                 DIAG_MID_DMAPER, DIAG_EID_DMAPER_CORRECTABLE_ECC_ERROR, 0);
    DIAG_ERROR(unecc,                 DIAG_MID_DMAPER, DIAG_EID_DMAPER_UNCORRECTABLE_ECC_ERROR, 0);

    for (i = 0; i < ARRAY_SIZE(dmaper_check_regs); i++) {
        readback_val = REG_READ32(dmaper_check_regs[i].addr) & dmaper_check_regs[i].mask;
        if ((dmaper_check_regs[i].val & dmaper_check_regs[i].mask) != readback_val) {
            dma_error("reg %#x, val %#x, rb_val %#x\n",
                    dmaper_check_regs[i].addr, dmaper_check_regs[i].val, readback_val);
            dma_per_regs_err++;
            dmaper_check_regs[i].val = readback_val;
        }
    }
    ret = Diag_ShouldInjection(&dma_rback_cycle_err);
    if (dma_per_regs_err > 0U || ret != 0U) {
        ret = Diag_SendError(&dma_rback_cycle_err);
        if (ret != 0U)
            dma_error("Diag_SendError error: rback_cycle_err!\n");
    }

    ret = Diag_ShouldInjection(&startup_check);
    if (ret != 0U) {
        ret = Diag_SendError(&startup_check);
        if (ret != 0U)
            dma_error("Diag_SendError error: startup_check!\n");
    }

    ret = Diag_ShouldInjection(&lli_illegal);
    if (ret != 0U) {
        ret = Diag_SendError(&lli_illegal);
        if (ret != 0U)
            dma_error("Diag_SendError error: lli_illegal!\n");
    }

    ret = Diag_ShouldInjection(&wr_to_ro);
    if (ret != 0U) {
        REG_WRITE32(AX_DMAPER_STA, ret);
    }

    ret = Diag_ShouldInjection(&reg_illegal_rw);
    if (ret != 0U) {
        REG_WRITE32((AXERA_DMA_PER_2_BASEADDR + 0x400U), ret);
    }

    ret = Diag_ShouldInjection(&lockstep);
    if (ret != 0U) {
        REG_WRITE32(AX_DMAPER_LOCKSTEP, DMAPER_LOCKSTEP_OPEN | DMAPER_LOCKSTEP_INJ);
    }

    ret = Diag_ShouldInjection(&ecc);
    if (ret != 0U) {
        Dma_Stl_Wrback_Check(AX_DMAPER_ECC_ERR_INJECT, 1);
    }

    ret = Diag_ShouldInjection(&unecc);
    if (ret != 0U) {
        ret = Diag_SendError(&unecc);
        if (ret != 0U)
            dma_error("Diag_SendError error: uncorrectable ecc!\n");
    }

    return (sint32)E_OK;
}

/**
 * @brief DMA FCU Interrupt Service Routine.
 *
 * fcu 90
 * fcu 91
 * fcu 92
 *
 * @return NA
 */
static sint32 Dma_Stl_Fcu_Isr (uint32 hw_code, void *pdata)
{
    uint32 u32_val;
    uint8 ret = 0;
    DIAG_ERROR(lli_illegal,     DIAG_MID_DMAPER, DIAG_EID_DMAPER_LLI_ILLEGAL_CHANGE_ERROR, 0);
    DIAG_ERROR(wr_to_ro,        DIAG_MID_DMAPER, DIAG_EID_DMAPER_WR_TO_RO_REG_ERROR, 0);
    DIAG_ERROR(reg_illegal_rw,  DIAG_MID_DMAPER, DIAG_EID_DMAPER_REG_ILLEGAL_RW_ERROR, 0);
    DIAG_ERROR(lockstep,        DIAG_MID_DMAPER, DIAG_EID_DMAPER_LOCKSTEP_ERROR, 0);

    dma_debug("Dma fcu irq %d\n", hw_code);

    u32_val = REG_READ32(AX_DMAPER_FAULT_STA);  //  read fault sta
    if (u32_val != 0U) {
        Dma_Stl_Wrback_Check(AX_DMAPER_FAULT_CLEAR, u32_val);   //  clear fault sta

        if ((u32_val & (uint32)DMAPER_FAULT_REG_ILLEGAL_RW)  != 0U) {
            ret = Diag_SendError(&reg_illegal_rw);
            if (ret != 0U)
                dma_error("Diag_SendError error: reg_illegal_rw!\n");
        }

        if ((u32_val & (uint32)DMAPER_FAULT_WR_TO_RO_REG)  != 0U) {
            ret = Diag_SendError(&wr_to_ro);
            if (ret != 0U)
                dma_error("Diag_SendError error: wr_to_ro!\n");
        }

        if ((u32_val & (uint32)DMAPER_FAULT_LLI_ILLEGAL_CHANGE)  != 0U) {
            ret = Diag_SendError(&lli_illegal);
            if (ret != 0U)
                dma_error("Diag_SendError error: lli_illegal!\n");
        }
    }

    u32_val = REG_READ32(AX_DMAPER_LOCKSTEP);
    if ((u32_val & (uint32)DMAPER_LOCKSTEP_INFO) != 0U) {
        REG_WRITE32(AX_DMAPER_LOCKSTEP, DMAPER_LOCKSTEP_OPEN | DMAPER_LOCKSTEP_CLEAR);
        REG_WRITE32(AX_DMAPER_LOCKSTEP, DMAPER_LOCKSTEP_OPEN);

        ret = Diag_SendError(&lockstep);
        if (ret != 0U)
            dma_error("Diag_SendError error: lockstep!\n");
    }

    return (sint32)ret;
}

/**
 * @brief DMA ECM Interrupt Service Routine.
 *
 * ecm_safety 5 0 0
 * ecm_safety 5 1 0
 *
 * @return NA
 */
static sint32 Dma_Stl_Correctable_Ecm_Isr (uint32 hw_code, void *pdata)
{
    uint8 ret = 0;
    DIAG_ERROR(ecc, DIAG_MID_DMAPER, DIAG_EID_DMAPER_CORRECTABLE_ECC_ERROR, 0);

    dma_debug("Dma ecm irq %d\n", hw_code);

    Dma_Stl_Wrback_Check(AX_DMAPER_ECC_ERR_INJECT, 0);
    ret = Diag_SendError(&ecc);
    if (ret != 0U)
        dma_error("Diag_SendError error: correctable ecc!\n");

    return (sint32)ret;
}

/**
 * @brief DMA ECM Interrupt Service Routine.
 *
 * ecm_safety 5 0 0
 * ecm_safety 5 1 0
 *
 * @return NA
 */
static sint32 Dma_Stl_Uncorrectable_Ecm_Isr (uint32 hw_code, void *pdata)
{
    uint8 ret = 0;
    DIAG_ERROR(ecc, DIAG_MID_DMAPER, DIAG_EID_DMAPER_UNCORRECTABLE_ECC_ERROR, 0);

    dma_debug("Dma ecm irq %d\n", hw_code);

    ret = Diag_SendError(&ecc);
    if (ret != 0U)
        dma_error("Diag_SendError error: uncorrectable ecc!\n");

    return (sint32)ret;
}

/**
 * @brief Initializes the DMA self-test library (STL).
 *
 * This function registers the periodic readback functions with the diagnostic module.
 * It also enables and registers the lockstep and fault irq of DMA.
 *
 * @return Std_ReturnType
 *         - E_OK: Initialization successful.
 *         - E_NOT_OK: Initialization failed.
 */
Std_ReturnType Dma_Stl_Init(void)
{
    Std_ReturnType ret;
    uint32 i = 0;

    /* Read and init the value of register thad need periodic readback check*/
    for (i = 0; i < ARRAY_SIZE(dmaper_check_regs); i++) {
        dmaper_check_regs[i].val = REG_READ32(dmaper_check_regs[i].addr) & dmaper_check_regs[i].mask;
    }

    Fcu_RequestChannel(FCU_SAFETY_DMAPER_LOCKSTEP, Dma_Stl_Fcu_Isr, NULL_PTR);
    Fcu_RequestChannel(FCU_SAFETY_DMAPER_RCCU, Dma_Stl_Fcu_Isr, NULL_PTR);
    Fcu_RequestChannel(FCU_SAFETY_DMAPER_CHECK, Dma_Stl_Fcu_Isr, NULL_PTR);
    Ecm_RequestChannel(ECM_SAFETY_DMAPER, 0, Dma_Stl_Correctable_Ecm_Isr, NULL_PTR);
    Ecm_RequestChannel(ECM_SAFETY_DMAPER, 1, Dma_Stl_Uncorrectable_Ecm_Isr, NULL_PTR);

    REG_WRITE32(AX_DMAPER_LOCKSTEP, DMAPER_LOCKSTEP_OPEN);          //  enable lockstep check
    Dma_Stl_Wrback_Check(AX_DMAPER_FAULT_MASK, DMAPER_FAULT_ALL);   //  enable fault

    /* Register the periodic readback STL cycle callback function */
    ret = Diag_AddModuleCycleCallback(DIAG_MID_DMAPER, Dma_Stl_CycleRbackCallback, NULL_PTR);
    if (E_OK != ret) {
        dma_error("Failed to register cycle readback callback, ret %d\n", ret);
        return E_NOT_OK;
    }

    return E_OK;
}

/**
 * @brief Deinitializes the DMA self-test library (STL).
 *
 * This function disable lockstep and fault irq of DMA.
 *
 * @return none
 */
void Dma_Stl_DeInit(void)
{
    REG_WRITE32(AX_DMAPER_LOCKSTEP, 0);             //  disable lockstep check
    Dma_Stl_Wrback_Check(AX_DMAPER_FAULT_MASK, 0);  //  disable fault
}
