MCAL_DRV_CLK_MNR_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/ClkMnr

CPPFLAGS += -I $(MCAL_DRV_CLK_MNR_PATH)/inc

#OBJS += $(MCAL_CONFIG_PATH)/src/ClkMnr_Cfg.o
OBJS += $(MCAL_DRV_CLK_MNR_PATH)/src/ClkMnr.o
CDD_CLKMNR_STL = $(shell grep 'CDD_CLKMNR_STL' $(MCAL_CONFIG_PATH)/include/Diag_Cfg.h | awk '{print $$3}')
ifeq ($(CDD_CLKMNR_STL), STD_ON)
OBJS += $(MCAL_DRV_CLK_MNR_PATH)/src/ClkMnr_Stl.o
endif
