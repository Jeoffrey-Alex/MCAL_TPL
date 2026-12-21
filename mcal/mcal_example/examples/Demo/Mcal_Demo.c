

#include "Mcal_Demo.h"
#include "Mcu.h"
#include "Platform_Types.h"
#include "Port.h"
#include "Gpt.h"
#include "McalLib.h"
#include "Irq.h"
#include "Uart.h"

#ifdef SUPPORT_TEST_CASE_MCAL_MCU
#include "Mcu_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_GPT
#include "Gpt_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_WDG
#include "Wdg_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_ETH
#include "Eth_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_DIO
#include "Dio_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_ADC
#include "Adc_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_SPI
#include "Spi_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_CAN
#include "Can_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_PWM
#include "Pwm_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_ICU
#include "Icu_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_CDD_UART
#include "Uart_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_FLS
#include "Fls_Demo.h"
#include "Fls.h"
#if (STD_ON == FLS_QSPI_DMA_USED)
#include "Dma.h"
#include "Dma_Irq.h"
#endif
#endif
#ifdef SUPPORT_TEST_CASE_CDD_I2C
#include "I2C_Demo.h"
#endif

#ifdef SUPPORT_CDD_DRV_IPC
#include "Ipc.h"
#endif
#ifdef SUPPORT_CDD_DRV_IPCZC
#include "Ipc_zc.h"
#endif

#ifdef SUPPORT_CDD_DRV_DIAG
#include "Diag.h"
#endif
#ifdef SUPPORT_CDD_DRV_FCU
#include "Fcu.h"
#endif
#ifdef SUPPORT_CDD_DRV_ECM
#include "Ecm.h"
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_DIAG
#include "Diag_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_CDD_IPC
#include "Ipc_Demo.h"
#include "Ipc_Axlookat.h"
#endif
#ifdef SUPPORT_TEST_CASE_CDD_CRC
#include "Crc_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_CDD_FCU
#include "Fcu_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_CDD_ECM
#include "Ecm_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_CDD_CLK_MNR
#include "ClkMnr_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_CDD_PMU
#include "Pmu_Demo.h"
#include "pmu.h"
#endif
#ifdef SUPPORT_TEST_CASE_HWSPINLOCK
#include "Hwspinlock_Demo.h"
#endif
#ifdef SUPPORT_CDD_DRV_THM
#include "thermal.h"
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_CRYPTO
#include "Crypto_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_LOGTTY
#include "Logtty_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_CDD_TSYN
#include "TSyn_Demo.h"
#endif
#ifdef SUPPORT_CDD_DRV_TSYN
#include "hw_sync_timer.h"
#include "tsync.h"
#endif
#ifdef SUPPORT_TEST_CASE_CDD_EFUSE
#include "Efuse_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_CDD_FW
#include "Firewall_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_IPCZC
#include "Ipczc_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_CDD_CPU_EXTEND
#include "CpuExtend_Demo.h"
#ifdef SUPPORT_CDD_DRV_CPU_EXTEND
#include "CpuExtend.h"
#endif
#endif
#ifdef SUPPORT_TEST_CASE_CDD_BUS
#include "Bus_Demo.h"
#endif
#ifdef SUPPORT_TEST_CASE_DEMO_RST
#include "Rst_Demo.h"
#include "reset.h"
#endif
#ifdef SUPPORT_TEST_CASE_DEMO_ANTIROLLBACK
#include "Antirollback_Demo.h"
#endif

#ifdef SUPPORT_TEST_CASE_MCAL_PHC
#include "Phc_Demo.h"
#endif

#ifdef SUPPORT_TEST_CASE_MCAL_AXDMA
#include "Axdma_Demo.h"
#endif

#ifdef SUPPORT_TEST_CASE_DEMO_BOOTCNT
#include "BootCnt_Demo.h"
#endif

extern ISR(TMR32_6_ISR);
extern ISR(TMR32_5_ISR);

static volatile uint32 TickCount = 0;

void Gpt_Cbk_1ms(void)
{
	TickCount++;
#ifdef SUPPORT_CDD_DRV_CPU_EXTEND
	CpuExtend_Process();
#endif
}

void Task_1ms (void)
{
#ifdef SUPPORT_CDD_DRV_IPC
#ifdef SUPPORT_CDD_DRV_FCU
	Fcu_RpmsgProcess();
#endif
#ifdef SUPPORT_CDD_DRV_DIAG
	Diag_RpmsgProcess();
	Diag_CycleTask();
#endif
#ifdef SUPPORT_TEST_CASE_CDD_IPC
	//polling recv and send msg, test for linux user space sample
	//data flow:Linux user->MCU loopback->Linux user
	Cdd_Ipc_Demo_RW_Test(SampleEpt_R0Kernel_Test_ID);
#endif

#ifdef SUPPORT_CDD_DRV_IPCZC
	IpcZcMainFunctionHandleAckErr();
#endif
#ifdef SUPPORT_TEST_CASE_IPCZC
	//polling recv and send msg, test for linux user space sample
	//data flow:Linux user->MCU loopback->Linux user
	Ipczc_Demo();
#endif
#if IPC_AXLOOKAT_EN
	Cdd_Ipc_Axlookat();
#endif
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_FLS
#if (STD_ON == FLS_SINGLE_FLASH_MODE)
    if(Fls_InitIsRun == FALSE) {
		Fls_Init(&FlsConfigSet); //Re-run initialization to avoid incomplete first run
	}
#endif
	Fls_MainFunction();
#endif
}

void Task_10ms (void)
{
#ifdef SUPPORT_CDD_DRV_IPC
	IpcMainFunctionHandleAllLinkup();
#ifdef SUPPORT_TEST_CASE_CDD_PMU
	Pmu_Demo();
#endif
#ifdef SUPPORT_CDD_DRV_THM
	Thermal_Rpmsg_Process();
#endif
#ifdef SUPPORT_TEST_CASE_LOGTTY
	IpcLogProcess();
#endif
#ifdef SUPPORT_TEST_CASE_CDD_TSYN
	TimeSyncWholeProcess();
#endif
#endif

#ifdef SUPPORT_CDD_DRV_FCU
	Fcu_CheckProcess();
#endif

#ifdef SUPPORT_TEST_CASE_MCAL_FLS
	Fls_LoopRd_Test();
#endif

#ifdef SUPPORT_TEST_CASE_DEMO_RST
	Main_Reset_CheckProcess();
	Main_Sys_Sw_Reload();
	R_Core_Sw_Reinit();
#endif

#ifdef SUPPORT_TEST_CASE_CDD_TSYN_DEMO2
	Timesync_demo_ipc_process();
#endif

#ifdef SUPPORT_TEST_CASE_DEMO_BOOTCNT
	BootCnt_Demo();
#endif
}

void Task_1000ms (void)
{
#ifdef SUPPORT_TEST_CASE_MCAL_AXDMA
	Axdma_Demo();
#endif
#ifdef SUPPORT_CDD_DRV_IPC
#ifdef SUPPORT_TEST_CASE_CDD_IPC
	//polling recv and send msg, test with linux kernel space sample
	//data flow:MCU->Kernel ko loopback->MCU
	Cdd_Ipc_Demo_WR_Test(SampleEpt_R0Kernel_Test_ID1);
#endif
#endif
#ifdef SUPPORT_TEST_CASE_CDD_FW
	Firewall_Demo_Process();
#endif
}

#ifdef SUPPORT_CDD_DRV_FCU
static inline void Fcu_Init(void)
{
	Fcu_VirtInit();
#if ALL_FAULT_ENABLE == STD_ON
	Irq_Request(IRQ_NUM_SAFETY_FCU, Fcu_Irq_Handler);
	Irq_Enable(IRQ_NUM_SAFETY_FCU);
	Irq_Request(IRQ_NUM_SAFETY_FCU_NMI, Fcu_Nmi_Handler);
	Irq_Enable(IRQ_NUM_SAFETY_FCU_NMI);
#endif
#ifdef SUPPORT_CDD_DRV_ECM
	Ecm_Init();
#endif
}
#endif

static inline void Board_Init(void)
{
#ifdef SUPPORT_CDD_DRV_IPC
	int ret;
#endif

	Mcu_Init(&McuModuleConfiguration);
	Mcu_InitClock(McuClockSettingConfig_0);
	Port_Init(&PortConfigSet);
	Irq_Init();
	Uart_Init(&Uart_Config);
#ifdef SUPPORT_TEST_CASE_LOGTTY
	IpcLogInitial();
#endif
	Gpt_Init(&GptChannelConfigSet);
    printf("reset reason %d \r\n", Mcu_GetResetReason());
	#if (MCAL_CURRENT_TIME_API == STD_ON)
	Irq_Request(IRQ_NUM_SAFETY_TMR32_5, TMR32_5_ISR);
	Irq_Enable(IRQ_NUM_SAFETY_TMR32_5);
	Gpt_EnableNotification(GptConf_GptChannelConfiguration_GPT_McalDelay);
	#endif
	Irq_Request(IRQ_NUM_SAFETY_TMR32_6, TMR32_6_ISR);
	Irq_Enable(IRQ_NUM_SAFETY_TMR32_6);
	Gpt_EnableNotification(GptConf_GptChannelConfiguration_Os_Tick);
	Gpt_StartTimer(GptConf_GptChannelConfiguration_Os_Tick, 24000U);

#ifdef SUPPORT_CDD_DRV_TSYN
    Irq_Request(IRQ_NUM_SAFETY_SYNC_TIMESTAMP, hwstimer_isr);
	Irq_Enable(IRQ_NUM_SAFETY_SYNC_TIMESTAMP);
#endif

#ifdef SUPPORT_CDD_DRV_IPC
#if !defined(SPIPhy5_IPC_MODE) || (SPIPhy5_IPC_MODE == STD_OFF)
	Irq_Request(IRQ_NUM_SAFETY_MAILBOX1_3, IpcMboxHandler);
	Irq_Enable(IRQ_NUM_SAFETY_MAILBOX1_3);
#endif
	/* Init all rpmsg phy and ept which config in ipc_cfg.c */
	ret = IpcInitial(InstList, EptList);
	if (ret != CDD_IPC_OK) {
		printf("\nipc channel initial failure\n");
	} else {
		printf("\nipc channel initial okay\n");
	}
#ifdef SUPPORT_CDD_DRV_IPCZC
    (void)IpcZcWholeInitial();
#endif
#ifdef SUPPORT_CDD_DRV_DIAG
	Diag_Init();
#endif
#ifdef SUPPORT_CDD_DRV_FCU
	Fcu_Init();
#endif
#ifdef SUPPORT_TEST_CASE_IPCZC
	Ipczc_demo_initial();
#endif
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_FLS
	#if (STD_ON == FLS_QSPI_DMA_USED)
		Dma_Init(NULL_PTR);
		Irq_Request(IRQ_NUM_SAFETY_DMA_PER, Dma_Isr);
        Irq_Enable(IRQ_NUM_SAFETY_DMA_PER);
	#endif
		Fls_Init(&FlsConfigSet);
#endif
#ifdef SUPPORT_CDD_DRV_PMU
	Pmu_Init();
	Pmu_Demo_Init();
#endif
#ifdef SUPPORT_CDD_DRV_THM
	Thermal_Init();
#endif

#ifdef SUPPORT_TEST_CASE_CDD_TSYN
	Timesync_demo_Initial();
#endif
	//Phc_initial();
}

void Core0_main(void)
{
	static uint32 TaskCount1ms = 0;
	static uint32 TaskCount10ms = 0;
	static uint32 TaskCount1000ms = 1000;

	Board_Init();
	//printf("R5f Core0 startup!\r\n");
#ifdef SUPPORT_TEST_CASE_DEMO_ANTIROLLBACK
	if (Antirollback_Demo())
	{
		printf("Antirollback_Demo failed!\r\n");
		Mcal_DelayMs(1);
		Mcu_PerformReset();
	}
#endif
	if(REG_BIT_GET32((AXERA_GLB_AON_BASEADDR + (uint32)0xD0UL), BIT16) != 0U)
	{
		/* Split mode */
		REG_BIT_SET32((AXERA_GLB_AON_BASEADDR + (uint32)0x48UL), BIT17); // release Core1
	}

#ifdef SUPPORT_TEST_CASE_MCAL_CAN
	//CAN_Demo(); //depends on the hardware environment; otherwise, the test will fail
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_SPI
	Spi_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_CDD_IPC
	//IPC interrupt mode register callback, recv and send msg, used for test linux kernel sample rpmsg ko
	Cdd_Ipc_demo_initial();
#endif
#ifdef SUPPORT_TEST_CASE_CDD_CRC
	Crc_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_MCU
    //Mcu_Demo(); Perhaps the RAM initialization area needs to be re-adapted.
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_GPT
    Gpt_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_WDG
    Wdg_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_ETH
	//Eth_Demo(); // depends on the hardware environment; otherwise, the test will fail
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_DIO
	Dio_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_ADC
	Adc_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_PWM
	PWM_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_ICU
	//Icu_Demo();  //depends on the hardware environment; otherwise, the test will fail
#endif
#ifdef SUPPORT_TEST_CASE_CDD_UART
    Uart_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_FLS
	Fls_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_CDD_I2C
	I2C_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_CRYPTO
	//Crypto_Demo(); // //depends on hsm firmware loading; otherwise, the test will fail
#endif
#ifdef SUPPORT_TEST_CASE_CDD_FCU
	Fcu_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_HWSPINLOCK
	/* some ip will use hwspinlock to mutex code */
	Hwspinlock_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_CDD_ECM
	Ecm_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_CDD_CLK_MNR
	ClkMnr_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_DIAG
    Diag_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_CDD_TSYN
	Hwstimer_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_CDD_EFUSE
	Efuse_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_CDD_FW
    Firewall_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_CDD_CPU_EXTEND
	CpuExtend_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_CDD_BUS
	Bus_Demo();
#endif
#ifdef SUPPORT_TEST_CASE_MCAL_PHC
	Phc_Demo();
#endif
	printf("%s periodic task start\n", __func__);

	while(1)
	{
		if(TickCount != TaskCount1ms)
		{
			TaskCount1ms = TickCount;
			Task_1ms();
		}
		if(TickCount >= TaskCount10ms)
		{
			TaskCount10ms = TickCount + 10U;
			Task_10ms();
		}
		if(TickCount >= TaskCount1000ms)
		{
			TaskCount1000ms = TickCount + 1000U;
			Task_1000ms();
		}
	}
}

