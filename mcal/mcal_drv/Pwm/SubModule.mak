MCAL_DRV_PWM_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Pwm
MCAL_CONFIG_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_config/generated

CPPFLAGS += -I $(MCAL_DRV_PWM_PATH)/inc
CPPFLAGS += -I $(MCAL_CONFIG_PATH)/include

OBJS += $(MCAL_DRV_PWM_PATH)/src/Pwm.o
OBJS += $(MCAL_DRV_PWM_PATH)/src/Pwm_Ftm.o
OBJS += $(MCAL_CONFIG_PATH)/src/Pwm_PBcfg.o

CDD_PWM_STL = $(shell grep 'CDD_PWM_STL' $(MCAL_CONFIG_PATH)/include/Diag_Cfg.h | awk '{print $$3}')
ifeq ($(CDD_PWM_STL), STD_ON)
OBJS += $(MCAL_DRV_PWM_PATH)/src/Pwm_Stl.o
endif
