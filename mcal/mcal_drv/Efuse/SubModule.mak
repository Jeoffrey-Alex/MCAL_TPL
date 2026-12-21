MCAL_DRV_Efuse_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Efuse

CPPFLAGS += -I $(MCAL_DRV_Efuse_PATH)/inc

OBJS += $(MCAL_DRV_Efuse_PATH)/src/Efuse.o

CDD_EFUSE_STL = $(shell grep 'CDD_EFUSE_STL' $(MCAL_CONFIG_PATH)/include/Diag_Cfg.h | awk '{print $$3}')
ifeq ($(CDD_EFUSE_STL), STD_ON)
OBJS += $(MCAL_DRV_Efuse_PATH)/src/Efuse_stl.o
endif
