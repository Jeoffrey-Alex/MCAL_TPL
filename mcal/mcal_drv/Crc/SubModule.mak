MCAL_DRV_CRC_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Crc

CPPFLAGS += -I $(MCAL_DRV_CRC_PATH)/inc

OBJS += $(MCAL_DRV_CRC_PATH)/src/Crc.o

CDD_CRC_STL = $(shell grep 'CDD_CRC_STL' $(MCAL_CONFIG_PATH)/include/Diag_Cfg.h | awk '{print $$3}')
ifeq ($(CDD_CRC_STL), STD_ON)
OBJS += $(MCAL_DRV_CRC_PATH)/src/Crc_Stl.o
endif
