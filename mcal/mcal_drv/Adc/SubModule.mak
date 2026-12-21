MCAL_DRV_ADC_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Adc
MCAL_DRV_EFUSE_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Efuse

CPPFLAGS += -I $(MCAL_DRV_ADC_PATH)/inc
CPPFLAGS += -I $(MCAL_DRV_EFUSE_PATH)/inc

OBJS += $(MCAL_DRV_RTE_PATH)/src/SchM_Adc.o
OBJS += $(MCAL_DRV_ADC_PATH)/src/Adc_Hw.o
OBJS += $(MCAL_DRV_ADC_PATH)/src/Adc_Utils.o
OBJS += $(MCAL_DRV_ADC_PATH)/src/Adc.o
OBJS += $(MCAL_CONFIG_PATH)/src/Adc_Cfg.o
OBJS += $(MCAL_CONFIG_PATH)/src/Adc_PBcfg.o

CONFIG_ADC_AXERA_STL = $(shell grep 'CONFIG_ADC_AXERA_STL' $(MCAL_CONFIG_PATH)/include/Diag_Cfg.h | awk '{print $$3}')
ifeq ($(CONFIG_ADC_AXERA_STL), STD_ON)
OBJS += $(MCAL_DRV_ADC_PATH)/src/Adc_stl.o
endif
