/**
*   @file    Axdma.c
*   @implements Axdma.c_Artifact
*   @version 1.0.0
*   @file    Axdma.c
*
*
*   @brief   AUTOSAR AXDMA - module interface
*   @details API implementation for AXDMA driver.
*
*   @addtogroup AXAXDMA_DRIVER
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/
// PRQA MS "axdma_debug" ALL EOF
// PRQA MS "axdma_error" ALL EOF

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters. The used compilers use more than 31 chars for
* identifiers.
*
* @section [global]
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
* signifiance and case sensitivity are supported for external identifiers.
* The used compilers use more than 31 chars for identifiers.
*
* @section Axdma_c_REF_1
* Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* This violation is not fixed since the inclusion of MemMap.h is as per Autosar requirement MEMMAP003.
*
* @section Axdma_c_REF_2
* Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
* here are different kinds of execution code sections.
*
* @section Axdma_c_REF_4
* Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used
* This violation is due to the structure of the types used.
*
* @section Axdma_c_REF_5
* Violates MISRA 2004 Required Rule 8.10, external ... could be made static
* The respective code could not be made static because of layers architecture design of the driver.
*
* @section Axdma_c_REF_6
* Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed between a pointer type and an integral type.
*
* @section Axdma_c_REF_7
* Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer.
* This macro compute the address of any register by using the hardware ofsset of the controller. The address calculated as an unsigned int
* is passed to  a macro for initializing the pointer with that address. (ex: see REG_WRITE32 macro).
*
* @section Axdma_c_REF_8
* Violates MISRA 2004 Required Rule 8.7, Global variables containing the generated configuration
* shall be defined in a separate source file and can't be defined inside a function although it is accessed
* by a single function.
*
* @section Axdma_c_REF_9
* Violates MISRA 2004 Required Rule 10.1 , The value of an expression of integer type shall not be implicitly
* converted to a different underlying type if:
*    a) it is not aconversion to a wider integer type of the same signedness,
*    b) the expression is complex,
*    c) the expression is not constant and is a function argument,
*    d) the expression is not constant and is a return expression.
*
* @section Axdma_c_REF_10
* Violates MISRA 2004 Required Rule 12.10, The comma operator shall not be used.
* The comma is used  to abstract the trusted call function and to determine when the return into user mode is needed.
*
*/


/*
Driver Limitations:
    1. The maximum number of Axdma_DisableControllerInterrupts levels of nesting is 127. (variable "sint8" used for nesting level: -128 .. +127)
    2. This file contains 2 types of functions: first are the Autosar APIs and then are some user defined functions.
*/


/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/*
* @file           Axdma.c
*/
#include "Axdma.h"
#include "Reg_eSys_Axdma.h"
#include "StdRegMacros.h"
#include "Platform_Types.h"
#include "McalLib.h"
#include "Diag.h"
#include "Diag_Cfg.h"
#if (MCAL_AXDMA_STL == STD_ON)
#include "Axdma_stl.h"
#endif

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/*  (DMA111) Axdma.c shall check if the correct version of Axdma.h is included.
            This shall be done by a preprocessor check of the version numbers AXDMA_SW_MAJOR_VERSION, AXDMA_SW_MINOR_VERSION and AXDMA_SW_PATCH_VERSION.
*/
/**
* @file           Axdma.c
*/
#define AXDMA_VENDOR_ID_C                      212
#define AXDMA_MODULE_ID_C                      255
#define AXDMA_AR_RELEASE_MAJOR_VERSION_C       4
#define AXDMA_AR_RELEASE_MINOR_VERSION_C       4
#define AXDMA_AR_RELEASE_REVISION_VERSION_C    0
#define AXDMA_SW_MAJOR_VERSION_C               1
#define AXDMA_SW_MINOR_VERSION_C               0
#define AXDMA_SW_PATCH_VERSION_C               0


/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and DMA header file are of the same vendor */
#if (AXDMA_VENDOR_ID_C != AXDMA_VENDOR_ID)
    #error "Axdma.c and Axdma.h have different vendor ids"
#endif
/* Check if current file and DMA header file are of the same module */
#if (AXDMA_MODULE_ID_C != AXDMA_MODULE_ID)
    #error "Axdma.c and Axdma.h have different module ids"
#endif
/* Check if current file and DMA header file are of the same Autosar version */
#if ((AXDMA_AR_RELEASE_MAJOR_VERSION_C    != AXDMA_AR_RELEASE_MAJOR_VERSION) || \
     (AXDMA_AR_RELEASE_MINOR_VERSION_C    != AXDMA_AR_RELEASE_MINOR_VERSION) || \
     (AXDMA_AR_RELEASE_REVISION_VERSION_C != AXDMA_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Axdma.c and Axdma.h are different"
#endif
/* Check if current file and DMA header file are of the same Software version */
#if ((AXDMA_SW_MAJOR_VERSION_C != AXDMA_SW_MAJOR_VERSION) || \
     (AXDMA_SW_MINOR_VERSION_C != AXDMA_SW_MINOR_VERSION) || \
     (AXDMA_SW_PATCH_VERSION_C != AXDMA_SW_PATCH_VERSION))
    #error "Software Version Numbers of Axdma.c and Axdma.h are different"
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

#define MAX_NODE_SIZE               (0x800000U)
#define MIN_DATA_SIZE               (0x50U)

#define AXDMA_TR_1B2B_MAXBLOCK      (0x3FFFF8)
#define AXDMA_TR_4B_MAXBLOCK        (0x200000)
#define AXDMA_TR_8B_MAXBLOCK        (0x100000)

#define AXDMA_LLI_SIZE              (128)

// PRQA S 0635 ++
typedef struct {
    uint64 block_ts:22;
    uint64 dst_msize:10;
    uint64 src_msize:10;
    uint64 chn_en:16;
    uint64 :6;
} Axdma_LLI_Data;

typedef struct {
    uint64 dinc:1;
    uint64 sinc:1;
    uint64 dst_tr_wridth:3;
    uint64 src_tr_wridth:3;
    uint64 wosd:6;
    uint64 rosd:6;
    uint64 awcache:4;
    uint64 arcache:4;
    uint64 awport:3;
    uint64 arport:3;
    uint64 arlen:2;
    uint64 awlen:2;
    uint64 lli_per:2;
    uint64 last:1;
    uint64 wb:1;
    uint64 endian:2;
    uint64 checksum:1;
    uint64 xor_num:4;
    uint64 type:3;
    uint64 ioc:1;
    uint64 :11;
} Axdma_LLI_Ctrl;
// PRQA S 0635 --

/* LLI == Linked List Item */
typedef struct {
    uint64 sar;
    uint64 dar;
    Axdma_LLI_Data data;
    Axdma_LLI_Ctrl ctrl;
    uint64 llp;
    uint32 dst_stride1;
    uint32 src_stride1;
    uint32 dst_stride2;
    uint32 src_stride2;
    uint32 dst_stride3;
    uint32 src_stride3;
    uint16 dst_ntile2;
    uint16 src_ntile2;
    uint16 dst_ntile1;
    uint16 src_ntile1;
    uint16 dst_ntile3;
    uint16 src_ntile3;
    uint16 Reserved2;
    uint16 Reserved1;
    uint16 dst_imgw;
    uint16 src_imgw;
    uint16 Reserved4;
    uint16 Reserved3;
} Axdma_LLI;

typedef struct {
	uint32 src_stride;
	uint16 src_imgw;
	uint16 src_line;
	uint32 dst_stride;
	uint16 dst_imgw;
	uint16 dst_line;
} Axdma_Stride;

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
#if (MCAL_AXDMA_STL == STD_ON)
#define Axdma_Reg_Write(x, a)     Axdma_Stl_Wrback_Check((a), (uint32)(x))
#else
#define Axdma_Reg_Write(x, a)     REG_WRITE32((a), (uint32)(x))
#endif
#define Axdma_Reg_Read(a)         REG_READ32(a)

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/


/**
* @brief          This variable holds the state of the driver.
* @details        This variable holds the state of the driver. After reset is AXDMA_UNINITIALISED. The output of Axdma_Init() function
*                 (only to first call) should set this variable into AXDMA_INITIALISED state.
*                  AXDMA_UNINIT = The DMA controller is not initialized. All registers belonging to the DMA module are in reset state, DMA interrupts are disabled.
*                  The DMA Controller is not participating on the DMA bus.
*                  The Axdma module must only implement a variable for the module state, when the development error tracing is switched on.
*                  When the development error tracing is switched off, the Axdma module does not need to implement this 'state machine',
*                  because the state information is only needed to check if Axdma_Init was called prior to any Axdma module function.
*
*/
/* @violates @ref Axdma_c_REF_5 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
static uint8 Axdma_DriverStatus = AXDMA_UNINITIALISED;
static uint8 LLI_Data[AXDMA_LLI_SIZE * 2];
static Axdma_LLI *pLLI_Data;


/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

static void Axdma_Clk_En(int en)
{
    if (en != 0) {
        Axdma_Reg_Write(AXDMA_CLK_EB, AXDMA_CLK_EB_CLR);
        Axdma_Reg_Write(AXDMA_SW_RESET, AXDMA_SW_RESET_SET);
        Axdma_Reg_Write(AXDMA_SW_RESET, AXDMA_SW_RESET_CLR);
        Mcal_DelayUs(1);
        Axdma_Reg_Write(AXDMA_CLK_EB, AXDMA_CLK_EB_SET);
    } else {
        Axdma_Reg_Write(AXDMA_SW_RESET, AXDMA_SW_RESET_SET);
        Axdma_Reg_Write(AXDMA_CLK_EB, AXDMA_CLK_EB_CLR);
    }
}

static int Axdma_Checksum_Config(uint32 *out, uint64 sar, uint32 size)
{
    uint32 ret = 0;
    int wait_cnt = 0;
    unsigned long long *lli_buf = (unsigned long long *)pLLI_Data;
    lli_buf[0] = sar;
    lli_buf[1] = 0;
    lli_buf[2] = (uint64)size >> 3;
    lli_buf[3] = 0x101101AAA4436F;
    lli_buf[4] = 0;

    *out = 0;
    Axdma_Reg_Write(AXDMA_CH0, AXDMA_REG_CH);
    Axdma_Reg_Write(AXDMA_OFF_TYPE_64B, AXDMA_REG_CTRL);
    Axdma_Reg_Write((uint32)(((uint64)(unsigned long)lli_buf) >> 32), AXDMA_REG_LLI_BASE_H);
    Axdma_Reg_Write((uint32)(((uint64)(unsigned long)lli_buf)), AXDMA_REG_LLI_BASE_L);
    Axdma_Reg_Write(AXDMA_INT_MASK, AXDMA_REG_INT_MASK);
    Axdma_Reg_Write(AXDMA_START, AXDMA_REG_START);
    Axdma_Reg_Write(AXDMA_TRIG_CH0, AXDMA_REG_TRIG);
    while (1) {
        ret = Axdma_Reg_Read(AXDMA_REG_INT_RAW);
#if (MCAL_AXDMA_STL == STD_ON)
        Axdma_Stl_Irq_Error(ret);
#endif
        if ((ret & AXDMA_XFER_ERR) != 0U) {
            axdma_error("AXDMA_XFER_ERR\n");
            return (int)E_NOT_OK;
        } else if ((ret & AXDMA_XFER_DONE) != 0U) {
            Axdma_Reg_Write(AXDMA_INT_CLR, AXDMA_REG_INT_CLR);
            *out = Axdma_Reg_Read(AXDMA_REG_CHECKSUME);
            return (int)E_OK;
        }
        Mcal_DelayUs(1);
        if (wait_cnt++ > 10*1000) {
            axdma_error("timeout\n");
            return (int)E_NOT_OK;
        }
    }
}

/**
* @brief            Start AXDMA Checksum function.
* @details          Api to Start DMA Checksum.
*
* @param[in]        *out     checksum result out to caller.
*                   sar      data address, 64bits align.
*                   size     data size, unit bytes, 32bits align.
*
*
* @return           0       success.
*                   other   fail.
*/
int Axdma_Word_Checksum(uint32 *out, uint64 sar, uint32 size)
{
    uint32 ret;
    uint32 tmp_size;
    uint32 cur_size;
    uint64 cur_sar = sar;
    size &= ~(0x3U);
    tmp_size = size;

    Axdma_Init();

    if ((sar & 0x7ULL) != 0U || (size < MIN_DATA_SIZE)) {
        axdma_error("invaild sar 0x%llx size 0x%x\n", sar, size);
        return (int)E_NOT_OK;
    }

    *out = 0;
    while (tmp_size > 7U) {
        cur_size = tmp_size > MAX_NODE_SIZE ? MAX_NODE_SIZE : tmp_size & ~(0x7U);
        if (Axdma_Checksum_Config(&ret, cur_sar, cur_size) != 0) {
            return (int)E_NOT_OK;
        }
        (*out) += ret;
        tmp_size -= cur_size;
        cur_sar += cur_size;
    }
    if ((size & 0x7U) != 0U) {
        (*out) += (*((uint32 *)(unsigned long)(sar + (uint64)(size & ~(0x7U)))));
    }
    return (int)E_OK;
}

static void Axdma_Set_Base_LLI(Axdma_LLI * lli)
{
    Axdma_Reg_Write(2, AXDMA_REG_CTRL);
    Axdma_Reg_Write((uint32)(((uint64)(unsigned long)lli) >> 32), AXDMA_REG_LLI_BASE_H);
    Axdma_Reg_Write((uint32)(((uint64)(unsigned long)lli)), AXDMA_REG_LLI_BASE_L);
}

static void Axdma_Enable_Irq(uint8 hwch, uint8 en)
{
    uint32 tmp;
    tmp = Axdma_Reg_Read(AXDMA_REG_INT_GLB_MASK);
    if (en != 0U) {
        tmp |= BIT(hwch);
        Axdma_Reg_Write(tmp, AXDMA_REG_INT_GLB_MASK);
        Axdma_Reg_Write(AXDMA_INT_MASK, AXDMA_REG_INT_MASK_X(hwch));
    } else {
        tmp &= ~(BIT(hwch));
        Axdma_Reg_Write(tmp, AXDMA_REG_INT_GLB_MASK);
        Axdma_Reg_Write(0x0, AXDMA_REG_INT_MASK_X(hwch));
    }
}

static void Axdma_Start(uint8 hwch, uint8 en)
{
    Axdma_Enable_Irq(hwch, en);
    Axdma_Reg_Write(en, AXDMA_REG_START);
    Axdma_Reg_Write(hwch, AXDMA_REG_TRIG);
}

static void Axdma_Clear_Int_Sta(uint8 hwch)
{
    Axdma_Reg_Write(AXDMA_INT_CLR, AXDMA_REG_INT_CLR_X(hwch));
}

static uint32 Axdma_Read_Int_Sta(uint8 hwch)
{
    return Axdma_Reg_Read(AXDMA_REG_INT_RAW_X(hwch));
}

static void Axdma_Config_LLI(Axdma_LLI * lli, Axdma_LLI * next_lli, uint64 sar,
              uint64 dar, uint64 block_ts, uint64 tr_width, uint64 wb, uint64 chksum, uint64 type,
              Axdma_Stride * dim_buf, uint64 endian, uint64 ioc)
{
    if (lli == NULL_PTR) {
        return;
    }

    lli->data.block_ts = block_ts;
    lli->data.dst_msize = 0;
    lli->data.src_msize = 0;
    lli->data.chn_en = 0;

    lli->ctrl.sinc = 1;
    lli->ctrl.dinc = 1;
    lli->ctrl.src_tr_wridth = tr_width;
    lli->ctrl.dst_tr_wridth = tr_width;
    lli->ctrl.arlen = 2;
    lli->ctrl.awlen = 2;
    lli->ctrl.wb = wb;
    lli->ctrl.checksum = chksum;
    lli->ctrl.type = type;
    lli->ctrl.ioc = ioc;
    lli->ctrl.endian = endian;
    lli->ctrl.wosd = 0x3f;
    lli->ctrl.rosd = 0x3f;
    lli->ctrl.awcache = 0;
    lli->ctrl.arcache = 0;
    lli->ctrl.awport = 0;
    lli->ctrl.arport = 0;
    lli->ctrl.lli_per = 0;
    lli->ctrl.xor_num = 0;

    lli->sar = sar;
    lli->dar = dar;
    if (next_lli == NULL_PTR) {
        lli->llp = 0;
        lli->ctrl.last = 1;
    } else {
        lli->llp = (uint64)(long)next_lli;
        lli->ctrl.last = 0;
    }
    if (dim_buf != 0) {
        lli->dst_stride1 = dim_buf[0].dst_stride;
        lli->src_stride1 = dim_buf[0].src_stride;
        lli->dst_stride2 = dim_buf[1].dst_stride;
        lli->src_stride2 = dim_buf[1].src_stride;
        lli->dst_stride3 = dim_buf[2].dst_stride;
        lli->src_stride3 = dim_buf[2].dst_stride;
        lli->dst_ntile2 = dim_buf[1].dst_line;
        lli->src_ntile2 = dim_buf[1].src_line;
        lli->dst_ntile1 = dim_buf[0].dst_line;
        lli->src_ntile1 = dim_buf[0].src_line;
        lli->dst_ntile3 = dim_buf[2].dst_line;
        lli->src_ntile3 = dim_buf[2].src_line;
        lli->dst_imgw = dim_buf[0].dst_imgw;
        lli->src_imgw = dim_buf[0].src_imgw;
    } else {
        lli->dst_stride1 = 0;
        lli->src_stride1 = 0;
        lli->dst_stride2 = 0;
        lli->src_stride2 = 0;
        lli->dst_stride3 = 0;
        lli->src_stride3 = 0;
        lli->dst_ntile2 = 0;
        lli->src_ntile2 = 0;
        lli->dst_ntile1 = 0;
        lli->src_ntile1 = 0;
        lli->dst_ntile3 = 0;
        lli->src_ntile3 = 0;
        lli->dst_imgw = 0;
        lli->src_imgw = 0;
    }
}

static inline uint32 ffs(uint32 x)
{
    uint32 r = 1;

    if (0U == x)
        return 0;
    if (0U == (x & 0xffffU)) {
        x >>= 16;
        r += 16U;
    }
    if (0U == (x & 0xffU)) {
        x >>= 8;
        r += 8U;
    }
    if (0U == (x & 0xfU)) {
        x >>= 4;
        r += 4U;
    }
    if (0U == (x & 3U)) {
        x >>= 2;
        r += 2U;
    }
    if (0U == (x & 1U)) {
        r += 1U;
    }
    return r;
}

static int Axdma_Xfer(uint64 dst, uint64 src, uint32 size, Axdma_mode type)
{
    uint8 hwch = 0;
    uint32 tr_width = 0;
    uint32 block_ts = 0;
    uint32 block_ts_max = 0;
    uint32 block_ts_tmp = 0;
    Axdma_LLI *lli;
    uint32 wait_cnt = 0;
    uint32 irq_sta = 0;

    Axdma_Init();

    lli = pLLI_Data;

    if (size < 1U) {
        axdma_error("invaild size %d\n", size);
        return (int)E_NOT_OK;
    }

    Axdma_Enable_Irq(hwch, 1);
    tr_width = (ffs(size | 0x8U) != 0U) ? ffs(size | 0x8U) - 1U : 0U;
    block_ts = size >> tr_width;
    //lli max size 8M
    if (tr_width > 2U) {
        block_ts_max = AXDMA_TR_8B_MAXBLOCK;
    } else if (tr_width > 1U) {
        block_ts_max = AXDMA_TR_4B_MAXBLOCK;
    } else {
        block_ts_max = AXDMA_TR_1B2B_MAXBLOCK;
    }

    do {
        if (block_ts > block_ts_max)
            block_ts_tmp = block_ts_max;
        else
            block_ts_tmp = block_ts;
        Axdma_Set_Base_LLI(lli);
        if (type == AXDMA_MODE_1D) {
            Axdma_Config_LLI(lli, 0, src, dst, (uint64)block_ts_tmp, (uint64)tr_width, 1, 0, (uint64)AXDMA_MODE_1D, NULL_PTR, 0, 0);
        } else if (type == AXDMA_MODE_MEMORY_INIT) {
            if ((size & 0x7U) != 0U) {
                axdma_error("invaild size %d\n", size);
                Axdma_Enable_Irq(hwch, 0);
                return (int)E_NOT_OK;
            }
            Axdma_Config_LLI(lli, 0, src, dst, (uint64)block_ts_tmp, (uint64)tr_width, 1, 0, (uint64)AXDMA_MODE_MEMORY_INIT, NULL_PTR, 0, 0);
        } else {
            axdma_error("invaild type %d\n", type);
            Axdma_Clear_Int_Sta(hwch);
            Axdma_Enable_Irq(hwch, 0);
            return (int)E_NOT_OK;
        }
        Axdma_Start(hwch, 1);
        while (1){
            irq_sta = Axdma_Read_Int_Sta(hwch);
#if (MCAL_AXDMA_STL == STD_ON)
            Axdma_Stl_Irq_Error(irq_sta);
#endif
            if ((irq_sta & AXDMA_XFER_DONE) != 0U) {
                break;
            } else if ((irq_sta & AXDMA_XFER_ERR) != 0U) {
                axdma_error("AXDMA_XFER_ERR irq_sta 0x%x\n", irq_sta);
                Axdma_Clear_Int_Sta(hwch);
                Axdma_Enable_Irq(hwch, 0);
                return (int)E_NOT_OK;
            }
            Mcal_DelayUs(1);
            if (wait_cnt++ > 10000U) {
                axdma_error("timeout\n");
                Axdma_Enable_Irq(hwch, 0);
                return (int)E_NOT_OK;
            }
        }
        Axdma_Clear_Int_Sta(hwch);
        block_ts -= block_ts_tmp;
    } while (block_ts != 0U);

    Axdma_Enable_Irq(hwch, 0);
    return (int)E_OK;
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

/**
* @brief          Returns the version information of this module.
*
* @param[in]      VersionInfo A pointer to location to store version info
*                             Must be omitted if the function does not have parameters.
*
* @return         void
*
*
* @pre            The AXDMA_VERSION_INFO_API define must be configured on.
* @post           The version information is return if the parameter versionInfo is not a null pointer.
*
* @implements     Axdma_GetVersionInfo_Activity
* @api
*
*/
/* @violates @ref Axdma_c_REF_5 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
void Axdma_GetVersionInfo(Std_VersionInfoType * VersionInfo)
{
    /*
    (DMA105) The function Axdma_GetVersionInfo shall return the version information of this module. The version information
                 includes: Module Id, Vendor Id, Vendor specific version numbers.
    */
    VersionInfo->vendorID         = (uint16)AXDMA_VENDOR_ID;
    VersionInfo->moduleID         = (uint16)AXDMA_MODULE_ID;
    VersionInfo->sw_major_version = (uint8)AXDMA_SW_MAJOR_VERSION;
    VersionInfo->sw_minor_version = (uint8)AXDMA_SW_MINOR_VERSION;
    VersionInfo->sw_patch_version = (uint8)AXDMA_SW_PATCH_VERSION;
}

/**
* @brief          Initialize the AXDMA driver.
* @details        Initialize all the controllers.
*                 The AXDMA module shall be initialized by Axdma_Init(<&Axdma_Configuration>)
*                 service call during the start-up.
*
* @return         void
*
*
* @pre            Axdma_Init shall be called at most once during runtime.
* @post           Axdma_Init shall initialize all the controllers and set the driver in AXDMA_INITIALISED state.
*
* @implements     Axdma_Init_Activity
* @violates @ref Axdma_c_REF_5 Violates MISRA 2004 Required Rule 8.10, external ... could be made static
* @api
*/
void Axdma_Init(void)
{
    if(Axdma_DriverStatus != AXDMA_INITIALISED){
        Axdma_DriverStatus = AXDMA_INITIALISED;
        Axdma_Clk_En(1);
#if (MCAL_AXDMA_STL == STD_ON)
        if (Axdma_Stl_Init() != E_OK) {
            /* Report error */
            axdma_error("Axdma_Stl_Init Failed\n");
        }
#endif
        pLLI_Data = (Axdma_LLI *)(((uint32)LLI_Data + 0x3FUL) & (~(0x3FUL)));
    }
}

/**
* @brief          Deinitialize the AXDMA driver.
* @details        Deinitialize all the controllers.
*                 The AXDMA module shall be deinitialized by Axdma_DeInit(<&Axdma_Configuration>)
*                 service call during the shut-down.
*
* @return         void
*
*
* @post           Axdma_DeInit shall reset all the controllers and set the driver in AXDMA_UNINITIALISED state.
*
* @implements     Axdma_DeInit_Activity
* @violates @ref Axdma_c_REF_5 Violates MISRA 2004 Required Rule 8.10, external ... could be made static
* @api
*/
void Axdma_DeInit(void)
{
    if(Axdma_DriverStatus != AXDMA_UNINITIALISED){
        Axdma_DriverStatus = AXDMA_UNINITIALISED;
#if (MCAL_AXDMA_STL == STD_ON)
        Axdma_Stl_DeInit();
#endif
        Axdma_Clk_En(0);
    }
}

/**
* @brief            Start AXDMA 1D memory copy function.
* @details          Api to Start DMA 1D memory copy.
*
* @param[in]        dst     dst address.
*                   src     src address.
*                   size    data size.
*
*
* @return           0       success.
*                   other   fail.
*/
int Axdma_Memcpy(uint64 dst, uint64 src, uint32 size)
{
    return Axdma_Xfer(dst, src, size, AXDMA_MODE_1D);
}


/**
* @brief            Start AXDMA memory set function.
* @details          Api to Start DMA memory set.
*
* @param[in]        dst     dst address.
*                   value   set value.
*                   size    memory size.
*
*
* @return           0       success.
*                   other   fail.
*/
int Axdma_Memset(uint64 dst, uint64 value, uint32 size)
{
    return Axdma_Xfer(dst, value, size, AXDMA_MODE_MEMORY_INIT);
}

#ifdef __cplusplus
}
#endif


/** @} */
