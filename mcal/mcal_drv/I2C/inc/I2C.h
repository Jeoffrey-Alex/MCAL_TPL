/**
*   @file    CDD_I2c.h
*   @implements CDD_I2c.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR I2c - High level header of I2C driver.
*   @details This file contains declarations of the functions defined by AutoSAR.
*
*   @addtogroup I2C
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : I2C_DW
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef CDD_I2C_H
#define CDD_I2C_H

#ifdef __cplusplus
extern "C"
{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters. The used compilers use more than 31 chars for
* identifiers.
*
* @section I2c_h_REF_1
* Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken
* in order to prevent the contents of a header file being included twice.
* This comes from the order of includes in the .c file and from
* include dependencies. As a safe approach, any file must include all
* its dependencies. Header files are already protected against double
* inclusions. The inclusion of MemMap.h is as per Autosar
* requirement MEMMAP003.
*
* @section I2c_h_REF_2
* Violates MISRA 2004 Required Rule 1.4, The compiler shall
* be checked to ensure that 31 character significance and
* case sensitivity are supported for external identifiers.
* This violation is due to the requirement that requests to have
* a file version check.
*
* @section I2c_h_REF_3
* Violates MISRA 2004 Advisory Rule 19.1, #include statements in a file should only be preceded
* by other preprocessor directives or comments. AUTOSAR imposes the specification of the
* sections in which certain parts of the driver must be placed.
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

#include "Mcal.h"
#include "I2C_Cfg.h"
#include "I2C_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define I2C_VENDOR_ID                      212
#define I2C_MODULE_ID                      255
#define I2C_AR_RELEASE_MAJOR_VERSION       4
#define I2C_AR_RELEASE_MINOR_VERSION       4
#define I2C_AR_RELEASE_REVISION_VERSION    0
#define I2C_SW_MAJOR_VERSION               1
#define I2C_SW_MINOR_VERSION               0
#define I2C_SW_PATCH_VERSION               0
/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       DEFINES AND MACROS
==================================================================================================*/
/* I2C module instance id */
#define     I2C_INSTANCE_ID                 ((uint8)0U)
/* I2C module servive API id */
#define    I2C_SID_INIT_ID                  ((uint8)0x00U)
#define    I2C_SID_DEINIT_ID                ((uint8)0x01U)
#define    I2C_SID_WRITE_ID                 ((uint8)0x02U)
#define    I2C_SID_READ_ID                  ((uint8)0x03U)
#define    I2C_SID_RECOVER_ID               ((uint8)0x04U)
#define    I2C_SID_GETVERSIONINFO_ID        ((uint8)0x05U)

/*==================================================================================================
                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

#if (I2C_PRECOMPILE_SUPPORT == STD_OFF)

#define I2C_START_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref I2c_h_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
* @violates @ref I2c_h_REF_3 MISRA 2004 Advisory Rule 19.1, only preprocessor
* statements and comments before '#include'
*/
#include "I2c_MemMap.h"


#define I2C_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref I2c_h_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
* @violates @ref I2c_h_REF_3 MISRA 2004 Advisory Rule 19.1, only preprocessor
* statements and comments before '#include'
*/
#include "I2c_MemMap.h"

#endif


#define I2C_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref I2c_h_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
* @violates @ref I2c_h_REF_3 MISRA 2004 Advisory Rule 19.1, only preprocessor
* statements and comments before '#include'
*/
#include "I2c_MemMap.h"


#define I2C_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref I2c_h_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
* @violates @ref I2c_h_REF_3 MISRA 2004 Advisory Rule 19.1, only preprocessor
* statements and comments before '#include'
*/
#include "I2c_MemMap.h"

#define I2C_START_SEC_VAR_NO_INIT_UNSPECIFIED

/**
* @violates @ref I2c_h_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
* @violates @ref I2c_h_REF_3 MISRA 2004 Advisory Rule 19.1, only preprocessor
* statements and comments before '#include'
*/
#include "I2c_MemMap.h"

#define I2C_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/**
* @violates @ref I2c_h_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
* @violates @ref I2c_h_REF_3 MISRA 2004 Advisory Rule 19.1, only preprocessor
* statements and comments before '#include'
*/
#include "I2c_MemMap.h"

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define I2C_START_SEC_CODE

/**
* @violates @ref I2c_h_REF_1 Precautions shall be taken in order to prevent the contents
* of a header file being included twice.
*/
#include "I2c_MemMap.h"

void I2c_Init(const I2C_MasterConfigType* pConfig);

void I2c_DeInit(const I2C_MasterConfigType* pConfig);

/*I2C WRITE INTERRUPT MODE*/
Std_ReturnType I2c_Write(uint8 u8Channel,I2C_AddressType SlaveAddr,uint8* dataW,uint16 num_bytes,const I2C_HwChannelConfigType* pHwChanConfigSet);

/*I2C READ INTERRUPT MODE*/
Std_ReturnType I2c_Read(uint8 u8Channel,I2C_AddressType SlaveAddr,uint8* pRegAddr,uint8 num_byte_regaddr,uint8* dataR,uint16 num_read,const I2C_HwChannelConfigType* pHwChanConfigSet);

/*I2C RECOVERY INTERRUPT MODE*/
void I2c_Recover(uint8 u8Channel,I2C_AddressType SlaveAddr,const I2C_HwChannelConfigType* pHwChanConfigSet);

/*I2C WRITE POLL MODE*/
uint8 I2C_Mainfunction_Write(uint8 u8ChanIndex,I2C_AddressType SlaveAddr,uint8* dataW,uint16 num_bytes,const I2C_HwChannelConfigType* pHwChanConfigSet);

/*I2C READ POLL MODE*/
uint8 I2C_Mainfunction_Read(uint8 u8ChanIndex,I2C_AddressType SlaveAddr,uint8* pRegAddr,uint8 num_byte_regaddr,uint8* dataR,uint16 num_read,const I2C_HwChannelConfigType* pHwChanConfigSet);


#if (I2C_VERSION_INFO_API == STD_ON)
void I2c_GetVersionInfo (Std_VersionInfoType* pVersionInfo);
#endif  /* #if I2C_VERSION_INFO_API == STD_ON */

#define I2C_STOP_SEC_CODE
/**
* @violates @ref I2c_h_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
* @violates @ref I2c_h_REF_3 MISRA 2004 Advisory Rule 19.1, only preprocessor
* statements and comments before '#include'
*/
#include "I2c_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* CDD_I2C_H */

/** @} */
