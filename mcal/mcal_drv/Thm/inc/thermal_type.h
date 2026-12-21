/*!
 * @file thermal_type.h
 * @version 1.0
 * @date 2024-06-12
 * @brief thermal driver data struct for M57_THERMAL
 *
 * This file contains register definitions and macros for easy access to their
 * bit fields.
 *
 * This file assumes LITTLE endian system.
 */

/* Prevention from multiple including the same memory map */
#if !defined(THERMAL_TYPE_H_)  /* Check if memory map has not been already included */
#define THERMAL_TYPE_H_

#include "Reg_eSys_Common.h"
#include "Reg_eSys_Mcu.h"
#include "StdRegMacros.h"
#include "Reg_eSys.h"

enum thermal_req_cmd {
	THM_HANDSHAKE = 0,
	THM_DATA_GET,
};

struct thermal_virt_msg {
	uint32 src;
	int channel;
	int temp;
	int state;
	enum thermal_req_cmd cmd;
};


#endif  /* #if !defined(THERMAL_TYPE_H_) */
