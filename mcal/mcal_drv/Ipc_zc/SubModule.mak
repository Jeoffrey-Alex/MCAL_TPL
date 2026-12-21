MCAL_DRV_IPC_ZC_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Ipc_zc

CPPFLAGS += -I $(MCAL_DRV_IPC_ZC_PATH)/inc
OBJS += $(MCAL_CONFIG_PATH)/src/Ipc_zc_cfg.o
OBJS += $(MCAL_DRV_IPC_ZC_PATH)/src/Ipc_zc.o