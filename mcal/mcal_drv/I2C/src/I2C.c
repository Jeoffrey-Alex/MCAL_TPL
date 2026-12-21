/**
*   @file    CDD_I2c.c
*   @version 1.0.0
*
*   @brief   AUTOSAR I2c - High level part of I2C driver.
*   @details This file contains the functions defined by AutoSAR.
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
* @section CDD_I2c_c_REF_1
* Violates MISRA 2004 Advisory Rule 19.1, #include statements in a file should only be preceded
* by other preprocessor directives or comments. AUTOSAR imposes the specification of the
* sections in which certain parts of the driver must be placed.
*
* @section CDD_I2c_c_REF_2
* Violates MISRA 2004 Required Rule 19.15, Precautions shall be taken in order to prevent the contents
* of a header file being included twice. This comes from the order of includes in the .c file and from
* include dependencies. As a safe approach, any file must include all its dependencies. Header files are
* already protected against double inclusions. The inclusion of MemMap.h is as per Autosar requirement
* MEMMAP003.
*
* @section CDD_I2c_c_REF_3
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure
* that 31 character significance and case sensitivity are supported for external identifiers.
* This violation is due to the requirement that requests to have
* a file version check.
*
* @section CDD_I2c_c_REF_4
* Violates MISRA 2004 Required Rule 8.10, Not required from Autosar specification.
*
* @section CDD_I2c_c_REF_5
* Violates MISRA 2004 Required Rule 8.7, Objects shall be defined at block scope if they are only accessed
* from within a single function
*
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "I2C.h"
#include "I2C_DW.h"
#include "I2C_Types.h"

#if (I2C_DEV_ERROR_DETECT == STD_ON)
  #include "Det.h"
#endif

#include "SchM_I2c.h"
#include "McalLib.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/


/*==================================================================================================
                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/

#define I2C_START_SEC_VAR_INIT_8
/**
* @violates @ref CDD_I2c_c_REF_1 #include statements in a file should only be preceded
* by other preprocessor directives or comments.
*
* @violates @ref CDD_I2c_c_REF_2 Precautions shall be taken in order to prevent the contents
* of a header file being included twice.
*/
#include "I2c_MemMap.h"


#if (I2C_DEV_ERROR_DETECT == STD_ON)
/**
* @brief          I2C driver status variable.
* @details        I2C driver state machine.
*/
static uint8 I2c_u8DriverStatus = I2C_UNINIT;
#endif

#define I2C_STOP_SEC_VAR_INIT_8

/**
* @violates @ref CDD_I2c_c_REF_1 #include statements in a file should only be preceded
* by other preprocessor directives or comments.
*
* @violates @ref CDD_I2c_c_REF_2 Precautions shall be taken in order to prevent the contents
* of a header file being included twice.
*/
#include "I2c_MemMap.h"

/*==================================================================================================
                                       GLOBAL CONSTANTS
==================================================================================================*/
#if (I2C_PRECOMPILE_SUPPORT == STD_ON)
#define I2C_START_SEC_CONFIG_DATA_UNSPECIFIED

/**
* @violates @ref CDD_I2c_c_REF_1 #include statements in a file should only be preceded
* by other preprocessor directives or comments.
*
* @violates @ref CDD_I2c_c_REF_2 Precautions shall be taken in order to prevent the contents
* of a header file being included twice.
*/
#include "I2c_MemMap.h"

/**
* @violates @ref CDD_I2c_c_REF_5 Object defined external because of autosar
*/

extern const I2C_MasterConfigType I2c_ChannelConfig;

#define I2C_STOP_SEC_CONFIG_DATA_UNSPECIFIED

/**
* @violates @ref CDD_I2c_c_REF_1 #include statements in a file should only be preceded
* by other preprocessor directives or comments.
*
* @violates @ref CDD_I2c_c_REF_2 Precautions shall be taken in order to prevent the contents
* of a header file being included twice.
*/
#include "I2c_MemMap.h"
#endif

/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/

/* put all I2c variables into defined section */
#define I2C_START_SEC_VAR_NO_INIT_UNSPECIFIED

/**
* @violates @ref CDD_I2c_c_REF_1 #include statements in a file should only be preceded
* by other preprocessor directives or comments.
*
* @violates @ref CDD_I2c_c_REF_2 Precautions shall be taken in order to prevent the contents
* of a header file being included twice.
*/
#include "I2c_MemMap.h"


#define I2C_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/**
* @violates @ref CDD_I2c_c_REF_1 #include statements in a file should only be preceded
* by other preprocessor directives or comments.
*
* @violates @ref CDD_I2c_c_REF_2 Precautions shall be taken in order to prevent the contents
* of a header file being included twice.
*/
#include "I2c_MemMap.h"

/* put all I2c variables into defined section */
#define I2C_START_SEC_VAR_INIT_UNSPECIFIED

/**
* @violates @ref CDD_I2c_c_REF_1 #include statements in a file should only be preceded
* by other preprocessor directives or comments.
*
* @violates @ref CDD_I2c_c_REF_2 Precautions shall be taken in order to prevent the contents
* of a header file being included twice.
*/
#include "I2c_MemMap.h"


#define I2C_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref CDD_I2c_c_REF_1 #include statements in a file should only be preceded
* by other preprocessor directives or comments.
*
* @violates @ref CDD_I2c_c_REF_2 Precautions shall be taken in order to prevent the contents
* of a header file being included twice.
*/
#include "I2c_MemMap.h"


/*==================================================================================================
                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
                                       LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/
/**
* @note put all I2C code into defined section
*/
#define I2C_START_SEC_CODE

/**
* @violates @ref CDD_I2c_c_REF_1 #include statements in a file should only be preceded
* by other preprocessor directives or comments.
*
* @violates @ref CDD_I2c_c_REF_2 Precautions shall be taken in order to prevent the contents
* of a header file being included twice.
*/
#include "I2c_MemMap.h"
/* PRQA S 2877 ++ */
/**
* @brief   Initializes the I2C module.
* @details This function performs software initialization of I2C
*          driver:
*          - Maps logical channels to hardware channels
*          - Initializes all channels
*          - Sets driver state machine to I2C_INIT.
*
* @param[in] pConfig        Pointer to I2C driver configuration set.
*
* @return  void
*
* @api
*
* @implements I2c_Init_Activity
*
* @note    Service ID: 0x00.
* @note    Synchronous, non re-entrant function.
*
*/
/**
* @violates @ref CDD_I2c_c_REF_4 All declarations and definitions of objects
* or functions at file scope shall have internal Linkage unless external Linkage is required.
*/
void I2c_Init(const I2C_MasterConfigType* pConfig)
{
#if (I2C_DEV_ERROR_DETECT == STD_ON)
    /* Check whether the I2C driver is in I2C_UNINIT state */
    if (I2C_UNINIT != I2c_u8DriverStatus)
    {
        /* I2C driver has been already initialized */
        (void)Det_ReportError((uint16)I2C_MODULE_ID,I2C_INSTANCE_ID,I2C_SID_INIT_ID,(uint8)I2C_E_BUSY);
    }

    if (NULL_PTR == pConfig)
    {
        /* Invalid pointer */
        (void)Det_ReportError((uint16)I2C_MODULE_ID,I2C_INSTANCE_ID,I2C_SID_INIT_ID,(uint8)I2C_E_INVALID_POINTER);
    }
#endif /* (I2C_DEV_ERROR_DETECT == STD_ON) */
        uint8 i = 0U;

        for(i =0; i< AXERA_I2C_CHANNEL_CONFIG; i++)
        {
            I2C_MasterModeInit(pConfig[i].I2c_HwUnit);
        }
#if (I2C_DEV_ERROR_DETECT == STD_ON)
    /* Update I2C driver status to I2C_INIT */
    I2c_u8DriverStatus = I2C_INIT;
#endif /* (I2C_DEV_ERROR_DETECT == STD_ON) */

}


void I2c_DeInit(const I2C_MasterConfigType* pConfig)
{
#if (I2C_DEV_ERROR_DETECT == STD_ON)
    if (I2C_INIT != I2c_u8DriverStatus)
    {
        /* I2C driver has been already initialized */
        (void)Det_ReportError((uint16)I2C_MODULE_ID, I2C_INSTANCE_ID, I2C_SID_DEINIT_ID, (uint8)I2C_E_UNINIT);
    }
    else
    {
#endif /* (I2C_DEV_ERROR_DETECT == STD_ON) */
    I2C_MasterModeDeInit(pConfig->I2c_HwUnit);

#if (I2C_DEV_ERROR_DETECT == STD_ON)
    /* Update I2C driver status to I2C_UNINIT */
    I2c_u8DriverStatus = I2C_UNINIT;
    }
#endif /* (I2C_DEV_ERROR_DETECT == STD_ON) */

}

Std_ReturnType I2c_Write(uint8 u8Channel,I2C_AddressType SlaveAddr,uint8* dataW,uint16 num_bytes,const I2C_HwChannelConfigType* pHwChanConfigSet)
{
    Std_ReturnType tempReturn = 0;

    #if (I2C_DEV_ERROR_DETECT == STD_ON)
    if (dataW == NULL_PTR)
    {
        (void)Det_ReportError((uint16)I2C_MODULE_ID, I2C_INSTANCE_ID, I2C_SID_WRITE_ID, (uint8)I2C_E_INVALID_POINTER);
    }
    if (u8Channel >= AXERA_I2C_CHANNEL_NUM)
    {
        (void)Det_ReportError((uint16)I2C_MODULE_ID, I2C_INSTANCE_ID, I2C_SID_WRITE_ID, (uint8)I2C_E_INVALID_CHANNEL);
    }

    if(I2c_u8DriverStatus !=I2C_INIT)
    {
        (void)Det_ReportError((uint16)I2C_MODULE_ID, I2C_INSTANCE_ID, I2C_SID_WRITE_ID, (uint8)I2C_E_UNINIT);
    }
    #endif
    volatile static I2C_Msg_Type i2c_write_msg[AXERA_I2C_CHANNEL_NUM][1];
    i2c_write_msg[u8Channel][0].buf = dataW;
    i2c_write_msg[u8Channel][0].len = num_bytes;
    i2c_write_msg[u8Channel][0].msg_flags =  I2C_MSG_WRITE | I2C_MSG_STOP;

    tempReturn = I2C_MasterTransfer_ISR(u8Channel,SlaveAddr,i2c_write_msg[u8Channel],1,pHwChanConfigSet);

    return tempReturn;
}

Std_ReturnType I2c_Read(uint8 u8Channel,I2C_AddressType SlaveAddr,uint8* pRegAddr,uint8 num_byte_regaddr,uint8* dataR,uint16 num_read,const I2C_HwChannelConfigType* pHwChanConfigSet)
{
    Std_ReturnType tempReturn = 0;
    #if (I2C_DEV_ERROR_DETECT == STD_ON)
    if (dataR == NULL_PTR)
    {
        (void)Det_ReportError((uint16)I2C_MODULE_ID, I2C_INSTANCE_ID, I2C_SID_READ_ID, (uint8)I2C_E_INVALID_POINTER);
    }
    if (u8Channel >= AXERA_I2C_CHANNEL_NUM)
    {
        (void)Det_ReportError((uint16)I2C_MODULE_ID, I2C_INSTANCE_ID, I2C_SID_READ_ID, (uint8)I2C_E_INVALID_CHANNEL);
    }

    if(I2c_u8DriverStatus !=I2C_INIT)
    {
        (void)Det_ReportError((uint16)I2C_MODULE_ID, I2C_INSTANCE_ID, I2C_SID_READ_ID, (uint8)I2C_E_UNINIT);
    }
    #endif
    volatile static I2C_Msg_Type i2c_read_msg[AXERA_I2C_CHANNEL_NUM][2];
    i2c_read_msg[u8Channel][0].buf = pRegAddr;
    i2c_read_msg[u8Channel][0].len = num_byte_regaddr;
    i2c_read_msg[u8Channel][0].msg_flags =I2C_MSG_WRITE;

    i2c_read_msg[u8Channel][1].buf = dataR;
    i2c_read_msg[u8Channel][1].len = num_read;
    i2c_read_msg[u8Channel][1].msg_flags =I2C_MSG_READ | I2C_MSG_STOP;

    tempReturn = I2C_MasterTransfer_ISR(u8Channel,SlaveAddr,&i2c_read_msg[u8Channel][0],2,pHwChanConfigSet);

    return tempReturn;
}

/* SDA or SCL line stuck, recovery by at most 9 clock */
void I2c_Recover(uint8 u8Channel,I2C_AddressType SlaveAddr,const I2C_HwChannelConfigType* pHwChanConfigSet)
{
    uint8 I2C_Dummy_Byte[1] = {0xFF};
    (void)I2c_Write(u8Channel,SlaveAddr,&I2C_Dummy_Byte[0],1,pHwChanConfigSet);
}

uint8 I2C_Mainfunction_Write(uint8 u8ChanIndex,I2C_AddressType SlaveAddr,uint8* dataW,uint16 num_bytes,const I2C_HwChannelConfigType* pHwChanConfigSet)
{
    uint8 Ret = 0;
    volatile static I2C_Msg_Type i2c_write_poll_msg[AXERA_I2C_CHANNEL_NUM][1];
    i2c_write_poll_msg[u8ChanIndex][0].buf = dataW;
    i2c_write_poll_msg[u8ChanIndex][0].len = num_bytes;
    i2c_write_poll_msg[u8ChanIndex][0].msg_flags =  I2C_MSG_WRITE | I2C_MSG_STOP;

    Ret = I2C_Master_Write_Poll(u8ChanIndex,SlaveAddr,i2c_write_poll_msg[u8ChanIndex],pHwChanConfigSet);
    return Ret;
}

uint8 I2C_Mainfunction_Read(uint8 u8ChanIndex,I2C_AddressType SlaveAddr,uint8* pRegAddr,uint8 num_byte_regaddr,uint8* dataR,uint16 num_read,const I2C_HwChannelConfigType* pHwChanConfigSet)
{
    uint8 Ret = 0;
    volatile static I2C_Msg_Type i2c_read_poll_msg[AXERA_I2C_CHANNEL_NUM][2];
    i2c_read_poll_msg[u8ChanIndex][0].buf = pRegAddr;
    i2c_read_poll_msg[u8ChanIndex][0].len = num_byte_regaddr;
    i2c_read_poll_msg[u8ChanIndex][0].msg_flags =  I2C_MSG_WRITE;

    i2c_read_poll_msg[u8ChanIndex][1].buf = dataR;
    i2c_read_poll_msg[u8ChanIndex][1].len = num_read;
    i2c_read_poll_msg[u8ChanIndex][1].msg_flags =  I2C_MSG_READ | I2C_MSG_STOP;
    Ret = I2C_Master_Write_Poll(u8ChanIndex,SlaveAddr,&i2c_read_poll_msg[u8ChanIndex][0],pHwChanConfigSet);
    if(Ret == 0U)
    {
        Ret = I2C_Master_Read_Poll(u8ChanIndex,&i2c_read_poll_msg[u8ChanIndex][1]);
    }
    return Ret;
}

#if (I2C_VERSION_INFO_API == STD_ON)
/**
* @brief   Returns the version information of this module.
* @details The version information includes:
*
*          - Two bytes for the Vendor ID
*          - Two bytes for the Module ID
*          - One byte  for the Instance ID
*          - Three bytes version number. The numbering shall be vendor
*            specific: it consists of:
*
*             - The major, the minor and the patch version number of
*               the module;
*             - The AUTOSAR specification version number shall not
*               be included. The AUTOSAR specification version number is
*               checked during compile time and therefore not required
*               in this API.
*
* @param[in,out] pVersionInfo   Pointer for storing the version information
*                               of this module.
*
* @return                  void.
*
* @api
*
* @implements I2c_GetVersionInfo_Activity
*
* @pre            Preconditions as text description. Optional tag.
*
* @note    Service ID: 0x0A.
* @note    Synchronous, non re-entrant function.
*
*/
/**
* @violates @ref CDD_I2c_c_REF_4 All declarations and definitions of objects
* or functions at file scope shall have internal Linkage unless external Linkage is required.
*/
void I2c_GetVersionInfo (Std_VersionInfoType* pVersionInfo)
{
#if( I2C_DEV_ERROR_DETECT == STD_ON )
    if( NULL_PTR == pVersionInfo )
    {
        (void)Det_ReportError((uint16)I2C_MODULE_ID,I2C_INSTANCE_ID,I2C_SID_GETVERSIONINFO_ID, (uint8) I2C_E_INVALID_POINTER);
    }
    else
    {
#endif /* I2C_DEV_ERROR_DETECT == STD_ON */
        (pVersionInfo)->vendorID = (uint16) I2C_VENDOR_ID;
        (pVersionInfo)->moduleID = (uint8) I2C_MODULE_ID;
        (pVersionInfo)->sw_major_version = (uint8) I2C_SW_MAJOR_VERSION;
        (pVersionInfo)->sw_minor_version = (uint8) I2C_SW_MINOR_VERSION;
        (pVersionInfo)->sw_patch_version = (uint8) I2C_SW_PATCH_VERSION;
#if( I2C_DEV_ERROR_DETECT == STD_ON )
    }
#endif /* I2C_DEV_ERROR_DETECT == STD_ON */
}
#endif /* I2C_VERSION_INFO_API == STD_ON */
/* PRQA S 2877 -- */
#define I2C_STOP_SEC_CODE

/**
* @violates @ref CDD_I2c_c_REF_1 #include statements in a file should only be preceded
* by other preprocessor directives or comments.
*
* @violates @ref CDD_I2c_c_REF_2 Precautions shall be taken in order to prevent the contents
* of a header file being included twice.
*/
#include "I2c_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */
