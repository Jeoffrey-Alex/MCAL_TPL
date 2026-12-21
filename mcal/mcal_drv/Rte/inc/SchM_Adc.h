

/**
 *  \file     SchM_Adc.h
 *
 *  \brief    This file contains function declaration of exclusive API's
 */

#ifndef SCHM_ADC_H_
#define SCHM_ADC_H_

#ifdef __cplusplus
extern "C"
{
#endif

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */

/* ========================================================================== */
/*                          Function Declarations                             */
/* ========================================================================== */
#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"

extern void  SchM_Enter_Adc_ADC_EXCLUSIVE_AREA_0(void);
extern void  SchM_Exit_Adc_ADC_EXCLUSIVE_AREA_0(void);

#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* SCHM_ADC_H_ */
