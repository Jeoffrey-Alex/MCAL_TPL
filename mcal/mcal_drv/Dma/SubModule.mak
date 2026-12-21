MCAL_DRV_DMA_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Dma

CPPFLAGS += -I $(MCAL_DRV_DMA_PATH)/inc


OBJS += $(MCAL_DRV_DMA_PATH)/src/Dma.o

MCAL_DMA_PER_STL = $(shell grep 'MCAL_DMA_PER_STL' $(MCAL_CONFIG_PATH)/include/Diag_Cfg.h | awk '{print $$3}')
ifeq ($(MCAL_DMA_PER_STL), STD_ON)
OBJS += $(MCAL_DRV_DMA_PATH)/src/Dma_stl.o
endif
