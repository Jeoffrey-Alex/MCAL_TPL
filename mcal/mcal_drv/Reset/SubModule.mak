MCAL_DRV_RST_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Reset

CPPFLAGS += -I $(MCAL_DRV_RST_PATH)/inc

OBJS += $(MCAL_DRV_RST_PATH)/src/reset.o
