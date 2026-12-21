MCAL_DRV_AXDMA_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Axdma

CPPFLAGS += -I $(MCAL_DRV_AXDMA_PATH)/inc


OBJS += $(MCAL_DRV_AXDMA_PATH)/src/Axdma.o

MCAL_AXDMA_STL = $(shell grep 'MCAL_AXDMA_STL' $(MCAL_CONFIG_PATH)/include/Diag_Cfg.h | awk '{print $$3}')
ifeq ($(MCAL_AXDMA_STL), STD_ON)
OBJS += $(MCAL_DRV_AXDMA_PATH)/src/Axdma_stl.o
endif

