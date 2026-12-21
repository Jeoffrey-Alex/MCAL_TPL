/**
*   @file    Dma.h
*   @implements Dma.h_Artifact
*   @version 1.0.0
*
*   @brief   AUTOSAR DMA - module interface.
*   @details API header for DMA PER driver.
*
*   @addtogroup DMA_DRIVER
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/


#ifndef DMA_H
#define DMA_H

#ifdef __cplusplus
extern "C"{
#endif

/*
(DMA043) The file Dma.h contains the declaration of the Dma module API.
(DMA037) The file Dma.h only contains 'extern' declarations of constants, global data, type definitions and services
            that are specified in the Dma module SWS.
*/

/**
* @file           Dma.h
*/


/**
* @page misra_violations MISRA-C:2004 violations
* @section [global]
* Violates MISRA 2004 Required Rule 5.1, Identifiers (internal and external) shall not rely
* on the significance of more than 31 characters. The used compilers use more than 31 chars for
* identifiers.
*
* @section [global]
* Violates MISRA 2004 Required Rule 1.4, The compiler/linker shall be checked to ensure that 31 character
* signifiance and case sensitivity are supported for external identifiers.
* The used compilers use more than 31 chars for identifiers.
*
* @section Dma_h_REF_1
* Violates MISRA 2004 Advisory Rule 19.7, Function-like macro defined
* This violation is due to the requirement that request to have empty APIs if polling is not used.
*
* @section Dma_h_REF_2
* Violates MISRA 2004 Required Rule 8.7, Global variables containing the generated configuration
* shall be defined in a separate source file and can't be defined inside a function although it is accessed
* by a single function.
*
* @section Dma_h_REF_4
* Violates MISRA 2004 Required Rule 19.15, Repeated include file MemMap.h
* There are different kinds of execution code sections.
*
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
/**
* @file           Dma.h
*/
#include "ComStack_Types.h"


/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/*
    Internal micro-dependent versioning. Check of AUTOSAR & Vendor specification version.
*/
/**
* @{
* @file           Dma.h
*/
#define DMA_VENDOR_ID                   212
#define DMA_MODULE_ID                   255
#define DMA_AR_RELEASE_MAJOR_VERSION    4
#define DMA_AR_RELEASE_MINOR_VERSION    4
#define DMA_AR_RELEASE_REVISION_VERSION 0
#define DMA_SW_MAJOR_VERSION            1
#define DMA_SW_MINOR_VERSION            0
#define DMA_SW_PATCH_VERSION            0
/**@}*/


/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      ENUMSDEFINES AND MACROS
==================================================================================================*/

/* Dma Driver not initialized */
#define DMA_UNINITIALISED               0x0U
/* Dma Driver is initialized */
#define DMA_INITIALISED                 0x1U

/* Control debug print information output */
//#define DMA_DEBUG_PRINT
#ifdef DMA_DEBUG_PRINT
#define dma_debug(fmt, ...) Mcal_Printf("[DEBUG] %s() %d : " fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
#else
#define dma_debug(fmt, ...) (void)0
#endif
#define dma_error(fmt, ...) Mcal_Printf("[ERROR] %s() %d : " fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)

/* Control debug interrupt request and enable */
//#define DMA_IRQ_DEBUG

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

typedef enum {
    DMA_TR_WIDTH_8BITS= 0,
    DMA_TR_WIDTH_16BITS,
    DMA_TR_WIDTH_32BITS,
    DMA_TR_WIDTH_64BITS,
} Dma_Tr_Width;

typedef enum {
    DMA_ENDIAN_DISABLE= 0,
    DMA_ENDIAN_32BITS,  //  ABCD->DCBA
    DMA_ENDIAN_16BITS,  //  ABCD->BADC
} Dma_Endian;

typedef enum {
    DMA_DEV_TO_MEM = 0,
    DMA_MEM_TO_DEV,
} Dma_Dir;

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
/**
* @brief This type definition holds the Dma driver init configuration data.
*
* @implements   Dma_ConfigType_structure
*/
typedef struct
{
    /**< @brief  boot mode, default disable */
    uint8 Boot_Mode;
    /**< @brief  LLI prefetch, default disable */
    uint8 LLI_Prefetch;
    /**< @brief  LLI block smaller than msize, default disable */
    uint8 LLI_Block_Smaller_Msize;
} Dma_ConfigType;

/**
* @brief This type definition holds the Dma interrupt event data.
*
* @implements   Dma_EventsType_structure
*/
typedef struct
{
    /**< @brief  dma callback function pointer */
    void (*Dma_Callback)(void *param);
    /**< @brief  dma callback function param pointer  */
    void *Dma_Callback_param;
} Dma_EventsType;

/**
* @brief This type definition holds the Dma driver xfer configuration data.
*
* @implements   Dma_XferConfig_structure
*/
typedef struct
{
    /**< @brief  srouce address, the memery mast noncacheable */
    uint64 src_addr;
    /**< @brief  destination address, the memery mast noncacheable */
    uint64 dst_addr;
    /**< @brief  total date length for transfer, unit byte */
    uint32 xfer_len;
    /**< @brief  srouce transfer width, set src_width when direction is DEV_TO_MEM */
    Dma_Tr_Width src_width;
    /**< @brief  destination transfer widthh, set dst_width when direction is MEM_TO_DEV */
    Dma_Tr_Width dst_width;
    /**< @brief  burst length. brust size = burst_len * src_width, or burst_len * dst_width */
    uint32 burst_len;
    /**< @brief  srouce address */
    Dma_Endian endian;
    /**< @brief  DEV_TO_MEM or MEM_TO_DEV */
    Dma_Dir direction;
    /**< @brief  req id of peripheral, see SoC_dma_req_List.xlsx */
    uint32 req_id;
    /**< @brief  channel id of dma, reuest by API Dma_ChRequest */
    int chan_id;
} Dma_XferConfig;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*
    Holds current status/run-time of DMA driver: DMA_UNINITIALISED or DMA_INITIALISED (declared as global variable in "Dma.c" file).
    (DMA103) After power-up/reset, the Dma module shall be in the state DMA_UNINITIALISED.
    Covers DMA103
*/
extern uint8 Dma_DriverStatus;


/* Pointer to the current Driver Configuration (passed to the driver during initialization). Initialized by Dma_Init(). */

extern const Dma_ConfigType* Dma_pCurrentConfig ;


/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
* @brief          Initialize the DMA driver.
* @details        Initialize all the controllers.
*                 The DMA module shall be initialized by Dma_Init(<&Dma_Configuration>)
*                 service call during the start-up.
*
* @param[in]      Config Pointer to driver configuration.
*
* @return         void
*
*
* @pre            Dma_Init shall be called at most once during runtime.
* @post           Dma_Init shall initialize all the controllers and set the driver in DMA_INITIALISED state.
*
* @implements     Dma_Init_Activity
* @violates @ref Dma_c_REF_5 Violates MISRA 2004 Required Rule 8.10, external ... could be made static
* @api
*/
extern void Dma_Init(const Dma_ConfigType * const ConfigPtr);


/**
* @brief          Deinitialize the DMA driver.
* @details        Deinitialize all the controllers.
*                 The DMA module shall be deinitialized by Dma_DeInit()
*                 service call during the shut-down.
*
* @param[in]      none.
*
* @return         void
*
*
* @post           Dma_DeInit shall deinitialize all the controllers and set the driver in DMA_UNINITIALISED state.
*
* @implements     Dma_DeInit_Activity
* @violates @ref Dma_c_REF_5 Violates MISRA 2004 Required Rule 8.10, external ... could be made static
* @api
*/
extern void Dma_DeInit(void);


/**
* @brief          Returns the version information of this module.
*
* @param[in]      versioninfo A pointer to location to store version info
*                             Must be omitted if the function does not have parameters.
*
* @return         void
*
*
* @pre            The DMA_VERSION_INFO_API define must be configured on.
* @post           The version information is return if the parameter versionInfo is not a null pointer.
*
* @implements     Dma_GetVersionInfo_Activity
* @api
*
*/
extern void Dma_GetVersionInfo(Std_VersionInfoType * VersionInfo);


/**
* @brief            DMA Channel Request function.
* @details          Api to request DMA Channel.
*                   The same req_id cannot request channel repeatedly.
*
* @param[in]        req_id     DMA Channel Request No ID.
*
*
* @return          >= 0     DMA Channel No.
*                  <0       error code.
*/
extern int  Dma_ChRequest(const uint32 req_id);

/**
* @brief            DMA Channel Free function.
* @details          Api to Free DMA Channel.
*
* @param[in]        chan_id     DMA Channel No.
*
*
* @return          void.
*/
extern void Dma_ChRelease(const int chan_id);


/**
* @brief            Start DMA Transfer function.
* @details          Api to Start DMA Transfer.
*
* @param[in]        xfer     Transfer parameters.
*                   Event    callback parameters.
*
*
* @return           0       success.
*                   other   fail.
*/
extern int  Dma_ChStartTransfer(const Dma_XferConfig xfer, const Dma_EventsType Event);


/**
* @brief            DMA Channel Stop function.
* @details          Api to Stop the DMA Transfer.
*                   Can't resume the transfer that has
*                   been suspended by Dma_ChSuspend.
*
* @param[in]        chan_id     DMA Channel No.
*
*
* @return          void.
*/
extern void Dma_ChStopTransfer(const int chan_id);


/**
* @brief            DMA Channel Suspend function.
* @details          Api to suspend DMA transfer.
*                   Use Dma_ChResume to continue
*                   the transfer.
*
* @param[in]        chan_id     DMA Channel No.
*
*
* @return          void.
*/
extern void Dma_ChSuspend(const int chan_id);


/**
* @brief            DMA Channel Resume function.
* @details          Api to resume the DMA transfer
*                   that has been suspended by
*                   Dma_ChSuspend.
*
* @param[in]        chan_id     DMA Channel No.
*
*
* @return          void.
*/
extern void Dma_ChResume(const int chan_id);

#ifdef __cplusplus
}
#endif

#endif /*DMA_H*/

/** @} */
