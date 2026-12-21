MCAL_DRV_DIAG_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Diag

CPPFLAGS += -I $(MCAL_DRV_DIAG_PATH)/inc

OBJS += $(MCAL_DRV_RTE_PATH)/src/SchM_Diag.o
OBJS += $(MCAL_DRV_DIAG_PATH)/src/Diag_core.o
OBJS += $(MCAL_DRV_DIAG_PATH)/src/Diag_Ipc.o
OBJS += $(MCAL_CONFIG_PATH)/src/Diag_Cfg.o
