/**
*   @file    SchM_Crypto.c
*   @version 1.0.0
*
*   @brief   AUTOSAR Rte - Crypto module implementation
*/

#ifdef __cplusplus
extern "C"{
#endif

#include "Std_Types.h"
#include "Mcal.h"
#include "SchM_Crypto.h"

#define RTE_START_SEC_VAR_NO_INIT_32
#include "Rte_MemMap.h"

static volatile uint32 reentry_guard_00 = 0;

#define RTE_STOP_SEC_VAR_NO_INIT_32
#include "Rte_MemMap.h"

#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"

void SchM_Enter_Crypto_CRYPTO_EXCLUSIVE_AREA_00(void)
{
    if (reentry_guard_00 == 0UL)
    {
        SuspendAllInterrupts();
    }

    reentry_guard_00++;
}

void SchM_Exit_Crypto_CRYPTO_EXCLUSIVE_AREA_00(void)
{
    if (reentry_guard_00 > 0UL)
    {
        reentry_guard_00--;

        if (reentry_guard_00 == 0UL)
        {
            ResumeAllInterrupts();
        }
    }
}

#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"

#ifdef __cplusplus
}
#endif
