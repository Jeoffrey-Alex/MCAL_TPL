/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Diag
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/

#ifndef DIAG_CFG_H
#define DIAG_CFG_H

/**
*   @file
*   @implements Diag_Cfg.h_Artifact
*   @addtogroup DIAG_DRIVER_CONFIGURATION Diag Driver Configuration
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
                                         INCLUDE FILES
 1) system and project includes
 2) needed interfaces from external units
 3) internal and external interfaces from this unit
==================================================================================================*/

#ifdef PRODUCT_AUTOSAR
#include "Platform_Types.h"
#include "Mcal.h"
#include "McalLib.h"
#else
#include <ipc_bm_cfg.h>
#include <Ipc.h>
#endif
#include "List.h"
#include "Atomic.h"
#include "Spinlock.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define DIAG_CFG_VENDOR_ID                    212
#define DIAG_CFG_AR_RELEASE_MAJOR_VERSION     4
#define DIAG_CFG_AR_RELEASE_MINOR_VERSION     4
#define DIAG_CFG_AR_RELEASE_REVISION_VERSION  0
#define DIAG_CFG_SW_MAJOR_VERSION             1
#define DIAG_CFG_SW_MINOR_VERSION             0
#define DIAG_CFG_SW_PATCH_VERSION             0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

#define DIAG_DEBUG (STD_ON)
#define DIAG_RB_MSG_NUM (64)

#ifdef BOARD_HAPS
#define HEARTBEAT_TIMEOUT_MS 400U
#define CYCLE_CHK_TIMEOUT_MS 200U
#define CYCLE_TIMES          3U      /* cycle_ms =  cfg_cycle_ms * CYCLE_TIMES */
#define ERROR_ACK_TIMEOUT_MS 100U
#else
#define HEARTBEAT_TIMEOUT_MS 80U
#define CYCLE_CHK_TIMEOUT_MS 20U
#define ERROR_ACK_TIMEOUT_MS 20U
#define CYCLE_TIMES          1U      /* cycle_ms =  cfg_cycle_ms * CYCLE_TIMES */
#endif

#define CDD_FW_STL              STD_ON

// BEGIN DOMAIN MACRO
/* Domain ID Macros (sorted) */
#define DIAG_DOMAIN_ID_MAIN_BSP      0
#define DIAG_DOMAIN_ID_MAIN_SYSTEM   1
#define DIAG_DOMAIN_ID_MAIN_PLATFORM 2
#define DIAG_DOMAIN_ID_MAIN_ADAS     3
#define DIAG_DOMAIN_ID_SAFETY_BSP    4
#define DIAG_DOMAIN_ID_MCAL_CDD      16
// END DOMAIN MACRO

#define HANDLE_FLAG 0x3U
#define DIAG_REPORT_APP_SHIFT 0U
#define DIAG_FORWARD_SHIFT 2U
#define DIAG_RESET_SHIFT 4U
#define DIAG_REPORT_APP_FLAG (HANDLE_FLAG << DIAG_REPORT_APP_SHIFT)
#define DIAG_FORWARD_FLAG (HANDLE_FLAG << DIAG_FORWARD_SHIFT)
#define DIAG_RESET_FLAG (HANDLE_FLAG << DIAG_RESET_SHIFT)

// BEGIN MACRO ARRAY
/* Module CFG Macros (sorted) */
#define CDD_DIAG_CORE               STD_ON
#define CDD_DIO_STL                 STD_ON
#define CDD_PWM_STL                 STD_ON
#define CONFIG_PMU_AXERA_STL        STD_ON
#define CONFIG_ADC_AXERA_STL        STD_ON
#define MCAL_QSPI_STL               STD_ON
#define MCAL_DMA_PER_STL            STD_ON
#define CDD_CRC_STL                 STD_ON
#define CDD_ECM_STL                 STD_ON
#define CDD_FCU_STL                 STD_ON
#define CONFIG_SAFETY_CPU_AXERA_STL STD_ON
#define CONFIG_SAFETY_BUS_AXERA_STL STD_ON
#define MCAL_AXDMA_STL              STD_ON
#define CDD_HWSPINLOCK_STL          STD_ON
#define CDD_EFUSE_STL               STD_ON
#define CDD_CLKMNR_STL              STD_ON


/* Module ID Macros (sorted) */
#define DIAG_MID_DIAG_FRAMEWORK     0
#define DIAG_MID_GPIO1              1
#define DIAG_MID_PWM1               2
#define DIAG_MID_PWM2               3
#define DIAG_MID_PMU                4
#define DIAG_MID_ADC                5
#define DIAG_MID_QSPI               6
#define DIAG_MID_DMAPER             7
#define DIAG_MID_CRC1               8
#define DIAG_MID_ECM_SAFETY         9
#define DIAG_MID_FCU_SAFETY         10
#define DIAG_MID_SAFETY_CPU         11
#define DIAG_MID_SAFETY_BUS         12
#define DIAG_MID_AXDMA              13
#define DIAG_MID_HWSPINLOCK         14
#define DIAG_MID_EFUSE              15
#define DIAG_MID_SAFETY_CLK_MONITOR 16
#define DIAG_MID_GPIO2              17
#define DIAG_MID_GPIO3              18


/* Error IDs for Module: diag_framework */
#define DIAG_EID_DIAG_CORE_BIT_FLIP    16
#define DIAG_EID_DIAG_SERVER_HEARTBEAT 17
#define DIAG_EID_CYCLE_SCHEDULE        18
#define DIAG_EID_ERROR_TIMEOUT         19
#define DIAG_EID_ERROR_E2E             20


/* Error IDs for Module: GPIO1 */
#define DIAG_EID_DIO_PORT1_REG_READBACK_ERROR 2
#define DIAG_EID_DIO_PORT1_REG_READBACK_ODDS  3


/* Error IDs for Module: PWM1 */
#define DIAG_EID_PWM_1_LOOPBACKCHECK_ERROR         8
#define DIAG_EID_PWM1_WRITE_RBACK_CHECK_ODDS_ERROR 9
#define DIAG_EID_PWM1_WRITE_RBACK_CHECK_ERROR      10
#define DIAG_EID_PWM1_REG_CYCLECHECK_ERROR         11


/* Error IDs for Module: PWM2 */
#define DIAG_EID_PWM_2_LOOPBACKCHECK_ERROR         12
#define DIAG_EID_PWM2_WRITE_RBACK_CHECK_ODDS_ERROR 13
#define DIAG_EID_PWM2_WRITE_RBACK_CHECK_ERROR      14
#define DIAG_EID_PWM2_REG_CYCLECHECK_ERROR         15


/* Error IDs for Module: PMU */
#define DIAG_EID_PMU_WRITE_RBACK_CHECK_ERROR 1
#define DIAG_EID_PMU_MAIN_POWER_OFF          16


/* Error IDs for Module: ADC */
#define DIAG_EID_ADC_WRITE_RBACK_CHECK_ERROR      1
#define DIAG_EID_ADC_WRITE_RBACK_CHECK_ODDS_ERROR 2
#define DIAG_EID_ADC_PERIOD_RBACK_CHECK_ERROR     3
#define DIAG_EID_ADC_VOLTAGE_MONITOR_ERROR        4
#define DIAG_EID_ADC_OVER_TEMP_MONITOR_ERROR      5
#define DIAG_EID_ADC_THM_RANGE_CHECK_ERROR        6
#define DIAG_EID_ADC_THM_REDUNDANCE_ERROR         7


/* Error IDs for Module: QSPI */
#define DIAG_EID_QSPI_TXFIFO_ECC_CORRECTABLE 16
#define DIAG_EID_QSPI_TXFIFO_ECC_CHECK       17
#define DIAG_EID_QSPI_RXFIFO_ECC_CORRECTABLE 18
#define DIAG_EID_QSPI_RXFIFO_ECC_CHECK       19


/* Error IDs for Module: DMAPER */
#define DIAG_EID_DMAPER_REG_CYCLECHECK_ERROR     0
#define DIAG_EID_DMAPER_REG_READBACK_ERROR       2
#define DIAG_EID_DMAPER_REG_READBACK_ODDS        3
#define DIAG_EID_DMAPER_HSK_TIMEOUT_ERROR        16
#define DIAG_EID_DMAPER_RD_TIMEOUT_ERROR         17
#define DIAG_EID_DMAPER_LLI_RD_RESP_ERROR        18
#define DIAG_EID_DMAPER_SRC_RD_RESP_ERROR        19
#define DIAG_EID_DMAPER_DST_WR_RESP_ERROR        20
#define DIAG_EID_DMAPER_LLI_ILLEGAL_CHANGE_ERROR 21
#define DIAG_EID_DMAPER_WR_TO_RO_REG_ERROR       22
#define DIAG_EID_DMAPER_REG_ILLEGAL_RW_ERROR     23
#define DIAG_EID_DMAPER_LOCKSTEP_ERROR           24
#define DIAG_EID_DMAPER_CORRECTABLE_ECC_ERROR    25
#define DIAG_EID_DMAPER_UNCORRECTABLE_ECC_ERROR  26
#define DIAG_EID_DMAPER_STARTUP_CHECK_ERROR      27


/* Error IDs for Module: CRC1 */
#define DIAG_EID_CRC_REG_CYCLECHECK     0
#define DIAG_EID_CRC_REG_READBACK_ERROR 2
#define DIAG_EID_CRC_REG_READBACK_ODDS  3
#define DIAG_EID_CRC_FUNC_CHECK         16


/* Error IDs for Module: ECM_SAFETY */
#define DIAG_EID_ECM_SAFETY_REG_CYCLECHECK     0
#define DIAG_EID_ECM_SAFETY_REG_READBACK_ERROR 2
#define DIAG_EID_ECM_SAFETY_REG_READBACK_ODDS  3


/* Error IDs for Module: FCU_SAFETY */
#define DIAG_EID_FCU_REG_CYCLECHECK     0
#define DIAG_EID_FCU_REG_READBACK_ERROR 2
#define DIAG_EID_FCU_REG_READBACK_ODDS  3
#define DIAG_EID_FCU_HANDLER_TIMEOUT    16
#define DIAG_EID_FCU_REG_CORRECT_ECC    17
#define DIAG_EID_FCU_REG_UNCORRECT_ECC  18
#define DIAG_EID_FCU_CONFIG_TIMEOUT     19
#define DIAG_EID_MAIN_CPU_FAULT         20
#define DIAG_EID_MAIN_CPU_ERROR         21
#define DIAG_EID_MAIN_PLL_ERROR         22


/* Error IDs for Module: SAFETY_CPU */
#define DIAG_EID_SAFETY_GIC_RBACK_ERROR       0
#define DIAG_EID_SAFETY_GIC_INT_MISSING_ERROR 1
#define DIAG_EID_SAFETY_CORE_INSTRAUCT_ERROR  16
#define DIAG_EID_SAFETY_LOCKSTEP_ERROR        17
#define DIAG_EID_SAFETY_GIC_COMPARE_ERROR     18
#define DIAG_EID_SAFETY_OCM_CORRECT_ECC       19
#define DIAG_EID_SAFETY_OCM_UNCORRECT_ECC     20
#define DIAG_EID_SAFETY_IRAM_CORRECT_ECC      21
#define DIAG_EID_SAFETY_IRAM_UNCORRECT_ECC    22
#define DIAG_EID_SAFETY_CORE_FAULT_ERROR      23


/* Error IDs for Module: SAFETY_BUS */
#define DIAG_EID_SAFETY_BUS_SCIC_OUT_M10_ERROR   16
#define DIAG_EID_SAFETY_BUS_SCIC_OUT_S1_ERROR    17
#define DIAG_EID_SAFETY_BUS_SCIC_IN_M9_ERROR     18
#define DIAG_EID_SAFETY_BUS_SCIC_IN_S0_ERROR     19
#define DIAG_EID_SAFETY_BUS_CE_M7_ERROR          20
#define DIAG_EID_SAFETY_BUS_CORRECT_ECC_ERROR    21
#define DIAG_EID_SAFETY_BUS_UNCORRECT_ECC_ERROR  22
#define DIAG_EID_SAFETY_BUS_RESERVE_ACCESS_ERROR 23


/* Error IDs for Module: AXDMA */
#define DIAG_EID_AXDMA_REG_CYCLECHECK_ERROR     0
#define DIAG_EID_AXDMA_REG_READBACK_ERROR       2
#define DIAG_EID_AXDMA_REG_READBACK_ODDS        3
#define DIAG_EID_AXDMA_STARTUP_CHECK_ERROR      18
#define DIAG_EID_AXDMA_SRC_RD_ERROR             19
#define DIAG_EID_AXDMA_DST_WR_ERROR             20
#define DIAG_EID_AXDMA_LLI_ILLEGAL_CHANGE_ERROR 21
#define DIAG_EID_AXDMA_WR_TO_RO_REG_ERROR       22
#define DIAG_EID_AXDMA_REG_ILLEGAL_RW_ERROR     23
#define DIAG_EID_AXDMA_LOCKSTEP_ERROR           24
#define DIAG_EID_AXDMA_CORRECTABLE_ECC_ERROR    25
#define DIAG_EID_AXDMA_UNCORRECTABLE_ECC_ERROR  26


/* Error IDs for Module: HWSPINLOCK */
#define DIAG_EID_HWSPINLOCK_LOCK_ERROR 16


/* Error IDs for Module: EFUSE */
#define DIAG_EID_EFUSE_DUALBIT_CHECK_ERROR 16


/* Error IDs for Module: SAFETY_CLK_MONITOR */
#define DIAG_EID_CLKMNR_RATE_ERROR 16


/* Error IDs for Module: GPIO2 */
#define DIAG_EID_DIO_PORT2_REG_READBACK_ERROR 2
#define DIAG_EID_DIO_PORT2_REG_READBACK_ODDS  3


/* Error IDs for Module: GPIO3 */
#define DIAG_EID_DIO_PORT3_REG_READBACK_ERROR 2
#define DIAG_EID_DIO_PORT3_REG_READBACK_ODDS  3
// END MACRO ARRAY

#define DIAG_RB_BUFFER_LEN      32

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

typedef enum {
	DIAG_ERR_PRIO_0,
	DIAG_ERR_PRIO_1,
	DIAG_ERR_PRIO_2,
	DIAG_ERR_PRIO_3,
	DIAG_ERR_PRIO_MAX,
} Diag_ErrorPrioType;

typedef enum {
	DIAG_ERR_STATUS_UNKNOW,
	DIAG_ERR_STATUS_HAPPEN,
	DIAG_ERR_STATUS_RESUME,
	DIAG_ERR_STATUS_MAX,

} Diag_ErrorStatus;

typedef enum {
	DIAG_STAGE_UNKNOW,
	DIAG_STAGE_BOOT,
	DIAG_STAGE_RUNTIME,
	DIAG_STAGE_SHUTDOWN,
	DIAG_STAGE_MAX,

} Diag_Stage;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

typedef struct Diag_CoreDataType Diag_CoreDataType;
typedef struct Diag_ModuleMgtType Diag_ModuleMgtType;
typedef struct Diag_ErrorMgtType Diag_ErrorMgtType;
typedef struct Diag_ErrorType Diag_ErrorType;
typedef sint32 (*pDiag_CallbackType)(void *pData);
typedef Std_ReturnType (*Diag_NotificationPtrType)(Diag_ErrorType *error_info); /*PRQA S 0631 */

typedef struct Diag_ErrorInfoType {
	uint64 u64Time;
	uint32 u32Code;
	Diag_ErrorStatus Status;
	uint8 u8DomainId;
	uint8 u8ModuleId;
	uint16 u16ErrorId;
	uint32 u32FirstPayload;
	uint32 u32LastPayload;
	Diag_ErrorPrioType Prio;	/* error priority */
	Diag_Stage Stage;
	uint8 IsForward;
} __attribute__((packed)) Diag_ErrorInfoType;

struct Diag_ErrorType {
	Diag_ErrorInfoType ErrorInfo;
	ListHead Node;
};

typedef struct {
	uint32 u32MinSendMs;
	uint32 u32MaxSendMs;
} DebounceTime;

typedef struct {
	const char *pName;
	uint16 u16ErrorId;
	uint32 u32MinSendMs;
	uint32 u32MaxSendMs;
	DebounceTime HappenTime;
	DebounceTime ResumeTime;
	pDiag_CallbackType pErrorHandleCb;
	void *pHandleData;
	uint32 u32HandleConfig;
	Diag_ErrorPrioType Prio;	/* error priority */
	uint16 u16Threshold;		/* error criticality level boost threshold */
	uint16 u16HappenDebounceTimes;
	uint16 u16ResumeDebounceTimes;
	boolean bEnable;		/* error enable */
	boolean bInjectable;		/* error injectable */
} Diag_ErrorAttributesType;


struct Diag_ErrorMgtType {
	Diag_ErrorAttributesType Handle;
	uint32 u32Number;	/* Number of occurrences of the error */
	AtomicType ContinuCnt;
	AtomicType DebounceCnt;
	uint64 u64LastTime;
	uint32 u32Pending;	/* Number of pending errors */
	Diag_ErrorStatus Status;	/* the error status */
	AtomicType InjectTimes;
	uint32 u32Payload;
	Diag_ModuleMgtType *pModuleMgt;
};

/* Used to management module */
struct Diag_ModuleMgtType {
	const char *pName;
	uint8 u8DomainId;
	uint8 u8ModuleId;
	uint64 u64LastTime;
	uint32 u32CycleJiffies;
	uint32 u32CycleEnable;
	uint32 u32ErrorCnt;
	uint32 u32BootErrorCount;
	pDiag_CallbackType pCycleFunction;
	pDiag_CallbackType pShutdownFunction;
	void *pCycleData;
	void *pShutdownData;
	Diag_CoreDataType *pDiagCore;
        Diag_ErrorMgtType *Error;
};

struct Diag_CoreDataType {
	uint32 u32ModuleCnt;
	uint32 u32BootErrorCount;
	uint32 u32CycleEnable;
	uint32 u32DetectionEnable;
	ListHead SendList[DIAG_ERR_PRIO_MAX]; // SchM_Enter_Diag_DIAG_EXCLUSIVE_AREA_02 - 05
	SpinlockType SendLock[DIAG_ERR_PRIO_MAX];
	SpinlockType FreeLock;
	SpinlockType CheckLock;
	ListHead FreeList;  // SchM_Enter_Diag_DIAG_EXCLUSIVE_AREA_00
	ListHead CheckList; // SchM_Enter_Diag_DIAG_EXCLUSIVE_AREA_01
	//RB_DescType ErrorRB[DIAG_ERR_PRIO_MAX];
	Diag_ErrorType ErrorBuffer[DIAG_ERR_PRIO_MAX][DIAG_RB_BUFFER_LEN];
	/* heartbeat */
	boolean bHeartbeatEnable;
	uint64 u64LastHeartbeat;
        Diag_ModuleMgtType *Module;
	Diag_NotificationPtrType Diag_pfNotification;
	Diag_Stage Stage;
};

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

#define DIAG_START_SEC_CONST_UNSPECIFIED
/**
* @violates @ref DIAG_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Diag_MemMap.h"

extern Diag_ModuleMgtType Diag_ModuleMgtArray[];
extern uint32 Diag_ModuleCount;
extern Diag_CoreDataType Diag_core;

#define DIAG_STOP_SEC_CONST_UNSPECIFIED
/**
* @violates @ref DIAG_CFG_H_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Diag_MemMap.h"

/*==================================================================================================
                                       GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* DIAG_CFG_H */
