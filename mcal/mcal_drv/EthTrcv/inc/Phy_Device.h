/*==================================================================================================
*   Project              : AUTOSAR 4.4
*   Platform             : M57
*   Peripheral           : STUB
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/

#ifndef PHY_DEVICE_H
#define PHY_DEVICE_H

/**
*   @file
*
*   @addtogroup ETH PHY DEVICE
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Eth_GeneralTypes.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/* Generic MII registers. */
#define MII_BMCR	0x00	/* Basic mode control register */
#define MII_BMSR	0x01	/* Basic mode status register  */
#define MII_PHYSID1	0x02	/* PHYS ID 1                   */
#define MII_PHYSID2	0x03	/* PHYS ID 2                   */
#define MII_ADVERTISE	0x04	/* Advertisement control reg   */
#define MII_CTRL1000	0x09	/* 1000BASE-T control          */

/**
 * @struct phy_driver
 * @brief Structure representing a PHY driver.
 */
typedef struct phy_driver {
	const char *name;
	uint8 phy_addr;
	unsigned int uid;
	unsigned int mask;
	Std_ReturnType (*config)(uint8 CtrlIdx, uint8 phy_addr);
} Phy_Driver;

#ifdef PHY_DEBUG_PRINT
#define phy_debug_print(fmt, ...) Mcal_Printf("[DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
#define phy_debug_print(fmt, ...) (void)0
#endif

/*==================================================================================================
*                                            ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

extern Std_ReturnType Rtl8211f_Config(uint8 CtrlIdx, uint8 phy_addr);

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

Std_ReturnType Match_Phy_Driver(uint8 CtrlIdx);

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* ETHTRCV_H */
