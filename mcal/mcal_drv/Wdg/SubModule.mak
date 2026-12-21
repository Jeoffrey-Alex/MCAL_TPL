MCAL_DRV_WDG_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Wdg

CPPFLAGS += -I $(MCAL_DRV_WDG_PATH)/inc

OBJS += $(MCAL_DRV_RTE_PATH)/src/SchM_Wdg.o
OBJS += $(MCAL_DRV_WDG_PATH)/src/Wdg.o
OBJS += $(MCAL_DRV_WDG_PATH)/src/Wdg_Channel.o
OBJS += $(MCAL_DRV_WDG_PATH)/src/Wdg_Wdt.o
OBJS += $(MCAL_DRV_WDG_PATH)/src/Wdg_Wdt_Irq.o
OBJS += $(MCAL_CONFIG_PATH)/src/Wdg_Cfg.o
OBJS += $(MCAL_CONFIG_PATH)/src/Wdg_CfgExt.o
OBJS += $(MCAL_CONFIG_PATH)/src/Wdg_PBcfg.o