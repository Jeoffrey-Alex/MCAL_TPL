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

/** @reqSettings DEFAULT_SPECIFICATION_REVISION=4.4.0 */

/** @file E2E.h
 *
 *  The E2E library provides
 *      *The definition of profiles 1,2,4,5 and 6 including check and protect functions
 *      *A state machine describing the logical algorithm of E2E monitoring independent of the used profile
 */

#ifndef E2E_H_
#define E2E_H_

#include "Crc.h"

/* @req SWS_E2E_00017
 * All types included shall be only Std_Types and Std_VersionInfoType
 */
#include "Std_Types.h"

/* @req SWS_E2E_00038
 * The standardized common published parameters
 * shall be published within the header file of this module.
 */
#define E2E_VENDOR_ID                       212
#define E2E_MODULE_ID                       207

#define E2E_AR_RELEASE_MAJOR_VERSION        4u
#define E2E_AR_RELEASE_MINOR_VERSION        4u
#define E2E_AR_RELEASE_REVISION_VERSION     0u

#define E2E_SW_MAJOR_VERSION                1u
#define E2E_SW_MINOR_VERSION                0u
#define E2E_SW_PATCH_VERSION                0u

/* @req SWS_E2E_00011
 * The E2E Library shall report errors detected by library-internal
 * mechanisms to callers of E2E functions through return value.
 */
/* @req SWS_E2E_00047 The following error flags for errors shall be used by all E2E Library functions: */
#define E2E_E_INPUTERR_NULL     0x13U //ASR4.3.0 At least one pointer parameter is a NULL pointer
#define E2E_E_INPUTERR_WRONG    0x17U //ASR4.3.0 At least one input parameter is erroneous, e.g. out of range
#define E2E_E_INTERR            0x19U //ASR4.3.0 An internal library error has occurred (e.g. error detected by program flow monitoring, violated invariant or postcondition)
#define E2E_E_OK                0x00U //ASR4.3.0 Function completed successfully
#define E2E_E_WRONGSTATE        0x1AU //ASR4.3.0 Function executed in wrong state


/* @req SWS_E2E_00032 API: E2E_GetVersionInfo */
/* @req SWS_E2E_00033 The function E2E_GetVersionInfo shall return the version information of the E2E module */
/** @brief Return the version information of E2E module.
 *
 * The function E2E_GetVersionInfo shall return the version
 * information of the E2E module.
 * The version information includes:
 * - Module Id
 * - Vendor Id
 * - sw_major_version
 * - sw_minor_version
 * - sw_patch_version
 *
 *  @param Std_VersionInfoType The type including Module and Vendor ID for the E2E Module.
 *  @return void.
 */
#if (SAFELIB_VERSIONINFO_API == STD_ON) //PRQA S 3332
void E2E_GetVersionInfo(Std_VersionInfoType* versioninfo);
#endif

#endif /* E2E_H_ */
