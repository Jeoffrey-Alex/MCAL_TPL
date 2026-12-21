/**
 *   @file    Dio.c
 *   @implements        Dio_HLD_unit
 *   @version 1.0.0
 *
 *   @brief   AUTOSAR Dio high level code.
 *   @details This file contains the Autosar DIO driver high level code.
 *
 *   @addtogroup DIO_MODULE
 *   @{
 */
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : GPIO
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
/* Inclusion of Gpio Register structure header file */
#include "Dio_Reg_Gpio.h"
/* Own header file, this includes own configuration file also */
#include "Dio.h"
/* Standard register operation macros */
#include "StdRegMacros.h"
/* Conditional Inclusion of Developement Error Tracer File */
#if (DIO_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif
#include "Diag.h"
#include "SchM_Dio.h"
/*=================================================================================================
*                              SOURCE FILE VERSION INFORMATION
=================================================================================================*/

#define DIO_VENDOR_ID_C                      212
#define DIO_AR_RELEASE_MAJOR_VERSION_C       4
#define DIO_AR_RELEASE_MINOR_VERSION_C       4
/** @violates @ref Dio_C_REF_1 The used compilers use more than 31 chars for identifiers. */
#define DIO_AR_RELEASE_REVISION_VERSION_C    0
#define DIO_SW_MAJOR_VERSION_C               1
#define DIO_SW_MINOR_VERSION_C               0
#define DIO_SW_PATCH_VERSION_C               2

/*=================================================================================================
*                                     FILE VERSION CHECKS
=================================================================================================*/
/* Check if current file and DIO header file are of the same vendor.*/
#if (DIO_VENDOR_ID_C != DIO_VENDOR_ID)
    #error "Dio.c and Dio.h have different vendor ids"
#endif

/* Check if current file and DIO header file are of the same Autosar version.*/
#if ((DIO_AR_RELEASE_MAJOR_VERSION_C    != DIO_AR_RELEASE_MAJOR_VERSION) || \
     (DIO_AR_RELEASE_MINOR_VERSION_C    != DIO_AR_RELEASE_MINOR_VERSION) || \
     (DIO_AR_RELEASE_REVISION_VERSION_C != DIO_AR_RELEASE_REVISION_VERSION) \
    )
    #error "AutoSar Version Numbers of Dio.c and Dio.h are different"
#endif

/* Check if current file and DIO header file are of the same Software version.*/
#if ((DIO_SW_MAJOR_VERSION_C != DIO_SW_MAJOR_VERSION) || \
     (DIO_SW_MINOR_VERSION_C != DIO_SW_MINOR_VERSION) || \
     (DIO_SW_PATCH_VERSION_C != DIO_SW_PATCH_VERSION)    \
    )
    #error "Software Version Numbers of Dio.c and Dio.h are different"
#endif

/*******************************************************************************
**                      Private Object Like Macro Definitions                 **
*******************************************************************************/

/* 0th Bit Mask value */
#define DIO_CHANNEL_BIT_MASK         (0x01U)

/* Error status values */
#define DIO_NO_ERROR                 (1U)
#define DIO_ERROR                    (0U)

/* Dio number define */
#define DIO_NUMBER_0                 (0x0U)
#define DIO_NUMBER_1                 (0x1U)

/* lower 8 bit mask value */
#define DIO_PIN_LOW8_MASK            (0xFFU)

/* Bit 8 to 15 Mask value */
#define DIO_8_TO_15_MASK             (0xFF00U)

/* Port Number offset */
#define DIO_PORT_NUM_OFFSET          (0x8U)

/* Port pin max number value */
#define DIO_PORT0_1_PIN_MAX          (0x20U)
#define DIO_PORT2_PIN_MAX            (0x15U)

#ifdef __cplusplus
extern "C"{
#endif


#define DIO_START_SEC_CONST_UNSPECIFIED
#include "Dio_MemMap.h"

/* Mask values for all the ports.This constant is used to mask the All port pins within the port */
static const Dio_PortLevelType Dio_MaskAllGpioPins[] =
{
    (Dio_PortLevelType)DIO_MASK_ALL_PINS_GPIO1,
    (Dio_PortLevelType)DIO_MASK_ALL_PINS_GPIO2,
    (Dio_PortLevelType)DIO_MASK_ALL_PINS_GPIO3
};

#if (DIO_DEV_ERROR_DETECT == STD_ON)
/* Dio configuration pointer */
static const Dio_ConfigType* const Dio_pConfigPtr = &Dio_Config;
#endif
#define DIO_STOP_SEC_CONST_UNSPECIFIED
#include "Dio_MemMap.h"
/*=================================================================================================
*                                       LOCAL FUNCTIONS
=================================================================================================*/

#define DIO_START_SEC_CODE
#include "Dio_MemMap.h"

/**
* @brief          Returns the gpio port number with input Dio channel Id.
* @details        Get and return the gpio port number value when specified
*                 the Dio channel id.
*
* @param[in]      ChannelId   Specifies the required channel id.
*
* @return         gpio port value
*
*
* @implements
*
* @api
*/
LOCAL_INLINE Dio_PortType Dio_GetPortNumber(const Dio_ChannelType ChannelId)
{
    Dio_PortType retVal;

    retVal = (Dio_PortType)((ChannelId & (uint16)DIO_8_TO_15_MASK) >> (uint16)DIO_PORT_NUM_OFFSET);

    return (retVal);
}

/**
* @brief          Returns the gpio port pin number with input Dio channel Id.
* @details        Get and return the gpio port pin number value when specified
*                 the Dio channel id.
*
* @param[in]      ChannelId   Specifies the required channel id.
*
* @return         gpio port pin value
*
*
* @implements
*
* @api
*/
LOCAL_INLINE uint8 Dio_GetPinNumber(const Dio_ChannelType ChannelId)
{
    uint8 retVal;

    retVal = (uint8)(ChannelId & (uint16)DIO_PIN_LOW8_MASK);

    return (retVal);
}

#if (DIO_DEV_ERROR_DETECT == STD_ON)
/**
* @brief          Check the validation of input port number value.
* @details        Before operate the Dio channel,check the gpio port number
*                 validation with input port number value.
*
* @param[in]      PortNum   Port number value.
*
* @return         0, Not valid
*                 others, valid
*
* @implements
*
* @api
*/
LOCAL_INLINE uint32 Dio_IsPortAvailable(const uint32 PortNum)
{
    uint32 retVal;

    retVal = ( ((uint32)(DIO_CHANNEL_BIT_MASK) << (PortNum)) & ((uint32)(DIO_PORTS_AVAILABLE_00_31)) );

    return (retVal);
}

/**
* @brief          Check the availability with the input gpio port number and gpio pin number value.
* @details        Before operate the Dio channel,check the availability with the input port number
*                 and port pin number value in current hardware platform.
*
* @param[in]      PortNum   Port number value.
*                 PinNum    Pin number value.
*
* @return         0, Not valid
*                 others, valid
*
* @implements
*
* @api
*/
LOCAL_INLINE uint32 Dio_IsPinAvailable(const uint8 PortNum, const uint8 PinNum)
{
    uint32 retVal;

    retVal = ( ((uint32)(DIO_CHANNEL_BIT_MASK) << (PinNum)) & Dio_MaskAllGpioPins[PortNum] );

    return (retVal);
}

/**
* @brief          Check the validation with the input dio channel id, gpio port number and gpio pin number value.
* @details        Before operate the Dio channel,check the validation with the input dio channel id, port number
*                 and pin number value in current hardware platform.
*
* @param[in]      ChannelId  Dio channel id value.
*                 PortNum    Port number value.
*                 PinNum     Pin number value.
*
* @return         DIO_ERROR, Not valid
*                 DIO_NO_ERROR, valid
*
* @implements
*
* @api
*/
LOCAL_INLINE uint8 Dio_CheckChannelId(const Dio_ChannelType ChannelId,
                                      const Dio_PortType PortNum,
                                      const uint8 PinNum)
{
    uint32       PortAvailable;
    uint32       PinAvailable;
    uint8        ErrStatus;

    ErrStatus = (uint8)DIO_NO_ERROR;

    /* If the DIO channel ID is greater than the max value of Port pin ID */
    if (ChannelId > (uint16)DIO_MAX_VALID_PORT_PIN_ID)
    {
        ErrStatus = (uint8)DIO_ERROR;
    }
    else
    {
        PortAvailable = Dio_IsPortAvailable(PortNum);
        PinAvailable = Dio_IsPinAvailable(PortNum, PinNum);

        /* Available Port is Zero or Available Pin is Zero */
        if ( (PortAvailable == (uint32)DIO_NUMBER_0) || \
             (PinAvailable == (uint32)DIO_NUMBER_0) )
        {
            ErrStatus = (uint8)DIO_ERROR;
        }
        else
        {
            /* If Port Not Configured */
            if (Dio_pConfigPtr->Dio_PortChannelIdConfigPtr[PortNum].Dio_PortIdConfig == DIO_PORT_NOT_CONFIGURED)
            {
                ErrStatus = (uint8)DIO_ERROR;
            }
            else
            {
                /* If Port pins not configured */
                if ( ( (Dio_pConfigPtr->Dio_PortChannelIdConfigPtr[PortNum].Dio_ChannelConfig) & \
                       ((uint32)DIO_NUMBER_1 << (uint32)PinNum) ) == (uint32)DIO_NUMBER_0 )
                {
                    ErrStatus = (uint8)DIO_ERROR;
                }
            }
        }
    }

    return (ErrStatus);
}

/**
* @brief          Check the validation with the input gpio port id value.
* @details        Before operate the Dio channel,check the validation with the input gpio port id
*                 value in current hardware platform.
*
* @param[in]      PortId  Dio port id value.
*
* @return         DIO_ERROR, Not valid
*                 DIO_NO_ERROR, valid
*
* @implements
*
* @api
*/
LOCAL_INLINE uint8 Dio_CheckPortId(const Dio_PortType PortId)
{
    uint32      PortAvailable;
    uint8       ErrStatus;

    ErrStatus = (uint8)DIO_NO_ERROR;

    PortAvailable = (uint32)Dio_IsPortAvailable((uint32)PortId);

    /* Check for the validity of symbolic port ID */
    if (PortAvailable == (uint32)DIO_NUMBER_0)
    {
        ErrStatus = (uint8)DIO_ERROR;
    }
    else
    {
        if (Dio_pConfigPtr->Dio_PortChannelIdConfigPtr[PortId].Dio_PortIdConfig == DIO_PORT_NOT_CONFIGURED)
        {
            ErrStatus = (uint8)DIO_ERROR;
        }
    }

    return (ErrStatus);
}

/**
* @brief          Check the validation with the input dio group id value.
* @details        Before operate the Dio channel,check the validation with the input dio group id
*                 value in current hardware platform.
*
* @param[in]      GroupIdPtr  Dio group id info.
*
* @return         DIO_ERROR, Not valid
*                 DIO_NO_ERROR, valid
*
* @implements
*
* @api
*/
LOCAL_INLINE uint8 Dio_CheckGroupId(const Dio_ChannelGroupType *GroupIdPtr)
{
    uint8 ErrStatus = (uint8)DIO_ERROR;
    uint32 Index;

    if (GroupIdPtr != NULL_PTR)
    {
        for (Index = DIO_NUMBER_0; Index < (Dio_pConfigPtr->Dio_ChannelGroupConfigSize); Index++)
        {
            if (GroupIdPtr == &(Dio_pConfigPtr->Dio_ChannelGroupConfigPtr[Index]))
            {
                ErrStatus = (uint8)DIO_NO_ERROR;
            }
        }
    }

    return (ErrStatus);
}
#endif

/**
* @brief          Get and return the gpio base address with input gpio port number value.
* @details        Before operate the Dio channel,get the gpio base address with input port number value.
*
* @param[in]      PortNum  Dio port number value.
*
* @return         gpio base address.
*
* @implements
*
* @api
*/
LOCAL_INLINE uint32 Dio_GetGpioBaseAddr(const Dio_PortType PortNum)
{
    uint32 RegAddr;

    if (PortNum == 0U)
    {
        /* Get GPIO_1 register base address */
        RegAddr = AX_GPIO_1;
    }
    else if (PortNum == 1U)
    {
        /* Get GPIO_2 register base address */
        RegAddr = AX_GPIO_2;
    }
    else if (PortNum == 2U)
    {
        /* Get GPIO_3 register base address */
        RegAddr = AX_GPIO_3;
    }
    else
    {
        RegAddr = AX_GPIO_1;
    }

    return (RegAddr);
}

#if(CDD_DIO_STL == STD_ON)
/**
* @brief          Send error infor to Diag module.
* @details
*
* @param[in]      ErrorAddr     gpio base address.
* @param[in]      ErrorID       Error IDs for Module, defined in Diag_Cgh.h.
*                               2- readback error; 3- readback odds error;
* @param[in]      ErrorPayload  saved fault information.
*
* @return         .
*
* @implements
*
* @api
*/
LOCAL_INLINE void Diag_DioErrorRepport(uint32 ErrorAddr, uint16 ErrorID, uint32 ErrorPayload)
{
    uint8 MID;

    switch(ErrorAddr)
    {
        case AX_GPIO_1:
            MID = DIAG_MID_GPIO1;
        break;

        case AX_GPIO_2:
            MID = DIAG_MID_GPIO2;
        break;

        case AX_GPIO_3:
            MID = DIAG_MID_GPIO3;
        break;

        default:
            MID = DIAG_MID_GPIO1;
        break;
    }

    DIAG_HAPPEN_ERROR(Dio_STLErrSta, MID, ErrorID, ErrorPayload);
    (void)Diag_SendError(&Dio_STLErrSta);
}
#endif
/*=================================================================================================
*                                       GLOBAL FUNCTIONS
=================================================================================================*/
/**
* @brief          Returns the value of the specified DIO channel.
* @details        This function returns the value of the specified DIO channel.
*
* @param[in]      ChannelId   Specifies the required channel id.
*
* @return                     Returns the level of the corresponding pin as
*                             @p STD_HIGH or @p STD_LOW.
* @retval STD_HIGH            The logical level of the corresponding pin is 1.
* @retval STD_LOW             The logical level of the corresponding Pin is 0.
*
* @implements     Dio_ReadChannel_Activity
*
* @api
*/
Dio_LevelType Dio_ReadChannel(Dio_ChannelType ChannelId)
{
    Dio_LevelType channelLevel;
    uint32        PinPosition;
    Dio_PortType  PortNumber;
    uint8         PinNumber;
    uint32        GpioBaseAddr;
    uint32        RegVal;

    /* Return value should be zero for errors*/
    channelLevel = (Dio_LevelType)STD_LOW;

    /* GetPortNumber will get the Port Number */
    PortNumber = Dio_GetPortNumber(ChannelId);
    /* GetPinNumber will get the Pin Number */
    PinNumber = Dio_GetPinNumber(ChannelId);

#if (DIO_DEV_ERROR_DETECT == STD_ON)
    uint8 ErrStatus = E_OK;

    if (Dio_CheckChannelId(ChannelId, PortNumber, PinNumber) == (uint8)DIO_ERROR)
    {
        /* The channel id passed to the Api is invalid. Report error id DIO_E_PARAM_INVALID_CHANNEL_ID to the error hook Api */
        (void)Det_ReportError((uint16)DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_READCHANNEL_ID, DIO_E_PARAM_INVALID_CHANNEL_ID);

        ErrStatus = E_NOT_OK;
    }

    if (ErrStatus == (uint8)E_OK)
#endif
    {
        /* GpioBaseAddr will hold the gpio port address */
        GpioBaseAddr = Dio_GetGpioBaseAddr(PortNumber);

        /* Get the Pin position */
        PinPosition = ((uint32)DIO_NUMBER_1 << PinNumber);

        /* Read External PORTA register to get the external PORTA pins value */
        RegVal = REG_READ32(GpioBaseAddr + GPIO_EXT_PORTA_OFFSET_U32);

        /* Read the Channel level and decide the return value */
        if((PinPosition & RegVal) != (uint32)STD_LOW)
        {
            channelLevel = (Dio_LevelType)STD_HIGH;
        }
    }

    /* Return the Value */
    return (channelLevel);
}

/**
* @brief          Sets the level of a channel.
* @details        If the specified channel is configured as an output channel,
*                 this function shall set the specified level on the
*                 specified channel. If the specified channel is configured
*                 as an input channel, this function shall have no influence
*                 on the physical output and on the result of the next read
*                 service.
*
* @param[in]      ChannelId   Specifies the required channel id.
* @param[in]      Level       Specifies the channel desired level.
*
* @implements     Dio_WriteChannel_Activity
*
* @api
*/
void Dio_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level)
{
    Dio_PortType   PortNumber;
    uint8          PinNumber;
    uint32         GpioBaseAddr;
    uint32         RegisterVal;
#if(CDD_DIO_STL == STD_ON)
    uint8           ErrorCount = 0;
#endif

    /* GetPortNumber will get the Port Number */
    PortNumber = Dio_GetPortNumber(ChannelId);
    /* GetPinNumber will get the Pin Number */
    PinNumber = Dio_GetPinNumber(ChannelId);

#if (DIO_DEV_ERROR_DETECT == STD_ON)
    uint8 ErrStatus = E_OK;

    if (Dio_CheckChannelId(ChannelId, PortNumber, PinNumber) == (uint8)DIO_ERROR)
    {
        /* The channel id passed to the Api is invalid. Report error id DIO_E_PARAM_INVALID_CHANNEL_ID to the error hook Api */
        (void)Det_ReportError((uint16)DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_WRITECHANNEL_ID, DIO_E_PARAM_INVALID_CHANNEL_ID);

        ErrStatus = E_NOT_OK;
    }

    if (ErrStatus == (uint8)E_OK)
#endif
    {
        /* GpioBaseAddr will hold the port address */
        GpioBaseAddr = Dio_GetGpioBaseAddr(PortNumber);

        SchM_Enter_Dio_DIO_EXCLUSIVE_AREA_01();
        /* Firstly, Read GPIO_PORTA_FUNC[n] register value, then modify the DR bit and write the modified value back to register */
        RegisterVal = REG_READ32(GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + ((uint32)PinNumber)*4U);

        if (Level == (uint8)STD_LOW)
        {
            /* Output low level */
            RegisterVal &= ~GPIO_PORTAn_FUNC_DR_BIT_MASK;
        }
        else
        {
            /* Output high level */
            RegisterVal |= GPIO_PORTAn_FUNC_DR_BIT_MASK;
        }


        /* Write to the GPIO_PORTA_FUNC[n] register to reflect at the channel*/
        REG_WRITE32((GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + ((uint32)PinNumber)*4U), RegisterVal);
#if(CDD_DIO_STL == STD_ON)
        while(ErrorCount < 3U)
        {
            if(REG_READ32(GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + ((uint32)PinNumber)*4U) != RegisterVal)
            {
                ErrorCount++;
                REG_WRITE32((GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + ((uint32)PinNumber)*4U), RegisterVal);
            }
            else
            {
                break;
            }
        }
        if(ErrorCount == 3U)
        {
            Diag_DioErrorRepport(GpioBaseAddr,2U,(((uint32)DIO_WRITECHANNEL_ID)<<16) | (uint32)ChannelId);
        }
        else
        {
            if(ErrorCount != 0U)
            {
                 Diag_DioErrorRepport(GpioBaseAddr,3U,(((uint32)DIO_WRITECHANNEL_ID)<<16) | (uint32)ChannelId);
            }
        }
#endif
        SchM_Exit_Dio_DIO_EXCLUSIVE_AREA_01();
    }
}

/**
* @brief        Returns the level of all channels of specified port.
* @details      This function will return the level of all channels
*               belonging to the specified port.
*
* @param[in]    PortId      Specifies the required port id.
*
* @return       Levels of all channels of specified port.
*
* @implements   Dio_ReadPort_Activity
*
* @api
*/
Dio_PortLevelType Dio_ReadPort(Dio_PortType PortId)
{
    Dio_PortLevelType  retVal = (Dio_PortLevelType)STD_LOW;
    uint32             GpioBaseAddr;
    uint32             RegisterVal;

#if (DIO_DEV_ERROR_DETECT == STD_ON)
    uint8 ErrStatus = E_OK;
    /* Return value should be zero for errors*/
    retVal = (Dio_PortLevelType)STD_LOW;

    if (Dio_CheckPortId(PortId) == (uint8)DIO_ERROR)
    {
        /* The port id passed to the Api is invalid. Report error id DIO_E_PARAM_INVALID_PORT_ID to the error hook Api */
        (void)Det_ReportError((uint16)DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_READPORT_ID, DIO_E_PARAM_INVALID_PORT_ID);

        ErrStatus = E_NOT_OK;
    }

    if (ErrStatus == (uint8)E_OK)
#endif
    {
        /* GpioBaseAddr will hold the port address */
        GpioBaseAddr = Dio_GetGpioBaseAddr(PortId);

        /* Read External PORTA register to get the external PORTA pins value */
        RegisterVal = REG_READ32(GpioBaseAddr + GPIO_EXT_PORTA_OFFSET_U32);

        retVal = (Dio_PortLevelType)(RegisterVal & Dio_MaskAllGpioPins[PortId]);
    }

    return (retVal);
}

/**
* @brief          Sets the value of a port.
* @details        This function will set the specified value on the specified
*                 port.
*
* @param[in]      PortId      Specifies the required port id.
* @param[in]      Level       Specifies the required levels for the port pins.
*
* @implements     Dio_WritePort_Activity
*
* @api
*/
void Dio_WritePort(Dio_PortType PortId, Dio_PortLevelType Level)
{
    uint32       GpioBaseAddr;
    uint8        PinIndex;
    uint32       PinMax;
    uint32       RegisterVal;
#if(CDD_DIO_STL == STD_ON)
    uint8           ErrorCount = 0;
#endif

#if (DIO_DEV_ERROR_DETECT == STD_ON)
    uint8 ErrStatus = E_OK;

    if (Dio_CheckPortId(PortId) == (uint8)DIO_ERROR)
    {
        /* The port id passed to the Api is invalid. Report error id DIO_E_PARAM_INVALID_PORT_ID to the error hook Api */
        (void)Det_ReportError((uint16)DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_WRITEPORT_ID, DIO_E_PARAM_INVALID_PORT_ID);

        ErrStatus = E_NOT_OK;
    }

    if (ErrStatus == (uint8)E_OK)
#endif
    {
        /* GpioBaseAddr will hold the port address */
        GpioBaseAddr = Dio_GetGpioBaseAddr(PortId);

        if(PortId == 2U)
        {
            PinMax = DIO_PORT2_PIN_MAX;
        }
        else
        {
            PinMax = DIO_PORT0_1_PIN_MAX;
        }

        for (PinIndex = DIO_NUMBER_0; PinIndex < PinMax; PinIndex++)
        {
            SchM_Enter_Dio_DIO_EXCLUSIVE_AREA_03();
            /* Firstly, Read GPIO_PORTA_FUNC[n] register value, then modify the DR bit and write the modified value back */
	        RegisterVal = REG_READ32(GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + ((uint32)PinIndex)*4U);

            if (((Level >> PinIndex) & (uint32)DIO_NUMBER_1) !=  (uint32)0)
            {
                RegisterVal |= GPIO_PORTAn_FUNC_DR_BIT_MASK;
            }
            else
            {
                RegisterVal &= ~GPIO_PORTAn_FUNC_DR_BIT_MASK;
            }

            /* Write the modified value back to GPIO_PORT_FUNC register */
            REG_WRITE32((GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + ((uint32)PinIndex)*4U), RegisterVal);
#if(CDD_DIO_STL == STD_ON)
            while(ErrorCount < 3U)
            {
                if(REG_READ32(GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + ((uint32)PinIndex)*4U) != RegisterVal)
                {
                    ErrorCount++;
                    REG_WRITE32((GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + ((uint32)PinIndex)*4U), RegisterVal);
                }
                else
                {
                    break;
                }
            }
            if(ErrorCount == 3U)
            {
                Diag_DioErrorRepport(GpioBaseAddr,2U,(((uint32)DIO_WRITEPORT_ID)<<16) | (uint32)PortId);
            }
            else
            {
                if(ErrorCount != 0U)
                {
                    Diag_DioErrorRepport(GpioBaseAddr,3U,(((uint32)DIO_WRITEPORT_ID)<<16) | (uint32)PortId);
                }
            }
#endif
            SchM_Exit_Dio_DIO_EXCLUSIVE_AREA_03();
        }
    }
}

/**
* @brief          This service reads a subset of the adjoining bits of a port.
* @details        This function will read a subset of adjoining bits of a
*                 port (channel group).
*
* @param[in]      ChannelGroupIdPtr Pointer to the channel group.
*
* @return         The channel group levels.
*
* @implements     Dio_ReadChannelGroup_Activity
*
* @api
*/
Dio_PortLevelType Dio_ReadChannelGroup(const Dio_ChannelGroupType* ChannelGroupIdPtr)
{
    uint32              GpioBaseAddr;
    Dio_PortLevelType   retVal;
    uint32              RegisterVal;

#if (DIO_DEV_ERROR_DETECT == STD_ON)
    uint8 ErrStatus = E_OK;

    /* Return value should be zero for errors*/
    retVal = (Dio_PortLevelType)STD_LOW;

    if (Dio_CheckGroupId(ChannelGroupIdPtr) == (uint8)DIO_ERROR)
    {
        /* The channel group id passed to the Api is invalid. Report error id DIO_E_PARAM_INVALID_GROUP_ID to the error hook Api */
        (void)Det_ReportError((uint16)DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_READCHANNELGROUP_ID, DIO_E_PARAM_INVALID_GROUP_ID);

        ErrStatus = E_NOT_OK;
    }

    if (ErrStatus == (uint8)E_OK)
#endif
    {
        /* GpioBaseAddr will hold the port address */
        GpioBaseAddr = Dio_GetGpioBaseAddr(ChannelGroupIdPtr->port);

        /* Read External PORTA register to get the external PORTA pins value */
        RegisterVal = REG_READ32(GpioBaseAddr + GPIO_EXT_PORTA_OFFSET_U32);

        /* do the masking of the channel group */
        retVal = (Dio_PortLevelType)(RegisterVal & (uint32)(ChannelGroupIdPtr->mask));

        /* do the shifting so that the values read by the function are aligned to the LSB */
        retVal = (retVal >> (uint8)(ChannelGroupIdPtr->offset));
    }

    return (retVal);
}

/**
* @brief          Sets a subset of the adjoining bits of a port to the
*                 specified levels.
* @details        This function will set a subset of adjoining bits of a port
*                 (channel group) to the specified levels without changing
*                 the remaining channels of the port and channels that
*                 are configured as input.
*                 This function will do the masking of the channels and will
*                 do the shifting so that the values written by the function
*                 are aligned to the LSB.
*
* @param[in]      ChannelGroupIdPtr Pointer to the channel group.
* @param[in]      Level       Desired levels for the channel group.
*
* @implements     Dio_WriteChannelGroup_Activity
*
* @api
*/
void Dio_WriteChannelGroup(const Dio_ChannelGroupType* ChannelGroupIdPtr, Dio_PortLevelType Level)
{
    uint32              GpioBaseAddr;
    uint32              PinIndex;
    uint32              PortVal;
    uint32              RegisterVal;
    uint32              PinMax;
#if(CDD_DIO_STL == STD_ON)
    uint8           ErrorCount = 0;
#endif

#if (DIO_DEV_ERROR_DETECT == STD_ON)
    uint8 ErrStatus = E_OK;

    /* Verify Group Id */
    if (Dio_CheckGroupId(ChannelGroupIdPtr) == (uint8)DIO_ERROR)
    {
        /* The channel group id passed to the Api is invalid. Report error id DIO_E_PARAM_INVALID_GROUP_ID to the error hook Api */
        (void)Det_ReportError((uint16)DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_WRITECHANNELGROUP_ID, DIO_E_PARAM_INVALID_GROUP_ID);

        ErrStatus = E_NOT_OK;
    }

    if (ErrStatus == (uint8)E_OK)
#endif
    {
        if(ChannelGroupIdPtr->port == 2U)
        {
            PinMax = DIO_PORT2_PIN_MAX;
        }
        else
        {
            PinMax = DIO_PORT0_1_PIN_MAX;
        }
        /* GpioBaseAddr will hold the port address */
        GpioBaseAddr = Dio_GetGpioBaseAddr(ChannelGroupIdPtr->port);

        PortVal = (uint32)( ((uint32)Level << (uint32)ChannelGroupIdPtr->offset) & (uint32)ChannelGroupIdPtr->mask);

        for (PinIndex = DIO_NUMBER_0; PinIndex < PinMax; PinIndex++)
        {
            if ( (((uint32)ChannelGroupIdPtr->mask >> PinIndex) & (uint32)DIO_NUMBER_1) != DIO_NUMBER_0 )
            {
                SchM_Enter_Dio_DIO_EXCLUSIVE_AREA_04();
                /* Firstly, Read GPIO_PORTA_FUNC[n] register value, then modify the DR bit and write the modified value back */
                RegisterVal = REG_READ32(GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + PinIndex*4U);

                if ( ((PortVal >> PinIndex) & (uint32)DIO_NUMBER_1) != DIO_NUMBER_0)
                {
                    RegisterVal |= GPIO_PORTAn_FUNC_DR_BIT_MASK;
                }
                else
                {
                    RegisterVal &= ~GPIO_PORTAn_FUNC_DR_BIT_MASK;
                }

                /* Write the modified value back to GPIO_PORT_FUNC register */
                REG_WRITE32((GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + PinIndex*4U), RegisterVal);

#if(CDD_DIO_STL == STD_ON)
                while(ErrorCount < 3U)
                {
                    if(REG_READ32(GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + ((uint32)PinIndex)*4U) != RegisterVal)
                    {
                        ErrorCount++;
                        REG_WRITE32((GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + PinIndex*4U), RegisterVal);
                    }
                    else
                    {
                        break;
                    }
                }
                if(ErrorCount == 3U)
                {
                    Diag_DioErrorRepport(GpioBaseAddr,2U,(((uint32)DIO_WRITECHANNELGROUP_ID)<<16) | (uint32)(ChannelGroupIdPtr->port));
                }
                else
                {
                    if(ErrorCount != 0U)
                    {
                        Diag_DioErrorRepport(GpioBaseAddr,3U,(((uint32)DIO_WRITECHANNELGROUP_ID)<<16) | (uint32)(ChannelGroupIdPtr->port));
                    }
                }
#endif
                SchM_Exit_Dio_DIO_EXCLUSIVE_AREA_04();
            }
        }
    }
}

#if (STD_ON == DIO_VERSION_INFO_API)
/**
* @brief          Service to get the version information of this module.
* @details        The @p Dio_GetVersionInfo() function shall return the version
*                 information of this module. The version information includes:
*                 - Module Id.
*                 - Vendor Id.
*                 - Vendor specific version numbers.
*                 .
*
* @param[in,out]  VersionInfo Pointer to where to store the version
*                             information of this module.
*
* @pre            This function can be used only if @p DIO_VERSION_INFO_API
*                 has been enabled.
*
* @implements     Dio_GetVersionInfo_Activity
*
* @api
*/
void Dio_GetVersionInfo(Std_VersionInfoType* VersionInfo)
{
#if (DIO_DEV_ERROR_DETECT == STD_ON)
    if (VersionInfo == NULL_PTR)
    {
        /* The version info pointer passed to the Api is invalid. Report error id DIO_E_PARAM_POINTER to the error hook Api */
        (void)Det_ReportError((uint16)DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_GETVERSIONINFO_ID, DIO_E_PARAM_POINTER);
    }
    else
#endif
    {
        VersionInfo->vendorID           = (uint16)DIO_VENDOR_ID;
        VersionInfo->moduleID           = (uint16)DIO_MODULE_ID;
        VersionInfo->sw_major_version   = (uint8)DIO_SW_MAJOR_VERSION;
        VersionInfo->sw_minor_version   = (uint8)DIO_SW_MINOR_VERSION;
        VersionInfo->sw_patch_version   = (uint8)DIO_SW_PATCH_VERSION;
    }
}
#endif /* (STD_ON == DIO_DEV_ERROR_DETECT) */

#if (STD_ON == DIO_FLIP_CHANNEL_API)
/**
* @brief          Inverts the level of a channel.
* @details        If the specified channel is configured as an output channel,
*                 this function shall invert the level of the specified
*                 channel. If the specified channel is configured as an
*                 input channel, this function shall have no influence
*                 on the physical output and on the result of the next
*                 read service.
*
* @param[in]      ChannelId   Specifies the required channel id.
*
* @return                     Returns the level of the corresponding pin as
*                             @p STD_HIGH or @p STD_LOW.
* @retval STD_HIGH            The logical level of the corresponding pin is 1.
* @retval STD_LOW             The logical level of the corresponding Pin is 0.
*
* @pre            This function can be used only if @p DIO_FLIP_CHANNEL_API
*                 has been enabled.
*
* @implements     Dio_FlipChannel_Activity
*
* @api
*/
Dio_LevelType Dio_FlipChannel(Dio_ChannelType ChannelId)
{
    uint32              GpioBaseAddr;
    Dio_LevelType       retVal;
    Dio_PortType        PortNumber;
    uint8               PinNumber;
    uint32              PinPosition;
    uint32              RegisterVal;
    Dio_LevelType       channelLevel = (Dio_LevelType)STD_LOW;
#if(CDD_DIO_STL == STD_ON)
    uint8           ErrorCount = 0;
#endif

    /* GetPortNumber will get the Port Number */
    PortNumber = Dio_GetPortNumber(ChannelId);
    /* GetPinNumber will get the Pin Number */
    PinNumber = Dio_GetPinNumber(ChannelId);

#if (DIO_DEV_ERROR_DETECT == STD_ON)
    uint8 ErrStatus = E_OK;

    /* Return value should be zero for errors*/
    retVal = (Dio_LevelType)STD_LOW;

    if (Dio_CheckChannelId(ChannelId, PortNumber, PinNumber) == (uint8)DIO_ERROR)
    {
        /* The channel id passed to the Api is invalid. Report error id DIO_E_PARAM_INVALID_CHANNEL_ID to the error hook Api */
        (void)Det_ReportError((uint16)DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_FLIPCHANNEL_ID, DIO_E_PARAM_INVALID_CHANNEL_ID);

        ErrStatus = E_NOT_OK;
    }

    if (ErrStatus == (uint8)E_OK)
#endif
    {
        /* GpioBaseAddr will hold the gpio port address */
        GpioBaseAddr = Dio_GetGpioBaseAddr(PortNumber);

        /* Get the Pin position */
        PinPosition = ((uint32)DIO_NUMBER_1 << PinNumber);

        /* Read External PORTA register to get the external PORTA pins value */
        RegisterVal = REG_READ32(GpioBaseAddr + GPIO_EXT_PORTA_OFFSET_U32);

        if ((PinPosition & RegisterVal) != (uint32)STD_LOW)
        {
            channelLevel = (Dio_LevelType)STD_LOW;
        }
        else
        {
            channelLevel = (Dio_LevelType)STD_HIGH;
        }

        SchM_Enter_Dio_DIO_EXCLUSIVE_AREA_00();
        /* Write to the GPIO_PORTA_FUNC[n] register to reflect at the channel*/
        /* Firstly, Read GPIO_PORTA_FUNC[n] register value, then modify the DR bit and write the modified value back */
        RegisterVal = REG_READ32(GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + ((uint32)PinNumber)*4U);

        if ( channelLevel == (Dio_LevelType)STD_HIGH)
        {
            RegisterVal |= GPIO_PORTAn_FUNC_DR_BIT_MASK;
        }
        else
        {
            RegisterVal &= ~GPIO_PORTAn_FUNC_DR_BIT_MASK;
        }

        /* Write the modified value back to GPIO_PORT_FUNC register */
        REG_WRITE32((uint32)(GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + ((uint32)PinNumber)*4U), RegisterVal);

#if(CDD_DIO_STL == STD_ON)
        while(ErrorCount < 3U)
        {
            if(REG_READ32(GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + ((uint32)PinNumber)*4U) != RegisterVal)
            {
                ErrorCount++;
                REG_WRITE32((uint32)(GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + ((uint32)PinNumber)*4U), RegisterVal);
            }
            else
            {
                break;
            }
        }
        if(ErrorCount == 3U)
        {
            Diag_DioErrorRepport(GpioBaseAddr,2U,(((uint32)DIO_FLIPCHANNEL_ID)<<16) | (uint32)(ChannelId));
        }
        else
        {
            if(ErrorCount != 0U)
            {
                Diag_DioErrorRepport(GpioBaseAddr,3U,(((uint32)DIO_FLIPCHANNEL_ID)<<16) | (uint32)(ChannelId));
            }

        }
#endif
        SchM_Exit_Dio_DIO_EXCLUSIVE_AREA_00();
        /* Read back the Channel level and decide the return value */
        retVal = (Dio_LevelType)(( PinPosition & REG_READ32(GpioBaseAddr + GPIO_EXT_PORTA_OFFSET_U32) ) >> PinNumber);
    }

    return (retVal);
}
#endif /* (STD_ON == DIO_FLIP_CHANNEL_API) */

#if (STD_ON == DIO_MASKEDWRITEPORT_API)
/**
* @brief          Service to set the value of a given port with required mask.
* @details        The Dio_MaskedWritePort function shall set the specified value
*                 for the channels in the specified port if the corresponding bit
*                 in Mask is '1'.
*                 When the Dio_MaskedWritePort function is called, DIO Channels
*                 that are configured as input shall remain unchanged.
*
* @param[in]      PortId   ID of DIO port.
* @param[in]      Level   Value to be written.
* @param[in]      Mask   Channels to be masked in the port.
*
* @return                     None.
*
* @implements     Dio_MaskedWritePort_Activity
*
* @api
*/
void Dio_MaskedWritePort(Dio_PortType PortId, Dio_PortLevelType Level, Dio_PortLevelType Mask)
{
    uint32       GpioBaseAddr;
    uint32       RegisterVal;
    uint8        PinIndex;
    uint8        PinMax;
#if(CDD_DIO_STL == STD_ON)
    uint8           ErrorCount = 0;
#endif

#if (DIO_DEV_ERROR_DETECT == STD_ON)
    uint8 ErrStatus = E_OK;

    if (Dio_CheckPortId(PortId) == (uint8)DIO_ERROR)
    {
        /* The port id passed to the Api is invalid. Report error id DIO_E_PARAM_INVALID_PORT_ID to the error hook Api */
        (void)Det_ReportError((uint16)DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_MASKWRITEPORT_ID, DIO_E_PARAM_INVALID_PORT_ID);

        ErrStatus = E_NOT_OK;
    }

    if (ErrStatus == (uint8)E_OK)
#endif
    {
        if(PortId == 2U)
        {
            PinMax = DIO_PORT2_PIN_MAX;
        }
        else
        {
            PinMax = DIO_PORT0_1_PIN_MAX;
        }

        /* GpioBaseAddr will hold the port address */
        GpioBaseAddr = Dio_GetGpioBaseAddr(PortId);

        for (PinIndex = (uint8)DIO_NUMBER_0; PinIndex < PinMax; PinIndex++)
        {
            if (((Mask >> PinIndex) & (uint32)DIO_NUMBER_1) !=  (uint32)0)
            {
                SchM_Enter_Dio_DIO_EXCLUSIVE_AREA_02();
                RegisterVal = REG_READ32(GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 +((uint32)PinIndex)*4U);

                if (((Level >> PinIndex) & (uint32)DIO_NUMBER_1) !=  (uint32)0)
                {
                    RegisterVal |= GPIO_PORTAn_FUNC_DR_BIT_MASK;
                }
                else
                {
                    RegisterVal &= ~GPIO_PORTAn_FUNC_DR_BIT_MASK;
                }

                /* Write the modified value back to GPIO_PORT_FUNC register */
                REG_WRITE32((GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + ((uint32)PinIndex)*4U), RegisterVal);

#if(CDD_DIO_STL == STD_ON)
                while(ErrorCount < 3U)
                {
                    if(REG_READ32(GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + ((uint32)PinIndex)*4U) != RegisterVal)
                    {
                        ErrorCount++;
                        REG_WRITE32((GpioBaseAddr + GPIO_PORTA0_FUNC_OFFSET_U32 + ((uint32)PinIndex)*4U), RegisterVal);
                    }
                    else
                    {
                        break;
                    }
                }
                if(ErrorCount == 3U)
                {
                    Diag_DioErrorRepport(GpioBaseAddr,2U,(((uint32)DIO_MASKWRITEPORT_ID)<<16) | (uint32)(PortId));
                }
                else
                {
                    if(ErrorCount != 0U)
                    {
                        Diag_DioErrorRepport(GpioBaseAddr,3U,(((uint32)DIO_MASKWRITEPORT_ID)<<16) | (uint32)(PortId));
                    }
                }
#endif
                SchM_Exit_Dio_DIO_EXCLUSIVE_AREA_02();
            }
        }
    }
}
#endif /* (STD_ON == DIO_MASKEDWRITEPORT_API) */

#define DIO_STOP_SEC_CODE
#include "Dio_MemMap.h"

#ifdef __cplusplus
}
#endif
