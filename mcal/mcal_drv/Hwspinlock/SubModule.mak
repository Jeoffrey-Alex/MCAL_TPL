CDD_DRV_HWSPINLOCK_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Hwspinlock

CPPFLAGS += -I $(CDD_DRV_HWSPINLOCK_PATH)/inc

OBJS += $(CDD_DRV_HWSPINLOCK_PATH)/src/Hwspinlock.o

CDD_HWSPINLOCK_STL = $(shell grep 'CDD_HWSPINLOCK_STL' $(MCAL_CONFIG_PATH)/include/Diag_Cfg.h | awk '{print $$3}')
ifeq ($(CDD_HWSPINLOCK_STL), STD_ON)
OBJS += $(CDD_DRV_HWSPINLOCK_PATH)/src/Hwspinlock_stl.o
endif
