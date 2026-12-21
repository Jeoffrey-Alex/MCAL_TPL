MCAL_DRV_FLS_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Fls

CPPFLAGS += -I $(MCAL_DRV_FLS_PATH)/inc

OBJS += $(MCAL_DRV_RTE_PATH)/src/SchM_Fls.o
OBJS += $(MCAL_DRV_FLS_PATH)/src/Fls.o
OBJS += $(MCAL_DRV_FLS_PATH)/src/Fls_Lld.o
OBJS += $(MCAL_DRV_FLS_PATH)/src/Spi_Nor.o
OBJS += $(MCAL_DRV_FLS_PATH)/src/Dw_Spi.o
OBJS += $(MCAL_DRV_FLS_PATH)/src/Spi_Nand.o
OBJS += $(MCAL_DRV_FLS_PATH)/src/Fls_Ipc.o
OBJS += $(MCAL_DRV_FLS_PATH)/src/mmc.o
OBJS += $(MCAL_DRV_FLS_PATH)/src/sdhci_cdns.o
OBJS += $(MCAL_CONFIG_PATH)/src/Fls_Cfg.o
OBJS += $(MCAL_CONFIG_PATH)/src/Fls_PBcfg.o
CONFIG_QSPI_AXERA_STL = $(shell grep 'MCAL_QSPI_STL' $(MCAL_CONFIG_PATH)/include/Diag_Cfg.h | awk '{print $$3}')
ifeq ($(CONFIG_QSPI_AXERA_STL), STD_ON)
OBJS += $(MCAL_DRV_FLS_PATH)/src/Qspi_Stl.o
endif