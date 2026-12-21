/**
*   @file   Diag.h
*   @implements Diag.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Diag - contains the data exported by the watchodg module
*   @details Contains the information that will be exported by the module, as requested by Autosar.
*
*   @addtogroup  Diag
*   @{
*/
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
/*==================================================================================================
==================================================================================================*/

#ifndef DIAG_H
#define DIAG_H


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
* @file           Diag.h
*/
#include "Diag_Cfg.h"
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

#define NSEC_PER_MSEC   1000000UL
#define USEC_PER_NSEC   1000UL
#define MSEC_PER_NSEC   1000000UL
#define DIAG_ERROR(name, mid, eid, _payload)  \
	Diag_ErrorType name = {			\
		.ErrorInfo = {			\
			.u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD, \
			.u8ModuleId = (mid),		\
			.u16ErrorId = (eid),		\
			.u32LastPayload = (_payload),	\
			.Status = DIAG_ERR_STATUS_UNKNOW,\
		}\
	}

#define DIAG_HAPPEN_ERROR(name, _mid, _eid, _payload)  \
	Diag_ErrorType name = {			\
		.ErrorInfo = {			\
			.u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD, \
			.u8ModuleId = (_mid),		\
			.u16ErrorId = (_eid),		\
			.u32LastPayload = (_payload),	\
			.Status = DIAG_ERR_STATUS_HAPPEN,\
		} \
	}

#define DIAG_RESUME_ERROR(name, _mid, _eid, _payload)  \
	Diag_ErrorType name = {			\
		.ErrorInfo = {			\
			.u8DomainId = DIAG_DOMAIN_ID_MCAL_CDD, \
			.u8ModuleId = (_mid),		\
			.u16ErrorId = (_eid),		\
			.u32LastPayload = (_payload),	\
			.Status = DIAG_ERR_STATUS_RESUME,\
		} \
	}
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/* Allocate defined section for DIAG code */
#define DIAG_START_SEC_CODE
/**
* @violates @ref DIAG_H_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
* MemMap.h
*/
#include "Diag_MemMap.h"

/* =============================================== Diag Error Collects ============================================= */
#if (defined SUPPORT_CDD_DRV_DIAG) || (defined SUPPORT_DIAG_FUNCTION)

/**
* @brief   This function initializes the DIAG module.
* @details This function performs software initialization of DIAG
*          driver:
*          - Initializes Diag core data
*          - Initializes rbuffer
*
* @return  void
* @api
*/
void Diag_Init(void);

/**
* @brief   This function register module and error info to DIAG module.
* @details This function performs software initialization of DIAG
*          driver:
*          - Initializes Diag core module and error info
*
* @param[in] pModuleMgtArray Pointer to module desc array.
* @param[in] u32ModuleCount  Number of elements in the module array.
*
* @return        void
*
*/
void Diag_Register(Diag_ModuleMgtType *pModuleMgtArray, uint32 u32ModuleCount);


/**
* @brief   This function collects the errort.
* @details This function collects the error and debounces it.
*
* @param[in] error_info of erro info, Include Module id, error id,
*            error private data.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_SendError(Diag_ErrorType *error);

/**
* @brief   This function returns whether the error needs to be injected.
*
* @param[in] error_info of Module id and Error id.
*
* @return        boolean
* @retval        TRUE is need inject error.
* @retval        FALSE is not need inject error.
*
*/
boolean Diag_ShouldInjection(Diag_ErrorType *error_info);

/**
* @brief   This function sets the number of error injections.
*
* @param[in] u8ModuleId Number of Module id.
* @param[in] u16ErrorId Number of error id.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_SetInjection(uint8 u8ModuleId, uint16 u16ErrorId, sint32 times);

/**
* @brief   This function adds a processing function for the specified error.
*
* @param[in] u8ModuleId Number of Module id.
* @param[in] u16ErrorId Number of error id.
* @param[in] cb of callback.
* @param[in] data of error private data, passed in when calling callback.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_AddErrorCallback(uint8 u8ModuleId, uint16 u16ErrorId, pDiag_CallbackType cb, void *data);


/* ================================ Cycle Function ======================= */

/**
* @brief   This function adds a cycle function for the specified module.
*
* @param[in] u8ModuleId Number of Module id.
* @param[in] cb of callback.
* @param[in] data of error private data, passed in when calling callback.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_AddModuleCycleCallback(uint8 u8ModuleId, pDiag_CallbackType cb, void *data);

/**
* @brief   This function starts the module cycle check.
*
* @return        Error void
*
*/
void Diag_CycleTask(void);
#ifndef PRODUCT_AUTOSAR
int Func_Diag_CycleProcess(void *data);
int Func_Diag_RpmsgProcess(void *data);
#endif

/**
* @brief   This function adds a shutdown function for the specified module.
*
* @param[in] u8ModuleId Number of Module id.
* @param[in] cb of callback.
* @param[in] data of error private data, passed in when calling callback.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_AddModuleShutdownCallback(uint8 u8ModuleId, pDiag_CallbackType cb, void *data);

/**
* @brief   This function starts the module shutdown check.
*
* @return        Error void
*
*/
void Diag_StartShutdownCheck(void);

/* =============================================== Diag attr ============================================= */

/**
* @brief   This function gets the error attribute.
*
* @param[in] u8ModuleId Number of Module id.
* @param[in] u16ErrorId Number of error id.
* @param[in] pAttr Error attribute storage descriptor pointer.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_GetErrorAttr(uint8 u8ModuleId, uint16 u16ErrorId,
                                 Diag_ErrorAttributesType *pAttr);

/**
* @brief   This function sets the error attribute.
*
* @param[in] u8ModuleId Number of Module id.
* @param[in] u16ErrorId Number of error id.
* @param[in] pAttr Error attribute storage descriptor pointer.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_SetErrorAttr(uint8 u8ModuleId, uint16 u16ErrorId,
                                 Diag_ErrorAttributesType *pAttr);

/**
* @brief   This function gets the module attribute.
*
* @param[in] u8ModuleId Number of Module id.
* @param[in] pAttr module attribute storage descriptor pointer.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_GetModuleAttr(uint8 u8ModuleId,
                                 Diag_ModuleMgtType *pAttr);

/**
* @brief   This function gets the module attribute.
*
* @param[in] u8ModuleId Number of Module id.
* @param[in] pAttr module attribute storage descriptor pointer.
*
* @return        Error status
* @retval        E_OK No error was detected during the function execution.
* @retval        E_NOT_OK Development error was detected and the function
*                failed.
*
*/
Std_ReturnType Diag_SetModuleAttr(uint8 u8ModuleId,
                                 Diag_ModuleMgtType *pAttr);

/**
 * @brief Sends an error type to the diagnostic core for processing.
 *
 * This function attempts to send an error type to the diagnostic core. It first checks if there is
 * available space in the free list. If space is available, it removes an error entry from the free list,
 * copies the provided error information into it, and adds it to the appropriate send list based on the
 * error's priority. Finally, it reports the error.
 *
 * @param error_info Pointer to the error information structure that needs to be sent.
 * @return Std_ReturnType Returns E_NOT_OK if the free list is empty, otherwise returns the result of Diag_ReportError().
 *
 * @note This function uses spinlocks to ensure thread safety when accessing shared resources.
 * @note If DIAG_DEBUG is enabled (STD_ON), a debug message will be printed if the free list is empty.
 *
 * @see Diag_ReportError()
 * @see Spinlock_Lock()
 * @see Spinlock_Unlock()
 * @see List_Empty()
 * @see LIST_FOR_EACH_ENTRY_SAFE()
 * @see List_Del()
 * @see List_Add()
 * @see ax_memcpy()
 */
Std_ReturnType Diag_SendErrorType(Diag_ErrorType *error_info);

/**
 * @brief Updates the heartbeat timestamp and enables the heartbeat functionality.
 *
 * This function updates the last heartbeat timestamp in the diagnostic core structure
 * to the current time and enables the heartbeat functionality by setting the
 * `bHeartbeatEnable` flag to `TRUE`.
 *
 * @param data A pointer to the diagnostic heartbeat data structure. This structure
 *             is expected to be of type `struct diag_heartbeat_data`.
 *
 * @note The function assumes that the `data` pointer is valid and points to a properly
 *       initialized `struct diag_heartbeat_data` instance.
 *
 * @warning If the `data` pointer is `NULL` or invalid, the behavior is undefined.
 *
 * @return void
 */
void Diag_UpdateHeartbeat(void *data);
void Diag_StopHeartbeat(void);

/**
* @brief   This function show the module and error info.
*
* @return        Error void
*
*/
void Diag_ShowError(void);

/**
* @brief   This function process the rpmsg message.
*
* @return        Error void
*
*/
void Diag_RpmsgProcess(void);

Diag_ModuleMgtType *Diag_LookupModule(uint8 u8ModuleId);

Diag_ErrorMgtType *Diag_LookupError(uint8 u8ModuleId, uint16 u16ErrorId);


#else
static inline void Diag_Init(void) { return ; }
static inline void Diag_Register(Diag_ModuleMgtType *pModuleMgtArray, uint32 u32ModuleCount) { return ; }
static inline Std_ReturnType Diag_SendError(Diag_ErrorType *error) { return E_OK; }
static inline boolean Diag_ShouldInjection(Diag_ErrorType *error_info) { return FALSE; }
static inline Std_ReturnType Diag_SetInjection(uint8 u8ModuleId, uint16 u16ErrorId, sint32 times) { return E_OK; }
static inline Std_ReturnType Diag_AddErrorCallback(uint8 u8ModuleId, uint16 u16ErrorId, pDiag_CallbackType cb, void *data) { return E_OK; }
static inline Std_ReturnType Diag_AddModuleCycleCallback(uint8 u8ModuleId, pDiag_CallbackType cb, void *data) { return E_OK; }
static inline void Diag_CycleTask(void) { return ; }
#ifndef PRODUCT_AUTOSAR
static inline int Func_Diag_CycleProcess(void *data) { return 0; }
static inline int Func_Diag_RpmsgProcess(void *data) { return 0; }
#endif
static inline Std_ReturnType Diag_AddModuleShutdownCallback(uint8 u8ModuleId, pDiag_CallbackType cb, void *data) { return E_OK; }
static inline void Diag_StartShutdownCheck(void) { return ; }
static inline Std_ReturnType Diag_GetErrorAttr(uint8 u8ModuleId, uint16 u16ErrorId, Diag_ErrorAttributesType *pAttr) { return E_OK; }
static inline Std_ReturnType Diag_SetErrorAttr(uint8 u8ModuleId, uint16 u16ErrorId, Diag_ErrorAttributesType *pAttr) { return E_OK; }
static inline Std_ReturnType Diag_GetModuleAttr(uint8 u8ModuleId, Diag_ModuleMgtType *pAttr) { return E_OK; }
static inline Std_ReturnType Diag_SetModuleAttr(uint8 u8ModuleId, Diag_ModuleMgtType *pAttr) { return E_OK; }
static inline Std_ReturnType Diag_SendErrorType(Diag_ErrorType *error_info) { return E_OK; }
static inline void Diag_UpdateHeartbeat(void *data) { return ; }
static inline void Diag_StopHeartbeat(void) { return ; }
static inline void Diag_ShowError(void) { return ; }
static inline void Diag_RpmsgProcess(void) { return ; }
static inline Diag_ModuleMgtType *Diag_LookupModule(uint8 u8ModuleId) { return NULL_PTR; }
static inline Diag_ErrorMgtType *Diag_LookupError(uint8 u8ModuleId, uint16 u16ErrorId) { return NULL_PTR; }
#endif
#define DIAG_STOP_SEC_CODE
/**
* @violates @ref DIAG_H_REF_2 Violates MISRA 2004 Required Rule 19.15, Repeated include file
* MemMap.h
*/
#include "Diag_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* Diag_H*/
