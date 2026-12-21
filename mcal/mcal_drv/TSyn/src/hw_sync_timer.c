//PRQA S 4446,1821,4532,1850,2024,4443,1291,2986,1851,4434,1820,4461,1852,4539, 2852 EOF
/**
*   @file   hw_sync_timer.c
*
*   @version 1.0.0
*
*   @brief   AUTOSAR timesync - contains the data exported by the timesync module
*   @details Contains the information that will be exported by the module, as requested by Autosar.
*
*   @addtogroup  timesync
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : timesync
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"
#include "StdRegMacros.h"
#include "Reg_eSys_Mcu.h"
#include "Reg_eSys_Common.h"
#include "hw_sync_timer.h"
#include "Reg_eSys_sync_timer.h"
#include "Platform_Types.h"
#include "Mcal.h"
#include "McalLib.h"
#include "tsync.h"
#include "SchM_Tsync.h"

#ifdef __cplusplus
extern "C"
{
#endif


/*==================================================================================================
                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
typedef enum{
    ADD_TIME = 0,
    SUB_TIME,
}eDiffType;

typedef enum{
    ABS_UPDATE = 0,
    DIFF_UPDATE,
}eUpdateType;

typedef enum{
    LOW_LEVEL = 0,
    HIGH_LEVEL,
}eEdgeType;

typedef enum{
    PPSOUT_CONTINUE = 0,
    PPSOUT_SINGLE,
}ePPSOutType;

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
#define DAFAULT_FINE_METHOD_VAL     (0x55555555U)
#define SYS_GLB_PPSIN_OFFSET        (0x1a0U)
#define SYS_PPSIN_SEL_MASK          (0xe0U)
#define SYS_PPSIN_SEL_POS           (5U)
#define STIMER_PER_TICK_TIME        (125U)

#define STIMER_WORK_CLOCK           (24000000UL)

#define DATA_SYNC_BARRIER()         ASM_KEYWORD(" DSB")
#define INSTRUCTION_SYNC_BARRIER()  ASM_KEYWORD(" ISB")

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/
static stimer_irq_cbfunc sirq_cb;
/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/
static sint64 sStimerFreqOffset = 0LL;
/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/
#define TSYNC_START_SEC_CONST_32
#include "Tsync_MemMap.h"

const uint32 SYNC_TIMER_BASE_ADDR32 = 0x53a000U;

#define TSYNC_STOP_SEC_CONST_32
#include "Tsync_MemMap.h"
/*==================================================================================================
                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
                                       LOCAL FUNCTIONS
==================================================================================================*/
#define TSYNC_START_SEC_CODE
#include "Tsync_MemMap.h"

static void StimerExternPPSConfig(sint32 s32Index) {
    sint32 s32RegVal;
    s32RegVal = ((uint32)s32Index << SYS_PPSIN_SEL_POS);
    REG_RMW32((uint32)(AXERA_SAFETY_SYS_GLB_BASEADDR + 0x1a0U), SYS_PPSIN_SEL_MASK, s32RegVal);
}

#define TSYNC_STOP_SEC_CODE
#include "Tsync_MemMap.h"

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define TSYNC_START_SEC_CODE
#include "Tsync_MemMap.h"
/**
* @brief            stimer hardware interrupt func
* @details          used to register stimer interrupt function
*
* @param[in]        VOID
*
* @return           VOID
*/
ISR(hwstimer_isr){
    //sint32 i;
    uint32 irq_flag = 0;
    uint32 u32irqstatus0 = 0;
    uint32 u32irqstatus1 = 0;

    u32irqstatus0 = REG_READ32(SYNC_COMMON_IRQ_MASKED_STAT0_ADDR32);
    u32irqstatus1 = REG_READ32(SYNC_COMMON_IRQ_MASKED_STAT1_ADDR32);

    /* clr all irq status */
    REG_WRITE32(SYNC_COMMON_IRQ_CLR0_ADDR32, u32irqstatus0);
    REG_WRITE32(SYNC_COMMON_IRQ_CLR1_ADDR32, u32irqstatus1);

    /* overflow irq */
    if(0U != (u32irqstatus0 & SYNC_COMMON_IRQ_MASK0_OVERFLOW_MASK)){
        irq_flag |= STIMER_IRQ_OVERFLOW;
    }

    /* ppsout abnormal irq */
    if(0U != (u32irqstatus0 & SYNC_COMMON_IRQ_MASK0_PPSOUT_AB_MASK)){
        //printf("Confused!!, we shouldn't export stimer abnormal ppsout func\n");
    }

    /* ppsout irq */
    if(0U != (u32irqstatus0 & SYNC_COMMON_IRQ_MASK0_PPSOUT_MASK)){
        irq_flag |= STIMER_IRQ_PPSOUT;
    }

    /* timer irq */
    if(0U != (u32irqstatus0 & SYNC_COMMON_IRQ_MASK0_TIMER_MASK)){
        //printf("Confused!!, we shouldn't export stimer timer func\n");
    }

    /* abnormal ppsin irq */
    if(0U != (u32irqstatus1 & SYNC_COMMON_IRQ_MASK1_ABPPSIN_MASK)){
        //printf("Confusied!!, we shouldn't export stimer abnormal ppsin func\n");
    }

    /* ppsin irq */
    if(0U != (u32irqstatus1 & SYNC_COMMON_IRQ_MASK1_PPSIN_MASK)){
        irq_flag |= STIMER_IRQ_PPSIN;
    }

    if(NULL_PTR != sirq_cb){
        (void)sirq_cb(irq_flag, NULL_PTR);
    }
}

/**
* @brief            UTC format time(s+ns) transform to 64bit ns format
* @details          Function to tranform time format from struct TimeUTC to 64bit ns
*
* @param[in]        tmv       Waiting to be converted struct TimeUTC(s+ns) time
*
* @return           TimeNs    converted 64bit time
*/
sint64 tmvtotime64(struct TimeUTC tmv) {
    sint64 TimeNs;
    TimeNs = tmv.Sec * PER_SECOND_NS + tmv.SubSec;
    return TimeNs;
}

/**
* @brief            64bit ns format time transform to UTC format time(s+ns)
* @details          Function to tranform time format from struct TimeUTC to 64bit ns
*
* @param[in]        time64  Waiting to be converted 64bit ns time
*
* @return           tmv    converted struct TimeUTC(s+ns)
*/
struct TimeUTC time64totmv(sint64 time64) {
    struct TimeUTC tmv;
    tmv.Sec = time64 / (sint32)PER_SECOND_NS;
    if(time64 < 0){
        time64 = -time64;
    }
    tmv.SubSec = (uint32)(time64 % (sint32)PER_SECOND_NS);
    return tmv;
}

/**
* @brief            mask Sync Timer interrupt
* @details          the function to Mask specified irq
*
* @param[in]        IrqType masked irq type
*
* @return           void
*/
void SyncTimerIrqMask(eIrqMaskType IrqType){
    uint32 MaskVal = 0;
    uint32 MASKReg = 0;
    switch(IrqType){
        case IRQ_MASK_OVERFLOW:
            MaskVal = SYNC_COMMON_IRQ_MASK0_OVERFLOW_MASK;
            MASKReg = SYNC_COMMON_IRQ_MASK0_ADDR32;
            break;
        case IRQ_MASK_ABPPSOUT:
            MaskVal = SYNC_COMMON_IRQ_MASK0_PPSOUT_AB_MASK;
            MASKReg = SYNC_COMMON_IRQ_MASK0_ADDR32;
            break;
        case IRQ_MASK_PPSOUT:
            MaskVal = SYNC_COMMON_IRQ_MASK0_PPSOUT_MASK;
            MASKReg = SYNC_COMMON_IRQ_MASK0_ADDR32;
            break;
        case IRQ_MASK_TIMER:
            MaskVal = SYNC_COMMON_IRQ_MASK0_TIMER_MASK;
            MASKReg = SYNC_COMMON_IRQ_MASK0_ADDR32;
            break;
        case IRQ_MASK_PPSIN:
            MaskVal = SYNC_COMMON_IRQ_MASK1_PPSIN_MASK;
            MASKReg = SYNC_COMMON_IRQ_MASK1_ADDR32;
            break;
        case IRQ_MASK_ABPPSIN:
            MaskVal = SYNC_COMMON_IRQ_MASK1_ABPPSIN_MASK;
            MASKReg = SYNC_COMMON_IRQ_MASK1_ADDR32;
            break;
        default:
            return;
    }

    REG_BIT_SET32(MASKReg, MaskVal);
}

/**
* @brief            unmask Sync Timer interrupt
* @details          the function to UnMask specified irq
*
* @param[in]        IrqType masked irq type
*
* @return           void
*/
void SyncTimerIrqUnMask(eIrqMaskType IrqType){
    uint32 MaskVal = 0;
    uint32 MaSKReg = 0;
    switch(IrqType){
        case IRQ_MASK_OVERFLOW:
            MaskVal = SYNC_COMMON_IRQ_MASK0_OVERFLOW_MASK;
            MaSKReg = SYNC_COMMON_IRQ_MASK0_ADDR32;
            break;
        case IRQ_MASK_ABPPSOUT:
            MaskVal = SYNC_COMMON_IRQ_MASK0_PPSOUT_AB_MASK;
            MaSKReg = SYNC_COMMON_IRQ_MASK0_ADDR32;
            break;
        case IRQ_MASK_PPSOUT:
            MaskVal = SYNC_COMMON_IRQ_MASK0_PPSOUT_MASK;
            MaSKReg = SYNC_COMMON_IRQ_MASK0_ADDR32;
            break;
        case IRQ_MASK_TIMER:
            MaskVal = SYNC_COMMON_IRQ_MASK0_TIMER_MASK;
            MaSKReg = SYNC_COMMON_IRQ_MASK0_ADDR32;
            break;
        case IRQ_MASK_PPSIN:
            MaskVal = SYNC_COMMON_IRQ_MASK1_PPSIN_MASK;
            MaSKReg = SYNC_COMMON_IRQ_MASK1_ADDR32;
            break;
        case IRQ_MASK_ABPPSIN:
            MaskVal = SYNC_COMMON_IRQ_MASK1_ABPPSIN_MASK;
            MaSKReg = SYNC_COMMON_IRQ_MASK1_ADDR32;
            break;
        default:
            return;
    }

    REG_BIT_CLEAR32(MaSKReg, MaskVal);
}

/**
* @brief            Hardware Sync timer Initial function
* @details          the function to initialize Axera Sync timer
*
* @param[in]        IrqType masked irq type
*
* @return           void
*/
void HwTimerInit(void){
    /* disable */
    //SyncTimerIrqMask(IRQ_MASK_PPSOUT);
    REG_BIT_CLEAR32(SYNC_COMMON_FINE_CORRECT_CTRL_ADDR32, SYNC_COMMON_FINE_CORRECT_ENABLE_MASK);

    REG_WRITE32(SYNC_COMMON_FINE_ADD_VAL_ADDR32, DAFAULT_FINE_METHOD_VAL);

    REG_WRITE32(SYNC_COMMON_FINE_ACCURACY_ADDR32, SYNC_TICK_VAL);

    REG_BIT_SET32(SYNC_COMMON_FINE_CORRECT_CTRL_ADDR32, SYNC_COMMON_FINE_CORRECT_ADD_UPD_MASK);

    REG_BIT_SET32(SYNC_COMMON_FINE_CORRECT_CTRL_ADDR32, SYNC_COMMON_FINE_CORRECT_ENABLE_MASK);

    /* mask all irq */
    SyncTimerIrqMask(IRQ_MASK_OVERFLOW);
    SyncTimerIrqMask(IRQ_MASK_TIMER);
    SyncTimerIrqMask(IRQ_MASK_PPSIN);
    SyncTimerIrqMask(IRQ_MASK_PPSOUT);
    SyncTimerIrqMask(IRQ_MASK_ABPPSIN);
    SyncTimerIrqMask(IRQ_MASK_ABPPSOUT);
}

/**
* @brief            Check PPS raised status
* @details          the function to check PPS raised status
*
* @param[in]        IsBlock
*                   1--block wait for PPS raised signal
*                   0--no block to check PPS raised signal
*
* @return           1--PPS signal is raised
*                   0--PPS signal is not Raised
*/
sint32 StimerWaitPPSinIrqRaise(sint32 IsBlock) {
    int ret = 0;
    uint32 stsval = 0;

    do{
        //stsval = REG_READ32(SYNC_COMMON_IRQ_MASKED_STAT1_ADDR32);
        stsval = REG_READ32(SYNC_COMMON_IRQ_RAW_STAT1_ADDR32);
        if (0U != (stsval & SYNC_COMMON_IRQ_MASK_STS1_PPSIN_MASK)) {
            ret = 1;
            REG_WRITE32(SYNC_COMMON_IRQ_CLR1_ADDR32, (stsval & SYNC_COMMON_IRQ_CLR1_PPSIN_MASK));
            break;
        }
    }while(0 != IsBlock);

    return ret;
}

/**
* @brief            Get Current time from axera sync timer
* @details          the function to read current time
*
* @param[in]        none
*
* @return           time: read time value
*/
struct TimeSpec GetCurrentSyncTime(void) {
    struct TimeSpec utime = {0};
    sint64 temp_ns = 0;
    struct TimeUTC TempUtcTime;
    //SchM_Enter_Tsync_EXCLUSIVE_AREA_0();
    REG_WRITE32(SYNC_COMMON_UPD_CONTROL_SET_ADDR32, BIT(SYNC_COMMON_CTRL_SET_UPD_CUR_TIME_POS));
    DATA_SYNC_BARRIER();
    INSTRUCTION_SYNC_BARRIER();

    TempUtcTime.Sec = REG_READ32(SYNC_COMMON_CURRENT_SNAP_SEC_ADDR32);
    TempUtcTime.SubSec = REG_READ32(SYNC_COMMON_CURRENT_SNAP_SUBSEC_ADDR32);

    /***************************************************************
    *   bug fix by software workround
    *   snapshot SUBsecond register will have value 1000 000 000
    ***************************************************************/
    temp_ns = tmvtotime64(TempUtcTime);
    (void)memset((void*)&TempUtcTime, 0, sizeof(struct TimeUTC));
    TempUtcTime = time64totmv(temp_ns);

    (void)memcpy((void*)&utime.UtcTime, (void*)&TempUtcTime, (sint32)sizeof(struct TimeUTC));

    utime.Tick = REG_READ32(SYNC_COMMON_CURRENT_HTICK_ADDR32);
    utime.Tick = utime.Tick << 32U | (REG_READ32(SYNC_COMMON_CURRENT_LTICK_ADDR32));
    utime.Tick *= STIMER_PER_TICK_TIME;
    //SchM_Exit_Tsync_EXCLUSIVE_AREA_0();

    return utime;
}

/**
* @brief            Get PPSin snapshot time
* @details          the function to read snapshot time when PPSin signal is raised
*
* @param[in]        none
*
* @return           time(struct TimeSpec)--snapshot time when PPS in signal is raised
*/
struct TimeSpec GetPPSinHwSyncSnap(void) {
    sint64 temp_ns;
    struct TimeSpec utime;
    struct TimeUTC TempUtcTime;

    TempUtcTime.Sec = REG_READ32(SYNC_PPSIN_SNAP_SECOND_ADDR32(0U));
    TempUtcTime.SubSec = REG_READ32(SYNC_PPSIN_SNAP_SUBSECOND_ADDR32(0U));

    /*********************************************************
    *   bug fix by software workround
    *   register subsecond will have value 1 000 000 000
    **********************************************************/
    temp_ns = tmvtotime64(TempUtcTime);
    TempUtcTime = time64totmv(temp_ns);

    (void)memcpy((void*)&utime.UtcTime, (void*)&TempUtcTime, (sint32)sizeof(struct TimeUTC));

    utime.Tick = REG_READ32(SYNC_PPSIN_SNAP_TICKH_ADDR32(0U));
    utime.Tick = utime.Tick << 32 | (REG_READ32(SYNC_PPSIN_SNAP_TICKL_ADDR32(0U)));
    utime.Tick = utime.Tick*STIMER_PER_TICK_TIME;

    return utime;
}

/**
* @brief            Enable PPSin function according to specified ppsin type
* @details          the function to enable specified PPSin type
*
* @param[in]        s32Index--PPS in type
*
* @return           SYNC_NOT_OK--enable Fail
*                   SYNC_OK--enable Success
*/
sint32 StimerEnablePPSin(ExternPPSType s32Index) {
    if ((s32Index < SAFETY_EXTERN_MAIN_TS_PPS) || (s32Index > SAFETY_EXTERN_SAFETY_MCU_PPS)) {
        return SYNC_NOT_OK;
    }

    StimerExternPPSConfig((sint32)s32Index);

    REG_BIT_SET32(SYNC_PPSIN_CTRL_ADDR32(0U), SYNC_PPSIN_CTRL_LEVEL_MASK);
    REG_BIT_SET32(SYNC_PPSIN_CTRL_ADDR32(0U), SYNC_PPSIN_CTRL_ENABLE_MASK);

    return SYNC_OK;
}

/**
* @brief            Disable PPSin type
* @details          the function to disable PPSin function
*
* @param[in]        none
*
* @return           void
*/
void StimerDisablePPSin(void) {
    REG_BIT_CLEAR32(SYNC_PPSIN_CTRL_ADDR32(0U), SYNC_PPSIN_CTRL_ENABLE_MASK);
}

/**
* @brief            enable PPSout signal
* @details          the function to enable ppsout signal to trigger other device
*
* @param[in]        start_second: the time to begin pps out signal
*
* @return           void
*/
void StimerEnablePPSOut(uint64 start_second) {
    REG_BIT_SET32(SYNC_PPSOUT_PERIOD_ADDR32(0U), SYNC_PPSOUT_PERIOD_FIXED_MASK);
    REG_WRITE32(SYNC_PPSOUT_WIDTH_ADDR32(0U), 10000000);//default 10ms duty time
    REG_WRITE32(SYNC_PPSOUT_START_TIME_ADDR32(0U), (uint32)start_second);
    REG_BIT_SET32(SYNC_PPSOUT_CTRL_ADDR32(0U), SYNC_PPSOUT_CTRL_ENABLE_MASK);
}

/**
* @brief            disable PPS out signal
* @details          the function to disable ppsout signal
*
* @param[in]        none
*
* @return           void
*/
void StimerDisablePPSOut(void) {
    REG_BIT_CLEAR32(SYNC_PPSOUT_CTRL_ADDR32(0U), SYNC_PPSOUT_CTRL_ENABLE_MASK);
}

/**
* @brief            update current time by time offset in 64bit ns format
* @details          the function to Update sync timer's time by offset in 64bit ns format
*
* @param[in]        ConfigTime:used to update differential time
*
* @return           void
*/
void SetTimeOffset(sint64 ConfigTime) {
    SchM_Enter_Tsync_EXCLUSIVE_AREA_0();
    if (ConfigTime < 0) {
        /* negative time update */
        REG_BIT_SET32(SYNC_COMMON_UPD_CONTROL_ADDR32, SYNC_COMMON_CTRL_UPD_ADDSUB_MASK);
        ConfigTime = -ConfigTime;
    } else {
        /* positive time update */
        REG_BIT_CLEAR32(SYNC_COMMON_UPD_CONTROL_ADDR32, SYNC_COMMON_CTRL_UPD_ADDSUB_MASK);
    }

    /* default diff time mode to update time */
    REG_BIT_SET32(SYNC_COMMON_UPD_CONTROL_ADDR32, SYNC_COMMON_CTRL_UPD_MODE_MASK);

    REG_WRITE32(SYNC_COMMON_UPD_SNAP_SECOND_ADDR32,(uint32)((uint64)ConfigTime / PER_SECOND_NS));
    REG_WRITE32(SYNC_COMMON_UPD_SNAP_SUBSECOND_ADDR32, (uint32)((uint64)ConfigTime % PER_SECOND_NS));

    REG_BIT_SET32(SYNC_COMMON_UPD_CONTROL_ADDR32, SYNC_COMMON_CTRL_UPD_UTC_TRIG_MASK);
    DATA_SYNC_BARRIER();
    INSTRUCTION_SYNC_BARRIER();
    SchM_Exit_Tsync_EXCLUSIVE_AREA_0();
}

/**
* @brief            update absolute time value
* @details
*
* @param[in]        ConfigTime:used to update absolute time
*
* @return           -1: fail, 0: success
*/
int updateTstime(sint64 ConfigTime) {
    if (ConfigTime < 0) {
        return -1;
    }
    SchM_Enter_Tsync_EXCLUSIVE_AREA_0();
    /* default diff time mode to update time */
    REG_BIT_CLEAR32(SYNC_COMMON_UPD_CONTROL_ADDR32, SYNC_COMMON_CTRL_UPD_MODE_MASK);

    REG_WRITE32(SYNC_COMMON_UPD_SNAP_SECOND_ADDR32, (uint32)((uint64)ConfigTime / PER_SECOND_NS));
    REG_WRITE32(SYNC_COMMON_UPD_SNAP_SUBSECOND_ADDR32, (uint32)((uint64)ConfigTime % PER_SECOND_NS));

    REG_BIT_SET32(SYNC_COMMON_UPD_CONTROL_ADDR32, SYNC_COMMON_CTRL_UPD_UTC_TRIG_MASK);
    DATA_SYNC_BARRIER();
    INSTRUCTION_SYNC_BARRIER();
    SchM_Exit_Tsync_EXCLUSIVE_AREA_0();
    return 0;
}

/**
* @brief            update absolute stimer tick value
* @details
*
* @param[in]        ConfigTime:used to update absolute time
*
* @return           -1: fail, 0: success
*/
int updateTsticktime(sint64 ConfigTick){
    uint32 ltick;
    uint32 htick;
    if (ConfigTick < 0) {
        return -1;
    }
    ConfigTick /= (sint64)STIMER_PER_TICK_TIME;
    ltick = (uint32)((uint64)ConfigTick & 0xFFFFFFFFU);
    htick = (uint32)((uint64)ConfigTick >> 32U);
    REG_WRITE32(SYNC_COMMON_UPD_TICKH_ADDR32, htick);
    REG_WRITE32(SYNC_COMMON_UPD_TICKL_ADDR32, ltick);

    REG_WRITE32(SYNC_COMMON_UPD_CONTROL_SET_ADDR32, BIT(SYNC_COMMON_CTRL_SET_UPD_MODE_POS));
    REG_WRITE32(SYNC_COMMON_UPD_CONTROL_SET_ADDR32, BIT(SYNC_COMMON_CTRL_SET_UPD_TICK_TRIG_POS));

    DATA_SYNC_BARRIER();
    INSTRUCTION_SYNC_BARRIER();

    return 0;
}

/**
* @brief            register stimer interrupt callback func
* @details
*
* @param[in]        cb:used to register user callback function
*
* @return           void
*/
void stimer_irq_cb_register(stimer_irq_cbfunc cb) {
    sirq_cb = cb;
}

sint64 StimerWorkClockGet(void){
    return (sint64)STIMER_WORK_CLOCK;
}

sint64 StimerFreqOffsetGet(void){
    return sStimerFreqOffset;
}

int StimerFreqOffsetConfig(sint64 ppb_val){
    uint64 diff = 0;
    uint32 temp_diff = 0;
    int neg_adj = 0;
    uint64 adj = 0;
    uint32 val = 0;
    sint64 addend = 0, temp_ppb = 0;
    temp_ppb = ppb_val;
    if (ppb_val < 0) {
        neg_adj = 1;
        ppb_val = -ppb_val;
    }

    /* default_append/diff = 10^9/ppb_val(ns) */
    addend = DAFAULT_FINE_METHOD_VAL;
    adj = addend;
    adj *= ppb_val;
    diff = adj / 1000000000UL;
    temp_diff = 0xFFFFFFFFUL & diff;

    addend =(neg_adj) ? (addend - temp_diff) : (addend + temp_diff);

    if((addend < 0)||(addend > 0xffffffffU)){
        //printf( "hw stimer config ppb outrange-0x%lld\n", ppb_val);
        return -1;
    }

    sStimerFreqOffset = temp_ppb;
    addend = 0xFFFFFFFFU & addend;

    REG_WRITE32(SYNC_COMMON_FINE_ADD_VAL_ADDR32, (uint32)addend);
    val = REG_READ32(SYNC_COMMON_FINE_CORRECT_CTRL_ADDR32);
    val |= (uint32)(1U << 1U);
    REG_WRITE32(SYNC_COMMON_FINE_CORRECT_CTRL_ADDR32, val);

    return 0;
}

int updateTstickOffset(sint64 ConfigTick){
    //int ret;
    struct TimeSpec timesnap;

    timesnap = GetCurrentSyncTime();
    timesnap.Tick = (ConfigTick < 0)?(timesnap.Tick - ConfigTick):(timesnap.Tick + ConfigTick);
    return updateTsticktime(timesnap.Tick);
}

#define TSYNC_STOP_SEC_CODE
#include "Tsync_MemMap.h"

#ifdef __cplusplus
}
#endif
