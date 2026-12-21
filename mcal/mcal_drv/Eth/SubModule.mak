MCAL_DRV_ETH_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Eth

CPPFLAGS += -I $(MCAL_DRV_ETH_PATH)/inc

OBJS += $(MCAL_DRV_ETH_PATH)/src/Eth.o
OBJS += $(MCAL_DRV_ETH_PATH)/src/Eth_Ipw.o
OBJS += $(MCAL_DRV_ETH_PATH)/src/Eth_Irq.o
OBJS += $(MCAL_DRV_ETH_PATH)/src/Dwmac_Ip.o
OBJS += $(MCAL_DRV_ETH_PATH)/src/Dwmac_Ip_Hw_Access.o
OBJS += $(MCAL_DRV_ETH_PATH)/src/Dwmac_Ip_Irq.o
OBJS += $(MCAL_CONFIG_PATH)/src/Eth_Ipw_PBcfg.o
OBJS += $(MCAL_CONFIG_PATH)/src/Eth_PBcfg.o
OBJS += $(MCAL_CONFIG_PATH)/src/Dwmac_Ip_Cfg.o
OBJS += $(MCAL_CONFIG_PATH)/src/Dwmac_Ip_PBcfg.o