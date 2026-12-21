###################################################################################
# Copyright (c) 2019-2024 AXERA Technology Co., Ltd. All Rights Reserved.    #
# This source file is the property of AXERA Technology Co., Ltd. and         #
# may not be copied or distributed in any isomorphic form without the prior  #
# written consent of AXERA Technology Co., Ltd.                              #
###################################################################################

TOP_HOME_PATH  := $(abspath $(CURDIR)/../../../../..)
CUR_HOME_PATH  := $(abspath $(CURDIR)/../../../..)
TOP_BUILD_PATH := $(TOP_HOME_PATH)/build
CUR_BUILD_PATH := $(CUR_HOME_PATH)/build
BOARD_PATH     := $(CUR_HOME_PATH)/mcal/board

MCAL_DRV_BASE_PATH             	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Base
MCAL_DRV_DEM_PATH				:= $(CUR_HOME_PATH)/mcal/mcal_drv/Dem
MCAL_DRV_DET_PATH             	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Det
MCAL_DRV_ECUM_PATH             	:= $(CUR_HOME_PATH)/mcal/mcal_drv/EcuM
MCAL_DRV_RTE_PATH             	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Rte
MCAL_DRV_WDGIF_PATH				:= $(CUR_HOME_PATH)/mcal/mcal_drv/WdgIf
MCAL_DRV_ETHIF_PATH				:= $(CUR_HOME_PATH)/mcal/mcal_drv/EthIf
MCAL_DRV_ETHTRCV_PATH			:= $(CUR_HOME_PATH)/mcal/mcal_drv/EthTrcv
MCAL_DRV_ETHSWT_PATH			:= $(CUR_HOME_PATH)/mcal/mcal_drv/EthSwt
MCAL_DRV_CANIF_PATH				:= $(CUR_HOME_PATH)/mcal/mcal_drv/CanIf
MCAL_DRV_CANTRCV_TJA1145_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/CanTrcv_TJA1145
MCAL_DRV_FEE_PATH				:= $(CUR_HOME_PATH)/mcal/mcal_drv/Fee
MCAL_DRV_CRYPTO_PATH			:= $(CUR_HOME_PATH)/mcal/mcal_drv/Crypto
MCAL_DRV_CRYIF_PATH				:= $(CUR_HOME_PATH)/mcal/mcal_drv/CryIf
MCAL_CONFIG_PATH 	      		:= $(CUR_HOME_PATH)/mcal/mcal_config/generated
MCAL_EXAMPLES_PATH        		:= $(CUR_HOME_PATH)/mcal/mcal_example/examples/Demo
MCAL_DRV_DIAG_PATH				:= $(CUR_HOME_PATH)/mcal/mcal_drv/Diag
MCAL_DRV_E2E_PATH				:= $(CUR_HOME_PATH)/mcal/mcal_drv/E2E
MCAL_DRV_AXDMA_PATH				:= $(CUR_HOME_PATH)/mcal/mcal_drv/Axdma

#When mcal compiler choose ARMCLANG, please uncomment this line here
#MCU_COMPILER_CHOOSE := ARMCLANG

include $(TOP_BUILD_PATH)/scripts/color.mk
include $(TOP_BUILD_PATH)/scripts/config.mk
include $(CUR_BUILD_PATH)/config.mak
include $(CURDIR)/config.mak
include $(CURDIR)/version.mk

ifeq ($(PLATFORM), demo_only_emmc)
CPPFLAGS += -DCRYPTO_SHE_STORAGE_BASE_ADDRESS=0x0073E000U
endif

ifeq ($(SUPPORT_AX_DIAG), TRUE)
ifneq ($(wildcard $(CURDIR)/fusa_config.mk),)
	include $(CURDIR)/fusa_config.mk
endif
CPPFLAGS += -DSUPPORT_AX_DIAG
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_AXDMA), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_MCAL_AXDMA
OBJS += $(MCAL_EXAMPLES_PATH)/Axdma_Demo.o
endif

ifeq ($(strip $(SUPPORT_TEST_CASE_DEMO_ANTIROLLBACK)),TRUE)
OBJS += $(MCAL_EXAMPLES_PATH)/Antirollback_Demo.o
CPPFLAGS += -DSUPPORT_TEST_CASE_DEMO_ANTIROLLBACK
ifeq ($(strip $(ENABLE_ANTIROLLBACK)),TRUE)
CPPFLAGS += -DENABLE_ANTIROLLBACK=1
endif
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_MCU), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_MCAL_MCU
OBJS += $(MCAL_EXAMPLES_PATH)/Mcu_Demo.o
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_DIO), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_MCAL_DIO
OBJS += $(MCAL_EXAMPLES_PATH)/Dio_Demo.o
SUPPORT_MCAL_DRV_DIO = TRUE
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_CAN), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_MCAL_CAN
OBJS += $(MCAL_EXAMPLES_PATH)/Can_Demo.o
OBJS += $(MCAL_DRV_CANIF_PATH)/src/CanIf_Cbk.o
SUPPORT_MCAL_DRV_CAN = TRUE
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_GPT), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_MCAL_GPT
endif
SUPPORT_MCAL_DRV_GPT = TRUE
ifeq ($(SUPPORT_MCAL_DRV_GPT), TRUE)
OBJS += $(MCAL_EXAMPLES_PATH)/Gpt_Demo.o
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_SPI), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_MCAL_SPI
OBJS += $(MCAL_EXAMPLES_PATH)/Spi_Demo.o
SUPPORT_CDD_DRV_CANTRCV_TJA1145 = TRUE
SUPPORT_MCAL_DRV_SPI = TRUE
endif

ifeq ($(and $(SUPPORT_MCAL_DRV_SPI),$(SUPPORT_MCAL_DRV_CAN)),TRUE)
SUPPORT_CDD_DRV_CANTRCV_TJA1145 = TRUE
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_PWM), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_MCAL_PWM
OBJS += $(MCAL_EXAMPLES_PATH)/Pwm_Demo.o
SUPPORT_MCAL_DRV_PWM = TRUE
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_ICU), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_MCAL_ICU
OBJS += $(MCAL_EXAMPLES_PATH)/Icu_Demo.o
SUPPORT_MCAL_DRV_ICU = TRUE
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_WDG), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_MCAL_WDG
SUPPORT_MCAL_DRV_GPT = TRUE
endif

ifeq ($(SUPPORT_MCAL_DRV_GPT), TRUE)
SUPPORT_MCAL_DRV_WDG = TRUE
OBJS += $(MCAL_EXAMPLES_PATH)/Wdg_Demo.o
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_FLS), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_MCAL_FLS
OBJS += $(MCAL_EXAMPLES_PATH)/Fls_Demo.o
OBJS += $(MCAL_DRV_FEE_PATH)/src/Fee_Cbk.o
SUPPORT_MCAL_DRV_FLS = TRUE
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_ETH), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_MCAL_ETH
OBJS += $(MCAL_EXAMPLES_PATH)/Eth_Demo.o
SUPPORT_MCAL_DRV_ETH = TRUE
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_TSYN), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_CDD_TSYN -DSUPPORT_CDD_DRV_TSYN -DSUPPORT_CDD_DRV_IPC -DSUPPORT_TEST_CASE_CDD_TSYN_DEMO2
OBJS += $(MCAL_EXAMPLES_PATH)/TSyn_Demo.o
SUPPORT_CDD_DRV_TSYN = TRUE
SUPPORT_CDD_DRV_IPC = TRUE
#SUPPORT_MCAL_DRV_ETH = TRUE
ifeq ($(SUPPORT_MCAL_DRV_ETH), TRUE)
CPPFLAGS += -DSUPPORT_TSYNC_PHC_FUNC
endif

endif

ifeq ($(SUPPORT_MCAL_DRV_ETH), TRUE)
OBJS += $(MCAL_DRV_ETHIF_PATH)/src/EthIf_Cbk.o
SUPPORT_CDD_DRV_ETHTRCV = TRUE
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_ADC), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_MCAL_ADC
OBJS += $(MCAL_EXAMPLES_PATH)/Adc_Demo.o
SUPPORT_MCAL_DRV_ADC = TRUE
SUPPORT_CDD_DRV_THM = TRUE
CPPFLAGS += -DSUPPORT_CDD_DRV_THM
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_CRYPTO), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_MCAL_CRYPTO -DSUPPORT_MCAL_DRV_CRYPTO
OBJS += $(MCAL_EXAMPLES_PATH)/Crypto_Demo.o
OBJS += $(MCAL_EXAMPLES_PATH)/Crypto_She_Storage.o
SUPPORT_MCAL_DRV_CRYPTO = TRUE
endif

ifeq ($(SUPPORT_MCAL_DRV_CRYPTO), TRUE)
OBJS += $(MCAL_DRV_CRYIF_PATH)/src/CryIf.o
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_UART), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_CDD_UART
endif
SUPPORT_CDD_DRV_UART = TRUE
ifeq ($(SUPPORT_CDD_DRV_UART), TRUE)
OBJS += $(MCAL_EXAMPLES_PATH)/Uart_Demo.o
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_I2C), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_CDD_I2C
OBJS += $(MCAL_EXAMPLES_PATH)/I2C_Demo.o
SUPPORT_CDD_DRV_I2C = TRUE
SUPPORT_CDD_DRV_PMIC = TRUE
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_IPC), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_CDD_IPC -DSUPPORT_CDD_DRV_IPC
OBJS += $(MCAL_EXAMPLES_PATH)/Ipc_Demo.o
SUPPORT_CDD_DRV_IPC = TRUE
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_FW), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_CDD_FW -DSUPPORT_CDD_DRV_FW
OBJS += $(MCAL_EXAMPLES_PATH)/Firewall_Demo.o
SUPPORT_CDD_DRV_FW = TRUE
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_EFUSE), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_CDD_EFUSE -DSUPPORT_CDD_DRV_EFUSE
OBJS += $(MCAL_EXAMPLES_PATH)/Efuse_Demo.o
SUPPORT_CDD_DRV_EFUSE = TRUE
endif

ifeq ($(SUPPORT_CDD_DRV_DIAG), TRUE)
SUPPORT_TEST_CASE_DEMO_CRC = TRUE
endif
ifeq ($(SUPPORT_TEST_CASE_DEMO_CRC), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_CDD_CRC
OBJS += $(MCAL_EXAMPLES_PATH)/Crc_Demo.o
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_FCU), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_CDD_FCU
OBJS += $(MCAL_EXAMPLES_PATH)/Fcu_Demo.o
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_ECM), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_CDD_ECM
OBJS += $(MCAL_EXAMPLES_PATH)/Ecm_Demo.o
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_CLK_MNR), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_CDD_CLK_MNR
OBJS += $(MCAL_EXAMPLES_PATH)/ClkMnr_Demo.o
SUPPORT_CDD_DRV_IPC = TRUE
SUPPORT_CDD_DRV_FCU = TRUE
SUPPORT_CDD_DRV_CLK_MNR = TRUE
CPPFLAGS += -DSUPPORT_CDD_DRV_FCU
CPPFLAGS += -DSUPPORT_CDD_DRV_CLK_MNR
endif

ifeq ($(SUPPORT_FCU_ALL_FAULT_ENABLE), TRUE)
CPPFLAGS += -DFCU_ALL_FAULT_ENABLE
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_ETHTRCV), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_CDD_ETHTRCV
OBJS += $(MCAL_EXAMPLES_PATH)/EthTrcv_Demo.o
SUPPORT_CDD_DRV_ETHTRCV = TRUE
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_DIAG), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_MCAL_DIAG
OBJS += $(MCAL_EXAMPLES_PATH)/Diag_Demo.o
SUPPORT_CDD_DRV_DIAG = TRUE
CPPFLAGS += -DSUPPORT_CDD_DRV_DIAG
endif

ifeq ($(SUPPORT_CDD_DRV_DIAG), TRUE)
CPPFLAGS += -DSUPPORT_CDD_DRV_E2E
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_PMU), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_CDD_PMU -DSUPPORT_CDD_DRV_PMU -DSUPPORT_CDD_DRV_IPC
OBJS += $(MCAL_EXAMPLES_PATH)/Pmu_Demo.o
SUPPORT_CDD_DRV_PMU = TRUE
SUPPORT_CDD_DRV_IPC = TRUE
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_HWSPINLOCK), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_HWSPINLOCK
SUPPORT_CDD_DRV_HWSPINLOCK = TRUE
OBJS += $(MCAL_EXAMPLES_PATH)/Hwspinlock_Demo.o
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_ADC), FALSE)
ifeq ($(SUPPORT_MCAL_DRV_ADC), TRUE)
OBJS += $(MCAL_EXAMPLES_PATH)/Adc_Demo.o
endif
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_LOGTTY), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_LOGTTY -DSUPPORT_CDD_DRV_IPC
SUPPORT_CDD_DRV_LOGTTY = TRUE
ifeq ($(SUPPORT_CDD_DRV_IPC), FALSE)
SUPPORT_CDD_DRV_IPC = TRUE
endif
OBJS += $(MCAL_EXAMPLES_PATH)/Logtty_Demo.o
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_IPCZC), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_IPCZC -DSUPPORT_CDD_DRV_IPC -DSUPPORT_CDD_DRV_IPCZC
SUPPORT_CDD_DRV_IPCZC = TRUE
CPPFLAGS += -DSUPPORT_RPZC_E2E_EN=0
CPPFLAGS += -DSUPPORT_RPZC_DMA_EN=0
CPPFLAGS += -DSUPPORT_CDD_DRV_CRC -DSUPPORT_CDD_DRV_E2E
SUPPORT_MCAL_DRV_AXDMA = TRUE
SUPPORT_CDD_DRV_CRC = TRUE
SUPPORT_CDD_DRV_E2E = TRUE
ifeq ($(SUPPORT_CDD_DRV_IPC), FALSE)
SUPPORT_CDD_DRV_IPC = TRUE
endif
OBJS += $(MCAL_EXAMPLES_PATH)/Ipczc_Demo.o
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_CPU_EXTEND), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_CDD_CPU_EXTEND
OBJS += $(MCAL_EXAMPLES_PATH)/CpuExtend_Demo.o
SUPPORT_CDD_DRV_CPU_EXTEND = TRUE
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_BUS), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_CDD_BUS
OBJS += $(MCAL_EXAMPLES_PATH)/Bus_Demo.o
SUPPORT_CDD_DRV_BUS = TRUE
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_RST), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_DEMO_RST
OBJS += $(MCAL_EXAMPLES_PATH)/Rst_Demo.o
SUPPORT_CDD_DRV_RST = TRUE
endif

ifeq ($(SUPPORT_TEST_CASE_DEMO_BOOTCNT), TRUE)
CPPFLAGS += -DSUPPORT_TEST_CASE_DEMO_BOOTCNT
OBJS += $(MCAL_EXAMPLES_PATH)/BootCnt_Demo.o
SUPPORT_CDD_DRV_BOOTCNT = TRUE
endif

include $(CUR_HOME_PATH)/mcal/mcal_drv/mcal_drv.mak

IMAGE_NAME := Mcal_Demo

OBJS += $(BOARD_PATH)/vectors.o $(BOARD_PATH)/start.o $(BOARD_PATH)/crt0.o  $(BOARD_PATH)/mpu.o
OBJS += $(CUR_HOME_PATH)/mcal/core/src/arm_r5.o $(CUR_HOME_PATH)/mcal/core/src/core.o

OBJS += $(MCAL_DRV_DEM_PATH)/src/Dem.o
OBJS += $(MCAL_DRV_DET_PATH)/src/Det.o
OBJS += $(MCAL_DRV_ECUM_PATH)/src/EcuM.o

OBJS += $(MCAL_EXAMPLES_PATH)/Main.o Mcal_Demo.o Mcal_Demo_Core1.o

$(OBJS): BackupFlsCfg

ifeq ($(MCU_COMPILER_CHOOSE), ARMCLANG)
CPPFLAGS += -mcpu=cortex-r5 --target=arm-arm-none-eabi -Oz -mfloat-abi=hard
else
CPPFLAGS += -Os
endif
CPPFLAGS += -g -Wall -MMD -MP -fno-builtin -Werror -mfpu=vfpv3-d16 -ffunction-sections -fdata-sections -ffast-math
CPPFLAGS +=  -I $(BOARD_PATH)/include \
			 -I $(CUR_HOME_PATH)/mcal/core/inc \
			 -I $(MCAL_DRV_BASE_PATH)/inc \
			 -I $(MCAL_DRV_DEM_PATH)/inc \
			 -I $(MCAL_DRV_DET_PATH)/inc \
			 -I $(MCAL_DRV_ECUM_PATH)/inc \
			 -I $(MCAL_DRV_RTE_PATH)/inc \
			 -I $(MCAL_DRV_WDGIF_PATH)/inc \
			 -I $(MCAL_DRV_ETHIF_PATH)/inc \
			 -I $(MCAL_DRV_ETHTRCV_PATH)/inc \
			 -I $(MCAL_DRV_ETHSWT_PATH)/inc \
			 -I $(MCAL_DRV_CANIF_PATH)/inc \
			 -I $(MCAL_DRV_FEE_PATH)/inc \
			 -I $(MCAL_DRV_DIAG_PATH)/inc \
			 -I $(MCAL_DRV_E2E_PATH)/inc \
			 -I $(MCAL_DRV_AXDMA_PATH)/inc \
			 -I $(MCAL_DRV_CRYIF_PATH)/inc

CPPFLAGS += -DAUTOSAR_OS_NOT_USED

CPPFLAGS += -DPRODUCT_AUTOSAR

ifeq ($(SUPPORT_MCAL_DRV_CRYPTO), TRUE)
CPPFLAGS += -DHSM_LRAM_RESERVED=1
LDPPFLAGS += -DHSM_LRAM_RESERVED=1
endif

ifeq ($(BUILD_SAFETY_DEBUG), TRUE)
CPPFLAGS += -DSAFETY_DEBUG
endif


DEPS := $(patsubst %.o,%.d,$(OBJS))

IMAGE_BIN := $(IMAGE_NAME).bin

ifeq ($(MCU_COMPILER_CHOOSE), ARMCLANG)
ifeq ($(BUILD_SAFETY_DEBUG), TRUE)
IMAGE_SCAT := $(BOARD_PATH)/debug_scatter.scat
AUTO_SCAT  := $(BOARD_PATH)/debug_mcu_auto.scat
else
IMAGE_SCAT := $(BOARD_PATH)/scatter.scat
AUTO_SCAT  := $(BOARD_PATH)/mcu_auto.scat
endif
else
ifeq ($(BUILD_SAFETY_DEBUG), TRUE)
IMAGE_LDS := $(BOARD_PATH)/debug_mcu.lds
else
IMAGE_LDS := $(BOARD_PATH)/mcu.lds
endif
AUTO_LDS  := $(BOARD_PATH)/mcu_auto.lds
endif

IMAGE_SIGN_IMG     := $(IMAGE_NAME)_signed.img
IMAGE_ENC_SIGN_IMG := $(IMAGE_NAME)_enc_signed.img

IMGSIGN_SCRIPT := $(TOP_BUILD_PATH)/scripts/imgsign/img_sign.py
AES_KEY        := $(TOP_HOME_PATH)/tools/imgsign/aes-256.key
IMGAES_SCRIPT  := $(TOP_BUILD_PATH)/scripts/imgsign/img_aes.py

ifeq ($(strip $(SIGN_USE_RSA3072)),TRUE)
CAPABILITY    := 0x2
RSA_PRIKEY    := $(TOP_HOME_PATH)/tools/imgsign/key_3072/private.pem
RSA_PUBKEY    := $(TOP_HOME_PATH)/tools/imgsign/key_3072/pubkey.pem
else
CAPABILITY    := 0x0
RSA_PRIKEY    := $(TOP_HOME_PATH)/tools/imgsign/private.pem
RSA_PUBKEY    := $(TOP_HOME_PATH)/tools/imgsign/public.pem
endif

ifeq ($(SUPPORT_GZIPD), TRUE)
CAPABILITY := $(shell echo $$(( $(CAPABILITY) | 0x1 )))
endif

PRE_IMG_SIZE := 0x37000


ifeq ($(PLATFORM), qemu_virt)
CPPFLAGS += -DBOARD_QEMU
else ifeq ($(PLATFORM), fpga)
CPPFLAGS += -DBOARD_HAPS
else ifneq ($(findstring evb, $(PLATFORM)), )
CPPFLAGS += -DBOARD_EVB
else ifneq ($(findstring demo, $(PLATFORM)), )
CPPFLAGS += -DBOARD_DEMO
else
CPPFLAGS += -DBOARD_DEMO
endif

BUILD_OUTDIR  :=$(CUR_BUILD_PATH)/out/$(PLATFORM)/images
IMAGE_OUTDIR  :=$(TOP_BUILD_PATH)/out/$(PLATFORM)/images/SafetyIsland

ifeq ($(MCU_COMPILER_CHOOSE), ARMCLANG)
LDFLAGS    += --scatter=$(AUTO_SCAT) --entry=_start --remove --symbols
else
LDFLAGS   += --gc-sections
LDFLAGS   += -T $(AUTO_LDS)
LDFLAGS   += -L $(shell dirname `$(CC) -print-libgcc-file-name`)  -lgcc
LDPPFLAGS += -DCPUDIR=$(BOARD_PATH)
endif

VERSION_HEADER := $(CURDIR)/revision.h

default: all

all: prepare $(IMAGE_BIN)

prepare: BackupFlsCfg
	@$(ECHO)
	@$(ECHO) -e $(GREEN) "Preparing..." $(DONE)
	@$(MKDIR) $(BUILD_OUTDIR)
ifeq ($(SUPPORT_AX_DIAG), TRUE)
	cp -f $(MCAL_CONFIG_PATH)/include/Diag_CfgOn.h $(MCAL_CONFIG_PATH)/include/Diag_Cfg.h
else
	cp -f $(MCAL_CONFIG_PATH)/include/Diag_CfgOff.h $(MCAL_CONFIG_PATH)/include/Diag_Cfg.h
endif
	@$(ECHOF) "#define PRODUCT_SW_VERSION $(PRODUCT_SW_VERSION)" > $(VERSION_HEADER)

BackupFlsCfg: RecoverFLsCfg
ifeq ($(PLATFORM), demo_only_nand)
	@echo  "Backup default fls config..."
	if [ -f $(MCAL_CONFIG_PATH)/src/Fls_Cfg.c ]; then mv -f $(MCAL_CONFIG_PATH)/src/Fls_Cfg.c $(MCAL_CONFIG_PATH)/src/Fls_Cfg_Nor.c; fi
	if [ -f $(MCAL_CONFIG_PATH)/src/Fls_PBcfg.c ]; then mv -f $(MCAL_CONFIG_PATH)/src/Fls_PBcfg.c $(MCAL_CONFIG_PATH)/src/Fls_PBcfg_Nor.c; fi
	if [ -f $(MCAL_CONFIG_PATH)/include/Fls_Cfg.h ]; then mv -f $(MCAL_CONFIG_PATH)/include/Fls_Cfg.h $(MCAL_CONFIG_PATH)/include/Fls_Cfg_Nor.h; fi
	@echo  "Use nand fls config..."
	if [ -f $(MCAL_CONFIG_PATH)/src/Fls_Cfg_Nand.c ]; then cp -f $(MCAL_CONFIG_PATH)/src/Fls_Cfg_Nand.c $(MCAL_CONFIG_PATH)/src/Fls_Cfg.c; fi
	if [ -f $(MCAL_CONFIG_PATH)/src/Fls_PBcfg_Nand.c ]; then cp -f $(MCAL_CONFIG_PATH)/src/Fls_PBcfg_Nand.c $(MCAL_CONFIG_PATH)/src/Fls_PBcfg.c; fi
	if [ -f $(MCAL_CONFIG_PATH)/include/Fls_Cfg_Nand.h ]; then cp -f $(MCAL_CONFIG_PATH)/include/Fls_Cfg_Nand.h $(MCAL_CONFIG_PATH)/include/Fls_Cfg.h; fi
endif
ifeq ($(PLATFORM), demo_only_emmc)
	@echo  "Backup default fls config..."
	if [ -f $(MCAL_CONFIG_PATH)/src/Fls_Cfg.c ]; then mv -f $(MCAL_CONFIG_PATH)/src/Fls_Cfg.c $(MCAL_CONFIG_PATH)/src/Fls_Cfg_Nor.c; fi
	if [ -f $(MCAL_CONFIG_PATH)/src/Fls_PBcfg.c ]; then mv -f $(MCAL_CONFIG_PATH)/src/Fls_PBcfg.c $(MCAL_CONFIG_PATH)/src/Fls_PBcfg_Nor.c; fi
	if [ -f $(MCAL_CONFIG_PATH)/include/Fls_Cfg.h ]; then mv -f $(MCAL_CONFIG_PATH)/include/Fls_Cfg.h $(MCAL_CONFIG_PATH)/include/Fls_Cfg_Nor.h; fi
	@echo  "Use emmc fls config..."
	if [ -f $(MCAL_CONFIG_PATH)/src/Fls_Cfg_Emmc.c ]; then cp -f $(MCAL_CONFIG_PATH)/src/Fls_Cfg_Emmc.c $(MCAL_CONFIG_PATH)/src/Fls_Cfg.c; fi
	if [ -f $(MCAL_CONFIG_PATH)/src/Fls_PBcfg_Emmc.c ]; then cp -f $(MCAL_CONFIG_PATH)/src/Fls_PBcfg_Emmc.c $(MCAL_CONFIG_PATH)/src/Fls_PBcfg.c; fi
	if [ -f $(MCAL_CONFIG_PATH)/include/Fls_Cfg_Emmc.h ]; then cp -f $(MCAL_CONFIG_PATH)/include/Fls_Cfg_Emmc.h $(MCAL_CONFIG_PATH)/include/Fls_Cfg.h; fi
endif

RecoverFLsCfg:
	@echo  "Recover default fls config..."
	if [ -f $(MCAL_CONFIG_PATH)/src/Fls_Cfg_Nor.c ]; then mv -f $(MCAL_CONFIG_PATH)/src/Fls_Cfg_Nor.c $(MCAL_CONFIG_PATH)/src/Fls_Cfg.c; fi
	if [ -f $(MCAL_CONFIG_PATH)/src/Fls_PBcfg_Nor.c ]; then mv -f $(MCAL_CONFIG_PATH)/src/Fls_PBcfg_Nor.c $(MCAL_CONFIG_PATH)/src/Fls_PBcfg.c; fi
	if [ -f $(MCAL_CONFIG_PATH)/include/Fls_Cfg_Nor.h ]; then mv -f $(MCAL_CONFIG_PATH)/include/Fls_Cfg_Nor.h $(MCAL_CONFIG_PATH)/include/Fls_Cfg.h; fi

%.o: %.fw
	@cp $< $@

ifeq ($(MCU_COMPILER_CHOOSE), ARMCLANG)
$(IMAGE_BIN): $(AUTO_SCAT) $(OBJS)
	$(LD) $(OBJS) $(LDFLAGS)   -o  $(BUILD_OUTDIR)/$(IMAGE_NAME).elf  --map --list=$(BUILD_OUTDIR)/$(IMAGE_NAME).map
	$(FROMEELF)   --bin --output=$(BUILD_OUTDIR)/        $(BUILD_OUTDIR)/$(IMAGE_NAME).elf
	@if [ -f $(BUILD_OUTDIR)/EDDR_BIN ]; then \
		size=$$(stat -c%s $(BUILD_OUTDIR)/ERAM_BIN); \
		pad_bytes=$$(( (8 - $$size % 8) % 8 )); \
		if [ $$pad_bytes -gt 0 ]; then \
			dd if=/dev/zero bs=1 count=$$pad_bytes status=none >> $(BUILD_OUTDIR)/ERAM_BIN; \
		fi; \
		cp $(BUILD_OUTDIR)/ERAM_BIN $(BUILD_OUTDIR)/$(IMAGE_BIN); \
		cat $(BUILD_OUTDIR)/EDDR_BIN >> $(BUILD_OUTDIR)/$(IMAGE_BIN); \
	else \
		$(CP) $(BUILD_OUTDIR)/ERAM_BIN    $(BUILD_OUTDIR)/$(IMAGE_BIN); \
	fi

	$(FROMEELF)   -c  $(BUILD_OUTDIR)/$(IMAGE_NAME).elf  -o  $(BUILD_OUTDIR)/$(IMAGE_NAME).dis
	$(MAKE) RecoverFLsCfg
	$(RM) $(VERSION_HEADER)

FORCE:

$(AUTO_SCAT): $(IMAGE_SCAT) FORCE
	$(CC) -E --target=arm-arm-none-eabi $(LDPPFLAGS) -P -x c $< -o $@

install:
	@$(ECHO) -e $(GREEN) "Installing..." $(DONE)
	@$(MKDIR) $(IMAGE_OUTDIR)
	@$(MKDIR) $(IMAGE_OUTDIR)/debug
	$(CP) $(BUILD_OUTDIR)/$(IMAGE_NAME).elf $(IMAGE_OUTDIR)/debug/
	$(CP) $(BUILD_OUTDIR)/$(IMAGE_NAME).map $(IMAGE_OUTDIR)/debug/
	$(CP) $(BUILD_OUTDIR)/$(IMAGE_NAME).dis $(IMAGE_OUTDIR)/debug/
	$(CP) $(BUILD_OUTDIR)/$(IMAGE_BIN)      $(IMAGE_OUTDIR)/$(IMAGE_BIN)
	@if [ -f $(BUILD_OUTDIR)/EDDR_BIN ]; then \
		python3 $(IMGSIGN_SCRIPT) -i $(BUILD_OUTDIR)/$(IMAGE_BIN) -o $(IMAGE_OUTDIR)/$(IMAGE_SIGN_IMG)  -prv $(RSA_PRIKEY) -pub $(RSA_PUBKEY) -t $(TOP_HOME_PATH)/tools/ax_gzip_tool/ax_gzip -cap $(CAPABILITY) -pre $(PRE_IMG_SIZE) -ddrbin $$(stat -c%s $(BUILD_OUTDIR)/ERAM_BIN) -flash $(SBL_FLASH); \
	else \
		python3 $(IMGSIGN_SCRIPT) -i $(BUILD_OUTDIR)/$(IMAGE_BIN) -o $(IMAGE_OUTDIR)/$(IMAGE_SIGN_IMG)  -prv $(RSA_PRIKEY) -pub $(RSA_PUBKEY) -t $(TOP_HOME_PATH)/tools/ax_gzip_tool/ax_gzip -cap $(CAPABILITY) -pre $(PRE_IMG_SIZE) -flash $(SBL_FLASH); \
	fi
	@python3 $(IMGAES_SCRIPT) -i $(IMAGE_OUTDIR)/$(IMAGE_SIGN_IMG)  -o $(IMAGE_OUTDIR)/$(IMAGE_ENC_SIGN_IMG) -k $(AES_KEY)

clean: RecoverFLsCfg
	$(RM) $(AUTO_SCAT) $(OBJS) $(DEPS)
	$(RM) $(BUILD_OUTDIR)/$(IMAGE_NAME).elf $(BUILD_OUTDIR)/$(IMAGE_NAME).map $(BUILD_OUTDIR)/$(IMAGE_NAME).dis $(BUILD_OUTDIR)/ERAM_BIN $(BUILD_OUTDIR)/$(IMAGE_BIN)
	@if [ -f $(BUILD_OUTDIR)/EDDR_BIN ]; then \
		$(RM) $(BUILD_OUTDIR)/EDDR_BIN; \
	fi
.PHONY:  clean FORCE

-include $(DEPS)

else
$(IMAGE_BIN): $(AUTO_LDS) $(OBJS)
	$(LD) $(OBJS) -o     $(BUILD_OUTDIR)/$(IMAGE_NAME).elf -Map $(BUILD_OUTDIR)/$(IMAGE_NAME).map  $(LDFLAGS)
	$(OBJCOPY) -O binary -j .text -j .rodata -j .data $(BUILD_OUTDIR)/$(IMAGE_NAME).elf   $(BUILD_OUTDIR)/ERAM_BIN
	$(OBJCOPY) -O binary -j .ddr_text -j .ddr_rodata -j .ddr_data $(BUILD_OUTDIR)/$(IMAGE_NAME).elf   $(BUILD_OUTDIR)/EDDR_BIN
	@if [ -s $(BUILD_OUTDIR)/EDDR_BIN ]; then \
		size=$$(stat -c%s $(BUILD_OUTDIR)/ERAM_BIN); \
		pad_bytes=$$(( (8 - $$size % 8) % 8 )); \
		if [ $$pad_bytes -gt 0 ]; then \
			dd if=/dev/zero bs=1 count=$$pad_bytes status=none >> $(BUILD_OUTDIR)/ERAM_BIN; \
		fi; \
		cp $(BUILD_OUTDIR)/ERAM_BIN $(BUILD_OUTDIR)/$(IMAGE_BIN); \
		cat $(BUILD_OUTDIR)/EDDR_BIN >> $(BUILD_OUTDIR)/$(IMAGE_BIN); \
	else \
		$(CP) $(BUILD_OUTDIR)/ERAM_BIN    $(BUILD_OUTDIR)/$(IMAGE_BIN); \
	fi

	$(OBJDUMP) -D -S     $(BUILD_OUTDIR)/$(IMAGE_NAME).elf > $(BUILD_OUTDIR)/$(IMAGE_NAME).dis
	$(MAKE) RecoverFLsCfg
	$(RM) $(VERSION_HEADER)

FORCE:

$(AUTO_LDS): $(IMAGE_LDS) FORCE
	 $(CC) -E $(LDPPFLAGS) -P  -<$(IMAGE_LDS) -o $(AUTO_LDS)

install:
	@$(ECHO) -e $(GREEN) "Installing..." $(DONE)
	@$(MKDIR) $(IMAGE_OUTDIR)
	@$(MKDIR) $(IMAGE_OUTDIR)/debug
	$(CP) $(BUILD_OUTDIR)/$(IMAGE_NAME).elf $(IMAGE_OUTDIR)/debug/
	$(CP) $(BUILD_OUTDIR)/$(IMAGE_NAME).map $(IMAGE_OUTDIR)/debug/
	$(CP) $(BUILD_OUTDIR)/$(IMAGE_NAME).dis $(IMAGE_OUTDIR)/debug/
	$(CP) $(BUILD_OUTDIR)/$(IMAGE_BIN)      $(IMAGE_OUTDIR)/$(IMAGE_BIN)
	@if [ -s $(BUILD_OUTDIR)/EDDR_BIN ]; then \
		python3 $(IMGSIGN_SCRIPT) -i $(BUILD_OUTDIR)/$(IMAGE_BIN) -o $(IMAGE_OUTDIR)/$(IMAGE_SIGN_IMG)  -prv $(RSA_PRIKEY) -pub $(RSA_PUBKEY) -t $(TOP_HOME_PATH)/tools/ax_gzip_tool/ax_gzip -cap $(CAPABILITY) -pre $(PRE_IMG_SIZE) -ddrbin $$(stat -c%s $(BUILD_OUTDIR)/ERAM_BIN) -flash $(SBL_FLASH); \
	else \
		python3 $(IMGSIGN_SCRIPT) -i $(BUILD_OUTDIR)/$(IMAGE_BIN) -o $(IMAGE_OUTDIR)/$(IMAGE_SIGN_IMG)  -prv $(RSA_PRIKEY) -pub $(RSA_PUBKEY) -t $(TOP_HOME_PATH)/tools/ax_gzip_tool/ax_gzip -cap $(CAPABILITY) -pre $(PRE_IMG_SIZE) -flash $(SBL_FLASH); \
	fi
	@python3 $(IMGAES_SCRIPT) -i $(IMAGE_OUTDIR)/$(IMAGE_SIGN_IMG)  -o $(IMAGE_OUTDIR)/$(IMAGE_ENC_SIGN_IMG) -k $(AES_KEY)

clean: RecoverFLsCfg
	$(RM)  $(AUTO_LDS) $(OBJS) $(DEPS)
	$(RM) $(BUILD_OUTDIR)/$(IMAGE_NAME).elf $(BUILD_OUTDIR)/$(IMAGE_NAME).map $(BUILD_OUTDIR)/$(IMAGE_NAME).dis $(BUILD_OUTDIR)/ERAM_BIN $(BUILD_OUTDIR)/$(IMAGE_BIN)
	$(RM) $(BUILD_OUTDIR)/EDDR_BIN

.PHONY:  clean FORCE


-include $(DEPS)

endif
