//PRQA S 0380, 3200, 3332 EOF

#ifdef __cplusplus
extern "C" {
#endif


/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Eth.h"
#include "McalLib.h"
#include "Phy_Device.h"

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/* Basic mode control register. */
#define BMCR_ANRESTART	0x0200U	/* Auto negotiation restart    */
#define BMCR_ISOLATE	0x0400U	/* Isolate data paths from MII */
#define BMCR_ANENABLE	0x1000U	/* Enable auto negotiation     */
#define BMCR_LOOPBACK	0x4000U	/* TXD loopback bits           */
#define BMCR_RESET	0x8000U	/* Reset to default state      */

/* RTL8211F PHY Status Register */
#define MIIM_RTL8211F_PAGE_SELECT	0x1f
#define MIIM_RTL8211F_TX_DELAY	0x100
#define MIIM_RTL8211F_RX_DELAY	0x8
#define MIIM_RTL8211F_LCR	0x10

/* Advertisement control register. */
#define ADVERTISE_CSMA	0x0001U	/* Only selector supported     */
#define ADVERTISE_10HALF	0x0020U	/* Try for 10mbps half-duplex  */
#define ADVERTISE_10FULL	0x0040U	/* Try for 10mbps full-duplex  */
#define ADVERTISE_100HALF	0x0080U	/* Try for 100mbps half-duplex */
#define ADVERTISE_100FULL	0x0100U	/* Try for 100mbps full-duplex */
#define ADVERTISE_100BASE4	0x0200U	/* Try for 100mbps 4k packets  */
#define ADVERTISE_PAUSE_CAP	0x0400U	/* Try for pause               */
#define ADVERTISE_PAUSE_ASYM	0x0800U	/* Try for asymetric pause     */

/* Indicates what features are advertised by the interface. */
#define ADVERTISED_10baseT_Half	(1 << 0)
#define ADVERTISED_10baseT_Full	(1 << 1)
#define ADVERTISED_100baseT_Half	(1 << 2)
#define ADVERTISED_100baseT_Full	(1 << 3)
#define ADVERTISED_1000baseT_Half	(1 << 4)
#define ADVERTISED_1000baseT_Full	(1 << 5)
#define ADVERTISED_Autoneg	(1 << 6)
#define ADVERTISED_TP	(1 << 7)
#define ADVERTISED_AUI	(1 << 8)
#define ADVERTISED_MII	(1 << 9)
#define ADVERTISED_FIBRE	(1 << 10)
#define ADVERTISED_BNC	(1 << 11)
#define ADVERTISED_10000baseT_Full	(1 << 12)
#define ADVERTISED_Pause	(1 << 13)
#define ADVERTISED_Asym_Pause	(1 << 14)

/* 1000BASE-T Control register */
#define ADVERTISE_1000FULL	0x0200U	/* Advertise 1000BASE-T full duplex */
#define ADVERTISE_1000HALF	0x0100U	/* Advertise 1000BASE-T half duplex */

#define ADVERTISE_ALL		(ADVERTISE_10HALF | ADVERTISE_10FULL | \
				  ADVERTISE_100HALF | ADVERTISE_100FULL)

/**
 * @brief Configures the RTL8211F PHY.
 *
 * This function performs the necessary configuration for the RTL8211F PHY, including
 * soft reset, RGMII delay initialization, LED configuration, and advertisement setup.
 *
 * @param CtrlIdx Index of the Ethernet controller.
 * @param phy_addr Address of the PHY.
 *
 * @return Std_ReturnType Returns E_OK if the configuration is successful, otherwise E_NOT_OK.
 *
 */
Std_ReturnType Rtl8211f_Config(uint8 CtrlIdx, uint8 phy_addr)
{
	uint16 Data = 0;
	int adv = 0;
	Std_ReturnType ret = E_NOT_OK;

	/* Provides an Softreset */
	ret = Eth_WriteMii (CtrlIdx, phy_addr, MII_BMCR, BMCR_RESET);
	if(ret != 0U) {
		phy_debug_print("Eth_Phy_Init mii write reg = 0x%x, fail ret = %d\n", MII_BMCR, ret);
	}

	/* Rgmii Rx/Tx Delay Init */
	ret = Eth_WriteMii (CtrlIdx, phy_addr, MIIM_RTL8211F_PAGE_SELECT, 0xd08);
	if(ret != 0U) {
		phy_debug_print("Eth_Phy_Init mii write reg = 0x%x, fail ret = %d\n", MIIM_RTL8211F_PAGE_SELECT, ret);
	}

	/* enable TX-delay for rgmii-id and rgmii-txid, otherwise disable it */
	ret = Eth_ReadMii(CtrlIdx, phy_addr, 0x11, &Data);
	if(ret != 0U) {
		phy_debug_print("Eth_Phy_Init mii read reg = 0x%x, fail ret = %d\n", 0x11, ret);
	}
	Data &= ~((uint16)MIIM_RTL8211F_TX_DELAY);
	ret = Eth_WriteMii (CtrlIdx, phy_addr, 0x11, Data);
	if(ret != 0U) {
		phy_debug_print("Eth_Phy_Init mii write reg = 0x%x, fail ret = %d\n", 0x11, ret);
	}

	/* enable RX-delay for rgmii-id and rgmii-rxid, otherwise disable it */
	ret = Eth_ReadMii(CtrlIdx, phy_addr, 0x15, &Data);
	if(ret != 0U) {
		phy_debug_print("Eth_Phy_Init mii read reg = 0x%x, fail ret = %d\n", 0x15, ret);
	}
	Data &= ~((uint16)MIIM_RTL8211F_RX_DELAY);
	ret = Eth_WriteMii (CtrlIdx, phy_addr, 0x15, Data);
	if(ret != 0U) {
		phy_debug_print("Eth_Phy_Init mii write reg = 0x%x, fail ret = %d\n", 0x15, ret);
	}

	/* Rgmii Delay Inited, restore to default page 0 */
	ret = Eth_WriteMii (CtrlIdx, phy_addr, MIIM_RTL8211F_PAGE_SELECT, 0x0);
	if(ret != 0U) {
		phy_debug_print("Eth_Phy_Init mii write reg = 0x%x, fail ret = %d\n", MIIM_RTL8211F_PAGE_SELECT, ret);
	}

	/* Set green LED for Link, yellow LED for Active */
	ret = Eth_WriteMii (CtrlIdx, phy_addr, MIIM_RTL8211F_PAGE_SELECT, 0xd04);
	if(ret != 0U) {
		phy_debug_print("Eth_Phy_Init mii write reg = 0x%x, fail ret = %d\n", MIIM_RTL8211F_PAGE_SELECT, ret);
	}
	ret = Eth_WriteMii (CtrlIdx, phy_addr, MIIM_RTL8211F_LCR, 0x617f);
	if(ret != 0U) {
		phy_debug_print("Eth_Phy_Init mii write reg = 0x%x, fail ret = %d\n", MIIM_RTL8211F_LCR, ret);
	}
	ret = Eth_WriteMii (CtrlIdx, phy_addr, MIIM_RTL8211F_PAGE_SELECT, 0x0);
	if(ret != 0U) {
		phy_debug_print("Eth_Phy_Init mii write reg = 0x%x, fail ret = %d\n", MIIM_RTL8211F_PAGE_SELECT, ret);
	}

	/* Setup standard advertisement */
	adv = (int)(ADVERTISE_ALL | ADVERTISE_PAUSE_CAP | ADVERTISE_PAUSE_ASYM);
	ret = Eth_WriteMii (CtrlIdx, phy_addr, MII_ADVERTISE, (uint16)adv);
	if(ret != 0U) {
		phy_debug_print("Eth_Phy_Init mii write reg = 0x%x, fail ret = %d\n", MII_ADVERTISE, ret);
	}

	/* Setup 1000M advertisement */
#if STD_ON == CONFIG_AXERA_EMAC_HAPS
	ret = Eth_WriteMii (CtrlIdx, phy_addr, MII_CTRL1000, 0);
	if(ret != 0U) {
		phy_debug_print("Eth_Phy_Init mii write reg = 0x%x, fail ret = %d\n", MII_CTRL1000, ret);
	}
#else
	ret = Eth_ReadMii(CtrlIdx, phy_addr, MII_CTRL1000, &Data);
	if(ret != 0U) {
		phy_debug_print("Eth_Phy_Init mii read reg = 0x%x, fail ret = %d\n", 0x15, ret);
	}
	Data &= ~(ADVERTISE_1000FULL | ADVERTISE_1000HALF);
	Data |= ADVERTISE_1000HALF | ADVERTISE_1000FULL;
	ret = Eth_WriteMii (CtrlIdx, phy_addr, MII_CTRL1000, Data);
	if(ret != 0U) {
		phy_debug_print("Eth_Phy_Init mii write reg = 0x%x, fail ret = %d\n", MII_CTRL1000, ret);
	}
#endif

	/* do BMCR_ANRESTART */
	ret = Eth_ReadMii(CtrlIdx, phy_addr, MII_BMCR, &Data);
	if(ret != 0U) {
		phy_debug_print("Eth_Phy_Init mii read reg = 0x%x, fail ret = %d\n", MII_BMCR, ret);
	}
	Data |= (BMCR_ANENABLE | BMCR_ANRESTART);

	/* Don't isolate the PHY if we're negotiating */
	Data &= ~(BMCR_ISOLATE);
	ret = Eth_WriteMii (CtrlIdx, phy_addr, MII_BMCR, Data);
	if(ret != 0U) {
		phy_debug_print("Eth_Phy_Init mii write reg = 0x%x, fail ret = %d\n", MII_CTRL1000, ret);
	}

	return ret;
}

#ifdef __cplusplus
}
#endif
