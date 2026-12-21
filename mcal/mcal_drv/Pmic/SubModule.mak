CDD_DRV_PMIC_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Pmic

CPPFLAGS += -I $(CDD_DRV_PMIC_PATH)/inc

OBJS += $(CDD_DRV_PMIC_PATH)/src/PMIC_Drv.o
OBJS += $(MCAL_CONFIG_PATH)/src/Pmic_Cfg.o