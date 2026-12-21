MCAL_DRV_CAN_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Can

CPPFLAGS += -I $(MCAL_DRV_CAN_PATH)/inc

OBJS += $(MCAL_DRV_RTE_PATH)/src/SchM_Can.o
OBJS += $(MCAL_DRV_CAN_PATH)/src/Can.o
OBJS += $(MCAL_DRV_CAN_PATH)/src/Can_Irq.o
OBJS += $(MCAL_DRV_CAN_PATH)/src/Can_Flexcan.o
OBJS += $(MCAL_CONFIG_PATH)/src/Can_Cfg.o
OBJS += $(MCAL_CONFIG_PATH)/src/Can_PBcfg.o
