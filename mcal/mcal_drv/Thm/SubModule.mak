MCAL_DRV_THM_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Thm
MCAL_DRV_ADC_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Adc

CPPFLAGS += -I $(MCAL_DRV_THM_PATH)/inc
CPPFLAGS += -I $(MCAL_DRV_ADC_PATH)/inc

OBJS += $(MCAL_DRV_THM_PATH)/src/thermal.o
