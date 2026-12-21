MCAL_DRV_GPT_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Gpt

CPPFLAGS += -I $(MCAL_DRV_GPT_PATH)/inc

OBJS += $(MCAL_DRV_RTE_PATH)/src/SchM_Gpt.o
OBJS += $(MCAL_DRV_GPT_PATH)/src/Gpt.o
OBJS += $(MCAL_DRV_GPT_PATH)/src/Gpt_Ipw.o
OBJS += $(MCAL_DRV_GPT_PATH)/src/Gpt_tmr32.o
OBJS += $(MCAL_CONFIG_PATH)/src/Gpt_Cfg.o
OBJS += $(MCAL_CONFIG_PATH)/src/Gpt_PBcfg.o