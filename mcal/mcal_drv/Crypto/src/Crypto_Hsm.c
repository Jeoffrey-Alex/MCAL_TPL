/**
*   @file    Crypto_Hsm.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Crypto - Separation source layer of high-low level drivers.
*   @details Source interface between common and low level driver.
*
*   @addtogroup CRYPTO
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Crypto
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2025 Axera Semiconductor, Inc.
*       Copyright 2019-2025 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Crypto_hsm_c_REF_1
* Violates MISRA 2004 Required Rule 1.4,
* The compiler/linker shall be checked to ensure that 31 character significance
* and case sensitivity are supported for external identifiers.
*
* @section Crypto_hsm_c_REF_2
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters. All compilers used support more than 31 chars for
* identifiers.
*
* @section Crypto_hsm_c_REF_3
* Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
* of a header file being included more than once. This comes from the order of includes in the .c file
* and from include dependencies. As a safe approach, any file must include all its dependencies.
* Header files are already protected against double inclusions. The inclusion of Crypto_MemMap.h is as
* per AUTOSAR requirement [SWS_MemMap_00003].
*
* @section Crypto_hsm_c_REF_4
* Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives.
* This violation is not fixed since the inclusion of MemMap.h is as per Autosar requirement MEMMAP003.
*
* @section Crypto_hsm_c_REF_5
* Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer
* arithmetic but used due to the code complexity.
*
* @section Crypto_hsm_c_REF_6
* Violates MISRA 2004 Required Rule 1.2, place reliance on undefined or unspecified behaviour
* This is used for the code complexity.
*
* @section Crypto_hsm_c_REF_7
* Violates MISRA 2004 Advisory Rule 16.7, Pointers passed to the function should be pointing
* to const if the pointed memory is not modified within the function. This rule is violated
* because of API is defined in this way.
*
* @section Crypto_hsm_c_REF_8
* Violates MISRA 2004 Required Rule 14.7, Return statement before end of function.
* The return statement are used to simplify the code structure and easier readability.
*
* @section Crypto_hsm_c_REF_9
* Violates MISRA 2004 Advisory Rule 12.6, boolean expression required for operator: '!'
* This violation because of it is not effectively boolean.
*
* @section Crypto_hsm_c_REF_10
* Violates MISRA 2004 Required Rule 11.5, A cast shall not be performed that removes any const and
* volatile qualification from the type address by a pointer
* This is done intentionally since it's the only reasonable way how to perform an interlock write
* needed for the flash prefetch buffer invalidation.
*
* @section Crypto_hsm_c_REF_11
* Violates MISRA 2004 Advisory Rule 11.4, Cast from pointer to pointer.
* This is used for the Speed optimization of the memory access.
*
* @section Crypto_hsm_c_REF_12
* Violates MISRA 2004 Required Rule 11.1, cast from unsigned int to pointer. This macro compute the
* address of any register by using the hardware ofsset of the controller. The address calculated as an
* unsigned int is passed to a amcro for initializing the pointer with that address.
*
* @section Crypto_hsm_c_REF_13
* Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed between a pointer type and
* an integral type.
* The cast is used to access memory mapped registers.
*
* @section Crypto_hsm_c_REF_14
* Violates MISRA 2004 Required Rule 8.10, all declarations and definitions of objects or functions
* at file scope shall have internal linkage unless external linkage is required.
*
* @section Crypto_hsm_c_REF_15
* Violates MISRA 2004 Required Rule 8.7, could define variable at block scope.
*/
/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

#include "Crypto_Cfg.h"
#include "Crypto.h"
#include "Crypto_Hsm.h"
#include "Crypto_HsmHost.h"
#include "Crypto_Private.h"
#include "Crypto_Types.h"
#include "StdRegMacros.h"
#include "CryIf_Cbk.h"
#include "SchM_Crypto.h"
#include "McalLib.h"
#if (CRYPTO_CDD_DRV_FW_SUPPORT == STD_ON)
#include "Firewall.h"
#endif
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define CRYPTO_VENDOR_ID_HSM_C                    212
/**
* @violates @ref Crypto_hsm_c_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.
*
* @violates @ref Crypto_hsm_c_REF_2 Violates MISRA 2004 Required Rule 5.1 Identifiers (internal and external).
*/
#define CRYPTO_AR_RELEASE_MAJOR_VERSION_HSM_C     4
/**
* @violates @ref Crypto_hsm_c_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.
*
* @violates @ref Crypto_hsm_c_REF_2 Violates MISRA 2004 Required Rule 5.1 Identifiers (internal and external).
*/
#define CRYPTO_AR_RELEASE_MINOR_VERSION_HSM_C     4
/**
* @violates @ref Crypto_hsm_c_REF_1 Violates MISRA 2004 Required Rule 1.4 The compiler/linker shall be checked.
*
* @violates @ref Crypto_hsm_c_REF_2 Violates MISRA 2004 Required Rule 5.1 Identifiers (internal and external).
*/
#define CRYPTO_AR_RELEASE_REVISION_VERSION_HSM_C  0
#define CRYPTO_SW_MAJOR_VERSION_HSM_C             1
#define CRYPTO_SW_MINOR_VERSION_HSM_C             0
#define CRYPTO_SW_PATCH_VERSION_HSM_C             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if Crypto Hsm source file and Crypto Cfg header file are of the same vendor */
#if (CRYPTO_VENDOR_ID_HSM_C != CRYPTO_VENDOR_ID_CFG )
#error "Crypt_Hsm.c and Crypto_Cfg.h have different vendor ids"
#endif

/* Check if Crypto Hsm source file and Crypto Cfg header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_HSM_C != CRYPTO_AR_RELEASE_MAJOR_VERSION_CFG ) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_HSM_C != CRYPTO_AR_RELEASE_MINOR_VERSION_CFG) || \
     (CRYPTO_AR_RELEASE_REVISION_VERSION_HSM_C != CRYPTO_AR_RELEASE_REVISION_VERSION_CFG) \
    )
#error "AutoSar Version Numbers of Crypto_Hsm.c and Crypto_Cfg.h are different"
#endif

/* Check if Crypto Hsm source file and Crypto Cfg header file are of the same Software version */
#if ((CRYPTO_SW_MAJOR_VERSION_HSM_C != CRYPTO_SW_MAJOR_VERSION_CFG) || \
     (CRYPTO_SW_MINOR_VERSION_HSM_C != CRYPTO_SW_MINOR_VERSION_CFG) || \
     (CRYPTO_SW_PATCH_VERSION_HSM_C != CRYPTO_SW_PATCH_VERSION_CFG) \
    )
#error "Software Version Numbers of Crypto_Hsm.c and Crypto_Cfg.h are different"
#endif



/* Check if Crypto Hsm source file and Crypto header file are of the same vendor */
#if (CRYPTO_VENDOR_ID_HSM_C != CRYPTO_VENDOR_ID)
#error "Crypt_Hsm.c and Crypto.h have different vendor ids"
#endif

/* Check if Crypto Hsm source file and Crypto header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_HSM_C != CRYPTO_AR_RELEASE_MAJOR_VERSION ) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_HSM_C != CRYPTO_AR_RELEASE_MINOR_VERSION) || \
     (CRYPTO_AR_RELEASE_REVISION_VERSION_HSM_C != CRYPTO_AR_RELEASE_REVISION_VERSION) \
    )
#error "AutoSar Version Numbers of Crypto_Hsm.c and Crypto.h are different"
#endif

/* Check if Crypto Hsm source file and Crypto header file are of the same Software version */
#if ((CRYPTO_SW_MAJOR_VERSION_HSM_C != CRYPTO_SW_MAJOR_VERSION) || \
     (CRYPTO_SW_MINOR_VERSION_HSM_C != CRYPTO_SW_MINOR_VERSION) || \
     (CRYPTO_SW_PATCH_VERSION_HSM_C != CRYPTO_SW_PATCH_VERSION) \
    )
#error "Software Version Numbers of Crypto_Hsm.c and Crypto.h are different"
#endif

/* Check if Crypto Hsm source file and Crypto Hsm header file are of the same vendor */
#if (CRYPTO_VENDOR_ID_HSM_C != CRYPTO_VENDOR_ID_HSM_H )
#error "Crypt_Hsm.c and Crypto_Hsm.h have different vendor ids"
#endif

/* Check if source file and CRYPTO header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_HSM_C != CRYPTO_AR_RELEASE_MAJOR_VERSION_HSM_H ) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_HSM_C !=  CRYPTO_AR_RELEASE_MINOR_VERSION_HSM_H) || \
     (CRYPTO_AR_RELEASE_REVISION_VERSION_HSM_C != CRYPTO_AR_RELEASE_REVISION_VERSION_HSM_H) \
    )
#error "AutoSar Version Numbers of Crypto_Hsm.c and Crypto_Hsm.h are different"
#endif

/* Check if source file and CRYPTO header file are of the same Software version */
#if ((CRYPTO_SW_MAJOR_VERSION_HSM_C != CRYPTO_SW_MAJOR_VERSION_HSM_H) || \
     (CRYPTO_SW_MINOR_VERSION_HSM_C != CRYPTO_SW_MINOR_VERSION_HSM_H) || \
     (CRYPTO_SW_PATCH_VERSION_HSM_C != CRYPTO_SW_PATCH_VERSION_HSM_H) \
    )
#error "Software Version Numbers of Crypto_Hsm.c and Crypto_Hsm.h are different"
#endif

/* Check if Crypto Hsm source file and Crypto_Private header file are of the same vendor */
#if (CRYPTO_VENDOR_ID_HSM_C != CRYPTO_VENDOR_ID_PRIVATE )
#error "Crypt_Hsm.c and Crypto_Private.h have different vendor ids"
#endif

/* Check if source file and Crypto_Private header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_HSM_C    != CRYPTO_AR_RELEASE_MAJOR_VERSION_PRIVATE) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_HSM_C    != CRYPTO_AR_RELEASE_MINOR_VERSION_PRIVATE) || \
     (CRYPTO_AR_RELEASE_REVISION_VERSION_HSM_C != CRYPTO_AR_RELEASE_REVISION_VERSION_PRIVATE)\
    )
#error "AutoSar Version Numbers of Crypto_Hsm.c and Crypto_Private.h are different"
#endif

/* Check if source file and Crypto_Private header file are of the same Software version */
#if ((CRYPTO_SW_MAJOR_VERSION_HSM_C != CRYPTO_SW_MAJOR_VERSION_PRIVATE) || \
     (CRYPTO_SW_MINOR_VERSION_HSM_C != CRYPTO_SW_MINOR_VERSION_PRIVATE) || \
     (CRYPTO_SW_PATCH_VERSION_HSM_C != CRYPTO_SW_PATCH_VERSION_PRIVATE)    \
    )
#error "Software Version Numbers of Crypto_Hsm.c and Crypto_Private.h are different"
#endif

/* Check if Crypto Hsm source file and Crypto_Types header file are of the same vendor */
#if (CRYPTO_VENDOR_ID_HSM_C != CRYPTO_VENDOR_ID_TYPES )
#error "Crypt_Hsm.c and Crypto_Types.h have different vendor ids"
#endif

/* Check if source file and Crypto_Types header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_HSM_C    != CRYPTO_AR_RELEASE_MAJOR_VERSION_TYPES) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_HSM_C    != CRYPTO_AR_RELEASE_MINOR_VERSION_TYPES) || \
     (CRYPTO_AR_RELEASE_REVISION_VERSION_HSM_C != CRYPTO_AR_RELEASE_REVISION_VERSION_TYPES)\
    )
#error "AutoSar Version Numbers of Crypto_Hsm.c and Crypto_Types.h are different"
#endif

/* Check if source file and Crypto_Types header file are of the same Software version */
#if ((CRYPTO_SW_MAJOR_VERSION_HSM_C != CRYPTO_SW_MAJOR_VERSION_TYPES) || \
     (CRYPTO_SW_MINOR_VERSION_HSM_C != CRYPTO_SW_MINOR_VERSION_TYPES) || \
     (CRYPTO_SW_PATCH_VERSION_HSM_C != CRYPTO_SW_PATCH_VERSION_TYPES)    \
    )
#error "Software Version Numbers of Crypto_Hsm.c and Crypto_Types.h are different"
#endif

#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
 /* Check if Crypto Hsm source file and Mcal header file are of the same AutoSar version */
 #if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_HSM_C != STDREGMACROS_AR_RELEASE_MAJOR_VERSION) || \
      (CRYPTO_AR_RELEASE_MINOR_VERSION_HSM_C != STDREGMACROS_AR_RELEASE_MINOR_VERSION) \
     )
 #error "AutoSar Version Numbers of Crypto_Hsm.c and StdRegMacros.h are different"
 #endif
#endif

#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
/* Check if Crypto_Hsm source file and CryIf Callback header file are of the same Autosar version */
#if ((CRYPTO_AR_RELEASE_MAJOR_VERSION_HSM_C != CRYIF_CBK_AR_RELEASE_MAJOR_VERSION) || \
     (CRYPTO_AR_RELEASE_MINOR_VERSION_HSM_C != CRYIF_CBK_AR_RELEASE_MINOR_VERSION)\
    )
#error "AutoSar Version Numbers of Crypto_Hsm.c and CryIf_Cbk.h are different"
#endif
#endif /*DISABLE_MCAL_INTERMODULE_ASR_CHECK*/
/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/
/* Value used to mark the end of a job queue */
#define CRYPTO_JOB_QUEUE_NONE_U32               ((uint32)0xFFFFFFFFU)
#define RTK_SHADOW_REG_ADDR                     0x6c0094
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

#define CRYPTO_START_SEC_VAR_NO_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_hsm_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_hsm_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

/* Variable storing the pointer to the job that is currently processing */
static Crypto_JobType* Crypto_pJobInProgress = NULL_PTR;
static uint64 Crypto_au64KeyAssetPolicy[CRYPTO_NUMBER_OF_KEY_ELEMENTS];

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

#define CRYPTO_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/**
* @violates @ref Crypto_hsm_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_hsm_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

#define CRYPTO_START_SEC_CODE
/**
* @violates @ref Crypto_hsm_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_hsm_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

#if (CRYPTO_CDD_DRV_FW_SUPPORT == STD_ON)
static void Crypto_Hsm_SecureBuffer_FirewallInit(void);
#endif

/**
* @brief           Initialize the CDO job queues
* @details         Each CDO has 2 queues, one with free elements, the second containing jobs sorted by priority.
*                  For each of the CDO queues, only the first element (head) is stored, as each queue element has a reference to the next one.
*                  This function initializes the queues heads and chains the elements in the free jobs queues
*
* @param[in]       void
* @returns         void
*
* @api
*
* @pre
*
*/
static void Crypto_Util_InitJobQueues(void);

/**
* @brief           Adds a job in the jobs queue
* @details         Adds a job in the jobs queue, if at least one element is found in the queue of free jobs. The job is inserted in the queue
*                  based on its priority
*
* @param[in]       u32ObjectIdx: identifier of the Crypto Driver Object to be used for queuing the job
* @param[in]       pJob:        pointer to the job to be queued
* @returns         boolean
*                   TRUE  - job has been queued
*                   FALSE - job could not be queued
*
* @api
*
* @pre
*
*/
static boolean Crypto_Util_QueueJob(uint32 u32ObjectIdx, const Crypto_JobType* pJob);

/**
* @brief           Dequeues the first job in the queue
* @details         Removes the first queued job (head) and adds it in the queue of free jobs
*
* @param[in]       u32ObjectIdIdx: identifier of the Crypto Driver Object to be used for dequeuing the job
* @returns         void
*
* @api
*
* @pre            Assumes that at least one element exists in the queued jobs
*
*/
static void Crypto_Util_DequeueHeadJob(uint32 u32ObjectIdIdx);

/**
* @brief           Dequeues from the list of queued jobs the first found job with the given jobId
* @details         Searches the queued jobs for a job with a given jobId and if found, removes it
*
* @param[in]       u32ObjectIdIdx: identifier of the Crypto Driver Object to be used for dequeuing the job
* @param[in]       pJobInfo:       pointer to jobInfo structure containing the jobId to search for
* @returns         Std_ReturnType
*
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Util_DequeueJob(uint32 u32ObjectIdIdx, const Crypto_JobInfoType* pJobInfo);


/**
* @brief           Fills the hash descriptor
* @details         Configures the hash descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: incorrect lengths
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_Hash (const Crypto_JobType* pJob);

#if (CRYPTO_KEYS_EXIST == 1U)

/**
* @brief           Fills the HMAC generate descriptor
* @details         Configures the HSM HMac generate descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: keyId not existent, IV(if needed)
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_HMacGenerate (const Crypto_JobType* pJob);

/**
* @brief           Fills the HMAC verify descriptor
* @details         Configures the HSM HMac verify descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: keyId not existent, IV(if needed)
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_HMacVerify(const Crypto_JobType* pJob);

/**
* @brief           Fills the CMAC generate descriptor
* @details         Configures the HSM CMac generate descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: keyId not existent, IV(if needed)
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_CMacGenerate (const Crypto_JobType* pJob);

/**
* @brief           Fills the CMAC verify descriptor
* @details         Configures the HSM CMac verify descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: keyId not existent, IV(if needed)
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_CMacVerify(const Crypto_JobType* pJob);

/**
* @brief           Fills the encrypt descriptor
* @details         Configures the encrypt descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: incorrect lengths
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_Encrypt(const Crypto_JobType* pJob, boolean bIsEncrypt);

/**
* @brief           Fills the AEAD encrypt descriptor
* @details         Configures the AEAD encrypt descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: keyId not existent
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_AeadEncrypt(const Crypto_JobType* pJob );

/**
* @brief           Fills the AEAD decrypt descriptor
* @details         Configures the AEAD decrypt descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: keyId not existent
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_AeadDecrypt (const Crypto_JobType* pJob );

/**
* @brief           Fills the signature verify descriptor
* @details         Configures the hash descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: incorrect lengths
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_SignatureVerify (const Crypto_JobType* pJob );

/**
* @brief           Fills the signature generate descriptor
* @details         Configures the hash descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: incorrect lengths
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_SignatureGenerate (const Crypto_JobType* pJob );
#endif /*CRYPTO_KEYS_EXIST == 1 */

/**
* @brief           Fills the random descriptor
* @details         Configures the random descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: incorrect lengths
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_Random (const Crypto_JobType* pJob );
/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
// PRQA S 2016, 311, 2877 EOF
#if (CRYPTO_CDD_DRV_FW_SUPPORT == STD_ON)
/**
* @brief           Initialize Firewall-1 protection for Crypto_Hsm_SecureBuffer
* @details         Configures Firewall-1 region 0 to restrict access to Crypto_Hsm_SecureBuffer,
*                  allowing only the CE (HSM) master to read/write. This is called early in
*                  Crypto initialization so that the buffer is protected before any key operations.
*
* @returns         void
*/
static void Crypto_Hsm_SecureBuffer_FirewallInit(void)
{
    uint64 u64PhyStart;
    uint64 u64PhyEnd;

    u64PhyStart = Mcal_Virt2PhyAddr((uint32)Crypto_Hsm_SecureBuffer);
    u64PhyEnd = u64PhyStart + (uint64)sizeof(Crypto_Hsm_SecureBuffer) - 1ULL;

    const Firewall_Region_ConfigType firewallRegionConfig = {
        .u32FirewallIndex = FIREWALL_1,
        .u32RegionIndex = 3U,
        .u32RegionStart4KB = (uint32)(u64PhyStart >> 12U), /* Convert byte address to 4KB region index */
        .u32RegionEnd4KB = (uint32)(u64PhyEnd >> 12U), /* Convert byte address to 4KB region index */
        .u32RegionPermittedMaster = (uint32)(1u << FIREWALL_MASTER_ID_SAFETY_CE),
        .u32RegionMasterWriteControl = (uint32)(1u << FIREWALL_MASTER_ID_SAFETY_CE),
        .u32RegionIgnoreMasterProt = (uint32)(1u << FIREWALL_MASTER_ID_SAFETY_CE),
    };
    const Firewall_ConfigType firewallConfig = {
        .pRegionConfig = &firewallRegionConfig,
        .u8NoOfRegion = 1U,
        .pCallback = NULL_PTR,
    };

    Firewall_Init(&firewallConfig);
    Firewall_Enable(&firewallConfig);
}
#endif
/**
* @brief           Memcopy function
* @details         Memcopy function
*
* @param[in]       pSource - address of the source
* @param[in]       pDest - address of the destination
* @param[in]       u32Size - size to be copied
* @param[inout]    none
* @param[out]      none
* @returns         void
*
* @api
*
* @pre
*
*/
Std_ReturnType Crypto_Memcpy (const uint8* pSource, uint8* pDest, uint32 u32Size)
{
    Std_ReturnType eOutResponse = (Std_ReturnType)E_NOT_OK;
    /* Normally should never be null pointer, but double check */
    if ( ( NULL_PTR != pSource ) && ( NULL_PTR != pDest ) )
    {
        while ( 0U < u32Size )
        {
            u32Size--;
            *pDest = *pSource;
            /*@violates @ref Crypto_KeyManagement_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
            pDest++;
            /*@violates @ref Crypto_KeyManagement_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
            pSource++;
        }
        eOutResponse = (Std_ReturnType)E_OK;
    }

    return eOutResponse;
}

/**
* @brief           Check command is completed or not
* @details         Check command is completed or not
*/
static boolean Crypto_Hsm_CommandIsCompleted(void)
{
    if (FALSE == Crypto_Hsm_Host_IsBusy())
    {
        return TRUE;
    }
    return FALSE;
}

/**
* @brief           Verifies the response received from HSM
* @details         Verifies the response received from HSM and sets the corresponding response for CRYPTO driver
*
* @param[in]       u8Message: response received from HSM
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: request succesful
*                   E_NOT_OK: request unsuccesful
*                   CRYPTO_E_KEY_SIZE_MISMATCH - a key element has the wrong size
*                   CRYPTO_E_KEY_NOT_AVAILABLE - key not available
*                   CRYPTO_E_KEY_NOT_VALID - invalid key
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_VerifyHsmResponse(uint8 u8Message)
{
    Hsm_StatusType eStatus = (Hsm_StatusType) u8Message;
    Std_ReturnType RetVal = (Std_ReturnType)E_NOT_OK;

    switch (eStatus)
    {
        /* HSM command successfully executed with no error. */
        case HSM_HOST_E_OK:
        {
            RetVal = (Std_ReturnType)E_OK;
        } break;
        case HSM_HOST_E_INVALID_KEY_SIZE:
        {
            RetVal = (Std_ReturnType)CRYPTO_E_KEY_SIZE_MISMATCH;
        } break;
        case HSM_HOST_E_INVALID_LOCATION:
        case HSM_HOST_E_ASSET_CHECKSUM:
        {
            RetVal = (Std_ReturnType)CRYPTO_E_KEY_NOT_AVAILABLE;
        } break;
        case HSM_HOST_E_INVAILID_ASSET:
        {
            RetVal = (Std_ReturnType)CRYPTO_E_KEY_NOT_VALID;
        } break;
        default:
        {
            /* Should not get here */
            RetVal = (Std_ReturnType)E_NOT_OK;
        } break;
    }

    return RetVal;
}

/**
* @brief           Initialize the CDO job queues
* @details         Each CDO has 2 queues, one with free elements, the second containing jobs sorted by priority.
*                  For each of the CDO queues, only the first element (head) is stored, as each queue element has a reference to the next one.
*                  This function initializes the queues heads and chains the elements in the free jobs queues
*
* @param[in]       void
* @returns         void
*
* @api
*
* @pre
*
*/
static void Crypto_Util_InitJobQueues(void)
{
    uint32 u32ObjectIdIdx;
    uint32 u32IdxQueueElement;

    SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    for ( u32ObjectIdIdx = 0U; u32ObjectIdIdx < (uint32)CRYPTO_NUMBER_OF_DRIVER_OBJECTS; u32ObjectIdIdx++ ) // PRQA S 2877
    {
        /* Initialize the head of queued jobs stating that no job is queued */
        Crypto_aObjectList[u32ObjectIdIdx]->u32HeadOfQueuedJobs = CRYPTO_JOB_QUEUE_NONE_U32;

        if(0U == Crypto_aObjectList[u32ObjectIdIdx]->u32CryptoQueueSize)
        {
            /* If CDO queue size is zero, mark the queue of free jobs as being empty. */
            Crypto_aObjectList[u32ObjectIdIdx]->u32HeadOfFreeJobs = CRYPTO_JOB_QUEUE_NONE_U32;
        }
        else
        {
            /* Initialize the CDO queue of free jobs by chaining all queue job elements */
            Crypto_aObjectList[u32ObjectIdIdx]->u32HeadOfFreeJobs = 0U;
            for (u32IdxQueueElement = 0U; u32IdxQueueElement < (Crypto_aObjectList[u32ObjectIdIdx]->u32CryptoQueueSize - 1U); u32IdxQueueElement++)
            {
                /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
                Crypto_aObjectList[u32ObjectIdIdx]->pQueuedJobs[u32IdxQueueElement].u32Next = u32IdxQueueElement + 1U;
            }
            /* Mark the last in the queue as pointing to no other next queue element */
            /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
            Crypto_aObjectList[u32ObjectIdIdx]->pQueuedJobs[u32IdxQueueElement].u32Next = CRYPTO_JOB_QUEUE_NONE_U32;
        }
    }
    SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
}

/**
* @brief           Adds a job in the jobs queue
* @details         Each CDO has 2 queues, one with free elements, the second containing jobs sorted by priority.
*                  For each of the CDO queues, only the first element (head) is stored, as each queue element has a reference to the next one.
*                  This function initializes the queues heads and chains the elements in the free jobs queues
*
* @param[in]       u32ObjectIdx: identifier of the Crypto Driver Object to be used for queuing the job
* @param[in]       pJob:        pointer to the job to be queued
* @returns         boolean
*                   TRUE  - job has been queued
*                   FALSE - job could not be queued
*
* @api
*
* @pre
*
*/
static boolean Crypto_Util_QueueJob(uint32 u32ObjectIdx, const Crypto_JobType* pJob)
{
    uint32* pQueueSearch = &(Crypto_aObjectList[u32ObjectIdx]->u32HeadOfQueuedJobs);
    boolean bJobQueued   = (boolean)FALSE;
    boolean bJobDuplicated   = (boolean)FALSE;
    const Crypto_JobType* pJobDuplicated;
    uint32 u32IdxQueueElementJob;
    uint32 u32TempIdxQueueElement;

    SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    /* Check if there is at least one element in the free jobs queue */
    if (CRYPTO_JOB_QUEUE_NONE_U32 != Crypto_aObjectList[u32ObjectIdx]->u32HeadOfFreeJobs)
    {
        /*If there is a job has same id with new job, dequeues this job*/
        while (((boolean)FALSE == bJobDuplicated) && (CRYPTO_JOB_QUEUE_NONE_U32 != *pQueueSearch))
        {
            /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
            if (pJob->jobInfo->jobId == Crypto_aObjectList[u32ObjectIdx]->pQueuedJobs[*pQueueSearch].pJob->jobInfo->jobId)
            {
               /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
                pJobDuplicated = Crypto_aObjectList[u32ObjectIdx]->pQueuedJobs[*pQueueSearch].pJob;
                (void)Crypto_Util_DequeueJob(u32ObjectIdx,pJobDuplicated->jobInfo);
                bJobDuplicated = (boolean)TRUE;
            }
            /* Advance to the next element in the queue */
            /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
            pQueueSearch = &(Crypto_aObjectList[u32ObjectIdx]->pQueuedJobs[*pQueueSearch].u32Next);
        }
        pQueueSearch = &(Crypto_aObjectList[u32ObjectIdx]->u32HeadOfQueuedJobs);
        /* Take the first element from the queue of free jobs */
        u32IdxQueueElementJob = Crypto_aObjectList[u32ObjectIdx]->u32HeadOfFreeJobs;
        /* Set new value for head of free jobs queue as the next element in the queue */
        /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
        Crypto_aObjectList[u32ObjectIdx]->u32HeadOfFreeJobs = Crypto_aObjectList[u32ObjectIdx]->pQueuedJobs[u32IdxQueueElementJob].u32Next;
        /* Put the element taken from free jobs queue in the job queue, in the right position based on priority */
        while (((boolean)FALSE == bJobQueued) && (CRYPTO_JOB_QUEUE_NONE_U32 != *pQueueSearch))
        {
            /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
            if (pJob->jobInfo->jobPriority > Crypto_aObjectList[u32ObjectIdx]->pQueuedJobs[*pQueueSearch].pJob->jobInfo->jobPriority)
            {
                /* Save address of list element we are inserting the new job in front of */
                u32TempIdxQueueElement = *pQueueSearch;
                /* Need to insert the element here */
                *pQueueSearch = u32IdxQueueElementJob;
                /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
                Crypto_aObjectList[u32ObjectIdx]->pQueuedJobs[u32IdxQueueElementJob].u32Next = u32TempIdxQueueElement;
                /* Mark the job as queued */
                bJobQueued = (boolean)TRUE;
            }
            /* Advance to the next element in the queue */
           /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
            pQueueSearch = &(Crypto_aObjectList[u32ObjectIdx]->pQueuedJobs[*pQueueSearch].u32Next);
        }
        /* If we looped through all elements containing queued jobs and did not find a place where to put the new element, add it at the end */
        if ((boolean)FALSE == bJobQueued)
        {
            *pQueueSearch = u32IdxQueueElementJob;
            /* Mark the new added queue element as being the last one in the queue */
            /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
            Crypto_aObjectList[u32ObjectIdx]->pQueuedJobs[u32IdxQueueElementJob].u32Next = CRYPTO_JOB_QUEUE_NONE_U32;
        }
        /* Copy the job into the free queue element found */
        /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
        Crypto_aObjectList[u32ObjectIdx]->pQueuedJobs[u32IdxQueueElementJob].pJob = pJob;
        /* Mark the job as queued */
        bJobQueued = (boolean)TRUE;
    }
    SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    return bJobQueued;
}

/**
* @brief           Dequeues the first job in the queue
* @details         Removes the first queued job (head) and adds it in the queue of free jobs
*
* @param[in]       u32ObjectIdIdx: identifier of the Crypto Driver Object to be used for dequeuing the job
* @returns         void
*
* @api
*
* @pre            Assumes that at least one element exists in the queued jobs
*
*/
static void Crypto_Util_DequeueHeadJob(uint32 u32ObjectIdIdx)
{
    uint32 u32HeadOfQueuedJobs;
    uint32 u32HeadOfFreeJobs;

    SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
    u32HeadOfQueuedJobs = Crypto_aObjectList[u32ObjectIdIdx]->u32HeadOfQueuedJobs;
    u32HeadOfFreeJobs   = Crypto_aObjectList[u32ObjectIdIdx]->u32HeadOfFreeJobs;

    /* Move head of queued jobs to the next element in the queue */
    /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
    Crypto_aObjectList[u32ObjectIdIdx]->u32HeadOfQueuedJobs = Crypto_aObjectList[u32ObjectIdIdx]->pQueuedJobs[u32HeadOfQueuedJobs].u32Next;

    /* Add the removed head of queued jobs as being the head of queue of free jobs */
    Crypto_aObjectList[u32ObjectIdIdx]->u32HeadOfFreeJobs                        = u32HeadOfQueuedJobs;
    /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
    Crypto_aObjectList[u32ObjectIdIdx]->pQueuedJobs[u32HeadOfQueuedJobs].u32Next = u32HeadOfFreeJobs;
    SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
}

/**
* @brief           Dequeues from the list of queued jobs the first found job with the given jobId
* @details         Searches the queued jobs for a job with a given jobId and if found, removes it
*
* @param[in]       u32ObjectIdIdx: identifier of the Crypto Driver Object to be used for dequeuing the job
* @param[in]       pJobInfo:       pointer to jobInfo structure containing the jobId to search for
* @returns         Std_ReturnType
*
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Util_DequeueJob(uint32 u32ObjectIdIdx, const Crypto_JobInfoType* pJobInfo
)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_NOT_OK;
    uint32* pQueueSearch;
    uint32 u32TempIdxQueueElement1;
    uint32 u32TempIdxQueueElement2;

    SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    /* Check if there is at least one element in the list of queued jobs */
    if (CRYPTO_JOB_QUEUE_NONE_U32 != Crypto_aObjectList[u32ObjectIdIdx]->u32HeadOfQueuedJobs)
    {
        pQueueSearch = &(Crypto_aObjectList[u32ObjectIdIdx]->u32HeadOfQueuedJobs);
        /* Loop through entire list of queued jobs */
        while (CRYPTO_JOB_QUEUE_NONE_U32 != *pQueueSearch)
        {
            /* Check if the current looped job from the list of queued jobs has same jobId with the one received as parameter */
            /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
            if (pJobInfo->jobId == Crypto_aObjectList[u32ObjectIdIdx]->pQueuedJobs[*pQueueSearch].pJob->jobInfo->jobId)
            {

                /* Store temporary the value of the address of the element in array Crypto_aObjectList[u32ObjectIdIdx]->pQueuedJobs[] pointed by pQueueSearch */
                u32TempIdxQueueElement1 = *pQueueSearch;

                /* Found a job matching the same jobId. Remove it from the list of queued jobs */
                /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
                *pQueueSearch = Crypto_aObjectList[u32ObjectIdIdx]->pQueuedJobs[*pQueueSearch].u32Next;

                /* Add the removed element in in the list of free jobs */
                u32TempIdxQueueElement2 = Crypto_aObjectList[u32ObjectIdIdx]->u32HeadOfFreeJobs;
                Crypto_aObjectList[u32ObjectIdIdx]->u32HeadOfFreeJobs = u32TempIdxQueueElement1;
                /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
                Crypto_aObjectList[u32ObjectIdIdx]->pQueuedJobs[u32TempIdxQueueElement1].u32Next = u32TempIdxQueueElement2;

                RetVal = (Std_ReturnType)E_OK;
                break;
            }
            /* Advance to the next element in the list of queued jobs, searching for the job to dequeue */
            /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
            pQueueSearch = &(Crypto_aObjectList[u32ObjectIdIdx]->pQueuedJobs[*pQueueSearch].u32Next);
        }
    }
    SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();

    return RetVal;
}

/**
* @brief           Fills the verifyPtr for MAC verification jobs
* @details         Fills the verifyPtr (E_OK or E_NOT_OK) for MAC verification jobs. This function is needed because the HSM descriptors do not provide such field (verifyPtr).
*
* @param[in]       eResponse: Response received from HSM
* @param[inout]    none
* @param[out]      none
* @returns         void
* @api
*
* @pre
*
*/
static void Crypto_Hsm_FillVerifyPtr(Crypto_JobType* pJob, Std_ReturnType eResponse )
{
    Crypto_ServiceInfoType eCryptoService = pJob->jobPrimitiveInfo->primitiveInfo->service;
    if (
        ( MAC_VERIFY   == eCryptoService ) || \
        ( AEAD_DECRYPT == eCryptoService ) || \
        ( SIGNATURE_VERIFY == eCryptoService )
       )
    {
        if ( (Std_ReturnType)E_OK == eResponse )
        {
            *(pJob->jobPrimitiveInputOutput.verifyPtr) = CRYPTO_E_VER_OK;
        }
        else
        {
            *(pJob->jobPrimitiveInputOutput.verifyPtr) = CRYPTO_E_VER_NOT_OK;
        }
    }
}
/**
* @brief           Sends a command to HSM Host
* @details         Sends a command to HSM Host
*
* @param[in]       u32ObjectId - Object ID of the CRYPTO driver
* @param[in]       pJob - Job that will be processed
* @param[inout]    none
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: request succesful
*                   E_NOT_OK: request unsuccesful
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_ProcessOperation(Crypto_JobType* pJob)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_NOT_OK;
    boolean bHsmIsBusy = Crypto_Hsm_Host_IsBusy();
    boolean bCommandReserved = (boolean)FALSE;

    /* If a free channel is found */
    SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    if(((boolean)FALSE == Crypto_Hsm_bCommandInProgress) && ((boolean)FALSE == bHsmIsBusy))
    {
        Crypto_Hsm_bAsyncCommandSubmitted = (boolean)FALSE;
        /* Copy the pointer to the job into Crypto_pJobInProgress, as the job can be asynchronous */
        Crypto_pJobInProgress = pJob;
        /* Mark the current command sent to CSE as being a job process request */
        Crypto_Hsm_bCommandInProgressIsAJob = (boolean)TRUE;
        Crypto_Hsm_bCommandInProgress       = (boolean)TRUE;
        bCommandReserved = (boolean)TRUE;
    }
    SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();

    if ((boolean)TRUE == bCommandReserved)
    {
        switch (pJob->jobPrimitiveInfo->primitiveInfo->service)
        {
            case CRYPTO_HASH:
            {
                RetVal = Crypto_Hsm_Hash (pJob);
            } break;
            case CRYPTO_MACGENERATE:
            {
#if (CRYPTO_KEYS_EXIST == 1U)
                if ( CRYPTO_ALGOMODE_HMAC == pJob->jobPrimitiveInfo->primitiveInfo->algorithm.mode )
                {
                    RetVal = Crypto_Hsm_HMacGenerate (pJob);
                }
                else if ( CRYPTO_ALGOMODE_CMAC == pJob->jobPrimitiveInfo->primitiveInfo->algorithm.mode )
                {
                    RetVal = Crypto_Hsm_CMacGenerate (pJob);
                }
                else
                {
                    RetVal = (Std_ReturnType)E_NOT_OK;
                }
#endif /* CRYPTO_KEYS_EXIST == 1 */
            } break;
            case CRYPTO_MACVERIFY:
            {
#if (CRYPTO_KEYS_EXIST == 1U)
                if ( CRYPTO_ALGOMODE_HMAC == pJob->jobPrimitiveInfo->primitiveInfo->algorithm.mode )
                {
                    RetVal = Crypto_Hsm_HMacVerify (pJob);
                }
                else if ( CRYPTO_ALGOMODE_CMAC == pJob->jobPrimitiveInfo->primitiveInfo->algorithm.mode )
                {
                    RetVal = Crypto_Hsm_CMacVerify (pJob);
                }
                else
                {
                    RetVal = (Std_ReturnType)E_NOT_OK;
                }
#endif /* CRYPTO_KEYS_EXIST == 1 */
            } break;
            case CRYPTO_ENCRYPT:
            {
#if (CRYPTO_KEYS_EXIST == 1U)
                RetVal = Crypto_Hsm_Encrypt(pJob, TRUE);
#endif /* CRYPTO_KEYS_EXIST == 1 */
            } break;
            case CRYPTO_DECRYPT:
            {
#if (CRYPTO_KEYS_EXIST == 1U)
                RetVal = Crypto_Hsm_Encrypt(pJob, FALSE);
#endif /* CRYPTO_KEYS_EXIST == 1 */
            } break;
            case CRYPTO_AEADENCRYPT:
            {
#if (CRYPTO_KEYS_EXIST == 1U)
                RetVal = Crypto_Hsm_AeadEncrypt (pJob);
#endif /* CRYPTO_KEYS_EXIST == 1 */
            } break;
            case CRYPTO_AEADDECRYPT:
            {
#if (CRYPTO_KEYS_EXIST == 1U)
                RetVal = Crypto_Hsm_AeadDecrypt (pJob);
#endif /* CRYPTO_KEYS_EXIST == 1 */
            } break;
            case CRYPTO_SIGNATUREVERIFY:
            {
#if (CRYPTO_KEYS_EXIST == 1U)
                RetVal = Crypto_Hsm_SignatureVerify (pJob);
#endif /* CRYPTO_KEYS_EXIST == 1 */
            } break;
            case CRYPTO_SIGNATUREGENERATE:
            {
#if (CRYPTO_KEYS_EXIST == 1U)
                RetVal = Crypto_Hsm_SignatureGenerate (pJob);
#endif /* CRYPTO_KEYS_EXIST == 1 */
            } break;
            case CRYPTO_RANDOMGENERATE:
            {
                RetVal = Crypto_Hsm_Random (pJob);
            } break;
            default:
            {
                /* DO NOTHING, RetVal is already E_NOT_OK */
            } break;
        }

        if (((Std_ReturnType)E_OK != RetVal) || \
            (CRYPTO_PROCESSING_SYNC == pJob->jobPrimitiveInfo->processingType) || \
            (((boolean)FALSE == Crypto_Hsm_bAsyncCommandSubmitted) && (CRYPTO_PROCESSING_ASYNC == pJob->jobPrimitiveInfo->processingType)))
        {
            SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
            if (Crypto_pJobInProgress == pJob)
            {
                Crypto_pJobInProgress = NULL_PTR;
            }
            Crypto_Hsm_bCommandInProgress       = (boolean)FALSE;
            Crypto_Hsm_bCommandInProgressIsAJob = (boolean)FALSE;
            SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();

            if (((Std_ReturnType)E_OK == RetVal) && (CRYPTO_PROCESSING_ASYNC == pJob->jobPrimitiveInfo->processingType))
            {
                CryIf_CallbackNotification(pJob, RetVal);
            }
        }
    }
    else
    {
        /* No free Cse channel was found */
        RetVal = (Std_ReturnType)CRYPTO_E_BUSY;
    }
    return RetVal;
}
#if 0
#if (CRYPTO_KEYS_EXIST == 1U)
static Std_ReturnType Crypto_Hsm_FreeKeyMaterial(const Crypto_JobType* pJob, uint32 pKeyId)
{
    Crypto_VerifyKeyType sVerifyKey = {(Std_ReturnType)E_NOT_OK, 0U};
    Crypto_VerifyKeyElementType sVerifyKeyElement = {(Std_ReturnType)E_NOT_OK, 0U};
    Hsm_StatusType RetVal = (Std_ReturnType)E_NOT_OK;

    sVerifyKey = Crypto_Hsm_VerifyKeyId (pJob->cryptoKeyId);
    if ((Std_ReturnType)E_OK == sVerifyKey.eFound) {
        sVerifyKeyElement = Crypto_Hsm_VerifyKeyElementId(sVerifyKey.u32Counter, 1);
        if (((Std_ReturnType)E_OK != sVerifyKeyElement.eFound)) {
            return E_NOT_OK;
        }
    } else {
        return E_NOT_OK;
    }
    if (Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->bCryptoKeyElementDerive == FALSE && Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyAssetId != 0U) {
        RetVal = Crypto_Hsm_Host_AssetFree(pKeyId);
        if (HSM_HOST_E_OK == RetVal) {
            Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyAssetId = 0U;
        }
        return Crypto_Hsm_VerifyHsmResponse (RetVal);
    }
    return E_OK;
}
#endif /*CRYPTO_KEYS_EXIST == 1 */
#endif

static Std_ReturnType Crypto_Hsm_FinishOperation(Crypto_JobType* pJob)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_NOT_OK;
    uint32 ResultToken[64];
    Crypto_ServiceInfoType eService;
    Crypto_AlgorithmFamilyType eAlgorithm;
    Crypto_OperationModeType eJobMode;
    uint32 u32outputLength;
    uint32 u32DigestTempLength;

    RetVal = Crypto_Hsm_Host_GetResultToken(ResultToken);
    if (RetVal != E_OK) {
        return RetVal;
    } else {
        if ((ResultToken[0] & ((uint32)1U << 31)) != 0U) {
            RetVal = Crypto_Hsm_VerifyHsmResponse((uint8)(ResultToken[0] >> 24) & 0x1FU);
        } else {
            eService = pJob->jobPrimitiveInfo->primitiveInfo->service;
            eAlgorithm = pJob->jobPrimitiveInfo->primitiveInfo->algorithm.family;
            eJobMode = pJob->jobPrimitiveInputOutput.mode;
            if (CRYPTO_HASH == eService || CRYPTO_MACGENERATE == eService) {
                switch (eAlgorithm) {
                    case CRYPTO_ALGOFAM_SHA1:
                        u32outputLength = 20;
                        u32DigestTempLength = 20;
                        break;
                    case CRYPTO_ALGOFAM_SHA2_224:
                    case CRYPTO_ALGOFAM_SHA3_224:
                        u32outputLength = 28;
                        u32DigestTempLength = 32;
                        break;
                    case CRYPTO_ALGOFAM_SHA2_256:
                    case CRYPTO_ALGOFAM_SHA3_256:
                        u32outputLength = 32;
                        u32DigestTempLength = 32;
                        break;
                    case CRYPTO_ALGOFAM_SHA2_384:
                    case CRYPTO_ALGOFAM_SHA3_384:
                        u32outputLength = 48;
                        u32DigestTempLength = 64;
                        break;
                    case CRYPTO_ALGOFAM_SHA2_512:
                    case CRYPTO_ALGOFAM_SHA3_512:
                        u32outputLength = 64;
                        u32DigestTempLength = 64;
                        break;
                    case CRYPTO_ALGOFAM_AES:
                        u32outputLength = 16;
                        u32DigestTempLength = 16;
                        break;
                    default:
                        u32outputLength = 32;
                        u32DigestTempLength = 32;
                        break;
                }
                if ((CRYPTO_HASH == eService) && \
                    ((CRYPTO_OPERATIONMODE_START == eJobMode) || (CRYPTO_OPERATIONMODE_UPDATE == eJobMode)))
                {
                    RetVal = Crypto_Memcpy((const uint8*)&ResultToken[2], Crypto_Hsm_HashDigest, u32DigestTempLength);
                }
                else if ((CRYPTO_OPERATIONMODE_SINGLECALL == eJobMode) || (CRYPTO_OPERATIONMODE_FINISH == eJobMode))
                {
                    RetVal = Crypto_Memcpy((const uint8*)&ResultToken[2], pJob->jobPrimitiveInputOutput.outputPtr, u32outputLength);
                    if (RetVal == E_OK) {
                        *pJob->jobPrimitiveInputOutput.outputLengthPtr = u32outputLength;
                    }
                }
                else
                {
                    RetVal = (Std_ReturnType)E_OK;
                }
            } else if (CRYPTO_AEADENCRYPT == eService) {
                if (*pJob->jobPrimitiveInputOutput.secondaryOutputLengthPtr <= 16U) {
                    u32outputLength = *pJob->jobPrimitiveInputOutput.secondaryOutputLengthPtr;
                } else {
                    u32outputLength = 16;
                }
                RetVal = Crypto_Memcpy((const uint8*)&ResultToken[6], pJob->jobPrimitiveInputOutput.secondaryOutputPtr, u32outputLength);
                if (RetVal == E_OK) {
                    *pJob->jobPrimitiveInputOutput.secondaryOutputLengthPtr = u32outputLength;
                }
            } else if (CRYPTO_SIGNATUREGENERATE == eService) {
                Crypto_Hsm_Host_BigIntFromHW(Crypto_Hsm_RsaOutputData, pJob->jobPrimitiveInputOutput.outputPtr);
            }
        }
#if (CRYPTO_KEYS_EXIST == 1U)
        if ((CRYPTO_RANDOMGENERATE != pJob->jobPrimitiveInfo->primitiveInfo->service) &&
            (CRYPTO_HASH != pJob->jobPrimitiveInfo->primitiveInfo->service)) {
            if (((CRYPTO_MACGENERATE == pJob->jobPrimitiveInfo->primitiveInfo->service) || \
                 (CRYPTO_MACVERIFY == pJob->jobPrimitiveInfo->primitiveInfo->service)) && \
                (CRYPTO_OPERATIONMODE_FINISH == pJob->jobPrimitiveInputOutput.mode))
            {
                (void)Crypto_Hsm_Host_AssetFree(Crypto_Hsm_MacTempAssetID);
            }
        }
#endif /*CRYPTO_KEYS_EXIST == 1 */
    }

    return RetVal;
}

#if (CRYPTO_KEYS_EXIST == 1U)
static Std_ReturnType Crypto_Hsm_GetKeyMaterial(const Crypto_JobType* pJob, uint32* pKeyId)
{
    Crypto_VerifyKeyType sVerifyKey = {(Std_ReturnType)E_NOT_OK, 0U};
    Crypto_VerifyKeyElementType sVerifyKeyElement = {(Std_ReturnType)E_NOT_OK, 0U};
    uint64 u64AssetPolicy = 0;
    uint32 u32KeyElementIdx;
    Crypto_ServiceInfoType eService;
    Crypto_AlgorithmFamilyType eAlgorithm;
    Crypto_AlgorithmModeType eAlgorithmMode;
    uint32 u32InputSize;
    Hsm_StatusType RetVal;

    sVerifyKey = Crypto_Hsm_VerifyKeyId (pJob->cryptoKeyId);
    if ((Std_ReturnType)E_OK == sVerifyKey.eFound) {
        sVerifyKeyElement = Crypto_Hsm_VerifyKeyElementId(sVerifyKey.u32Counter, 1);
        if (((Std_ReturnType)E_OK != sVerifyKeyElement.eFound)) {
            return E_NOT_OK;
        }
    } else {
        return E_NOT_OK;
    }
    u32KeyElementIdx = sVerifyKeyElement.u32Counter;
    eService = pJob->jobPrimitiveInfo->primitiveInfo->service;
    eAlgorithm = pJob->jobPrimitiveInfo->primitiveInfo->algorithm.family;
    eAlgorithmMode = pJob->jobPrimitiveInfo->primitiveInfo->algorithm.mode;
    u32InputSize = pJob->jobPrimitiveInputOutput.inputLength;
    switch (eService)
    {
        case CRYPTO_MACGENERATE:
            u64AssetPolicy |= CE_POLICY_MAC_GENERATE;
            break;
        case CRYPTO_MACVERIFY:
            u64AssetPolicy |= CE_POLICY_MAC_VERIFY;
            break;
        case CRYPTO_ENCRYPT:
        case CRYPTO_AEADENCRYPT:
            u64AssetPolicy |= CE_POLICY_ENCRYPT;
            break;
        case CRYPTO_DECRYPT:
        case CRYPTO_AEADDECRYPT:
            u64AssetPolicy |= CE_POLICY_DECRYPT;
            break;
        case CRYPTO_SIGNATUREGENERATE:
            break;
        case CRYPTO_SIGNATUREVERIFY:
            u64AssetPolicy |= CE_POLICY_PUBLIC_KEY;
            break;
        default:
            u64AssetPolicy |= 0U;
            break;
    }
    switch (eAlgorithm)
    {
        case CRYPTO_ALGOFAM_SHA1:
            u64AssetPolicy |= CE_POLICY_SHA1;
            break;
        case CRYPTO_ALGOFAM_SHA2_224:
        case CRYPTO_ALGOFAM_SHA3_224:
            u64AssetPolicy |= CE_POLICY_SHA224;
            break;
        case CRYPTO_ALGOFAM_SHA2_256:
        case CRYPTO_ALGOFAM_SHA3_256:
            u64AssetPolicy |= CE_POLICY_SHA256;
            break;
        case CRYPTO_ALGOFAM_SHA2_384:
        case CRYPTO_ALGOFAM_SHA3_384:
            u64AssetPolicy |= CE_POLICY_SHA384;
            break;
        case CRYPTO_ALGOFAM_SHA2_512:
        case CRYPTO_ALGOFAM_SHA3_512:
            u64AssetPolicy |= CE_POLICY_SHA512;
            break;
        case CRYPTO_ALGOFAM_3DES:
            u64AssetPolicy |= CE_POLICY_ALGO_CIPHER_TRIPLE_DES;
            break;
        case CRYPTO_ALGOFAM_AES:
            u64AssetPolicy |= CE_POLICY_ALGO_CIPHER_AES;
            break;
        case CRYPTO_ALGOFAM_CHACHA:
            u64AssetPolicy |= CE_POLICY_ALGO_CIPHER_CHACHA20;
            break;
        case CRYPTO_ALGOFAM_ECCNIST:
            u64AssetPolicy |= CE_POLICY_PK_ECC_ECDSA_SIGN;
            break;
        case CRYPTO_ALGOFAM_RSA:
            switch (u32InputSize*8U) {
                case 160:
                    u64AssetPolicy |= CE_POLICY_SHA1;
                    break;
                case 224:
                    u64AssetPolicy |= CE_POLICY_SHA224;
                    break;
                case 256:
                    u64AssetPolicy |= CE_POLICY_SHA256;
                    break;
                case 384:
                    u64AssetPolicy |= CE_POLICY_SHA384;
                    break;
                case 512:
                    u64AssetPolicy |= CE_POLICY_SHA512;
                    break;
                default:
                    break;
            };
            break;
        default:
            break;
    }
    switch (eAlgorithmMode)
    {
        case CRYPTO_ALGOMODE_ECB:
            u64AssetPolicy |= CE_POLICY_MODE1;
            break;
        case CRYPTO_ALGOMODE_CBC:
            u64AssetPolicy |= CE_POLICY_MODE2;
            break;
        case CRYPTO_ALGOMODE_CTR:
            u64AssetPolicy |= CE_POLICY_MODE4;
            break;
        case CRYPTO_ALGOMODE_CCM:
            u64AssetPolicy |= CE_POLICY_MODE7;
            break;
        case CRYPTO_ALGOMODE_GCM:
            u64AssetPolicy |= CE_POLICY_MODE10;
            break;
        case CRYPTO_ALGOMODE_XTS:
            u64AssetPolicy |= CE_POLICY_MODE9;
            break;
        case CRYPTO_ALGOMODE_RSAES_OAEP:
            u64AssetPolicy |= CE_POLICY_PK_RSA_OAEP_WRAP;
            break;
        case CRYPTO_ALGOMODE_RSAES_PKCS1_v1_5:
            u64AssetPolicy |= CE_POLICY_PK_RSA_PKCS1_WRAP;
            break;
        case CRYPTO_ALGOMODE_RSASSA_PKCS1_v1_5:
            u64AssetPolicy |= CE_POLICY_PK_RSA_PKCS1_SIGN;
            break;
        case CRYPTO_ALGOMODE_RSASSA_PSS:
            u64AssetPolicy |= CE_POLICY_PK_RSA_PSS_SIGN;
            break;
        case CRYPTO_ALGOMODE_CMAC:
            u64AssetPolicy |= CE_POLICY_CMAC;
            break;
        default:
            break;
    }
    if (Crypto_aKeyElementList[u32KeyElementIdx]->u32CryptoKeyAssetId != 0U) {
        if ((u64AssetPolicy != 0U) && ((Crypto_au64KeyAssetPolicy[u32KeyElementIdx] & u64AssetPolicy) == u64AssetPolicy)) {
            *pKeyId = Crypto_aKeyElementList[u32KeyElementIdx]->u32CryptoKeyAssetId;
            return E_OK;
        }
        (void)Crypto_Hsm_Host_AssetFree(Crypto_aKeyElementList[u32KeyElementIdx]->u32CryptoKeyAssetId);
        Crypto_aKeyElementList[u32KeyElementIdx]->u32CryptoKeyAssetId = 0U;
        Crypto_au64KeyAssetPolicy[u32KeyElementIdx] = 0U;
    }
    /* Load the key in HSM */
    RetVal = Crypto_Hsm_Host_WrapKeyLoad(u64AssetPolicy, Crypto_aKeyElementList[u32KeyElementIdx]->u32CryptoKeyElementActualSize, \
                                            Crypto_aKeyElementList[u32KeyElementIdx]->pCryptoElementArray, \
                                            Crypto_aKeyElementList[u32KeyElementIdx]->u32CryptoKeyElementCipherSize, pKeyId);
    if (HSM_HOST_E_OK == RetVal) {
        Crypto_aKeyElementList[u32KeyElementIdx]->u32CryptoKeyAssetId = *pKeyId;
        Crypto_au64KeyAssetPolicy[u32KeyElementIdx] = u64AssetPolicy;
    }
    return Crypto_Hsm_VerifyHsmResponse (RetVal);
}

static Std_ReturnType Crypto_Hsm_GetKeyMaterialSize(const Crypto_JobType* pJob, uint32* pKeySize)
{
    Crypto_VerifyKeyType sVerifyKey = {(Std_ReturnType)E_NOT_OK, 0U};
    Crypto_VerifyKeyElementType sVerifyKeyElement = {(Std_ReturnType)E_NOT_OK, 0U};

    sVerifyKey = Crypto_Hsm_VerifyKeyId (pJob->cryptoKeyId);
    if ((Std_ReturnType)E_OK == sVerifyKey.eFound) {
        sVerifyKeyElement = Crypto_Hsm_VerifyKeyElementId(sVerifyKey.u32Counter, 1);
        if (((Std_ReturnType)E_OK != sVerifyKeyElement.eFound)) {
            return E_NOT_OK;
        }
    } else {
        return E_NOT_OK;
    }
    *pKeySize = Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize;

    return E_OK;
}
#endif /*CRYPTO_KEYS_EXIST == 1 */

/**
* @brief           Fills the hash descriptor
* @details         Configures the hash descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: incorrect lengths
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_Hash (const Crypto_JobType* pJob)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_NOT_OK;
    const Crypto_AlgorithmInfoType *algorithm = &pJob->jobPrimitiveInfo->primitiveInfo->algorithm;
    CRYPTO_HSM_ALGO_E AlgoType;
    uint32 u32outputLength;
    boolean bJobIsSync = (boolean)TRUE;

    if ( CRYPTO_PROCESSING_ASYNC == pJob->jobPrimitiveInfo->processingType )
    {
        bJobIsSync = (boolean)FALSE;
    }

    switch (algorithm->family) {
        case CRYPTO_ALGOFAM_SHA1:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA1;
            u32outputLength = 20;
            break;
        case CRYPTO_ALGOFAM_SHA2_224:
        case CRYPTO_ALGOFAM_SHA3_224:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA224;
            u32outputLength = 28;
            break;
        case CRYPTO_ALGOFAM_SHA2_256:
        case CRYPTO_ALGOFAM_SHA3_256:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA256;
            u32outputLength = 32;
            break;
        case CRYPTO_ALGOFAM_SHA2_384:
        case CRYPTO_ALGOFAM_SHA3_384:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA384;
            u32outputLength = 48;
            break;
        case CRYPTO_ALGOFAM_SHA2_512:
        case CRYPTO_ALGOFAM_SHA3_512:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA512;
            u32outputLength = 64;
            break;
        default:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA256;
            u32outputLength = 32;
            break;
    }
    if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_SINGLECALL) {
        if ( *pJob->jobPrimitiveInputOutput.outputLengthPtr >= u32outputLength)
        {
            if ( CRYPTO_PROCESSING_ASYNC == pJob->jobPrimitiveInfo->processingType )
            {
                RetVal = Crypto_Hsm_Host_Hash(AlgoType, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, pJob->jobPrimitiveInputOutput.outputPtr, (boolean)FALSE);
            }
            else
            {
                RetVal = Crypto_Hsm_Host_Hash(AlgoType, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, pJob->jobPrimitiveInputOutput.outputPtr, (boolean)TRUE);
            }
            RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);
            if ( CRYPTO_PROCESSING_SYNC == pJob->jobPrimitiveInfo->processingType ) {
                if (RetVal == E_OK) {
                    *pJob->jobPrimitiveInputOutput.outputLengthPtr = u32outputLength;
                }
            }
        }
        else
        {
            RetVal = (Std_ReturnType)CRYPTO_E_SMALL_BUFFER;
        }
    } else {
        if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_START) {
            RetVal = Crypto_Hsm_Host_HashStart(AlgoType, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, bJobIsSync);
        } else if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_UPDATE) {
            RetVal = Crypto_Hsm_Host_HashUpdate(AlgoType, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, bJobIsSync);
        } else if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_FINISH) {
            if ( *pJob->jobPrimitiveInputOutput.outputLengthPtr >= u32outputLength)
            {
                RetVal = Crypto_Hsm_Host_HashFinal(AlgoType, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, pJob->jobPrimitiveInputOutput.outputPtr, bJobIsSync);
                if ((RetVal == E_OK) && (CRYPTO_PROCESSING_SYNC == pJob->jobPrimitiveInfo->processingType)) {
                    *pJob->jobPrimitiveInputOutput.outputLengthPtr = u32outputLength;
                }
            } else {
                RetVal = (Std_ReturnType)CRYPTO_E_SMALL_BUFFER;
            }
        } else {
            RetVal = (Std_ReturnType)E_NOT_OK;
        }
        if ((Std_ReturnType)CRYPTO_E_SMALL_BUFFER != RetVal)
        {
            RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);
        }
    }

    return RetVal;
    /*@violates @ref Crypto_hsm_c_REF_7 Violates MISRA 2004 Advisory Rule 16.7*/
}

#if (CRYPTO_KEYS_EXIST == 1U)
/**
* @brief           Fills the HMAC generate descriptor
* @details         Configures the HSM HMac generate descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: keyId not existent, IV(if needed)
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_HMacGenerate(const Crypto_JobType* pJob)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_OK;
    const Crypto_AlgorithmInfoType *algorithm = &pJob->jobPrimitiveInfo->primitiveInfo->algorithm;
    CRYPTO_HSM_ALGO_E AlgoType;
    uint32 u32outputLength;
    uint32 u32KeyId;
    boolean bJobIsSync = (boolean)TRUE;

    if ( CRYPTO_PROCESSING_ASYNC == pJob->jobPrimitiveInfo->processingType )
    {
        bJobIsSync = (boolean)FALSE;
    }
    switch (algorithm->family) {
        case CRYPTO_ALGOFAM_SHA1:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA1;
            u32outputLength = 20;
            break;
        case CRYPTO_ALGOFAM_SHA2_224:
        case CRYPTO_ALGOFAM_SHA3_224:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA224;
            u32outputLength = 28;
            break;
        case CRYPTO_ALGOFAM_SHA2_256:
        case CRYPTO_ALGOFAM_SHA3_256:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA256;
            u32outputLength = 32;
            break;
        case CRYPTO_ALGOFAM_SHA2_384:
        case CRYPTO_ALGOFAM_SHA3_384:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA384;
            u32outputLength = 48;
            break;
        case CRYPTO_ALGOFAM_SHA2_512:
        case CRYPTO_ALGOFAM_SHA3_512:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA512;
            u32outputLength = 64;
            break;
        default:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA256;
            u32outputLength = 32;
            break;
    }
    RetVal = Crypto_Hsm_GetKeyMaterial(pJob, &u32KeyId);
    if (E_OK != RetVal) {
        return RetVal;
    }
    if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_SINGLECALL)
    {
        if ( *pJob->jobPrimitiveInputOutput.outputLengthPtr >= u32outputLength )
        {
            RetVal = Crypto_Hsm_Host_HMacGenerate(AlgoType, u32KeyId, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, pJob->jobPrimitiveInputOutput.outputPtr, bJobIsSync);
            RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);
            if ( CRYPTO_PROCESSING_SYNC == pJob->jobPrimitiveInfo->processingType ) {
                if (RetVal == E_OK) {
                    *pJob->jobPrimitiveInputOutput.outputLengthPtr = u32outputLength;
                }
            }
        }
        else
        {
            RetVal = (Std_ReturnType)CRYPTO_E_SMALL_BUFFER;
        }
    }
    else
    {
        if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_START) {
            RetVal = Crypto_Hsm_Host_MacStart(AlgoType, u32KeyId, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, bJobIsSync);
        } else if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_UPDATE) {
            RetVal = Crypto_Hsm_Host_MacUpdate(AlgoType, u32KeyId, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, bJobIsSync);
        } else if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_FINISH) {
            if ( *pJob->jobPrimitiveInputOutput.outputLengthPtr >= u32outputLength )
            {
                RetVal = Crypto_Hsm_Host_MacFinal(AlgoType, u32KeyId, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, pJob->jobPrimitiveInputOutput.outputPtr, FALSE, bJobIsSync);
                if ((RetVal == E_OK) && (CRYPTO_PROCESSING_SYNC == pJob->jobPrimitiveInfo->processingType)) {
                    *pJob->jobPrimitiveInputOutput.outputLengthPtr = u32outputLength;
                }
            } else {
                RetVal = (Std_ReturnType)CRYPTO_E_SMALL_BUFFER;
            }
        } else {
            RetVal = (Std_ReturnType)E_NOT_OK;
        }
        if ((Std_ReturnType)CRYPTO_E_SMALL_BUFFER != RetVal)
        {
            RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);
        }
    }

    return RetVal;
    /*@violates @ref Crypto_hsm_c_REF_7 Violates MISRA 2004 Advisory Rule 16.7*/
}

/**
* @brief           Fills the HMAC verify descriptor
* @details         Configures the HSM HMac verify descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: keyId not existent, IV(if needed)
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_HMacVerify(const Crypto_JobType* pJob)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_OK;
    const Crypto_AlgorithmInfoType *algorithm = &pJob->jobPrimitiveInfo->primitiveInfo->algorithm;
    CRYPTO_HSM_ALGO_E AlgoType;
    uint32 u32MacLength;
    uint32 u32KeyId;
    boolean bJobIsSync = (boolean)TRUE;

    if ( CRYPTO_PROCESSING_ASYNC == pJob->jobPrimitiveInfo->processingType )
    {
        bJobIsSync = (boolean)FALSE;
    }
    switch (algorithm->family) {
        case CRYPTO_ALGOFAM_SHA1:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA1;
            u32MacLength = 20;
            break;
        case CRYPTO_ALGOFAM_SHA2_224:
        case CRYPTO_ALGOFAM_SHA3_224:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA224;
            u32MacLength = 28;
            break;
        case CRYPTO_ALGOFAM_SHA2_256:
        case CRYPTO_ALGOFAM_SHA3_256:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA256;
            u32MacLength = 32;
            break;
        case CRYPTO_ALGOFAM_SHA2_384:
        case CRYPTO_ALGOFAM_SHA3_384:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA384;
            u32MacLength = 48;
            break;
        case CRYPTO_ALGOFAM_SHA2_512:
        case CRYPTO_ALGOFAM_SHA3_512:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA512;
            u32MacLength = 64;
            break;
        default:
            AlgoType = CRYPTO_HSM_ALGO_HASH_SHA256;
            u32MacLength = 32;
            break;
    }
    RetVal = Crypto_Hsm_GetKeyMaterial(pJob, &u32KeyId);
    if (E_OK != RetVal) {
        return RetVal;
    }
    if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_SINGLECALL)
    {
        if ( pJob->jobPrimitiveInputOutput.secondaryInputLength == u32MacLength )
        {
            RetVal = Crypto_Hsm_Host_HMacVerify(AlgoType, u32KeyId, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, pJob->jobPrimitiveInputOutput.secondaryInputPtr, bJobIsSync); // PRQA S 311
            RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);
        } else {
            RetVal = (Std_ReturnType)E_NOT_OK;
        }
    }
    else
    {
        if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_START) {
            RetVal = Crypto_Hsm_Host_MacStart(AlgoType, u32KeyId, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, bJobIsSync);
        } else if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_UPDATE) {
            RetVal = Crypto_Hsm_Host_MacUpdate(AlgoType, u32KeyId, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, bJobIsSync);
        } else if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_FINISH) {
            if ( pJob->jobPrimitiveInputOutput.secondaryInputLength == u32MacLength )
            {
                RetVal = Crypto_Hsm_Host_MacFinal(AlgoType, u32KeyId, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, (uint8 *)pJob->jobPrimitiveInputOutput.secondaryInputPtr, TRUE, bJobIsSync);
            } else {
                RetVal = (Std_ReturnType)E_NOT_OK;
            }
        } else {
            RetVal = (Std_ReturnType)E_NOT_OK;
        }
        if ((Std_ReturnType)E_NOT_OK != RetVal)
        {
            RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);
        }
    }

    return RetVal;
    /*@violates @ref Crypto_hsm_c_REF_7 Violates MISRA 2004 Advisory Rule 16.7*/
}
/**
* @brief           Fills the CMAC generate descriptor
* @details         Configures the HSM CMac generate descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: keyId not existent, IV(if needed)
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_CMacGenerate(const Crypto_JobType* pJob )
{
    Std_ReturnType RetVal = (Std_ReturnType)E_OK;
    uint32 u32outputLength = 16;
    uint32 u32KeyId;
    boolean bJobIsSync = (boolean)TRUE;

    if ( CRYPTO_PROCESSING_ASYNC == pJob->jobPrimitiveInfo->processingType )
    {
        bJobIsSync = (boolean)FALSE;
    }
    RetVal = Crypto_Hsm_GetKeyMaterial(pJob, &u32KeyId);
    if (E_OK != RetVal) {
        return RetVal;
    }
    if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_SINGLECALL)
    {
        if ( *pJob->jobPrimitiveInputOutput.outputLengthPtr >= u32outputLength )
        {
            RetVal = Crypto_Hsm_Host_CMacGenerate(CRYPTO_HSM_ALGO_MAC_AES_CMAC, u32KeyId, (uint8 *)pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, pJob->jobPrimitiveInputOutput.outputPtr, bJobIsSync); // PRQA S 311
            RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);
            if ( CRYPTO_PROCESSING_SYNC == pJob->jobPrimitiveInfo->processingType ) {
                if (RetVal == E_OK) {
                    *pJob->jobPrimitiveInputOutput.outputLengthPtr = u32outputLength;
                }
            }
        } else {
            RetVal = (Std_ReturnType)CRYPTO_E_SMALL_BUFFER;
        }
    }
    else
    {
        if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_START) {
            RetVal = Crypto_Hsm_Host_MacStart(CRYPTO_HSM_ALGO_MAC_AES_CMAC, u32KeyId, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, bJobIsSync);
        } else if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_UPDATE) {
            RetVal = Crypto_Hsm_Host_MacUpdate(CRYPTO_HSM_ALGO_MAC_AES_CMAC, u32KeyId, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, bJobIsSync);
        } else if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_FINISH) {
            if ( *pJob->jobPrimitiveInputOutput.outputLengthPtr >= u32outputLength )
            {
                RetVal = Crypto_Hsm_Host_MacFinal(CRYPTO_HSM_ALGO_MAC_AES_CMAC, u32KeyId, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, pJob->jobPrimitiveInputOutput.outputPtr, FALSE, bJobIsSync);
                if ((RetVal == E_OK) && (CRYPTO_PROCESSING_SYNC == pJob->jobPrimitiveInfo->processingType)) {
                    *pJob->jobPrimitiveInputOutput.outputLengthPtr = u32outputLength;
                }
            } else {
                RetVal = (Std_ReturnType)CRYPTO_E_SMALL_BUFFER;
            }
        } else {
            RetVal = (Std_ReturnType)E_NOT_OK;
        }
        if ((Std_ReturnType)CRYPTO_E_SMALL_BUFFER != RetVal)
        {
            RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);
        }
    }

    return RetVal;
    /*@violates @ref Crypto_hsm_c_REF_7 Violates MISRA 2004 Advisory Rule 16.7*/
}

/**
* @brief           Fills the CMAC verify descriptor
* @details         Configures the HSM CMac verify descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: keyId not existent, IV(if needed)
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_CMacVerify(const Crypto_JobType* pJob )
{
    Std_ReturnType RetVal = (Std_ReturnType)E_OK;
    uint32 u32MacLength = 16;
    uint32 u32KeyId;
    boolean bJobIsSync = (boolean)TRUE;

    if ( CRYPTO_PROCESSING_ASYNC == pJob->jobPrimitiveInfo->processingType )
    {
        bJobIsSync = (boolean)FALSE;
    }
    RetVal = Crypto_Hsm_GetKeyMaterial(pJob, &u32KeyId);
    if (E_OK != RetVal) {
        return RetVal;
    }
    if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_SINGLECALL)
    {
        if ( pJob->jobPrimitiveInputOutput.secondaryInputLength == u32MacLength )
        {
            RetVal = Crypto_Hsm_Host_CMacVerify(CRYPTO_HSM_ALGO_MAC_AES_CMAC, u32KeyId, (uint8 *)pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, pJob->jobPrimitiveInputOutput.secondaryInputPtr, bJobIsSync); // PRQA S 311
            RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);
        } else {
            RetVal = (Std_ReturnType)E_NOT_OK;
        }
    }
    else
    {
        if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_START) {
            RetVal = Crypto_Hsm_Host_MacStart(CRYPTO_HSM_ALGO_MAC_AES_CMAC, u32KeyId, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, bJobIsSync);
        } else if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_UPDATE) {
            RetVal = Crypto_Hsm_Host_MacUpdate(CRYPTO_HSM_ALGO_MAC_AES_CMAC, u32KeyId, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, bJobIsSync);
        } else if (pJob->jobPrimitiveInputOutput.mode == CRYPTO_OPERATIONMODE_FINISH) {
            if ( pJob->jobPrimitiveInputOutput.secondaryInputLength == u32MacLength )
            {
                RetVal = Crypto_Hsm_Host_MacFinal(CRYPTO_HSM_ALGO_MAC_AES_CMAC, u32KeyId, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, (uint8 *)pJob->jobPrimitiveInputOutput.secondaryInputPtr, TRUE, bJobIsSync);
            } else {
                RetVal = (Std_ReturnType)E_NOT_OK;
            }
        } else {
            RetVal = (Std_ReturnType)E_NOT_OK;
        }
        if ((Std_ReturnType)E_NOT_OK != RetVal)
        {
            RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);
        }
    }

    return RetVal;
    /*@violates @ref Crypto_hsm_c_REF_7 Violates MISRA 2004 Advisory Rule 16.7*/
}

/**
* @brief           Fills the encrypt descriptor
* @details         Configures the encrypt descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: incorrect lengths
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_Encrypt(const Crypto_JobType* pJob, boolean bIsEncrypt)
{
    boolean bJobIsSync = (boolean)TRUE;
    Std_ReturnType RetVal = (Std_ReturnType)E_NOT_OK;
    Crypto_VerifyKeyType sVerifyKey = {(Std_ReturnType)E_NOT_OK, 0U};
    Crypto_VerifyKeyElementType sVerifyKeyElement = {(Std_ReturnType)E_NOT_OK, 0U};
    uint32 u32KeyId;
    uint32 u32KeySize;
    CRYPTO_HSM_ENCRYPT_CTRL_S CryptoCtrl;

    sVerifyKey = Crypto_Hsm_VerifyKeyId (pJob->cryptoKeyId);
    if ( (Std_ReturnType)E_OK == sVerifyKey.eFound )
    {
        sVerifyKeyElement = Crypto_Hsm_VerifyKeyElementId ( sVerifyKey.u32Counter, CRYPTO_KE_CIPHER_IV );
    }

    if ( CRYPTO_PROCESSING_ASYNC == pJob->jobPrimitiveInfo->processingType )
    {
        bJobIsSync = (boolean)FALSE;
    }

    /* Fill the outputLengthPtr with the size of the inputPtr only if outputLengthPtr is greater or equal to the size of the expected result (which is equal to the inputLength)  */
    if ( *pJob->jobPrimitiveInputOutput.outputLengthPtr >= pJob->jobPrimitiveInputOutput.inputLength)
    {
        *pJob->jobPrimitiveInputOutput.outputLengthPtr = pJob->jobPrimitiveInputOutput.inputLength;
        RetVal = Crypto_Hsm_GetKeyMaterial(pJob, &u32KeyId);
        if (E_OK != RetVal) {
            return RetVal;
        }
        RetVal = Crypto_Hsm_GetKeyMaterialSize(pJob, &u32KeySize);
        if (E_OK != RetVal) {
            goto exit;
        }
        CryptoCtrl.keyID = u32KeyId;
        CryptoCtrl.keySize = u32KeySize;
        if (pJob->jobPrimitiveInfo->primitiveInfo->algorithm.family == CRYPTO_ALGOFAM_AES) {
            CryptoCtrl.alg = CRYPTO_HSM_ALGO_CIPHER_AES;
            if (pJob->jobPrimitiveInfo->primitiveInfo->algorithm.mode != CRYPTO_ALGOMODE_ECB) {
                if (((Std_ReturnType)E_OK  == sVerifyKeyElement.eFound)) {
                    CryptoCtrl.pIV = Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->pCryptoElementArray;
                } else {
                    RetVal = (Std_ReturnType)E_NOT_OK;
                    goto exit;
                }
            }
            switch (pJob->jobPrimitiveInfo->primitiveInfo->algorithm.mode)
            {
                case CRYPTO_ALGOMODE_ECB:
                {
                    CryptoCtrl.workMode = CRYPTO_HSM_MODE_CIPHER_ECB;
                } break;
                case CRYPTO_ALGOMODE_CBC:
                {
                    CryptoCtrl.workMode = CRYPTO_HSM_MODE_CIPHER_CBC;
                } break;
                case CRYPTO_ALGOMODE_CTR:
                {
                    CryptoCtrl.workMode = CRYPTO_HSM_MODE_CIPHER_CTR;
                } break;
                case CRYPTO_ALGOMODE_XTS:
                {
                    CryptoCtrl.workMode = CRYPTO_HSM_MODE_CIPHER_XTS;
                } break;
                default:
                {
                    RetVal = (Std_ReturnType)E_NOT_OK;
                } break;
            }
            if (E_OK != RetVal) {
                goto exit;
            }
            RetVal = Crypto_Hsm_Host_Encrypt(&CryptoCtrl, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, (uint8 *)pJob->jobPrimitiveInputOutput.outputPtr, bIsEncrypt, bJobIsSync);
        } else if (pJob->jobPrimitiveInfo->primitiveInfo->algorithm.family == CRYPTO_ALGOFAM_3DES) {
            CryptoCtrl.alg = CRYPTO_HSM_ALGO_CIPHER_DES;
            if (pJob->jobPrimitiveInfo->primitiveInfo->algorithm.mode != CRYPTO_ALGOMODE_ECB) {
                if (((Std_ReturnType)E_OK  == sVerifyKeyElement.eFound)) {
                    CryptoCtrl.pIV = Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->pCryptoElementArray;
                } else {
                    RetVal = (Std_ReturnType)E_NOT_OK;
                    goto exit;
                }
            }
            switch (pJob->jobPrimitiveInfo->primitiveInfo->algorithm.mode)
            {
                case CRYPTO_ALGOMODE_ECB:
                {
                    CryptoCtrl.workMode = CRYPTO_HSM_MODE_CIPHER_ECB;
                } break;
                case CRYPTO_ALGOMODE_CBC:
                {
                    CryptoCtrl.workMode = CRYPTO_HSM_MODE_CIPHER_CBC;
                } break;
                default:
                {
                    RetVal = (Std_ReturnType)E_NOT_OK;
                } break;
            }
            if (E_OK != RetVal) {
                goto exit;
            }
            RetVal = Crypto_Hsm_Host_Encrypt(&CryptoCtrl, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, (uint8 *)pJob->jobPrimitiveInputOutput.outputPtr, bIsEncrypt, bJobIsSync);
        } else {
            RetVal = (Std_ReturnType)E_NOT_OK;
            goto exit;
        }
        RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);
    } else {
        RetVal = (Std_ReturnType)CRYPTO_E_SMALL_BUFFER;
        return RetVal;
    }
exit:

    return RetVal;
    /*@violates @ref Crypto_hsm_c_REF_7 Violates MISRA 2004 Advisory Rule 16.7*/
}

/**
* @brief           Fills the AEAD encrypt descriptor
* @details         Configures the AEAD encrypt descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: keyId not existent
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_AeadEncrypt (const Crypto_JobType* pJob)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_OK;
    Crypto_VerifyKeyType sVerifyKey;
    Crypto_VerifyKeyElementType sVerifyKeyElement;
    uint32 u32KeyId;
    uint32 u32KeySize;
    CRYPTO_HSM_AEAD_CTRL_S AeadCtrl;
    boolean bJobIsSync = (boolean)TRUE;

    if ( CRYPTO_PROCESSING_ASYNC == pJob->jobPrimitiveInfo->processingType )
    {
        bJobIsSync = (boolean)FALSE;
    }
    sVerifyKey = Crypto_Hsm_VerifyKeyId (pJob->cryptoKeyId);
    /* Search for IV, if not found return an error; outputLengthPtr should be greater or equal to the size of the expected result (which is equal to the inputLength) */
    if ( (Std_ReturnType)E_OK == sVerifyKey.eFound )
    {
        sVerifyKeyElement = Crypto_Hsm_VerifyKeyElementId ( sVerifyKey.u32Counter, CRYPTO_KE_CIPHER_IV );
        if ( ( (Std_ReturnType)E_OK  == sVerifyKeyElement.eFound ) )
        {
             if ( *pJob->jobPrimitiveInputOutput.outputLengthPtr >= pJob->jobPrimitiveInputOutput.inputLength)
             {
                /* Fill the outputLengthPtr with the size of the inputPtr */
                *pJob->jobPrimitiveInputOutput.outputLengthPtr = pJob->jobPrimitiveInputOutput.inputLength;
                RetVal = Crypto_Hsm_GetKeyMaterial(pJob, &u32KeyId);
                if (E_OK != RetVal) {
                    return RetVal;
                }
                RetVal = Crypto_Hsm_GetKeyMaterialSize(pJob, &u32KeySize);
                if (E_OK != RetVal) {
                    goto exit;
                }
                AeadCtrl.alg = CRYPTO_HSM_ALGO_CIPHER_AES;
                AeadCtrl.keyID = u32KeyId;
                AeadCtrl.keySize = u32KeySize;
                (void)Crypto_Memcpy(Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->pCryptoElementArray, AeadCtrl.pNonce, Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize);
                AeadCtrl.NonceSize = Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize;
                AeadCtrl.pAssociatedData = pJob->jobPrimitiveInputOutput.secondaryInputPtr;
                AeadCtrl.AssociatedDataLength = pJob->jobPrimitiveInputOutput.secondaryInputLength;
                switch (pJob->jobPrimitiveInfo->primitiveInfo->algorithm.mode)
                {
                    case CRYPTO_ALGOMODE_GCM:
                    {
                        AeadCtrl.workMode = CRYPTO_HSM_MODE_CIPHER_GCM;
                        AeadCtrl.pNonce[12] = 0x00;
                        AeadCtrl.pNonce[13] = 0x00;
                        AeadCtrl.pNonce[14] = 0x00;
                        AeadCtrl.pNonce[15] = 0x01;
                    } break;

                    case CRYPTO_ALGOMODE_CCM:
                    {
                        AeadCtrl.workMode = CRYPTO_HSM_MODE_CIPHER_CCM;
                    } break;

                    default:
                    {
                        RetVal = (Std_ReturnType)E_NOT_OK;
                    } break;
                }
                if (E_OK != RetVal) {
                    goto exit;
                }
                RetVal = Crypto_Hsm_Host_AEAD_Encrypt(&AeadCtrl, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, \
                                                        (uint8 *)pJob->jobPrimitiveInputOutput.outputPtr, pJob->jobPrimitiveInputOutput.secondaryOutputPtr, \
                                                        (*pJob->jobPrimitiveInputOutput.secondaryOutputLengthPtr), TRUE, bJobIsSync);
                RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);
             }
             else
             {
                 return (Std_ReturnType)CRYPTO_E_SMALL_BUFFER;
             }
        }
        /* If IV not available - return an error */
        else
        {
            return (Std_ReturnType)E_NOT_OK;
        }
    }
    else
    {
        return (Std_ReturnType)E_NOT_OK;
    }

exit:

    return RetVal;
    /*@violates @ref Crypto_hsm_c_REF_7 Violates MISRA 2004 Advisory Rule 16.7*/
}

/**
* @brief           Fills the AEAD decrypt descriptor
* @details         Configures the AEAD decrypt descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: keyId not existent
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_AeadDecrypt(const Crypto_JobType* pJob)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_OK;
    Crypto_VerifyKeyType sVerifyKey;
    Crypto_VerifyKeyElementType sVerifyKeyElement;
    uint32 u32KeyId;
    uint32 u32KeySize;
    CRYPTO_HSM_AEAD_CTRL_S AeadCtrl;
    boolean bJobIsSync = (boolean)TRUE;

    if ( CRYPTO_PROCESSING_ASYNC == pJob->jobPrimitiveInfo->processingType )
    {
        bJobIsSync = (boolean)FALSE;
    }
    sVerifyKey = Crypto_Hsm_VerifyKeyId (pJob->cryptoKeyId);
    /* Search for IV, if not found return an error; outputLengthPtr should be greater or equal to the size of the expected result (which is equal to the inputLength) */
    if ( (Std_ReturnType)E_OK == sVerifyKey.eFound )
    {
        sVerifyKeyElement = Crypto_Hsm_VerifyKeyElementId ( sVerifyKey.u32Counter, CRYPTO_KE_CIPHER_IV );
        if ( ( (Std_ReturnType)E_OK  == sVerifyKeyElement.eFound ) )
        {
             if ( *pJob->jobPrimitiveInputOutput.outputLengthPtr >= pJob->jobPrimitiveInputOutput.inputLength)
             {
                /* Fill the outputLengthPtr with the size of the inputPtr */
                *pJob->jobPrimitiveInputOutput.outputLengthPtr = pJob->jobPrimitiveInputOutput.inputLength;
                RetVal = Crypto_Hsm_GetKeyMaterial(pJob, &u32KeyId);
                if (E_OK != RetVal) {
                    return RetVal;
                }
                RetVal = Crypto_Hsm_GetKeyMaterialSize(pJob, &u32KeySize);
                if (E_OK != RetVal) {
                    goto exit;
                }
                AeadCtrl.alg = CRYPTO_HSM_ALGO_CIPHER_AES;
                AeadCtrl.keyID = u32KeyId;
                AeadCtrl.keySize = u32KeySize;
                (void)Crypto_Memcpy(Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->pCryptoElementArray, AeadCtrl.pNonce, Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize);
                AeadCtrl.NonceSize = Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize;
                AeadCtrl.pAssociatedData = pJob->jobPrimitiveInputOutput.secondaryInputPtr;
                AeadCtrl.AssociatedDataLength = pJob->jobPrimitiveInputOutput.secondaryInputLength;
                switch (pJob->jobPrimitiveInfo->primitiveInfo->algorithm.mode)
                {
                    case CRYPTO_ALGOMODE_GCM:
                    {
                        AeadCtrl.workMode = CRYPTO_HSM_MODE_CIPHER_GCM;
                        AeadCtrl.pNonce[12] = 0x00;
                        AeadCtrl.pNonce[13] = 0x00;
                        AeadCtrl.pNonce[14] = 0x00;
                        AeadCtrl.pNonce[15] = 0x01;
                    } break;

                    case CRYPTO_ALGOMODE_CCM:
                    {
                        AeadCtrl.workMode = CRYPTO_HSM_MODE_CIPHER_CCM;
                    } break;

                    default:
                    {
                        RetVal = (Std_ReturnType)E_NOT_OK;
                    } break;
                }
                if (E_OK != RetVal) {
                    goto exit;
                }
                RetVal = Crypto_Hsm_Host_AEAD_Encrypt(&AeadCtrl, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, \
                                                        (uint8 *)pJob->jobPrimitiveInputOutput.outputPtr, (uint8*)pJob->jobPrimitiveInputOutput.tertiaryInputPtr, \
                                                        pJob->jobPrimitiveInputOutput.tertiaryInputLength, FALSE, bJobIsSync);
                RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);
             }
             else
             {
                 return (Std_ReturnType)CRYPTO_E_SMALL_BUFFER;
             }
        }
        /* If IV not available - return an error */
        else
        {
            return (Std_ReturnType)E_NOT_OK;
        }
    }
    else
    {
        return (Std_ReturnType)E_NOT_OK;
    }

exit:

    return RetVal;
    /*@violates @ref Crypto_hsm_c_REF_7 Violates MISRA 2004 Advisory Rule 16.7*/
}

/**
* @brief           Fills the signature verify descriptor
* @details         Configures the hash descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: incorrect lengths
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_SignatureVerify (const Crypto_JobType* pJob )
{
    Std_ReturnType RetVal = (Std_ReturnType)E_OK;
    Crypto_VerifyKeyType sVerifyKey = {(Std_ReturnType)E_NOT_OK, 0U};
    boolean bJobIsSync = (boolean)TRUE;
    uint32 u32KeyId;
    uint32 u32KeySize;
    uint32 u32ModulusSizeBits;
    CRYPTO_HSM_RSA_SCHEME_E scheme;

    if ( CRYPTO_PROCESSING_ASYNC == pJob->jobPrimitiveInfo->processingType )
    {
        bJobIsSync = (boolean)FALSE;
    }
    sVerifyKey = Crypto_Hsm_VerifyKeyId (pJob->cryptoKeyId);
    if ( (Std_ReturnType)E_OK == sVerifyKey.eFound )
    {
        switch (pJob->jobPrimitiveInfo->primitiveInfo->algorithm.mode)
        {
            case CRYPTO_ALGOMODE_RSASSA_PSS:
                scheme = CRYPTO_HSM_RSA_RSASSA_PSS;
                break;
            case CRYPTO_ALGOMODE_RSASSA_PKCS1_v1_5:
                scheme = CRYPTO_HSM_RSA_RSASSA_PKCS1_V15;
                break;
            default:
                RetVal = (Std_ReturnType)E_NOT_OK;
		break;
        }
        if (E_OK != RetVal) {
            return RetVal;
        }
        RetVal = Crypto_Hsm_GetKeyMaterial(pJob, &u32KeyId);
        if (E_OK != RetVal) {
            return RetVal;
        }
        RetVal = Crypto_Hsm_GetKeyMaterialSize(pJob, &u32KeySize);
        if (E_OK != RetVal) {
            goto exit;
        }
        if (u32KeySize < (uint32)(2048/8)) {
            u32ModulusSizeBits = 1024;
        } else if (u32KeySize < (uint32)(3072/8)) {
            u32ModulusSizeBits = 2048;
        } else {
            u32ModulusSizeBits = 3072;
        }
        if ( pJob->jobPrimitiveInputOutput.secondaryInputLength == u32ModulusSizeBits/8U)
        {
            RetVal = Crypto_Hsm_Host_RSA_SignVerify(u32KeyId, u32ModulusSizeBits, scheme, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, \
                                                    (uint8 *)pJob->jobPrimitiveInputOutput.secondaryInputPtr, pJob->jobPrimitiveInputOutput.secondaryInputLength, \
                                                    FALSE, bJobIsSync);
            RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);
        }
        else
        {
            RetVal = (Std_ReturnType)E_NOT_OK;
        }
    }
    else
    {
        return (Std_ReturnType)E_NOT_OK;
    }

exit:

    return RetVal;
    /*@violates @ref Crypto_hsm_c_REF_7 Violates MISRA 2004 Advisory Rule 16.7*/
}

/**
* @brief           Fills the signature generate descriptor
* @details         Configures the hash descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: incorrect lengths
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_SignatureGenerate (const Crypto_JobType* pJob )
{
    Std_ReturnType RetVal = (Std_ReturnType)E_OK;
    Crypto_VerifyKeyType sVerifyKey = {(Std_ReturnType)E_NOT_OK, 0U};
    boolean bJobIsSync = (boolean)TRUE;
    uint32 u32KeyId;
    uint32 u32KeySize;
    uint32 u32ModulusSizeBits;
    CRYPTO_HSM_RSA_SCHEME_E scheme;

    if ( CRYPTO_PROCESSING_ASYNC == pJob->jobPrimitiveInfo->processingType )
    {
        bJobIsSync = (boolean)FALSE;
    }
    sVerifyKey = Crypto_Hsm_VerifyKeyId (pJob->cryptoKeyId);
    if ( (Std_ReturnType)E_OK == sVerifyKey.eFound )
    {
        switch (pJob->jobPrimitiveInfo->primitiveInfo->algorithm.mode)
        {
            case CRYPTO_ALGOMODE_RSASSA_PSS:
                scheme = CRYPTO_HSM_RSA_RSASSA_PSS;
                break;
            case CRYPTO_ALGOMODE_RSASSA_PKCS1_v1_5:
                scheme = CRYPTO_HSM_RSA_RSASSA_PKCS1_V15;
                break;
            default:
                RetVal = (Std_ReturnType)E_NOT_OK;
		break;
        }
        if (E_OK != RetVal) {
            return RetVal;
        }
        RetVal = Crypto_Hsm_GetKeyMaterial(pJob, &u32KeyId);
        if (E_OK != RetVal) {
            return RetVal;
        }
        RetVal = Crypto_Hsm_GetKeyMaterialSize(pJob, &u32KeySize);
        if (E_OK != RetVal) {
            goto exit;
        }
        if (u32KeySize < (uint32)(2048/8 * 2)) {
            u32ModulusSizeBits = 1024;
        } else if (u32KeySize < (uint32)(3072/8 * 2)) {
            u32ModulusSizeBits = 2048;
        } else {
            u32ModulusSizeBits = 3072;
        }
        if ( *pJob->jobPrimitiveInputOutput.outputLengthPtr >= u32ModulusSizeBits/8U)
        {
            *pJob->jobPrimitiveInputOutput.outputLengthPtr = u32ModulusSizeBits/8U;
            RetVal = Crypto_Hsm_Host_RSA_SignVerify(u32KeyId, u32ModulusSizeBits, scheme, pJob->jobPrimitiveInputOutput.inputPtr, pJob->jobPrimitiveInputOutput.inputLength, \
                                                    pJob->jobPrimitiveInputOutput.outputPtr, u32ModulusSizeBits/8U, \
                                                    TRUE, bJobIsSync);
            RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);
        }
        else
        {
            RetVal = (Std_ReturnType)CRYPTO_E_SMALL_BUFFER;
        }
    }
    else
    {
        return (Std_ReturnType)E_NOT_OK;
    }

exit:

    return RetVal;
    /*@violates @ref Crypto_hsm_c_REF_7 Violates MISRA 2004 Advisory Rule 16.7*/
}

#if (CRYPTO_KEY_DERIVE_EXIST == 1U)
static Std_ReturnType Crypto_Hsm_GetDerivePasswdKey(uint32 u32KeyIndex, uint32* pu32PasswdKeyId)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_NOT_OK;
    Crypto_VerifyKeyElementType sVerifyKeyElement;
    uint64 u64AssetPolicy = 0;
    Hsm_StatusType RetHsmVal;

    if (Crypto_aKeyList[u32KeyIndex]->bCryptoKeyValid == TRUE) {
        sVerifyKeyElement = Crypto_Hsm_VerifyKeyElementId(u32KeyIndex, 1);
        if ( (Std_ReturnType)E_OK  == sVerifyKeyElement.eFound )
        {
            u64AssetPolicy = CE_POLICY_KEY_DERIVE | CE_POLICY_SHA256;
            RetHsmVal = Crypto_Hsm_Host_KeyLoad(u64AssetPolicy, Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->pCryptoElementArray, Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize, pu32PasswdKeyId);
            RetVal = Crypto_Hsm_VerifyHsmResponse (RetHsmVal);
        }
    }

    return RetVal;
    /*@violates @ref Crypto_hsm_c_REF_7 Violates MISRA 2004 Advisory Rule 16.7*/
}

static uint64 Crypto_Hsm_GetAssetPolicy(Hsm_Host_DeriveKeyParams *pTargetKeyParams)
{
    uint64 u64AssetPolicy = 0;

    switch (pTargetKeyParams->eService)
    {
        case CRYPTO_MACGENERATE:
            u64AssetPolicy |= CE_POLICY_MAC_GENERATE;
            break;
        case CRYPTO_MACVERIFY:
            u64AssetPolicy |= CE_POLICY_MAC_VERIFY;
            break;
        case CRYPTO_ENCRYPT:
        case CRYPTO_AEADENCRYPT:
            u64AssetPolicy |= CE_POLICY_ENCRYPT;
            break;
        case CRYPTO_DECRYPT:
        case CRYPTO_AEADDECRYPT:
            u64AssetPolicy |= CE_POLICY_DECRYPT;
            break;
        default:
            break;
    }
    switch (pTargetKeyParams->eSecondaryService)
    {
        case CRYPTO_MACGENERATE:
            u64AssetPolicy |= CE_POLICY_MAC_GENERATE;
            break;
        case CRYPTO_MACVERIFY:
            u64AssetPolicy |= CE_POLICY_MAC_VERIFY;
            break;
        case CRYPTO_ENCRYPT:
        case CRYPTO_AEADENCRYPT:
            u64AssetPolicy |= CE_POLICY_ENCRYPT;
            break;
        case CRYPTO_DECRYPT:
        case CRYPTO_AEADDECRYPT:
            u64AssetPolicy |= CE_POLICY_DECRYPT;
            break;
        default:
            break;
    }
    switch (pTargetKeyParams->eFamily)
    {
        case CRYPTO_ALGOFAM_SHA1:
            u64AssetPolicy |= CE_POLICY_SHA1;
            break;
        case CRYPTO_ALGOFAM_SHA2_224:
        case CRYPTO_ALGOFAM_SHA3_224:
            u64AssetPolicy |= CE_POLICY_SHA224;
            break;
        case CRYPTO_ALGOFAM_SHA2_256:
        case CRYPTO_ALGOFAM_SHA3_256:
            u64AssetPolicy |= CE_POLICY_SHA256;
            break;
        case CRYPTO_ALGOFAM_SHA2_384:
        case CRYPTO_ALGOFAM_SHA3_384:
            u64AssetPolicy |= CE_POLICY_SHA384;
            break;
        case CRYPTO_ALGOFAM_SHA2_512:
        case CRYPTO_ALGOFAM_SHA3_512:
            u64AssetPolicy |= CE_POLICY_SHA512;
            break;
        case CRYPTO_ALGOFAM_3DES:
            u64AssetPolicy |= CE_POLICY_ALGO_CIPHER_TRIPLE_DES;
            break;
        case CRYPTO_ALGOFAM_AES:
            u64AssetPolicy |= CE_POLICY_ALGO_CIPHER_AES;
            break;
        case CRYPTO_ALGOFAM_CHACHA:
            u64AssetPolicy |= CE_POLICY_ALGO_CIPHER_CHACHA20;
            break;
        default:
            break;
    }
    switch (pTargetKeyParams->eMode)
    {
        case CRYPTO_ALGOMODE_ECB:
            u64AssetPolicy |= CE_POLICY_MODE1;
            break;
        case CRYPTO_ALGOMODE_CBC:
            u64AssetPolicy |= CE_POLICY_MODE2;
            break;
        case CRYPTO_ALGOMODE_CTR:
            u64AssetPolicy |= CE_POLICY_MODE4;
            break;
        case CRYPTO_ALGOMODE_CCM:
            u64AssetPolicy |= CE_POLICY_MODE7;
            break;
        case CRYPTO_ALGOMODE_GCM:
            u64AssetPolicy |= CE_POLICY_MODE10;
            break;
        case CRYPTO_ALGOMODE_XTS:
            u64AssetPolicy |= CE_POLICY_MODE9;
            break;
        case CRYPTO_ALGOMODE_CMAC:
            u64AssetPolicy |= CE_POLICY_CMAC;
            break;
        default:
            break;
    }
    return u64AssetPolicy;
}

static Std_ReturnType Crypto_Hsm_GetRtkDerivePasswdKey(uint32* pu32PasswdKeyId)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_NOT_OK;
    uint64 u64AssetPolicy = 0;
    Hsm_StatusType RetHsmVal;

    u64AssetPolicy = CE_POLICY_KEY_DERIVE | CE_POLICY_SHA256;
    RetHsmVal = Crypto_Hsm_Host_KeyLoad(u64AssetPolicy, (uint8 *)RTK_SHADOW_REG_ADDR, 0x20, pu32PasswdKeyId);
    RetVal = Crypto_Hsm_VerifyHsmResponse (RetHsmVal);

    return RetVal;
    /*@violates @ref Crypto_hsm_c_REF_7 Violates MISRA 2004 Advisory Rule 16.7*/
}
#endif
#endif

/**
* @brief           Fills the random descriptor
* @details         Configures the random descriptor
*
* @param[in]       pJob: pointer to the job
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: incorrect lengths
* @api
*
* @pre
*
*/
static Std_ReturnType Crypto_Hsm_Random (const Crypto_JobType* pJob)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_NOT_OK;
    boolean bJobIsSync = (boolean)TRUE;

    if ( CRYPTO_PROCESSING_ASYNC == pJob->jobPrimitiveInfo->processingType )
    {
        bJobIsSync = (boolean)FALSE;
    }
    RetVal = Crypto_Hsm_Host_GetRandomNumber((uint32 *)pJob->jobPrimitiveInputOutput.outputPtr, *pJob->jobPrimitiveInputOutput.outputLengthPtr, bJobIsSync);
    RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);

    return RetVal;
    /*@violates @ref Crypto_hsm_c_REF_7 Violates MISRA 2004 Advisory Rule 16.7*/
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

/**
* @brief           Initializes the driver
* @details         Initializes the driver
*
* @param[in]       none
* @param[inout]    none
* @param[out]      none
* @returns         void
*
* @api
*
* @pre
*
*/
Std_ReturnType Crypto_Hsm_Init(void)
{
    Std_ReturnType eStatus = (Std_ReturnType)E_NOT_OK;
    uint32 u32AssetID;
    uint32 u32KeyElementIdx;

    /* The value of bit number nine of HSM to Host Status register at address 0xfff30010 should be '1' */
    /*@violates @ref Crypto_hsm_c_REF_12 Violates MISRA 2004 Required Rule 11.1, cast from unsigned int to pointer*/
    /*@violates @ref Crypto_hsm_c_REF_13 Violates MISRA 2004 Advisory Rule 11.3, A cast should not be performed between a pointer type and an integral type*/
    if(E_OK == Crypto_HsmInit())
    {
#if (CRYPTO_CDD_DRV_FW_SUPPORT == STD_ON)
        /* Configure Firewall-1 to protect Crypto_Hsm_SecureBuffer before any key operations.
         * Only CE (HSM) master is permitted to access this region. */
        Crypto_Hsm_SecureBuffer_FirewallInit();
#endif

        eStatus = Crypto_Hsm_Host_AssetSearch(0, &u32AssetID);
        if (E_OK != eStatus) {
#ifdef CRYPTO_HSM_PROVISION_RANDOM_ROOT_KEY
            eStatus = Crypto_Hsm_Host_ProvisionRandomRootKey();
            if ((Std_ReturnType)E_NOT_OK == eStatus) {
                return eStatus;
            }
#else
            return eStatus;
#endif
        }
        eStatus = Crypto_Hsm_Host_TrngConfig(0, 1, 0, 8, 1);
        if (E_OK != eStatus) {
            return eStatus;
        }
        for (u32KeyElementIdx = 0U; u32KeyElementIdx < (uint32)CRYPTO_NUMBER_OF_KEY_ELEMENTS; u32KeyElementIdx++)
        {
            Crypto_au64KeyAssetPolicy[u32KeyElementIdx] = 0U;
        }
        Crypto_Util_InitJobQueues();
        eStatus = (Std_ReturnType)E_OK;
    }

    return eStatus;

}

Std_ReturnType Crypto_Hsm_DeInit(void)
{
    Std_ReturnType eStatus = (Std_ReturnType)E_NOT_OK;

    eStatus = Crypto_HsmDeInit();

    return eStatus;
}
/**
* @brief           Processes a job.
* @details         Tries to initiate a request to CSE to process a job. If CSE is busy and the job is async, it queues it.
*
* @param[in]       u32ObjectIdIdx    Ientifier of the Crypto Driver Object to be used for processing the job.
* @param[in]       pJob              Pointer to the job to be processed.
*
* @return          Result of the operation.
*                   Std_ReturnType
* @api
*
* @pre            Driver must be initialized.
*
*/
Std_ReturnType Crypto_Hsm_ProcessJob(uint32 u32ObjectIdx, Crypto_JobType* pJob)
{
    Std_ReturnType RetVal;
    boolean bQueuedJobsPresent;
    boolean bSameJobInProgress;

    SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    bQueuedJobsPresent = (boolean)(CRYPTO_JOB_QUEUE_NONE_U32 != Crypto_aObjectList[u32ObjectIdx]->u32HeadOfQueuedJobs);
    SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();

    if(CRYPTO_OPERATIONMODE_SINGLECALL == pJob->jobPrimitiveInputOutput.mode)
    {
        /*If Job is async and queue is empty, Job must be executed if current state is idle*/
        if(
            ( CRYPTO_PROCESSING_ASYNC == pJob->jobPrimitiveInfo->processingType ) && \
            ((boolean)TRUE == bQueuedJobsPresent)
          )
        {
            /* Try to queue the job */
            if((boolean)TRUE == Crypto_Util_QueueJob(u32ObjectIdx, pJob))
            {
                /* Set return value to E_OK, as the async job has been queued successfully for later processing */
                RetVal = (Std_ReturnType)E_OK;
            }
            else
            {
                /* Job could not be queued as the CDO queue is full */
                RetVal = (Std_ReturnType)CRYPTO_E_QUEUE_FULL;
            }
        }
        else
        {
            /* Try to send the job for processing to HSM */
            RetVal = Crypto_Hsm_ProcessOperation(pJob);
            /* If there was no channel available to process the request, check the type of the request (sync or async) */
            if((Std_ReturnType)CRYPTO_E_BUSY == RetVal)
            {
                if  (
                       ( CRYPTO_PROCESSING_ASYNC == pJob->jobPrimitiveInfo->processingType ) && \
                       ( 0U != Crypto_aObjectList[u32ObjectIdx]->u32CryptoQueueSize )
                    )
                {
                    /* Check if the async job has the same jobId with the currently processed job (req SWS_Crypto_00121), and if yes, bypass it from queuing */
                    SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
                    bSameJobInProgress = (boolean)(
                        ((boolean)TRUE == Crypto_Hsm_bCommandInProgress) && \
                        ((boolean)TRUE == Crypto_Hsm_bCommandInProgressIsAJob) && \
                        (NULL_PTR != Crypto_pJobInProgress) && \
                        (pJob->jobInfo->jobId == Crypto_pJobInProgress->jobInfo->jobId)
                    );
                    SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();

                    if((boolean)TRUE == bSameJobInProgress)
                    {
                         RetVal = (Std_ReturnType)E_NOT_OK;
                    }
                    else
                    {
                        /* Try to queue the job */
                        if((boolean)TRUE == Crypto_Util_QueueJob(u32ObjectIdx, pJob))
                        {
                            /* Set return value to E_OK, as the async job has been queued successfully for later processing */
                            RetVal = (Std_ReturnType)E_OK;
                        }
                        else
                        {
                            /* Job could not be queued as the CDO queue is full */
                            RetVal = (Std_ReturnType)CRYPTO_E_QUEUE_FULL;
                        }
                    }
                }
            }
        }

    }
    else
    {
        if ((pJob->jobPrimitiveInfo->primitiveInfo->service == CRYPTO_HASH) || \
            (pJob->jobPrimitiveInfo->primitiveInfo->service == CRYPTO_MACGENERATE) || \
            (pJob->jobPrimitiveInfo->primitiveInfo->service == CRYPTO_MACVERIFY)
        )
        {
            RetVal = Crypto_Hsm_ProcessOperation(pJob);
            if((Std_ReturnType)CRYPTO_E_BUSY == RetVal)
            {
                if  (
                       ( CRYPTO_PROCESSING_ASYNC == pJob->jobPrimitiveInfo->processingType ) && \
                       ( 0U != Crypto_aObjectList[u32ObjectIdx]->u32CryptoQueueSize )
                    )
                {
                    if((boolean)TRUE == Crypto_Util_QueueJob(u32ObjectIdx, pJob))
                    {
                        RetVal = (Std_ReturnType)E_OK;
                    }
                    else
                    {
                        RetVal = (Std_ReturnType)CRYPTO_E_QUEUE_FULL;
                    }
                }
            }
        }
        else
        {
            RetVal = (Std_ReturnType)E_NOT_OK;
        }
    }
    return RetVal;
}

/**
* @brief           Hsm Cancel command
* @details         Hsm Cancel command
*
* @param[in]       u32ObjectId - Holds the identifier of the Crypto Driver Object.
* @param[inout]    pJobInfo - Pointer to the jobInfo of the job to be canceled.
* @returns         Std_ReturnType
*                   E_OK: request succesful
*                   E_NOT_OK: request unsuccesful
*                   CRYPTO_E_JOB_CANCELED: The job has been cancelled but is still processed. No results will be returned to the application
* @api
*
* @pre            Driver must be initialized.
*
*/
Std_ReturnType Crypto_Hsm_CancelJob(uint32 u32ObjectId, Crypto_JobInfoType* pJobInfo)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_NOT_OK;
    boolean bCurrentJobMatches;

    /* Check if there is a processing command ongoing that is a job, matching the same id with the one requested to be canceled */
    SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    bCurrentJobMatches = (boolean)(
        ((boolean)TRUE == Crypto_Hsm_bCommandInProgress) && \
        ((boolean)TRUE == Crypto_Hsm_bCommandInProgressIsAJob) && \
        (NULL_PTR != Crypto_pJobInProgress) && \
        (pJobInfo->jobId == Crypto_pJobInProgress->jobInfo->jobId)
    );
    SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();

    if((boolean)TRUE == bCurrentJobMatches)
    {
        RetVal = CRYPTO_E_BUSY;
    }
    else
    {
        /* Check the job queue of the CDO pointed by u32ObjectIdIdx to see if a job with the same jobId can be found */
        RetVal = Crypto_Util_DequeueJob(u32ObjectId, pJobInfo);
    }

    return RetVal;
}

/**
* @brief           Main function
* @details         Main function - check for async jobs, then send jobs from the queue
*
* @param[in]       none
* @param[inout]    none
* @param[out]      none
* @returns         void
*
* @api
*
* @pre
*
*/
void Crypto_Hsm_MainFunction(void)
{
    boolean bJobSentToCseAndDequeued = (boolean)TRUE;
    boolean bQueuedJobFound;
    boolean bCompletedJobFound;
    Crypto_JobType* pJob;
    Crypto_JobType* pCompletedJob = NULL_PTR;
    Std_ReturnType HsmResponse;
    uint32 u32HeadOfQueuedJobs;
    uint32 u32ScannedObjects;
    boolean bHsmCommandIsCompleted = Crypto_Hsm_CommandIsCompleted();
    Crypto_ServiceInfoType eService;

    static uint32 u32ObjectIdIdx = 0U;

    /* Check if there is a processing job that has been finished */
    SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    bCompletedJobFound = (boolean)(
        ((boolean)TRUE == Crypto_Hsm_bCommandInProgress) && \
        ((boolean)TRUE == Crypto_Hsm_bCommandInProgressIsAJob) && \
        ((boolean)TRUE == bHsmCommandIsCompleted) && \
        (NULL_PTR != Crypto_pJobInProgress)
    );
    if ((boolean)TRUE == bCompletedJobFound)
    {
        pCompletedJob = Crypto_pJobInProgress;
        eService = pCompletedJob->jobPrimitiveInfo->primitiveInfo->service;
    }
    SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();

    if((boolean)TRUE == bCompletedJobFound)
    {
        HsmResponse = Crypto_Hsm_FinishOperation(pCompletedJob);
        if((CRYPTO_OPERATIONMODE_START != pCompletedJob->jobPrimitiveInputOutput.mode) && \
           (CRYPTO_OPERATIONMODE_UPDATE != pCompletedJob->jobPrimitiveInputOutput.mode) && \
           (CRYPTO_MACVERIFY == eService
            || AEAD_DECRYPT == eService
            || SIGNATURE_VERIFY == eService))
        {
            /* If the job is synchronous, fill the VerifyPtr in case the primitive was MacGenerate or AEAD Decrypt */
            Crypto_Hsm_FillVerifyPtr(pCompletedJob, HsmResponse);
        }

        SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
        /* No HSM command is currently processed */
        Crypto_Hsm_bCommandInProgress       = (boolean)FALSE;
        /* Reset also the flag that states that the currently processed command is a job */
        Crypto_Hsm_bCommandInProgressIsAJob = (boolean)FALSE;
        if (Crypto_pJobInProgress == pCompletedJob)
        {
            Crypto_pJobInProgress = NULL_PTR;
        }
        SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();

        /* Call the callback */
        CryIf_CallbackNotification(pCompletedJob, HsmResponse);
    }
    /* Keep looping while we manage to dequeue async jobs from any of the CDOs queues and send them to HSM */
    while((boolean)TRUE == bJobSentToCseAndDequeued)
   {
        bJobSentToCseAndDequeued = (boolean)FALSE;
        u32ScannedObjects = 0U;
        /* Try to take the first job from each CDO's queue of jobs and send it to HSM, in order to assure that jobs requests from all CDOs are sent being processed with the same priority */
        while(u32ScannedObjects < (uint32)CRYPTO_NUMBER_OF_DRIVER_OBJECTS)
        {
            SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
            bQueuedJobFound = (boolean)(CRYPTO_JOB_QUEUE_NONE_U32 != Crypto_aObjectList[u32ObjectIdIdx]->u32HeadOfQueuedJobs);
            if((boolean)TRUE == bQueuedJobFound)
            {
                u32HeadOfQueuedJobs = Crypto_aObjectList[u32ObjectIdIdx]->u32HeadOfQueuedJobs;
                /* Take the first job in the queue. The queue is already ordered by priority so the first job in queue has the highest priority */
                /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
                pJob                = (Crypto_JobType*)Crypto_aObjectList[u32ObjectIdIdx]->pQueuedJobs[u32HeadOfQueuedJobs].pJob;
            }
            SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();

            if((boolean)TRUE == bQueuedJobFound)
            {
                /* Try to send the job to HSM for processing */
                HsmResponse        = Crypto_Hsm_ProcessOperation(pJob);

                if((Std_ReturnType)CRYPTO_E_BUSY != HsmResponse)
                {
                    /* If return value is not E_OK, call the callback to inform the upper layers an error happened with the job */
                    if ((Std_ReturnType)E_OK != HsmResponse)
                    {
                        CryIf_CallbackNotification (pJob, HsmResponse);
                    }
                    /* If return value is not CRYPTO_E_BUSY, it means that a free channel was found and the request was send to HSM
                       Take the first queued job and put it back in the free jobs queue */
                    Crypto_Util_DequeueHeadJob(u32ObjectIdIdx);
                    /* Mark the job as being dequeued and sent to HSM for processing */
                    bJobSentToCseAndDequeued = (boolean)TRUE;
                    /* Pass to the queue of the next CDO */
                    u32ObjectIdIdx = (u32ObjectIdIdx+1U)%CRYPTO_NUMBER_OF_DRIVER_OBJECTS;
                }
                else
                {
                    /* Exit the inner while without updating the CDO, so that at next MainFunction call the current CDO has the chance to send again the job to HSM */
                    break;
                }
                break;
            }

            u32ObjectIdIdx = (u32ObjectIdIdx+1U)%CRYPTO_NUMBER_OF_DRIVER_OBJECTS;
            u32ScannedObjects++;
        }
   }
}

#if (CRYPTO_KEYS_EXIST == 1U)
/**
* @brief           Loads a key
* @details         Fills the descriptor for loading a key
*
* @param[in]       pKeyPtr - Address of the key to be loaded
* @param[in]       u32KeyLength - key length
* @param[inout]    none
* @param[out]      none
* @returns         Std_ReturnType
*                   E_OK: request succesful
*                   E_NOT_OK: request unsuccesful
*                   CRYPTO_E_SMALL_BUFFER - small buffer
*                   CRYPTO_E_KEY_READ_FAIL - failure in reading the key
*                   CRYPTO_E_KEY_WRITE_FAIL - failure in writing the key
*                   CRYPTO_E_KEY_NOT_AVAILABLE - key not available
*                   CRYPTO_E_KEY_NOT_VALID - invalid key
*                   CRYPTO_E_BUSY - busy
* @api
*
* @pre
*
*/
Std_ReturnType Crypto_Hsm_LoadKey(Crypto_KeyElementType* pKeyElement, const uint8* pKeyPtr, uint32 u32KeyLength)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_NOT_OK;
    uint8 u8ReceiveMessage;
    boolean bHsmIsBusy = Crypto_Hsm_Host_IsBusy();
    boolean bCommandReserved = (boolean)FALSE;

    SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    if(((boolean)FALSE == Crypto_Hsm_bCommandInProgress) && ((boolean)FALSE == bHsmIsBusy))
    {
        Crypto_Hsm_bCommandInProgress = (boolean)TRUE;
        bCommandReserved = (boolean)TRUE;
    }
    SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();

     /* Check there is no other command in execution */
    if((boolean)TRUE == bCommandReserved)
    {
        u8ReceiveMessage = Crypto_Hsm_Host_AesWrap(pKeyPtr, u32KeyLength, pKeyElement->pCryptoElementArray, &pKeyElement->u32CryptoKeyElementCipherSize, TRUE);
        /* If the command succeeded */
        if ( HSM_HOST_E_OK != u8ReceiveMessage )
        {
            RetVal = Crypto_Hsm_VerifyHsmResponse (u8ReceiveMessage);
        }
        /* If the command did not succeeded */
        else
        {
            RetVal = (Std_ReturnType)E_OK;
        }
        SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
        Crypto_Hsm_bCommandInProgress = (boolean)FALSE;
        SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    }
    /* If command is inprogress - return CRYPTO_E_BUSY */
    else
    {
        RetVal = (Std_ReturnType)CRYPTO_E_BUSY;
    }

    return RetVal;
}

/**
* @brief           Fills the hash descriptor
* @details         Configures the ExportExtendedRamKey descriptor
*
* @param[out]      pu32ResultLengthPtr: the length of the output buffer
* @param[out]      pu8ResultPtr: the address where the exported RAM key will be stored.
* @returns         Std_ReturnType
*                   E_OK: correct configuration of parameters
*                   E_NOT_OK: incorrect configuration of parameters: incorrect lengths
* @api
*
* @pre
*
*/
/**
* @violates @ref Crypto_hsm_c_REF_14 Violates MISRA 2004 Required Rule 8.10 could be made static
*/
Std_ReturnType Crypto_Hsm_ExportRamKey (Crypto_KeyElementType* pKeyElement, uint32* pu32ResultLengthPtr, uint8* pu8ResultPtr)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_NOT_OK;
    uint8 u8ReceiveMessage;
    boolean bHsmIsBusy = Crypto_Hsm_Host_IsBusy();
    boolean bCommandReserved = (boolean)FALSE;

    SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    if(((boolean)FALSE == Crypto_Hsm_bCommandInProgress) && ((boolean)FALSE == bHsmIsBusy))
    {
        Crypto_Hsm_bCommandInProgress = (boolean)TRUE;
        bCommandReserved = (boolean)TRUE;
    }
    SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();

     /* Check there is no other command in execution */
    if((boolean)TRUE == bCommandReserved)
    {
        u8ReceiveMessage = Crypto_Hsm_Host_AesWrap(pKeyElement->pCryptoElementArray, pKeyElement->u32CryptoKeyElementCipherSize, pu8ResultPtr, pu32ResultLengthPtr, FALSE);
        /* If the command succeeded */
        if ( HSM_HOST_E_OK != u8ReceiveMessage )
        {
            RetVal = Crypto_Hsm_VerifyHsmResponse (u8ReceiveMessage);
        }
        /* If the command did not succeeded */
        else
        {
            RetVal = (Std_ReturnType)E_OK;
        }
        SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
        Crypto_Hsm_bCommandInProgress = (boolean)FALSE;
        SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00();
    }
    /* If command is inprogress - return CRYPTO_E_BUSY */
    else
    {
        RetVal = (Std_ReturnType)CRYPTO_E_BUSY;
    }

    return RetVal;
    /*@violates @ref Crypto_hsm_c_REF_7 Violates MISRA 2004 Advisory Rule 16.7*/
}

/**
* @brief           Checks if a key element ID is valid
* @details         Checks if a key element ID is valid and present inside the required key
*
* @param[in]       u32KeyIndex -  index of the key containing the key element
* @param[in]       u32keyElementId - key element ID
* @returns         Crypto_VerifyKeyElementType
*
* @api
*
* @pre
*
*/
Crypto_VerifyKeyElementType Crypto_Hsm_VerifyKeyElementId (uint32 u32KeyIndex, uint32 u32keyElementId)
{
    Crypto_VerifyKeyElementType sVerifyKeyElement = {(Std_ReturnType)E_NOT_OK, 0U};
    uint32 u32Counter = 0U;
    sVerifyKeyElement.eFound = (Std_ReturnType)E_NOT_OK;

    for (u32Counter = 0U; ((u32Counter < Crypto_aKeyList[u32KeyIndex]->pCryptoKeyElementList->u32NoCryptoKeyElements) && ((Std_ReturnType)E_NOT_OK == sVerifyKeyElement.eFound)); u32Counter++)
    {
        /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
        if (u32keyElementId == Crypto_aKeyElementList[Crypto_aKeyList[u32KeyIndex]->pCryptoKeyElementList->u32CryptoKeyElements[u32Counter]]->u32CryptoKeyElementId)
        {
            sVerifyKeyElement.eFound = (Std_ReturnType)E_OK;
            /*@violates @ref Crypto_hsm_c_REF_5 Violates MISRA 2004 Required Rule 17.4, Array indexing shall be the only allowed form of pointer*/
            sVerifyKeyElement.u32Counter = Crypto_aKeyList[u32KeyIndex]->pCryptoKeyElementList->u32CryptoKeyElements[u32Counter];
        }
    }

    return sVerifyKeyElement;
}
#endif

/**
* @brief           Checks if a key ID is valid
* @details         Checks if a key ID is valid
*
* @param[in]       u32KeyId -  Id of the key
* @returns         Structure containing the response (E_OK or E_NOT_OK depending if the key is found or not). If the key is found, position in the array of key IDs is also returned
* @api
*
* @pre
*
*/
Crypto_VerifyKeyType Crypto_Hsm_VerifyKeyId (uint32 u32KeyId)
{
    Crypto_VerifyKeyType sVerifyKey = {(Std_ReturnType)E_NOT_OK, 0U};

#if (CRYPTO_KEYS_EXIST == 1U)
    uint32 u32Counter = 0U;

    sVerifyKey.eFound = (Std_ReturnType)E_NOT_OK;
    for ( u32Counter = 0U; ((u32Counter < CRYPTO_NUMBER_OF_KEYS) && ((Std_ReturnType)E_NOT_OK == sVerifyKey.eFound)); u32Counter++)
    {
        if (u32KeyId == Crypto_aKeyList[u32Counter]->u32CryptoKeyId) {
            sVerifyKey.eFound = (Std_ReturnType)E_OK;
            sVerifyKey.u32Counter = u32Counter;
        }
    }
#else
     sVerifyKey.eFound = (Std_ReturnType)E_NOT_OK;
    (void)u32KeyId;
#endif

    return sVerifyKey;
}

Std_ReturnType Crypto_Hsm_GenerateRamKeysRandom(Crypto_KeyElementType* pKeyElement, uint32 u32KeyLength)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_NOT_OK;
    uint8 u8ReceiveMessage;

    u8ReceiveMessage = Crypto_Hsm_Host_GetRandomNumber((uint32 *)pKeyElement->pCryptoElementArray, u32KeyLength, TRUE);
    /* If the command succeeded */
    if ( HSM_HOST_E_OK != u8ReceiveMessage )
    {
        RetVal = Crypto_Hsm_LoadKey(pKeyElement, pKeyElement->pCryptoElementArray, u32KeyLength);
        /* Store the actual size of the key element */
        if ( (Std_ReturnType)E_OK == RetVal )
        {
            pKeyElement->u32CryptoKeyElementActualSize = u32KeyLength;
        }
    }
    /* If the command did not succeeded */
    else
    {
        RetVal = (Std_ReturnType)E_OK;
    }

    return RetVal;
}

#if (CRYPTO_KEYS_EXIST == 1U)
#if (CRYPTO_KEY_DERIVE_EXIST == 1U)
Std_ReturnType Crypto_Hsm_DeriveKey(uint32 u32KeyIndex, Hsm_Host_DeriveKeyParams *pTargetKeyParams)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_NOT_OK;
    uint64 u64AssetPolicy = 0;
    uint32 u32PasswdKeyId;
    uint32 u32KeyId;
    Crypto_VerifyKeyType sVerifyKey = {(Std_ReturnType)E_NOT_OK, 0U};
    Crypto_VerifyKeyElementType sVerifyKeyElement = {(Std_ReturnType)E_NOT_OK, 0U};
    uint32 u32Counter = 0U;
    uint8 *pSalt = NULL_PTR;
    uint32 u32SaltLength = 0U;

    if (pTargetKeyParams != NULL_PTR)
    {
        sVerifyKey = Crypto_Hsm_VerifyKeyId (pTargetKeyParams->pCryptoKeyList->u32CryptoKeyId);
        if ( (Std_ReturnType)E_OK != sVerifyKey.eFound ) {
            return (Std_ReturnType)E_NOT_OK;
        }
        sVerifyKeyElement = Crypto_Hsm_VerifyKeyElementId(sVerifyKey.u32Counter, 1);
        if ( (Std_ReturnType)E_OK != sVerifyKeyElement.eFound ) {
            return (Std_ReturnType)E_NOT_OK;
        }
        u32Counter = sVerifyKeyElement.u32Counter;
        RetVal = Crypto_Hsm_GetDerivePasswdKey(u32KeyIndex, &u32PasswdKeyId);
        if (E_OK != RetVal) {
            return RetVal;
        }
        u64AssetPolicy = Crypto_Hsm_GetAssetPolicy(pTargetKeyParams);
        sVerifyKeyElement = Crypto_Hsm_VerifyKeyElementId(sVerifyKey.u32Counter, CRYPTO_KE_KEYDERIVATION_SALT);
        if ( (Std_ReturnType)E_OK  == sVerifyKeyElement.eFound )
        {
            pSalt = Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->pCryptoElementArray;
            u32SaltLength = Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize;
        } else {
            pSalt = NULL_PTR;
            u32SaltLength = 0U;
        }
        RetVal = Crypto_Hsm_Host_KeyDerive(u64AssetPolicy, pTargetKeyParams->u32DerivedKeySize, u32PasswdKeyId, pSalt, u32SaltLength, &u32KeyId);
        (void)Crypto_Hsm_Host_AssetFree(u32PasswdKeyId);
        RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);
        if ( (Std_ReturnType)E_OK == RetVal ) {
            Crypto_aKeyElementList[u32Counter]->u32CryptoKeyElementActualSize = pTargetKeyParams->u32DerivedKeySize;
            Crypto_aKeyElementList[u32Counter]->u32CryptoKeyAssetId = u32KeyId;
            Crypto_au64KeyAssetPolicy[u32Counter] = u64AssetPolicy;
        }
    } else {
        RetVal = (Std_ReturnType)E_NOT_OK;
    }

    return RetVal;
}

Std_ReturnType Crypto_Hsm_RtkDeriveKey(Hsm_Host_DeriveKeyParams *pTargetKeyParams)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_NOT_OK;
    uint64 u64AssetPolicy = 0;
    uint32 u32PasswdKeyId;
    uint32 u32KeyId;
    Crypto_VerifyKeyType sVerifyKey = {(Std_ReturnType)E_NOT_OK, 0U};
    Crypto_VerifyKeyElementType sVerifyKeyElement = {(Std_ReturnType)E_NOT_OK, 0U};
    uint32 u32Counter = 0U;
    uint8 *pSalt = NULL_PTR;
    uint32 u32SaltLength = 0U;

    if (pTargetKeyParams != NULL_PTR)
    {
        sVerifyKey = Crypto_Hsm_VerifyKeyId (pTargetKeyParams->pCryptoKeyList->u32CryptoKeyId);
        if ( (Std_ReturnType)E_OK != sVerifyKey.eFound ) {
            return (Std_ReturnType)E_NOT_OK;
        }
        sVerifyKeyElement = Crypto_Hsm_VerifyKeyElementId(sVerifyKey.u32Counter, 1);
        if ( (Std_ReturnType)E_OK != sVerifyKeyElement.eFound ) {
            return (Std_ReturnType)E_NOT_OK;
        }
        u32Counter = sVerifyKeyElement.u32Counter;
        RetVal = Crypto_Hsm_GetRtkDerivePasswdKey(&u32PasswdKeyId);
        if (E_OK != RetVal) {
            return RetVal;
        }
        u64AssetPolicy = Crypto_Hsm_GetAssetPolicy(pTargetKeyParams);
        sVerifyKeyElement = Crypto_Hsm_VerifyKeyElementId(sVerifyKey.u32Counter, CRYPTO_KE_KEYDERIVATION_SALT);
        if ( (Std_ReturnType)E_OK  == sVerifyKeyElement.eFound )
        {
            pSalt = Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->pCryptoElementArray;
            u32SaltLength = Crypto_aKeyElementList[sVerifyKeyElement.u32Counter]->u32CryptoKeyElementActualSize;
        } else {
            pSalt = NULL_PTR;
            u32SaltLength = 0U;
        }
        RetVal = Crypto_Hsm_Host_KeyDerive(u64AssetPolicy, pTargetKeyParams->u32DerivedKeySize, u32PasswdKeyId, pSalt, u32SaltLength, &u32KeyId);
        (void)Crypto_Hsm_Host_AssetFree(u32PasswdKeyId);
        RetVal = Crypto_Hsm_VerifyHsmResponse (RetVal);
        if ( (Std_ReturnType)E_OK == RetVal ) {
            Crypto_aKeyElementList[u32Counter]->u32CryptoKeyElementActualSize = pTargetKeyParams->u32DerivedKeySize;
            Crypto_aKeyElementList[u32Counter]->u32CryptoKeyAssetId = u32KeyId;
            Crypto_au64KeyAssetPolicy[u32Counter] = u64AssetPolicy;
        }
    } else {
        RetVal = (Std_ReturnType)E_NOT_OK;
    }

    return RetVal;
}
#endif
#endif

Std_ReturnType Crypto_Hsm_PersistedKeyBufferGet(uint8* pBufferPtr, uint32* pBufferSizePtr)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_NOT_OK;
#if (CRYPTO_KEYS_EXIST == 1U)
    uint32 u32Counter = 0U;
    uint32 u32TotalSize = 0U;

    for (u32Counter = 0U; (u32Counter < CRYPTO_NUMBER_OF_KEY_ELEMENTS); u32Counter++)
    {
        if (Crypto_aKeyElementList[u32Counter]->bCryptoKeyElementPersist == (boolean)TRUE) {
            if (u32TotalSize + Crypto_aKeyElementList[u32Counter]->u32CryptoKeyElementMaxSize > *pBufferSizePtr) {
                /* Buffer is not large enough */
                return (Std_ReturnType)E_NOT_OK;
            }
            (void)Crypto_Memcpy(Crypto_aKeyElementList[u32Counter]->pCryptoElementArray, pBufferPtr + u32TotalSize, Crypto_aKeyElementList[u32Counter]->u32CryptoKeyElementMaxSize);
            u32TotalSize += Crypto_aKeyElementList[u32Counter]->u32CryptoKeyElementMaxSize;
        }
    }
    if (u32TotalSize > 0U) {
        *pBufferSizePtr = u32TotalSize;
        RetVal = (Std_ReturnType)E_OK;
    } else {
        *pBufferSizePtr = 0U;
    }
#else
    (void)pBufferPtr;
    (void)pBufferSizePtr;
    RetVal = (Std_ReturnType)E_NOT_OK;
#endif

    return RetVal;
}

Std_ReturnType Crypto_Hsm_PersistedKeyBufferSet(const uint8* pBufferPtr, uint32 u32BufferSize)
{
    Std_ReturnType RetVal = (Std_ReturnType)E_NOT_OK;
#if (CRYPTO_KEYS_EXIST == 1U)
    uint32 u32Counter = 0U;
    uint32 u32TotalSize = 0U;

    for (u32Counter = 0U; (u32Counter < CRYPTO_NUMBER_OF_KEY_ELEMENTS); u32Counter++)
    {
        if (Crypto_aKeyElementList[u32Counter]->bCryptoKeyElementPersist == (boolean)TRUE) {
            if (u32TotalSize + Crypto_aKeyElementList[u32Counter]->u32CryptoKeyElementMaxSize > u32BufferSize) {
                /* Buffer is not large enough */
                return (Std_ReturnType)E_NOT_OK;
            }
            (void)Crypto_Memcpy((pBufferPtr + u32TotalSize), Crypto_aKeyElementList[u32Counter]->pCryptoElementArray, Crypto_aKeyElementList[u32Counter]->u32CryptoKeyElementMaxSize);
            u32TotalSize += Crypto_aKeyElementList[u32Counter]->u32CryptoKeyElementMaxSize;
        }
    }
    if ( (u32TotalSize > 0U) && (u32BufferSize == u32TotalSize) ) {
        RetVal = (Std_ReturnType)E_OK;
    } else {
        RetVal = (Std_ReturnType)E_NOT_OK;
    }
#else
    (void)pBufferPtr;
    (void)u32BufferSize;
    RetVal = (Std_ReturnType)E_NOT_OK;
#endif

    return RetVal;
}

Std_ReturnType Crypto_Hsm_OTPMonotonicCounterRead(uint32 *pCounterValue)
{
    Hsm_StatusType RetVal;

    RetVal = Crypto_Hsm_Host_OTPMonotonicCounterRead(pCounterValue);
    return Crypto_Hsm_VerifyHsmResponse(RetVal);
}

Std_ReturnType Crypto_Hsm_OTPMonotonicCounterIncrement(void)
{
    Hsm_StatusType RetVal;

    RetVal = Crypto_Hsm_Host_OTPMonotonicCounterIncrement();
    return Crypto_Hsm_VerifyHsmResponse(RetVal);
}
#define CRYPTO_STOP_SEC_CODE
/**
* @violates @ref Crypto_hsm_c_REF_3 Violates MISRA 2004 Required Rule 19.5, #include preceded by non preproc directives.
* @violates @ref Crypto_hsm_c_REF_4 Violates MISRA 2004 Advisory Rule 19.1, Repeated include file MemMap.h.
*/
#include "Crypto_MemMap.h"

#ifdef __cplusplus
}
#endif

/** @} */
