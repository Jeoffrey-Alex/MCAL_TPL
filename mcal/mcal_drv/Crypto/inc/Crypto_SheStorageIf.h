#ifndef CRYPTO_SHESTORAGEIF_H
#define CRYPTO_SHESTORAGEIF_H

#ifdef __cplusplus
extern "C"{
#endif

#include "Crypto_SheTypes.h"

typedef enum
{
    CRYPTO_SHE_STORAGE_IDLE = 0U,
    CRYPTO_SHE_STORAGE_BUSY,
    CRYPTO_SHE_STORAGE_ERROR
} Crypto_SheStorageStatusType;

typedef Std_ReturnType (*Crypto_SheStorageReadType)(
    Crypto_SheStorageCopyType Copy,
    uint32 Offset,
    uint8 *Data,
    uint32 Length);

typedef Std_ReturnType (*Crypto_SheStorageWriteType)(
    Crypto_SheStorageCopyType Copy,
    uint32 Offset,
    const uint8 *Data,
    uint32 Length);

typedef Std_ReturnType (*Crypto_SheStorageEraseType)(
    Crypto_SheStorageCopyType Copy,
    uint32 Offset,
    uint32 Length);

typedef Crypto_SheStorageStatusType (*Crypto_SheStorageGetStatusType)(void);

typedef struct
{
    Crypto_SheStorageReadType Read;
    Crypto_SheStorageWriteType Write;
    Crypto_SheStorageEraseType Erase;
    Crypto_SheStorageGetStatusType GetStatus;
} Crypto_SheStorageConfigType;

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_SHESTORAGEIF_H */
