
#ifndef ADC_STL_H_
#define ADC_STL_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "Diag.h"
#include "Diag_Cfg.h"

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/*Axera Adc Write-Rback Err Max attempts*/
#define AX_ADC_RBACK_RETRY	3U

/* Four internal voltage channels are fixed to use group 17 */
#define VOL_ADC_GROUP_ID    ADC_GROUP_ID_17

struct adc_register_info {
	uint32 reg_addr;
	uint32 rd_val;
};

/*==================================================================================================
*                                      FUNCTION PROTOTYPES
==================================================================================================*/

void adc_stl_rback_written_config(uint32 set_addr, uint32 set_val);
void Adc_Temp_Stl_Diagnosis(int temp);
Std_ReturnType Adc_Cycle_Stl_Init(void);
void Adc_Temp_Redundance_Check(int temp0, int temp1);

#ifdef __cplusplus
}
#endif
#endif  /* ADC_STL_H_ */
