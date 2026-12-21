MCAL_DRV_LIB_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/McalLib

CPPFLAGS += -I $(MCAL_DRV_LIB_PATH)/inc

OBJS += $(MCAL_DRV_LIB_PATH)/src/McalLib.o
