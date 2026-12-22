#include "tpl_os.h"
#include "CDD_novCamPerception.h"

/* Post (give) the receive semaphore: wakes NovCam_SemPendTask.
   Called by the receive callback, inside ISR CamPerception_RxIsr. */
void CP_RxSemPost(void)
{
    (void)SetEvent(NovCam_SemPendTask, cp_RxSem);
}

/* Pend (take) the receive semaphore: blocks NovCam_SemPendTask until it is posted */
static void CP_RxSemPend(void)
{
    (void)WaitEvent(cp_RxSem);
    (void)ClearEvent(cp_RxSem);   /* consume it, so the next pend blocks again */
}
/* Started at boot (AUTOSTART). Switches the mailbox IRQ on now that the OS runs,
   then waits on the semaphore forever. */
TASK(NovCam_SemPendTask)
{
    CDD_NovCamPerception_EnableRx();

    for (;;)
    {
        CP_RxSemPend();
        CDD_NovCamPerception_RxProcess();
    }
}