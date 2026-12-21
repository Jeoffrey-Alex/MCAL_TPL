MCAL_DRV_SPI_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Spi

CPPFLAGS += -I $(MCAL_DRV_SPI_PATH)/inc

OBJS += $(MCAL_DRV_RTE_PATH)/src/SchM_Spi.o

OBJS += $(MCAL_DRV_SPI_PATH)/src/Spi.o
OBJS += $(MCAL_DRV_SPI_PATH)/src/Spi_DWSPI.o
OBJS += $(MCAL_DRV_SPI_PATH)/src/Spi_DWSPI_Irq.o
OBJS += $(MCAL_DRV_SPI_PATH)/src/Spi_IPW.o

OBJS += $(MCAL_CONFIG_PATH)/src/Spi_Cfg.o
OBJS += $(MCAL_CONFIG_PATH)/src/Spi_PBcfg.o
