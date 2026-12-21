//PRQA S 0292, 3200 EOF

/*
*   (c) Copyright 2024 AXERA
*
*   AXERA Confidential. This software is owned or controlled by AXERA and may only be used strictly
*   in accordance with the applicable license terms.  By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms.  If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
*
*   This file contains sample code only. It is not part of the production code deliverables.
*/

#ifdef __cplusplus
extern "C" {
#endif


/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Mcu.h"
#include "Port.h"
#include "Axdma.h"
#include "Axdma_Demo.h"
#include "McalLib.h"
#include "Diag.h"

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/


/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

void Axdma_Demo(void)
{
	int ret = 0;
	static int cnt = 0;
	int linux_boot = 12;

	cnt++;

#if (MCAL_AXDMA_STL == STD_ON)
	if (cnt == linux_boot + 1) {
		printf("\nAxdma Diag_SetInjection 0\n");
		Diag_SetInjection(13, 0, 1);
	} else if (cnt == linux_boot + 2) {
		printf("\nAxdma Diag_SetInjection 2\n");
		Diag_SetInjection(13, 2, 1);
	} else if (cnt == linux_boot + 3) {
		printf("\nAxdma Diag_SetInjection 3\n");
		Diag_SetInjection(13, 3, 1);
	} else if (cnt == linux_boot + 4) {
		printf("\nAxdma Diag_SetInjection 18\n");
		Diag_SetInjection(13, 18, 1);
	} else if (cnt == linux_boot + 5) {
		printf("\nAxdma Diag_SetInjection 19\n");
#if 0
		Diag_SetInjection(13, 19, 1);
#else
		// 0x200000 ~ 0x3fffff is Safety ocm space
		// 0x000000 ~ 0x1fffff is Safety Reserved space
		ret = Axdma_Memcpy(0x3ff000, 0x1ff800, 0x100);
		if (ret != E_OK) {
			printf("Axdma_Memcpy %d error, ret %d\n", cnt, ret);
		} else {
			printf("Axdma_Memcpy %d done\n", cnt);
		}
#endif
	} else if (cnt == linux_boot + 6) {
		printf("\nAxdma Diag_SetInjection 20\n");
#if 0
		Diag_SetInjection(13, 20, 1);
#else
		// 0x200000 ~ 0x3fffff is Safety ocm space
		// 0x000000 ~ 0x1fffff is Safety Reserved space
		ret = Axdma_Memcpy(0x1ff000, 0x3ff800, 0x100);
		if (ret != E_OK) {
			printf("Axdma_Memcpy %d error, ret %d\n", cnt, ret);
		} else {
			printf("Axdma_Memcpy %d done\n", cnt);
		}
#endif
	} else if (cnt == linux_boot + 7) {
		printf("\nAxdma Diag_SetInjection 21\n");
		Diag_SetInjection(13, 21, 1);
	} else if (cnt == linux_boot + 8) {
		printf("\nAxdma Diag_SetInjection 22\n");
		Diag_SetInjection(13, 22, 1);
	} else if (cnt == linux_boot + 9) {
		printf("\nAxdma Diag_SetInjection 23\n");
		Diag_SetInjection(13, 23, 1);
	} else if (cnt == linux_boot + 10) {
		printf("\nAxdma Diag_SetInjection 24\n");
		Diag_SetInjection(13, 24, 1);
	} else if (cnt == linux_boot + 12) {
		printf("\nAxdma Diag_SetInjection 25\n");
		Diag_SetInjection(13, 25, 1);
	}
#endif

	if(cnt < linux_boot + 20) {
		// 0x200000 ~ 0x3fffff is Safety ocm space
		ret = Axdma_Memcpy(0x3ff000, 0x3ff800, 0x100);
		if (ret != E_OK) {
			printf("Axdma_Memcpy %d error, ret %d\n", cnt, ret);
		} else {
			printf("Axdma_Memcpy %d done\n", cnt);
		}
	}
}

#ifdef __cplusplus
}
#endif

/** @} */
