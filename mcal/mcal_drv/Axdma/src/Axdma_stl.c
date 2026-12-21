// PRQA MS "axdma_debug" ALL EOF
// PRQA MS "axdma_error" ALL EOF
// PRQA MS "REG_WRITE32" ALL EOF
/**
 *  \file     Axdma_stl.c
 *
 *  \brief    This file contains AXDMA MCAL driver stl functions
 *
 */

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */
#include "McalLib.h"
#include "Reg_eSys_Common.h"
#include "Reg_eSys_Axdma.h"
#include "StdRegMacros.h"
#include "Reg_eSys.h"
#include "Diag.h"
#include "Diag_Cfg.h"
#include "Fcu.h"
#include "Ecm.h"
#include "Axdma.h"
#include "Axdma_stl.h"

/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */
#define AXDMA_REG_LOCKSTEP              (AXERA_SAFETY_SYS_GLB_BASEADDR + (uint32)0x1F8UL)
#define AXDMA_REG_LOCKSTEP_INIT_DONE    (AXERA_SAFETY_SYS_GLB_BASEADDR + (uint32)0x220UL)

#define AXDMA_REG_FAULT_MASK        (AXERA_DMA_1_BASEADDR + (uint32)0x1FCUL)
#define AXDMA_REG_FAULT_RAW         (AXERA_DMA_1_BASEADDR + (uint32)0x200UL)
#define AXDMA_REG_FAULT_STA         (AXERA_DMA_1_BASEADDR + (uint32)0x204UL)
#define AXDMA_REG_FAULT_CLEAR       (AXERA_DMA_1_BASEADDR + (uint32)0x208UL)

#define AXDMA_REG_ECC_ERR_INJECT    (AXERA_DMA_1_BASEADDR + (uint32)0x1F8UL)

#define AXDMA_DEFAULT_MASK          (0xFFFFFFFFUL)
#define AXDMA_WRITE_TIME_MAX        (3U)

#define FCU_SAFETY_AXDMA_LOCKSTEP   (93)
#define FCU_SAFETY_AXDMA_RCCU       (94)
#define FCU_SAFETY_AXDMA_CHECK      (95)
#define ECM_SAFETY_AXDMA            (4)

#define AXDMA_REG_DECLARE(_addr, _mask)       \
            { .addr = (_addr), .mask = (_mask)}

/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */
enum {
    AXDMA_LOCKSTEP_INFO            = 0x0FE8, //GENMASK(11, 3),
    AXDMA_LOCKSTEP_INJ             = BIT(2),
    AXDMA_LOCKSTEP_CLEAR           = BIT(1),
    AXDMA_LOCKSTEP_OPEN            = BIT(0),
};

enum {
    AXDMA_FAULT_ALL                = 0x0007, //GENMASK(2, 0),
    AXDMA_FAULT_LLI_ILLEGAL_CHANGE = BIT(2),
    AXDMA_FAULT_WR_TO_RO_REG       = BIT(1),
    AXDMA_FAULT_REG_ILLEGAL_RW     = BIT(0),
};

enum {
    AXDMA_AXI_WR_ERR               = BIT(5),
    AXDMA_AXI_RD_ERR               = BIT(4),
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
static struct dma_register_info axdma_check_regs[] = {
    AXDMA_REG_DECLARE(AXDMA_REG_CTRL,              AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_LLI_BASE_H,        AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_LLI_BASE_L,        AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_INT_GLB_MASK,      AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_INT_MASK_X(0),     AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_INT_MASK_X(1),     AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_INT_MASK_X(2),     AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_INT_MASK_X(3),     AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_INT_MASK_X(4),     AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_INT_MASK_X(5),     AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_INT_MASK_X(6),     AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_INT_MASK_X(7),     AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_INT_MASK_X(8),     AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_INT_MASK_X(9),     AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_INT_MASK_X(10),    AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_INT_MASK_X(11),    AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_INT_MASK_X(12),    AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_INT_MASK_X(13),    AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_INT_MASK_X(14),    AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_INT_MASK_X(15),    AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_ECC_ERR_INJECT,    AXDMA_DEFAULT_MASK),
    AXDMA_REG_DECLARE(AXDMA_REG_FAULT_MASK,        AXDMA_DEFAULT_MASK),
};


/**
 * @brief This function axdma module Write-Rback check implementation.
 *
 * @param set_addr The address to which the value should be written.
 * @param set_val The value to be written to the specified address.
 *
 */
void Axdma_Stl_Wrback_Check(uint32 set_addr, uint32 set_val)
{
    uint32 rback_val = 0, i = 0, mask = 0;
    uint8 ret = 0, times = 0;
    DIAG_ERROR(dma_write_rback_err, DIAG_MID_AXDMA, DIAG_EID_AXDMA_REG_READBACK_ERROR, 0);
    DIAG_ERROR(dma_write_rback_odds, DIAG_MID_AXDMA, DIAG_EID_AXDMA_REG_READBACK_ODDS, 0);

    for (i = 0; i < ARRAY_SIZE(axdma_check_regs); i++) {
        if (axdma_check_regs[i].addr == set_addr) {
            mask = axdma_check_regs[i].mask;
            break;
        }
    }

    if (mask != 0U) {
        while (times < AXDMA_WRITE_TIME_MAX) {
            REG_WRITE32(set_addr, set_val);
            rback_val = REG_READ32(set_addr);
            if ((rback_val & mask) == (set_val & mask)) {
                break;
            }
            times++;
        }
        axdma_check_regs[i].val = rback_val;
    } else {
        REG_WRITE32(set_addr, set_val);
    }

    ret = Diag_ShouldInjection(&dma_write_rback_err);
    if ((times == AXDMA_WRITE_TIME_MAX) || ret != 0U) {
        ret = Diag_SendError(&dma_write_rback_err);
        if (ret != 0U)
            axdma_error("Diag_SendError error: write_rback_err!\n");
    }

    ret = Diag_ShouldInjection(&dma_write_rback_odds);
    if ((times > 0U && times < AXDMA_WRITE_TIME_MAX) || ret != 0U) {
        ret = Diag_SendError(&dma_write_rback_odds);
        if (ret != 0U)
            axdma_error("Diag_SendError error: write_rback_odds!\n");
    }
}

void Axdma_Stl_Irq_Error(uint32 irq_status)
{
    uint8 ret = 0;
    DIAG_ERROR(src_rd_err, DIAG_MID_AXDMA, DIAG_EID_AXDMA_SRC_RD_ERROR, 0);
    DIAG_ERROR(dst_wr_err, DIAG_MID_AXDMA, DIAG_EID_AXDMA_DST_WR_ERROR, 0);

    ret = Diag_ShouldInjection(&src_rd_err);
    if ((irq_status & (uint32)AXDMA_AXI_RD_ERR) != 0U || ret != 0U) {
        ret = Diag_SendError(&src_rd_err);
        if (ret != 0U)
            axdma_error("Diag_SendError error: src_rd_err!\n");
    }
    ret = Diag_ShouldInjection(&dst_wr_err);
    if ((irq_status & (uint32)AXDMA_AXI_WR_ERR) != 0U || ret != 0U) {
        ret = Diag_SendError(&dst_wr_err);
        if (ret != 0U)
            axdma_error("Diag_SendError error: dst_wr_err!\n");
    }
}

/**
 * @brief Callback function for AXDMA cycle readback.
 *
 * This function performs a self-test by reading back AXDMA register values and comparing them
 * with expected values. If a mismatch is detected or if an error injection is requested,
 * an error is reported.
 *
 * @param pData Pointer to data (unused in this function).
 * @return E_OK on success.
 *
 */
static sint32 Axdma_Stl_CycleRbackCallback(void *pData)
{
    uint32 i = 0, dma_per_regs_err = 0;
    uint32 readback_val;
    uint8 ret = 0;
    DIAG_ERROR(dma_rback_cycle_err, DIAG_MID_AXDMA, DIAG_EID_AXDMA_REG_CYCLECHECK_ERROR, 0);
    DIAG_ERROR(lli_illegal,         DIAG_MID_AXDMA, DIAG_EID_AXDMA_LLI_ILLEGAL_CHANGE_ERROR, 0);
    DIAG_ERROR(wr_to_ro,            DIAG_MID_AXDMA, DIAG_EID_AXDMA_WR_TO_RO_REG_ERROR, 0);
    DIAG_ERROR(reg_illegal_rw,      DIAG_MID_AXDMA, DIAG_EID_AXDMA_REG_ILLEGAL_RW_ERROR, 0);
    DIAG_ERROR(lockstep,            DIAG_MID_AXDMA, DIAG_EID_AXDMA_LOCKSTEP_ERROR, 0);
    DIAG_ERROR(ecc,                 DIAG_MID_AXDMA, DIAG_EID_AXDMA_CORRECTABLE_ECC_ERROR, 0);
    DIAG_ERROR(unecc,                 DIAG_MID_AXDMA, DIAG_EID_AXDMA_UNCORRECTABLE_ECC_ERROR, 0);
    DIAG_ERROR(startup_check,       DIAG_MID_AXDMA, DIAG_EID_AXDMA_STARTUP_CHECK_ERROR, 0);

    for (i = 0; i < ARRAY_SIZE(axdma_check_regs); i++) {
        readback_val = REG_READ32(axdma_check_regs[i].addr) & axdma_check_regs[i].mask;
        if ((axdma_check_regs[i].val & axdma_check_regs[i].mask) != readback_val) {
            axdma_error("reg 0x%x, val 0x%x, rb_val 0x%x\n",
                    axdma_check_regs[i].addr, axdma_check_regs[i].val, readback_val);
            dma_per_regs_err++;
            axdma_check_regs[i].val = readback_val;
        }
    }
    ret = Diag_ShouldInjection(&dma_rback_cycle_err);
    if (dma_per_regs_err > 0U || ret != 0U) {
        ret = Diag_SendError(&dma_rback_cycle_err);
        if (ret != 0U)
            axdma_error("Diag_SendError error: rback_cycle_err!\n");
    }

    ret = Diag_ShouldInjection(&lli_illegal);
    if (ret != 0U) {
        ret = Diag_SendError(&lli_illegal);
        if (ret != 0U)
            axdma_error("Diag_SendError error: lli_illegal!\n");
    }

    ret = Diag_ShouldInjection(&wr_to_ro);
    if (ret != 0U) {
        REG_WRITE32(AXDMA_REG_STA, ret);
    }

    ret = Diag_ShouldInjection(&reg_illegal_rw);
    if (ret != 0U) {
        REG_WRITE32((AXERA_DMA_1_BASEADDR + 0x400U), ret);
    }

    ret = Diag_ShouldInjection(&lockstep);
    if (ret != 0U) {
        REG_WRITE32(AXDMA_REG_LOCKSTEP, AXDMA_LOCKSTEP_OPEN | AXDMA_LOCKSTEP_INJ);
    }

    ret = Diag_ShouldInjection(&ecc);
    if (ret != 0U) {
        Axdma_Stl_Wrback_Check(AXDMA_REG_ECC_ERR_INJECT, 1);
    }

    ret = Diag_ShouldInjection(&unecc);
    if (ret != 0U) {
        ret = Diag_SendError(&unecc);
        if (ret != 0U)
            axdma_error("Diag_SendError error: uncorrectable ecc!\n");
    }

    ret = Diag_ShouldInjection(&startup_check);
    if (ret != 0U) {
        ret = Diag_SendError(&startup_check);
        if (ret != 0U)
            axdma_error("Diag_SendError error: startup_check!\n");
    }

    return (sint32)E_OK;
}

/**
 * @brief AXDMA FCU Interrupt Service Routine.
 *
 * fcu 93
 * fcu 94
 * fcu 95
 *
 * @return NA
 */
static sint32 Axdma_Stl_Fcu_Isr(uint32 hw_code, void *pdata)
{
    uint32 u32_val;
    uint8 ret = 0;
    DIAG_ERROR(lli_illegal,     DIAG_MID_AXDMA, DIAG_EID_AXDMA_LLI_ILLEGAL_CHANGE_ERROR, 0);
    DIAG_ERROR(wr_to_ro,        DIAG_MID_AXDMA, DIAG_EID_AXDMA_WR_TO_RO_REG_ERROR, 0);
    DIAG_ERROR(reg_illegal_rw,  DIAG_MID_AXDMA, DIAG_EID_AXDMA_REG_ILLEGAL_RW_ERROR, 0);
    DIAG_ERROR(lockstep,        DIAG_MID_AXDMA, DIAG_EID_AXDMA_LOCKSTEP_ERROR, 0);

    axdma_debug("Axdma fcu irq\n");

    u32_val = REG_READ32(AXDMA_REG_FAULT_STA);  //  read fault sta
    if (u32_val != 0U) {
        Axdma_Stl_Wrback_Check(AXDMA_REG_FAULT_CLEAR, u32_val);   //  clear fault sta

        if ((u32_val & (uint32)AXDMA_FAULT_REG_ILLEGAL_RW)  != 0U) {
            ret = Diag_SendError(&reg_illegal_rw);
            if (ret != 0U)
                axdma_error("Diag_SendError error: reg_illegal_rw!\n");
        }

        if ((u32_val & (uint32)AXDMA_FAULT_WR_TO_RO_REG)  != 0U) {
            ret = Diag_SendError(&wr_to_ro);
            if (ret != 0U)
                axdma_error("Diag_SendError error: wr_to_ro!\n");
        }

        if ((u32_val & (uint32)AXDMA_FAULT_LLI_ILLEGAL_CHANGE)  != 0U) {
            ret = Diag_SendError(&lli_illegal);
            if (ret != 0U)
                axdma_error("Diag_SendError error: lli_illegal!\n");
        }
    }

    u32_val = REG_READ32(AXDMA_REG_LOCKSTEP);
    if ((u32_val & (uint32)AXDMA_LOCKSTEP_INFO) != 0U) {
        REG_WRITE32(AXDMA_REG_LOCKSTEP, AXDMA_LOCKSTEP_OPEN | AXDMA_LOCKSTEP_CLEAR);
        REG_WRITE32(AXDMA_REG_LOCKSTEP, AXDMA_LOCKSTEP_OPEN);

        ret = Diag_SendError(&lockstep);
        if (ret != 0U)
            axdma_error("Diag_SendError error: lockstep!\n");
    }

    return (sint32)ret;
}

/**
 * @brief AXDMA ECM Interrupt Service Routine.
 *
 * ecm_safety 4 0 0
 * ecm_safety 4 1 0
 *
 * @return NA
 */
static sint32 Axdma_Stl_Correctable_Ecm_Isr(uint32 hw_code, void *pdata)
{
    uint8 ret = 0;
    DIAG_ERROR(ecc, DIAG_MID_AXDMA, DIAG_EID_AXDMA_CORRECTABLE_ECC_ERROR, 0);

    axdma_debug("Axdma ecm irq\n");

    Axdma_Stl_Wrback_Check(AXDMA_REG_ECC_ERR_INJECT, 0);
    ret = Diag_SendError(&ecc);
    if (ret != 0U)
        axdma_error("Diag_SendError error: uncorrectable ecc!\n");

    return (sint32)ret;
}

/**
 * @brief AXDMA ECM Interrupt Service Routine.
 *
 * ecm_safety 4 0 0
 * ecm_safety 4 1 0
 *
 * @return NA
 */
static sint32 Axdma_Stl_Uncorrectable_Ecm_Isr(uint32 hw_code, void *pdata)
{
    uint8 ret = 0;
    DIAG_ERROR(ecc, DIAG_MID_AXDMA, DIAG_EID_AXDMA_UNCORRECTABLE_ECC_ERROR, 0);

    axdma_debug("Axdma ecm irq\n");

    ret = Diag_SendError(&ecc);
    if (ret != 0U)
        axdma_error("Diag_SendError error: uncorrectable ecc!\n");

    return (sint32)ret;
}

static void Axdma_Stl_Startup_Error(void)
{
    uint8 ret = 0;
    DIAG_ERROR(startup_check, DIAG_MID_AXDMA, DIAG_EID_AXDMA_STARTUP_CHECK_ERROR, 0);

    ret = Diag_SendError(&startup_check);
    if (ret != 0U)
        axdma_error("Diag_SendError error: startup_check!\n");
}

/**
 * @brief Initializes the AXDMA self-test library (STL).
 *
 * This function registers the periodic readback functions with the diagnostic module.
 * It also enables and registers the lockstep and fault irq of AXDMA.
 *
 * @return Std_ReturnType
 *         - E_OK: Initialization successful.
 *         - E_NOT_OK: Initialization failed.
 */
Std_ReturnType Axdma_Stl_Init(void)
{
    Std_ReturnType ret;
    uint32 i = 0;

    /* Read and init the value of register thad need periodic readback check*/
    for (i = 0; i < ARRAY_SIZE(axdma_check_regs); i++) {
        axdma_check_regs[i].val = REG_READ32(axdma_check_regs[i].addr) & axdma_check_regs[i].mask;
    }

    Fcu_RequestChannel(FCU_SAFETY_AXDMA_LOCKSTEP, Axdma_Stl_Fcu_Isr, NULL_PTR);
    Fcu_RequestChannel(FCU_SAFETY_AXDMA_RCCU, Axdma_Stl_Fcu_Isr, NULL_PTR);
    Fcu_RequestChannel(FCU_SAFETY_AXDMA_CHECK, Axdma_Stl_Fcu_Isr, NULL_PTR);
    Ecm_RequestChannel(ECM_SAFETY_AXDMA, 0, Axdma_Stl_Correctable_Ecm_Isr, NULL_PTR);
    Ecm_RequestChannel(ECM_SAFETY_AXDMA, 1, Axdma_Stl_Uncorrectable_Ecm_Isr, NULL_PTR);

    REG_WRITE32(AXDMA_REG_LOCKSTEP, AXDMA_LOCKSTEP_OPEN);           //  enable lockstep check
    Axdma_Stl_Wrback_Check(AXDMA_REG_FAULT_MASK, AXDMA_FAULT_ALL);  //  enable fault

    /* Register the periodic readback STL cycle callback function */
    ret = Diag_AddModuleCycleCallback(DIAG_MID_AXDMA, Axdma_Stl_CycleRbackCallback, NULL_PTR);
    if (E_OK != ret) {
        axdma_error("Failed to register cycle readback callback, ret %d\n", ret);
        Axdma_Stl_Startup_Error();
        return E_NOT_OK;
    }

    return E_OK;
}

/**
 * @brief Deinitializes the AXDMA self-test library (STL).
 *
 * This function disable lockstep and fault irq of AXDMA.
 *
 * @return none
 */
void Axdma_Stl_DeInit(void)
{
    REG_WRITE32(AXDMA_REG_LOCKSTEP, 0);                 //  disable lockstep check
    Axdma_Stl_Wrback_Check(AXDMA_REG_FAULT_MASK, 0);    //  disable fault
}
