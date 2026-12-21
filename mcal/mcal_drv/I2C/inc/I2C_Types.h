/**
*   @file    I2c_LPI2C_Types.h
*   @version 1.0.0
*
*   @brief   AUTOSAR I2c - I2C driver header file.
*   @details I2C driver header file, containing variables, functions prototypes, data types and/or
*            defines and macros that:
*            - are Autosar independent.
*            - are platform dependent.
*
*   @addtogroup I2C
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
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

#ifndef I2C_LPI2C_TYPES_H
#define I2C_LPI2C_TYPES_H

#include "Std_Types.h"

#ifdef __cplusplus
extern "C"{
#endif
/**
* @page misra_violations MISRA-C:2004 violations
*
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters. The used compilers use more than 31 chars for
* identifiers.
*/
/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/
#define MIN(a, b) ((a) < (b) ? (a) : (b))

#define     I2C_DW_IDLE         ((uint8)0x0U)
#define     I2C_DW_CMD_SEND    ((uint8)0x01U)
#define     I2C_DW_CMD_RECV    ((uint8)0x02U)
#define     I2C_DW_CMD_ERROR   ((uint8)0x04U)
#define     I2C_DW_BUSY        ((uint8)0x08U)
#define     I2C_DW_TX_ABRT     ((uint8)0x10U)
#define     I2C_DW_NACK        ((uint8)0x20U)
#define     I2C_DW_SCL_STUCK   ((uint8)0x40U)
#define     I2C_DW_SDA_STUCK   ((uint8)0x80U)

#define I2C_DW_ERR_MASK         (I2C_DW_CMD_ERROR | I2C_DW_SCL_STUCK | I2C_DW_SDA_STUCK | I2C_DW_NACK)

#define I2C_DW_STUCK_ERR_MASK   (I2C_DW_SCL_STUCK | I2C_DW_SDA_STUCK)

#define     I2C_MSG_WRITE     ((uint8)0X0U)
#define     I2C_MSG_READ      ((uint8)0X01U)
#define     I2C_MSG_RW_MASK   ((uint8)0X01U)
#define     I2C_MSG_STOP      ((uint8)0X02U)
#define     I2C_MSG_RESTART   ((uint8)0X04U)


#define     I2C_TARGET_7BITADDR_READ_MASK           (uint32)0X00000001U
#define     I2C_TARGET_10BITADDR_READ_MASK          (uint32)0X00000100U
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
typedef enum
{
    I2C_SEND_DATA       = 0x0U, /**< @brief Used to send data to a slave */
    I2C_RECEIVE_DATA    = 0x1U  /**< @brief Used to receive data from a slave */
} I2C_DataDirectionType;

/**
 * @brief Definition of the master/slave mode of an I2C hw unit
*/
typedef enum
{
    /* The channel is an I2C master */
    I2C_MASTER_MODE =   0x0U,
    /* The channel is an I2C slave */
    I2C_SLAVE_MODE  =   0x1U,
    /* The channel is both I2C master and I2C slave */
    I2C_MASTER_SLAVE =  0x2U,
    I2C_ERR_MODE
} I2C_ModeType;

typedef enum
{
    I2C_STAND_SPEED =   0X01U,  // <=100K
    I2C_FAST_SPEED =    0X02U,  // 400K ~ 1M
    I2C_HIGH_SPEED =    0x03U,  //3.4M
}I2C_SpeedType;

typedef enum
{
    I2C_SPEED_SET_100k =        (uint8)0X01U,  // Standard Speed
    I2C_SPEED_SET_400k =        (uint8)0X02U,  // Fast Speed
    I2C_SPEED_SET_1M =          (uint8)0X03U,  // Fast Speed plus
    I2C_SPEED_SET_3M =          (uint8)0X04U,  // High Speed, 3Mhz ，hcnt and lcnt need calcullate by user
    I2C_SPEED_SET_USER =        (uint8)0X05U,  // USER define speed，hcnt and lcnt need calcullate by user
}I2C_SpeedSetType;

typedef enum
{
    I2C_ADDR_7BIT,
    I2C_ADDR_10BIT,
}I2C_ADDRBitType;

typedef enum
{
    MUTEX_I2C_Unlock = 0x0U,
    MUTEX_I2C_Lock
}I2C_MutexType;


/**
 * @brief Definition for different state and errors of Operation Status
 *
 *
 * @implements     I2c_StatusType_enumeration
*/
typedef enum
{
    I2C_CH_IDLE          = 0U,  /**< @brief Status Indication I2C channel is idle */
    I2C_CH_SEND,                /**< @brief Status Indication send operation is ongoing */
    I2C_CH_RECEIVE,             /**< @brief Status Indication receiving operation is ongoing */
    I2C_CH_FINISHED,            /**< @brief Status Indication operation is finished */
    I2C_CH_ERROR_PRESENT        /**< @brief Status Indication an error is present */
} I2C_StatusType;


/**
* @brief          API functions service IDs.
* @details        Service IDs of the I2C API.
*/


typedef void (*pI2C_NotifyType)(void);

/*==================================================================================================
                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
 * @brief          This gives the numeric ID (hardware number) of an I2C hw Unit
 *
 * @implements     I2c_HwUnitType_typedef
 *
 */
typedef uint8                         I2C_HwUnitType;

/**
 * @brief          Type Address Value of Device and its register value
 *
 * @implements     I2c_AddressType_typedef
 *
 */
typedef uint16                         I2C_AddressType;

/**
 * @brief          Type Data to be sent or received
 *
 * @implements     I2c_DataType_typedef
 *
 */
typedef uint8                          I2C_DataType;

typedef void (*i2c_finish_cb_t)(void* pPara);

typedef struct
{
    /**< @brief Buffer to receive or to transmit byte length */
    uint16                              u16Buffer_Len;
    /**< @brief Buffer to receive or to transmit Serial data */
    I2C_DataType*                       pDataBuffer;
    /**< @brief Buffer to remain receive pending byte */
    uint16                              u16Recv_Pending;
    /**< @brief  receive byte from slave device*/
    uint16                              request_bytes;
    /**< @brief  read write restart flag */
    uint8                               msg_Flag;
    /**< @brief  I2C transfer mutex */
    volatile I2C_MutexType              MutexSta;
    /**< @brief  I2C current state */
    uint8                               Curret_State;
    /**< @brief  I2C transfer multiple msg ,remain Msg num */
    uint8                               RemainMsgSeq;
    /**< @brief  I2C transfer finish callback */
    i2c_finish_cb_t                     i2c_transfer_finish_func;
} I2C_Master_RequestType;


typedef struct
{
	/** Data buffer in bytes */
	uint8		                *buf;
	/** Length of buffer in bytes */
	uint32	                    len;
	/** Flags for this message */
	uint8		                msg_flags;
}I2C_Msg_Type;

/**
* @brief   The structure contains the hardware channel configuration parameters.
*/
typedef struct
{
    I2C_SpeedSetType                    i2c_speed_set;
    I2C_ADDRBitType                     i2c_addr_mode;
    uint16                              i2c_hcnt;
	uint16                              i2c_lcnt;
    i2c_finish_cb_t                     i2c_transfer_finish_user_define;
} I2C_HwChannelConfigType;

/**
 * @brief    Structure that contains I2C Hw configuration.
 * @details  It contains the information specific to one I2C Hw unit
 *
 * @implements  I2c_HwUnitConfigType_struct
 */
typedef struct
{
    /**< @brief Numeric instance value of I2C Hw Unit */
    I2C_HwUnitType            I2c_HwUnit;
    /**< @brief Structure containing the hardware specific configuration for the channel. */
    const I2C_HwChannelConfigType*   pHwChannelConfig;
} I2C_MasterConfigType;


/*==================================================================================================
                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
                                     FUNCTION PROTOTYPES
==================================================================================================*/


#ifdef __cplusplus
}
#endif

#endif /*I2C_LPI2C_TYPES_H*/

/** @} */
