#include "Crypto_She.h"
#include "Crypto_Hsm.h"
#include "Crypto_HsmHost.h"
#include "Crypto_Private.h"
#include "Efuse.h"
#include "McalLib.h"

#define CRYPTO_SHE_LOG(...) Mcal_Printf(__VA_ARGS__)

#define CRYPTO_SHE_BLOB_MAGIC               (0x53484542UL)
#define CRYPTO_SHE_BLOB_VERSION             (2U)
#define CRYPTO_SHE_BLOB_COPY_SIZE           (1024U)
#define CRYPTO_SHE_BLOB_HEADER_SIZE         (40U)
#define CRYPTO_SHE_BLOB_SLOT_SIZE           (96U)
#define CRYPTO_SHE_BLOB_MAC_OFFSET          (16U)
#define CRYPTO_SHE_BLOB_MAC_SIZE            (16U)
#define CRYPTO_SHE_M2_COUNTER_OFFSET        (0U)
#define CRYPTO_SHE_M2_FID_OFFSET            (4U)
#define CRYPTO_SHE_M2_KEY_OFFSET            (16U)
#define CRYPTO_SHE_M1_ID_OFFSET             (15U)
#define CRYPTO_SHE_SECURE_BUFFER_OFFSET     (256U)
#define CRYPTO_SHE_SECURE_BUFFER_KEY_OFFSET (CRYPTO_SHE_SECURE_BUFFER_OFFSET + CRYPTO_SHE_M2_KEY_OFFSET)

static const uint8 Crypto_She_aKeyUpdateEncC[CRYPTO_SHE_BLOCK_SIZE] =
{
    0x01U, 0x01U, 0x53U, 0x48U, 0x45U, 0x00U, 0x80U, 0x00U,
    0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xB0U
};

static const uint8 Crypto_She_aKeyUpdateMacC[CRYPTO_SHE_BLOCK_SIZE] =
{
    0x01U, 0x02U, 0x53U, 0x48U, 0x45U, 0x00U, 0x80U, 0x00U,
    0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xB0U
};

typedef struct
{
    Crypto_SheKeySlotConfigType Config;
    boolean bValid;
    uint32 u32HsmAssetId;
    uint32 u32WrappedKeySize;
    uint8 au8WrappedKey[CRYPTO_SHE_MAX_WRAPPED_KEY_SIZE];
} Crypto_SheSlotRuntimeType;

typedef struct
{
    uint32 u32Magic;
    uint16 u16Version;
    uint16 u16SlotCount;
    uint32 u32SeqNo;
    uint32 u32StorageRollbackCounter;
    uint8 au8BlobMac[CRYPTO_SHE_BLOB_MAC_SIZE];
    uint32 u32Reserved0;
    uint32 u32Reserved1;
} Crypto_SheBlobHeaderType;

typedef struct
{
    uint32 u32Magic;
    uint16 u16Version;
    uint8 u8SheKeyId;
    uint8 u8Flags;
    uint32 u32CryptoKeyId;
    uint32 u32Counter;
    uint8 u8Fid;
    uint8 u8Reserved0;
    uint16 u16WrappedKeySize;
    uint32 u32Reserved1;
    uint8 au8WrappedKey[CRYPTO_SHE_MAX_WRAPPED_KEY_SIZE];
    uint8 au8Reserved2[8U];
} Crypto_SheBlobSlotType;

static Crypto_SheSlotRuntimeType Crypto_She_aSlots[CRYPTO_SHE_MAX_KEY_SLOTS];
static boolean Crypto_She_bInitialized = FALSE;
static uint32 Crypto_She_u32SeqNo = 0U;
static uint32 Crypto_She_u32StorageRollbackCounter = 0U;
static Crypto_SheStorageCopyType Crypto_She_eActiveStorageCopy = CRYPTO_SHE_STORAGE_COPY_A;

static void Crypto_She_MemSet(uint8 *Dest, uint8 Value, uint32 Length)
{
    uint32 Counter;

    for (Counter = 0U; Counter < Length; Counter++)
    {
        Dest[Counter] = Value;
    }
}

static Std_ReturnType Crypto_She_MemEq(const uint8 *Left, const uint8 *Right, uint32 Length)
{
    uint32 Counter;
    uint8 Diff = 0U;

    for (Counter = 0U; Counter < Length; Counter++)
    {
        Diff |= (uint8)(Left[Counter] ^ Right[Counter]);
    }

    return (Diff == 0U) ? (Std_ReturnType)E_OK : (Std_ReturnType)E_NOT_OK;
}

static uint32 Crypto_She_ReadBe32(const uint8 *Data)
{
    return (((uint32)Data[0] << 24U) | ((uint32)Data[1] << 16U) | ((uint32)Data[2] << 8U) | (uint32)Data[3]);
}

static void Crypto_She_WriteBe32(uint8 *Data, uint32 Value)
{
    Data[0] = (uint8)(Value >> 24U);
    Data[1] = (uint8)(Value >> 16U);
    Data[2] = (uint8)(Value >> 8U);
    Data[3] = (uint8)Value;
}

static Std_ReturnType Crypto_She_FindSlotBySheId(uint8 SheKeyId, uint32 *SlotIndex)
{
    uint32 Counter;

    for (Counter = 0U; Counter < Crypto_She_Config.u32KeySlotCount; Counter++)
    {
        if (Crypto_She_aSlots[Counter].Config.u8SheKeyId == SheKeyId)
        {
            *SlotIndex = Counter;
            return (Std_ReturnType)E_OK;
        }
    }

    return (Std_ReturnType)E_NOT_OK;
}

static Std_ReturnType Crypto_She_FindKeyElement(uint32 CryptoKeyId, uint32 *KeyIndex, uint32 *KeyElementIndex)
{
#if (CRYPTO_KEYS_EXIST == 1U)
    Crypto_VerifyKeyType VerifyKey;
    Crypto_VerifyKeyElementType VerifyKeyElement;

    VerifyKey = Crypto_Hsm_VerifyKeyId(CryptoKeyId);
    if ((Std_ReturnType)E_OK != VerifyKey.eFound)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    VerifyKeyElement = Crypto_Hsm_VerifyKeyElementId(VerifyKey.u32Counter, 1U);
    if ((Std_ReturnType)E_OK != VerifyKeyElement.eFound)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    *KeyIndex = VerifyKey.u32Counter;
    *KeyElementIndex = VerifyKeyElement.u32Counter;
    return (Std_ReturnType)E_OK;
#else
    (void)CryptoKeyId;
    (void)KeyIndex;
    (void)KeyElementIndex;
    return (Std_ReturnType)E_NOT_OK;
#endif
}

static Std_ReturnType Crypto_She_BindSlotToCryptoKey(uint32 SlotIndex, const uint8 *PlainKey)
{
#if (CRYPTO_KEYS_EXIST == 1U)
    uint32 KeyIndex = 0U;
    uint32 KeyElementIndex = 0U;
    Crypto_KeyElementType *KeyElement;
    Hsm_StatusType HsmRet;
    uint8 WrappedKey[CRYPTO_SHE_MAX_WRAPPED_KEY_SIZE];
    uint32 WrappedKeySize = sizeof(WrappedKey);

    if ((Std_ReturnType)E_OK != Crypto_She_FindKeyElement(Crypto_She_aSlots[SlotIndex].Config.u32CryptoKeyId, &KeyIndex, &KeyElementIndex))
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    KeyElement = Crypto_aKeyElementList[KeyElementIndex];
    if (KeyElement->u32CryptoKeyElementMaxSize < CRYPTO_SHE_KEY_SIZE)
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    if (PlainKey == NULL_PTR)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    HsmRet = Crypto_Hsm_Host_AesWrap(PlainKey,
                                     CRYPTO_SHE_KEY_SIZE,
                                     WrappedKey,
                                     &WrappedKeySize,
                                     TRUE);
    if ((HSM_HOST_E_OK != HsmRet) || (WrappedKeySize > KeyElement->u32CryptoKeyElementMaxSize))
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    if (KeyElement->u32CryptoKeyAssetId != 0U) {
        /* NOREVIEW Per the HSM AssetFree contract, failure means the asset is already absent from HSM. */
        (void)Crypto_Hsm_Host_AssetFree(KeyElement->u32CryptoKeyAssetId);
        KeyElement->u32CryptoKeyAssetId = 0U;
    }
    (void)Crypto_Memcpy(WrappedKey, KeyElement->pCryptoElementArray, WrappedKeySize);
    KeyElement->u32CryptoKeyElementCipherSize = WrappedKeySize;
    KeyElement->u32CryptoKeyElementActualSize = CRYPTO_SHE_KEY_SIZE;
    Crypto_aKeyList[KeyIndex]->bCryptoKeyValid = TRUE;
    Crypto_She_aSlots[SlotIndex].bValid = TRUE;
    Crypto_She_aSlots[SlotIndex].u32HsmAssetId = KeyElement->u32CryptoKeyAssetId;
    Crypto_She_aSlots[SlotIndex].u32WrappedKeySize = KeyElement->u32CryptoKeyElementCipherSize;
    if (Crypto_She_aSlots[SlotIndex].u32WrappedKeySize > CRYPTO_SHE_MAX_WRAPPED_KEY_SIZE)
    {
        Crypto_She_aSlots[SlotIndex].u32WrappedKeySize = CRYPTO_SHE_MAX_WRAPPED_KEY_SIZE;
    }
    (void)Crypto_Memcpy(KeyElement->pCryptoElementArray, Crypto_She_aSlots[SlotIndex].au8WrappedKey, Crypto_She_aSlots[SlotIndex].u32WrappedKeySize);

    return (HSM_HOST_E_OK == HsmRet) ? (Std_ReturnType)E_OK : (Std_ReturnType)E_NOT_OK;
#else
    (void)SlotIndex;
    (void)PlainKey;
    return (Std_ReturnType)E_NOT_OK;
#endif
}

static Std_ReturnType Crypto_She_RestoreSlotToCryptoKey(uint32 SlotIndex)
{
#if (CRYPTO_KEYS_EXIST == 1U)
    uint32 KeyIndex = 0U;
    uint32 KeyElementIndex = 0U;
    Crypto_KeyElementType *KeyElement;

    if ((Std_ReturnType)E_OK != Crypto_She_FindKeyElement(Crypto_She_aSlots[SlotIndex].Config.u32CryptoKeyId, &KeyIndex, &KeyElementIndex))
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    KeyElement = Crypto_aKeyElementList[KeyElementIndex];
    if ((Crypto_She_aSlots[SlotIndex].u32WrappedKeySize == 0U) ||
        (Crypto_She_aSlots[SlotIndex].u32WrappedKeySize > KeyElement->u32CryptoKeyElementMaxSize))
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    (void)Crypto_Memcpy(Crypto_She_aSlots[SlotIndex].au8WrappedKey, KeyElement->pCryptoElementArray, Crypto_She_aSlots[SlotIndex].u32WrappedKeySize);
    KeyElement->u32CryptoKeyElementActualSize = CRYPTO_SHE_KEY_SIZE;
    KeyElement->u32CryptoKeyElementCipherSize = Crypto_She_aSlots[SlotIndex].u32WrappedKeySize;
    KeyElement->u32CryptoKeyAssetId = 0U;
    Crypto_aKeyList[KeyIndex]->bCryptoKeyValid = TRUE;
    Crypto_She_aSlots[SlotIndex].bValid = TRUE;
    Crypto_She_aSlots[SlotIndex].u32HsmAssetId = 0U;

    return (Std_ReturnType)E_OK;
#else
    (void)SlotIndex;
    return (Std_ReturnType)E_NOT_OK;
#endif
}

static Std_ReturnType Crypto_She_GetUid(uint8 *Uid)
{
    uint32 UidBlk0 = 0U;
    uint32 UidBlk1 = 0U;

    if ((Std_ReturnType)E_OK != Efuse_Read(0U, &UidBlk0))
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Efuse_Read(1U, &UidBlk1))
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    Crypto_She_MemSet(Uid, 0U, CRYPTO_SHE_UID_SIZE);
    Crypto_Memcpy((uint8 *)&UidBlk0, &Uid[0], sizeof(UidBlk0));
    Crypto_Memcpy((uint8 *)&UidBlk1, &Uid[4], sizeof(UidBlk1));

    return (Std_ReturnType)E_OK;
}

static Std_ReturnType Crypto_She_LoadAuthKeyToBuffer(uint8 TargetKeyId, uint8 AuthId, uint8 *AuthKey)
{
    uint32 AuthSlotIndex = 0U;
    uint32 RuleIndex;
    Hsm_StatusType HsmRet;
    uint32 PlainKeySize = CRYPTO_SHE_KEY_SIZE;

    if (AuthKey == NULL_PTR)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    if ((Std_ReturnType)E_OK == Crypto_She_FindSlotBySheId(AuthId, &AuthSlotIndex))
    {
        if (Crypto_She_aSlots[AuthSlotIndex].bValid == TRUE)
        {
            if (Crypto_She_aSlots[AuthSlotIndex].u32WrappedKeySize > 0U)
            {
                HsmRet = Crypto_Hsm_Host_AesWrap(Crypto_She_aSlots[AuthSlotIndex].au8WrappedKey, Crypto_She_aSlots[AuthSlotIndex].u32WrappedKeySize, AuthKey, &PlainKeySize, FALSE);
                if ((HSM_HOST_E_OK != HsmRet) || (PlainKeySize != CRYPTO_SHE_KEY_SIZE))
                {
                    CRYPTO_SHE_LOG("SHE LoadAuth: AesWrap fail ret=%d authId=%u\n", (sint32)HsmRet, (uint32)AuthId);
                    return (Std_ReturnType)E_NOT_OK;
                }
                return (Std_ReturnType)E_OK;
            }
            return (Std_ReturnType)E_NOT_OK;
        }
    }

    for (RuleIndex = 0U; RuleIndex < Crypto_She_Config.u32BootstrapRuleCount; RuleIndex++)
    {
        const Crypto_SheBootstrapAuthRuleType *Rule = &Crypto_She_Config.pBootstrapRules[RuleIndex];

        if ((Rule->u8TargetKeyId == TargetKeyId) && (Rule->u8AuthId == AuthId))
        {
            if (Rule->bOnlyWhenTargetInvalid == TRUE)
            {
                uint32 TargetSlotIndex = 0U;
                if (((Std_ReturnType)E_OK == Crypto_She_FindSlotBySheId(TargetKeyId, &TargetSlotIndex)) &&
                    (Crypto_She_aSlots[TargetSlotIndex].bValid == TRUE))
                {
                    return (Std_ReturnType)E_NOT_OK;
                }
            }
            if ((Rule->eAuthSource == CRYPTO_SHE_AUTH_SOURCE_BOOTSTRAP) &&
                (Crypto_She_Config.pBootstrapAuthKey != NULL_PTR) &&
                (Crypto_She_Config.u32BootstrapAuthKeyLength == CRYPTO_SHE_KEY_SIZE))
            {
                (void)Crypto_Memcpy((const uint8 *)Crypto_She_Config.pBootstrapAuthKey, AuthKey, CRYPTO_SHE_KEY_SIZE);
                return (Std_ReturnType)E_OK;
            }
        }
    }

    return (Std_ReturnType)E_NOT_OK;
}

static Std_ReturnType Crypto_She_AesEcb(uint8 *Key, const uint8 *Input, uint8 *Output)
{
    uint32 KeyId = 0U;
    CRYPTO_HSM_ENCRYPT_CTRL_S Ctrl;
    Hsm_StatusType HsmRet;

    HsmRet = Crypto_Hsm_Host_KeyLoad(CE_POLICY_AES_MODE_ECB | CE_POLICY_ENCRYPT | CE_POLICY_DECRYPT, Key, CRYPTO_SHE_KEY_SIZE, &KeyId);
    if (HSM_HOST_E_OK != HsmRet)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    Ctrl.alg = CRYPTO_HSM_ALGO_CIPHER_AES;
    Ctrl.workMode = CRYPTO_HSM_MODE_CIPHER_ECB;
    Ctrl.keyID = KeyId;
    Ctrl.keySize = CRYPTO_SHE_KEY_SIZE;
    Ctrl.pIV = NULL_PTR;
    HsmRet = Crypto_Hsm_Host_Encrypt(&Ctrl, Input, CRYPTO_SHE_BLOCK_SIZE, Output, TRUE, TRUE);
    (void)Crypto_Hsm_Host_AssetFree(KeyId);

    return (HSM_HOST_E_OK == HsmRet) ? (Std_ReturnType)E_OK : (Std_ReturnType)E_NOT_OK;
}

static Std_ReturnType Crypto_She_AesCbcDecrypt(uint8 *Key, const uint8 *Input, uint8 *Output)
{
    uint32 KeyId = 0U;
    uint8 Iv[CRYPTO_SHE_BLOCK_SIZE];
    CRYPTO_HSM_ENCRYPT_CTRL_S Ctrl;
    Hsm_StatusType HsmRet;

    Crypto_She_MemSet(Iv, 0U, CRYPTO_SHE_BLOCK_SIZE);
    HsmRet = Crypto_Hsm_Host_KeyLoad(CE_POLICY_AES_MODE_CBC | CE_POLICY_ENCRYPT | CE_POLICY_DECRYPT, Key, CRYPTO_SHE_KEY_SIZE, &KeyId);
    if (HSM_HOST_E_OK != HsmRet)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    Ctrl.alg = CRYPTO_HSM_ALGO_CIPHER_AES;
    Ctrl.workMode = CRYPTO_HSM_MODE_CIPHER_CBC;
    Ctrl.keyID = KeyId;
    Ctrl.keySize = CRYPTO_SHE_KEY_SIZE;
    Ctrl.pIV = Iv;
    HsmRet = Crypto_Hsm_Host_Encrypt(&Ctrl, Input, CRYPTO_SHE_M2_SIZE, Output, FALSE, TRUE);
    (void)Crypto_Hsm_Host_AssetFree(KeyId);

    return (HSM_HOST_E_OK == HsmRet) ? (Std_ReturnType)E_OK : (Std_ReturnType)E_NOT_OK;
}

static Std_ReturnType Crypto_She_Cmac(uint8 *Key, const uint8 *Input, uint32 InputLength, uint8 *Mac)
{
    uint32 KeyId = 0U;
    uint8 WorkBuffer[80U];
    Hsm_StatusType HsmRet;

    if (InputLength > 64U)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    (void)Crypto_Memcpy(Input, WorkBuffer, InputLength);
    Crypto_She_MemSet(&WorkBuffer[InputLength], 0U, (uint32)(sizeof(WorkBuffer) - InputLength));
    HsmRet = Crypto_Hsm_Host_KeyLoad(CE_POLICY_ALGO_CIPHER_AES | CE_POLICY_CMAC | CE_POLICY_MAC_GENERATE | CE_POLICY_MAC_VERIFY, Key, CRYPTO_SHE_KEY_SIZE, &KeyId);
    if (HSM_HOST_E_OK != HsmRet)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    HsmRet = Crypto_Hsm_Host_CMacGenerate(CRYPTO_HSM_ALGO_MAC_AES_CMAC, KeyId, WorkBuffer, InputLength, Mac, TRUE);
    (void)Crypto_Hsm_Host_AssetFree(KeyId);

    return (HSM_HOST_E_OK == HsmRet) ? (Std_ReturnType)E_OK : (Std_ReturnType)E_NOT_OK;
}

static Std_ReturnType Crypto_She_BlobCmac(uint8 *Blob, uint8 *Mac)
{
    uint32 KeyId = 0U;
    Hsm_StatusType HsmRet;
    boolean bUseFallback = FALSE;

    HsmRet = Crypto_Hsm_Host_SheStorageMacKeyDerive(&KeyId);
    if (HSM_HOST_E_OK != HsmRet)
    {
        CRYPTO_SHE_LOG("SHE BlobCmac derive fail ret=%d, try bootstrap fallback\n", (sint32)HsmRet);
        if ((Crypto_She_Config.pBootstrapAuthKey == NULL_PTR) ||
            (Crypto_She_Config.u32BootstrapAuthKeyLength != CRYPTO_SHE_KEY_SIZE))
        {
            return (Std_ReturnType)E_NOT_OK;
        }

        HsmRet = Crypto_Hsm_Host_KeyLoad(CE_POLICY_ALGO_CIPHER_AES | CE_POLICY_CMAC | CE_POLICY_MAC_GENERATE | CE_POLICY_MAC_VERIFY,
                                         (uint8 *)Crypto_She_Config.pBootstrapAuthKey,
                                         CRYPTO_SHE_KEY_SIZE,
                                         &KeyId);
        if (HSM_HOST_E_OK != HsmRet)
        {
            CRYPTO_SHE_LOG("SHE BlobCmac fallback keyload fail ret=%d\n", (sint32)HsmRet);
            return (Std_ReturnType)E_NOT_OK;
        }
        bUseFallback = TRUE;
    }

    HsmRet = Crypto_Hsm_Host_CMacGenerate(CRYPTO_HSM_ALGO_MAC_AES_CMAC, KeyId, Blob, CRYPTO_SHE_BLOB_COPY_SIZE, Mac, TRUE);
    (void)Crypto_Hsm_Host_AssetFree(KeyId);

    if (HSM_HOST_E_OK != HsmRet)
    {
        CRYPTO_SHE_LOG("SHE BlobCmac generate fail ret=%d\n", (sint32)HsmRet);
    }
    else if (bUseFallback == TRUE)
    {
        CRYPTO_SHE_LOG("SHE BlobCmac fallback key in use\n");
    }

    return (HSM_HOST_E_OK == HsmRet) ? (Std_ReturnType)E_OK : (Std_ReturnType)E_NOT_OK;
}

static Std_ReturnType Crypto_She_Kdf(const uint8 *BaseKey, const uint8 *Constant, uint8 *DerivedKey)
{
    uint8 State[CRYPTO_SHE_BLOCK_SIZE];
    uint8 Block[CRYPTO_SHE_BLOCK_SIZE];
    uint8 Enc[CRYPTO_SHE_BLOCK_SIZE];
    uint32 Counter;

    Crypto_She_MemSet(State, 0U, CRYPTO_SHE_BLOCK_SIZE);
    if ((Std_ReturnType)E_OK != Crypto_She_AesEcb(State, BaseKey, Enc))
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    for (Counter = 0U; Counter < CRYPTO_SHE_BLOCK_SIZE; Counter++)
    {
        State[Counter] = (uint8)(Enc[Counter] ^ BaseKey[Counter] ^ State[Counter]);
    }

    (void)Crypto_Memcpy(Constant, Block, CRYPTO_SHE_BLOCK_SIZE);
    if ((Std_ReturnType)E_OK != Crypto_She_AesEcb(State, Block, Enc))
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    for (Counter = 0U; Counter < CRYPTO_SHE_BLOCK_SIZE; Counter++)
    {
        DerivedKey[Counter] = (uint8)(Enc[Counter] ^ Block[Counter] ^ State[Counter]);
    }

    return (Std_ReturnType)E_OK;
}

static Std_ReturnType Crypto_She_ValidateUid(const uint8 *M1)
{
    uint8 Uid[CRYPTO_SHE_UID_SIZE];

    if ((Std_ReturnType)E_OK != Crypto_She_GetUid(Uid))
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    return Crypto_She_MemEq(M1, Uid, CRYPTO_SHE_UID_SIZE);
}

static Std_ReturnType Crypto_She_BuildBlob(uint8 *Blob, uint32 *BlobLength)
{
    Crypto_SheBlobHeaderType Header;
    Crypto_SheBlobSlotType Slot;
    uint32 Offset = CRYPTO_SHE_BLOB_HEADER_SIZE;
    uint32 Counter;

    if (*BlobLength < CRYPTO_SHE_BLOB_COPY_SIZE)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    Crypto_She_MemSet(Blob, 0xFFU, CRYPTO_SHE_BLOB_COPY_SIZE);
    Header.u32Magic = CRYPTO_SHE_BLOB_MAGIC;
    Header.u16Version = CRYPTO_SHE_BLOB_VERSION;
    Header.u16SlotCount = (uint16)Crypto_She_Config.u32KeySlotCount;
    Header.u32SeqNo = Crypto_She_u32SeqNo;
    Header.u32StorageRollbackCounter = Crypto_She_u32StorageRollbackCounter;
    Crypto_She_MemSet(Header.au8BlobMac, 0U, CRYPTO_SHE_BLOB_MAC_SIZE);
    Header.u32Reserved0 = 0U;
    Header.u32Reserved1 = 0U;
    (void)Crypto_Memcpy((const uint8 *)&Header, Blob, CRYPTO_SHE_BLOB_HEADER_SIZE);

    for (Counter = 0U; Counter < Crypto_She_Config.u32KeySlotCount; Counter++)
    {
        Crypto_She_MemSet((uint8 *)&Slot, 0U, (uint32)sizeof(Slot));
        Slot.u32Magic = CRYPTO_SHE_BLOB_MAGIC;
        Slot.u16Version = CRYPTO_SHE_BLOB_VERSION;
        Slot.u8SheKeyId = Crypto_She_aSlots[Counter].Config.u8SheKeyId;
        Slot.u8Flags = (Crypto_She_aSlots[Counter].bValid == TRUE) ? 1U : 0U;
        Slot.u32CryptoKeyId = Crypto_She_aSlots[Counter].Config.u32CryptoKeyId;
        Slot.u32Counter = Crypto_She_aSlots[Counter].Config.u32Counter;
        Slot.u8Fid = Crypto_She_aSlots[Counter].Config.u8Fid;
        Slot.u16WrappedKeySize = (uint16)Crypto_She_aSlots[Counter].u32WrappedKeySize;
        (void)Crypto_Memcpy((const uint8 *)Crypto_She_aSlots[Counter].au8WrappedKey, Slot.au8WrappedKey, CRYPTO_SHE_MAX_WRAPPED_KEY_SIZE);
        Slot.u32Reserved1 = 0U;
        (void)Crypto_Memcpy((const uint8 *)&Slot, &Blob[Offset], CRYPTO_SHE_BLOB_SLOT_SIZE);
        Offset += CRYPTO_SHE_BLOB_SLOT_SIZE;
    }

    if ((Std_ReturnType)E_OK != Crypto_She_BlobCmac(Blob, &Blob[CRYPTO_SHE_BLOB_MAC_OFFSET]))
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    *BlobLength = CRYPTO_SHE_BLOB_COPY_SIZE;
    return (Std_ReturnType)E_OK;
}

static Std_ReturnType Crypto_She_ParseBlob(const uint8 *Blob)
{
    Crypto_SheBlobHeaderType Header;
    Crypto_SheBlobSlotType Slot;
    uint8 AuthBlob[CRYPTO_SHE_BLOB_COPY_SIZE];
    uint8 SavedBlobMac[CRYPTO_SHE_BLOB_MAC_SIZE];
    uint8 BlobMac[CRYPTO_SHE_BLOB_MAC_SIZE];
    uint32 Offset = CRYPTO_SHE_BLOB_HEADER_SIZE;
    uint32 Counter;
    uint32 SlotIndex = 0U;

    (void)Crypto_Memcpy(Blob, (uint8 *)&Header, CRYPTO_SHE_BLOB_HEADER_SIZE);
    if ((Header.u32Magic != CRYPTO_SHE_BLOB_MAGIC) || (Header.u16Version != CRYPTO_SHE_BLOB_VERSION))
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Header.u16SlotCount > Crypto_She_Config.u32KeySlotCount) ||
        (Header.u16SlotCount > CRYPTO_SHE_MAX_KEY_SLOTS))
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Crypto_She_Config.bEnableRollbackProtection == TRUE) &&
        (Header.u32StorageRollbackCounter != Crypto_She_u32StorageRollbackCounter))
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    (void)Crypto_Memcpy(Header.au8BlobMac, SavedBlobMac, CRYPTO_SHE_BLOB_MAC_SIZE);
    (void)Crypto_Memcpy(Blob, AuthBlob, CRYPTO_SHE_BLOB_COPY_SIZE);
    Crypto_She_MemSet(&AuthBlob[CRYPTO_SHE_BLOB_MAC_OFFSET], 0U, CRYPTO_SHE_BLOB_MAC_SIZE);
    if (((Std_ReturnType)E_OK != Crypto_She_BlobCmac(AuthBlob, BlobMac)) ||
        ((Std_ReturnType)E_OK != Crypto_She_MemEq(SavedBlobMac, BlobMac, CRYPTO_SHE_BLOB_MAC_SIZE)))
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    for (Counter = 0U; Counter < Header.u16SlotCount; Counter++)
    {
        (void)Crypto_Memcpy((const uint8 *)&Blob[Offset], (uint8 *)&Slot, CRYPTO_SHE_BLOB_SLOT_SIZE);
        if ((Slot.u32Magic == CRYPTO_SHE_BLOB_MAGIC) &&
            ((Std_ReturnType)E_OK == Crypto_She_FindSlotBySheId(Slot.u8SheKeyId, &SlotIndex)))
        {
            Crypto_She_aSlots[SlotIndex].Config.u32Counter = Slot.u32Counter;
            Crypto_She_aSlots[SlotIndex].Config.u8Fid = Slot.u8Fid;
            Crypto_She_aSlots[SlotIndex].u32WrappedKeySize = Slot.u16WrappedKeySize;
            (void)Crypto_Memcpy((const uint8 *)Slot.au8WrappedKey, Crypto_She_aSlots[SlotIndex].au8WrappedKey, CRYPTO_SHE_MAX_WRAPPED_KEY_SIZE);
            if ((Slot.u8Flags & 1U) != 0U)
            {
                (void)Crypto_She_RestoreSlotToCryptoKey(SlotIndex);
            }
        }
        Offset += CRYPTO_SHE_BLOB_SLOT_SIZE;
    }

    Crypto_She_u32SeqNo = Header.u32SeqNo;
    if (Crypto_She_Config.bEnableRollbackProtection == TRUE)
    {
        Crypto_She_u32StorageRollbackCounter = Header.u32StorageRollbackCounter;
    }
    return (Std_ReturnType)E_OK;
}

static Std_ReturnType Crypto_She_PersistSlots(void)
{
    uint8 Blob[CRYPTO_SHE_BLOB_COPY_SIZE];
    uint32 BlobLength = CRYPTO_SHE_BLOB_COPY_SIZE;
    uint32 CurrentCounter = 0U;
    uint32 PreviousSeqNo = Crypto_She_u32SeqNo;
    uint32 PreviousRollbackCounter = Crypto_She_u32StorageRollbackCounter;
    Crypto_SheStorageCopyType CandidateCopy;
    Crypto_SheStorageCopyType MirrorCopy;

    if ((Crypto_She_Config.pStorage == NULL_PTR) ||
        (Crypto_She_Config.pStorage->Write == NULL_PTR) ||
        (Crypto_She_Config.pStorage->Erase == NULL_PTR))
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    Crypto_She_u32SeqNo++;
    if (Crypto_She_Config.bEnableRollbackProtection == TRUE)
    {
        if (Crypto_Hsm_OTPMonotonicCounterRead(&CurrentCounter) != (Std_ReturnType)E_OK)
        {
            Crypto_She_u32SeqNo = PreviousSeqNo;
            return (Std_ReturnType)E_NOT_OK;
        }
        if (CurrentCounter == 0xFFFFFFFFU)
        {
            Crypto_She_u32SeqNo = PreviousSeqNo;
            return (Std_ReturnType)E_NOT_OK;
        }
        Crypto_She_u32StorageRollbackCounter = CurrentCounter + 1U;
    }

    if ((Std_ReturnType)E_OK != Crypto_She_BuildBlob(Blob, &BlobLength))
    {
        CRYPTO_SHE_LOG("SHE Persist fail: BuildBlob\n");
        Crypto_She_u32SeqNo = PreviousSeqNo;
        Crypto_She_u32StorageRollbackCounter = PreviousRollbackCounter;
        return (Std_ReturnType)E_NOT_OK;
    }

    if (Crypto_She_Config.bEnableRollbackProtection == TRUE)
    {
        CandidateCopy = (Crypto_She_eActiveStorageCopy == CRYPTO_SHE_STORAGE_COPY_A) ?
                        CRYPTO_SHE_STORAGE_COPY_B : CRYPTO_SHE_STORAGE_COPY_A;
        MirrorCopy = (CandidateCopy == CRYPTO_SHE_STORAGE_COPY_A) ?
                     CRYPTO_SHE_STORAGE_COPY_B : CRYPTO_SHE_STORAGE_COPY_A;

        if ((Std_ReturnType)E_OK != Crypto_She_Config.pStorage->Erase(CandidateCopy, 0U, CRYPTO_SHE_BLOB_COPY_SIZE))
        {
            CRYPTO_SHE_LOG("SHE Persist fail: Erase candidate\n");
            Crypto_She_u32SeqNo = PreviousSeqNo;
            Crypto_She_u32StorageRollbackCounter = PreviousRollbackCounter;
            return (Std_ReturnType)E_NOT_OK;
        }
        if ((Std_ReturnType)E_OK != Crypto_She_Config.pStorage->Write(CandidateCopy, 0U, Blob, BlobLength))
        {
            CRYPTO_SHE_LOG("SHE Persist fail: Write candidate\n");
            Crypto_She_u32SeqNo = PreviousSeqNo;
            Crypto_She_u32StorageRollbackCounter = PreviousRollbackCounter;
            return (Std_ReturnType)E_NOT_OK;
        }
        /*
         * NOREVIEW
         * OTP increment is atomic: an error return guarantees that the OTP
         * counter has not changed. The readback below is retained only as a
         * defensive consistency check of the HSM command interface.
         */
        if (Crypto_Hsm_OTPMonotonicCounterIncrement() != (Std_ReturnType)E_OK)
        {
            if ((Crypto_Hsm_OTPMonotonicCounterRead(&CurrentCounter) != (Std_ReturnType)E_OK) ||
                (CurrentCounter != Crypto_She_u32StorageRollbackCounter))
            {
                Crypto_She_u32SeqNo = PreviousSeqNo;
                Crypto_She_u32StorageRollbackCounter = PreviousRollbackCounter;
                return (Std_ReturnType)E_NOT_OK;
            }
        }

        Crypto_She_eActiveStorageCopy = CandidateCopy;
        if ((Std_ReturnType)E_OK != Crypto_She_Config.pStorage->Erase(MirrorCopy, 0U, CRYPTO_SHE_BLOB_COPY_SIZE))
        {
            CRYPTO_SHE_LOG("SHE Persist warning: Erase mirror\n");
            return (Std_ReturnType)E_OK;
        }
        if ((Std_ReturnType)E_OK != Crypto_She_Config.pStorage->Write(MirrorCopy, 0U, Blob, BlobLength))
        {
            CRYPTO_SHE_LOG("SHE Persist warning: Write mirror\n");
            return (Std_ReturnType)E_OK;
        }

        return (Std_ReturnType)E_OK;
    }

    if ((Std_ReturnType)E_OK != Crypto_She_Config.pStorage->Erase(CRYPTO_SHE_STORAGE_COPY_A, 0U, CRYPTO_SHE_BLOB_COPY_SIZE))
    {
        CRYPTO_SHE_LOG("SHE Persist fail: Erase A\n");
        Crypto_She_u32SeqNo = PreviousSeqNo;
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Crypto_She_Config.pStorage->Write(CRYPTO_SHE_STORAGE_COPY_A, 0U, Blob, BlobLength))
    {
        CRYPTO_SHE_LOG("SHE Persist fail: Write A\n");
        Crypto_She_u32SeqNo = PreviousSeqNo;
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Crypto_She_Config.pStorage->Erase(CRYPTO_SHE_STORAGE_COPY_B, 0U, CRYPTO_SHE_BLOB_COPY_SIZE))
    {
        CRYPTO_SHE_LOG("SHE Persist fail: Erase B\n");
        return (Std_ReturnType)E_OK;
    }
    if ((Std_ReturnType)E_OK != Crypto_She_Config.pStorage->Write(CRYPTO_SHE_STORAGE_COPY_B, 0U, Blob, BlobLength))
    {
        CRYPTO_SHE_LOG("SHE Persist fail: Write B\n");
        return (Std_ReturnType)E_OK;
    }

    return (Std_ReturnType)E_OK;
}

static Std_ReturnType Crypto_She_RestoreCopy(Crypto_SheStorageCopyType Copy)
{
    uint8 Blob[CRYPTO_SHE_BLOB_COPY_SIZE];

    if ((Crypto_She_Config.pStorage == NULL_PTR) || (Crypto_She_Config.pStorage->Read == NULL_PTR))
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Crypto_She_Config.pStorage->Read(Copy, 0U, Blob, CRYPTO_SHE_BLOB_COPY_SIZE))
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    return Crypto_She_ParseBlob(Blob);
}

static void Crypto_She_SnapshotCapture(Crypto_SheSlotRuntimeType *Slots, uint32 *SeqNo, uint32 *RollbackCounter)
{
    (void)Crypto_Memcpy((const uint8 *)Crypto_She_aSlots, (uint8 *)Slots, (uint32)sizeof(Crypto_She_aSlots));
    *SeqNo = Crypto_She_u32SeqNo;
    *RollbackCounter = Crypto_She_u32StorageRollbackCounter;
}

static void Crypto_She_SnapshotRestore(const Crypto_SheSlotRuntimeType *Slots, uint32 SeqNo, uint32 RollbackCounter)
{
    (void)Crypto_Memcpy((const uint8 *)Slots, (uint8 *)Crypto_She_aSlots, (uint32)sizeof(Crypto_She_aSlots));
    Crypto_She_u32SeqNo = SeqNo;
    Crypto_She_u32StorageRollbackCounter = RollbackCounter;
}

static void Crypto_She_ClearBoundCryptoKey(uint32 SlotIndex)
{
#if (CRYPTO_KEYS_EXIST == 1U)
    uint32 KeyIndex = 0U;
    uint32 KeyElementIndex = 0U;
    uint32 AssetId;
    Crypto_KeyElementType *KeyElement;

    if ((Std_ReturnType)E_OK == Crypto_She_FindKeyElement(
            Crypto_She_aSlots[SlotIndex].Config.u32CryptoKeyId,
            &KeyIndex,
            &KeyElementIndex))
    {
        KeyElement = Crypto_aKeyElementList[KeyElementIndex];
        AssetId = KeyElement->u32CryptoKeyAssetId;

        if (AssetId != 0U) {
            /* NOREVIEW Per the HSM AssetFree contract, failure means the asset is already absent from HSM. */
            (void)Crypto_Hsm_Host_AssetFree(AssetId);
        }
        Crypto_aKeyList[KeyIndex]->bCryptoKeyValid = FALSE;
        KeyElement->u32CryptoKeyAssetId = 0U;
        KeyElement->u32CryptoKeyElementActualSize = 0U;
        KeyElement->u32CryptoKeyElementCipherSize = 0U;

        if (KeyElement->pCryptoElementArray != NULL_PTR)
        {
            Crypto_She_MemSet(KeyElement->pCryptoElementArray,
                              0U,
                              KeyElement->u32CryptoKeyElementMaxSize);
        }
    }
#else
    (void)SlotIndex;
#endif
}

Std_ReturnType Crypto_She_Init(void)
{
    uint32 Counter;
    uint32 StorageRollbackCounter = 0U;

    if ((Crypto_She_Config.pKeySlots == NULL_PTR) || (Crypto_She_Config.u32KeySlotCount > CRYPTO_SHE_MAX_KEY_SLOTS))
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    if (Crypto_She_Config.bEnableRollbackProtection == TRUE)
    {
        if (Crypto_Hsm_OTPMonotonicCounterRead(&StorageRollbackCounter) != (Std_ReturnType)E_OK)
        {
            return (Std_ReturnType)E_NOT_OK;
        }
    }

    Crypto_She_MemSet((uint8 *)Crypto_She_aSlots, 0U, (uint32)sizeof(Crypto_She_aSlots));
    for (Counter = 0U; Counter < Crypto_She_Config.u32KeySlotCount; Counter++)
    {
        Crypto_She_aSlots[Counter].Config = Crypto_She_Config.pKeySlots[Counter];
    }

    if (Crypto_She_Config.bEnableRollbackProtection == TRUE)
    {
        Crypto_She_u32StorageRollbackCounter = StorageRollbackCounter;
    }
    else
    {
        Crypto_She_u32StorageRollbackCounter = 0U;
    }
    Crypto_She_eActiveStorageCopy = CRYPTO_SHE_STORAGE_COPY_A;
    Crypto_She_bInitialized = TRUE;
    (void)Crypto_She_RestorePersistentKeys();
    return (Std_ReturnType)E_OK;
}

void Crypto_She_DeInit(void)
{
    Crypto_She_bInitialized = FALSE;
}

Std_ReturnType Crypto_She_RestorePersistentKeys(void)
{
    Std_ReturnType RetA;
    Std_ReturnType RetB;
    uint32 SeqBase = 0U;
    uint32 RollbackBase = 0U;
    Crypto_SheSlotRuntimeType SlotsBase[CRYPTO_SHE_MAX_KEY_SLOTS];

    if (Crypto_She_bInitialized != TRUE)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    Crypto_She_SnapshotCapture(SlotsBase, &SeqBase, &RollbackBase);

    RetA = Crypto_She_RestoreCopy(CRYPTO_SHE_STORAGE_COPY_A);
    if ((Std_ReturnType)E_OK == RetA)
    {
        Crypto_She_eActiveStorageCopy = CRYPTO_SHE_STORAGE_COPY_A;
        return (Std_ReturnType)E_OK;
    }

    Crypto_She_SnapshotRestore(SlotsBase, SeqBase, RollbackBase);

    RetB = Crypto_She_RestoreCopy(CRYPTO_SHE_STORAGE_COPY_B);
    if ((Std_ReturnType)E_OK == RetB)
    {
        Crypto_She_eActiveStorageCopy = CRYPTO_SHE_STORAGE_COPY_B;
        return (Std_ReturnType)E_OK;
    }

    Crypto_She_SnapshotRestore(SlotsBase, SeqBase, RollbackBase);

    return (Std_ReturnType)E_NOT_OK;
}

Std_ReturnType Crypto_SheGetUid(uint8 *Uid, uint32 *UidLength)
{
    if ((Uid == NULL_PTR) || (UidLength == NULL_PTR) || (*UidLength < CRYPTO_SHE_UID_SIZE))
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    if (Crypto_She_bInitialized != TRUE)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    if ((Std_ReturnType)E_OK == Crypto_She_GetUid(Uid))
    {
        *UidLength = CRYPTO_SHE_UID_SIZE;
        return (Std_ReturnType)E_OK;
    }

    return (Std_ReturnType)E_NOT_OK;
}

Std_ReturnType Crypto_SheLoadKey(const Crypto_SheLoadKeyInputType *Input, Crypto_SheLoadKeyOutputType *Output)
{
    uint8 TargetId;
    uint8 AuthId;
    uint32 TargetSlotIndex = 0U;
    uint8 AuthKey[CRYPTO_SHE_KEY_SIZE];
    uint8 K1[CRYPTO_SHE_KEY_SIZE];
    uint8 K2[CRYPTO_SHE_KEY_SIZE];
    uint8 K3[CRYPTO_SHE_KEY_SIZE];
    uint8 K4[CRYPTO_SHE_KEY_SIZE];
    uint8 PlainM2[CRYPTO_SHE_M2_SIZE];
    uint8 NewKey[CRYPTO_SHE_KEY_SIZE];
    uint8 M1M2[CRYPTO_SHE_M1_SIZE + CRYPTO_SHE_M2_SIZE];
    uint8 Mac[CRYPTO_SHE_M3_SIZE];
    uint8 M4Block[CRYPTO_SHE_BLOCK_SIZE];
    uint8 NewFid = 0U;
    uint32 NewCounter;
    Std_ReturnType RetVal;
    Crypto_SheSlotRuntimeType PreviousSlot;

    if ((Input == NULL_PTR) || (Output == NULL_PTR) || (Crypto_She_bInitialized != TRUE))
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Crypto_She_ValidateUid(Input->au8M1))
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    TargetId = (uint8)((Input->au8M1[CRYPTO_SHE_M1_ID_OFFSET] >> 4U) & 0x0FU);
    AuthId = (uint8)(Input->au8M1[CRYPTO_SHE_M1_ID_OFFSET] & 0x0FU);
    if ((Std_ReturnType)E_OK != Crypto_She_FindSlotBySheId(TargetId, &TargetSlotIndex))
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    if (((Crypto_She_aSlots[TargetSlotIndex].Config.bPersistent == TRUE) &&
         ((Crypto_She_Config.pStorage == NULL_PTR) || (Crypto_She_Config.pStorage->Write == NULL_PTR))))
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Crypto_She_LoadAuthKeyToBuffer(TargetId, AuthId, AuthKey))
    {
        CRYPTO_SHE_LOG("SHE LoadKey fail: LoadAuth target=%u auth=%u\n", (uint32)TargetId, (uint32)AuthId);
        return (Std_ReturnType)E_NOT_OK;
    }

    RetVal = Crypto_She_Kdf(AuthKey, Crypto_She_aKeyUpdateEncC, K1);
    if ((Std_ReturnType)E_OK == RetVal)
    {
        RetVal = Crypto_She_Kdf(AuthKey, Crypto_She_aKeyUpdateMacC, K2);
    }
    if ((Std_ReturnType)E_OK != RetVal)
    {
        CRYPTO_SHE_LOG("SHE LoadKey fail: K1/K2 derive ret=%d target=%u\n", (sint32)RetVal, (uint32)TargetId);
        Crypto_She_MemSet(AuthKey, 0U, CRYPTO_SHE_KEY_SIZE);
        return RetVal;
    }
    Crypto_She_MemSet(AuthKey, 0U, CRYPTO_SHE_KEY_SIZE);

    (void)Crypto_Memcpy(Input->au8M1, M1M2, CRYPTO_SHE_M1_SIZE);
    (void)Crypto_Memcpy(Input->au8M2, &M1M2[CRYPTO_SHE_M1_SIZE], CRYPTO_SHE_M2_SIZE);
    if (((Std_ReturnType)E_OK != Crypto_She_Cmac(K2, M1M2, (uint32)sizeof(M1M2), Mac)) ||
        ((Std_ReturnType)E_OK != Crypto_She_MemEq(Mac, Input->au8M3, CRYPTO_SHE_M3_SIZE)))
    {
        CRYPTO_SHE_LOG("SHE LoadKey fail: M3 verify target=%u\n", (uint32)TargetId);
        return (Std_ReturnType)E_NOT_OK;
    }

    if ((Std_ReturnType)E_OK != Crypto_She_AesCbcDecrypt(K1, Input->au8M2, PlainM2))
    {
        Crypto_She_MemSet(K1, 0U, CRYPTO_SHE_KEY_SIZE);
        Crypto_She_MemSet(K2, 0U, CRYPTO_SHE_KEY_SIZE);
        return (Std_ReturnType)E_NOT_OK;
    }
    NewCounter = Crypto_She_ReadBe32(&PlainM2[CRYPTO_SHE_M2_COUNTER_OFFSET]);
    NewFid = PlainM2[CRYPTO_SHE_M2_FID_OFFSET];
    (void)Crypto_Memcpy(&PlainM2[CRYPTO_SHE_M2_KEY_OFFSET], NewKey, CRYPTO_SHE_KEY_SIZE);
    Crypto_She_MemSet(K1, 0U, CRYPTO_SHE_KEY_SIZE);
    Crypto_She_MemSet(K2, 0U, CRYPTO_SHE_KEY_SIZE);
    if ((Crypto_She_aSlots[TargetSlotIndex].bValid == TRUE) && (NewCounter <= Crypto_She_aSlots[TargetSlotIndex].Config.u32Counter))
    {
        Crypto_She_MemSet(NewKey, 0U, CRYPTO_SHE_KEY_SIZE);
        Crypto_She_MemSet(PlainM2, 0U, CRYPTO_SHE_M2_SIZE);
        return (Std_ReturnType)E_NOT_OK;
    }

    /* Derive K3/K4 BEFORE BindSlotToCryptoKey, while the new key is still
     * plaintext in the secure buffer.  SecureBufferAesWrap inside Bind will
     * consume / overwrite that slot, so reading it afterwards yields garbage. */
    Crypto_She_MemSet(M4Block, 0U, CRYPTO_SHE_BLOCK_SIZE);
    Crypto_She_WriteBe32(M4Block, NewCounter);
    M4Block[4U] = 0x80U;
    if (((Std_ReturnType)E_OK != Crypto_She_Kdf(NewKey, Crypto_She_aKeyUpdateEncC, K3)) ||
        ((Std_ReturnType)E_OK != Crypto_She_Kdf(NewKey, Crypto_She_aKeyUpdateMacC, K4)))
    {
        CRYPTO_SHE_LOG("SHE LoadKey fail: K3/K4 derive target=%u\n", (uint32)TargetId);
        Crypto_She_MemSet(NewKey, 0U, CRYPTO_SHE_KEY_SIZE);
        Crypto_She_MemSet(PlainM2, 0U, CRYPTO_SHE_M2_SIZE);
        return (Std_ReturnType)E_NOT_OK;
    }

    (void)Crypto_Memcpy(Input->au8M1, Output->au8M4, CRYPTO_SHE_M1_SIZE);
    /* K3/K4 already derived above; only AES/CMAC remain */
    if (((Std_ReturnType)E_OK != Crypto_She_AesEcb(K3, M4Block, &Output->au8M4[CRYPTO_SHE_M1_SIZE])) ||
        ((Std_ReturnType)E_OK != Crypto_She_Cmac(K4, Output->au8M4, CRYPTO_SHE_M4_SIZE, Output->au8M5)))
    {
        CRYPTO_SHE_LOG("SHE LoadKey fail: M4/M5 calc target=%u\n", (uint32)TargetId);
        Crypto_She_MemSet(K3, 0U, CRYPTO_SHE_KEY_SIZE);
        Crypto_She_MemSet(K4, 0U, CRYPTO_SHE_KEY_SIZE);
        Crypto_She_MemSet(NewKey, 0U, CRYPTO_SHE_KEY_SIZE);
        Crypto_She_MemSet(PlainM2, 0U, CRYPTO_SHE_M2_SIZE);
        return (Std_ReturnType)E_NOT_OK;
    }

    PreviousSlot = Crypto_She_aSlots[TargetSlotIndex];
    RetVal = Crypto_She_BindSlotToCryptoKey(TargetSlotIndex, NewKey);
    Crypto_She_MemSet(NewKey, 0U, CRYPTO_SHE_KEY_SIZE);
    Crypto_She_MemSet(PlainM2, 0U, CRYPTO_SHE_M2_SIZE);
    if ((Std_ReturnType)E_OK != RetVal)
    {
        Crypto_She_MemSet(K3, 0U, CRYPTO_SHE_KEY_SIZE);
        Crypto_She_MemSet(K4, 0U, CRYPTO_SHE_KEY_SIZE);
        return RetVal;
    }

    Crypto_She_aSlots[TargetSlotIndex].Config.u8AuthId = AuthId;
    Crypto_She_aSlots[TargetSlotIndex].Config.u32Counter = NewCounter;
    Crypto_She_aSlots[TargetSlotIndex].Config.u8Fid = NewFid;
    if (Crypto_She_aSlots[TargetSlotIndex].Config.bPersistent == TRUE)
    {
        RetVal = Crypto_She_PersistSlots();
        if ((Std_ReturnType)E_OK != RetVal)
        {
            CRYPTO_SHE_LOG("SHE LoadKey fail: PersistSlots ret=%d target=%u\n", (sint32)RetVal, (uint32)TargetId);
            Crypto_She_ClearBoundCryptoKey(TargetSlotIndex);
            Crypto_She_aSlots[TargetSlotIndex] = PreviousSlot;
            if (PreviousSlot.bValid == TRUE)
            {
                (void)Crypto_She_RestoreSlotToCryptoKey(TargetSlotIndex);
            }
            Crypto_She_MemSet(K3, 0U, CRYPTO_SHE_KEY_SIZE);
            Crypto_She_MemSet(K4, 0U, CRYPTO_SHE_KEY_SIZE);
            return RetVal;
        }
    }

    Crypto_She_MemSet(K3, 0U, CRYPTO_SHE_KEY_SIZE);
    Crypto_She_MemSet(K4, 0U, CRYPTO_SHE_KEY_SIZE);

    return (Std_ReturnType)E_OK;
}

Std_ReturnType Crypto_SheGetStatus(uint8 SheKeyId, Crypto_SheKeySlotStatusType *Status)
{
    uint32 SlotIndex = 0U;

    if ((Status == NULL_PTR) || (Crypto_She_bInitialized != TRUE))
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Crypto_She_FindSlotBySheId(SheKeyId, &SlotIndex))
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    Status->u8SheKeyId = Crypto_She_aSlots[SlotIndex].Config.u8SheKeyId;
    Status->u8AuthId = Crypto_She_aSlots[SlotIndex].Config.u8AuthId;
    Status->u32Counter = Crypto_She_aSlots[SlotIndex].Config.u32Counter;
    Status->u8Fid = Crypto_She_aSlots[SlotIndex].Config.u8Fid;
    Status->u32CryptoKeyId = Crypto_She_aSlots[SlotIndex].Config.u32CryptoKeyId;
    Status->u32HsmAssetId = Crypto_She_aSlots[SlotIndex].u32HsmAssetId;
    Status->bValid = Crypto_She_aSlots[SlotIndex].bValid;
    Status->bPersistent = Crypto_She_aSlots[SlotIndex].Config.bPersistent;
    Status->bSheManaged = Crypto_She_aSlots[SlotIndex].Config.bSheManaged;

    return (Std_ReturnType)E_OK;
}

Std_ReturnType Crypto_SheEraseKey(uint8 SheKeyId)
{
    uint32 SlotIndex = 0U;
    Crypto_SheSlotRuntimeType PreviousSlot;

    if (Crypto_She_bInitialized != TRUE)
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Crypto_She_FindSlotBySheId(SheKeyId, &SlotIndex))
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    if (SheKeyId == CRYPTO_SHE_MASTER_ECU_KEY_ID)
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    PreviousSlot = Crypto_She_aSlots[SlotIndex];
    Crypto_She_ClearBoundCryptoKey(SlotIndex);
    Crypto_She_aSlots[SlotIndex].bValid = FALSE;
    Crypto_She_aSlots[SlotIndex].u32HsmAssetId = 0U;
    Crypto_She_aSlots[SlotIndex].u32WrappedKeySize = 0U;
    Crypto_She_MemSet(Crypto_She_aSlots[SlotIndex].au8WrappedKey, 0U, CRYPTO_SHE_MAX_WRAPPED_KEY_SIZE);

    if (Crypto_She_aSlots[SlotIndex].Config.bPersistent == TRUE)
    {
        if ((Std_ReturnType)E_OK != Crypto_She_PersistSlots())
        {
            Crypto_She_aSlots[SlotIndex] = PreviousSlot;
            if (PreviousSlot.bValid == TRUE)
            {
                (void)Crypto_She_RestoreSlotToCryptoKey(SlotIndex);
            }
            return (Std_ReturnType)E_NOT_OK;
        }
    }

    return (Std_ReturnType)E_OK;
}

Std_ReturnType Crypto_She_IsKeyManaged(uint32 CryptoKeyId)
{
    uint32 Counter;

    for (Counter = 0U; Counter < Crypto_She_Config.u32KeySlotCount; Counter++)
    {
        if ((Crypto_She_aSlots[Counter].Config.u32CryptoKeyId == CryptoKeyId) &&
            (Crypto_She_aSlots[Counter].Config.bSheManaged == TRUE))
        {
            return (Std_ReturnType)E_OK;
        }
    }

    return (Std_ReturnType)E_NOT_OK;
}
