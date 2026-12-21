CDD_DRV_UART_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Uart

CPPFLAGS += -I $(CDD_DRV_UART_PATH)/inc

OBJS += $(CDD_DRV_UART_PATH)/src/Uart.o
OBJS += $(CDD_DRV_UART_PATH)/src/Uart_Ipw.o
OBJS += $(MCAL_CONFIG_PATH)/src/Uart_PBcfg.o
