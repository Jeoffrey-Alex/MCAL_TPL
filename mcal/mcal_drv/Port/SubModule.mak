MCAL_DRV_PORT_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Port

CPPFLAGS += -I $(MCAL_DRV_PORT_PATH)/inc

OBJS += $(MCAL_DRV_PORT_PATH)/src/Port.o
OBJS += $(MCAL_DRV_PORT_PATH)/src/Port_Ipw.o
OBJS += $(MCAL_DRV_PORT_PATH)/src/Port_Pmux.o
OBJS += $(MCAL_DRV_RTE_PATH)/src/SchM_Port.o
OBJS += $(MCAL_CONFIG_PATH)/src/Port_Cfg.o
OBJS += $(MCAL_CONFIG_PATH)/src/Port_PBcfg.o
