/**
*   @file    Eep.c
*   @implements Eep.c_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Eep - AUTOSAR Module EEPROM Driver.
*   @details Bus-independent EEPROM job state machine.
*/

#ifdef __cplusplus
extern "C"{
#endif

#include "Eep.h"
#include "Eep_Types.h"
#include "SchM_Eep.h"

#if (EEP_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif

#define EEP_VENDOR_ID_C                      212U
#define EEP_MODULE_ID_C                      90U
#define EEP_AR_RELEASE_MAJOR_VERSION_C       4U
#define EEP_AR_RELEASE_MINOR_VERSION_C       4U
#define EEP_AR_RELEASE_REVISION_VERSION_C    0U
#define EEP_SW_MAJOR_VERSION_C               1U
#define EEP_SW_MINOR_VERSION_C               0U
#define EEP_SW_PATCH_VERSION_C               0U

#if (EEP_PAGE_SIZE == 0U)
#error "EEP_PAGE_SIZE must be greater than zero"
#endif

typedef struct
{
    Eep_AddressType address;
    Eep_LengthType remainingLength;
    const uint8 *sourcePtr;
    uint8 *destinationPtr;
    Eep_JobType jobType;
} Eep_JobContextType;

#define EEP_START_SEC_VAR_INIT_UNSPECIFIED
#include "Eep_MemMap.h"

static const Eep_ConfigType *Eep_pConfigPtr = NULL_PTR;
static Eep_JobContextType Eep_sJobContext;
static MemIf_JobResultType Eep_eJobResult = MEMIF_JOB_OK;
static Eep_LengthType Eep_u32MaxRead = 0UL;
static Eep_LengthType Eep_u32MaxWrite = 0UL;
static uint8 Eep_au8WorkBuffer[EEP_PAGE_SIZE];

#define EEP_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Eep_MemMap.h"

#define EEP_START_SEC_CODE
#include "Eep_MemMap.h"

static void Eep_ReportDet(uint8 serviceId, uint8 errorId)
{
#if (EEP_DEV_ERROR_DETECT == STD_ON)
    (void)Det_ReportError((uint16)EEP_MODULE_ID_C,
                          EEP_INSTANCE_ID,
                          serviceId,
                          errorId);
#else
    (void)serviceId;
    (void)errorId;
#endif
}
/*@ai-skip*/
static void Eep_ReportRuntimeError(uint8 serviceId, uint8 errorId)
{
#if (EEP_DEV_ERROR_DETECT == STD_ON)
    (void)Det_ReportRuntimeError((uint16)EEP_MODULE_ID_C,
                                 EEP_INSTANCE_ID,
                                 serviceId,
                                 errorId);
#else
    (void)serviceId;
    (void)errorId;
#endif
}

static boolean Eep_IsRangeValid(Eep_AddressType address, Eep_LengthType length)
{
    boolean valid = FALSE;

    if ((NULL_PTR != Eep_pConfigPtr) &&
        (address < Eep_pConfigPtr->totalSize) &&
        (length > 0UL) &&
        (length <= (Eep_pConfigPtr->totalSize - address)))
    {
        valid = TRUE;
    }

    return valid;
}

static Eep_LengthType Eep_GetTransferLength(Eep_LengthType configuredLimit,
                                             boolean pageBounded)
{
    Eep_LengthType transferLength = Eep_sJobContext.remainingLength;
    Eep_LengthType pageRemaining;

    if (transferLength > configuredLimit)
    {
        transferLength = configuredLimit;
    }

    if (transferLength > Eep_pConfigPtr->pageSize)
    {
        transferLength = Eep_pConfigPtr->pageSize;
    }

    if (TRUE == pageBounded)
    {
        pageRemaining = Eep_pConfigPtr->pageSize -
                        (Eep_sJobContext.address % Eep_pConfigPtr->pageSize);
        if (transferLength > pageRemaining)
        {
            transferLength = pageRemaining;
        }
    }

    return transferLength;
}

static void Eep_AdvanceJob(Eep_LengthType transferLength)
{
    Eep_sJobContext.address += transferLength;
    Eep_sJobContext.remainingLength -= transferLength;

    if (NULL_PTR != Eep_sJobContext.sourcePtr)
    {
        Eep_sJobContext.sourcePtr += transferLength;
    }

    if (NULL_PTR != Eep_sJobContext.destinationPtr)
    {
        Eep_sJobContext.destinationPtr += transferLength;
    }
}

static MemIf_JobResultType Eep_MapDriverResult(Eep_Eeprom_ReturnType driverResult,
                                                Eep_LengthType transferLength)
{
    MemIf_JobResultType result = MEMIF_JOB_FAILED;

    if (EEPROM_E_OK == driverResult)
    {
        Eep_AdvanceJob(transferLength);
        result = (0UL == Eep_sJobContext.remainingLength) ?
                 MEMIF_JOB_OK : MEMIF_JOB_PENDING;
    }
    else if ((EEPROM_E_PENDING == driverResult) ||
             (EEPROM_E_WRITE_REQUESTED == driverResult))
    {
        result = MEMIF_JOB_PENDING;
    }
    else if (EEPROM_E_BLOCK_INCONSISTENT == driverResult)
    {
        result = MEMIF_BLOCK_INCONSISTENT;
    }
    else
    {
        result = MEMIF_JOB_FAILED;
    }

    return result;
}

static MemIf_JobResultType Eep_ProcessReadJob(void)
{
    Eep_LengthType transferLength;
    Eep_Eeprom_ReturnType driverResult;

    transferLength = Eep_GetTransferLength(Eep_u32MaxRead, FALSE);
    if (0UL == transferLength)
    {
        return MEMIF_JOB_FAILED;
    }

    driverResult = Eep_pConfigPtr->driverApiPtr->read
                   (
                       Eep_sJobContext.address,
                       Eep_sJobContext.destinationPtr,
                       transferLength
                   );

    return Eep_MapDriverResult(driverResult, transferLength);
}

static MemIf_JobResultType Eep_ProcessWriteJob(void)
{
    Eep_LengthType transferLength;
    Eep_Eeprom_ReturnType driverResult;

    transferLength = Eep_GetTransferLength(Eep_u32MaxWrite, TRUE);
    if (0UL == transferLength)
    {
        return MEMIF_JOB_FAILED;
    }

    driverResult = Eep_pConfigPtr->driverApiPtr->write
                   (
                       Eep_sJobContext.address,
                       Eep_sJobContext.sourcePtr,
                       transferLength
                   );

    return Eep_MapDriverResult(driverResult, transferLength);
}

static MemIf_JobResultType Eep_ProcessEraseJob(void)
{
    Eep_LengthType index;
    Eep_LengthType transferLength;
    Eep_Eeprom_ReturnType driverResult;

    transferLength = Eep_GetTransferLength(Eep_u32MaxWrite, TRUE);
    if (0UL == transferLength)
    {
        return MEMIF_JOB_FAILED;
    }

    for (index = 0UL; index < transferLength; index++)
    {
        Eep_au8WorkBuffer[index] = Eep_pConfigPtr->erasedValue;
    }

    driverResult = Eep_pConfigPtr->driverApiPtr->write
                   (
                       Eep_sJobContext.address,
                       Eep_au8WorkBuffer,
                       transferLength
                   );

    return Eep_MapDriverResult(driverResult, transferLength);
}

#if (EEP_COMPARE_API == STD_ON)
static MemIf_JobResultType Eep_ProcessCompareJob(void)
{
    Eep_LengthType index;
    Eep_LengthType transferLength;
    Eep_Eeprom_ReturnType driverResult;

    transferLength = Eep_GetTransferLength(Eep_u32MaxRead, FALSE);
    if (0UL == transferLength)
    {
        return MEMIF_JOB_FAILED;
    }

    driverResult = Eep_pConfigPtr->driverApiPtr->read
                   (
                       Eep_sJobContext.address,
                       Eep_au8WorkBuffer,
                       transferLength
                   );

    if (EEPROM_E_OK == driverResult)
    {
        for (index = 0UL; index < transferLength; index++)
        {
            if (Eep_au8WorkBuffer[index] != Eep_sJobContext.sourcePtr[index])
            {
                return MEMIF_BLOCK_INCONSISTENT;
            }
        }
    }

    return Eep_MapDriverResult(driverResult, transferLength);
}
#endif

static MemIf_JobResultType Eep_ProcessJob(void)
{
    MemIf_JobResultType result = MEMIF_JOB_FAILED;

    switch (Eep_sJobContext.jobType)
    {
        case EEP_JOB_ERASE:
            result = Eep_ProcessEraseJob();
            break;
        case EEP_JOB_WRITE:
            result = Eep_ProcessWriteJob();
            break;
        case EEP_JOB_READ:
            result = Eep_ProcessReadJob();
            break;
#if (EEP_COMPARE_API == STD_ON)
        case EEP_JOB_COMPARE:
            result = Eep_ProcessCompareJob();
            break;
#endif
        default:
            break;
    }

    return result;
}

static void Eep_NotifyJobResult(MemIf_JobResultType result)
{
    if (MEMIF_JOB_OK == result)
    {
        if (NULL_PTR != Eep_pConfigPtr->jobEndNotificationPtr)
        {
            Eep_pConfigPtr->jobEndNotificationPtr();
        }
    }
    else if ((MEMIF_JOB_FAILED == result) ||
             (MEMIF_BLOCK_INCONSISTENT == result) ||
             (MEMIF_JOB_CANCELED == result))
    {
        if (NULL_PTR != Eep_pConfigPtr->jobErrorNotificationPtr)
        {
            Eep_pConfigPtr->jobErrorNotificationPtr();
        }
    }
    else
    {
        /* Job is still pending. */
    }
}

static Std_ReturnType Eep_AcceptJob(Eep_AddressType address,
                                    Eep_LengthType length,
                                    const uint8 *sourcePtr,
                                    uint8 *destinationPtr,
                                    Eep_JobType jobType,
                                    uint8 serviceId)
{
    Std_ReturnType result = E_NOT_OK;

    SchM_Enter_Eep_EEP_EXCLUSIVE_AREA_03();

    if (MEMIF_JOB_PENDING == Eep_eJobResult)
    {
        Eep_ReportRuntimeError(serviceId, EEP_E_BUSY);
    }
    else
    {
        Eep_sJobContext.address = address;
        Eep_sJobContext.remainingLength = length;
        Eep_sJobContext.sourcePtr = sourcePtr;
        Eep_sJobContext.destinationPtr = destinationPtr;
        Eep_sJobContext.jobType = jobType;
        Eep_eJobResult = MEMIF_JOB_PENDING;
        result = E_OK;
    }

    SchM_Exit_Eep_EEP_EXCLUSIVE_AREA_03();
    return result;
}
/*@ai-skip*/
void Eep_Init(const Eep_ConfigType *pConfigPtr)
{
    const Eep_ConfigType *configPtr = pConfigPtr;
    Eep_Eeprom_ReturnType driverResult;

#if defined(EEP_PRECOMPILE_SUPPORT)
    configPtr = &Eep_Config;
    (void)pConfigPtr;
#endif

    if (MEMIF_JOB_PENDING == Eep_eJobResult)
    {
        Eep_ReportRuntimeError(EEP_INIT_ID, EEP_E_BUSY);
        return;
    }

    if ((NULL_PTR == configPtr) ||
        (NULL_PTR == configPtr->driverApiPtr) ||
        (NULL_PTR == configPtr->driverApiPtr->init) ||
        (NULL_PTR == configPtr->driverApiPtr->read) ||
        (NULL_PTR == configPtr->driverApiPtr->write))
    {
        Eep_ReportDet(EEP_INIT_ID, EEP_E_INIT_FAILED);
        Eep_pConfigPtr = NULL_PTR;
        Eep_eJobResult = MEMIF_JOB_FAILED;
        return;
    }

    if ((0UL == configPtr->totalSize) ||
        (0UL == configPtr->pageSize) ||
        (configPtr->pageSize > (Eep_LengthType)EEP_PAGE_SIZE) ||
        (0UL == configPtr->u32MaxReadFastMode) ||
        (0UL == configPtr->u32MaxReadNormalMode) ||
        (0UL == configPtr->u32MaxWriteFastMode) ||
        (0UL == configPtr->u32MaxWriteNormalMode))
    {
        Eep_ReportDet(EEP_INIT_ID, EEP_E_INIT_FAILED);
        Eep_pConfigPtr = NULL_PTR;
        Eep_eJobResult = MEMIF_JOB_FAILED;
        return;
    }

    driverResult = configPtr->driverApiPtr->init();
    if (EEPROM_E_OK != driverResult)
    {
        Eep_ReportDet(EEP_INIT_ID, EEP_E_INIT_FAILED);
        Eep_pConfigPtr = NULL_PTR;
        Eep_eJobResult = MEMIF_JOB_FAILED;
        return;
    }

    Eep_pConfigPtr = configPtr;
    Eep_eJobResult = MEMIF_JOB_OK;

    if (MEMIF_MODE_FAST == configPtr->eDefaultMode)
    {
        Eep_u32MaxRead = configPtr->u32MaxReadFastMode;
        Eep_u32MaxWrite = configPtr->u32MaxWriteFastMode;
    }
    else
    {
        Eep_u32MaxRead = configPtr->u32MaxReadNormalMode;
        Eep_u32MaxWrite = configPtr->u32MaxWriteNormalMode;
    }
}

Std_ReturnType Eep_Erase(Eep_AddressType EepromAddress, Eep_LengthType Length)
{
    if (NULL_PTR == Eep_pConfigPtr)
    {
        Eep_ReportDet(EEP_ERASE_ID, EEP_E_UNINIT);
        return E_NOT_OK;
    }

    if (EepromAddress >= Eep_pConfigPtr->totalSize)
    {
        Eep_ReportDet(EEP_ERASE_ID, EEP_E_PARAM_ADDRESS);
        return E_NOT_OK;
    }

    if (FALSE == Eep_IsRangeValid(EepromAddress, Length))
    {
        Eep_ReportDet(EEP_ERASE_ID, EEP_E_PARAM_LENGTH);
        return E_NOT_OK;
    }

    return Eep_AcceptJob(EepromAddress,
                         Length,
                         NULL_PTR,
                         NULL_PTR,
                         EEP_JOB_ERASE,
                         EEP_ERASE_ID);
}

Std_ReturnType Eep_Write(Eep_AddressType EepromAddress,
                         const uint8 *DataBufferPtr,
                         Eep_LengthType Length)
{
    if (NULL_PTR == Eep_pConfigPtr)
    {
        Eep_ReportDet(EEP_WRITE_ID, EEP_E_UNINIT);
        return E_NOT_OK;
    }

    if (EepromAddress >= Eep_pConfigPtr->totalSize)
    {
        Eep_ReportDet(EEP_WRITE_ID, EEP_E_PARAM_ADDRESS);
        return E_NOT_OK;
    }

    if (FALSE == Eep_IsRangeValid(EepromAddress, Length))
    {
        Eep_ReportDet(EEP_WRITE_ID, EEP_E_PARAM_LENGTH);
        return E_NOT_OK;
    }

    if (NULL_PTR == DataBufferPtr)
    {
        Eep_ReportDet(EEP_WRITE_ID, EEP_E_PARAM_DATA);
        return E_NOT_OK;
    }

    return Eep_AcceptJob(EepromAddress,
                         Length,
                         DataBufferPtr,
                         NULL_PTR,
                         EEP_JOB_WRITE,
                         EEP_WRITE_ID);
}

Std_ReturnType Eep_Read(Eep_AddressType EepromAddress,
                        uint8 *DataBufferPtr,
                        Eep_LengthType Length)
{
    if (NULL_PTR == Eep_pConfigPtr)
    {
        Eep_ReportDet(EEP_READ_ID, EEP_E_UNINIT);
        return E_NOT_OK;
    }

    if (EepromAddress >= Eep_pConfigPtr->totalSize)
    {
        Eep_ReportDet(EEP_READ_ID, EEP_E_PARAM_ADDRESS);
        return E_NOT_OK;
    }

    if (FALSE == Eep_IsRangeValid(EepromAddress, Length))
    {
        Eep_ReportDet(EEP_READ_ID, EEP_E_PARAM_LENGTH);
        return E_NOT_OK;
    }

    if (NULL_PTR == DataBufferPtr)
    {
        Eep_ReportDet(EEP_READ_ID, EEP_E_PARAM_DATA);
        return E_NOT_OK;
    }

    return Eep_AcceptJob(EepromAddress,
                         Length,
                         NULL_PTR,
                         DataBufferPtr,
                         EEP_JOB_READ,
                         EEP_READ_ID);
}

#if (EEP_COMPARE_API == STD_ON)
Std_ReturnType Eep_Compare(Eep_AddressType EepromAddress,
                           const uint8 *DataBufferPtr,
                           Eep_LengthType Length)
{
    if (NULL_PTR == Eep_pConfigPtr)
    {
        Eep_ReportDet(EEP_COMPARE_ID, EEP_E_UNINIT);
        return E_NOT_OK;
    }

    if (EepromAddress >= Eep_pConfigPtr->totalSize)
    {
        Eep_ReportDet(EEP_COMPARE_ID, EEP_E_PARAM_ADDRESS);
        return E_NOT_OK;
    }

    if (FALSE == Eep_IsRangeValid(EepromAddress, Length))
    {
        Eep_ReportDet(EEP_COMPARE_ID, EEP_E_PARAM_LENGTH);
        return E_NOT_OK;
    }

    if (NULL_PTR == DataBufferPtr)
    {
        Eep_ReportDet(EEP_COMPARE_ID, EEP_E_PARAM_DATA);
        return E_NOT_OK;
    }

    return Eep_AcceptJob(EepromAddress,
                         Length,
                         DataBufferPtr,
                         NULL_PTR,
                         EEP_JOB_COMPARE,
                         EEP_COMPARE_ID);
}
#endif

#if (EEP_CANCEL_API == STD_ON)
void Eep_Cancel(void)
{
    if (NULL_PTR == Eep_pConfigPtr)
    {
        Eep_ReportDet(EEP_CANCEL_ID, EEP_E_UNINIT);
    }
    else
    {
        SchM_Enter_Eep_EEP_EXCLUSIVE_AREA_03();
        if (MEMIF_JOB_PENDING == Eep_eJobResult)
        {
            Eep_eJobResult = MEMIF_JOB_CANCELED;
            SchM_Exit_Eep_EEP_EXCLUSIVE_AREA_03();
            Eep_NotifyJobResult(MEMIF_JOB_CANCELED);
        }
        else
        {
            SchM_Exit_Eep_EEP_EXCLUSIVE_AREA_03();
            Eep_ReportRuntimeError(EEP_CANCEL_ID, EEP_E_CANCEL_REJECTED);
        }
    }
}
#endif

#if (EEP_GET_STATUS_API == STD_ON)
MemIf_StatusType Eep_GetStatus(void)
{
    if (NULL_PTR == Eep_pConfigPtr)
    {
        return MEMIF_UNINIT;
    }

    return (MEMIF_JOB_PENDING == Eep_eJobResult) ? MEMIF_BUSY : MEMIF_IDLE;
}
#endif

#if (EEP_GET_JOB_RESULT_API == STD_ON)
MemIf_JobResultType Eep_GetJobResult(void)
{
    if (NULL_PTR == Eep_pConfigPtr)
    {
        Eep_ReportDet(EEP_GETJOBRESULT_ID, EEP_E_UNINIT);
        return MEMIF_JOB_FAILED;
    }

    return Eep_eJobResult;
}
#endif

#if (EEP_SET_MODE_API == STD_ON)
void Eep_SetMode(MemIf_ModeType Mode)
{
    if (NULL_PTR == Eep_pConfigPtr)
    {
        Eep_ReportDet(EEP_SETMODE_ID, EEP_E_UNINIT);
    }
    else if (MEMIF_JOB_PENDING == Eep_eJobResult)
    {
        Eep_ReportRuntimeError(EEP_SETMODE_ID, EEP_E_BUSY);
    }
    else if (MEMIF_MODE_FAST == Mode)
    {
        Eep_u32MaxRead = Eep_pConfigPtr->u32MaxReadFastMode;
        Eep_u32MaxWrite = Eep_pConfigPtr->u32MaxWriteFastMode;
    }
    else
    {
        Eep_u32MaxRead = Eep_pConfigPtr->u32MaxReadNormalMode;
        Eep_u32MaxWrite = Eep_pConfigPtr->u32MaxWriteNormalMode;
    }
}
#endif

#if (EEP_VERSION_INFO_API == STD_ON)
void Eep_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr)
{
    if (NULL_PTR == VersionInfoPtr)
    {
        Eep_ReportDet(EEP_GETVERSIONINFO_ID, EEP_E_PARAM_POINTER);
    }
    else
    {
        VersionInfoPtr->moduleID = (uint16)EEP_MODULE_ID_C;
        VersionInfoPtr->vendorID = (uint16)EEP_VENDOR_ID_C;
        VersionInfoPtr->sw_major_version = (uint8)EEP_SW_MAJOR_VERSION_C;
        VersionInfoPtr->sw_minor_version = (uint8)EEP_SW_MINOR_VERSION_C;
        VersionInfoPtr->sw_patch_version = (uint8)EEP_SW_PATCH_VERSION_C;
    }
}
#endif

/*@ai-skip
[SWS_Eep_00136] ⌈The Eep module’s user shall not call the Eep_Cancel() function during a running Eep_MainFunction() function. */

void Eep_MainFunction(void)
{
    MemIf_JobResultType result;

    if (NULL_PTR == Eep_pConfigPtr)
    {
        Eep_ReportDet(EEP_MAINFUNCTION_ID, EEP_E_UNINIT);
        return;
    }

    if (MEMIF_JOB_PENDING != Eep_eJobResult)
    {
        return;
    }

    result = Eep_ProcessJob();
    Eep_eJobResult = result;

    if (MEMIF_JOB_PENDING != result)
    {
        Eep_NotifyJobResult(result);
    }
}

#define EEP_STOP_SEC_CODE
#include "Eep_MemMap.h"

#ifdef __cplusplus
}
#endif
