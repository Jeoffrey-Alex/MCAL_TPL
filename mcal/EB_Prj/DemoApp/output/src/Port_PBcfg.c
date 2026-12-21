/**
* @file    Port_PBcfg.c
* @implements Port_PBcfg.c_Artifact
*
* @version 1.0.1
* @brief   AUTOSAR Port - PORT driver configuration.
* @details This file contains the PORT driver postbuild configuration.
*
* @addtogroup  Port
* @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : Port PinMux
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
==================================================================================================*/

#ifdef __cplusplus
extern "C" {
#endif

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/

#include "Port.h"

/*=================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
=================================================================================================*/


/*=================================================================================================
*                                       LOCAL MACROS
=================================================================================================*/


/*=================================================================================================
*                                      LOCAL CONSTANTS
=================================================================================================*/


/*=================================================================================================
*                                      LOCAL VARIABLES
=================================================================================================*/

/*=================================================================================================
*                                      GLOBAL CONSTANTS
=================================================================================================*/

#define PORT_START_SEC_CONST_32
/*
* @violates @ref PORT_PBCFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref PORT_PBCFG_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Port_MemMap.h"


/**
* @brief Port Pin description data
*       bit 0-7:    pinId 0~31;
*       bit 8-15:   portId 0~2;
*       bit 16-27:  groupX address offset;
*       bit 28-31:  groupId 0~5
*
*/
const uint32 Port_PinDescription[PORT_MAX_PADS] =
{
    0x000C0000, /* G1 GPIO1_A00 */
    0x00180001, /* G1 GPIO1_A01 */
    0x00240002, /* G1 GPIO1_A02 */
    0x00300003, /* G1 GPIO1_A03 */
    0x003C0004, /* G1 GPIO1_A04 */
    0x00480005, /* G1 GPIO1_A05 */
    0x00540006, /* G1 GPIO1_A06 */
    0x00600007, /* G1 GPIO1_A07 */
    0x006C0008, /* G1 GPIO1_A08 */
    0x00780009, /* G1 GPIO1_A09 */
    0x0084000A, /* G1 GPIO1_A10 */
    0x0090000B, /* G1 GPIO1_A11 */
    0x009C000C, /* G1 GPIO1_A12 */
    0x00A8000D, /* G1 GPIO1_A13 */
    0x00B4000E, /* G1 GPIO1_A14 */
    0x00C0000F, /* G1 GPIO1_A15 */
    0x100C0010, /* G2 GPIO1_A16 */
    0x103C0011, /* G2 GPIO1_A17 */
    0x10240012, /* G2 GPIO1_A18 */
    0x10300013, /* G2 GPIO1_A19 */
    0x10180014, /* G2 GPIO1_A20 */
    0x10480015, /* G2 GPIO1_A21 */
    0x200C0016, /* G3 GPIO1_A22 */
    0x20180017, /* G3 GPIO1_A23 */
    0x20900018, /* G3 GPIO1_A24 */
    0x20300019, /* G3 GPIO1_A25 */
    0x2054001A, /* G3 GPIO1_A26 */
    0x2024001B, /* G3 GPIO1_A27 */
    0x203C001C, /* G3 GPIO1_A28 */
    0x2048001D, /* G3 GPIO1_A29 */
    0x2060001E, /* G3 GPIO1_A30 */
    0x206C001F, /* G3 GPIO1_A31 */
    0x20780100, /* G3 GPIO2_A00 */
    0x20840101, /* G3 GPIO2_A01 */
    0x409C0102, /* G5 GPIO2_A02 */
    0x40A80103, /* G5 GPIO2_A03 */
    0x40780104, /* G5 GPIO2_A04 */
    0x40900105, /* G5 GPIO2_A05 */
    0x40C00106, /* G5 GPIO2_A06 */
    0x40D80107, /* G5 GPIO2_A07 */
    0x41080108, /* G5 GPIO2_A08 */
    0x40FC0109, /* G5 GPIO2_A09 */
    0x3084010A, /* G4 GPIO2_A10 */
    0x3054010B, /* G4 GPIO2_A11 */
    0x306C010C, /* G4 GPIO2_A12 */
    0x3078010D, /* G4 GPIO2_A13 */
    0x3060010E, /* G4 GPIO2_A14 */
    0x300C010F, /* G4 GPIO2_A15 */
    0x303C0110, /* G4 GPIO2_A16 */
    0x30240111, /* G4 GPIO2_A17 */
    0x30300112, /* G4 GPIO2_A18 */
    0x30480113, /* G4 GPIO2_A19 */
    0x40F00114, /* G5 GPIO2_A20 */
    0x40B40115, /* G5 GPIO2_A21 */
    0x40540116, /* G5 GPIO2_A22 */
    0x400C0117, /* G5 GPIO2_A23 */
    0x40840118, /* G5 GPIO2_A24 */
    0x40480119, /* G5 GPIO2_A25 */
    0x4030011A, /* G5 GPIO2_A26 */
    0x4018011B, /* G5 GPIO2_A27 */
    0x3018011C, /* G4 GPIO2_A28 */
    0x4060011D, /* G5 GPIO2_A29 */
    0x406C011E, /* G5 GPIO2_A30 */
    0x40E4011F, /* G5 GPIO2_A31 */
    0x40CC0200, /* G5 GPIO3_A00 */
    0x40240201, /* G5 GPIO3_A01 */
    0x403C0202, /* G5 GPIO3_A02 */
    0x50D80203, /* G6 GPIO3_A03 */
    0x50CC0204, /* G6 GPIO3_A04 */
    0x50C00205, /* G6 GPIO3_A05 */
    0x50B40206, /* G6 GPIO3_A06 */
    0x50A80207, /* G6 GPIO3_A07 */
    0x509C0208, /* G6 GPIO3_A08 */
    0x50900209, /* G6 GPIO3_A09 */
    0x5084020A, /* G6 GPIO3_A10 */
    0x5078020B, /* G6 GPIO3_A11 */
    0x506C020C, /* G6 GPIO3_A12 */
    0x5060020D, /* G6 GPIO3_A13 */
    0x5054020E, /* G6 GPIO3_A14 */
    0x503C020F, /* G6 GPIO3_A15 */
    0x50480210, /* G6 GPIO3_A16 */
    0x50240211, /* G6 GPIO3_A17 */
    0x50300212, /* G6 GPIO3_A18 */
    0x500C0213, /* G6 GPIO3_A19 */
    0x50180214, /* G6 GPIO3_A20 */
};


#define PORT_STOP_SEC_CONST_32
/*
* @violates @ref PORT_PBCFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref PORT_PBCFG_REF_2 Precautions shall be taken in order to prevent
* the contents of a header file being included twice
*/
#include "Port_MemMap.h"

#define PORT_START_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref PORT_PBCFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref PORT_PBCFG_REF_2 Repeated include file MemMap.h
*/
#include "Port_MemMap.h"


const Pad_ConfigType Port_PinConfig[PORT_MAX_PADS] =
{

    /* PORT_1_PIN_0 */
    {
        /* Port pins ID */
        0U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_EDGE_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_SINGLE_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_1 */
    {
        /* Port pins ID */
        1U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_2 */
    {
        /* Port pins ID */
        2U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        TRUE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_3 */
    {
        /* Port pins ID */
        3U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_4 */
    {
        /* Port pins ID */
        4U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_5 */
    {
        /* Port pins ID */
        5U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_6 */
    {
        /* Port pins ID */
        6U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_7 */
    {
        /* Port pins ID */
        7U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_8 */
    {
        /* Port pins ID */
        8U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_9 */
    {
        /* Port pins ID */
        9U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_10 */
    {
        /* Port pins ID */
        10U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_11 */
    {
        /* Port pins ID */
        11U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_12 */
    {
        /* Port pins ID */
        12U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_13 */
    {
        /* Port pins ID */
        13U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_14 */
    {
        /* Port pins ID */
        14U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_15 */
    {
        /* Port pins ID */
        15U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_16 */
    {
        /* Port pins ID */
        16U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_17 */
    {
        /* Port pins ID */
        17U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_18 */
    {
        /* Port pins ID */
        18U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_PULL_DOWN,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_19 */
    {
        /* Port pins ID */
        19U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_20 */
    {
        /* Port pins ID */
        20U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_21 */
    {
        /* Port pins ID */
        21U,
        /* Port pins Direction */
        PORT_PIN_OUT,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_PULL_UP,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_HIGH,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_22 */
    {
        /* Port pins ID */
        22U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_23 */
    {
        /* Port pins ID */
        23U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_24 */
    {
        /* Port pins ID */
        24U,
        /* Port pins Direction */
        PORT_PIN_OUT,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_PULL_UP,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_HIGH,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_25 */
    {
        /* Port pins ID */
        25U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_26 */
    {
        /* Port pins ID */
        26U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_27 */
    {
        /* Port pins ID */
        27U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_28 */
    {
        /* Port pins ID */
        28U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_HIGH,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        TRUE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_29 */
    {
        /* Port pins ID */
        29U,
        /* Port pins Direction */
        PORT_PIN_OUT,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_30 */
    {
        /* Port pins ID */
        30U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_HIGH,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_1_PIN_31 */
    {
        /* Port pins ID */
        31U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_0 */
    {
        /* Port pins ID */
        32U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_1 */
    {
        /* Port pins ID */
        33U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_2 */
    {
        /* Port pins ID */
        34U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        TRUE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_3 */
    {
        /* Port pins ID */
        35U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_4 */
    {
        /* Port pins ID */
        36U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_5 */
    {
        /* Port pins ID */
        37U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_6 */
    {
        /* Port pins ID */
        38U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_7 */
    {
        /* Port pins ID */
        39U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_8 */
    {
        /* Port pins ID */
        40U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_9 */
    {
        /* Port pins ID */
        41U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_10 */
    {
        /* Port pins ID */
        42U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_PULL_UP,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_11 */
    {
        /* Port pins ID */
        43U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_12 */
    {
        /* Port pins ID */
        44U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_13 */
    {
        /* Port pins ID */
        45U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_PULL_DOWN,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_14 */
    {
        /* Port pins ID */
        46U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_15 */
    {
        /* Port pins ID */
        47U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_16 */
    {
        /* Port pins ID */
        48U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_17 */
    {
        /* Port pins ID */
        49U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_18 */
    {
        /* Port pins ID */
        50U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_19 */
    {
        /* Port pins ID */
        51U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_20 */
    {
        /* Port pins ID */
        52U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        TRUE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_21 */
    {
        /* Port pins ID */
        53U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        TRUE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_22 */
    {
        /* Port pins ID */
        54U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_23 */
    {
        /* Port pins ID */
        55U,
        /* Port pins Direction */
        PORT_PIN_OUT,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_24 */
    {
        /* Port pins ID */
        56U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_25 */
    {
        /* Port pins ID */
        57U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        TRUE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_26 */
    {
        /* Port pins ID */
        58U,
        /* Port pins Direction */
        PORT_PIN_OUT,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_27 */
    {
        /* Port pins ID */
        59U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_28 */
    {
        /* Port pins ID */
        60U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_29 */
    {
        /* Port pins ID */
        61U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_30 */
    {
        /* Port pins ID */
        62U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_2_PIN_31 */
    {
        /* Port pins ID */
        63U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        TRUE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_0 */
    {
        /* Port pins ID */
        64U,
        /* Port pins Direction */
        PORT_PIN_OUT,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_HIGH,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_1 */
    {
        /* Port pins ID */
        65U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_2 */
    {
        /* Port pins ID */
        66U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_3 */
    {
        /* Port pins ID */
        67U,
        /* Port pins Direction */
        PORT_PIN_OUT,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        12U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_4 */
    {
        /* Port pins ID */
        68U,
        /* Port pins Direction */
        PORT_PIN_OUT,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        12U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_5 */
    {
        /* Port pins ID */
        69U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        12U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_6 */
    {
        /* Port pins ID */
        70U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        12U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_7 */
    {
        /* Port pins ID */
        71U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        12U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_8 */
    {
        /* Port pins ID */
        72U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        12U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_9 */
    {
        /* Port pins ID */
        73U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        12U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_10 */
    {
        /* Port pins ID */
        74U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        12U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_11 */
    {
        /* Port pins ID */
        75U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        12U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_12 */
    {
        /* Port pins ID */
        76U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        12U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_13 */
    {
        /* Port pins ID */
        77U,
        /* Port pins Direction */
        PORT_PIN_OUT,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        12U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_14 */
    {
        /* Port pins ID */
        78U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        12U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_15 */
    {
        /* Port pins ID */
        79U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        12U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_16 */
    {
        /* Port pins ID */
        80U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        12U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_17 */
    {
        /* Port pins ID */
        81U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_PULL_DOWN,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        TRUE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        TRUE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_18 */
    {
        /* Port pins ID */
        82U,
        /* Port pins Direction */
        PORT_PIN_OUT,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_HIGH,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        TRUE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        TRUE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_19 */
    {
        /* Port pins ID */
        83U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        6U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    },
    /* PORT_3_PIN_20 */
    {
        /* Port pins ID */
        84U,
        /* Port pins Direction */
        PORT_PIN_IN,
        /* Port pins mode */
        0U,
        /* Port pins input pull state */
        PORT_PIN_IN_NO_PULL,
        /* Port pins initial outupt level configuration */
        PORT_PIN_LEVEL_LOW,
        /* Port pins drive strength configuration */
        3U,
        /* Port pin schmit filter enable */
        FALSE,
        /* If Mode changeable is enabled */
        #if (PORT_SET_PIN_MODE_API == STD_ON)
        /* Port pin run time mode changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_MODE_API */
        /* If Direction changeable is enabled */
        #if (PORT_SET_PIN_DIRECTION_API == STD_ON)
        /* Port pin run time direction changeable or not configuration */
        FALSE,
        #endif /* PORT_SET_PIN_DIRECTION_API */
        #if (PORT_PIN_INTERRUPT_SUPPORT == STD_ON)
        /* Port pins interrupt enable */
        FALSE,
        /* Port pins interrupt type */
        PORT_PIN_LEVEL_INTERRUPT,
        /* Port pins interrupt Polarity */
        PORT_PIN_FAIL_EDGE_OR_LOW_LEVEL,
        /* Port pins interrupt edge */
        PORT_PIN_BOTH_EDGE,
		/* Port pins interrupt debounce */
		TRUE
        #endif/* PORT_PIN_INTERRUPT_SUPPORT */
    }
};


/**
* @brief This table contains all the Configured Port Pin parameters and the
*        number of Port Pins configured by the tool for the post-build mode
* @violates @ref PORT_PBCFG_REF_4 Violates MISRA 2004 Required Rule 8.10
*/

const Port_ConfigType PortConfigSet =
{
    &Port_PinDescription[0],
    &Port_PinConfig[0]
};

#define PORT_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref PORT_PBCFG_REF_1 only preprocessor statements and comments before '#include'
* @violates @ref PORT_PBCFG_REF_2 Repeated include file MemMap.h
*/
#include "Port_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @} */

/* End of File */
