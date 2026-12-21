#include "Platform_Types.h"
#include "Gpt.h"
#include "Irq.h"
#include "McalLib.h"
#ifdef SUPPORT_TEST_CASE_MCAL_WDG
#include "Wdg_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_CDD_PMU
#include "Pmu_Demo.h"
#include "pmu.h"
#endif
#ifdef SUPPORT_TEST_CASE_DEMO_RST
#include "reset.h"
#include "Rst_Demo.h"
#endif

extern ISR(TMR32_10_ISR);

static volatile uint32 TickCount_Core1 = 0;

void Gpt_Cbk_1ms_Core1(void)
{
	TickCount_Core1++;
}

void Task_1ms_Core1 (void)
{

}

void Task_10ms_Core1 (void)
{
#ifdef SUPPORT_TEST_CASE_CDD_PMU
	Pmu_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_DEMO_RST
	Main_Sys_Sw_Reload();
#endif
}

void Core1_main(void)
{
	static uint32 TaskCount1ms_Core1 = 0;
	static uint32 TaskCount10ms_Core1 = 0;

	Mcal_DelayMs(1000);// for core1 startup printf
	printf("R5f Core1 startup!\r\n");
	Irq_Init();
	Irq_Request(IRQ_NUM_SAFETY_TMR32_10, TMR32_10_ISR);
	Irq_Enable(IRQ_NUM_SAFETY_TMR32_10);
	Gpt_EnableNotification(GptConf_GptChannelConfiguration_Os_Tick_Core1);
	Gpt_StartTimer(GptConf_GptChannelConfiguration_Os_Tick_Core1, 24000U);

#ifdef SUPPORT_TEST_CASE_MCAL_WDG
	//Wdg_Demo_Core1(); /* Waiting for DDR adaptation */
#endif

#ifdef SUPPORT_CDD_DRV_PMU
	Pmu_Init();
	Pmu_Demo_Init();
#endif

	while(1)
	{
		if(TickCount_Core1 != TaskCount1ms_Core1)
		{
			TaskCount1ms_Core1 = TickCount_Core1;
			Task_1ms_Core1();
		}
		if(TickCount_Core1 >= TaskCount10ms_Core1)
		{
			TaskCount10ms_Core1 = TickCount_Core1 + 10U;
			Task_10ms_Core1();
		}
	};
}

