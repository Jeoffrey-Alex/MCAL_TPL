/**
*   @file    McalLib.h
*   @implements McalLib.h_Artifact
*   @version 1.0.0
*
*   @brief   Mcal library.
*   @details Provides basic Api services for mcal module driver.
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : none
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*=================================================================================================
=================================================================================================*/
#ifndef MCALLIB_H
#define MCALLIB_H

#ifdef __cplusplus
extern "C"{
#endif

/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
#include "Mcal.h"
#include "common_spl.h"
#include "McalLib_Cfg.h"

#ifndef _LINARO_C_M57_
#include <string.h>
#endif
/*=================================================================================================
*                                          CONSTANTS
=================================================================================================*/


/*=================================================================================================
*                                      DEFINES AND MACROS
=================================================================================================*/
#define DELAY_TMR32_BASE            (0x6c7000U + (0x1000U * DELAY_TIMER32))

//PRQA S 4601,4604,0660 EOF
#define printf (void)Mcal_Printf

#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))

#define BITS_PER_INT				32U	/*64-bit CPU, sizeof(int)=4 */
#define BITS_PER_LONG				64U	/*64-bit CPU, sizeof(long)=8 */

#define GENMASK(h, l) (((~0U) << (l)) & (~0U >> (BITS_PER_INT - 1U - (h))))
#define GENMASK_ULL(h, l)   (((~0ULL) << (l)) & (~0ULL >> (BITS_PER_LONG - 1U - (h))))

#define  DEVICE_AB_MARK_SUCCESS_NOTIFY_REG_ADDR  (0x6100000U + 0xC4U)
#define  DEVICE_AB_MARK_SUCCESS_NOTIFY_REG_MASK  (0xFFU)
#define  DEVICE_AB_MARK_SUCCESS                  (0xABU)
/*=================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
=================================================================================================*/

/** @brief index of R5 MPIDR Aff0 Core ID supported */
typedef enum
{
	Core_ID_0  = 0U,
	Core_ID_1  = 1U,
} CoreIDType;

typedef enum
{
	TIME_USEC = 0U,
	TIME_MSEC = 1U,
	TIME_SEC = 2U,
} TimeUintType;

typedef struct boot_params_rcore {
	union
    {
		uint8 reserved[768];
		struct
        {
			union
            {
				struct
                {
					uint32 magic;
					uint32 crc32;
					/**
					* @brief The safety sys abort information passed from MCU to RTOS
					*        This field corresponds to the "safety_rst_alarm" register of the safety_island_glb_aon
					*/
					uint32 safety_abort_alarm;
					/**
					* @brief The top sys abort information passed from MCU to RTOS
					*        This field corresponds to the "abort_alarm" register of the top_glb
					*/
					uint32 top_abort_alarm;
					/**
					* @brief The RTOS rollback version passed from MCU to RTOS
					*/
					uint32 rtos_rollback_version;
					/* to add */
				};
				uint8 reserved0[128];
			};
			uint8 remap_config[128];
			uint8 safety_partitions[11*40];
			/* to add */
		};
	};
} boot_params_rcore_t;

/*==================================================================================================
                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
extern boot_params_rcore_t* const pBootParams;
/*=================================================================================================
*                                    FUNCTION PROTOTYPES
=================================================================================================*/

#define MCALLIB_START_SEC_CODE
#include "McalLib_MemMap.h"

void Mcal_DelayUs(uint32 Us);

void Mcal_DelayMs(uint32 Ms);

void Mcal_DelayS(uint32 S);

#if (MCAL_CURRENT_TIME_API == STD_ON)
uint64 Mcal_GetCurrTime(TimeUintType time_unit);

void Mcal_DelayTimerOverFlw_Cbk(void);
#endif

int Mcal_Printf (const char *fmt, ...);

uint32 armR5ReadMpidrReg(void);

CoreIDType Mcal_GetCoreID(void);

void ax_memcpy(void *dest, const void *src, uint32 count);

void ax_memset(void *start, uint8 value, uint32 len);

int ax_memcmp(const void * cs,const void * ct,uint32 count);


int ffs64(uint64 x);

int ffs32(uint32 x);

int fls64(uint64 x);

int fls32(uint32 x);

#ifndef _ARM_DS6_C_M57_
void * memcpy(void *dest, const void *src, uint32 count);

void * memset(void * s,int c,uint32 count);

char * strcpy(char * dest,const char *src);

char * strncpy(char * dest,const char *src,uint32 count);

int strcmp(const char * cs,const char * ct);

int strncmp(const char * cs,const char * ct,uint32 count);
#endif

int raise(void);

uint64 Mcal_Virt2PhyAddr(uint32 VirtAddr);
uint32 Mcal_Phy2VirtAddr(uint64 PhyAddr);

boolean is_device_boot_ab_mark_success(void);

#define MCALLIB_STOP_SEC_CODE
#include "McalLib_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif
