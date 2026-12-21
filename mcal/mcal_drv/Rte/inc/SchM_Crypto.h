/**
*   @file    SchM_Crypto.h
*   @version 1.0.0
*
*   @brief   AUTOSAR Rte - Crypto module interface
*/

#ifndef SCHM_CRYPTO_H
#define SCHM_CRYPTO_H

#ifdef __cplusplus
extern "C" {
#endif

#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"

extern void SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00(void);
extern void SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00(void);

#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* SCHM_CRYPTO_H */
