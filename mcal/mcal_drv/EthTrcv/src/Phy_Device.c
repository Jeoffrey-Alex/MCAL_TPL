//PRQA S 0380, 3200 EOF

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
#include "Phy_Device.h"
#include "McalLib.h"

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/* Support for Ethernet PHY */
static const Phy_Driver Phy_Drv[2U] = {
	{
		.name = "RealTek RTL8211F",
		.phy_addr = 0x1,
		.uid = 0x1cc916,
		.mask = 0xffffff,
		.config = &Rtl8211f_Config,
	},
	{
		.name = "General Phy",
		.phy_addr = 0x0,
		.uid = 0xffffff,
		.mask = 0xffffff,
		.config = NULL_PTR,
	},
};

/**
 * @brief Matches the PHY driver based on the PHY ID read from the hardware.
 *
 * This function reads the PHY ID from the hardware using the Eth_ReadMii function
 * and matches it against the known PHY drivers in the Phy_Drv array. If a match is found,
 * it calls the configuration function for the matched PHY driver.
 *
 * @param CtrlIdx Index of the Ethernet controller.
 * @return Std_ReturnType Returns E_NOT_OK if no match is found, otherwise returns the result of the PHY driver's configuration function.
 *
 * @note The function assumes that the Phy_Drv array and the Eth_ReadMii function are defined elsewhere.
 */
Std_ReturnType Match_Phy_Driver(uint8 CtrlIdx)
{
	Std_ReturnType ret = E_NOT_OK;
	uint16 id_m = 0, id_l = 0;
	int i = 0, phy_index = 0;
	uint32 phy_id = 0;

	for(i = 0; i < (int)(sizeof(Phy_Drv) / sizeof(Phy_Drv[0])); i++) {
		ret = Eth_ReadMii(CtrlIdx, Phy_Drv[i].phy_addr, MII_PHYSID1, &id_m);
		if(ret != 0U) {
			phy_debug_print("Match_Phy_Driver id_m read fail ret = %d\n",  ret);
		}
		ret = Eth_ReadMii(CtrlIdx, Phy_Drv[i].phy_addr, MII_PHYSID2, &id_l);
		if(ret != 0U) {
			phy_debug_print("Match_Phy_Driver id_l read fail ret = %d\n",  ret);
		}
		phy_id = (uint32)((((uint32)id_m) << 16UL) | (uint32)id_l);
		if ((Phy_Drv[i].uid & Phy_Drv[i].mask) == ((unsigned int)phy_id & Phy_Drv[i].mask)) {
			phy_index = i;
			break;
		}
	}

	if(i >= (int)(sizeof(Phy_Drv) / sizeof(Phy_Drv[0]))) {
		phy_debug_print("Match_Phy_Driver: No Support PHYID = 0x%x Phy Chip!!!\n", phy_id);
		ret = (Std_ReturnType)phy_id;
		return ret;
	}

	return (Std_ReturnType)Phy_Drv[phy_index].config(CtrlIdx, Phy_Drv[phy_index].phy_addr);
}

#ifdef __cplusplus
}
#endif
