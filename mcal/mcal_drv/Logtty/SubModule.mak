MCAL_DRV_LOGTTY_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Logtty

CPPFLAGS += -I $(MCAL_DRV_LOGTTY_PATH)/inc

OBJS += $(MCAL_DRV_LOGTTY_PATH)/src/Logtty.o
OBJS += $(MCAL_CONFIG_PATH)/src/Logtty_Cfg.o

