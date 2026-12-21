MCAL_DRV_FCU_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Fcu

CPPFLAGS += -I $(MCAL_DRV_FCU_PATH)/inc

OBJS += $(MCAL_DRV_FCU_PATH)/src/Fcu_Hardware.o
OBJS += $(MCAL_CONFIG_PATH)/src/Fcu_Cfg.o
OBJS += $(MCAL_DRV_FCU_PATH)/src/Fcu.o

CDD_FCU_STL = $(shell grep 'CDD_FCU_STL' $(MCAL_CONFIG_PATH)/include/Diag_Cfg.h | awk '{print $$3}')
ifeq ($(CDD_FCU_STL), STD_ON)
OBJS += $(MCAL_DRV_FCU_PATH)/src/Fcu_Stl.o
endif
