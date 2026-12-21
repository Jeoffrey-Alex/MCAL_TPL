MCAL_DRV_ECM_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Ecm

CPPFLAGS += -I $(MCAL_DRV_ECM_PATH)/inc

OBJS += $(MCAL_CONFIG_PATH)/src/Ecm_Cfg.o
OBJS += $(MCAL_DRV_ECM_PATH)/src/Ecm.o

CDD_ECM_STL = $(shell grep 'CDD_ECM_STL' $(MCAL_CONFIG_PATH)/include/Diag_Cfg.h | awk '{print $$3}')
ifeq ($(CDD_ECM_STL), STD_ON)
OBJS += $(MCAL_DRV_ECM_PATH)/src/Ecm_Stl.o
endif
