/*!
 * @file pmu_type.h
 * @version 1.0
 * @date 2024-06-12
 * @brief pmu driver data struct for M57_PMU
 *
 * This file contains register definitions and macros for easy access to their
 * bit fields.
 *
 * This file assumes LITTLE endian system.
 */

/* Prevention from multiple including the same memory map */
#if !defined(PMU_TYPE_H_)  /* Check if memory map has not been already included */
#define PMU_TYPE_H_

#include "Reg_eSys_Common.h"
#include "Reg_eSys_Mcu.h"
#include "StdRegMacros.h"
#include "Reg_eSys.h"

enum pmu_state_cmd {
	PMU_HANDSHAKE = 0,
	PMU_SUSPEND_START,
	PMU_SUSPEND_FAIL,
	PMU_RESUMNE_END,
};

enum pmu_sleep_state {
	MAIN_NOT_READY = 0,
	MAIN_HANDSHAKE,
	MAIN_SUSPEND_START,
	MAIN_SUSPEND_FAIL,
	MAIN_SUSPEND_COMPLETE,
	MAIN_RESUME_START,
	MAIN_RESUME_COMPLETE,
};

struct pmu_virt_msg {
	unsigned int src;
	enum pmu_state_cmd cmd;
};


#endif  /* #if !defined(PMU_TYPE_H_) */
