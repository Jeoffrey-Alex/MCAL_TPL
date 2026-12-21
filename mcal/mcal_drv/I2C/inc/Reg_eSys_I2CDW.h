/**
*   @file    Reg_eSys_I2C.h
*   @version 1.0.0
*
*   @brief   AUTOSAR I2c - I2C Registers and Macros Definitions.
*   @details Header file for I2C Registers and Macros Definitions.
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

#ifndef REG_ESYS_I2C_H
#define REG_ESYS_I2C_H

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
* @section Reg_eSys_I2C_h_REF_1
* Violates MISRA 2004 Advisory Rule 19.7, This violation is due to function
* like macros defined for register operations.
* Function like macros are used to reduce code complexity.
*
* @section Reg_eSys_I2C_h_REF_2
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall
* be checked to ensure that 31 character significance and
* case sensitivity are supported for external identifiers.
* This violation is due to the requirement that requests to have
* a file version check.
*
*/


/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Reg_eSys.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @file           Reg_eSys_I2C.h
*/
#define REG_ESYS_I2C_VENDOR_ID                    212
#define REG_ESYS_I2C_AR_RELEASE_MAJOR_VERSION     4
#define REG_ESYS_I2C_AR_RELEASE_MINOR_VERSION     4
#define REG_ESYS_I2C_AR_RELEASE_REVISION_VERSION  0
#define REG_ESYS_I2C_SW_MAJOR_VERSION             1
#define REG_ESYS_I2C_SW_MINOR_VERSION             0
#define REG_ESYS_I2C_SW_PATCH_VERSION             0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Reg_eSys header file are of the same version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if ((REG_ESYS_I2C_AR_RELEASE_MAJOR_VERSION != REG_ESYS_AR_RELEASE_MAJOR_VERSION) || \
         (REG_ESYS_I2C_AR_RELEASE_MINOR_VERSION != REG_ESYS_AR_RELEASE_MINOR_VERSION) \
        )
        #error "AutoSar Version Numbers of Reg_eSys_I2C.h and Reg_eSys.h are different"
    #endif
#endif
/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/
#define I2C_START_SEC_CONST_UNSPECIFIED
/* @violates @ref Can_Flexcan_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_Flexcan_c_REF_3 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h */
#include "I2c_MemMap.h"

extern volatile const uint32 I2C_au32BaseAddrs[];

#define I2C_STOP_SEC_CONST_UNSPECIFIED
/* @violates @ref Can_Flexcan_c_REF_1 Violates MISRA 2004 Advisory Rule 19.1, #include preceded by non preproc directives. */
/* @violates @ref Can_Flexcan_c_REF_3 Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h */
#include "I2c_MemMap.h"
/*==================================================================================================
                                       DEFINES AND MACROS
==================================================================================================*/
/**
* @brief Macro for Returning Base address of the controller.
* @violates @ref Reg_eSys_FlexCan_h_REF_1 Violates MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/

#define I2C_GET_BASE_ADDRESS(offset)        ((uint32)( I2C_au32BaseAddrs[(offset)]))
/*********************************MASTER REGISTERS*********************************/

/**
* @details  I2C macro to access register I2C  Control Register .
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_CON_ADDR32(offset)              ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000000U))

/**
* @details  I2C macro to access register I2C Target Address
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_TAR_ADDR32(offset)              ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000004U))

/**
* @details  I2C macro to access register I2C slave address
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_SAR_ADDR32(offset)              ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000008U))

/**
* @details  I2C macro to access register I2C High Speed Master Mode Address
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_HS_MADDR_ADDR32(offset)         ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x0000000CU))

/**
* @details  I2C macro to access register I2C Rx/Tx Data Buffer and Command Register
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_DATA_CMD_ADDR32(offset)         ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000010U))

/**
* @details  I2C macro to access register I2C Standard Speed I2C Clock SCL High Count
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_SS_SCL_HCNT_ADDR32(offset)           ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000014U))

/**
* @details  I2C macro to access register I2C Standard Speed I2C Clock SCL Low Count
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_SS_SCL_LCNT_ADDR32(offset)          ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000018U))

/**
* @details  I2C macro to access register I2C Standard Speed I2C Clock SCL High Count
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_FS_SCL_HCNT_ADDR32(offset)           ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x0000001CU))

/**
* @details  I2C macro to access register I2C Standard Speed I2C Clock SCL Low Count
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_FS_SCL_LCNT_ADDR32(offset)          ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000020U))

/**
* @details  I2C macro to access register I2C High Speed I2C Clock SCL High Count
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_HS_SCL_HCNT_ADDR32(offset)          ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000024U))

/**
* @details  I2C macro to access register I2C High Speed I2C Clock SCL Low Count
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_HS_SCL_LCNT_ADDR32(offset)          ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000028U))

/**
* @details  I2C macro to access register I2C I2C Interrupt Status Register Each bit in this register has a
corresponding mask
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_INTR_STAT_ADDR32(offset)            ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x0000002CU))

/**
* @details  I2C macro to access register I2C Interrupt Mask Register.
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_INTR_MASK_ADDR32(offset)            ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000030U))

#define I2C_RAW_INTR_STAT_ADDR32(offset)        ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000034U))

/*Rx fifo threshold */
#define I2C_RX_TL_ADDR32(offset)                ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000038U))
/*Tx FIFO threshold*/
#define I2C_TX_TL_ADDR32(offset)                ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x0000003CU))

/**
* @details  I2C macro to access register I2C Clear Combined and Individual Interrupt Register
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_CLR_INTR_ADDR32(offset)                 ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000040U))

#define I2C_CLR_RX_OVER_ADDR32(offset)             ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000048U))
#define I2C_CLR_TX_OVER_ADDR32(offset)             ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x0000004CU))
#define I2C_CLR_TX_ABRT_ADDR32(offset)             ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000054U))
#define I2C_CLR_RX_DONE_ADDR32(offset)             ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000058U))
#define I2C_CLR_STOP_DET_ADDR32(offset)            ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000060U))

#define I2C_TX_ABRT_SOURCE_ADDR32(offset)          ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000080U))
/**
* @details  I2C macro to access register I2C Enable Register.
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_ENABLE_ADDR32(offset)                   ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x0000006CU))

/**
* @details  I2C macro to access register I2C Enable Status Register The register is used to report the
DW_apb_i2c hardware status
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_STATUS_ADDR32(offset)               ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000070U))

#define I2C_TXFLR_ADDR32(offset)                ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000074U))
#define I2C_RXFLR_ADDR32(offset)                ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000078U))

#define I2C_SDA_HOLD_ADDR32(offset)             ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x0000007CU))

/**
* @details  I2C macro to access register I2C ACK General Call Register The register controls whether
DW_apb_i2c responds with a ACK or NACK
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_ACK_GENERAL_CALL_ADDR32(offset)     ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x00000098U))

/**
* @details  I2C macro to access register I2C Enable Status Register The register is used to report the
DW_apb_i2c hardware status
* @violates @ref Reg_eSys_I2C_h_REF_1 MISRA 2004 Advisory Rule 19.7, Function-like macro defined.
*/
#define I2C_ENABLE_STATUS_ADDR32(offset)        ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x0000009CU))

#define I2C_FS_SPKLEN_ADDR32(offset)            ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x000000A0U))

#define I2C_COMP_PARAM1_ADDR32(offset)          ((uint32)(I2C_au32BaseAddrs[(offset)] + (uint32)0x000000F4U))

/*****************************************MASTER BITFIELDS*****************************************/

/**
* @brief    I2C Registers bits.
* @details  CON register bit masks.
*/
#define I2C_CON_MASTER_MODE_MASK_U32                            ((uint32)0x00000001U)
#define I2C_CON_MASTER_MODE_SHIFT                               ((uint8)0)

#define I2C_CON_SPEED_MASK_U32                                  ((uint32)0x00000006U)
#define I2C_CON_SPEED_SHIFT                                     ((uint8)1)

#define I2C_CON_BIT_10BITADDR_SLAVE_MASK_U32                    ((uint32)0x00000008U)
#define I2C_CON_BIT_10BITADDR_SLAVE_SHIFT                       ((uint8)3)

#define I2C_CON_BIT_10BITADDR_MASTER_MASK_U32                   ((uint32)0x00000010U)
#define I2C_CON_BIT_10BITADDR_MASTER_SHIFT                      ((uint8)4)

#define I2C_CON_RESTART_MASK_U32                                ((uint32)0x00000020U)
#define I2C_CON_RESTART_SHIFT                                   ((uint8)5)

#define I2C_CON_SLAVE_DISABLE_MASK_U32                          ((uint32)0x00000040U)
#define I2C_CON_SLAVE_DISABLE_SHIFT                             ((uint8)6)

#define I2C_CON_TX_EMPTY_MASK_U32                               ((uint32)0x00000100U)
#define I2C_CON_TX_EMPTY_SHIFT                                  ((uint8)8)

#define I2C_CON_RXFIFO_FULL_HLD_MASK_U32                        ((uint32)0x00000200U)
#define I2C_CON_RXFIFO_FULL_HLD_SHIFT                           ((uint8)9)

#define I2C_CON_STOP_DET_MASTER_MASK_U32                         ((uint32)0x00000400U)
#define I2C_CON_STOP_DET_MASTER_SHIFT                            ((uint8)10)
/**
* @brief    I2C  Registers bits.
* @details  Targt Addr register bit masks.
*/

#define I2C_ADDR_VAILD_MASK                                      ((uint16)0xFC00)

#define I2C_TAR_DEVICEID_MASK_U32                                ((uint32)0X00002000U)
#define I2C_TAR_SPECIAL_MASK_U32                                 ((uint32)0X00000800U)
#define I2C_TAR_GC_START_MASK_U32                                ((uint32)0X00000400U)
#define I2C_TAR_MASK_BIT7_U32                                    ((uint32)0X000000FFU)
#define I2C_TAR_MASK_BIT10_U32                                   ((uint32)0X000007FFU)
#define I2C_TAR_MASK_READ_MASK
/**
* @brief    I2C Slave Address Registers bits.
* @details  Enable register bit masks.
*/
#define I2C_SAR_MASK_U32                                            ((uint32)0X000003FFU)

/**
* @brief    I2C SS_SCL_HCNT Address Registers bits.
* @details   register bit masks.
*/
#define I2C_SS_SCL_HCNT_MASK_U32                                    ((uint32)0X0000FFFFU)

/**
* @brief    I2C SS_SCL_LCNT Address Registers bits.
* @details   register bit masks.
*/
#define I2C_FS_SCL_LCNT_MASK_U32                                    ((uint32)0X0000FFFFU)
/**
* @brief    I2C SS_SCL_HCNT Address Registers bits.
* @details   register bit masks.
*/
#define I2C_FS_SCL_HCNT_MASK_U32                                    ((uint32)0X0000FFFFU)

/**
* @brief    I2C SS_SCL_LCNT Address Registers bits.
* @details   register bit masks.
*/
#define I2C_SS_SCL_LCNT_MASK_U32                                    ((uint32)0X0000FFFFU)
/**
* @brief    I2C FS_SCL_HCNT Address Registers bits.
* @details   register bit masks.
*/
#define I2C_FS_SCL_HCNT_MASK_U32                                    ((uint32)0X0000FFFFU)

/**
* @brief    I2C FS_SCL_LCNT Address Registers bits.
* @details   register bit masks.
*/
#define I2C_FS_SCL_LCNT_MASK_U32                                    ((uint32)0X0000FFFFU)

/*rx fifo + tx fifo*/
#define I2C_RXTX_TL_MASK_U32                                        ((uint32)0X0000000FU)

/**
* @brief    I2C Registers bits.
* @details  IC_DATA_CMD register bit masks.
*/
#define I2C_DATA_CMD_FIRST_DATA_MASK_U32                            ((uint32)0x00000800U)
#define I2C_DATA_CMD_RESTART_MASK_U32                               ((uint32)0x00000400U)
#define I2C_DATA_CMD_STOP_MASK_U32                                  ((uint32)0x00000200U)
#define I2C_DATA_CMD_CMD_MASK_U32                                   ((uint32)0x00000100U)
#define I2C_DATA_CMD_DAT_MASK_U32                                   ((uint32)0x000000FFU)

/**
* @brief    I2C Enable Registers bits.
* @details  Enable register bit masks.
*/
#define I2C_ENABLE_SMBUS_ALERT_MASK_U32                             ((uint32)0x00004000U)
#define I2C_ENABLE_SMBUS_SUSPEND_MASK_U32                           ((uint32)0x00002000U)
#define I2C_ENABLE_SMBUS_CLK_RESET_MASK_U32                         ((uint32)0x00001000U)

#define I2C_ENABLE_SDA_STUCK_RECOVERY_MASK_U32                      ((uint32)0x00000008U)
#define I2C_ENABLE_TX_CMD_BLOCK_MASK_U32                            ((uint32)0x00000004U)
#define I2C_ENABLE_ABORT_MASK_U32                                   ((uint32)0x00000002U)
#define I2C_ENABLE_EN_MASK_U32                                      ((uint32)0x00000001U)

/**
* @brief    I2C Status Registers bits.
* @details  Enable register bit masks.
*/
#define I2C_STATUS_SLAVE_ADDR_VAILD_MASK_U32                         ((uint32)0x00020000U)
#define I2C_STATUS_QUICK_CMD_MASK_U32                                ((uint32)0x000010000U)
#define I2C_STATUS_SDA_STUCK_NOT_RECOV_MASK_U32                      ((uint32)0x00000800U)

#define I2C_STATUS_RFF_MASK_U32                                       ((uint32)0x00000010U)
#define I2C_STATUS_MST_ACTIVITY_MASK_U32                              ((uint32)0x00000020U)
#define I2C_STATUS_RFNE_MASK_U32                                      ((uint32)0x00000008U)
#define I2C_STATUS_TFE_MASK_U32                                       ((uint32)0x00000004U)
#define I2C_STATUS_TFNF_MASK_U32                                      ((uint32)0x00000002U)
#define I2C_STATUS_ACTIVITY_MASK_U32                                  ((uint32)0x00000001U)

/**
* @brief    I2C interrupt Status Registers bits.
* @details  Enable Status register bit masks.
*/
#define  IC_INTR_STAT_R_RX_UNDER_MASK                                   ((uint32)0x00000001U)
#define  IC_INTR_STAT_R_RX_OVER_MASK                                    ((uint32)0x00000002U)
#define  IC_INTR_STAT_R_RX_FULL_MASK                                    ((uint32)0x00000004U)
#define  IC_INTR_STAT_R_TX_OVER_MASK                                    ((uint32)0x00000008U)
#define  IC_INTR_STAT_R_TX_EMPTY_MASK                                   ((uint32)0x00000010U)
#define  IC_INTR_STAT_R_TX_ABRT_MASK                                    ((uint32)0x00000040U)
#define  IC_INTR_STAT_R_STOP_DET_MASK                                   ((uint32)0x00000200U)

#define  IC_INTR_STAT_STOP_DET_SHIFT                                    (uint8)9U
#define  IC_INTR_TX_EMPTY_SHIFT                                         (uint8)4U

/**
* @brief    I2C INTR Status Registers bits.
* @details  Enable register bit masks.
*/
#define  IC_ENABLE_STAT_R_IC_ENABLE_MASK                               ((uint32)0x00000001U)
#define  IC_ENABLE_STAT_R_SLV_DISABLE_WHILE_BUSY_MASK                  ((uint32)0x00000002U)
#define  IC_ENABLE_STAT_R_SLV_RX_DATA_LOST_MASK                        ((uint32)0x00000004U)


/**
* @brief    I2C INTR MASK Registers bits. value 0 mask the interrupt, value 1 unmask the interrupt
* @details  Enable register bit masks.
*/
#define         IC_INTR_UNMASK_RX_UNDER                        ((uint32)0x00000001U)
#define         IC_INTR_UNMASK_RX_OVER                         ((uint32)0x00000002U)
#define         IC_INTR_UNMASK_RX_FULL                         ((uint32)0x00000004U)
#define         IC_INTR_UNMASK_TX_OVER                         ((uint32)0x00000008U)
#define         IC_INTR_UNMASK_TX_EMPTY                        ((uint32)0x00000010U)
#define         IC_INTR_UNMASK_TX_ABRT                         ((uint32)0x00000040U)
#define         IC_INTR_UNMASK_RX_DONE                         ((uint32)0x00000080U)
#define         IC_INTR_UNMASK_ACTIVITY                        ((uint32)0x00000100U)
#define         IC_INTR_UNMASK_STOP_DET                        ((uint32)0x00000200U)
#define         IC_INTR_UNMASK_START_DET                       ((uint32)0x00000400U)

#define         IC_INTR_UNMASK_RESTART_DET                     ((uint32)0x00001000U)
#define         IC_INTR_UNMASK_M_SCL_STUCK_LOW_DET             ((uint32)0x00004000U)

#define         IC_INTR_UNMASK_ALL                             ((uint32)0x00007FFFU)

#define ENABLE_TX_INT_I2C_MASTER                                                                \
	(IC_INTR_UNMASK_TX_OVER | IC_INTR_UNMASK_TX_EMPTY | IC_INTR_UNMASK_TX_ABRT)


#define ENABLE_RX_INT_I2C_MASTER                                                                \
	(IC_INTR_UNMASK_RX_UNDER | IC_INTR_UNMASK_RX_OVER | IC_INTR_UNMASK_RX_FULL)

/**
* @brief    I2C RAW INTR MASK Registers bits. value 0 mask the interrupt, value 1 unmask the interrupt
* @details  Enable register bit masks.
*/
#define         IC_RAW_INTR_STAT_RX_UNDER_MASK                              ((uint32)0x00000001U)
#define         IC_RAW_INTR_STAT_RX_OVER_MASK                               ((uint32)0x00000002U)
#define         IC_RAW_INTR_STAT_RX_FULL_MASK                               ((uint32)0x00000004U)
#define         IC_RAW_INTR_STAT_TX_OVER_MASK                               ((uint32)0x00000008U)
#define         IC_RAW_INTR_STAT_TX_EMPTY_MASK                              ((uint32)0x00000010U)
#define         IC_RAW_INTR_STAT_RD_REQ_MASK                                ((uint32)0x00000020U)
#define         IC_RAW_INTR_STAT_TX_ABRT_MASK                               ((uint32)0x00000040U)
#define         IC_RAW_INTR_STAT_RX_DONE_MASK                               ((uint32)0x00000080U)
#define         IC_RAW_INTR_STAT_ACTIVITY_MASK                              ((uint32)0x00000100U)
#define         IC_RAW_INTR_STAT_STOP_DET_MASK                              ((uint32)0x00000200U)
#define         IC_RAW_INTR_STAT_START_DET_MASK                             ((uint32)0x00000400U)
#define         IC_RAW_INTR_STAT_GEN_CALL_MASK                              ((uint32)0x00000800U)
#define         IC_RAW_INTR_STAT_RESTART_MASK                               ((uint32)0x00001000U)
#define         IC_RAW_INTR_STAT_MASTER_ON_HOLD_MASK                        ((uint32)0x00002000U)
#define         IC_RAW_INTR_STAT_STUCK_LOW_MASK                             ((uint32)0x00004000U)

#define         IC_RAW_INTR_STAT_STOP_DET_SHIFT                             ((uint8)9U)
/**
* @brief    I2C RX TL Registers bits.
* @details   I2C Receive FIFO Threshold Register bit masks.
*/
#define         IC_RX_TL_MASK                                           ((uint32)0x000000FFU)
/**
* @brief    I2C TX TL Registers bits.
* @details   I2C Transmit FIFO Threshold Register bit masks.
*/
#define         IC_TX_TL_MASK                                           ((uint32)0x000000FFU)
/**
* @brief    I2C CLR INTR Registers bits.
* @details  Clear Combined and Individual Interrupt Register bit masks.
*/
#define         IC_CLR_INTR_MASK                                        ((uint32)0x00000001U)

/**
* @brief    I2C TX ABRT SOURCE Registers bits.
* @details  I2C TX ABRT SOURCE Register bit masks.
*/
#define         ABRT_7B_ADDR_NOACK_MASK                                    ((uint32)0x00000001U)
#define         ABRT_10ADDR1_NOACK_MASK                                    ((uint32)0x00000002U)
#define         ABRT_10ADDR2_NOACK_MASK                                    ((uint32)0x00000004U)
#define         ABRT_TXDATA_NOACK_MASK                                     ((uint32)0x00000008U)
/**
* @brief    I2C componnet parameter Registers bits.
* @details  I2C componnet parameter Register bit masks.
*/
#define         IC_COMP_TX_BUFFER_DEPTH_MASK                                        ((uint32)0x00FF0000U)
#define         IC_COMP_TX_BUFFER_DEPTH_SHIFT                                       16U
#define         IC_COMP_RX_BUFFER_DEPTH_MASK                                        ((uint32)0x0000FF00U)
#define         IC_COMP_RX_BUFFER_DEPTH_SHIFT                                       8U
/*==================================================================================================
                                             ENUMS
==================================================================================================*/

/*==================================================================================================
                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
                                     FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* REG_eSys_I2C_H */

/** @} */
