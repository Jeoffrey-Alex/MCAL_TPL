/*
 * CDD_novCamPerception.h - novCamPerception CDD (safety island side).
 *
 * Main island puts data into the rpmsg VRING (shared memory, channel 0 at 0x400000)
 * and rings the mailbox. The safety island takes the mailbox interrupt, the ISR posts
 * a semaphore, and a task pends on it and processes the message.
 *
 *   CDD_novCamPerception_irq.c  : Trampoline side - mailbox ISR (sem post)
 *   CDD_NovCamPerception_task.c : Trampoline side - semaphore post/pend, task (sem pend)
 *   CDD_novCamPerception.c      : MCAL side       - IPC/VRING, mailbox IRQ, message buffer
 *
 * Plain C types only here, so both sides can include it
 * (MCAL and Trampoline headers cannot be mixed: uint32 typedef clash).
 */
#ifndef CDD_NOVCAMPERCEPTION_H
#define CDD_NOVCAMPERCEPTION_H

/* ---- CDD_novCamPerception.c (MCAL side) ---- */

/* From main(), before StartOS: rpmsg/VRING init, receive callback, hook mailbox IRQ (still off) */
int  CDD_NovCamPerception_Init(void);

/* From NovCam_SemPendTask once the OS runs: switch the mailbox IRQ on */
void CDD_NovCamPerception_EnableRx(void);

/* From ISR CamPerception_RxIsr: serve the mailbox (VRING -> rpmsg -> receive callback), re-enable IRQ */
void CDD_NovCamPerception_MboxService(void);

/* From NovCam_SemPendTask after the semaphore is taken: take the message out and print it */
void CDD_NovCamPerception_RxProcess(void);

/* ---- CDD_NovCamPerception_task.c (Trampoline side) ---- */

/* Post the receive semaphore (called by the receive callback, in ISR context) */
void CP_RxSemPost(void);

#endif /* CDD_NOVCAMPERCEPTION_H */
