MCAL_DRV_ICU_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Icu

CPPFLAGS += -I $(MCAL_DRV_ICU_PATH)/inc

OBJS += $(MCAL_DRV_RTE_PATH)/src/SchM_Icu.o

OBJS += $(MCAL_DRV_ICU_PATH)/src/Icu.o
OBJS += $(MCAL_DRV_ICU_PATH)/src/Icu_Ipw.o
OBJS += $(MCAL_DRV_ICU_PATH)/src/Icu_Ecap.o
OBJS += $(MCAL_DRV_ICU_PATH)/src/Icu_Ecap_Irq.o
OBJS += $(MCAL_DRV_ICU_PATH)/src/Icu_ExtIrq.o
OBJS += $(MCAL_DRV_ICU_PATH)/src/Icu_ExtIrq_Irq.o

OBJS += $(MCAL_CONFIG_PATH)/src/Icu_Cfg.o
OBJS += $(MCAL_CONFIG_PATH)/src/Icu_PBcfg.o
