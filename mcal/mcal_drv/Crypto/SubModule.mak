MCAL_DRV_CRYPTO_PATH	:= $(CUR_HOME_PATH)/mcal/mcal_drv/Crypto

CPPFLAGS += -I $(MCAL_DRV_CRYPTO_PATH)/inc
CPPFLAGS += -DSUPPORT_MCAL_CRYPTO_DRIVE

OBJS += $(MCAL_DRV_CRYPTO_PATH)/src/Crypto_HsmHostInit.o
OBJS += $(MCAL_DRV_CRYPTO_PATH)/src/Crypto_HsmHost.o
OBJS += $(MCAL_DRV_CRYPTO_PATH)/src/Crypto_Hsm.o
OBJS += $(MCAL_DRV_CRYPTO_PATH)/src/Crypto_She.o
OBJS += $(MCAL_DRV_RTE_PATH)/src/SchM_Crypto.o
OBJS += $(MCAL_CONFIG_PATH)/src/Crypto_Cfg.o
OBJS += $(MCAL_CONFIG_PATH)/src/Crypto_She_Cfg.o
OBJS += $(MCAL_DRV_CRYPTO_PATH)/src/Crypto.o
