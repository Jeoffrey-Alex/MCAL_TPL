/**
*   @file   Fcu.h
*   @implements Fcu.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Fcu - contains the data exported by the watchodg module
*   @details Contains the information that will be exported by the module, as requested by Autosar.
*
*   @addtogroup  Fcu
*   @{
*/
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
/*==================================================================================================
==================================================================================================*/

#ifndef FCU_H
#define FCU_H


#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Fcu.h
*/
#ifdef PRODUCT_AUTOSAR
#include "Mcal.h"
#endif
#include "Diag.h"
#include "Diag_Cfg.h"
#include "Fcu_Cfg.h"
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#ifndef PRODUCT_AUTOSAR
#define request_fcu(code, handler, data) Fcu_RequestChannel((uint32)(code), (Fcu_HandlerPtrType)(handler), (void *)data)
#define fcu_fault_inject(code) Fcu_FaultInject((uint32)(code))
#endif
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
typedef enum {
	DUAL_RAIL   = 0U,
	TIME_SWITCH = 1U,
	BI_STABLE   = 2U,
} EOUT_PROTOCOL;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
typedef sint32 (*Fcu_HandlerPtrType) (uint32 HwCode, void *Data);

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/* Allocate defined section for Fcu code */
#define FCU_START_SEC_CODE
/**
* @violates @ref Fcu_H_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
* MemMap.h
*/
#include "Fcu_MemMap.h"
#ifdef SUPPORT_CDD_DRV_FCU

/**
* @brief   This function handles FCU rpmsg messages.
* @details This function reads the fcu message and processes it
*          driver:
*          - Read FCU rpmsg messages.
*          - Check FCU messages.
*          - Processing fcu messages
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*/
sint32 Fcu_RpmsgProcess(void);

/**
* @brief   This function initializes the FCU.
* @details This function initializes the virtual FCU
*          driver:
*          - Init FCU IPC
*          - Init Hardware FCU
*          - Config all fault
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*/
uint32 Fcu_VirtInit(void);

/**
* @brief   This function registers the FCU error handling function.
*
* @param[in] HwCode Number of FCU channel.
* @param[in] Handler of callback.
* @param[in] data of error private data, passed in when calling callback.
*
* @return   void
*
*/
void Fcu_RequestChannel(uint32 HwCode, Fcu_HandlerPtrType Handler, void *Data);

/**
* @brief   This function Inject hardware errors
*
* @param[in] HwCode Number of FCU channel.
*
* @return   void
*
*/
void Fcu_FaultInject(uint32 HwCode);

/**
 * @brief Handles the FCU (Flight Control Unit) interrupt request (IRQ).
 *
 * This function is the interrupt service routine (ISR) for the FCU IRQ. It delegates the handling
 * of the interrupt to the `fcu_irq_nmi_handler()` function, which is responsible for processing
 * non-maskable interrupt (NMI) events specific to the FCU.
 *
 * @note This function does not take any parameters and does not return any value.
 * @note This function is typically called by the hardware interrupt controller when an FCU IRQ occurs.
 *
 * @return void
 */
void Fcu_Irq_Handler(void);

/**
 * @brief Handles the Non-Maskable Interrupt (NMI) for the FCU (Flight Control Unit).
 *
 * This function is the interrupt service routine (ISR) for the NMI. It calls the
 * `fcu_irq_nmi_handler()` function to process the NMI event. This function is
 * typically invoked by the hardware when an NMI occurs.
 *
 * @note This function does not take any parameters and does not return any value.
 *
 * @return void
 *
 * @see fcu_irq_nmi_handler()
 */
void Fcu_Nmi_Handler(void);

/**
 * @brief Checks the process of FCU (Flight Control Unit) faults and handles timeout conditions.
 *
 * This function iterates through all FCUs to check if any fault has occurred. If a fault is detected,
 * it retrieves the current time and compares it with the fault's timestamp plus a predefined timeout
 * period. If the current time exceeds this threshold, a timeout message is printed indicating the
 * specific FCU and the fault name.
 *
 * @param None
 *
 * @return None
 *
 * @note This function assumes that `fcu_hal.fcu_fault` is an array of structures containing fault
 *       information, and `fcu_get_time()` and `fcu_get_fault_name()` are helper functions to retrieve
 *       the current time and fault name, respectively.
 *
 * @warning Ensure that `NR_FCUS`, `FCU_FAULT_TIMEOUT_MS`, and the `fcu_hal` structure are properly
 *          defined and initialized before calling this function.
 */
void Fcu_CheckProcess(void);
void fcu_sw_fault_set(uint32 falut_index, uint32 enable);
void fcu_fault_raw_info_show(void);
#else
static inline sint32 Fcu_RpmsgProcess(void) {return 0;};
static inline uint32 Fcu_VirtInit(void) {return 0;};
static inline void Fcu_RequestChannel(uint32 HwCode, Fcu_HandlerPtrType Handler, void *Data) {};
static inline void Fcu_FaultInject(uint32 HwCode){};
static inline void Fcu_Irq_Handler(void) {};
static inline void Fcu_Nmi_Handler(void) {};
static inline void Fcu_CheckProcess(void) {};
#endif

#if (CDD_FCU_STL == STD_ON)
void Fcu_Stl_Wrback_Check(uint32 Set_Addr, uint32 Set_Val);
Std_ReturnType Fcu_StlInit(uint32 Base_Addr);
void Fcu_Stl_Timeout(int Is_timeout);
#else
static inline void Fcu_Stl_Timeout(int Is_timeout) {};
#endif

#define FCU_STOP_SEC_CODE
/**
* @violates @ref Fcu_H_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
* MemMap.h
*/
#include "Fcu_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* FCU_H*/
