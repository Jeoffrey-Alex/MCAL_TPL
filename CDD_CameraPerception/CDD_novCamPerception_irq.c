/*
 * CDD_novCamPerception_irq.c - novCamPerception CDD, Trampoline side:
 * mailbox ISR (sem post). Semaphore post/pend and the task: CDD_NovCamPerception_task.c.
 *
 *   ISR  CamPerception_RxIsr  (sem post): serves the mailbox; the receive callback POSTS the semaphore
 *   TASK NovCam_SemPendTask (sem pend): PENDS on the semaphore, then processes the message
 *
 * Semaphore = OSEK event cp_RxSem used as a binary semaphore
 * (Trampoline has no usable semaphore object).
 *   post : SetEvent(NovCam_SemPendTask, cp_RxSem)
 *   pend : WaitEvent(cp_RxSem) + ClearEvent(cp_RxSem)
 *
 * cp_RxSem, NovCam_SemPendTask, CamPerception_RxIsr are declared in app/app.oil.
 * MCAL work is in CDD_novCamPerception.c.
 * Trampoline side: only Trampoline headers here.
 */
#include "tpl_os.h"
#include "CDD_novCamPerception.h"


/* Category 2 ISR of the core-0 mailbox interrupt */
ISR(CamPerception_RxIsr)
{
    CDD_NovCamPerception_MboxService();
}