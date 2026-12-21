/**
*   @file    Reg_eSys.h
*   @version 1.0.0
*
*   @brief   AUTOSAR Base - BIP Memory and DMA mapping.
*   @details Memory mapping of the IP modules and DMA channels present on the M57
*            hardware platform.
*
*   @addtogroup BASE_COMPONENT
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : none
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/
/**
* @file        Reg_eSys.h
*
*/

/**
* @page misra_violations MISRA-C:2004 violations
*
* @section Reg_eSys_h_REF_1
* Violates MISRA 2004 Required Rule 19.15, Repeated include file
* This comes from the order of includes in the .c file and from include dependencies. As a safe
* approach, any file must include all its dependencies. Header files are already protected against
* double inclusions.
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely on the
* significance of more than 31 characters.The used compilers use more than 31 chars for
* identifiers.
*
* @section [global]
* Violates MISRA 2004 Required Rule 20.2, The names of standard library macros, objects and functions
* shall not be reused. The driver needs to use defines starting with letter E.
*/

#ifndef REG_ESYS_H
#define REG_ESYS_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                         INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/**
* @file        Reg_eSys.h
* @brief Include platform types
* @violates @ref Reg_eSys_h_REF_1 MISRA 2004 Required Rule 19.15, Repeated include file
*/
#include "Platform_Types.h"


/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define REG_ESYS_VENDOR_ID                    212
#define REG_ESYS_MODULE_ID                    0
#define REG_ESYS_AR_RELEASE_MAJOR_VERSION     4
#define REG_ESYS_AR_RELEASE_MINOR_VERSION     4
#define REG_ESYS_AR_RELEASE_REVISION_VERSION  0
#define REG_ESYS_SW_MAJOR_VERSION             1
#define REG_ESYS_SW_MINOR_VERSION             0
#define REG_ESYS_SW_PATCH_VERSION             0

/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/
/**
@brief  Internal OCM
@details M57 System Memory Map
*/
#define AXERA_OCM_BASEADDR                   ((uint32)0x00200000UL)

/**
@brief  Internal OCM
@details M57 System Memory Map
*/
#define AXERA_IRAM_BASEADDR                  ((uint32)0x00400000UL)

/**
@brief  Internal MCU0_SLV
@details M57 System Memory Map
*/
#define AXERA_MCU0_SLV_BASEADDR              ((uint32)0x00440000UL)

/**
@brief  Internal MCU1_SLV
@details M57 System Memory Map
*/
#define AXERA_MCU1_SLV_BASEADDR              ((uint32)0x00480000UL)

/**
@brief  Internal GIC400_1
@details M57 System Memory Map
*/
#define AXERA_GIC400_1_BASEADDR              ((uint32)0x00500000UL)

/**
@brief  Internal GIC400_2
@details M57 System Memory Map
*/
#define AXERA_GIC400_2_BASEADDR              ((uint32)0x00508000UL)

/**
@brief  Internal QSPI
@details M57 System Memory Map
*/
#define AXERA_QSPI_BASEADDR                  ((uint32)0x0051F000UL)

/**
@brief  Internal SPI_SLV_0
@details M57 System Memory Map
*/
#define AXERA_SPI_SLV_0_BASEADDR             ((uint32)0x00520000UL)

/**
@brief  Internal RGMII_0
@details M57 System Memory Map
*/
#define AXERA_RGMII_0_BASEADDR               ((uint32)0x00534000UL)

/**
@brief  Internal SW_INT_1
@details M57 System Memory Map
*/
#define AXERA_SW_INT_1_BASEADDR              ((uint32)0x00538000UL)

/**
@brief  Internal PWM_1
@details M57 System Memory Map
*/
#define AXERA_PWM_1_BASEADDR                 ((uint32)0x00539000UL)

/**
@brief  Internal axera_sync_timestamp_0
@details M57 System Memory Map
*/
#define AXERA_SYNC_TIMESTAMP_BASEADDR        ((uint32)0x0053A000UL)

/**
@brief  Internal axi_addr_remap_0
@details M57 System Memory Map
*/
#define AXERA_REMAP_0_BASEADDR               ((uint32)0x0053C000UL)

/**
@brief  Internal axi_addr_remap_1
@details M57 System Memory Map
*/
#define AXERA_REMAP_1_BASEADDR               ((uint32)0x0053E000UL)

/**
@brief  Internal DMA_1
@details M57 System Memory Map
*/
#define AXERA_DMA_1_BASEADDR                 ((uint32)0x00550000UL)

/**
@brief  Internal DMA_PER_2
@details M57 System Memory Map
*/
#define AXERA_DMA_PER_2_BASEADDR             ((uint32)0x00551000UL)

/**
@brief  Internal CRC_ENGINE_1
@details M57 System Memory Map
*/
#define AXERA_CRC_1_BASEADDR                 ((uint32)0x00552000UL)

/**
@brief  Internal ECM_8
@details M57 System Memory Map
*/
#define AXERA_ECM_8_BASEADDR                 ((uint32)0x00554000UL)

/**
@brief  Internal SEC_GLB_1
@details M57 System Memory Map
*/
#define AXERA_SEC_GLB_1_BASEADDR             ((uint32)0x00558000UL)

/**
@brief  Internal PWM_2
@details M57 System Memory Map
*/
#define AXERA_PWM_2_BASEADDR                 ((uint32)0x00559000UL)

/**
@brief  Internal ECAP
@details M57 System Memory Map
*/
#define AXERA_ECAP_BASEADDR                  ((uint32)0x0055A000UL)

/**
@brief  Internal ISO_S_0
@details M57 System Memory Map
*/
#define AXERA_ISO_S_0_BASEADDR              ((uint32)0x00568000UL)

/**
@brief  Internal ISO_S_1
@details M57 System Memory Map
*/
#define AXERA_ISO_S_1_BASEADDR              ((uint32)0x0056C000UL)

/**
@brief  Internal ISO_M_7
@details M57 System Memory Map
*/
#define AXERA_ISO_M_7_BASEADDR              ((uint32)0x00570000UL)

/**
@brief  Internal ISO_M_9
@details M57 System Memory Map
*/
#define AXERA_ISO_M_9_BASEADDR              ((uint32)0x00578000UL)

/**
@brief  Internal ISO_M_10
@details M57 System Memory Map
*/
#define AXERA_ISO_M_10_BASEADDR             ((uint32)0x0057C000UL)

/**
@brief  Internal WRAP_CK_RST
@details M57 System Memory Map
*/
#define AXERA_WRAP_CK_RST_BASEADDR           ((uint32)0x00600000UL)

/**
@brief SAFETY  GLB
@details M57 System Memory Map
*/
#define AXERA_SAFETY_SYS_GLB_BASEADDR        ((uint32)0x00601000UL)

/**
@brief Internal Uart0
@details M57 System Memory Map
*/
#define AXERA_UART_0_BASEADDR                ((uint32)0x00602000UL)

/**
@brief  Internal CAN_2
@details M57 System Memory Map
*/
#define AXERA_CAN_2_BASEADDR                 ((uint32)0x00608000UL)

/**
@brief  Internal CAN_3
@details M57 System Memory Map
*/
#define AXERA_CAN_3_BASEADDR                 ((uint32)0x0060C000UL)

/**
@brief  Internal SPI_M_1
@details M57 System Memory Map
*/
#define AXERA_SPI_M_1_BASEADDR               ((uint32)0x00610000UL)

/**
@brief  Internal SPI_M_2
@details M57 System Memory Map
*/
#define AXERA_SPI_M_2_BASEADDR               ((uint32)0x00611000UL)

/**
@brief  Internal SPI_M_3
@details M57 System Memory Map
*/
#define AXERA_SPI_M_3_BASEADDR               ((uint32)0x00612000UL)

/**
@brief  Internal I2C_2
@details M57 System Memory Map
*/
#define AXERA_I2C_2_BASEADDR                 ((uint32)0x00613000UL)

/**
@brief  Internal CE
@details M57 System Memory Map
*/
#define AXERA_CE_BASEADDR                    ((uint32)0x00680000UL)

/**
@brief  Internal MAILBOX_1
@details M57 System Memory Map
*/
#define AXERA_MAILBOX_1_BASEADDR             ((uint32)0x006A0000UL)

/**
@brief  Internal SPINLOCK_1
@details M57 System Memory Map
*/
#define AXERA_SPINLOCK_1_BASEADDR             ((uint32)0x006A1000UL)

/**
@brief  Internal EFS_CTRL_0
@details M57 System Memory Map
*/
#define AXERA_EFS_CTRL_0_BASEADDR             ((uint32)0x006C0000UL)

/**
@brief  Internal EFS_CTRL_1
@details M57 System Memory Map
*/
#define AXERA_EFS_CTRL_1_BASEADDR             ((uint32)0x006C1000UL)

/**
@brief  Internal PLL_CTRL_0
@details M57 System Memory Map
*/
#define AXERA_PLL_CTRL_0_BASEADDR             ((uint32)0x006C2000UL)

/**
@brief  Internal THM_CTRL
@details M57 System Memory Map
*/
#define AXERA_THM_CTRL_BASEADDR               ((uint32)0x006C3000UL)

/**
@brief  Internal FCU
@details M57 System Memory Map
*/
#define AXERA_FCU_BASEADDR                    ((uint32)0x006C4000UL)

/**
@brief  Internal WWDT_4
@details M57 System Memory Map
*/
#define AXERA_WWDT_4_BASEADDR                ((uint32)0x006C5000UL)

/**
@brief  Internal WWDT_5
@details M57 System Memory Map
*/
#define AXERA_WWDT_5_BASEADDR                ((uint32)0x006C6000UL)

/**
@brief  Internal TIMER32_4
@details M57 System Memory Map
*/
#define AXERA_TIMER32_4_BASEADDR             ((uint32)0x006C7000UL)

/**
@brief  Internal TIMER32_5
@details M57 System Memory Map
*/
#define AXERA_TIMER32_5_BASEADDR             ((uint32)0x006C8000UL)

/**
@brief  Internal TIMER32_6
@details M57 System Memory Map
*/
#define AXERA_TIMER32_6_BASEADDR             ((uint32)0x006C9000UL)

/**
@brief  Internal TIMER32_7
@details M57 System Memory Map
*/
#define AXERA_TIMER32_7_BASEADDR             ((uint32)0x006CA000UL)

/**
@brief  Internal TIMER32_8
@details M57 System Memory Map
*/
#define AXERA_TIMER32_8_BASEADDR             ((uint32)0x006CB000UL)

/**
@brief  Internal TIMER32_9
@details M57 System Memory Map
*/
#define AXERA_TIMER32_9_BASEADDR             ((uint32)0x006CC000UL)

/**
@brief  Internal TIMER32_10
@details M57 System Memory Map
*/
#define AXERA_TIMER32_10_BASEADDR            ((uint32)0x006CD000UL)

/**
@brief  Internal TIMER32_11
@details M57 System Memory Map
*/
#define AXERA_TIMER32_11_BASEADDR            ((uint32)0x006CE000UL)

/**
@brief  Internal GLB_AON
@details M57 System Memory Map
*/
#define AXERA_GLB_AON_BASEADDR               ((uint32)0x006CF000UL)

/**
@brief  Internal PIN_REG_G0
@details M57 System Memory Map
*/
#define AXERA_PIN_REG_G0_BASEADDR            ((uint32)0x006D0000UL)

/**
@brief  Internal PIN_REG_G1
@details M57 System Memory Map
*/
#define AXERA_PIN_REG_G1_BASEADDR            ((uint32)0x006D0200UL)

/**
@brief  Internal PIN_REG_G2
@details M57 System Memory Map
*/
#define AXERA_PIN_REG_G2_BASEADDR            ((uint32)0x006D0400UL)

/**
@brief  Internal PIN_REG_G3
@details M57 System Memory Map
*/
#define AXERA_PIN_REG_G3_BASEADDR            ((uint32)0x006D0600UL)

/**
@brief  Internal PIN_REG_G4
@details M57 System Memory Map
*/
#define AXERA_PIN_REG_G4_BASEADDR            ((uint32)0x006D0800UL)

/**
@brief  Internal PIN_REG_G5
@details M57 System Memory Map
*/
#define AXERA_PIN_REG_G5_BASEADDR            ((uint32)0x006D0A00UL)

/**
@brief  Internal PIN_REG_G6
@details M57 System Memory Map
*/
#define AXERA_PIN_REG_G6_BASEADDR            ((uint32)0x006D0C00UL)

/**
@brief  Internal TOP_CK_RST
@details M57 System Memory Map
*/
#define AXERA_TOP_CK_RST_BASEADDR            ((uint32)0x006D2000UL)

/**
@brief  Internal PMU
@details M57 System Memory Map
*/
#define AXERA_PMU_BASEADDR                   ((uint32)0x006D4000UL)

/**
@brief  Internal CLK_MONITOR_1
@details M57 System Memory Map
*/
#define AXERA_CLK_MONITOR_1_BASEADDR         ((uint32)0x006D8000UL)

/**
@brief  Internal GPIO_1
@details M57 System Memory Map
*/
#define AXERA_GPIO_1_BASEADDR                ((uint32)0x00700000UL)

/**
@brief  Internal GPIO_2
@details M57 System Memory Map
*/
#define AXERA_GPIO_2_BASEADDR                ((uint32)0x00701000UL)

/**
@brief  Internal GPIO_3
@details M57 System Memory Map
*/
#define AXERA_GPIO_3_BASEADDR                ((uint32)0x00702000UL)

/**
@brief  Internal SPI Master 4
@details M57 System Memory Map
*/
#define AXERA_SPI_M_4_BASEADDR               ((uint32)0x00703000UL)

/**
@brief  Internal SPI Master 6
@details M57 System Memory Map
*/
#define AXERA_SPI_M_6_BASEADDR               ((uint32)0x00704000UL)

/**
@brief  Internal I2C_3
@details M57 System Memory Map
*/
#define AXERA_I2C_3_BASEADDR                 ((uint32)0x00705000UL)


/**
@brief  Internal I2C_10
@details M57 System Memory Map
*/
#define AXERA_I2C_10_BASEADDR                 ((uint32)0x00706000UL)

/**
@brief  Internal CAN_4
@details M57 System Memory Map
*/
#define AXERA_CAN_4_BASEADDR                 ((uint32)0x00708000UL)

/**
@brief  Internal CAN_5
@details M57 System Memory Map
*/
#define AXERA_CAN_5_BASEADDR                 ((uint32)0x0070C000UL)

/**
@brief  Internal CAN_6
@details M57 System Memory Map
*/
#define AXERA_CAN_6_BASEADDR                 ((uint32)0x00710000UL)

/**
@brief  Internal TOP_GLB
@details M57 System Memory Map
*/
#define AXERA_TOP_GLB_BASEADDR              ((uint32)0x18008000UL)





/*==================================================================================================
*                                             ENUMS
==================================================================================================*/


/*==================================================================================================
*                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/


/*==================================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/


#ifdef __cplusplus
}
#endif

#endif /* #ifndef REG_ESYS_H*/

/** @} */
