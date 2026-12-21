MCAL_DRV_Firewall_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/FW

CPPFLAGS += -I $(MCAL_DRV_Firewall_PATH)/inc

OBJS += $(MCAL_DRV_Firewall_PATH)/src/Firewall.o
OBJS += $(MCAL_CONFIG_PATH)/src/Firewall_PBcfg.o

CDD_FW_STL = $(shell grep 'CDD_FW_STL' $(MCAL_CONFIG_PATH)/include/Diag_Cfg.h | awk '{print $$3}')
ifeq ($(CDD_FW_STL), STD_ON)
OBJS += $(MCAL_DRV_Firewall_PATH)/src/Firewall_stl.o
endif
