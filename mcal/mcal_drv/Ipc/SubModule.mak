MCAL_DRV_IPC_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Ipc

CPPFLAGS += -I $(MCAL_DRV_IPC_PATH)/inc
CPPFLAGS += -I $(MCAL_DRV_IPC_PATH)/inc/rpmsg_inc
CPPFLAGS += -I $(MCAL_DRV_IPC_PATH)/inc/rpmsg_inc/environment/bm
CPPFLAGS += -I $(MCAL_DRV_IPC_PATH)/inc/rpmsg_inc/platform/aarch64
CPPFLAGS += -I $(MCAL_DRV_IPC_PATH)/inc/ipc_app/axlookat

OBJS += $(MCAL_DRV_RTE_PATH)/src/SchM_Ipc.o

OBJS += $(MCAL_DRV_IPC_PATH)/src/hw_mailbox/hwmailbox.o
OBJS += $(MCAL_DRV_IPC_PATH)/src/rpmsg/common/llist.o
OBJS += $(MCAL_DRV_IPC_PATH)/src/rpmsg/rpmsg_lite/porting/environment/rpmsg_env_bm.o
OBJS += $(MCAL_DRV_IPC_PATH)/src/rpmsg/rpmsg_lite/porting/platform/aarch64/rpmsg_platform.o
OBJS += $(MCAL_DRV_IPC_PATH)/src/rpmsg/rpmsg_lite/rpmsg_lite.o
OBJS += $(MCAL_DRV_IPC_PATH)/src/rpmsg/rpmsg_lite/rpmsg_ns.o
OBJS += $(MCAL_DRV_IPC_PATH)/src/rpmsg/virtio/virtqueue.o
OBJS += $(MCAL_CONFIG_PATH)/src/Ipc_cfg.o

OBJS += $(MCAL_DRV_IPC_PATH)/src/Ipc_rb.o
OBJS += $(MCAL_DRV_IPC_PATH)/src/Ipc.o
OBJS += $(MCAL_DRV_IPC_PATH)/src/ipc_app/axlookat/Ipc_Axlookat.o