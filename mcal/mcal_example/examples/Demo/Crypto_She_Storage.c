#include "Crypto_SheStorageIf.h"
#include "Fls.h"
#include "Fls_Cfg.h"
#include "McalLib.h"

#define CRYPTO_SHE_STORAGE_COPY_SIZE        (1024U)
#define CRYPTO_SHE_STORAGE_COPY_COUNT       (2U)
#define CRYPTO_SHE_STORAGE_WAIT_RETRY_MAX   (500000U)

#ifndef CRYPTO_SHE_STORAGE_BASE_ADDRESS
#define CRYPTO_SHE_STORAGE_BASE_ADDRESS     (FLS_TOTAL_SIZE - (2 * 1024U * 1024U))
#endif

static uint32 Crypto_She_StorageGetCopyStride(void)
{
    uint32 Stride = CRYPTO_SHE_STORAGE_COPY_SIZE;

    if ((FlsConfigSet.sectorListPtr != NULL_PTR) &&
        ((*(FlsConfigSet.sectorListPtr))[0].sectorSize >= CRYPTO_SHE_STORAGE_COPY_SIZE))
    {
        Stride = (*(FlsConfigSet.sectorListPtr))[0].sectorSize;
    }

    return Stride;
}

static Std_ReturnType Crypto_She_StorageCheckRange(Fls_AddressType Address, uint32 Length)
{
    uint32 Index;
    Fls_AddressType StartAddress;
    Fls_AddressType EndAddress;

    if ((FlsConfigSet.sectorListPtr == NULL_PTR) || (Length == 0U))
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    for (Index = 0U; Index < FlsConfigSet.sectorListNum; Index++)
    {
        StartAddress = (*(FlsConfigSet.sectorListPtr))[Index].sectorStartaddress;
        EndAddress = StartAddress +
                     ((*(FlsConfigSet.sectorListPtr))[Index].sectorSize *
                      (*(FlsConfigSet.sectorListPtr))[Index].numberOfSectors) - 1U;
        if ((Address >= StartAddress) && ((Address + Length - 1U) <= EndAddress))
        {
            return (Std_ReturnType)E_OK;
        }
    }

    return (Std_ReturnType)E_NOT_OK;
}

static void Crypto_She_StorageLog(const char *Stage, Crypto_SheStorageCopyType Copy, Fls_AddressType Address)
{
    Mcal_Printf("SHE storage %s fail: copy=%u addr=0x%x flsStatus=%d flsJob=%d stride=0x%x\n",
                Stage,
                (uint32)Copy,
                (uint32)Address,
                (sint32)Fls_GetStatus(),
                (sint32)Fls_GetJobResult(),
                Crypto_She_StorageGetCopyStride());
}

static Std_ReturnType Crypto_She_StorageWaitIdle(boolean CheckJobResult)
{
    uint32 Retry;

    for (Retry = 0U; Retry < CRYPTO_SHE_STORAGE_WAIT_RETRY_MAX; Retry++)
    {
        Fls_MainFunction();
        if (Fls_GetStatus() == MEMIF_IDLE)
        {
            if (CheckJobResult == TRUE)
            {
                return (Fls_GetJobResult() == MEMIF_JOB_OK) ? (Std_ReturnType)E_OK : (Std_ReturnType)E_NOT_OK;
            }
            return (Std_ReturnType)E_OK;
        }
    }

    return (Std_ReturnType)E_NOT_OK;
}

static Std_ReturnType Crypto_She_StorageGetAddress(Crypto_SheStorageCopyType Copy, uint32 Offset, uint32 Length, Fls_AddressType *Address)
{
    uint32 CopyIndex;
    uint32 Stride = Crypto_She_StorageGetCopyStride();

    if (Address == NULL_PTR)
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Offset > Stride) || (Length > (Stride - Offset)))
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    if (Copy == CRYPTO_SHE_STORAGE_COPY_A)
    {
        CopyIndex = 0U;
    }
    else if (Copy == CRYPTO_SHE_STORAGE_COPY_B)
    {
        CopyIndex = 1U;
    }
    else
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    *Address = (Fls_AddressType)(CRYPTO_SHE_STORAGE_BASE_ADDRESS + (CopyIndex * Stride) + Offset);
    if ((Std_ReturnType)E_OK != Crypto_She_StorageCheckRange(*Address, Length))
    {
        return (Std_ReturnType)E_NOT_OK;
    }

    return (Std_ReturnType)E_OK;
}

static Std_ReturnType Crypto_She_StorageRead(Crypto_SheStorageCopyType Copy, uint32 Offset, uint8 *Data, uint32 Length)
{
    Fls_AddressType Address = 0U;

    if (Data == NULL_PTR)
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Crypto_She_StorageGetAddress(Copy, Offset, Length, &Address))
    {
        Crypto_She_StorageLog("addr(read)", Copy, Address);
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Crypto_She_StorageWaitIdle(FALSE))
    {
        Crypto_She_StorageLog("wait-before-read", Copy, Address);
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Fls_Read(Address, Data, (Fls_LengthType)Length))
    {
        Crypto_She_StorageLog("fls-read", Copy, Address);
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Crypto_She_StorageWaitIdle(TRUE))
    {
        Crypto_She_StorageLog("wait-after-read", Copy, Address);
        return (Std_ReturnType)E_NOT_OK;
    }

    return (Std_ReturnType)E_OK;
}

static Std_ReturnType Crypto_She_StorageWrite(Crypto_SheStorageCopyType Copy, uint32 Offset, const uint8 *Data, uint32 Length)
{
    Fls_AddressType Address = 0U;

    if (Data == NULL_PTR)
    {
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Crypto_She_StorageGetAddress(Copy, Offset, Length, &Address))
    {
        Crypto_She_StorageLog("addr(write)", Copy, Address);
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Crypto_She_StorageWaitIdle(FALSE))
    {
        Crypto_She_StorageLog("wait-before-write", Copy, Address);
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Fls_Write(Address, Data, (Fls_LengthType)Length))
    {
        Crypto_She_StorageLog("fls-write", Copy, Address);
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Crypto_She_StorageWaitIdle(TRUE))
    {
        Crypto_She_StorageLog("wait-after-write", Copy, Address);
        return (Std_ReturnType)E_NOT_OK;
    }

    return (Std_ReturnType)E_OK;
}

static Std_ReturnType Crypto_She_StorageErase(Crypto_SheStorageCopyType Copy, uint32 Offset, uint32 Length)
{
    Fls_AddressType Address = 0U;
    uint32 Stride = Crypto_She_StorageGetCopyStride();

    (void)Offset;
    (void)Length;

    if ((Std_ReturnType)E_OK != Crypto_She_StorageGetAddress(Copy, 0U, CRYPTO_SHE_STORAGE_COPY_SIZE, &Address))
    {
        Crypto_She_StorageLog("addr(erase)", Copy, Address);
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Crypto_She_StorageWaitIdle(FALSE))
    {
        Crypto_She_StorageLog("wait-before-erase", Copy, Address);
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Fls_Erase(Address, (Fls_LengthType)Stride))
    {
        Crypto_She_StorageLog("fls-erase", Copy, Address);
        return (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK != Crypto_She_StorageWaitIdle(TRUE))
    {
        Crypto_She_StorageLog("wait-after-erase", Copy, Address);
        return (Std_ReturnType)E_NOT_OK;
    }

    return (Std_ReturnType)E_OK;
}

static Crypto_SheStorageStatusType Crypto_She_StorageGetStatus(void)
{
    Crypto_SheStorageStatusType Status = CRYPTO_SHE_STORAGE_ERROR;

    if (Fls_GetStatus() == MEMIF_IDLE)
    {
        Status = (Fls_GetJobResult() == MEMIF_JOB_FAILED) ? CRYPTO_SHE_STORAGE_ERROR : CRYPTO_SHE_STORAGE_IDLE;
    }
    else
    {
        Status = CRYPTO_SHE_STORAGE_BUSY;
    }

    return Status;
}

const Crypto_SheStorageConfigType Crypto_She_Storage =
{
    Crypto_She_StorageRead,
    Crypto_She_StorageWrite,
    Crypto_She_StorageErase,
    Crypto_She_StorageGetStatus
};