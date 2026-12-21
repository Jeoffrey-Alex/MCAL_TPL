#ifndef CRYPTO_SHETYPES_H
#define CRYPTO_SHETYPES_H

#ifdef __cplusplus
extern "C"{
#endif

#include "Crypto_Types.h"

#define CRYPTO_SHE_UID_SIZE                 (15U)
#define CRYPTO_SHE_KEY_SIZE                 (16U)
#define CRYPTO_SHE_BLOCK_SIZE               (16U)
#define CRYPTO_SHE_M1_SIZE                  (16U)
#define CRYPTO_SHE_M2_SIZE                  (32U)
#define CRYPTO_SHE_M3_SIZE                  (16U)
#define CRYPTO_SHE_M4_SIZE                  (32U)
#define CRYPTO_SHE_M5_SIZE                  (16U)
#define CRYPTO_SHE_MAX_WRAPPED_KEY_SIZE     (64U)

#define CRYPTO_SHE_SECRET_KEY_ID            (0x00U)
#define CRYPTO_SHE_MASTER_ECU_KEY_ID        (0x01U)
#define CRYPTO_SHE_BOOT_MAC_KEY             (0x02U)
#define CRYPTO_SHE_BOOT_MAC                 (0x03U)
#define CRYPTO_SHE_KEY_1_ID                 (0x04U)
#define CRYPTO_SHE_KEY_2_ID                 (0x05U)
#define CRYPTO_SHE_KEY_3_ID                 (0x06U)
#define CRYPTO_SHE_KEY_4_ID                 (0x07U)
#define CRYPTO_SHE_KEY_5_ID                 (0x08U)
#define CRYPTO_SHE_KEY_6_ID                 (0x09U)
#define CRYPTO_SHE_KEY_7_ID                 (0x0AU)
#define CRYPTO_SHE_KEY_8_ID                 (0x0BU)
#define CRYPTO_SHE_KEY_9_ID                 (0x0CU)
#define CRYPTO_SHE_KEY_10_ID                (0x0DU)
#define CRYPTO_SHE_RAM_KEY_ID               (0x0EU)

typedef enum
{
    CRYPTO_SHE_OK = 0U,
    CRYPTO_SHE_E_NOT_INIT,
    CRYPTO_SHE_E_PARAM,
    CRYPTO_SHE_E_AUTH,
    CRYPTO_SHE_E_COUNTER,
    CRYPTO_SHE_E_UID,
    CRYPTO_SHE_E_STORAGE,
    CRYPTO_SHE_E_HSM,
    CRYPTO_SHE_E_KEY_NOT_VALID
} Crypto_SheStatusType;

typedef enum
{
    CRYPTO_SHE_AUTH_SOURCE_SLOT_KEY = 0U,
    CRYPTO_SHE_AUTH_SOURCE_BOOTSTRAP
} Crypto_SheAuthSourceType;

typedef enum
{
    CRYPTO_SHE_STORAGE_COPY_A = 0U,
    CRYPTO_SHE_STORAGE_COPY_B = 1U
} Crypto_SheStorageCopyType;

typedef struct
{
    uint8 au8M1[CRYPTO_SHE_M1_SIZE];
    uint8 au8M2[CRYPTO_SHE_M2_SIZE];
    uint8 au8M3[CRYPTO_SHE_M3_SIZE];
} Crypto_SheLoadKeyInputType;

typedef struct
{
    uint8 au8M4[CRYPTO_SHE_M4_SIZE];
    uint8 au8M5[CRYPTO_SHE_M5_SIZE];
} Crypto_SheLoadKeyOutputType;

typedef struct
{
    uint8 u8SheKeyId;
    uint8 u8AuthId;
    uint32 u32Counter;
    uint8 u8Fid;
    uint32 u32CryptoKeyId;
    uint32 u32HsmAssetId;
    boolean bValid;
    boolean bPersistent;
    boolean bSheManaged;
} Crypto_SheKeySlotStatusType;

typedef struct
{
    uint8 u8SheKeyId;
    uint8 u8AuthId;
    uint32 u32Counter;
    uint8 u8Fid;
    uint32 u32CryptoKeyId;
    boolean bPersistent;
    boolean bSheManaged;
} Crypto_SheKeySlotConfigType;

typedef struct
{
    uint8 u8TargetKeyId;
    uint8 u8AuthId;
    Crypto_SheAuthSourceType eAuthSource;
    boolean bOnlyWhenTargetInvalid;
} Crypto_SheBootstrapAuthRuleType;

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_SHETYPES_H */
