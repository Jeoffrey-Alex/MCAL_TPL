/*
 * os_app.c - Trampoline side of mcal_tpl.
 * Only Trampoline headers in this file (MCAL's uint32 typedef clashes with Trampoline's).
 * MCAL work is done by helper functions in main.c.
 */
#include "tpl_os.h"

/* Implemented in main.c (MCAL side) */
extern void App_DelayMs(unsigned int ms);
extern void App_SoftwareReset(void);

/* Implemented in port/tpl_machine_m57si.c (counts TMR32_6 ticks) */
extern void M57_WaitMs(unsigned int ms);

/* Reset test: software reset after ~10 s (currently not used) */
#define SW_RESET_DELAY_MS   10000u

/* Called from main() after the MCAL init */
void App_StartOS(void)
{
  StartOS(std);
}
