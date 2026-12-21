/*-------------------------------- Arctic Core ------------------------------
 * Copyright (C) 2013, ArcCore AB, Sweden, www.arccore.com.
 * Contact: <contact@arccore.com>
 *
 * You may ONLY use this file:
 * 1)if you have a valid commercial ArcCore license and then in accordance with
 * the terms contained in the written license agreement between you and ArcCore,
 * or alternatively
 * 2)if you follow the terms found in GNU General Public License version 2 as
 * published by the Free Software Foundation and appearing in the file
 * LICENSE.GPL included in the packaging of this file or here
 * <http://www.gnu.org/licenses/old-licenses/gpl-2.0.txt>
 *-------------------------------- Arctic Core -----------------------------*/

/** @file e2e_types_common.h
 * General e2e types definitions.
 */

#ifndef __E2E_TYPES_COMMON_H
#define __E2E_TYPES_COMMON_H

#include "McalLib.h"
#include "Std_Types.h"
#include "Platform_Types.h"
#include "E2E_cfg.h"

#ifndef FALSE
#define FALSE		0
#endif
#ifndef TRUE
#define TRUE		1
#endif

#if 0
typedef uint8_t		boolean;
typedef int8_t		sint8;
typedef uint8_t		uint8;
typedef uint8_t		utf8;
typedef char		char_t;
typedef int16_t		sint16;
typedef uint16_t	uint16;
typedef uint16_t	ucs2;
typedef int32_t		sint32;
typedef uint32_t	uint32;
typedef int64_t		sint64;
typedef uint64_t	uint64;
typedef float		float32;
typedef double		float64;
typedef uint8_t		Std_ReturnType;
#endif

typedef enum {
    /**
     * OK: the checks of the Data in this cycle were successful (including counter check).
     */
    E2E_P_OK = 0x00,
    /**
     * Data has a repeated counter.
     */
    E2E_P_REPEATED = 0x01,
    /**
     * The checks of the Data in this cycle were successful,
     * with the exception of counter jump, which changed more than the allowed delta.
     */
    E2E_P_WRONGSEQUENCE = 0x02,
    /**
     * Error not related to counters occurred (e.g. wrong crc, wrong length, wrong Data ID)
     * or the return of the check function was not OK.
     */
    E2E_P_ERROR =  0x03,
    /**
     * No value has been received yet (e.g. during initialization).
     * This is used as the initialization value for the buffer, it is not returned by any E2E profile.
     */
    E2E_P_NOTAVAILABLE = 0x04,
    /**
     * No new data is available.
     */
    E2E_P_NONEWDATA = 0x05
} E2E_PCheckStatusType;

#endif
