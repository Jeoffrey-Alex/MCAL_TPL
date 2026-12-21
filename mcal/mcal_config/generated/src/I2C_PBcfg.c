/**
*   @file    CDD_I2c_PBcfg.c
*   @version 1.0.0
*
*   @brief   AUTOSAR I2c - Data structures for the I2c driver.
*   @details Post build structure configurations for the driver initialization.
*
*   @addtogroup I2c
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.3 MCAL
*   Platform             : M57
*   Peripheral           : LPI2C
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
* @section CDD_I2c_PBcfg_c_REF_1
* Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h,  Precautions shall be
* taken in order to prevent the contents of a header file being included twice This is not a violation
* since all header files are protected against multiple inclusions
*
* @section CDD_I2c_PBcfg_c_REF_2
* Violates MISRA 2004 Advisory Rule 19.1, only preprocessor statements and comments
* before '#include' MemMap.h included after each section define in order to set the current memory section
*
* @section CDD_I2c_PBcfg_c_REF_3
* Violates MISRA 2004 Required Rule 8.10, All declarations and definitions of objects or functions
* at file scope shall have internal linkage unless external linkage is required.
*
* @section CDD_I2c_PBcfg_c_REF_4
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure that 31
* character significance and case sensitivity are supported for external identifiers.
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters. The used compilers use more than 31 chars for
* identifiers.
*/

/*==================================================================================================
                                         INCLUDE FILES
 1) system and project includes
 2) needed interfaces from external units
 3) internal and external interfaces from this unit
==================================================================================================*/
#include "I2C.h"
#include "I2C_Cfg.h"
#include "Reg_eSys_I2CDW.h"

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


#define I2C_START_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref CDD_I2c_PBcfg_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
* @violates @ref CDD_I2c_PBcfg_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor
* statements and comments before '#include'
*/
#include "I2c_MemMap.h"

/**
* @brief        Definition of LPI2C hardware channel structure.
* @details      Configures the hardware peripheral of a LPI2C channel.
*               Configuration set by calling I2c_Init() API.
*/
/** @violates @ref CDD_I2c_c_REF_4 MISRA 2004 Required Rule 1.4, 31 character significance */

/*i2c_hcnt and i2c_lcnt calcaulte templte
1. I2C_CLK = 200Mhz;
2. I2C_SS = 500Khz;
3. Set IC_FS_ SPKLEN=10
calculate:
I2C_CLK = 200Mhz  -> ic_clk peroid = 5ns
I2C_SS = 500Khz -> SCL clk peroid = 2000ns -> high peroid = 1000ns low peroid = 1000ns

(SS_SCL_HCNT+10+7)*5(ns) =1000(ns) -> SS_SCL_HCNT = 183
(SS_SCL_LCNT+1)*5(ns)=1000(ns) -> SS_SCL_LCNT = 199

calculate by I2C_SpeedModeCalc when i2c_speed_set is I2C_SPEED_SET_100k
calculate by I2C_SpeedModeCalc when i2c_speed_set is I2C_SPEED_SET_400k
calculate by I2C_SpeedModeCalc when i2c_speed_set is I2C_SPEED_SET_1M

calculate by User when i2c_speed_set is I2C_SPEED_SET_3M
calculate by User when i2c_speed_set is I2C_SPEED_SET_USER
*/
extern void I2C_2_transfer_Done(void* pPara); // user defined function to handle transfer done interrupt
/*MPQ3432 500K */

static I2C_HwChannelConfigType  I2C_2_Externel_Dev_Config[I2C_2_EXDEV_MODE_CONFIG_NUM] =
{
    {
        .i2c_speed_set = I2C_SPEED_SET_400k,
        .i2c_addr_mode = I2C_ADDR_7BIT,
        .i2c_hcnt = 183, //not need calculate by user here
        .i2c_lcnt = 199, //not need calculate by user here
        .i2c_transfer_finish_user_define = I2C_2_transfer_Done,
    }
};

/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
                                       GLOBAL CONSTANTS
==================================================================================================*/

/**
* @brief        Definition of I2c hardware channel structure.
* @details      Configures the hardware peripheral of an I2c channel.
*               Configuration set by calling I2c_Init() API.
*/
const I2C_MasterConfigType I2c_ChannelConfig[AXERA_I2C_CHANNEL_CONFIG] =
{
    /* Start of I2c_ChannelConfig[0]*/
    {
        /* The hardware channel ID. */
        (uint8)AXERA_I2C_2,
        &I2C_2_Externel_Dev_Config[0]
    }/* end of I2c_ChannelConfigPB0[0]. */
};


#define I2C_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref CDD_I2c_PBcfg_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
* @violates @ref CDD_I2c_PBcfg_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor
* statements and comments before '#include'
*/
#include "I2c_MemMap.h"

/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
                                       LOCAL FUNCTIONS
==================================================================================================*/


/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */

