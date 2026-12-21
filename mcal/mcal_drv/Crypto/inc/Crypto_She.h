#ifndef CRYPTO_SHE_H
#define CRYPTO_SHE_H

#ifdef __cplusplus
extern "C"{
#endif

#include "Crypto_She_Cfg.h"

#define CRYPTO_SHE_GETUID_ID                ((uint8)0x80U)
#define CRYPTO_SHE_LOADKEY_ID               ((uint8)0x81U)
#define CRYPTO_SHE_GETSTATUS_ID             ((uint8)0x82U)
#define CRYPTO_SHE_ERASEKEY_ID              ((uint8)0x83U)

Std_ReturnType Crypto_She_Init(void);
void Crypto_She_DeInit(void);

Std_ReturnType Crypto_SheGetUid(uint8 *Uid, uint32 *UidLength);
Std_ReturnType Crypto_SheLoadKey(const Crypto_SheLoadKeyInputType *Input, Crypto_SheLoadKeyOutputType *Output);
Std_ReturnType Crypto_SheGetStatus(uint8 SheKeyId, Crypto_SheKeySlotStatusType *Status);
Std_ReturnType Crypto_SheEraseKey(uint8 SheKeyId);

Std_ReturnType Crypto_She_IsKeyManaged(uint32 CryptoKeyId);
Std_ReturnType Crypto_She_RestorePersistentKeys(void);

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_SHE_H */
