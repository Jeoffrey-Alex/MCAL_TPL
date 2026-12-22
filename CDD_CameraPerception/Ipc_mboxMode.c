/*
 * Ipc_mboxMode.c - builds the MCAL Ipc driver (Ipc.c, unchanged) in MAILBOX doorbell mode.
 *
 * The generated Spi_Cfg.h sets SPIPhy5_IPC_MODE = STD_ON (GPIO/SPI-slave doorbell). In that mode
 * Ipc.c does not register the mailbox slot callbacks (IpcHwinit), so a mailbox interrupt never
 * reaches rpmsg. Here the switch is turned OFF for Ipc.c only, so IpcInitial() registers
 * IpcRpmsgMboxIrq on the channel mailbox slots:
 *   mailbox IRQ -> IpcMboxHandler -> IpcRpmsgMboxIrq -> rpmsg-lite reads the VRING.
 *
 * The original Ipc.c entry is removed from the SES project; it is compiled through this file.
 * The Linux side must match: no "ipc-gpio" in the rpmsg0 device-tree node.
 */
#include "Spi_Cfg.h"            /* include guard: Ipc.c's own #include "Spi_Cfg.h" is then a no-op */

#undef  SPIPhy5_IPC_MODE
#define SPIPhy5_IPC_MODE    (STD_OFF)

#include "../mcal/mcal_drv/Ipc/src/Ipc.c"
