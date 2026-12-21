SUPPORT_MCAL_DRV_MCU  ?= TRUE
SUPPORT_MCAL_DRV_PORT ?= TRUE
SUPPORT_MCAL_DRV_DIO  ?= TRUE
SUPPORT_MCAL_DRV_CAN  ?= TRUE
SUPPORT_MCAL_DRV_GPT  ?= TRUE
SUPPORT_MCAL_DRV_SPI  ?= TRUE
SUPPORT_MCAL_DRV_PWM  ?= TRUE
SUPPORT_MCAL_DRV_ICU  ?= TRUE
SUPPORT_MCAL_DRV_WDG  ?= FALSE
SUPPORT_MCAL_DRV_FLS  ?= TRUE
SUPPORT_MCAL_DRV_ETH  ?= TRUE
SUPPORT_MCAL_DRV_ADC  ?= TRUE
SUPPORT_MCAL_DRV_DMA  ?= TRUE
SUPPORT_CDD_DRV_UART  ?= TRUE
SUPPORT_CDD_DRV_I2C   ?= TRUE
SUPPORT_CDD_DRV_TSYN  ?= TRUE
SUPPORT_CDD_DRV_IPC   ?= TRUE
SUPPORT_CDD_DRV_IPCZC ?= TRUE
SUPPORT_CDD_DRV_E2E   ?= TRUE
SUPPORT_CDD_DRV_FW    ?= FALSE
SUPPORT_CDD_DRV_EFUSE ?= TRUE
SUPPORT_CDD_DRV_CRC   ?= TRUE
SUPPORT_CDD_DRV_PMU   ?= TRUE
SUPPORT_CDD_DRV_THM   ?= TRUE
SUPPORT_CDD_DRV_ETHTRCV ?= TRUE
SUPPORT_CDD_DRV_PMIC ?= TRUE
SUPPORT_CDD_DRV_CPU_EXTEND ?= TRUE
SUPPORT_CDD_DRV_BUS   ?= TRUE
SUPPORT_CDD_DRV_CANTRCV_TJA1145 ?= TRUE
SUPPORT_CDD_DRV_EEP   ?= TRUE
SUPPORT_MCAL_DRV_AXDMA  ?= TRUE

ifeq ($(SUPPORT_MCAL_DRV_FLS), TRUE)
ifeq ($(SUPPORT_MCAL_DRV_DMA), FALSE)
SUPPORT_MCAL_DRV_DMA  = TRUE
endif
endif

ifeq ($(SUPPORT_MCAL_DRV_SPI), TRUE)
ifeq ($(SUPPORT_MCAL_DRV_DMA), FALSE)
SUPPORT_MCAL_DRV_DMA  = TRUE
endif
endif

ifeq ($(SUPPORT_MCAL_DRV_CAN), TRUE)
ifeq ($(SUPPORT_MCAL_DRV_DMA), FALSE)
SUPPORT_MCAL_DRV_DMA  = TRUE
endif
endif

CPPFLAGS += -I $(MCAL_CONFIG_PATH)/include

include $(CUR_HOME_PATH)/mcal/mcal_drv/Base/SubModule.mak
include $(CUR_HOME_PATH)/mcal/mcal_drv/McalLib/SubModule.mak
include $(CUR_HOME_PATH)/mcal/mcal_drv/Irq/SubModule.mak

ifeq ($(SUPPORT_MCAL_DRV_DIO), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Dio/SubModule.mak
endif

ifeq ($(SUPPORT_MCAL_DRV_MCU), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Mcu/SubModule.mak
endif

ifeq ($(SUPPORT_MCAL_DRV_PORT), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Port/SubModule.mak
endif

ifeq ($(SUPPORT_MCAL_DRV_CAN), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Can/SubModule.mak
endif

ifeq ($(SUPPORT_MCAL_DRV_GPT), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Gpt/SubModule.mak
endif

ifeq ($(SUPPORT_MCAL_DRV_SPI), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Spi/SubModule.mak
endif

ifeq ($(SUPPORT_MCAL_DRV_PWM), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Pwm/SubModule.mak
endif

ifeq ($(SUPPORT_MCAL_DRV_ICU), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Icu/SubModule.mak
endif

ifeq ($(SUPPORT_MCAL_DRV_WDG), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Wdg/SubModule.mak
endif

ifeq ($(SUPPORT_MCAL_DRV_FLS), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Fls/SubModule.mak
endif

ifeq ($(SUPPORT_MCAL_DRV_ETH), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Eth/SubModule.mak
endif

ifeq ($(SUPPORT_MCAL_DRV_ADC), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Adc/SubModule.mak
endif

ifeq ($(SUPPORT_MCAL_DRV_DMA), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Dma/SubModule.mak
endif

ifeq ($(SUPPORT_MCAL_DRV_AXDMA), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Axdma/SubModule.mak
endif

ifeq ($(SUPPORT_MCAL_DRV_CRYPTO), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Crypto/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_UART), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Uart/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_I2C), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/I2C/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_EEP), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Eep/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_PMIC), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Pmic/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_TSYN), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/TSyn/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_IPC), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Ipc/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_FW), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/FW/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_EFUSE), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Efuse/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_CRC), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Crc/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_FCU), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Fcu/SubModule.mak
endif
CPPFLAGS += -I $(CUR_HOME_PATH)/mcal/mcal_drv/Fcu/inc
CPPFLAGS += -I $(CUR_HOME_PATH)/mcal/mcal_drv/Ecm/inc

ifeq ($(SUPPORT_CDD_DRV_ECM), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Ecm/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_CLK_MNR), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/ClkMnr/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_ETHTRCV), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/EthTrcv/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_DIAG), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Diag/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_PMU), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Pmu/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_HWSPINLOCK), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Hwspinlock/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_THM), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Thm/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_LOGTTY), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Logtty/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_IPCZC), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Ipc_zc/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_E2E), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/E2E/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_CPU_EXTEND), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/CpuExtend/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_BUS), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Bus/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_CANTRCV_TJA1145), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/CanTrcv_TJA1145/SubModule.mak
endif

ifeq ($(SUPPORT_CDD_DRV_RST), TRUE)
include $(CUR_HOME_PATH)/mcal/mcal_drv/Reset/SubModule.mak
endif
