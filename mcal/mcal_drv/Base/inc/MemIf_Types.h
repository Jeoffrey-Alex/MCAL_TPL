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
 #ifndef MEMIF_TYPES_H
 #define MEMIF_TYPES_H

 #ifdef __cplusplus
 extern "C"{
 #endif

 /* ========================================================================== */
 /*                           Include Files                                    */
 /* ========================================================================== */


 /* ========================================================================== */
 /*                         Structures and Enums                               */
 /* ========================================================================== */

/**<
 *  @brief  MemIf Module Status Types.
 */
typedef enum MemIf_StatusType {
    MEMIF_UNINIT = 0U,
    /**< Module/Device Driver has not been initialized yet */
    MEMIF_IDLE,
    /**< Module/Device Driver is currently IDLE */
    MEMIF_BUSY,
    /**< Module/Device Driver is currently BUSY */
    MEMIF_BUSY_INTERNAL,
    /**< Module/Device Driver is busy with Internal management operations */
} MemIf_StatusType;

/**<
 *  @brief  MemIf Mode Types.
 */
typedef enum MemIf_ModeType {
    MEMIF_MODE_SLOW = 0U,
    /**< Module/Device Driver are working in slow mode */
    MEMIF_MODE_FAST,
    /**< Module/Device Driver are working in fast mode */
} MemIf_ModeType;

/**<
 *  @brief  MemIf Job Results Types.
 */
typedef enum MemIf_JobResultType {
    MEMIF_JOB_OK = 0U,
    /**< The job has been finished successfully */
    MEMIF_JOB_FAILED,
    /**< The job has not finished successfully */
    MEMIF_JOB_PENDING,
    /**< The job has not yet been finished */
    MEMIF_JOB_CANCELED,
    /**< The job has been canceled */
    MEMIF_BLOCK_INCONSISTENT,
    /**< The requested block is inconsistent or BLOCK not found*/
    MEMIF_BLOCK_INVALID,
    /**< The requested block has been marked invalid, operation cannot be performed */
} MemIf_JobResultType;

#ifdef __cplusplus
}
#endif

#endif /* MEMIF_TYPES_H */
