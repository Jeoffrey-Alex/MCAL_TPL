MCAL_DRV_DIO_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Dio

CPPFLAGS += -I $(MCAL_DRV_DIO_PATH)/inc

OBJS += $(MCAL_DRV_DIO_PATH)/src/Dio.o
OBJS += $(MCAL_DRV_RTE_PATH)/src/SchM_Dio.o
OBJS += $(MCAL_CONFIG_PATH)/src/Dio_Cfg.o
