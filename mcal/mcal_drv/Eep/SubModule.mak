MCAL_DRV_EEP_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Eep

CPPFLAGS += -I $(MCAL_DRV_EEP_PATH)/inc

OBJS += $(MCAL_DRV_RTE_PATH)/src/SchM_Eep.o
OBJS += $(MCAL_DRV_EEP_PATH)/src/Eep.o

EEP_BUS_TYPE := $(strip $(shell awk '/^[[:space:]]*\#define[[:space:]]+EEP_BUS_TYPE[[:space:]]+/ { print $$3; exit }' $(MCAL_CONFIG_PATH)/include/Eep_Cfg.h))
ifeq ($(EEP_BUS_TYPE),EEP_BUS_TYPE_I2C)
OBJS += $(MCAL_DRV_EEP_PATH)/src/driver_at24cxx.o
else ifeq ($(EEP_BUS_TYPE),EEP_BUS_TYPE_SPI)
OBJS += $(MCAL_DRV_EEP_PATH)/src/driver_25LCxx.o
else
$(error Invalid EEP_BUS_TYPE value '$(EEP_BUS_TYPE)' in $(MCAL_CONFIG_PATH)/include/Eep_Cfg.h)
endif

OBJS += $(MCAL_CONFIG_PATH)/src/Eep_Cfg.o
OBJS += $(MCAL_CONFIG_PATH)/src/Eep_PBcfg.o
