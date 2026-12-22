/*
 * CDD_novCamPerception.c - novCamPerception CDD, MCAL side: rpmsg (VRING) receive.
 *
 * Receive path, after the main island has written data into the VRING and rung the mailbox:
 *   mailbox IRQ (GIC ID 72) -> MAILBOX_CORE0_Handler (goil generated)
 *       -> activates ISR CamPerception_RxIsr, then MAILBOX_CORE0_ClearFlag (here: mask the IRQ)
 *   ISR CamPerception_RxIsr (CDD_novCamPerception_irq.c) -> CDD_NovCamPerception_MboxService (here)
 *       -> IpcMboxHandler (MCAL) -> rpmsg-lite / virtqueue takes the buffer out of the VRING
 *       -> CDD_NovCamPerception_RxCallback (here): copy message, post semaphore
 *   NovCam_SemPendTask pends on the semaphore -> CDD_NovCamPerception_RxProcess (here): print
 *
 * Message buffer: one slot. If a new message arrives before the task has taken the previous
 * one, the new one is dropped and counted.
 *
 * MCAL side: MCAL headers only.
 */
#include "CDD_novCamPerception.h"
#include "Ipc.h"
#include "SchM_Ipc.h" /* SchM_Enter/Exit_IPC_EXCLUSIVE_AREA_0 */
#include "Irq.h"
#include "McalLib.h" /* printf */

/* rpmsg endpoint used for receiving: Axera's sample endpoint on channel 0
   ("axera_sample_rpmsg0", local addr 0x10, from mcal_config Ipc_cfg.c) */
#define CDD_NOVCAM_EPT_IDX     ((int)SampleEpt_R0Kernel_Test_ID)

/* Mailbox interrupt of safety island core 0 (IRQ_NUM 40 = GIC ID 72) */
#define CDD_NOVCAM_MBOX_IRQ    IRQ_NUM_SAFETY_MAILBOX1_3

/* goil generated (app/app/tpl_app_config.c): runs ISR CamPerception_RxIsr, then MAILBOX_CORE0_ClearFlag */
extern void MAILBOX_CORE0_Handler(void);

/* One-message buffer between receive callback (ISR) and NovCam_SemPendTask */
static uint8  CddNovCam_RxBuf[RL_BUFFER_PAYLOAD_SIZE];
static uint32 CddNovCam_RxLen;          /* 0 = empty */
static uint32 CddNovCam_RxSrc;
static uint32 CddNovCam_RxDropped;

/* Called by rpmsg (Ipc.c) for every message on CDD_NOVCAM_EPT_IDX, inside ISR CamPerception_RxIsr.
   Copies the message out of the VRING buffer and posts the semaphore. */
static int CDD_NovCamPerception_RxCallback(struct IpcEptType* pept, char* pmsg, sint32 data_size, uint32 src_addr)
{
    uint32 i;
    (void)pept;

    if (CddNovCam_RxLen == 0u)
    {
        for (i = 0u; i < (uint32)data_size; i++)
        {
            CddNovCam_RxBuf[i] = (uint8)pmsg[i];   /* data_size <= RL_BUFFER_PAYLOAD_SIZE, checked by Ipc.c */
        }
        CddNovCam_RxSrc = src_addr;
        CddNovCam_RxLen = (uint32)data_size;
    }
    else
    {
        CddNovCam_RxDropped++;                      /* task has not taken the previous one yet */
    }

    CP_RxSemPost();
    return IPC_PKG_HANDLE;   /* handled here: Ipc.c does not copy it into the endpoint ring buffer */
}

int CDD_NovCamPerception_Init(void)
{
    int ret;

    ret = IpcInitial(InstList, EptList);   /* registers mailbox slot callbacks, VRING remote init, endpoints */
    if (ret != CDD_IPC_OK)
    {
        printf("novCam: IpcInitial failed (%d)\r\n", ret);
        return ret;
    }

    ret = IpcEndpointCbRegister(CDD_NOVCAM_EPT_IDX, CDD_NovCamPerception_RxCallback);
    if (ret != CDD_IPC_OK)
    {
        printf("novCam: endpoint callback register failed (%d)\r\n", ret);
        return ret;
    }
    /* Install the interrupt function using Irq_Request Service 
       only service routine is installed 
       interrupt enabled later 
     */
    (void)Irq_Request(CDD_NOVCAM_MBOX_IRQ, MAILBOX_CORE0_Handler);  

    printf("novCam: rpmsg ready, endpoint %d\r\n", CDD_NOVCAM_EPT_IDX);
    return CDD_IPC_OK;
}

void CDD_NovCamPerception_EnableRx(void)
{
    Irq_Enable(CDD_NOVCAM_MBOX_IRQ);
}

/* Called by the goil-generated MAILBOX_CORE0_Handler in IRQ mode, after it activated the ISR.
   The mailbox line stays active until IpcMboxHandler clears it, so mask it until the ISR has run. */
void MAILBOX_CORE0_ClearFlag(void)
{
    Irq_Disable(CDD_NOVCAM_MBOX_IRQ);
}

void CDD_NovCamPerception_MboxService(void)
{
    IpcMboxHandler();                    /* reads + clears mailbox status, VRING -> rpmsg -> RxCallback */
    Irq_Enable(CDD_NOVCAM_MBOX_IRQ);     /* unmask again (see MAILBOX_CORE0_ClearFlag) */
}

void CDD_NovCamPerception_RxProcess(void)
{
    uint8  msg[RL_BUFFER_PAYLOAD_SIZE];
    uint32 len;
    uint32 src;
    uint32 dropped;
    uint32 i;

    SchM_Enter_IPC_EXCLUSIVE_AREA_0();   /* ISR may write the buffer: take it out with interrupts off */
    len = CddNovCam_RxLen;
    src = CddNovCam_RxSrc;
    dropped = CddNovCam_RxDropped;
    for (i = 0u; i < len; i++)
    {
        msg[i] = CddNovCam_RxBuf[i];
    }
    CddNovCam_RxLen = 0u;
    CddNovCam_RxDropped = 0u;
    SchM_Exit_IPC_EXCLUSIVE_AREA_0();

    if (len == 0u)
    {
        return;
    }

    printf("novCam rx: %u bytes from 0x%x:", (unsigned int)len, (unsigned int)src);
    for (i = 0u; i < len; i++)
    {
        printf(" %02x", (unsigned int)msg[i]);
    }
    printf("\r\n");

    if (dropped != 0u)
    {
        printf("novCam rx: %u message(s) dropped\r\n", (unsigned int)dropped);
    }
}
