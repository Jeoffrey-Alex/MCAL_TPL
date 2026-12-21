/*
 * CDD_novCamPerception_irq.c - novCamPerception CDD, Trampoline side:
 * mailbox ISR, receive semaphore, receive task.
 *
 *   ISR  NovCam_SemPostIsr  (sem post): serves the mailbox; the receive callback POSTS the semaphore
 *   TASK NovCam_SemPendTask (sem pend): PENDS on the semaphore, then processes the message
 *
 * Semaphore = OSEK event NovCam_RxSem used as a binary semaphore
 * (Trampoline has no usable semaphore object).
 *   post : SetEvent(NovCam_SemPendTask, NovCam_RxSem)
 *   pend : WaitEvent(NovCam_RxSem) + ClearEvent(NovCam_RxSem)
 *
 * NovCam_RxSem, NovCam_SemPendTask, NovCam_SemPostIsr are declared in app/app.oil.
 * MCAL work is in CDD_novCamPerception.c.
 * Trampoline side: only Trampoline headers here.
 */
#include "tpl_os.h"
#include "CDD_novCamPerception.h"

/* Post (give) the receive semaphore: wakes NovCam_SemPendTask.
   Called by the receive callback, inside ISR NovCam_SemPostIsr. */
void CDD_NovCamPerception_SemPost(void)
{
    (void)SetEvent(NovCam_SemPendTask, NovCam_RxSem);
}

/* Pend (take) the receive semaphore: blocks NovCam_SemPendTask until it is posted */
static void CDD_NovCamPerception_SemPend(void)
{
    (void)WaitEvent(NovCam_RxSem);
    (void)ClearEvent(NovCam_RxSem);   /* consume it, so the next pend blocks again */
}

/* Category 2 ISR of the core-0 mailbox interrupt */
ISR(NovCam_SemPostIsr)
{
    CDD_NovCamPerception_MboxService();
}

/* Started at boot (AUTOSTART). Switches the mailbox IRQ on now that the OS runs,
   then waits on the semaphore forever. */
TASK(NovCam_SemPendTask)
{
    CDD_NovCamPerception_StartRx();

    for (;;)
    {
        CDD_NovCamPerception_SemPend();
        CDD_NovCamPerception_RxProcess();
    }
}
