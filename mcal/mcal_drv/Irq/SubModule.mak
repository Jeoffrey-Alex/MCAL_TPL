MCAL_DRV_IRQ_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Irq

CPPFLAGS += -I $(MCAL_DRV_IRQ_PATH)/inc

OBJS += $(MCAL_DRV_IRQ_PATH)/src/Irq.o
