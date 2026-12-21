MCAL_DRV_PMU_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Pmu
MCAL_DRV_DIAG_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Diag

CPPFLAGS += -I $(MCAL_DRV_PMU_PATH)/inc \
			-I $(MCAL_DRV_DIAG_PATH)/inc

OBJS += $(MCAL_CONFIG_PATH)/src/Pmu_Cfg.o
OBJS += $(MCAL_DRV_PMU_PATH)/src/pmu_hw.o
OBJS += $(MCAL_DRV_PMU_PATH)/src/pmu.o

CONFIG_PMU_AXERA_STL = $(shell grep 'CONFIG_PMU_AXERA_STL' $(MCAL_CONFIG_PATH)/include/Diag_Cfg.h | awk '{print $$3}')
ifeq ($(CONFIG_PMU_AXERA_STL), STD_ON)
OBJS += $(MCAL_DRV_PMU_PATH)/src/pmu_stl.o
endif
