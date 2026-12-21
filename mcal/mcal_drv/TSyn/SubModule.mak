MCAL_DRV_TIMESYNC_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/TSyn

CPPFLAGS += -I $(MCAL_DRV_TIMESYNC_PATH)/inc

OBJS += $(MCAL_DRV_RTE_PATH)/src/SchM_Tsync.o

OBJS += $(MCAL_CONFIG_PATH)/src/Tsync_Cfg.o
OBJS += $(MCAL_DRV_TIMESYNC_PATH)/src/hw_sync_timer.o
OBJS += $(MCAL_DRV_TIMESYNC_PATH)/src/ipc_timesync.o
OBJS += $(MCAL_DRV_TIMESYNC_PATH)/src/timesync_stimer.o
OBJS += $(MCAL_DRV_TIMESYNC_PATH)/src/timesync_phc.o

