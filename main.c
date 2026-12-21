#include "Mcu.h"
#include "Port.h"
#include "Dio.h"
#include "Uart.h"
#include "Irq.h"
#include "McalLib.h" /* printf */
#include "CDD_novCamPerception.h"

/* Trampoline side, in os_app.c */
extern void App_StartOS(void);

/* Trampoline side: generated tick handler (app/app/tpl_app_config.c) and tick count (port/tpl_machine_m57si.c) */
extern void ARM_TIMER_Handler(void);
extern unsigned int M57_GetTicks(void);

/* UART callbacks */
void Uart_TrasmitCompleteCbk(Uart_ErrorIdType ErrorId) { (void)ErrorId; }
void Uart_ReceiveNotif(Uart_ErrorIdType ErrorId)       { (void)ErrorId; }

/* Busy-wait delay, not calibrated: 1 "ms" is only roughly 1 ms (R5F on safe_rpll_996m) */
#define LOOPS_PER_MS  70000u
void App_DelayMs(unsigned int ms)
{
    volatile unsigned int i;
    while (ms-- > 0u)
    {
        for (i = 0u; i < LOOPS_PER_MS; i++) { }
    }
}

/* Reset test: MCAL software reset (currently not called) */
void App_SoftwareReset(void)
{
    printf("MCAL: software reset now\r\n");
    Mcu_PerformReset();   /* sets SAFETY_RST_CTRL bit 7 (CHIP_RST_SW); should not return */
    for (;;) { }          /* stay here if the reset did not happen */
}

int main(void)
{
    Mcu_Init(&McuModuleConfiguration);              /* Initialize MCU */
    (void)Mcu_InitClock(McuClockSettingConfig_0);   /* Configure MCU clock */
    Port_Init(&PortConfigSet);                      /* Initialize Port using EB configuration */
    Uart_Init(&Uart_Config);                        /* Initialize UART_0, 921600 baud, 8N1 */
    (void)Irq_Init();                               /* GIC: all sources off; also enables CPU IRQ (cpsie i) */
    (void)Irq_Request(IRQ_NUM_SAFETY_TMR32_6, ARM_TIMER_Handler); /* IRQ_NUM 31 + 32 = GIC ID 63 -> Trampoline tick */
    Irq_Enable(IRQ_NUM_SAFETY_TMR32_6);             /* let ID 63 through; TMR32_6 starts in StartOS */
    (void)CDD_NovCamPerception_Init();              /* rpmsg/VRING on channel 0, receive callback, mailbox IRQ hooked (on in NovCam_SemPendTask) */

    printf("MCAL running\r\n");
    printf("MCAL reset\r\n");
    printf("Trampoline: StartOS\r\n");

    App_StartOS();                                  /* never returns */

    for (;;) { }
}
