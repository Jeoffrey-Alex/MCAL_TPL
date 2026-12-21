/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Crc
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/

#ifndef CRC_CFG_H
#define CRC_CFG_H

/**
*   @file
*   @implements Crc_Cfg.h_Artifact
*   @addtogroup CRC_DRIVER_CONFIGURATION Crc Driver Configuration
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

#include "Platform_Types.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/** \brief Enable/disable CRC_8 algorithm */
#define CRC_8_MODE			(STD_ON)
/** \brief Enable/disable CRC_8H2F algorithm */
#define CRC_8H2F_MODE			(STD_ON)
/** \brief Enable/disable CRC_16 algorithm */
#define CRC_16_MODE			(STD_ON)
/** \brief Enable/disable CRC_16ARC algorithm */
#define CRC_16ARC_MODE			(STD_ON)
/** \brief Enable/disable CRC_32 algorithm */
#define CRC_32_MODE			(STD_ON)
/** \brief Enable/disable CRC_32P4 algorithm */
#define CRC_32P4_MODE			(STD_ON)
/** \brief Enable/disable CRC_64 algorithm */
#define CRC_64_MODE			(STD_ON)

/** \brief Enable/disable CRC synchronous API */
#define CRC_SYNC_API			(STD_ON)
/** \brief Enable/disable CRC asynchronous API */
#define CRC_ASYNC_API			(STD_ON)

/** @brief   Number of loops before returning CRC_E_TIMEOUT. **/
#define  CRC_TIMEOUT_LOOPS 1000U

/** @brief   Number of CRC AXI outstanding. **/
#define  CRC_OUTSTANDING   5UL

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
                                       GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* CRC_CFG_H */
