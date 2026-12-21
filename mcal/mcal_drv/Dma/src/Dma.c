/**
*   @file    Dma.c
*   @implements Dma.c_Artifact
*   @version 1.0.0
*   @file    Dma.c
*
*
*   @brief   AUTOSAR DMA - module interface
*   @details API implementation for DMA PER driver.
*
*   @addtogroup DMA_DRIVER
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
// PRQA MS "dma_error" ALL EOF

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
* @section Dma_c_REF_1
* Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* This violation is not fixed since the inclusion of MemMap.h is as per Autosar requirement MEMMAP003.
*
* @section Dma_c_REF_2
* Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
* here are different kinds of execution code sections.
*
* @section Dma_c_REF_4
* Violates MISRA 2004 Required Rule 17.4, pointer arithmetic other than array indexing used
* This violation is due to the structure of the types used.
*
* @section Dma_c_REF_5
* Violates MISRA 2004 Required Rule 8.10, external ... could be made static
* The respective code could not be made static because of layers architecture design of the driver.
*
* @section Dma_c_REF_6
* Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed between a pointer type and an integral type.
*
* @section Dma_c_REF_7
* Violates MISRA 2004 Required Rule 11.1, cast from unsigned long to pointer.
* This macro compute the address of any register by using the hardware ofsset of the controller. The address calculated as an unsigned int
* is passed to  a macro for initializing the pointer with that address. (ex: see REG_WRITE32 macro).
*
* @section Dma_c_REF_8
* Violates MISRA 2004 Required Rule 8.7, Global variables containing the generated configuration
* shall be defined in a separate source file and can't be defined inside a function although it is accessed
* by a single function.
*
* @section Dma_c_REF_9
* Violates MISRA 2004 Required Rule 10.1 , The value of an expression of integer type shall not be implicitly
* converted to a different underlying type if:
*    a) it is not aconversion to a wider integer type of the same signedness,
*    b) the expression is complex,
*    c) the expression is not constant and is a function argument,
*    d) the expression is not constant and is a return expression.
*
* @section Dma_c_REF_10
* Violates MISRA 2004 Required Rule 12.10, The comma operator shall not be used.
* The comma is used  to abstract the trusted call function and to determine when the return into user mode is needed.
*
*/


/*
Driver Limitations:
    1. The maximum number of Dma_DisableControllerInterrupts levels of nesting is 127. (variable "sint8" used for nesting level: -128 .. +127)
    2. This file contains 2 types of functions: first are the Autosar APIs and then are some user defined functions.
*/


/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/*
* @file           Dma.c
*/
#include "Dma.h"
#include "Reg_eSys_Dma.h"
#include "StdRegMacros.h"
#include "Platform_Types.h"
#ifdef DMA_IRQ_DEBUG
#include "Irq.h"
#endif
#include "McalLib.h"
#include "Diag.h"
#include "Diag_Cfg.h"
#if (MCAL_DMA_PER_STL == STD_ON)
#include "Dma_stl.h"
#endif

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/*  (DMA111) Dma.c shall check if the correct version of Dma.h is included.
            This shall be done by a preprocessor check of the version numbers DMA_SW_MAJOR_VERSION, DMA_SW_MINOR_VERSION and DMA_SW_PATCH_VERSION.
*/
/**
* @file           Dma.c
*/
#define DMA_VENDOR_ID_C                      212
#define DMA_MODULE_ID_C                      255
#define DMA_AR_RELEASE_MAJOR_VERSION_C       4
#define DMA_AR_RELEASE_MINOR_VERSION_C       4
#define DMA_AR_RELEASE_REVISION_VERSION_C    0
#define DMA_SW_MAJOR_VERSION_C               1
#define DMA_SW_MINOR_VERSION_C               0
#define DMA_SW_PATCH_VERSION_C               0


/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and DMA header file are of the same vendor */
#if (DMA_VENDOR_ID_C != DMA_VENDOR_ID)
    #error "Dma.c and Dma.h have different vendor ids"
#endif
/* Check if current file and DMA header file are of the same module */
#if (DMA_MODULE_ID_C != DMA_MODULE_ID)
    #error "Dma.c and Dma.h have different module ids"
#endif
/* Check if current file and DMA header file are of the same Autosar version */
#if ((DMA_AR_RELEASE_MAJOR_VERSION_C    != DMA_AR_RELEASE_MAJOR_VERSION) || \
     (DMA_AR_RELEASE_MINOR_VERSION_C    != DMA_AR_RELEASE_MINOR_VERSION) || \
     (DMA_AR_RELEASE_REVISION_VERSION_C != DMA_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Dma.c and Dma.h are different"
#endif
/* Check if current file and DMA header file are of the same Software version */
#if ((DMA_SW_MAJOR_VERSION_C != DMA_SW_MAJOR_VERSION) || \
     (DMA_SW_MINOR_VERSION_C != DMA_SW_MINOR_VERSION) || \
     (DMA_SW_PATCH_VERSION_C != DMA_SW_PATCH_VERSION))
    #error "Software Version Numbers of Dma.c and Dma.h are different"
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
// PRQA S 0635, 0644 ++
typedef struct {
    uint64 vld:1;
    uint64 last:1;
    uint64 ioc:1;
    uint64 endian:2;
    uint64 src_per:1;
    uint64 awlen:2;
    uint64 arlen:2;
    uint64 awport:3;
    uint64 arport:3;
    uint64 awcache:4;
    uint64 arcache:4;
    uint64 dst_tr_wridth:3;
    uint64 src_tr_wridth:3;
    uint64 dinc:1;
    uint64 sinc:1;
    uint64 dst_osd:4;
    uint64 src_osd:4;
    uint64 hs_sel_dst:1;
    uint64 hs_sel_src:1;
    uint64 dst_msize:10;
    uint64 src_msize:10;
    uint64 per_is_can:1;
    uint64 :1;
} Dma_LLI_Ctrl;

typedef struct {
    uint64 llp:37;
    uint64 block_ts:22;
    uint64 :5;
} Dma_LLI_Data;
// PRQA S 0635, 0644 --

typedef struct {
    uint64 sar;
    uint64 dar;
    Dma_LLI_Ctrl ctrl;
    Dma_LLI_Data data;
} Dma_LLI;

typedef struct {
    int  chan_id;
    uint32 req_id;
    Dma_LLI lli_base[MAX_LLI_NUM];
} Dma_Chan_Info;

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

//#define AX_DMA_TIMEOUT_MONITOR
#ifdef AX_DMA_TIMEOUT_MONITOR
// peripheral handshake request timeout monitor channel id
#define AX_DMA_REQ_TO_MNR_CHAN  3U

/* peripheral handshake request timeout level
 * range 0/1/2/3/4/5/6/...15: 256/512/1024/2048/4096/8192/.../8388608 clk
 * flash_sys & periph_sys clk is 400MHz, 8388608*1000/400ns = 20.97ms
 * safety_sys dma clk is 498MHz, 8388608*1000/498ns = 16.84ms */
#define AX_DMA_REQ_TO_MNR_LVL   15

/* read data timeout level
 * range 0/1/2/3/4/5/6/...9: 256/512/1024/2048/4096/8192/.../131072 clk
 * flash_sys & periph_sys dma clk is 400MHz, 131072*1000/400ns = 327us
 * safety_sys dma clk is 498MHz, 131072*1000/498ns = 263us */
#define AX_DMA_RD_TO_MNR_LVL    9
#endif


#if (MCAL_DMA_PER_STL == STD_ON)
#define Dma_Reg_Write(x, a)     Dma_Stl_Wrback_Check((a), (uint32)(x))
#else
#define Dma_Reg_Write(x, a)     REG_WRITE32((a), (uint32)(x))
#endif
#define Dma_Reg_Read(a)         REG_READ32(a)

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
static Dma_Chan_Info Dma_Chan_Info_Tab[MAX_DMAPER_CHN];
static Dma_EventsType Dma_Events_Tab[MAX_DMAPER_CHN];

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/


/**
* @brief          This variable holds the state of the driver.
* @details        This variable holds the state of the driver. After reset is DMA_UNINITIALISED. The output of Dma_Init() function
*                 (only to first call) should set this variable into DMA_INITIALISED state.
*                  DMA_UNINIT = The DMA controller is not initialized. All registers belonging to the DMA module are in reset state, DMA interrupts are disabled.
*                  The DMA Controller is not participating on the DMA bus.
*                  The Dma module must only implement a variable for the module state, when the development error tracing is switched on.
*                  When the development error tracing is switched off, the Dma module does not need to implement this 'state machine',
*                  because the state information is only needed to check if Dma_Init was called prior to any Dma module function.
*
*/
/* @violates @ref Dma_c_REF_5 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
static uint8 Dma_Status = DMA_UNINITIALISED;

/* Pointer to the current Driver Configuration (passed to the driver during initialization). Initialized by Dma_Init(). */
const Dma_ConfigType* Dma_pCurrentConfig = NULL_PTR;


/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

static int Dma_Get_Chan(uint32 req_id)
{
    uint32 i;

    for(i = 0U; i < MAX_DMAPER_CHN; i++) {
        if (Dma_Chan_Info_Tab[i].req_id == MAX_DMAPER_REQ) {
            Dma_Chan_Info_Tab[i].req_id = req_id;
            return (int)i;
        }
    }
    dma_error("no free channel left!\n");
    return -1;
}

static void Dma_Free_Chan(int chan_id)
{
    if ((uint32)chan_id >= MAX_DMAPER_CHN) {
        dma_error("Invaild channel %d!\n", chan_id);
        return;
    }

    if (Dma_Chan_Info_Tab[chan_id].req_id == MAX_DMAPER_REQ)
        dma_error("channel %d double free!\n", chan_id);
    else
        Dma_Chan_Info_Tab[chan_id].req_id = MAX_DMAPER_REQ;
}

static int Dma_Find_Chan(uint32 req_id)
{
    uint32 i;

    for(i = 0U; i < MAX_DMAPER_CHN; i++) {
        if (Dma_Chan_Info_Tab[i].req_id == req_id)
            return (int)i;
    }

    return -1;
}

static void Dma_Reg_Set_Mask(uint32 addr, uint32 val, uint32 shift, uint32 mask)
{
    uint32 tmp;
    tmp = ~(mask << shift) & Dma_Reg_Read(addr);
    Dma_Reg_Write((val << shift) | tmp, addr);
}

static void Dma_Boot_Mode_En(uint32 en)
{
    if (en != 0U) {
        Dma_Reg_Write(BIT(AX_DMAPER_SAFETY_BOOT_SHIFT), AX_DMAPER_SAFETY_BOOT_SET);
    } else {
        Dma_Reg_Write(BIT(AX_DMAPER_SAFETY_BOOT_SHIFT), AX_DMAPER_SAFETY_BOOT_CLR);
    }
}

static void Dma_Reset(void)
{
    Dma_Reg_Write(BIT(AX_DMAPER_SAFETY_PRST_SHIFT) | BIT(AX_DMAPER_SAFETY_ARST_SHIFT), AX_DMAPER_SAFETY_RST_SET);
    Dma_Reg_Write(BIT(AX_DMAPER_SAFETY_PRST_SHIFT) | BIT(AX_DMAPER_SAFETY_ARST_SHIFT), AX_DMAPER_SAFETY_RST_CLR);
}

static void Dma_Clk_En(uint32 en)
{
    if (en != 0U) {
        Dma_Reg_Write(BIT(AX_DMAPER_SAFETY_PCLK_SHIFT) | BIT(AX_DMAPER_SAFETY_ACLK_SHIFT), AX_DMAPER_SAFETY_CLK_EB_SET);
    } else {
        Dma_Reg_Write(BIT(AX_DMAPER_SAFETY_PCLK_SHIFT) | BIT(AX_DMAPER_SAFETY_ACLK_SHIFT), AX_DMAPER_SAFETY_CLK_EB_CLR);
    }
}

static void Dma_Chn_En(uint32 ch, uint32 en)
{
    uint32 val;

    if (en != 0U) {
        val = Dma_Reg_Read(AX_DMAPER_CHN_EN);
        Dma_Reg_Write(BIT(ch) | val, AX_DMAPER_CHN_EN);
    } else {
        val = Dma_Reg_Read(AX_DMAPER_CHN_EN);
        Dma_Reg_Write(~(BIT(ch)) & val, AX_DMAPER_CHN_EN);
    }
}

static void Dma_Glb_Irq_Mask_Set(uint32 irq_mask)
{
    Dma_Reg_Write(irq_mask, AX_DMAPER_INT_GLB_MASK);
}

static uint32 Dma_Glb_Irq_Read(void)
{
    return Dma_Reg_Read(AX_DMAPER_INT_GLB_STA);
}

static void Dma_Chan_Irq_Enable(uint32 ch)
{
    Dma_Reg_Set_Mask(AX_DMAPER_INT_GLB_MASK, 1, ch, 1);
}

#if 0
static void Dma_Chan_Irq_Disable(uint32 ch)
{
    Dma_Reg_Set_Mask(AX_DMAPER_INT_GLB_MASK, 0, ch, 1);
}
#endif

static void Dma_Chan_Irq_Mask_Set(uint32 ch, uint32 irq_mask)
{
     Dma_Reg_Write(irq_mask, AX_DMAPER_INT_MASK(ch));
}

static void Dma_Chan_Irq_Clear(uint32 ch, uint32 irq_mask)
{
    Dma_Reg_Write(irq_mask, AX_DMAPER_INT_CLR(ch));
}

static uint32 Dma_Chan_Irq_Read(uint32 ch)
{
    return Dma_Reg_Read(AX_DMAPER_INT_STA(ch));
}

static void Dma_Resp_Err_Irq_Mask_Set(uint32 irq_mask)
{
    Dma_Reg_Write(irq_mask, AX_DMAPER_INT_RESP_ERR_MASK);
}

static uint32 Dma_Resp_Err_Irq_Read(void)
{
    return Dma_Reg_Read(AX_DMAPER_INT_RESP_ERR_STA);
}

static void Dma_Resp_Err_Irq_Clear(uint32 irq_mask)
{
    Dma_Reg_Write(irq_mask, AX_DMAPER_INT_RESP_ERR_CLR);
}

static void Dma_Chn_High_Perf_En(uint32 ch, uint32 en)
{
    Dma_Reg_Set_Mask(AX_DMAPER_HIGH_PERF, (en != 0U) ? 1U : 0U, ch, 1);
}

static void Dma_LLI_Prefetch_En(uint32 en)
{
    Dma_Reg_Set_Mask(AX_DMAPER_CTRL, (en != 0U) ? 1U : 0U, LLI_RD_PREFETCH_SHIFT, LLI_RD_PREFETCH_MASK);
}

#ifdef AX_DMA_TIMEOUT_MONITOR
static void Dma_Chn_Req_Timeout_Mnr_Set(int ch)
{
	Dma_Reg_Set_Mask(AX_DMAPER_TIMEOUT_REQ, 1,
		TIMEMOUT_BYPASS_SHIFT, TIMEMOUT_BYPASS_MASK);			// bypass = 1 : disable
	Dma_Reg_Set_Mask(AX_DMAPER_TIMEOUT_REQ, AX_DMA_REQ_TO_MNR_LVL,
		TIMEMOUT_LVL_SEL_SHIFT, TIMEMOUT_LVL_MASK);				// LVL = 0 : 256 aclk period
	Dma_Reg_Set_Mask(AX_DMAPER_TIMEOUT_REQ, (uint32)ch,
		REQ_TIMEMOUT_CHN_SEL_SHIFT, REQ_TIMEMOUT_CHN_SEL_MASK);	// chn_sel = chan->id
	Dma_Reg_Set_Mask(AX_DMAPER_TIMEOUT_REQ, 0,
		TIMEMOUT_BYPASS_SHIFT, TIMEMOUT_BYPASS_MASK);			// bypass = 0 : enable
}

static void Dma_Rd_Timeout_Mnr_Set(void)
{
	Dma_Reg_Set_Mask(AX_DMAPER_TIMEOUT_RD, 1,
		TIMEMOUT_BYPASS_SHIFT, TIMEMOUT_BYPASS_MASK);	// bypass = 1 : disable
	Dma_Reg_Set_Mask(AX_DMAPER_TIMEOUT_RD, AX_DMA_RD_TO_MNR_LVL,
		TIMEMOUT_LVL_SEL_SHIFT, TIMEMOUT_LVL_MASK);		// LVL = 0 : 256 aclk period
	Dma_Reg_Set_Mask(AX_DMAPER_TIMEOUT_RD, 0,
		TIMEMOUT_BYPASS_SHIFT, TIMEMOUT_BYPASS_MASK);	// bypass = 0 : enable
}
#endif

static void Dma_Set_ReqID(uint32 ch, uint32 req_id)
{
    dma_debug("channel %d, set req_id %d\n", ch, req_id);
    Dma_Reg_Write(0x7FUL << (ch % 4U) * 7U, AX_DMAPER_SAFETY_REQ_SEL_CLR(ch / 4U));
    Dma_Reg_Write(req_id << (ch % 4U) * 7U, AX_DMAPER_SAFETY_REQ_SEL_SET(ch / 4U));
}

static void Dma_Clr_ReqID(uint32 ch)
{
    dma_debug( "channel %d, clear req_id\n", ch);
    Dma_Reg_Write(0x7FUL << (ch % 4U) * 7U, AX_DMAPER_SAFETY_REQ_SEL_SET(ch / 4U));
}

static uint32 Periph_Is_Can(uint32 chan_id)
{
    uint32 can = 0U;
    if (chan_id >= MAX_DMAPER_CHN) {
        dma_error("Invaild channel %d!\n", chan_id);
        return can;
    }

    switch(Dma_Chan_Info_Tab[chan_id].req_id) {
        case AX_DMAPER_REQ_ID_FOR_CAN2:
        case AX_DMAPER_REQ_ID_FOR_CAN3:
        case AX_DMAPER_REQ_ID_FOR_CAN4:
        case AX_DMAPER_REQ_ID_FOR_CAN5:
        case AX_DMAPER_REQ_ID_FOR_CAN6:
            can = 1U;
            break;
        default:
            can = 0U;
            break;
    }

    return can;
}

static uint32 __ffs(uint32 x)
{
    uint32 r = 0;

    if (0U == x)
        return r;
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

static int Dma_Set_LLI(int ch, uint64 src_addr, uint64 dst_addr, uint32 xfer_len,
                       Dma_Tr_Width src_width, Dma_Tr_Width dst_width, uint32 burst_len,
                       Dma_Endian endian, Dma_Dir direction)
{
    uint32 burst_size_byte, tr_width, blk_ts, single_xfer_len, lli_cnt, lli_idx = 0;
    Dma_LLI *first_lli = NULL_PTR, *cur_lli = NULL_PTR, *prev_lli = NULL_PTR;
    //char *lli_base = NULL_PTR;
    uint8 high_perf = 1;

    if (direction == DMA_DEV_TO_MEM) {
        tr_width = (uint32)src_width;
        //invalidate_dcache_range(ALIGN_DOWN(dst_addr, 64), ALIGN((dst_addr + xfer_len), 64));
    } else {
        tr_width = (uint32)dst_width;
        //flush_dcache_range(ALIGN_DOWN(src_addr, 64), ALIGN(src_addr + xfer_len, 64));
    }

    lli_cnt = ((xfer_len >> tr_width) + MAX_BLK_SIZE - 1U) / MAX_BLK_SIZE;
    if(lli_cnt > MAX_LLI_NUM) {
        dma_error("xfer_len(%d) is too larger, or tr_width(%d) is too small!\n", xfer_len, tr_width);
        return (int)E_NOT_OK;
    }
    /* lli base addr must be 64 bytes aligned */
    //lli_base = (Dma_LLI *)malloc_cache_aligned(LLI_SIZE * lli_cnt); //CONFIG_SYS_CACHELINE_SIZE = 64
    //Dma_Chan_Info_Tab[ch].lli_base_ptr = lli_base;

    while(xfer_len != 0U) {
        single_xfer_len = xfer_len;
        blk_ts = single_xfer_len >> tr_width;
        if (blk_ts > MAX_BLK_SIZE) {
            blk_ts = MAX_BLK_SIZE;
            single_xfer_len = MAX_BLK_SIZE << tr_width;
        }

        //cur_lli = (Dma_LLI*)((unsigned long)lli_base + lli_idx * LLI_SIZE);
        cur_lli = &Dma_Chan_Info_Tab[ch].lli_base[lli_idx];
        cur_lli->ctrl.ioc = 0;
        cur_lli->ctrl.per_is_can = Periph_Is_Can((uint32)ch);  // mark
        cur_lli->ctrl.endian = (uint8)endian;
        cur_lli->ctrl.dst_osd = 0xf;
        cur_lli->ctrl.src_osd = 0xf;
        cur_lli->sar = src_addr;
        cur_lli->dar = dst_addr;
        cur_lli->ctrl.last = 0;
        cur_lli->ctrl.dst_tr_wridth = tr_width;
        cur_lli->ctrl.src_tr_wridth = tr_width;

        if (direction == DMA_DEV_TO_MEM) {
            dst_addr += single_xfer_len;
            cur_lli->ctrl.src_per = 1;
            cur_lli->ctrl.sinc = 0;
            cur_lli->ctrl.dinc = 1;
            cur_lli->ctrl.arlen = 1;
            cur_lli->ctrl.awlen = 2;
            burst_size_byte = burst_len << cur_lli->ctrl.src_tr_wridth;
            cur_lli->ctrl.dst_tr_wridth = __ffs(single_xfer_len | 0x8U | burst_size_byte);
            cur_lli->ctrl.src_msize = burst_len;
            cur_lli->ctrl.dst_msize = burst_size_byte >> cur_lli->ctrl.dst_tr_wridth;
            if ((dst_addr % 8U) != 0U || (src_addr % (uint32)src_width) != 0U || (burst_size_byte & 0x7U) != 0U)
                high_perf = 0;
        } else {
            src_addr += single_xfer_len;
            cur_lli->ctrl.src_per = 0;
            cur_lli->ctrl.sinc = 1;
            cur_lli->ctrl.dinc = 0;
            cur_lli->ctrl.arlen = 2;
            cur_lli->ctrl.awlen = 1;
            burst_size_byte = burst_len << cur_lli->ctrl.dst_tr_wridth;
            cur_lli->ctrl.src_tr_wridth = __ffs(single_xfer_len | 0x8U | burst_size_byte);
            cur_lli->ctrl.dst_msize = burst_len;
            cur_lli->ctrl.src_msize = burst_size_byte >> cur_lli->ctrl.src_tr_wridth;
            blk_ts = single_xfer_len >> cur_lli->ctrl.src_tr_wridth;
            if ((src_addr % 8U) != 0U || (dst_addr % (uint32)dst_width) != 0U || (burst_size_byte & 0x7U) != 0U)
                high_perf = 0;
        }
        if((blk_ts % cur_lli->ctrl.src_msize) != 0U)
            high_perf = 0;
        cur_lli->data.block_ts = blk_ts;
        if (first_lli == NULL_PTR) {
            first_lli = cur_lli;
        } else {
            prev_lli->data.llp = (uint64)(long)cur_lli;
        }
        prev_lli = cur_lli;
        lli_idx++;
        xfer_len -= single_xfer_len;
    }
    cur_lli->ctrl.last = 1;
    cur_lli->data.llp = 0;

    /* handle memory cache */
    //flush_dcache_range((uint64)(long)lli_base,  ALIGN((uint64)(long)lli_base + sizeof(Dma_LLI) * lli_cnt, 64));

    Dma_Reg_Write((uint32)(((uint64)(long)first_lli) >> 32), AX_DMAPER_CHN_LLI_H(ch));
    Dma_Reg_Write((uint32)(((uint64)(long)first_lli)), AX_DMAPER_CHN_LLI_L(ch));

    Dma_Chn_High_Perf_En((uint32)ch, high_perf);

    return (int)E_OK;
}

static void Dma_HW_Init(void)
{
    uint32 i;
#if (MCAL_DMA_PER_STL == STD_ON)
    Std_ReturnType ret = E_OK;
#endif

    Dma_Clk_En(1);
    Dma_Reset();
#if (MCAL_DMA_PER_STL == STD_ON)
    ret = Dma_Stl_Init();
    if (ret != E_OK) {
        /* Report error */
        dma_error("Dma_Stl_Init Failed\n");
    }
#endif
    //disabled lli prefetch
    Dma_LLI_Prefetch_En(0);
    for (i = 0U; i < MAX_DMAPER_CHN; i++){
        Dma_Clr_ReqID(i);
        Dma_Chan_Info_Tab[i].chan_id = (int)i;
        Dma_Chan_Info_Tab[i].req_id = MAX_DMAPER_REQ;
    }
    Dma_Reg_Set_Mask(AX_DMAPER_CTRL, 0, LLI_BLOCK_SMALLER_MSIZE_SHIFT, LLI_BLOCK_SMALLER_MSIZE_MASK);
    Dma_Boot_Mode_En(0);

    /* resp error irq en */
    Dma_Glb_Irq_Mask_Set(INT_RESP_ERR);
    Dma_Resp_Err_Irq_Mask_Set(RESP_ALL_ERR);
#ifdef AX_DMA_TIMEOUT_MONITOR
	Dma_Rd_Timeout_Mnr_Set();
#endif
#if (MCAL_DMA_PER_STL == STD_ON)
    Dma_Stl_Startup_Error(ret);
#endif
}

static void Dma_HW_DeInit(void)
{
#if (MCAL_DMA_PER_STL == STD_ON)
    Dma_Stl_DeInit();
#endif
    Dma_Reset();
    Dma_Clk_En(0);
}

static int Dma_Xfer_Start(const Dma_XferConfig xfer)
{
    if(Dma_Set_LLI(xfer.chan_id, xfer.src_addr, xfer.dst_addr, xfer.xfer_len, xfer.src_width,
                xfer.dst_width, xfer.burst_len, xfer.endian, xfer.direction) != 0)
       return (int)E_NOT_OK;
    Dma_Set_ReqID((uint32)xfer.chan_id, xfer.req_id);
    Dma_Chn_En((uint32)xfer.chan_id, 1);

    Dma_Chan_Irq_Mask_Set((uint32)xfer.chan_id, (uint32)CHN_TRANSF_DONE | (uint32)HSK_TIMEOUT_ERR);
    Dma_Chan_Irq_Enable((uint32)xfer.chan_id);

    Dma_Reg_Write(BIT((uint32)xfer.chan_id), AX_DMAPER_START);
    Dma_Reg_Set_Mask(AX_DMAPER_CTRL, 0, (uint32)xfer.chan_id, 1);   // clear suspend

    return (int)E_OK;
}

ISR(Dma_Isr)    // PRQA S 3408
{
    uint32 status = 0, chn_status = 0, resp_err_status = 0, i = 0;
    status = Dma_Glb_Irq_Read();

    for (i = 0; i < MAX_DMAPER_CHN; i++) {
        if ((status & BIT(i)) != 0U) {
            chn_status = Dma_Chan_Irq_Read(i);
            Dma_Chan_Irq_Clear(i, chn_status);
            if ((chn_status & (uint32)CHN_TRANSF_DONE) != 0U) {
                if(Dma_Events_Tab[i].Dma_Callback != NULL_PTR)
                    Dma_Events_Tab[i].Dma_Callback(Dma_Events_Tab[i].Dma_Callback_param);
                else
                    dma_error("channel:%d CHN_TRANSF_DONE interrupt happened, but callback is not registered yet\n", i);
            } else if ((chn_status & (uint32)HSK_TIMEOUT_ERR) != 0U) {
                dma_error("HSK_TIMEOUT_ERR: Channel %d\n", i);
            }
#if (MCAL_DMA_PER_STL == STD_ON)
            Dma_Stl_Chan_HSK_Timeout(chn_status);
#endif
        }
    }

    if ((status & (uint32)INT_RESP_ERR) != 0U) {
        resp_err_status = Dma_Resp_Err_Irq_Read();
        Dma_Resp_Err_Irq_Clear(resp_err_status);
        dma_error("dma resp error %#x\n", resp_err_status);
    }
#if (MCAL_DMA_PER_STL == STD_ON)
    Dma_Stl_Resp_Error(resp_err_status);
#endif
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
* @pre            The DMA_VERSION_INFO_API define must be configured on.
* @post           The version information is return if the parameter versionInfo is not a null pointer.
*
* @implements     Dma_GetVersionInfo_Activity
* @api
*
*/
/* @violates @ref Dma_c_REF_5 Violates MISRA 2004 Required Rule 8.10, external ... could be made static */
void Dma_GetVersionInfo(Std_VersionInfoType * VersionInfo)
{
    /*
    (DMA105) The function Dma_GetVersionInfo shall return the version information of this module. The version information
                 includes: Module Id, Vendor Id, Vendor specific version numbers.
    */
    VersionInfo->vendorID         = (uint16)DMA_VENDOR_ID;
    VersionInfo->moduleID         = (uint16)DMA_MODULE_ID;
    VersionInfo->sw_major_version = (uint8)DMA_SW_MAJOR_VERSION;
    VersionInfo->sw_minor_version = (uint8)DMA_SW_MINOR_VERSION;
    VersionInfo->sw_patch_version = (uint8)DMA_SW_PATCH_VERSION;
}

/**
* @brief          Initialize the DMA driver.
* @details        Initialize all the controllers.
*                 The DMA module shall be initialized by Dma_Init(<&Dma_Configuration>)
*                 service call during the start-up.
*
* @param[in]      Config Pointer to driver configuration.
*
* @return         void
*
*
* @pre            Dma_Init shall be called at most once during runtime.
* @post           Dma_Init shall initialize all the controllers and set the driver in DMA_INITIALISED state.
*
* @implements     Dma_Init_Activity
* @violates @ref Dma_c_REF_5 Violates MISRA 2004 Required Rule 8.10, external ... could be made static
* @api
*/
void Dma_Init(const Dma_ConfigType * const ConfigPtr)
{
    if(Dma_Status != DMA_INITIALISED){
        Dma_HW_Init();
        Dma_pCurrentConfig = ConfigPtr;
        Dma_Status = DMA_INITIALISED;

#ifdef DMA_IRQ_DEBUG
        Irq_Request(IRQ_NUM_SAFETY_DMA_PER, Dma_Isr);
        Irq_Enable(IRQ_NUM_SAFETY_DMA_PER);
#endif
    }
}

/**
* @brief          Deinitialize the DMA driver.
* @details        Deinitialize all the controllers.
*                 The DMA module shall be deinitialized by Dma_DeInit()
*                 service call during the shut-down.
*
* @param[in]      none.
*
* @return         void
*
*
* @post           Dma_DeInit shall deinitialize all the controllers and set the driver in DMA_UNINITIALISED state.
*
* @implements     Dma_DeInit_Activity
* @violates @ref Dma_c_REF_5 Violates MISRA 2004 Required Rule 8.10, external ... could be made static
* @api
*/
void Dma_DeInit(void)
{
    if(Dma_Status != DMA_UNINITIALISED){
        Dma_Status = DMA_UNINITIALISED;
#ifdef DMA_IRQ_DEBUG
        Irq_Disable(IRQ_NUM_SAFETY_DMA_PER);
        Irq_Free(IRQ_NUM_SAFETY_DMA_PER);
#endif
        Dma_HW_DeInit();
    }
}

/**
* @brief            DMA Channel Request function.
* @details          Api to request DMA Channel.
*                   The same req_id cannot request channel repeatedly.
*
* @param[in]        req_id     DMA Channel Request No ID.
*
*
* @return          >= 0     DMA Channel No.
*                  <0       error code.
*/
int Dma_ChRequest(const uint32 req_id)
{
    int ch;

    if (req_id >= MAX_DMAPER_REQ) {
        dma_error("Invaild req_id %d!\n", req_id);
        return -1;
    }

    ch = Dma_Find_Chan(req_id);
    if (ch >= 0) {
        dma_error("channel is already requested for req_id %d , chan_id=%lu\n", req_id, ch);
        return -1;
    }
    ch = Dma_Get_Chan(req_id);
    if (ch < 0)
        return -1;

    dma_debug("req_id=%lu chan_id=%lu\n", req_id, ch);
    return ch;
}

/**
* @brief            DMA Channel Free function.
* @details          Api to Free DMA Channel.
*
* @param[in]        chan_id     DMA Channel No.
*
*
* @return          void.
*/
void Dma_ChRelease(const int chan_id)
{
    Dma_Free_Chan(chan_id);

    dma_debug("release channel %d \n", chan_id);
}

/**
* @brief            Start DMA Transfer function.
* @details          Api to Start DMA Transfer.
*
* @param[in]        xfer     Transfer parameters.
*                   Event    callback parameters.
*
*
* @return           0       success.
*                   other   fail.
*/
int Dma_ChStartTransfer(const Dma_XferConfig xfer, const Dma_EventsType Event)
{
    if((uint32)xfer.chan_id >= MAX_DMAPER_CHN){
        dma_error("Invaild channel %d!\n", xfer.chan_id);
        return (int)E_NOT_OK;
    }
    if(Dma_Chan_Info_Tab[xfer.chan_id].req_id != xfer.req_id){
        dma_error("Invaild req id %d of channel %d!\n", xfer.req_id, xfer.chan_id);
        return (int)E_NOT_OK;
    }
    if(Event.Dma_Callback == NULL_PTR){
        dma_error("Event.Dma_Callback is NULL!\n");
        return (int)E_NOT_OK;
    }
    Dma_Events_Tab[xfer.chan_id] = Event;

#ifdef AX_DMA_TIMEOUT_MONITOR
    if(xfer.req_id == AX_DMA_REQ_TO_MNR_CHAN)
        Dma_Chn_Req_Timeout_Mnr_Set(xfer.chan_id);
#endif

    return Dma_Xfer_Start(xfer);
}

/**
* @brief            DMA Channel Stop function.
* @details          Api to Stop the DMA Transfer.
*                   Can't resume the transfer that has
*                   been suspended by Dma_ChSuspend.
*
* @param[in]        chan_id     DMA Channel No.
*
*
* @return          void.
*/
void Dma_ChStopTransfer(const int chan_id)
{
    Dma_Reg_Set_Mask(AX_DMAPER_CTRL, 1, (uint32)chan_id, 1);
    while (0U == (Dma_Reg_Read(AX_DMAPER_STA) & BIT((uint32)chan_id)));
    Dma_Clr_ReqID((uint32)chan_id);
    Dma_Reg_Set_Mask(AX_DMAPER_CLEAR, 1, (uint32)chan_id, 1);
}

/**
* @brief            DMA Channel Suspend function.
* @details          Api to suspend DMA transfer.
*                   Use Dma_ChResume to continue
*                   the transfer.
*
* @param[in]        chan_id     DMA Channel No.
*
*
* @return          void.
*/
void Dma_ChSuspend(const int chan_id)
{
    Dma_Reg_Set_Mask(AX_DMAPER_CTRL, 1, (uint32)chan_id, 1);
}

/**
* @brief            DMA Channel Resume function.
* @details          Api to resume the DMA transfer
*                   that has been suspended by
*                   Dma_ChSuspend.
*
* @param[in]        chan_id     DMA Channel No.
*
*
* @return          void.
*/
void Dma_ChResume(const int chan_id)
{
    while (0U == (Dma_Reg_Read(AX_DMAPER_STA) & BIT((uint32)chan_id)));
    Dma_Reg_Set_Mask(AX_DMAPER_CTRL, 0, (uint32)chan_id, 1);
}

#ifdef __cplusplus
}
#endif


/** @} */
