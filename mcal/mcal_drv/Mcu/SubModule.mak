MCAL_DRV_MCU_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Mcu

CPPFLAGS += -I $(MCAL_DRV_MCU_PATH)/inc

OBJS += $(MCAL_DRV_MCU_PATH)/src/Mcu.o
OBJS += $(MCAL_DRV_MCU_PATH)/src/Mcu_Ipw.o
OBJS += $(MCAL_CONFIG_PATH)/src/Mcu_Cfg.o
OBJS += $(MCAL_CONFIG_PATH)/src/Mcu_PBcfg.o
OBJS += $(MCAL_DRV_RTE_PATH)/src/SchM_Mcu.o
