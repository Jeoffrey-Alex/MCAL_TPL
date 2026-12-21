/**
*   @file    Mcu.c
*   @implements Mcu.c_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR Mcu - Implementation of external interface.
*   @details High level validation of the data managed to/from high level.
*
*   @addtogroup MCU
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           :
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifdef __cplusplus
extern "C"{
#endif
/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Mcal.h"

/**
* @brief Mcu.c shall include Mcu.h
*/
#include "Mcu.h"

/* Get the prototypes of IPW functions. */
#include "Mcu_Ipw.h"

#if (MCU_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif /* (MCU_DEV_ERROR_DETECT == STD_ON) */

#define MCU_VENDOR_ID_C                     212
#define MCU_AR_RELEASE_MAJOR_VERSION_C      4
#define MCU_AR_RELEASE_MINOR_VERSION_C      4
#define MCU_AR_RELEASE_REVISION_VERSION_C   0
#define MCU_SW_MAJOR_VERSION_C              1
#define MCU_SW_MINOR_VERSION_C              0
#define MCU_SW_PATCH_VERSION_C              3


/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/**
* @brief            The MCU module's implementer shall avoid the integration of incompatible files.
*/

/* Check if current file and Mcal header file are of the same Autosar version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
#if ((MCU_AR_RELEASE_MAJOR_VERSION_C != MCAL_AR_RELEASE_MAJOR_VERSION) || \
         (MCU_AR_RELEASE_MINOR_VERSION_C != MCAL_AR_RELEASE_MINOR_VERSION) \
    )
#error "AutoSar Version Numbers of Mcu.c and Mcal.h are different"
#endif
#endif

/* Check if current file and MCU header file are of the same vendor */
#if (MCU_VENDOR_ID_C != MCU_VENDOR_ID)
#error "Mcu.c and Mcu.h have different vendor ids"
#endif

/* Check if current file and MCU header file are of the same Autosar version */
#if ((MCU_AR_RELEASE_MAJOR_VERSION_C != MCU_AR_RELEASE_MAJOR_VERSION) || \
     (MCU_AR_RELEASE_MINOR_VERSION_C != MCU_AR_RELEASE_MINOR_VERSION) || \
     (MCU_AR_RELEASE_REVISION_VERSION_C != MCU_AR_RELEASE_REVISION_VERSION) \
    )
#error "AutoSar Version Numbers of Mcu.c and Mcu.h are different"
#endif

/* Check if current file and MCU header file are of the same Software version */
#if ((MCU_SW_MAJOR_VERSION_C != MCU_SW_MAJOR_VERSION) || \
     (MCU_SW_MINOR_VERSION_C != MCU_SW_MINOR_VERSION) || \
     (MCU_SW_PATCH_VERSION_C != MCU_SW_PATCH_VERSION) \
    )
#error "Software Version Numbers of Mcu.c and Mcu.h are different"
#endif

/* Check if current file and Mcu_Ipw header file are of the same vendor */
#if (MCU_VENDOR_ID_C != MCU_IPW_VENDOR_ID)
#error "Mcu.c and Mcu_Ipw.h have different vendor ids"
#endif

/* Check if current file and Mcu_Ipw header file are of the same Autosar version */
#if ((MCU_AR_RELEASE_MAJOR_VERSION_C != MCU_IPW_AR_RELEASE_MAJOR_VERSION) || \
     (MCU_AR_RELEASE_MINOR_VERSION_C != MCU_IPW_AR_RELEASE_MINOR_VERSION) || \
     (MCU_AR_RELEASE_REVISION_VERSION_C != MCU_IPW_AR_RELEASE_REVISION_VERSION) \
    )
#error "AutoSar Version Numbers of Mcu.c and Mcu_Ipw.h are different"
#endif

/* Check if current file and Mcu_Ipw header file are of the same Software version */
#if ((MCU_SW_MAJOR_VERSION_C != MCU_IPW_SW_MAJOR_VERSION) || \
     (MCU_SW_MINOR_VERSION_C != MCU_IPW_SW_MINOR_VERSION) || \
     (MCU_SW_PATCH_VERSION_C != MCU_IPW_SW_PATCH_VERSION) \
    )
#error "Software Version Numbers of Mcu.c and Mcu_Ipw.h are different"
#endif


/*==================================================================================================
                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
/**
* @brief  This enumerated type contains the Mcu driver's possible states.
*/
typedef enum
{
    MCU_UNINIT = 0x3U,  /**< @brief The Mcu driver is not uninitialized. */
    MCU_IDLE = 0xCU,  /**< @brief = 0xE1 The Mcu driver is currently idle. */
    MCU_BUSY = 0xAU   /**< @brief = 0xD2 The Mcu driver is currently busy. */

} Mcu_StatusType;

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/


/*==================================================================================================
                                       LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
                                       LOCAL VARIABLES
==================================================================================================*/
#define MCU_START_SEC_VAR_NO_INIT_8
/**
* @violates @ref Mcu_c_REF_2 Only preprocessor statements and comments before '#include' Mcu_MemMap.h */
/** @violates @ref Mcu_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Mcu_MemMap.h"


#if (MCU_INIT_CLOCK == STD_ON)
/**
* @brief            Array for saving the Clock configuration Ids.
*/
static uint8 Mcu_au8ClockConfigIds[MCU_MAX_CLKCONFIGS];
#endif /* (MCU_INIT_CLOCK == STD_ON) */


/**
* @brief            Array for saving the Mode configuration Ids.
*/
static uint8 Mcu_au8ModeConfigIds[MCU_MAX_MODECONFIGS];


/**
* @brief            Array for saving the Ram sectors configuration Ids.
*                   If no ramConfig is defined, remove all usages of that array
*/

#ifndef MCU_MAX_NORAMCONFIGS
static uint8 Mcu_au8RamConfigIds[MCU_MAX_RAMCONFIGS];
#endif /* ( 0 != MCU_MAX_RAMCONFIGS ) */

#define MCU_STOP_SEC_VAR_NO_INIT_8
/**
* @violates @ref Mcu_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor statements and
* comments before '#include' Mcu_MemMap.h
*/
/** @violates @ref Mcu_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Mcu_MemMap.h"




#define MCU_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Mcu_c_REF_2 Only preprocessor statements and comments before '#include' Mcu_MemMap.h */
/** @violates @ref Mcu_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Mcu_MemMap.h"
/**
*  @brief Variable that indicated the state of the driver
*/
#if (MCU_DEV_ERROR_DETECT == STD_ON)
static Mcu_StatusType Mcu_eStatus = MCU_UNINIT;
#endif /* (MCU_DEV_ERROR_DETECT == STD_ON) */

/**
* @brief            Local copy of the pointer to the configuration data
*/
/**
* @violates @ref Mcu_c_REF_6 Violates MISRA 2004 Required Rule 8.10, global declaration of function
*/
const Mcu_ConfigType *Mcu_pConfigPtr = NULL_PTR;

#define MCU_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Mcu_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor statements and
* comments before '#include' Mcu_MemMap.h
*/
/** @violates @ref Mcu_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Mcu_MemMap.h"



/*==================================================================================================
                                       GLOBAL CONSTANTS
==================================================================================================*/
#define MCU_START_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref Mcu_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor statements and
* comments before '#include' Mcu_MemMap.h
*/
/** @violates @ref Mcu_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Mcu_MemMap.h"

#if (MCU_PRECOMPILE_SUPPORT == STD_ON)

/**
* @violates @ref Mcu_c_REF_7 MISRA 2004 Required Rule 8.7, object defined external because of
* autosar
*/
extern const Mcu_ConfigType Mcu_PBCfgVariantPredefined;

#endif

#define MCU_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @violates @ref Mcu_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor statements and
* comments before '#include' Mcu_MemMap.h
*/
/** @violates @ref Mcu_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Mcu_MemMap.h"

/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/
#define MCU_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Mcu_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor statements and
* comments before '#include' Mcu_MemMap.h
*/
/** @violates @ref Mcu_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Mcu_MemMap.h"

#if (MCU_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
/**
* @violates @ref Mcu_c_REF_6 Violates MISRA 2004 Required Rule 8.10, global declaration of function
*/
const Mcu_DemConfigType *Mcu_pDemCfgPtr = NULL_PTR;
#endif
#define MCU_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @violates @ref Mcu_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor statements and
* comments before '#include' Mcu_MemMap.h
*/
/** @violates @ref Mcu_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Mcu_MemMap.h"


/*==================================================================================================
                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
                                       LOCAL FUNCTIONS
==================================================================================================*/
#define MCU_START_SEC_CODE
/**
* @violates @ref Mcu_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor statements and
* comments before '#include' Mcu_MemMap.h
*/
/** @violates @ref Mcu_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Mcu_MemMap.h"

#if ( MCU_DEV_ERROR_DETECT == STD_ON )
/**
* @brief Mcu_CheckInit - checks for Mcu_Init
* @implements Mcu_CheckInit_Activity
*/
static Std_ReturnType Mcu_CheckInit(const Mcu_ConfigType *pConfigPtr)
{
    /* local vars */
    Std_ReturnType CheckStatus = (Std_ReturnType)E_OK;

    /* the check will be available if */
    /* if MCU_DEV_ERROR_DETECT is of the det will be reported*/
#if (MCU_PRECOMPILE_SUPPORT == STD_OFF)
    if ( NULL_PTR == pConfigPtr )
    {
        CheckStatus = (Std_ReturnType)E_NOT_OK;
#if (MCU_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError ( (uint16)MCU_MODULE_ID, MCU_INSTANCE_ID, MCU_INIT_ID, MCU_E_INIT_FAILED);
#endif /* (MCU_DEV_ERROR_DETECT == STD_ON) */
    }
#endif /* (MCU_PRECOMPILE_SUPPORT == STD_OFF) */

    return (Std_ReturnType) CheckStatus;
}
#endif /* ( MCU_DEV_ERROR_DETECT == STD_ON ) */


#ifndef MCU_MAX_NORAMCONFIGS
#if ( MCU_DEV_ERROR_DETECT == STD_ON )
/**
* @brief Mcu_CheckInitRamSection - checks for Mcu_InitRamSection
* @implements Mcu_CheckInitRamSection_Activity
*/
static Std_ReturnType Mcu_CheckInitRamSection(Mcu_RamSectionType RamSection)
{
    /* local vars */
    Std_ReturnType AUTOMATIC CheckStatus = (Std_ReturnType)E_OK;

    /* checks */
    if ( RamSection >= (Mcu_pConfigPtr->Mcu_NoRamConfigs))
    {
        CheckStatus = (Std_ReturnType)E_NOT_OK;
#if (MCU_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError((uint16)MCU_MODULE_ID, MCU_INSTANCE_ID, MCU_INITRAMSECTION_ID, MCU_E_PARAM_RAMSECTION);
#endif /* (MCU_DEV_ERROR_DETECT == STD_ON) */
    }
    else
    {
        /* Check if Ram memory configuration is valid. */
        if ( NULL_PTR == Mcu_pConfigPtr->Mcu_apRamConfig)
        {
            CheckStatus = (Std_ReturnType)E_NOT_OK;
#if (MCU_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError((uint16)MCU_MODULE_ID, MCU_INSTANCE_ID, MCU_INITRAMSECTION_ID, MCU_E_PARAM_RAMSECTION);
#endif /* (MCU_DEV_ERROR_DETECT == STD_ON) */
        }
        /* Check if Ram write size is valid. */
        else if (
                    ( ((*Mcu_pConfigPtr->Mcu_apRamConfig)[Mcu_au8RamConfigIds[RamSection]]).Mcu_RamWriteSize != (Mcu_RamWriteSizeType)1U ) &&
                    ( ((*Mcu_pConfigPtr->Mcu_apRamConfig)[Mcu_au8RamConfigIds[RamSection]]).Mcu_RamWriteSize != (Mcu_RamWriteSizeType)2U ) &&
                    ( ((*Mcu_pConfigPtr->Mcu_apRamConfig)[Mcu_au8RamConfigIds[RamSection]]).Mcu_RamWriteSize != (Mcu_RamWriteSizeType)4U ) &&
                    ( ((*Mcu_pConfigPtr->Mcu_apRamConfig)[Mcu_au8RamConfigIds[RamSection]]).Mcu_RamWriteSize != (Mcu_RamWriteSizeType)8U )
                )
        {
            CheckStatus = (Std_ReturnType)E_NOT_OK;

            (void) Det_ReportError((uint16)MCU_MODULE_ID, MCU_INSTANCE_ID, MCU_INITRAMSECTION_ID, MCU_E_PARAM_RAMSECTION);
        }
        else
        {
            /* do nothing */
        }
    }
    return (Std_ReturnType) CheckStatus;
}
#endif /* ( MCU_DEV_ERROR_DETECT == STD_ON ) */
#endif /* ifndef MCU_MAX_NORAMCONFIGS */

#if (MCU_INIT_CLOCK == STD_ON)
#if ( MCU_DEV_ERROR_DETECT == STD_ON )
/**
* @brief Mcu_CheckInitClock - checks for Mcu_InitClock
* @implements Mcu_CheckInitClock_Activity
*/
static Std_ReturnType Mcu_CheckInitClock(Mcu_ClockType ClockSetting)
{
    /* local vars */
    Std_ReturnType CheckStatus = (Std_ReturnType)E_OK;

    if ( ClockSetting >= (Mcu_pConfigPtr->Mcu_NoClkConfigs) )
    {
        CheckStatus = (Std_ReturnType)E_NOT_OK;
#if (MCU_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError((uint16)MCU_MODULE_ID, MCU_INSTANCE_ID, MCU_INITCLOCK_ID, MCU_E_PARAM_CLOCK);
#endif /* (MCU_DEV_ERROR_DETECT == STD_ON) */
    }

    return (Std_ReturnType) CheckStatus;
}
#endif /* ( MCU_DEV_ERROR_DETECT == STD_ON ) */
#endif /* (MCU_INIT_CLOCK == STD_ON) */

#if ( MCU_DEV_ERROR_DETECT == STD_ON )
/* mcu state check, entry point */
/**
* @brief Mcu_HLDChecksEntry - checks for invalid mode transitions
* @implements Mcu_HLDChecksEntry_Activity
*/
static Std_ReturnType Mcu_HLDChecksEntry(uint8 u8McuServiceID)
{
    Std_ReturnType CheckStatus = (Std_ReturnType)E_OK;

    if ( MCU_INIT_ID == u8McuServiceID )
    {
        if ( MCU_UNINIT != Mcu_eStatus) /* if Mcu_Init was already called */
        {
            CheckStatus = (Std_ReturnType)E_NOT_OK;
            (void) Det_ReportError((uint16)MCU_MODULE_ID, MCU_INSTANCE_ID, (uint8)u8McuServiceID, MCU_E_ALLREADY_INITIALIZED);
        }
    }
    else
    {
        if ( MCU_UNINIT == Mcu_eStatus) /* if Mcu_Init was not called */
        {
            CheckStatus = (Std_ReturnType)E_NOT_OK;
            (void) Det_ReportError((uint16)MCU_MODULE_ID, MCU_INSTANCE_ID, (uint8)u8McuServiceID, MCU_E_UNINIT);
        }
    }
    return (Std_ReturnType) CheckStatus;
}

#endif /* MCU_DEV_ERROR_DETECT == STD_ON  */


#if ( MCU_DEV_ERROR_DETECT == STD_ON )
/* mcu state check, exit point */
/**
* @brief Mcu_HLDChecksExit - checks for invalid mode transitions
* @implements Mcu_HLDChecksExit_Activity
*/
static void Mcu_HLDChecksExit(Std_ReturnType retStatus, uint8 u8McuServiceID)
{
    if (MCU_INIT_ID == u8McuServiceID)
    {
        if ((Std_ReturnType)E_OK == (Std_ReturnType)retStatus)
        {
            Mcu_eStatus = MCU_IDLE;
        }
        else
        {
            Mcu_eStatus = MCU_UNINIT;
        }
    }
    else
    {
        Mcu_eStatus = MCU_IDLE;
    }
}
#endif /* MCU_DEV_ERROR_DETECT == STD_ON */

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/
/**
* @brief            MCU driver initialization function.
* @details          This routine initializes the MCU Driver.
*                   The intention of this function is to make the configuration setting for power
*                   down, clock and Ram sections visible within the MCU Driver.
*
* @param[in]        pConfigPtr   Pointer to configuration structure.
*
* @return           void
*
* @api
*
* @implements Mcu_Init_Activity
*
*/
/**
* @violates @ref Mcu_c_REF_6 Violates MISRA 2004 Required Rule 8.10, global declaration of function
*/
void Mcu_Init(const Mcu_ConfigType *pConfigPtr)
{
    /* Temporary variable for looping all the configurations. */
    uint32 u32NoConfigs = 0;
#if ( MCU_DEV_ERROR_DETECT == STD_ON )
    Std_ReturnType checkStatus;


    checkStatus = (Std_ReturnType)Mcu_HLDChecksEntry(MCU_INIT_ID);
    if((Std_ReturnType)E_OK == checkStatus)
    {
#endif /* (MCU_DEV_ERROR_DETECT==STD_ON) */
#if (MCU_PRECOMPILE_SUPPORT == STD_ON)
        Mcu_pConfigPtr = &Mcu_PBCfgVariantPredefined;
#else
        Mcu_pConfigPtr = pConfigPtr ;
#endif /* (MCU_PRECOMPILE_SUPPORT == STD_ON) */


        /* When Post-Build is used the input parameter 'pConfigPtr' is mandatory to be different than
         * NULL_PTR. */
        /* check the config. in case of error, do nothing. the Check function will report errors */
#if ( MCU_DEV_ERROR_DETECT == STD_ON )
        checkStatus = Mcu_CheckInit(Mcu_pConfigPtr);
        if ((Std_ReturnType)E_OK == checkStatus)
        {
#endif /* (MCU_DEV_ERROR_DETECT==STD_ON) */
#if (MCU_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
            /* Get a local copy of the DEM error reporting structure. */
            Mcu_pDemCfgPtr = Mcu_pConfigPtr->Mcu_pDemConfig;
#endif /* (MCU_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF) */

            /* Save the Mcu Mode IDs configurations. */
            for(u32NoConfigs = (uint32)0U; u32NoConfigs < Mcu_pConfigPtr->Mcu_NoModeConfigs; u32NoConfigs++)
            {
                Mcu_au8ModeConfigIds[(*Mcu_pConfigPtr->Mcu_apModeConfig)[u32NoConfigs].Mcu_ModeConfigId] = (uint8)u32NoConfigs;
            }

#if (MCU_INIT_CLOCK == STD_ON)
            /* Save the Mcu Clock IDs configurations. */
            for(u32NoConfigs = (uint32)0U; u32NoConfigs < Mcu_pConfigPtr->Mcu_NoClkConfigs; u32NoConfigs++)
            {
                Mcu_au8ClockConfigIds[(*Mcu_pConfigPtr->Mcu_apClockConfig)[u32NoConfigs].Mcu_ClkConfigId] = (uint8)u32NoConfigs;
            }
#endif /* (MCU_INIT_CLOCK == STD_ON) */

#ifndef MCU_MAX_NORAMCONFIGS
            /* Save the Mcu Ram Sector IDs configurations. */
            for(u32NoConfigs = (uint32)0U; u32NoConfigs < Mcu_pConfigPtr->Mcu_NoRamConfigs; u32NoConfigs++)
            {
                Mcu_au8RamConfigIds[(*Mcu_pConfigPtr->Mcu_apRamConfig)[u32NoConfigs].Mcu_RamSectorId] = (uint8)u32NoConfigs;
            }
#endif /*( 0 != MCU_MAX_RAMCONFIGS )*/
            Mcu_Ipw_Init( Mcu_pConfigPtr->Mcu_pHwIPsConfig);
            /* the driver was initialized, set the proper status */

#if (MCU_DEV_ERROR_DETECT == STD_ON)
        }
        else
        {
            /* clean the init pointer in case of an error */
            Mcu_pConfigPtr = NULL_PTR;
        }
#endif /* (MCU_DEV_ERROR_DETECT==STD_ON) */

#if ( MCU_DEV_ERROR_DETECT == STD_ON )
        Mcu_HLDChecksExit(checkStatus,MCU_INIT_ID);
    }
#endif /*( MCU_DEV_ERROR_DETECT == STD_ON )*/

}


/**
* @brief            MCU driver initialization of Ram sections.
* @details          Function intializes the ram section selected by RamSection parameter.
*                   The section base address, size and value to be written are provided from
*                   the configuration structure.
*                   The function will write the value specified in the configuration structure
*                   indexed by RamSection.
*                   After the write it will read back the RAM to verify that the requested value was
*                   written.
*
* @param[in]        RamSection   Index of ram section from config structure to be initialized.
*
* @return           Command has or has not been accepted.
* @retval           E_OK        Valid parameter, the driver state allowed execution and the RAM
*                               check was successful
* @retval           E_NOT_OK    Invalid parameter, the driver state did not allowed execution or
*                               the RAM check was not successful
*
* @api
*
* @implements Mcu_InitRamSection_Activity
*
*/
/**
* @violates @ref Mcu_c_REF_6 Violates MISRA 2004 Required Rule 8.10, global declaration of function
*/
Std_ReturnType Mcu_InitRamSection(Mcu_RamSectionType RamSection)
{
    /* Result of the operation. */
    Std_ReturnType RamStatus = (Std_ReturnType)E_NOT_OK;

#ifndef MCU_MAX_NORAMCONFIGS
    /* Variable for indexing RAM sections. */
    Mcu_RamIndexType RamCounter;
    /* Limit of RamCounter. */
    Mcu_RamSizeType RamCounterLimit;
    /* Pointer to RAM configuration: base address, size, default value, write size. */
    const Mcu_RamConfigType *pRamConfigPtr;
    /* Pointer to current write position */
    uint8 *pCurrentAddr;
#endif

#if ( MCU_DEV_ERROR_DETECT == STD_ON )
    if((Std_ReturnType)E_OK == (Std_ReturnType)Mcu_HLDChecksEntry(MCU_INITRAMSECTION_ID))
    {
#endif /*(MCU_DEV_ERROR_DETECT == STD_ON)*/

/* if no ramConfig is defined, the function will do nothing */
#ifndef MCU_MAX_NORAMCONFIGS
#if (MCU_DEV_ERROR_DETECT == STD_ON)
        /* Check if Ram memory configuration is valid. */
        if((Std_ReturnType)E_OK == (Std_ReturnType)Mcu_CheckInitRamSection(RamSection))
        {
#endif /*(MCU_DEV_ERROR_DETECT==STD_ON)*/
            /* Get Ram settings from the configuration structure. */
            pRamConfigPtr = &(*Mcu_pConfigPtr->Mcu_apRamConfig)[Mcu_au8RamConfigIds[RamSection]];

            RamCounterLimit = (Mcu_RamSizeType)( (pRamConfigPtr->Mcu_RamSize) / (pRamConfigPtr->Mcu_RamWriteSize) );
            pCurrentAddr = pRamConfigPtr->Mcu_pu8RamBaseAddr;

            for (RamCounter = (Mcu_RamIndexType)0UL; RamCounter < RamCounterLimit; RamCounter++)
            {
                switch (pRamConfigPtr->Mcu_RamWriteSize)
                {
                    case (Mcu_RamWriteSizeType)1U:
                        /* @violates @ref Mcu_c_REF_9 Violates MISRA 2004 Advisory Rule 1.2: Undefined behaviour */
                        /* @violates @ref Mcu_c_REF_8 Violates MISRA 2004 Advisory Rule 11.4 , A cast should not be performed*/
                        *((uint8 *)pCurrentAddr) = (uint8)pRamConfigPtr->Mcu_u64RamDefaultValue;
                        pCurrentAddr += sizeof(uint8);;
                        break;

                    case (Mcu_RamWriteSizeType)2U:
                        /* @violates @ref Mcu_c_REF_9 Violates MISRA 2004 Advisory Rule 1.2: Undefined behaviour */
                        /* @violates @ref Mcu_c_REF_8 Violates MISRA 2004 Advisory Rule 11.4 , A cast should not be performed*/
                        *((uint16 *)pCurrentAddr) = (uint16)pRamConfigPtr->Mcu_u64RamDefaultValue;
                        pCurrentAddr += sizeof(uint16);
                        break;

                    case (Mcu_RamWriteSizeType)4U:
                        /* @violates @ref Mcu_c_REF_9 Violates MISRA 2004 Advisory Rule 1.2: Undefined behaviour */
                        /* @violates @ref Mcu_c_REF_8 Violates MISRA 2004 Advisory Rule 11.4 , A cast should not be performed*/
                        *((uint32 *)pCurrentAddr) = (uint32)pRamConfigPtr->Mcu_u64RamDefaultValue;
                        pCurrentAddr += sizeof(uint32);
                        break;

                    case (Mcu_RamWriteSizeType)8U:
                        /* @violates @ref Mcu_c_REF_9 Violates MISRA 2004 Advisory Rule 1.2: Undefined behaviour */
                        /* @violates @ref Mcu_c_REF_8 Violates MISRA 2004 Advisory Rule 11.4 , A cast should not be performed*/
                        *((uint64 *)pCurrentAddr) = (uint64)pRamConfigPtr->Mcu_u64RamDefaultValue;
                        pCurrentAddr += sizeof(uint64);
                        break;

                    default:
                        /* do nothing */
                        break;
                }
            }

            RamStatus = (Std_ReturnType)E_OK;

            /* Check if RAM was initialized correctly. */
            pCurrentAddr = pRamConfigPtr->Mcu_pu8RamBaseAddr;
            for (RamCounter = (Mcu_RamIndexType)0UL; RamCounter < RamCounterLimit; RamCounter++)
            {
                switch (pRamConfigPtr->Mcu_RamWriteSize)
                {
                    case (Mcu_RamWriteSizeType)1U:
                        /* @violates @ref Mcu_c_REF_9 Violates MISRA 2004 Advisory Rule 1.2: Undefined behaviour */
                        /* @violates @ref Mcu_c_REF_8 Violates MISRA 2004 Advisory Rule 11.4 , A cast should not be performed*/
                        if ( (uint8) pRamConfigPtr->Mcu_u64RamDefaultValue  != *((uint8 *)pCurrentAddr) )
                        {
                            RamStatus = (Std_ReturnType)E_NOT_OK;
                        }
                        pCurrentAddr += sizeof(uint8);
                        break;

                    case (Mcu_RamWriteSizeType)2U:
                        /* @violates @ref Mcu_c_REF_9 Violates MISRA 2004 Advisory Rule 1.2: Undefined behaviour */
                        /* @violates @ref Mcu_c_REF_8 Violates MISRA 2004 Advisory Rule 11.4 , A cast should not be performed*/
                        if ( (uint16) pRamConfigPtr->Mcu_u64RamDefaultValue != *((uint16 *)pCurrentAddr) )
                        {
                            RamStatus = (Std_ReturnType)E_NOT_OK;
                        }
                        pCurrentAddr += sizeof(uint16);
                        break;

                    case (Mcu_RamWriteSizeType)4U:
                        /* @violates @ref Mcu_c_REF_9 Violates MISRA 2004 Advisory Rule 1.2: Undefined behaviour */
                        /* @violates @ref Mcu_c_REF_8 Violates MISRA 2004 Advisory Rule 11.4 , A cast should not be performed*/
                        if ( (uint32) pRamConfigPtr->Mcu_u64RamDefaultValue != *((uint32 *)pCurrentAddr) )
                        {
                            RamStatus = (Std_ReturnType)E_NOT_OK;
                        }
                        pCurrentAddr += sizeof(uint32);
                        break;

                    case (Mcu_RamWriteSizeType)8U:
                        /* @violates @ref Mcu_c_REF_9 Violates MISRA 2004 Advisory Rule 1.2: Undefined behaviour */
                        /* @violates @ref Mcu_c_REF_8 Violates MISRA 2004 Advisory Rule 11.4 , A cast should not be performed*/
                        if ( (uint64) pRamConfigPtr->Mcu_u64RamDefaultValue != *((uint64 *)pCurrentAddr) )
                        {
                            RamStatus = (Std_ReturnType)E_NOT_OK;
                        }
                        pCurrentAddr += sizeof(uint64);
                        break;

                    default:
                        /* do nothing */
                        break;
                }

                if (RamStatus == (Std_ReturnType)E_NOT_OK)
                {
                    break;
                }
            }

#if (MCU_DEV_ERROR_DETECT == STD_ON)
        }
#endif /*(MCU_DEV_ERROR_DETECT==STD_ON)*/

#endif /* #ifndef MCU_MAX_NORAMCONFIGS */

#if ( MCU_DEV_ERROR_DETECT == STD_ON )
        Mcu_HLDChecksExit( (Std_ReturnType)E_OK ,MCU_INITRAMSECTION_ID);
    }
#endif /*( MCU_DEV_ERROR_DETECT == STD_ON )*/

    return (Std_ReturnType)RamStatus;
}

#if (MCU_INIT_CLOCK == STD_ON)
/**
* @brief            MCU driver clock initialization function.
* @details          This function intializes the PLL and MCU specific clock options. The clock
*                       setting is provided from the configuration structure.
*
* @param[in]        ClockSetting   Clock setting ID from config structure to be used.
*
* @return           Command has or has not been accepted.
* @retval           E_OK        The driver state allowed the execution of the function and the
*                                   provided parameter was in range
* @retval           E_NOT_OK    The driver state did not allowed execution or the parameter was
*                                   invalid
*
* @api
*
* @implements Mcu_InitClock_Activity
*
*/
/** @violates @ref Mcu_c_REF_6 Violates MISRA 2004 Required Rule 8.10, global declaration of
  * function */
Std_ReturnType Mcu_InitClock(Mcu_ClockType ClockSetting)
{
    /* Return the success of the clock initialization operation. */
#if (MCU_DEV_ERROR_DETECT == STD_ON)
    Std_ReturnType ClockStatus = (Std_ReturnType)E_NOT_OK;
#else
    Std_ReturnType ClockStatus;
#endif

#if ( MCU_DEV_ERROR_DETECT == STD_ON )
    if((Std_ReturnType)E_OK == (Std_ReturnType)Mcu_HLDChecksEntry(MCU_INITCLOCK_ID))
    {
#endif /*(MCU_DEV_ERROR_DETECT == STD_ON)*/
        /* Check if Clock configuration is valid. */
#if (MCU_DEV_ERROR_DETECT == STD_ON)
        if((Std_ReturnType)E_OK == (Std_ReturnType)Mcu_CheckInitClock(ClockSetting))
        {
#endif /*(MCU_DEV_ERROR_DETECT == STD_ON)*/
            Mcu_Ipw_InitClock(&(*Mcu_pConfigPtr->Mcu_apClockConfig)[Mcu_au8ClockConfigIds[ClockSetting]]);
            /* Command has been accepted. */
            ClockStatus = (Std_ReturnType)E_OK;
#if (MCU_DEV_ERROR_DETECT == STD_ON)
        }
#endif /*(MCU_DEV_ERROR_DETECT==STD_ON)*/
#if ( MCU_DEV_ERROR_DETECT == STD_ON )
        Mcu_HLDChecksExit((Std_ReturnType)E_OK, MCU_INITCLOCK_ID);
    }
#endif /*( MCU_DEV_ERROR_DETECT == STD_ON )*/
    return (Std_ReturnType)ClockStatus;
}
#endif /* (MCU_INIT_CLOCK == STD_ON) */

/**
* @brief            This function sets the MCU power mode.
* @details          This function activates MCU power mode from config structure selected by McuMode
*                       parameter.
*                   The mcu runs in RUN mode by default. Low power mode supported by PMU module.
*
* @param[in]        McuMode   MCU mode setting ID from config structure to be set.
*
* @return           void
*
* @api
*
* @implements Mcu_SetMode_Activity
*
*/
/** @violates @ref Mcu_c_REF_6 Violates MISRA 2004 Required Rule 8.10, global declaration of
* function
*/
void Mcu_SetMode(Mcu_ModeType McuMode)
{
    /* Dummy API */
#if ( MCU_DEV_ERROR_DETECT == STD_ON )
    if((Std_ReturnType)E_OK == (Std_ReturnType)Mcu_HLDChecksEntry(MCU_SETMODE_ID))
    {
#endif /*( MCU_DEV_ERROR_DETECT == STD_ON )*/

    /* The mcu runs in RUN mode by default */
#if ( MCU_DEV_ERROR_DETECT == STD_ON )
        Mcu_HLDChecksExit( (Std_ReturnType)E_OK ,MCU_SETMODE_ID);
    }
#endif /*( MCU_DEV_ERROR_DETECT == STD_ON )*/
    return ;
}

#if (MCU_INIT_CLOCK == STD_ON)
/**
* @brief            This function activates the PLL clock to the MCU clock distribution.
* @details          Function completes the PLL configuration and then activates the PLL clock to
*                       MCU. If the MCU_NO_PLL is TRUE the Mcu_DistributePllClock has to be
*                       disabled.
*
* @return           void
*
* @api
*
* @implements Mcu_DistributePllClock_Activity
*
*/
/**
* @violates @ref Mcu_c_REF_6 Violates MISRA 2004 Required Rule 8.10, global declaration of
* function
*/
Std_ReturnType Mcu_DistributePllClock(void)
{
    /* Return variable */
    Std_ReturnType PllStatus = (Std_ReturnType)E_OK;

#if ( MCU_DEV_ERROR_DETECT == STD_ON )
    if((Std_ReturnType)E_OK == (Std_ReturnType)Mcu_HLDChecksEntry(MCU_DISTRIBUTEPLLCLOCK_ID))
    {
#endif /*( MCU_DEV_ERROR_DETECT == STD_ON )*/
    Mcu_Ipw_DistributePllClock();
#if(MCU_DEV_ERROR_DETECT == STD_ON)
        Mcu_HLDChecksExit((Std_ReturnType)E_OK ,MCU_DISTRIBUTEPLLCLOCK_ID);
    }
#endif /*( MCU_DEV_ERROR_DETECT == STD_ON )*/
    return (Std_ReturnType)PllStatus;
}
#endif /* (MCU_INIT_CLOCK == STD_ON) */

/**
* @brief            This function returns the lock status of the PLL.
* @details          The user takes care that the PLL is locked by executing Mcu_GetPllStatus.
*                       If the MCU_NO_PLL is TRUE the MCU_GetPllStatus has to return
*                       MCU_PLL_STATUS_UNDEFINED.
*                   It will also return MCU_PLL_STATUS_UNDEFINED if the driver state was invalid
*
* @return           Provides the lock status of the PLL.
* @retval           MCU_PLL_STATUS_UNDEFINED    PLL Status is unknown.
* @retval           MCU_PLL_LOCKED              PLL is locked.
* @retval           MCU_PLL_UNLOCKED            PLL is unlocked.
*
* @api
*
* @implements Mcu_GetPllStatus_Activity
*
*
*/
/**
* @violates @ref Mcu_c_REF_6 Violates MISRA 2004 Required Rule 8.10, global declaration of function
*/
Mcu_PllStatusType Mcu_GetPllStatus(void)
{
    /* Return variable */
    Mcu_PllStatusType ePllStatus = MCU_PLL_STATUS_UNDEFINED;

#if ( MCU_DEV_ERROR_DETECT == STD_ON )
    if((Std_ReturnType)E_OK == (Std_ReturnType)Mcu_HLDChecksEntry(MCU_GETPLLSTATUS_ID))
    {
#endif /*( MCU_DEV_ERROR_DETECT == STD_ON )*/


    /* if the PLL is not used in the configuration return MCU_PLL_STATUS_UNDEFINED */
        /* Get status of the PLL (if enabled in current mode).
           At this point the return value can be only MCU_PLL_LOCKED or MCU_PLL_UNLOCKED. */
#if (MCU_NO_PLL == STD_ON)
        ePllStatus = MCU_PLL_STATUS_UNDEFINED;
#else
        ePllStatus = Mcu_Ipw_GetPllStatus();
#endif

#if ( MCU_DEV_ERROR_DETECT == STD_ON )
        Mcu_HLDChecksExit((Std_ReturnType)E_OK ,MCU_GETPLLSTATUS_ID);
    }
#endif /*( MCU_DEV_ERROR_DETECT == STD_ON )*/

    return (Mcu_PllStatusType)ePllStatus;
}

/**
* @brief            This function returns the Reset reason.
* @details          This routine returns the Reset reason that is read from the hardware.
*
*
* @return           Reason of the Reset event.
*
* @api
*
* @implements Mcu_GetResetReason_Activity
*
*
*/
/**
* @violates @ref Mcu_c_REF_6 Violates MISRA 2004 Required Rule 8.10, global declaration of function
*/
Mcu_ResetType Mcu_GetResetReason(void)
{
    /* Return value of the function. */
    Mcu_ResetType eResetReason = MCU_RESET_UNDEFINED;

#if ( MCU_DEV_ERROR_DETECT == STD_ON )
    if((Std_ReturnType)E_OK == (Std_ReturnType)Mcu_HLDChecksEntry(MCU_GETRESETREASON_ID))
    {
#endif /*( MCU_DEV_ERROR_DETECT == STD_ON )*/
    /* Get the reset reason. */
    eResetReason = (Mcu_ResetType)Mcu_Ipw_GetResetReason();
#if ( MCU_DEV_ERROR_DETECT == STD_ON )
        Mcu_HLDChecksExit( (Std_ReturnType)E_OK ,MCU_GETRESETREASON_ID);
    }
#endif /*( MCU_DEV_ERROR_DETECT == STD_ON )*/

    return (Mcu_ResetType)eResetReason;
}

/**
* @brief            This function returns the Raw Reset value.
* @details          This routine returns the Raw Reset value that is read from the hardware.
*
* @return           Description of the returned value.
* @return           bit0:swrst reset
*                   bit1:fosu reset
*                   bit2:fcu reset
*                   bit3:wdt4 reset
*                   bit4:wdt5 reset
*                   bit5:thm reset
*                   bit6:lbist reset
*
* @api
*
* @implements Mcu_GetResetRawValue_Activity
*
*/
/**
* @violates @ref Mcu_c_REF_6 Violates MISRA 2004 Required Rule 8.10, global declaration of function
*/
Mcu_RawResetType Mcu_GetResetRawValue(void)
{
    /* Return value of the function. */
    Mcu_RawResetType RawResetValue = 0U;

#if ( MCU_DEV_ERROR_DETECT == STD_ON )
    if ( (Std_ReturnType)E_OK == (Std_ReturnType)Mcu_HLDChecksEntry(MCU_GETRESETRAWVALUE_ID) )
    {
#endif /*( MCU_DEV_ERROR_DETECT == STD_ON )*/
    RawResetValue = (Mcu_RawResetType)Mcu_Ipw_GetResetRawValue();
#if ( MCU_DEV_ERROR_DETECT == STD_ON )
        Mcu_HLDChecksExit( (Std_ReturnType)E_OK ,MCU_GETRESETRAWVALUE_ID);
    }
#endif /*( MCU_DEV_ERROR_DETECT == STD_ON )*/

    return (Mcu_RawResetType)RawResetValue;
}

#if (MCU_PERFORM_RESET_API == STD_ON)
/**
* @brief            This function performs a microcontroller reset.
* @details          This function performs a microcontroller reset by using the hardware feature of
*                   the microcontroller. In case the function returns, the user must reset the
*                   platform using an alternate reset mechanism
*
* @return           void
*
* @api
*
* @implements Mcu_PerformReset_Activity
*
*/
/**
* @violates @ref Mcu_c_REF_6 Violates MISRA 2004 Required Rule 8.10, global declaration of function
*/
void Mcu_PerformReset(void)
{
#if ( MCU_DEV_ERROR_DETECT == STD_ON )
    if ( (Std_ReturnType)E_OK == (Std_ReturnType)Mcu_HLDChecksEntry(MCU_PERFORMRESET_ID) )
    {
#endif /*( MCU_DEV_ERROR_DETECT == STD_ON )*/
    Mcu_Ipw_PerformReset();
#if ( MCU_DEV_ERROR_DETECT == STD_ON )
        Mcu_HLDChecksExit( (Std_ReturnType)E_OK ,MCU_PERFORMRESET_ID);
    }
#endif /*( MCU_DEV_ERROR_DETECT == STD_ON )*/
}
#endif /* (MCU_PERFORM_RESET_API == STD_ON) */

#if (MCU_VERSION_INFO_API == STD_ON)
/**
* @brief            This function returns the Version Information for the MCU module.
* @details          This function returns the vendor id, module id, major, minor and patch version.
*
* @param[in,out]    pVersionInfo   A pointer to a variable to store version info.
*
* @return           void
*
* @api
*
* @implements Mcu_GetVersionInfo_Activity
*
*
*/
/** @violates @ref Mcu_c_REF_6 Violates MISRA 2004 Required Rule 8.10, global declaration of function */
void Mcu_GetVersionInfo(Std_VersionInfoType *pVersionInfo)
{
#if (MCU_DEV_ERROR_DETECT == STD_ON)
    if(NULL_PTR == pVersionInfo )
    {
        (void) Det_ReportError((uint16)MCU_MODULE_ID, MCU_INSTANCE_ID, MCU_GETVERSIONINFO_ID, MCU_E_PARAM_POINTER);
    }
    else
    {
#endif /* (MCU_DEV_ERROR_DETECT == STD_ON) */
        (pVersionInfo)->vendorID =          (uint16)MCU_VENDOR_ID;
        (pVersionInfo)->moduleID =          (uint8)MCU_MODULE_ID;
        (pVersionInfo)->sw_major_version =  (uint8)MCU_SW_MAJOR_VERSION;
        (pVersionInfo)->sw_minor_version =  (uint8)MCU_SW_MINOR_VERSION;
        (pVersionInfo)->sw_patch_version =  (uint8)MCU_SW_PATCH_VERSION;

#if (MCU_DEV_ERROR_DETECT == STD_ON)
    }
#endif /* (MCU_DEV_ERROR_DETECT == STD_ON) */
}
#endif /* (MCU_VERSION_INFO_API == STD_ON) */

#if (MCU_GET_RAM_STATE_API == STD_ON)
/**
* @brief            This function returns the actual state of the RAM.
* @details          This function returns if the Ram Status is valid after a reset.
*                   The report is get from STCU as a result of MBIST (Memory Built-In Self Tests).
*
* @return           Status of the Ram Content.
*
* @retval           MCU_RAMSTATE_INVALID    Ram state is not valid or unknown (default),
*                                               or the driver state does not allow this call.
* @retval           MCU_RAMSTATE_VALID      Ram state is valid.
*
* @api
*
* @implements Mcu_GetRamState_Activity
*
*/
/**
* @violates @ref Mcu_c_REF_6 Violates MISRA 2004 Required Rule 8.10, global declaration of function
*/
Mcu_RamStateType Mcu_GetRamState(void)
{
    /* Return value of this function. */
    Mcu_RamStateType eRamState = MCU_RAMSTATE_INVALID;

#if ( MCU_DEV_ERROR_DETECT == STD_ON )
    if((Std_ReturnType)E_OK == (Std_ReturnType)Mcu_HLDChecksEntry(MCU_GETRAMSTATE_ID))
    {
#endif /*( MCU_DEV_ERROR_DETECT == STD_ON )*/
    eRamState = (Mcu_RamStateType)Mcu_Ipw_GetRamState();
#if ( MCU_DEV_ERROR_DETECT == STD_ON )
        Mcu_HLDChecksExit( (Std_ReturnType)E_OK ,MCU_GETRAMSTATE_ID);
    }
#endif /*( MCU_DEV_ERROR_DETECT == STD_ON )*/

    return (Mcu_RamStateType)eRamState;
}
#endif /* (MCU_GET_RAM_STATE_API == STD_ON) */

#define MCU_STOP_SEC_CODE
/**
* @violates @ref Mcu_c_REF_2 MISRA 2004 Advisory Rule 19.1, only preprocessor statements and
* comments before '#include' Mcu_MemMap.h
*/
/** @violates @ref Mcu_c_REF_1 MISRA 2004 Required Rule 19.15, Repeated include files.*/
#include "Mcu_MemMap.h"


#ifdef __cplusplus
}
#endif

